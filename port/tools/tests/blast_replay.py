"""Fly explosive rounds through the engine's flight, cover and area damage code.

With no arguments, check the blast rules in a made-up room. No game files are needed.
With --maps and recordings from a hosting PC, replay its player's rockets and Brute Shot
rounds over the real static map, and compare the damage with what the recording saw.
Vehicles, crates and placed Forge pieces are not in that mesh. Nothing leaves this PC.
"""
import argparse
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
import gzip
import math
from pathlib import Path
from statistics import median
import subprocess
import sys
import tempfile

import projectile_flight
from source_fixture import HERE, compile_fixture

sys.path[:0] = [str(HERE.parent), str(HERE.parent / "botsim")]
from explosions import METRES, describe, explosions, outcome

SHOOTER = 99  # Matches blast_replay.cpp. A round ignores the player who fired it, and its blast does not.
# kind, full, reach, core, shake, spike | lower, upper, spike bonus, armour, shield, health |
# flags, first and last speed, start, span, gravity, range, slowest, radius
ROCKET = "20 .9 2 .5 10 .15 80 240 200 .5 70 45 340 8 16 0 30 0 175 0 .1"
BODY = ".725 .5 .175"
STAND = .62


def square(*corners):
    return "4 " + " ".join(f"{v:g}" for p in corners for v in p) + "\n"


def wall(x, bottom, top):
    return square((x, -4, bottom), (x, 4, bottom), (x, 4, top), (x, -4, top))


FLOOR = square((-40, -40, 0), (40, -40, 0), (40, 40, 0), (-40, 40, 0))


def run(exe, weapon, mesh, shots, trace=False):
    """shots: (id, tick, eye, yaw, pitch, forward speed, {slot: (shield, health, [(tick, x, y, z, crouched)])})"""
    rows = [weapon, BODY, mesh + "0"]
    for key, tick, eye, yaw, pitch, push, players in shots:
        rows.append(f"{key} {tick} {eye[0]:.5f} {eye[1]:.5f} {eye[2]:.5f} {yaw:.6f} {pitch:.6f} {push:.5f} {len(players)}")
        for slot, (shield, health, path) in players.items():
            rows.append(f"{slot} {len(path)} {shield:.5f} {health:.5f} " + " ".join(
                f"{t} {x:.4f} {y:.4f} {z:.4f} {int(c)}" for t, x, y, z, c in path))
    done = subprocess.run([str(exe), *(["trace"] if trace else [])], input="\n".join(rows).encode() + b"\n",
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=True)
    result = {}
    for line in done.stdout.decode().splitlines():
        w = line.split()
        if len(w) == 2:
            result[int(w[1])] = None  # Still flying after three seconds.
            continue
        people = {}
        for i in range(7, len(w), 8):
            slot, gap, strength, cover, close, seen, shield, health = w[i:i+8]
            people[int(slot)] = dict(gap=float(gap), strength=float(strength), cover=cover == "1", close=close == "1",
                                     head=bool(int(seen) & 2), feet=bool(int(seen) & 1), left=(float(shield), float(health)))
        result[int(w[1])] = dict(ticks=int(w[2]), struck=int(w[3]), at=tuple(map(float, w[4:7])), players=people)
    return result, done.stderr.decode()


def still(x, shield=1, health=1, y=0, z=0):
    return shield, health, [(t, x, y, z, False) for t in range(-3, 130, 3)]


def drop(key, people, height=1.5, x=0):
    """Fire straight down from `height`, so the blast is at the foot of (x, 0)."""
    return key, 0, (x, 0, height), 0, -math.pi / 2, 0, people


def lost(player, shield=1, health=1):
    return 70 * (shield - player["left"][0]) + 45 * (health - player["left"][1])


