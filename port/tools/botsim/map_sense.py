"""Learn Slayer ground preferences from local, authoritative BREC recordings.

Only quantised statistics with support from multiple players leave the trainer.
One recording at a time. No path, account identifier or trajectory in the model.
"""
import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass, field
import gzip
import json
import math
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from recording_trace import BREC, baseline

SLAYER = 2
WINDOW = 120  # four seconds at 30 Hz


def cell(pos):
    return (math.floor(pos[0] / 5), math.floor(pos[1] / 5), math.floor(pos[2] / 1.5))


@dataclass
class Visit:
    where: tuple
    weapon: int
    tick: int
    kills: int
    outcome: int = 0


def bot_pos(o):
    return o[2] / 50, o[3] / 50, o[4] / 50


def note_move(counts, start, end):
    a, b = cell(start), cell(end)
    if a != b and math.dist(start, end) <= 7:
        counts[a, b] += 1


class SightBreaks:
    """Validation only. Approximate the last report from the recording's sight bit
    and the opposing bot's facing. No new sighting for the next two seconds.
    """
    def __init__(self):
        self.last = {}
        self.tick = -1
        self.moves = Counter()

    def step(self, tick, pos, others):
        if tick != self.tick + 3:
            self.last.clear()
        self.tick = tick
        present = set()
        counted = False
        for o in others:
            if o[1] & 69 != 65:
                continue
            slot = o[0]
            present.add(slot)
            if o[1] & 2:
                yaw = math.atan2(pos[1] - o[3]/50, pos[0] - o[2]/50)
                error = math.remainder(yaw - o[5] * math.pi / 127, math.tau)
                if abs(error) <= 1.45:
                    self.last[slot] = tick, pos
                else:
                    self.last.pop(slot, None)
            elif slot in self.last and tick == self.last[slot][0] + 60:
                _, start = self.last.pop(slot)
                if not counted:
                    note_move(self.moves, start, pos)
                    counted = True
        for absent in self.last.keys() - present:
            del self.last[absent]


def observe(records):
    """Start the clock before a fight. Don't label a clipped window a loss."""
    visits = []
    human, bots = Counter(), Counter()
    moves, reference = Counter(), Counter()
    lost = SightBreaks()
    sample = None
    serial = 0
    pending = last = None
    born = hurt = fired = 0
    next_visit = next_pair = 0
    bot_match = False
    activity = 0
    for kind, row, others in records:
        if kind == 3:
            event, tick = row[1], row[4]
            if event == 3:
                hurt = tick
            elif event in (1, 2):
                if event == 2 and pending and last and tick == last[3] + 1:
                    if pending.outcome == 0:
                        pending.outcome = -1
                    visits.append(pending)
                born = tick
                sample = pending = last = None
                lost.last.clear()
        if kind == 1:
            tick = row[3]
            if last and tick != last[3] + 1:
                sample = pending = None
                born = tick
                lost.last.clear()
            if row[1] & 2:
                sample = None
                lost.last.clear()
            last = row
            if row[14] or row[15]:
                fired = tick
                activity += 1
            if pending:
                if row[1] & 2 or row[-1] < pending.kills:
                    pending = None
                elif row[-1] > pending.kills:
                    pending.outcome = 1
                if pending and tick >= pending.tick + WINDOW:
                    visits.append(pending)
                    pending = None
        if kind != 2 or not last or last[3] != row[3] or last[1] & 2:
            continue
        tick = row[3]
        if tick - born >= 30:
            lost.step(tick, last[4:7], others)
        # From a given cell, where does a player who moves on stand two
        # seconds later? Follow one opposing bot for an equal-budget baseline.
        if sample:
            end, start, opponent, origin = sample
            target = next((o for o in others if o[0] == opponent and o[1] & 69 == 65), None)
            if not target:
                opponent = -1
            if tick == end:
                note_move(moves, start, last[4:7])
                if target:
                    note_move(reference, origin, bot_pos(target))
            sample = (end, start, opponent, origin) if tick < end else None
        if tick - born < 30 or (tick < next_pair and tick < next_visit):
            continue
        enemies = [o for o in others if (o[1] & 69) == 65]
        if not enemies:
            continue
        bot_match = True
        # Give the human and the opposing bots equal total weight at each instant.
        if tick >= next_pair:
            human[cell(last[4:7])] += 1
            for o in enemies:
                bots[cell(bot_pos(o))] += 1 / len(enemies)
            peer = enemies[serial % len(enemies)]
            serial += 1
            sample = (tick + 60, last[4:7], peer[0], bot_pos(peer))
            next_pair = tick + 90
        if (tick >= next_visit and last[1] & 1 and last[21] >= 180 and last[23] != 65535
                and tick - max(hurt, fired) >= 18 and not any(o[1] & 3 == 3 for o in others)):
            pending = Visit(cell(last[4:7]), last[23], tick, last[-1])
            next_visit = tick + WINDOW
    if not bot_match or activity < 15:
        return [], Counter(), Counter(), Counter(), Counter(), Counter()
    return visits, human, bots, moves, reference, lost.moves


