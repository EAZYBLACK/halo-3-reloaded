#!/usr/bin/env python3
"""Play the same all-bot match again and compare, tick by tick.

    python port/tools/botsim/repeat.py --exe A.exe                      one build twice: does it repeat itself?
    python port/tools/botsim/repeat.py --exe A.exe --other B.exe        two builds: do they play alike?
    python port/tools/botsim/repeat.py --read one/game.log two/game.log only compare two logs

HALO3_BOT_SIM_SEED fixes the dice of the game and of the bots, and the bots start from the map that ships with the
game. The game's simulation has no other source of chance, so one build plays one seed the same way every time. Each
tick's "botsim SUM" line sums up the match (the game's dice, every player's body), what the bots pressed and the bots'
dice. The first line that differs says where two runs part, and which of the four parted first.

For a change that must not alter how bots play: old build against new, no line may differ. For one that should:
the matches part at the first changed decision, so compare results over many seeds instead (seeds.py).
No window, no sound, no network, its own data folder. The runs go side by side.
"""
import argparse
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import paths  # noqa: E402
import seeded  # noqa: E402

SUM = re.compile(rb"botsim SUM t=(\d+) game=(\w+) bodies=(\w+) input=(\w+) dice=(\w+)")
PARTS = ("the game's dice", "the players' bodies", "what the bots pressed", "the bots' dice")


def sums(path):
    with open(path, "rb") as f:
        return [m.groups() for m in SUM.finditer(f.read())]


def compare(one, two):
    a, b = sums(one), sums(two)
    if not a or not b:
        print("no match to compare in %s" % (one if not a else two))
        return False
    n = min(len(a), len(b))
    for i in range(n):
        if a[i] != b[i]:
            if a[i][0] != b[i][0]:
                print("DIFFERENT: line %d is tick %d in one and %d in the other" % (i, int(a[i][0]), int(b[i][0])))
            else:
                parted = [p for p, x, y in zip(PARTS, a[i][1:], b[i][1:]) if x != y]
                print("DIFFERENT from tick %d (%.1f s in): %s" % (int(a[i][0]), int(a[i][0]) / 30.0, ", ".join(parted)))
            return False
    print("THE SAME for %d ticks (%.0f s of play)%s" % (n, n / 30.0, "" if len(a) == len(b) else
          ", then one run was stopped earlier (%d and %d ticks)" % (len(a), len(b))))
    return n > 900


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    seeded.arguments(ap)
    ap.add_argument("--other", default="", help="the second build (default: the first one again)")
    ap.add_argument("--read", nargs=2, metavar="LOG", help="only compare these two logs")
    ap.add_argument("--tag", default="repeat")
    args = ap.parse_args()
    if args.read:
        return 0 if compare(*args.read) else 1
    out = os.path.join(paths.runs(), args.tag)
    jobs = [(args.exe, os.path.join(out, "one")), (args.other or args.exe, os.path.join(out, "two"))]
    with ThreadPoolExecutor(2) as pool:
        logs = list(pool.map(lambda j: seeded.play(args, j[0], args.seed, j[1]), jobs))
    return 0 if compare(*logs) else 1


if __name__ == "__main__":
    sys.exit(main())
