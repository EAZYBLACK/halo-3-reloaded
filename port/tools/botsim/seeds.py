#!/usr/bin/env python3
"""Play many seeded all-bot matches and say whether one kind of bot really does better than another.

    python port/tools/botsim/seeds.py --exe A.exe --ab 2048              one match, two kinds of bot: the odd-numbered
                                                                         players have the behaviours in --ab off
    python port/tools/botsim/seeds.py --exe NEW.exe --other OLD.exe      two builds, the same seeds, side by side
    python port/tools/botsim/seeds.py --read runs/seeds                  only add up the logs already there

One match says little: the winner of a 40-kill game is mostly luck. So the kills of all the seeds are added up and
given with how far off chance alone would put them. "even" means the difference is no bigger than chance makes it.
Several matches run at a time (--jobs). What a seed does: repeat.py.
"""
import argparse
import math
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import analyze  # noqa: E402
import paths  # noqa: E402
import seeded  # noqa: E402

DEATH = re.compile(r"botsim E t=(\d+) p=(\d+) ev=death a=(-?\d+)")


def read(log):
    """One match: seconds played, kills and deaths by player, and what went wrong with walking."""
    matches = analyze.parse(log)
    if not matches:
        return None
    m = matches[0]
    sums = analyze.summarize(m)
    players = {p["p"] for p in sums["per_player"]}
    kills, deaths = dict.fromkeys(players, 0), dict.fromkeys(players, 0)
    alone = 0
    with open(log, errors="replace") as f:
        for t, p, by in DEATH.findall(f.read()):
            p, by = int(p), int(by)
            deaths[p] = deaths.get(p, 0) + 1
            if by in kills and by != p:
                kills[by] += 1
            else:
                alone += 1
    minutes = sums["bot_minutes"]
    stuck = {p: 0 for p in players}
    for e in m["E"]:
        if e["ev"] == "stuck":
            stuck[e["p"]] = stuck.get(e["p"], 0) + 1
    return {"seconds": sums["seconds"], "minutes": minutes, "kills": kills, "deaths": deaths, "alone": alone,
            "falls": sums["falls"], "stuck": stuck, "still": sums["still_pct"], "speed": sums["speed"],
            "cells": sums["cells_per_bot"]}


def against(a, b):
    """Two counts that would be equal if nothing but luck was at work: the share of a, and how sure that is."""
    n = a + b
    if not n:
        return "nothing to compare"
    share, off = 100.0 * a / n, 100.0 / math.sqrt(n)  # (two standard deviations of a fair coin thrown n times)
    verdict = "even" if abs(share - 50.0) <= off else "BETTER" if share > 50.0 else "WORSE"
    return "%d to %d: %.0f%%, chance is 50%% give or take %.0f -> %s" % (a, b, share, off, verdict)


def halves(rows):
    def total(key, odd):
        return sum(v for r in rows for p, v in r[key].items() if p % 2 == odd)
    print("  kills, with it (even players) against without (odd players)  %s" % against(total("kills", 0), total("kills", 1)))
    print("  deaths                                                       %d to %d" % (total("deaths", 0), total("deaths", 1)))
    print("  times stuck                                                  %d to %d" % (total("stuck", 0), total("stuck", 1)))


def table(rows):
    n, minutes = len(rows), sum(r["minutes"] for r in rows)

    def per_minute(value):
        return sum(value(r) for r in rows) / minutes
    return [("matches", "%d" % n), ("minutes of play, all matches", "%.0f" % (sum(r["seconds"] for r in rows) / 60.0)),
            ("kills by a player, each bot-minute", "%.2f" % per_minute(lambda r: sum(r["kills"].values()))),
            ("deaths with nobody to blame, each bot-minute", "%.3f" % per_minute(lambda r: r["alone"])),
            ("falls, each bot-minute", "%.3f" % per_minute(lambda r: r["falls"])),
            ("times stuck, each bot-minute", "%.3f" % per_minute(lambda r: sum(r["stuck"].values()))),
            ("standing still (not on purpose), % of the time", "%.1f" % (sum(r["still"] for r in rows) / n)),
            ("speed, world units a second", "%.2f" % (sum(r["speed"] for r in rows) / n)),
            ("map squares each bot saw", "%.1f" % (sum(r["cells"] for r in rows) / n))]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    seeded.arguments(ap)
    ap.add_argument("--other", default="", help="a second build, played over the same seeds")
    ap.add_argument("--ab", type=int, default=0, help="behaviours the odd-numbered players go without (see botsim.py)")
    ap.add_argument("--seeds", type=int, default=8, help="how many matches, from --seed up")
    ap.add_argument("--jobs", type=int, default=4, help="how many at a time")
    ap.add_argument("--read", default="", help="only add up the logs in this folder")
    ap.add_argument("--tag", default="seeds")
    args = ap.parse_args()
    out = args.read or os.path.join(paths.runs(), args.tag)
    if args.ab:
        args.set.append("HALO3_BOT_SIM_AB=%d" % args.ab)
    builds = [("new" if args.other else "bots", args.exe)] + ([("old", args.other)] if args.other else [])
    if args.read:
        logs = {name: [os.path.join(out, name, s, "game.log") for s in sorted(os.listdir(os.path.join(out, name)))]
                for name in ("new", "bots", "old") if os.path.isdir(os.path.join(out, name))}
    else:
        jobs = [(name, exe, seed) for seed in range(args.seed, args.seed + args.seeds) for name, exe in builds]
        logs = {name: [] for name, _ in builds}
        with ThreadPoolExecutor(args.jobs) as pool:
            for (name, _, _), log in zip(jobs, pool.map(lambda j: seeded.play(
                    args, j[1], j[2], os.path.join(out, j[0], "%03d" % j[2])), jobs)):
                logs[name].append(log)
    results = {name: [r for r in map(read, files) if r] for name, files in logs.items()}
    if not all(results.values()):
        print("no match to add up in %s" % out)
        return 1
    print()
    names = list(results)
    columns = [table(results[n]) for n in names]
    print("%-50s%s" % ("", "".join("%12s" % n for n in names)))
    for i, (what, _) in enumerate(columns[0]):
        print("%-50s%s" % (what, "".join("%12s" % c[i][1] for c in columns)))
    if args.ab or args.read:
        for n in names:
            print("\n%s:" % n)
            halves(results[n])
    return 0


if __name__ == "__main__":
    sys.exit(main())