@dataclass
class Stats:
    n: int = 0
    residual: float = 0.
    people: int = 0
    bots: float = 0.
    moves: Counter = field(default_factory=Counter)
    reference: Counter = field(default_factory=Counter)
    lost: Counter = field(default_factory=Counter)


def collect(root, versions, before=None):
    data = defaultdict(lambda: defaultdict(lambda: defaultdict(Stats)))
    counts = Counter()
    identities = set()
    for path in sorted((root / "recordings").glob("*.meta.json")):
        meta = json.loads(path.read_bytes())
        version = meta["client"]["version"]
        if before and meta["receivedAt"][:19] >= before:
            continue
        if version not in versions or not meta["authority"] or meta["engine"] != SLAYER:
            continue
        owner = meta["playerHash"]
        if not owner:
            raise ValueError("Missing host identity for grouped validation")
        key = (meta["mapId"], meta["layoutHash"], int(meta["teamGame"]))
        match = owner, meta["started"], key
        if match in identities:
            counts["duplicates"] += 1
            continue
        with gzip.open(path.with_suffix("").with_suffix(".rec.gz")) as stream:
            raw = stream.read((8 << 20) + 1)
        if not BREC.size <= len(raw) <= 8 << 20:
            raise ValueError("Unexpected BREC size")
        h = BREC.unpack_from(raw)
        if (h[3], h[4], h[8]) != key or h[5] != SLAYER or not h[9]:
            raise ValueError("Metadata mismatch")
        visits, human, bots, moves, reference, lost = observe(baseline(raw, require_first=True))
        del raw
        identities.add(match)
        if not human:
            counts["inactive"] += 1
            continue
        counts["matches"] += 1
        cells = data[key][owner]
        for loc, n in human.items():
            cells[loc].people += n
        for loc, n in bots.items():
            cells[loc].bots += n
        for (loc, end), n in moves.items():
            cells[loc].moves[end] += n
            counts["moves"] += n
        for (loc, end), n in reference.items():
            cells[loc].reference[end] += n
        for (loc, end), n in lost.items():
            cells[loc].lost[end] += n
            counts["lost"] += n
        # Match and weapon fixed effects. A good aimer on a good kit is their
        # own reference. Never compare the K/D of different people directly.
        kits = defaultdict(list)
        for v in visits:
            kits[v.weapon].append(v)
        for group in kits.values():
            if len(group) < 4:
                continue
            avg = sum(v.outcome for v in group) / len(group)
            for v in group:
                s = cells[v.where]
                s.n += 1
                s.residual += v.outcome - avg
                counts["visits"] += 1
                counts["results", v.outcome] += 1
    print("Inputs", versions, len(data), "layouts by team setting,",
          len({h for d in data.values() for h in d}), "hosts", dict(counts))
    return data


