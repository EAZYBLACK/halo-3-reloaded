"""Explain each explosion in a captured HALO3_HITREG_TRACE=all host log. No network or game access."""
import argparse
from collections import Counter
from math import isfinite
from pathlib import Path

METRES = 3.048  # One world unit is ten feet.
NAMES = {
    "18": "Fuel rod gun", "19": "Missile pod", "20": "Rocket launcher", "21": "Spartan Laser", "22": "Brute Shot",
    "27": "Frag grenade", "28": "Plasma grenade", "29": "Spike grenade", "30": "Firebomb grenade", "39": "Banshee",
    "48": "Gauss turret", "49": "Wraith", "51": "Scorpion", "52": "Chopper", "53": "Hornet",
}


def explosions(lines):
    """The engine deals with one blast at a time, so player lines belong to the explosion line before them."""
    current = None
    for line in lines:
        _, marker, data = line.partition("hitreg ")
        fields = data.split()
        if not marker or not fields or fields[0] not in ("explosion", "explosion_player"):
            continue
        row = dict(item.split("=", 1) for item in fields[1:] if "=" in item)
        try:
            if fields[0] == "explosion":
                if current:
                    yield current
                current = None  # So a damaged line cannot leave the next players with the wrong explosion.
                current = dict(tick=int(row["tick"]), kind=row["kind"], owner=int(row["owner"]), players=[],
                               full=number(row["full"]), reach=number(row["reach"]), shake=number(row["shake"]))
            elif current and int(row["tick"]) == current["tick"]:
                current["players"].append(dict(
                    player=int(row["player"]), gap=number(row["gap"]), strength=number(row["strength"]),
                    cover=row["cover"] == "1", dead=row["dead"] == "1",
                    shield=[number(v) for v in row["shield"].split(",")],
                    body=[number(v) for v in row["body"].split(",")]))
        except (KeyError, ValueError):
            continue  # A cut-off or damaged line. The rest of the log is still good.
    if current:
        yield current


def number(text):
    value = float(text)
    if not isfinite(value):
        raise ValueError(text)
    return value


def outcome(blast, victim):
    """What happened to one player, in the order the engine decides it."""
    if victim["body"][0] <= 0:
        return "already dead"
    if victim["dead"]:
        return "killed"
    if victim["shield"][1] < victim["shield"][0] or victim["body"][1] < victim["body"][0]:
        return "hurt"
    if victim["strength"] <= 0:
        return "too far"
    return "saved by cover" if victim["cover"] else "in reach, unhurt"


def describe(blast, victim):
    result = outcome(blast, victim)
    where = f"{victim['gap'] * METRES:4.1f} m away"
    if result in ("killed", "hurt"):
        change = ", ".join(f"{name} {100 * a:.0f}% to {100 * max(0, b):.0f}%" for name, (a, b) in (
            ("shield", victim["shield"]), ("health", victim["body"])) if a != b)
        return f"{where}  {result.upper()}  {change}"
    why = {"too far": f"TOO FAR  this blast hurts out to {blast['reach'] * METRES:.1f} m",
           "saved by cover": "SAVED BY COVER  something solid was between the blast and the middle of the body",
           "in reach, unhurt": "IN REACH, UNHURT  a teammate, or protected"}
    return f"{where}  {why.get(result, result.upper())}"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--player", type=int, help="only explosions caused by this player number")
    parser.add_argument("--totals", action="store_true", help="leave out the explosion by explosion list")
    args = parser.parse_args()
    with args.log.open("rb") as raw:
        encoding = "utf-16" if raw.read(2) in (b"\xff\xfe", b"\xfe\xff") else "utf-8-sig"
    totals, found = Counter(), False
    with args.log.open(encoding=encoding, errors="replace") as stream:
        for blast in explosions(stream):
            if args.player is not None and blast["owner"] != args.player:
                continue
            found = True
            name = NAMES.get(blast["kind"], "Explosion")
            victims = [v for v in blast["players"] if outcome(blast, v) != "already dead"]
            for v in victims:
                totals[name, outcome(blast, v)] += 1
            if not args.totals and victims:
                owner = "nobody" if blast["owner"] == 65535 else f"player {blast['owner']}"
                print(f"{blast['tick'] // 1800}:{blast['tick'] % 1800 / 30:04.1f}  {name}, {owner}")
                for v in sorted(victims, key=lambda v: v["gap"]):
                    print(f"    player {v['player']:<2} {describe(blast, v)}")
    if not found:
        parser.error("No explosions found. Host the match with HALO3_HITREG_TRACE=all set before the game starts.")
    print("\nTotals, one for each player an explosion reached")
    for (name, result), count in sorted(totals.items()):
        print(f"{name:16} {count:6}  {result}")


if __name__ == "__main__":
    main()
