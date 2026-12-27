"""Follow remote weapon fire in two local HALO3_HITREG_TRACE logs from one match."""
import argparse
from collections import Counter, defaultdict
from pathlib import Path

import hitreg


PACKET = ("from", "to", "seq")
SLOT = (*PACKET, "ord", "entity")
LAUNCH = ("tick", "shot", "projectile", "weapon")
FIELDS = {
    "ready": ("id", "ms", "tick", "shot", "weapon"),
    "eligible": ("id", "ms", "seq"),
    "rollback": ("id", "ms", *SLOT),
    "packed": ("id", "ms", *SLOT),
    "wire": ("ms", *PACKET, "bytes"),
    "received": ("id", "ms", "packet_ms", *SLOT),
    "inserted": ("id", "ms"),
    "apply": ("id", "ms"),
    "decision": ("id", "accepted"),
    "unfired": ("id", "barrel", "loaded"),
    "blocked": ("id", "recovery", "recovery_duration", "firing", "firing_duration"),
    "linked": ("id", *LAUNCH),
}


GATES = {
    "reference": "firing object unavailable",
    "type": "unsupported firing object",
    "slot": "invalid weapon slot",
    "unit": "unit damage flag blocked firing",
    "inactive": "weapon slot no longer selected",
    "empty": "selected slot empty",
    "definition": "weapon type changed or mismatched",
    "barrel": "invalid firing barrel",
}


def rejection(row, record):
    gate = record["gate"]
    row["gate"] = gate
    if gate == "timing":
        row.update({k: v for k, v in record.items() if k != "id"})
        recovery = record["recovery_duration"] >= 0
        firing = record["firing_duration"] >= 0
        if recovery and firing:
            return "host refused while recovering and before the firing interval elapsed"
        if recovery:
            return "host refused while weapon was recovering"
        if firing:
            return "host refused before the firing interval elapsed"
        return "host refused on weapon timing"
    return "host refused - " + GATES.get(gate, "unrecognised check")


def key(record, fields):
    return tuple(int(record[field]) for field in fields)


def elapsed(start, end):
    # Local 32-bit uptime only. Suppress backwards or implausibly long spans.
    delta = (end - start) & 0xffffffff
    return delta if delta <= 60000 else None


def read_events(lines, events):
    for line in lines:
        _, marker, data = line.partition("hitreg ")
        if not marker:
            continue
        parts = data.split()
        if parts and parts[0] in FIELDS:
            stage = parts[0]
            try:
                raw = dict(item.split("=", 1) for item in parts[1:])
                row = {field: int(raw[field]) for field in FIELDS[stage]}
                if stage == "blocked":
                    row["gate"] = raw["gate"]
                if stage == "ready":
                    # Only BR requests could produce the original unlabelled format.
                    if "kind" in raw or "barrel" in raw:
                        row.update(kind=int(raw["kind"]), barrel=int(raw["barrel"]))
                    else:
                        row["kind"] = 11
            except (ValueError, KeyError):
                continue
            if len(raw) != len(parts) - 1 or row.get("id", 1) <= 0:
                continue
            if "from" in row and not (0 <= row["from"] < 0xffffffff and
                                      0 <= row["to"] < 0xffffffff and row["seq"] >= 0):
                continue
            events[stage].append(row)
        else:
            yield line


def index(rows, fields=("id",)):
    by_key = defaultdict(list)
    for row in rows:
        try:
            identity = key(row, fields)
        except ValueError:
            continue  # Partial projectile record in a truncated log.
        by_key[identity].append(row)
    return by_key


def weapon(kind):
    return hitreg.WEAPONS.get(str(kind), f"Weapon category {kind}")


def session_rounds(lines, events, side, independent):
    for shot in hitreg.rounds(read_events(lines, events)):
        if shot.get("route") == "1":
            # No per-round replication event. Never pair by time, count or shot number.
            if independent is not None:
                independent[side, weapon(shot["kind"]), hitreg.outcome(shot)] += 1
        elif side == "Host":
            # Retain a summary only. Slow projectiles can generate many step records.
            summary = {k: shot[k] for k in (*LAUNCH, "kind", "host", "barrel") if k in shot}
            summary["result"] = hitreg.outcome(shot)
            yield summary


