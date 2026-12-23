"""Inspect game lifecycle registrations and check source links in the engine map."""

import argparse
from collections import defaultdict
import csv
from pathlib import Path
import re
import subprocess
import sys

import unit_evidence

ROOT = Path(__file__).resolve().parents[2]
DOCS = ROOT / "docs/engine"


def systems(root):
    header = (root / "include/game/game_system_types.h").read_text(encoding="utf-8")
    layout = header.split("struct s_game_system\n{", 1)[1].split("};", 1)[0]
    fields = re.findall(r"void \(\*(\w+)\)", layout)
    if len(fields) != 12 or len(set(fields)) != len(fields):
        raise ValueError("Review s_game_system callback layout")
    source = (root / "tu/blamlibxbox/game.cpp").read_text(encoding="utf-8")
    table, end, _ = source.split("const s_game_system g_game_systems[92] =", 1)[1].partition("};")
    if not end or not table.strip().startswith("{"):
        raise ValueError("Missing game system initializer")
    rows = []
    remaining = table.strip()[1:].strip()
    while remaining:
        match = re.match(r"\{([\w:,\s]+)\}\s*(?:,|$)", remaining)
        if not match:
            raise ValueError(f"Unexpected initializer in system {len(rows)}")
        remaining = remaining[match.end():].lstrip()
        values = [v.strip() for v in match[1].split(",")]
        if len(values) > len(fields) or not all(re.fullmatch(r"[\w:]+", v) for v in values):
            raise ValueError(f"Unexpected callback in system {len(rows)}")
        rows.append(values + ["NULL"] * (len(fields) - len(values)))
    if len(rows) != 92:
        raise ValueError(f"Expected 92 systems, got {len(rows)}")
    return fields, rows


SOURCE_LINK = re.compile(r"\[([^\]]+)\]\(\.\./\.\./((?:tu|include|port|server)/[^)#]+)#L(\d+)\)")
RATING = re.compile(r"\*\*([A-Za-z ]+)\*\* · (\[[^\]]+\]\([^)]+\)(?:, \[[^\]]+\]\([^)]+\))*)")

# The code this port adds: what is built into the game, its launchers, the first-run setup and the server.
# Build scripts, tests and the analysis tools are left out.
PORT_CODE = re.compile(
    r"port/(?:data|shaders|sdk|packaging|probe/extra|tools/(?:shaderpack|xenos_spirv|xiso|xex2pe|extract-odst-dlc))/"
    r"|port/build/macos/\w+\.[hm]$|server/")
PORT_SKIP = re.compile(r"/tests?/|/test_|\.py$|^server/issuebot/package")
PORT_TYPE = re.compile(r"\.(?:c|cpp|glsl|h|hlsl|hlsli|inc|inl|js|m|nsi|ps1|s|sh)$|/AppRun$|^port/sdk/xbox-api/include/")
PC_BLOCK = re.compile(r"^\s*#\s*(?:if|ifdef|ifndef|elif)\b.*(?:_XBOX\b|_M_PPC|HALO3_64BIT|_WIN64|__LP64__"
                      r"|__BYTE_ORDER__|__clang__|\bPORT_)", re.M)
FILE_LINK = re.compile(r"\]\(\.\./\.\./(include/[^)#]+)[)#]")


def tracked(*patterns):
    return subprocess.check_output(["git", "ls-files", "--", *patterns], cwd=ROOT, text=True).splitlines()


def listed(kind):
    """Files named in engine_map_files.txt, because nothing in them shows that they belong to the port."""
    rows = (line.split() for line in (Path(__file__).parent / "engine_map_files.txt").read_text(encoding="utf-8").splitlines()
            if line and not line.startswith("#"))
    paths = [path for row_kind, path in rows if row_kind == kind]
    missing = [p for p in paths if not (ROOT / p).is_file()]
    if missing:
        raise ValueError(f"Update engine_map_files.txt: {', '.join(missing)}")
    return paths


def port_files():
    return [p for p in tracked("port", "server")
            if PORT_CODE.match(p) and PORT_TYPE.search(p) and not PORT_SKIP.search(p)] + listed("added")


def changed_files(pattern):
    """Original files that the PC version changes: with a block that only one build compiles, or listed."""
    added, unmarked = set(listed("added")), set(listed("changed"))
    return [p for p in tracked(pattern) if p not in added
            and (p in unmarked or PC_BLOCK.search((ROOT / p).read_text(encoding="utf-8")))]


def references():
    # Check only source files linked by the notes. The label must occur at the target.
    links = defaultdict(list)
    for page in sorted(DOCS.glob("*.md")):
        for label, path, number in SOURCE_LINK.findall(page.read_text(encoding="utf-8")):
            links[path].append((int(number), label.strip("`"), page.name))
    if not links:
        raise ValueError("No engine map source links found")
    errors = []
    for path, targets in links.items():
        lines = (ROOT / path).read_text(encoding="utf-8").splitlines()
        for number, symbol, page in targets:
            if not 1 <= number <= len(lines) or symbol not in lines[number - 1]:
                errors.append(f"{page}: {symbol} moved from {path}:{number}")
    if errors:
        raise ValueError("\n".join(errors))
    return links


