"""Index C++ function definitions, source references and optional fixture profiles."""

import argparse
from collections import Counter, defaultdict
import csv
from hashlib import sha256
from pathlib import Path
import re
import sys

import engine_map
import source_index
import unit_evidence

try:
    from tree_sitter import Language, Parser, Query, QueryCursor
    import tree_sitter_cpp
except ImportError as error:
    raise SystemExit("Install the optional parser from port/tools/function-map-requirements.txt") from error


LANGUAGE = Language(tree_sitter_cpp.language())
DEFINITIONS = Query(LANGUAGE, "(function_definition) @definition")
COLUMNS = ("path", "line", "column", "end", "symbol", "parse_error", "pages", "example",
           "profiled", "entered")


def symbol(node):
    """Peel declaration wrappers without descending into parameter lists."""
    while node:
        if node.type in {"identifier", "qualified_identifier", "field_identifier",
                         "operator_name", "destructor_name", "template_function"}:
            return " ".join(node.text.decode().split())
        if node.type in {"reference_declarator", "parenthesized_declarator"}:
            node = next((c for c in node.named_children if c.type != "comment"), None)
        else:
            node = node.child_by_field_name("declarator")
    return ""


def profiles(files):
    """A zero-call selection is evidence of inclusion only. Never sum overlapping runs."""
    reports = defaultdict(dict)
    for file in files:
        with file.open(encoding="utf-8-sig", newline="") as stream:
            rows = csv.DictReader(stream, delimiter="\t")
            fields = {"fixture", "path", "line", "symbol", "calls", "body_sha256"}
            if not fields.issubset(rows.fieldnames or ()):
                raise ValueError(f"Regenerate {file} with --coverage (missing fields)")
            for row in rows:
                key = int(row["line"]), row["symbol"], row["body_sha256"]
                calls = int(row["calls"])
                if calls < 0 or not row["fixture"]:
                    raise ValueError(f"Invalid profile at {file}:{rows.line_num}")
                selected = reports[row["path"]].setdefault(key, set())
                if calls:
                    selected.add(row["fixture"])
            if rows.line_num <= 1:
                raise ValueError(f"No measurements in {file}")
    return reports


# An entire definition can disappear when two alternatives open the same
# expression (e.g. projectile_test_collision). Preserve byte positions and
# original text for profile matching. Do not evaluate arbitrary directives.
PC_BRANCH = {
    b"!defined(_XBOX) || defined(__clang__)": True,
    b"defined(_XBOX) && !defined(__clang__)": False,
    b"defined(__clang__)": True,
}
DIRECTIVE = re.compile(rb"^[ \t]*#[ \t]*(if|ifdef|ifndef|else|elif|endif)\b(.*)$", re.M)


def pc_source(code):
    # Parser-only substitutions preserve offsets. PHYS_CALL expands to nothing.
    code = re.sub(rb"\b(?:PHYS_CALL|__forceinline|PHYS_FORCE_INLINE)\b",
                  lambda m: (b"" if m[0] == b"PHYS_CALL" else b"inline").ljust(len(m[0])), code)
    stack = []
    hidden = []
    for match in DIRECTIVE.finditer(code):
        op, condition = match.groups()
        if op in (b"if", b"ifdef", b"ifndef"):
            selected = PC_BRANCH.get(condition.strip()) if op == b"if" else None
            stack.append((match, selected, None))
        elif not stack:
            return code
        elif op == b"elif":
            stack[-1] = (None, None, None)
        elif op == b"else":
            start, selected, _ = stack[-1]
            stack[-1] = (start, selected, match)
        else:
            start, selected, alternate = stack.pop()
            if selected is True:
                hidden.extend((start.span(), ((alternate or match).start(), match.end())))
            elif selected is False:
                hidden.append((start.start(), (alternate or match).end()))
                hidden.append(match.span())
    if stack or not hidden:
        return code
    masked = bytearray(code)
    for start, end in hidden:
        masked[start:end] = re.sub(rb"[^\n]+", lambda m: b" " * len(m[0]), code[start:end])
    return bytes(masked)