class Routes:
    def __init__(self):
        self.weight = Counter()
        self.support = Counter()

    def add(self, counts):
        scale = min(1., 12 / max(1, sum(counts.values())))
        for target, n in counts.items():
            self.weight[target] += n * scale
            self.support[target] += 1

    def best(self):
        total = sum(self.weight.values())
        if total < 12:
            return None
        end = max(sorted(self.weight), key=self.weight.get)
        if self.support[end] < 3:
            return None
        return end, round(100 * self.weight[end] / (total + 8))


@dataclass
class Prediction:
    value: int = 0
    traffic: int = 0
    move: tuple = None
    reference: tuple = None


@dataclass
class CellFit:
    visitors: int = 0
    visits: int = 0
    net: float = 0.
    players: int = 0
    human: float = 0.
    bots: float = 0.
    moves: Routes = field(default_factory=Routes)
    reference: Routes = field(default_factory=Routes)

    def add(self, host):
        self.moves.add(host.moves)
        self.reference.add(host.reference)
        if host.n:
            self.visitors += 1
            weight = min(host.n, 8)
            self.visits += weight
            self.net += weight * host.residual / host.n
        n = host.people + host.bots
        if n:
            self.players += host.people > 0
            weight = min(1., 24 / n)
            self.human += host.people * weight
            self.bots += host.bots * weight


def train(data, omit=None):
    """Shrink sparse estimates and cap each contributor in each part of a map.

    The occupancy score estimates human vs bot frequency with 24 balanced
    pseudo-observations. Four-second results are much noisier. Treat the
    equivalent of 144 additional visits as neutral on the match/weapon scale.
    """
    maps = {}
    for key, hosts in sorted(data.items()):
        if len(hosts) - int(omit in hosts) < 3:
            continue
        stats = defaultdict(CellFit)
        for who, cells in sorted(hosts.items()):
            if who == omit:
                continue
            for p, s in cells.items():
                stats[p].add(s)
        rows = {}
        for p, fit in sorted(stats.items()):
            value = 0
            if fit.visitors >= 3 and fit.visits >= 12:
                value = round(1000 * fit.net / (fit.visits + 144))
                value = min(40, max(-40, value))
            traffic = 0
            if fit.players >= 3 and fit.human + fit.bots >= 18:
                traffic = round(100 * (fit.human - fit.bots) / (fit.human + fit.bots + 24))
                traffic = min(45, max(-45, traffic))
            move, other = fit.moves.best(), fit.reference.best()
            if value or traffic or move:
                rows[p] = Prediction(value, traffic, move, other)
        if rows:
            maps[key] = rows
    return maps


def measure(rows, cells):
    """Score the quantised table, with zero change for unsupported locations."""
    out = Counter()
    for p, s in cells.items():
        row = rows.get(p, Prediction())
        value, traffic = row.value, row.traffic
        if row.move:
            out["moves"] += sum(s.moves.values())
            out["correct_move"] += s.moves[row.move[0]]
            if row.reference:
                out["paired"] += sum(s.moves.values())
                out["human_pick"] += s.moves[row.move[0]]
                out["bot_pick"] += s.moves[row.reference[0]]
                out["lost"] += sum(s.lost.values())
                out["lost_human_pick"] += s.lost[row.move[0]]
                out["lost_bot_pick"] += s.lost[row.reference[0]]
        if value and s.n:
            # Reduction in squared error vs the zero residual prediction.
            pred = value / 1000
            out["value_gain"] += 2 * pred * s.residual - s.n * pred**2
            out["value_count"] += s.n
            sign = "upper" if value > 0 else "lower"
            out[sign] += s.n
            out[sign + "_reward"] += s.residual
        if traffic:
            # Log likelihood gain over a coin flip at equal class weight.
            pr = traffic / 100
            out["traffic_gain"] += s.people * math.log1p(pr) + s.bots * math.log1p(-pr)
            out["traffic_count"] += s.people + s.bots
            out["correct"] += s.people if traffic > 0 else s.bots
            sign = "popular" if traffic > 0 else "unpopular"
            out[sign] += s.n
            out[sign + "_reward"] += s.residual
    return out