def analyse(shooter, host, independent=None):
    """Yield one entry per committed attempt, or one open entry if none was packed."""
    local, remote = defaultdict(list), defaultdict(list)
    for _ in session_rounds(shooter, local, "Shooter", independent):
        pass
    launches = index(session_rounds(host, remote, "Host", independent), LAUNCH)
    ready, eligible, packed = (index(local[s]) for s in ("ready", "eligible", "packed"))
    slots = index(local["packed"], SLOT)
    wire = index(local["wire"], PACKET)
    incoming = index(remote["received"], SLOT)
    host_stages = ("received", "inserted", "apply", "decision", "blocked", "unfired", "linked")
    stages = {stage: index(remote[stage]) for stage in host_stages}
    links = index(remote["linked"], LAUNCH)

    def follow(row, packet):
        slot = key(packet, SLOT)
        if len(slots[slot]) != 1:
            return "ambiguous sender slot"
        sends = wire[key(packet, PACKET)]
        if len(sends) != 1 or sends[0]["bytes"] <= 0:
            return "send unconfirmed"
        row["send_ms"] = elapsed(row["ms"], sends[0]["ms"])
        matches = incoming[slot]
        if not matches:
            return "no matching host event"
        if len(matches) != 1:
            return "ambiguous host event"
        received = matches[0]
        token = (received["id"],)
        if any(len(records[token]) > 1 for name, records in stages.items() if name != "linked"):
            return "ambiguous host trace"
        row["host_id"] = token[0]
        row["decode_ms"] = elapsed(received["packet_ms"], received["ms"])
        if not stages["inserted"][token]:
            return "no queue entry recorded"
        if not stages["apply"][token]:
            return "no host application recorded"
        row["queue_ms"] = elapsed(stages["inserted"][token][0]["ms"], stages["apply"][token][0]["ms"])
        if not stages["decision"][token]:
            return "no host decision recorded"
        accepted = stages["decision"][token][0]["accepted"]
        blocked = stages["blocked"][token]
        unfired = stages["unfired"][token]
        if unfired:
            record = unfired[0]
            if accepted != 1 or blocked or stages["linked"][token] or record["barrel"] != row.get("barrel"):
                return "inconsistent host trace"
            row["loaded"] = record["loaded"]
            return f"host accepted, barrel did not fire ({record['loaded']} loaded)"
        if accepted == 0 and not stages["linked"][token]:
            return rejection(row, blocked[0]) if blocked else "host refused, reason unavailable"
        if accepted != 1 or blocked:
            return "inconsistent host trace"
        if not stages["linked"][token]:
            return "host accepted, no launch linked"
        results = []
        for link in stages["linked"][token]:
            launch = key(link, LAUNCH)
            if len(links[launch]) != 1 or len(launches[launch]) > 1:
                return "ambiguous projectile"
            if not launches[launch]:
                return "host projectile record missing"
            shot = launches[launch][0]
            if shot["kind"] != str(row["kind"]) or shot.get("host") == "0":
                return "host launch mismatch"
            if "barrel" in row and (shot.get("host") != "1" or shot.get("barrel") != str(row["barrel"])):
                return "host launch mismatch"
            results.append((launch[2], shot["result"]))
        if len(results) == 1:
            row["projectile"] = results[0][0]
            return results[0][1]
        row["projectiles"] = ",".join(str(handle) for handle, _ in results)
        return ", ".join(f"{count} x {name}" for name, count in Counter(r for _, r in results).items())

    rollbacks = index(local["rollback"])
    for token, starts in ready.items():
        base = dict(starts[0], rollbacks=len(rollbacks[token]))
        if len(starts) > 1:
            yield dict(base, result="ambiguous shooter trace")
            continue
        if eligible[token]:
            base["eligible_ms"] = elapsed(base["ms"], eligible[token][0]["ms"])
        if not packed[token]:
            yield dict(base, result="no packed event recorded")
        for number, packet in enumerate(packed[token], 1):
            row = dict(base, attempt=number, seq=packet["seq"], slot=packet["ord"],
                       packed_ms=elapsed(base["ms"], packet["ms"]))
            row["result"] = follow(row, packet)
            yield row


def lines(path):
    with path.open("rb") as raw:
        encoding = "utf-16" if raw.read(2) in (b"\xff\xfe", b"\xfe\xff") else "utf-8-sig"
    with path.open(encoding=encoding, errors="replace") as stream:
        yield from stream


def describe(row):
    label = f"{weapon(row['kind'])} {row['id']}"
    if "attempt" in row:
        label += f" / attempt {row['attempt']}"
    notes = []
    if row.get("send_ms") is not None:
        notes.append(f"sent after {row['send_ms']} ms")
    if row.get("queue_ms") is not None:
        notes.append(f"host queue {row['queue_ms']} ms")
    return " | ".join([label, *notes, row["result"]])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("shooter", type=Path)
    parser.add_argument("host", type=Path)
    parser.add_argument("--details", action="store_true", help="Include local identifiers and timing fields")
    args = parser.parse_args()
    rounds, attempts, matched = set(), 0, 0
    independent = Counter()
    for row in analyse(lines(args.shooter), lines(args.host), independent):
        rounds.add(row["id"])
        attempts += int("attempt" in row)
        matched += int("host_id" in row)
        print(describe(row))
        if args.details:
            print("    " + " ".join(f"{k}={v}" for k, v in row.items() if v is not None and k not in ("result", "ms")))
    print(f"Shooter IDs {len(rounds)} | Packed attempts {attempts} | Matched host events {matched}")
    if independent:
        print("Independent launches across each log, including other shooters. No per-bullet match.")
        for (side, name, outcome), count in sorted(independent.items()):
            print(f"{side} log | {name} | {count} x {outcome}")
    if not rounds and not independent:
        print("No weapon requests or independent launches found. Check log order, build and trace setting.")


if __name__ == "__main__":
    main()
