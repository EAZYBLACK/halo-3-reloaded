"""Relocate unchanged engine map targets using a known-good revision. Dry run by default."""

import argparse
from collections import defaultdict
import re
import subprocess

from engine_map import DOCS, ROOT, SOURCE_LINK
from unit_evidence import SCOPES


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, encoding="utf-8")


def relocate(line, hunks):
    """Translate a one-based line outside zero-context changes, including insertions."""
    offset = 0
    for start, removed, added in hunks:
        if line < start or (line == start and not removed):
            break
        if line < start + removed:
            return None
        offset += added - removed
    return line + offset


def plan(base):
    targets = defaultdict(list)
    for page in DOCS.glob("*.md"):
        for m in SOURCE_LINK.finditer(page.read_text(encoding="utf-8")):
            targets[m[2]].append((page, m.span(3), int(m[3]), m[1].strip("`")))
    for m in re.finditer(r"^(tu/[^\t\n]+)\t(\d+)\t([^\t\n]+)\t", SCOPES.read_text(encoding="utf-8"), re.M):
        targets[m[1]].append((SCOPES, m.span(2), int(m[2]), m[3]))
    changed = git("diff", "--name-only", "--no-renames", base, "--", "tu", "include", "port", "server")
    edits = defaultdict(list)
    unresolved = []
    for path in sorted(set(changed.splitlines()).intersection(targets)):
        diff = git("diff", "--no-ext-diff", "--no-textconv", "--no-color", "--no-renames",
                   "--inter-hunk-context=0", "-U0", base, "--", path)
        hunks = [tuple(int(n or 1) for n in match.groups()) for match in
                 re.finditer(r"^@@ -(\d+)(?:,(\d+))? \+\d+(?:,(\d+))? @@", diff, re.M)]
        old = git("show", f"{base}:{path}").splitlines()
        new = (ROOT / path).read_text(encoding="utf-8").splitlines() if (ROOT / path).exists() else []
        for page, span, number, label in targets[path]:
            dest = relocate(number, hunks)
            if (dest is None or not 1 <= dest <= len(new) or not 1 <= number <= len(old)
                    or old[number - 1] != new[dest - 1] or label not in new[dest - 1]):
                unresolved.append(f"Review changed target {path}:{number} ({label}) in {page.name}")
                continue
            if dest != number:
                edits[page].append((*span, str(dest)))
    return edits, unresolved


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base", help="revision with the same notes and working source links")
    parser.add_argument("--write", action="store_true", help="apply the proposed line changes")
    args = parser.parse_args()
    base = git("rev-parse", "--verify", "--end-of-options", args.base + "^{commit}").strip()
    edits, unresolved = plan(base)
    pages = {}
    for page, replacements in edits.items():
        text = page.read_text(encoding="utf-8")
        if text != git("show", f"{base}:{page.relative_to(ROOT).as_posix()}"):
            raise ValueError(f"{page.name} has changed since {base}. Review it manually.")
        for start, end, dest in sorted(replacements, reverse=True):
            text = text[:start] + dest + text[end:]
        pages[page] = text
        print(f"{page.name}: {len(replacements)}")
    if args.write:
        for page, text in pages.items():
            page.write_text(text, encoding="utf-8")
    print("Updated" if args.write else "Proposed", sum(map(len, edits.values())), "targets")
    if unresolved:
        raise SystemExit("\n".join(unresolved))


if __name__ == "__main__":
    main()