def evaluate(fit, check=None):
    """Leave out all matches of the same host together, or hold out a whole build."""
    valid = check if check is not None else fit
    model = train(fit)
    result = Counter()
    for owner in sorted({h for d in valid.values() for h in d}):
        fold = model if check is not None else train(fit, omit=owner)
        test = Counter()
        for k, d in valid.items():
            if owner in d:
                test.update(measure(fold.get(k, {}), d[owner]))
        for name in ("value", "traffic"):
            if test[name + "_count"] >= 10:
                test[name + "_hosts"] += 1
                test[name + "_better"] += int(test[name + "_gain"] > 0)
        if test["paired"] >= 10:
            test["route_hosts"] += 1
            test["route_better"] += int(test["human_pick"] > test["bot_pick"])
            test["route_worse"] += int(test["human_pick"] < test["bot_pick"])
        if test["lost"] >= 10:
            result["lost_hosts"] += 1
            result["lost_better"] += int(test["lost_human_pick"] > test["lost_bot_pick"])
            result["lost_worse"] += int(test["lost_human_pick"] < test["lost_bot_pick"])
        result.update(test)
    print("Later build" if check is not None else "Unseen hosts",
          {k: round(result[k], 6) for k in sorted(result)})
    return result


def render(model, use_moves):
    """Sorted by map, exact layout, team setting and discrete floor cell."""
    lines = ["// Generated by port/tools/botsim/map_sense.py. Slayer only.",
             "static const s_slayer_cell k_slayer_cells[] = {"]
    index = []
    count = 0
    for (level, layout, team), rows in sorted(model.items()):
        first = count
        for point, row in sorted(rows.items()):
            if not row.traffic and not (use_moves and row.move):
                continue
            x, y, z = point
            (a, b, c), strength = row.move if use_moves and row.move else ((0, 0, 0), 0)
            if max(map(abs, (x, y, z, a, b, c))) > 32767:
                raise ValueError("Invalid cell")
            lines.append(f"    {{ {{ {x}, {y}, {z} }}, {{ {a}, {b}, {c} }}, {row.traffic}, {strength} }},")
            count += 1
        if count > first:
            index.append(f"    {{ {level}, 0x{layout:08x}u, {team}, {first}, {count-first} }},")
    if not index:
        raise ValueError("No supported cells")
    return "\n".join(lines + ["};", "static const s_slayer_table k_slayer_tables[] = {"] + index + ["};", ""])


def supported_routes(stats):
    return (stats["paired"] >= 100 and stats["human_pick"] > stats["bot_pick"]
            and stats["lost"] >= 50 and stats["lost_human_pick"] > stats["lost_bot_pick"])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path)
    parser.add_argument("--train", nargs="+", required=True)
    parser.add_argument("--check", required=True)
    parser.add_argument("--before", help="Exclusive UTC upload cutoff (YYYY-MM-DDTHH:MM:SS)")
    parser.add_argument("--out", type=Path, help="Optional destination for the C++ table")
    args = parser.parse_args()
    if args.check in args.train:
        parser.error("Reserve the check build for validation")
    fit = collect(args.archive, args.train, args.before)
    cross = evaluate(fit)
    held = collect(args.archive, [args.check], args.before)
    future = evaluate(fit, held)
    model = train(fit)
    print(len(model), "map/layout/team combinations,", len({k[0] for k in model}), "maps,",
          sum(bool(r.value) for d in model.values() for r in d.values()), "value cells,",
          sum(bool(r.traffic) for d in model.values() for r in d.values()), "traffic cells,",
          sum(bool(r.move) for d in model.values() for r in d.values()), "route cells")
    if args.out:
        # The outcome estimate is diagnostic only. It failed forward validation.
        if any(s["traffic_gain"] <= 0 or s["traffic_count"] < 500 for s in (cross, future)):
            raise ValueError("Insufficient support for occupancy")
        use_moves = supported_routes(cross) and supported_routes(future)
        print("Include learned routes", use_moves)
        args.out.write_bytes(render(model, use_moves).encode("ascii"))


if __name__ == "__main__":
    main()
