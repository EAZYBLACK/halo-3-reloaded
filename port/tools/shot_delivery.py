"""Follow remote battle rifle rounds in two local HALO3_HITREG_TRACE logs from one match."""
import argparse
from collections import defaultdict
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
    "linked": ("id", *LAUNCH),
}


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


def analyse(shooter, host):
    """Yield one entry per committed attempt, or one open entry if none was packed."""
    local, remote = defaultdict(list), defaultdict(list)
    for _ in read_events(shooter, local):
        pass
    launches = index((s for s in hitreg.rounds(read_events(host, remote))
                      if s["kind"] == "11"), LAUNCH)
    ready, eligible, packed = (index(local[s]) for s in ("ready", "eligible", "packed"))
    slots = index(local["packed"], SLOT)
    wire = index(local["wire"], PACKET)
    incoming = index(remote["received"], SLOT)
    stages = {stage: index(remote[stage]) for stage in ("received", "inserted", "apply", "decision", "linked")}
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
        if any(len(records[token]) > 1 for records in stages.values()):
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
        if accepted == 0 and not stages["linked"][token]:
            return "host fire returned false"
        if accepted != 1:
            return "inconsistent host trace"
        if not stages["linked"][token]:
            return "host fire returned true, no BR launch linked"
        launch = key(stages["linked"][token][0], LAUNCH)
        if len(links[launch]) != 1 or len(launches[launch]) > 1:
            return "ambiguous projectile"
        if not launches[launch]:
            return "host projectile record missing"
        row["projectile"] = launch[2]
        return hitreg.outcome(launches[launch][0])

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
    label = f"BR {row['id']}"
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
    for row in analyse(lines(args.shooter), lines(args.host)):
        rounds.add(row["id"])
        attempts += int("attempt" in row)
        matched += int("host_id" in row)
        print(describe(row))
        if args.details:
            print("    " + " ".join(f"{k}={v}" for k, v in row.items() if v is not None and k not in ("result", "ms")))
    print(f"Shooter IDs {len(rounds)} | Packed attempts {attempts} | Matched host events {matched}")
    if not rounds:
        print("No shooter BR requests found. Check log order, build and trace setting.")


if __name__ == "__main__":
    main()