def inventory(parser, path, code, links, example, reports, stats):
    source = pc_source(code)
    tree = parser.parse(source)
    lines = source.split(b"\n")
    stats["files"] += 1
    stats["files_with_errors"] += tree.root_node.has_error
    nodes = QueryCursor(DEFINITIONS).captures(tree.root_node).get("definition", [])
    seen = set()
    for node in sorted(nodes, key=lambda n: n.start_byte):
        body = node.child_by_field_name("body")
        name = symbol(node.child_by_field_name("declarator"))
        if not body or body.type != "compound_statement" or not name:
            stats["unresolved_nodes"] += 1
            continue
        start = node.start_point.row + 1
        end = node.end_point.row + 1
        # Fixtures copy whole lines from the signature through the closing brace.
        # Include e.g. extern "C" even when parsed as the parent linkage node.
        first = node.start_byte - node.start_point.column
        key = start, name, sha256(code[first:body.end_byte]).hexdigest()
        if key in reports:
            if key in seen:
                raise ValueError(f"Ambiguous profile for {path}:{start} {name}")
            seen.add(key)
        pages = sorted({page for line, _, page in links if start <= line <= end and lines[line - 1].strip()})
        sample = bool(example and example["kind"] == "function" and
                      start <= int(example["line"]) <= body.start_point.row + 1 and
                      lines[int(example["line"]) - 1].strip() and
                      (name == example["symbol"] or name.endswith("::" + example["symbol"])))
        entered = sorted(reports.get(key, ()))
        stats["definitions"] += 1
        stats["with_errors"] += node.has_error
        stats["linked"] += bool(pages)
        stats["examples"] += sample
        stats["profiled"] += key in reports
        stats["entered"] += bool(entered)
        yield (path, start, node.start_point.column + 1, end, name, int(node.has_error),
               ",".join(pages), int(sample), int(key in reports), ",".join(entered))
    missing = reports.keys() - seen
    if missing:
        names = ", ".join(f"{name}:{line}" for line, name, _ in sorted(missing)[:5])
        raise ValueError(f"Stale or unmatched profile in {path}: {names}")


def main():
    args = argparse.ArgumentParser(description=__doc__)
    view = args.add_mutually_exclusive_group()
    view.add_argument("--functions", action="store_true", help="write per-definition TSV")
    view.add_argument("--libraries", action="store_true", help="group counts by TU directory")
    args.add_argument("--profile", nargs="+", type=Path, default=[], help="fresh --coverage TSV files")
    options = args.parse_args()
    paths = source_index.units(engine_map.ROOT)
    links = engine_map.references()
    examples = unit_evidence.scopes(set(paths))
    reports = profiles(options.profile)
    if reports.keys() - set(paths):
        raise ValueError("Profile references untracked units: " + ", ".join(sorted(reports.keys() - set(paths))))
    parser = Parser(LANGUAGE)
    counts = defaultdict(Counter)
    writer = csv.writer(sys.stdout, delimiter="\t", lineterminator="\n")
    if options.functions:
        writer.writerow(COLUMNS)
    for path in paths:
        code = (engine_map.ROOT / path).read_bytes().replace(b"\r\n", b"\n")
        for row in inventory(parser, path, code, links.get(path, ()), examples.get(path),
                             reports.get(path, {}), counts[path.split("/")[1]]):
            if options.functions:
                writer.writerow(row)
    if not options.functions:
        fields = ("files", "files_with_errors", "definitions", "with_errors", "unresolved_nodes",
                  "linked", "examples", "profiled", "entered")
        writer.writerow(("library", *fields))
        total = Counter()
        for library, stats in sorted(counts.items()):
            total.update(stats)
            if options.libraries:
                writer.writerow((library, *(stats[k] for k in fields)))
        writer.writerow(("total", *(total[k] for k in fields)))
    if not options.profile:
        print("No profiles supplied. Execution coverage is unmeasured.", file=sys.stderr)


if __name__ == "__main__":
    main()