def check_rules(exe):
    # The blast is on the floor at the origin. The nearest part of a standing player is the bottom of the capsule.
    def reach(gap):
        return math.sqrt((gap + .175)**2 - .175**2)

    gaps = [.1, .2, .5, .89, .95, .99, 1.25, 1.59, 1.65, 1.99, 2.02, 2.2, 3, 9.9]
    out, log = run(exe, ROCKET, FLOOR, [drop(i, {3: still(reach(g))}) for i, g in enumerate(gaps)], trace=True)
    for i, gap in enumerate(gaps):
        p = out[i]["players"][3]
        assert abs(p["gap"] - gap) < .003, (gap, p)
        strength = min(1, max(0, 1 - (gap - .9) / 1.1))
        expected = .5 * (80 + 160 * strength + 200 * (gap < .15)) if strength else 0
        assert abs(lost(p) - expected) < .3, (gap, lost(p), expected)
        assert p["close"] == (gap < .15)  # the extra damage of a near-direct hit
        assert (p["left"][1] <= 0) == (gap < .965)  # a full-shield kill
        assert (p["left"][0] <= 0) == (gap < 1.59)  # shields gone
    # The same shots through the game's own log lines and the reader players use.
    told = list(explosions(log.splitlines()))
    assert len(told) == len(gaps) and all(len(b["players"]) == 1 for b in told)
    assert [outcome(b, b["players"][0]) for b in told] == ["killed"] * 5 + ["hurt"] * 5 + ["too far"] * 4
    assert "6.1 m" in describe(told[-1], told[-1]["players"][0])

    # Weak players die further out: no shield within 1.94 units, still nothing at all beyond the reach.
    out, _ = run(exe, ROCKET, FLOOR, [drop(i, {3: still(reach(g), 0)}) for i, g in enumerate((1.9, 1.96, 2.02))])
    assert [lost(out[i]["players"][3], 0) for i in range(3)] == sorted((lost(out[i]["players"][3], 0) for i in range(3)), reverse=True)
    assert out[0]["players"][3]["left"][1] <= 0 < out[1]["players"][3]["left"][1] and out[2]["players"][3]["left"][1] == 1


def check_cover(exe):
    near = {3: still(1.2)}
    def shot(mesh, trace=False):
        out, log = run(exe, ROCKET, FLOOR + mesh, [drop(0, near)], trace)
        return out[0]["players"][3], log

    clear, _ = shot("")
    full = lost(clear)
    behind, log = shot(wall(.7, 0, 2), trace=True)
    assert behind["cover"] and not lost(behind) and not behind["head"] and not behind["feet"]
    blast, = explosions(log.splitlines())
    assert outcome(blast, blast["players"][0]) == "saved by cover"
    # A low wall does not help: the engine also looks from half a unit above the blast.
    low, _ = shot(wall(.7, 0, .3))
    assert not low["cover"] and lost(low) == full
    # Feet in plain view, the middle of the body hidden: no damage at all.
    legs, _ = shot(wall(.7, .12, 3))
    assert legs["cover"] and legs["feet"] and not lost(legs)
    # The middle of the body in view, the feet hidden: full damage, never a share of it.
    half, _ = shot(wall(1, 0, .34))
    assert not half["cover"] and not half["feet"] and lost(half) == full


def check_reader():
    head = "port: hitreg explosion tick=1845 kind=27 owner=65535 at=0,0,0 full=0.5 reach=1.75 shake=8"
    line = "hitreg explosion_player tick=1845 player=4 gap=1 strength=0.6 close=0 cover=0 dead=0 shield={} body={}"
    told = list(explosions([
        "unrelated", line.format("1,1", "1,1"), head,          # a player line before any explosion is left out
        line.format("1,0.2", "1,1"), line.format("1,1", "1,1"), line.format("0,0", "0,0"),
        line.format("1,nan", "1,1"), line.format("1,1", "1,"), line[:60],
        line.format("1,0", "1,1").replace("tick=1845", "tick=1846"),
        head.replace("reach=1.75", "reach="), head]))
    assert [outcome(told[0], v) for v in told[0]["players"]] == ["hurt", "in reach, unhurt", "already dead"]
    assert len(told) == 2 and not told[1]["players"]


def check_flight(exe):
    aim = lambda push: (int(push * 100), 0, (0, 0, STAND), 0, 0, push, {SHOOTER: still(0)})
    out, _ = run(exe, ROCKET, FLOOR + wall(12, 0, 3), [aim(0), aim(2.25)])
    standing, running = out[0]["ticks"], out[225]["ticks"]
    assert running < standing * .87, (standing, running)
    # A rocket is wider than its path. One that only brushes past still counts as touching, at no distance at all.
    # The shooter can still be caught by the blast.
    out, _ = run(exe, ROCKET, FLOOR, [(0, 0, (0, 0, STAND - .1), 0, 0, 0, {SHOOTER: still(0), 3: still(1.4, y=.22)})])
    assert out[0]["struck"] == 3 and out[0]["players"][3]["gap"] == 0 and out[0]["players"][3]["left"][1] <= 0
    assert 0 < lost(out[0]["players"][SHOOTER]) < 115
    return standing, running


# ---- Recordings ----