def rated(pages="*-reviews.md"):
    """Every explicit rating as path -> (rating, scope, review). One entry can rate the files of one part together."""
    result = {}
    levels = {"Unknown", "Identified", "Understood", "Verified", "Retail verified"}
    for page in sorted(DOCS.glob(pages)):
        heading = ""
        for number, line in enumerate(page.read_text(encoding="utf-8").splitlines(), 1):
            if line.startswith("### "):
                heading = line[4:]
            if not line.startswith("**") or " · " not in line:
                continue
            m = RATING.fullmatch(line)
            targets = [t[1] for t in SOURCE_LINK.findall(line)]
            if (not m or not heading or m[1] not in levels or not targets or len(set(targets)) != len(targets)
                    or len(targets) != line.count("](") or result.keys() & set(targets)):
                raise ValueError(f"Invalid or duplicate review in {page.name}:{number}")
            for target in targets:
                result[target] = m[1], heading, f"docs/engine/{page.name}:{number}"
            heading = ""
    return result


def reviews(paths):
    """Only explicit scope ratings count. A reference alone carries no rating."""
    explicit = rated()
    unknown = [p for p in explicit if p not in paths and p.startswith("tu/")]
    if unknown:
        raise ValueError(f"Reviews of files that are not tracked: {', '.join(unknown)}")
    result = {p: explicit[p] for p in explicit if p in paths}
    # A checked source example establishes a purpose. A more detailed review
    # of a different function in the same unit retains its own scope and rating.
    for path, row in unit_evidence.scopes(paths).items():
        result.setdefault(path, ("Identified", row["scope"], row["review"]))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    output = parser.add_mutually_exclusive_group()
    output.add_argument("--systems", action="store_true", help="print the lifecycle table as TSV")
    output.add_argument("--units", action="store_true", help="print all tracked TU C++ files and map references")
    output.add_argument("--reviews", action="store_true", help="print scoped evidence ratings for all TU files")
    output.add_argument("--port", action="store_true", help="print the ratings of the files this port adds")
    output.add_argument("--changes", action="store_true", help="print the original files the PC version changes")
    args = parser.parse_args()
    fields, rows = systems(ROOT)
    writer = csv.writer(sys.stdout, delimiter="\t", lineterminator="\n")
    if args.systems:
        writer.writerow(["system"] + fields)
        for i, row in enumerate(rows):
            writer.writerow([i] + row)
        return
    links = references()
    paths = tracked("tu/*.cpp")
    ratings = reviews(set(paths))
    added = port_files()
    added_ratings = {p: r for p, r in rated().items() if not p.startswith("tu/")}
    unknown = sorted(set(added_ratings) - set(added))
    if unknown:
        raise ValueError(f"Reviews of files outside the port's own code: {', '.join(unknown)}")
    changed = changed_files("tu/*.cpp")
    noted = {p for p in changed if any(ref[2].startswith("pc-changes") for ref in links.get(p, []))}
    headers = changed_files("include/*.h")
    page = DOCS / "pc-header-changes.md"
    noted_headers = set(FILE_LINK.findall(page.read_text(encoding="utf-8")) if page.is_file() else [])
    if noted_headers - set(headers):
        raise ValueError(f"Headers without a change: {', '.join(sorted(noted_headers - set(headers)))}")
    if args.port:
        writer.writerow(["path", "rating", "scope", "review"])
        for path in added:
            writer.writerow([path, *added_ratings.get(path, ("Unassessed", "", ""))])
        return
    if args.changes:
        writer.writerow(["path", "described"])
        for path in changed + headers:
            writer.writerow([path, "yes" if path in noted or path in noted_headers else "no"])
        return
    if args.reviews:
        writer.writerow(["path", "rating", "scope", "review", "source_links"])
        for path in paths:
            writer.writerow([path, *ratings.get(path, ("Unassessed", "", "")), len(links.get(path, []))])
        return
    if args.units:
        writer.writerow(["path", "map_references", "pages"])
        for path in paths:
            refs = links.get(path, [])
            writer.writerow([path, len(refs), ",".join(sorted({ref[2] for ref in refs}))])
        return
    print(f"{sum(map(len, links.values()))} checked source links. "
          f"{len(set(paths).intersection(links))} of {len(paths)} tracked TU C++ files referenced.")
    print(f"{len(ratings)} files with scoped reviews. {len(paths) - len(ratings)} without ratings.")
    for level in ("Unknown", "Identified", "Understood", "Verified", "Retail verified"):
        print(f"{level}: {sum(item[0] == level for item in ratings.values())}")
    print(f"PC side: {len(added_ratings)} of {len(added)} added files reviewed. "
          f"{len(noted)} of {len(changed)} changed original units and "
          f"{len(noted_headers)} of {len(headers)} changed original headers described.")
    print(f"{len(rows)} systems. Callback counts include explicit empty procedures.")
    for field, values in zip(fields, zip(*rows)):
        print(f"{field}: {len(values) - values.count('NULL')} present, "
              f"{values.count('game_system_empty_proc')} empty procedures")


if __name__ == "__main__":
    main()