def weapons(path):
    """The two explosives whose rounds simply go off on contact, with their numbers from a local map."""
    from weapon_inventory import inventory
    from weapon_replay import reference

    class One:
        def glob(self, _):
            return [path]

    result = {}
    for _, kind, _, c, d, indices in inventory(One()):
        if kind != b"proj":
            continue
        report = c.read(d + 0x1a8, 1)[0]
        j = reference(c, indices, d + 0x164)
        if report not in (20, 22) or not j or report in result:
            continue
        inner, outer = c.unpack(j, "2f")
        core, lower, upper, _ = c.unpack(j + 24, "4f")
        shake, _, spike, bump = c.unpack(j + 104, "4f")
        flags, = c.unpack(d + 0xf8, "I")
        radius, = c.unpack(d + 0x100, "f")
        slowest, reach = c.unpack(d + 0x114, "2f")
        gravity, = c.unpack(d + 0x224, "f")
        first, last = c.unpack(d + 0x23c, "2f")
        start, end = c.unpack(d + 0x258, "2f")
        # Both explosives share one row of the armour table against Spartans and Elites: half on shields and body.
        result[report] = (f"{report} {inner} {outer} {core} {shake} {spike} {lower} {upper} {bump} .5 70 45 "
                          f"{flags:x} {first} {last} {start} {max(end - start, .001)} {gravity} {reach} {slowest} {radius}")
    return result


def rounds(path):
    """The recording player's own explosive rounds, with everyone's path for the next three seconds."""
    from hit_evidence import BREC
    from recording_trace import baseline
    raw = path.read_bytes()
    raw = gzip.decompress(raw) if path.suffix == ".gz" else raw
    h = BREC.unpack_from(raw)
    if not h[9]:
        return h[3], []  # Only the hosting PC sees where everyone really was.
    me, own, world, shots = h[12], {}, [], []
    for kind, row, others in baseline(raw):
        if kind == 1:
            own[row[3]] = row
        elif kind == 2:
            world.append((row[3], others))
        elif kind == 5 and row[1] == me and row[6] in (20, 22) and not row[2] & 16:
            shots.append(row)
    result, first = [], 0
    for shot in sorted(shots, key=lambda row: row[4]):
        tick = shot[4]
        eye = own.get(tick - 1)
        if not eye or eye[1] & 2:
            continue
        while first < len(world) and world[first][0] < tick - 6:
            first += 1
        paths, enemies = defaultdict(list), set()
        for when, others in world[first:]:
            if when > tick + 93:
                break
            for o in others:
                if not o[1] & 4:
                    paths[o[0]].append((when, *(v / 50 for v in o[2:5]), bool(o[1] & 8), o[7] / 255, o[8] / 255))
                    if o[1] & 1:
                        enemies.add(o[0])
        paths[SHOOTER] = [(t, *r[4:7], bool(r[1] & 4), r[21] / 255, r[22] / 255)
                          for t in range(tick - 6, tick + 94) if (r := own.get(t)) and t % 3 == 0]
        result.append((shot, eye, dict(paths), enemies))
    return h[3], result


def replay(exe, weapon, mesh, found):
    shots = []
    for i, (shot, eye, paths, _) in enumerate(found):
        yaw, pitch = eye[10], eye[11]
        aim = math.cos(yaw) * math.cos(pitch), math.sin(yaw) * math.cos(pitch), math.sin(pitch)
        push = max(0, sum(a * v for a, v in zip(aim, eye[7:10])))
        at = eye[4], eye[5], eye[6] + (.45 if eye[1] & 4 else STAND)
        shots.append((i, shot[4] - 2, at, yaw, pitch, push,
                      {slot: (1, 1, [p[:5] for p in path]) for slot, path in paths.items()}))
    return run(exe, weapon, mesh, shots)[0]


def observed(path, tick):
    """Points of shield and health just before and after a blast. A path that stops there is a death."""
    before = after = None
    for p in path:
        if p[0] <= tick:
            before = p
        elif after is None:
            after = p
    if before is None or tick - before[0] > 4:
        return None
    start = 70 * before[5] + 45 * before[6]
    if after is None or after[0] - tick > 4:
        return start, 0
    return start, 70 * after[5] + 45 * after[6]


def mesh_of(path):
    from collision_map import polygons
    return "".join(f"{len(poly)} " + " ".join(f"{v:.6g}" for p in poly for v in p) + "\n" for poly in polygons(path))


def replay_map(job):
    exe, path, found = job
    mesh = mesh_of(path)
    return [(kind, float(weapon.split()[2]), mine, replay(exe, weapon, mesh, mine))
            for kind, weapon in weapons(path).items() if (mine := [f for f in found if f[0][6] == kind])]


def recordings(exe, folders, files, workers):
    from collision_map import Cache
    by_map = defaultdict(list)
    with ProcessPoolExecutor(workers) as pool:
        for level, found in pool.map(rounds, files, chunksize=8):
            by_map[level] += found
    maps = {}
    for folder in folders:
        for path in sorted(folder.glob("*.map")):
            if by_map.keys() - maps.keys():
                with path.open("rb") as stream:
                    try:
                        level = Cache(stream).map_id
                    except (ValueError, IndexError):
                        continue  # A shared cache, or a map in another layout.
                if level in by_map:
                    maps.setdefault(level, path)
    count, real, predicted = Counter(), defaultdict(list), defaultdict(list)
    count["map not available"] = sum(len(found) for level, found in by_map.items() if level not in maps)
    jobs = [(exe, maps[level], found) for level, found in sorted(by_map.items()) if found and level in maps]
    with ProcessPoolExecutor(workers) as pool:
        replayed = [row for rows in pool.map(replay_map, jobs) for row in rows]
    for kind, reach, mine, results in replayed:
        for i, result in results.items():
            shot, _, paths, enemies = mine[i]
            count[kind, "rounds"] += 1
            if not result:
                continue
            landed = shot[2] & 1
            if landed and abs(shot[12] - result["ticks"] + 2) > 2:
                count[kind, "went off at another time (something that is not in the map mesh)"] += 1
                continue
            tick = shot[4] + (shot[12] if landed else result["ticks"] - 2)
            hurt = False
            for slot in enemies & result["players"].keys():
                p = result["players"][slot]
                seen = observed(paths[slot], tick)
                if p["strength"] <= 0 or not seen:
                    continue
                took = seen[0] - seen[1]
                if p["cover"]:
                    count[kind, "behind cover, " + ("yet hurt" if took > 1.5 else "and unhurt")] += 1
                    continue
                hurt = True
                expected = min(seen[0], 115 - 70 * p["left"][0] - 45 * p["left"][1])
                if p["gap"] < reach - .1:
                    count[kind, "in reach and clear, " + ("hurt" if took > 1.5 else "yet unhurt")] += 1
                band = int(p["gap"] * 4) / 4
                real[kind, band].append(took)
                predicted[kind, band].append(expected)
            if landed and shot[2] & 2:
                count[kind, "counted as a hit, and " + ("hurt someone" if hurt else "hurt nobody")] += 1
    for (kind, what), n in sorted((k, n) for k, n in count.items() if isinstance(k, tuple)):
        print(f"{'Rocket' if kind == 20 else 'Brute Shot':10} {n:6}  {what}")
    if count["map not available"]:
        print(f"{count['map not available']} rounds left out: map not available")
    print("\nTypical damage, out of 115\n                from the body    players    recorded    replayed")
    for kind, band in sorted(real):
        print(f"{'Rocket' if kind == 20 else 'Brute Shot':10} {band * METRES:5.1f} to {(band + .25) * METRES:.1f} m "
              f"{len(real[kind, band]):11} {median(real[kind, band]):11.0f} {median(predicted[kind, band]):11.0f}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--maps", type=Path, action="append", help="folder of local, unmodified multiplayer maps")
    parser.add_argument("recordings", type=Path, nargs="*", help=".rec or .rec.gz files from hosting PCs, or a folder")
    parser.add_argument("--workers", type=int, default=2, help="processes used to read recordings and maps")
    args = parser.parse_args()
    if bool(args.maps) != bool(args.recordings):
        parser.error("--maps and recordings go together")
    with tempfile.TemporaryDirectory() as folder:
        exe = compile_fixture("blast_replay.cpp", Path(folder), projectile_flight.declarations(), ("-O2",))
        check_reader()
        check_rules(exe)
        check_cover(exe)
        standing, running = check_flight(exe)
        print(f"Blast reach, cover, damage and log checks passed. Rocket to a wall 12 units off: "
              f"{standing} ticks standing, {running} running forward")
        if args.recordings:
            files = [f for path in args.recordings for f in (sorted(path.glob("*.rec*")) if path.is_dir() else [path])
                     if f.suffix in (".rec", ".gz")]
            recordings(exe, args.maps, files, args.workers)


if __name__ == "__main__":
    main()
