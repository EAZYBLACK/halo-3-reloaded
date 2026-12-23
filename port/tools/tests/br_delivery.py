"""Follow a predicted BR burst through sender packing, host snapshots and shield loss."""

import argparse
from collections import Counter
from contextlib import redirect_stdout
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

import br_timing
import br_trace
import mp_network
from source_fixture import HERE, compile_fixture, selections
from weapon_inventory import checked

# Exact clock shared with mp_network_timing.cpp. Only the observer truncates to milliseconds.
MS, TICK, FRAME = 18, 600, 150
TRANSIT = TICK + 20 * MS
SCENES = (("still", .16), ("crossing", .096), ("later", .16), ("open", 0))
# Final report only. "lower" changes the competing request's priority.
MODES = {"tick": (0, -1, 0), "stream": (1, -1, 0), "fit": (1, 139, 0),
         "short": (1, 138, 0), "lower": (1, 138, 1)}


def send(sender, fire, config):
    reports = subprocess.check_output([fire, "--reports"], input=config, text=True)
    generated = tuple(int(r.split()[0])*TICK for r in reports.splitlines())
    checked(generated == (0, 2*TICK, 4*TICK), "client cadence changed")
    # Start a new connection per case, never per round.
    cases = {(mode, start): f"{start} {stream} {remaining} {lower}\n"
             for mode, (stream, remaining, lower) in MODES.items()
             for start in (range(99) if mode in ("tick", "stream") else (19, 21))}
    output = sender(reports + "".join(cases.values())).splitlines()
    checked(len(output) == len(cases), "missing sender cases")
    packets = {}
    for key, line in zip(cases, output):
        values = tuple(map(int, line.split()))
        first, written, ids = values[::3], values[1::3], values[2::3]
        checked(len(values) == 9 and ids[0] < ids[1] < ids[2], f"packet order {key}")
        checked(all(t <= f <= w for t, f, w in zip(generated, first, written)), f"early send {key}")
        checked(first[:2] == written[:2] and (first[2] < written[2]) == (key[0] == "short"),
                f"unexpected deferral {key}")
        packets[key] = first, written, ids
    return generated, packets


def snapshots(fire, packets):
    # Read once per 120 Hz frame. On the last nominal tick frame, optionally
    # move just that poll earlier while leaving the simulation deadline fixed.
    cases = {}
    for (mode, start), (_, written, _) in packets.items():
        polls = [(25, 0)]
        if mode in ("tick", "stream"):
            polls += [(19, 0), (20, 0), (29, 0)]
        if (mode, start) == ("tick", 21):
            polls += [(25, 5), (25, 6)]
        for phase, advance in polls:
            times = [i*FRAME + (phase - (advance if i == 20 else 0))*MS for i in range(29)]
            frames = tuple(next(i for i, time in enumerate(times) if time >= commit + TRANSIT)
                           for commit in written)
            cases[mode, start, phase, advance] = frames, tuple(times[i] for i in frames)
    rows = "".join("%d %d %d\n" % frames for frames, _ in cases.values())
    output = subprocess.check_output([fire, "--snapshots"], input=rows, text=True).splitlines()
    checked(len(output) == len(cases), "missing queue schedule")
    applied = {}
    for (key, (frames, _)), row in zip(cases.items(), output):
        ticks = tuple(map(int, row))
        checked(ticks == tuple((frame+3)//4 for frame in frames), f"snapshot mismatch {key}")
        checked(ticks[0] < ticks[1] < ticks[2], f"coalesced rounds {key}")
        applied[key] = ticks
    return cases, applied


def inspect(config, fire, flight, damage, sender, verbose):
    predictions = br_timing.predictions(config, fire, flight)
    generated, packets = send(sender, fire, config)
    cases, applied = snapshots(fire, packets)
    # Only the snapshot tuple differs at this boundary. Replay each distinct
    # schedule once per scene, including identical timing from different causes.
    schedules = sorted(set(applied.values()))
    results = br_timing.replay(config, fire, flight, damage, verbose, predictions, schedules,
                               SCENES, (1,))
    for ticks in schedules:
        checked(results["later", 1, ticks] == ("TTC" if ticks[2] >= 7 else "TTT"),
                f"later cover control {ticks}")
        for control in ("open", "still"):
            checked(results[control, 1, ticks] == "TTT", f"failed {control} control {ticks}")
    contacts = {key: results["crossing", 1, ticks] for key, ticks in applied.items()}

    checked((len(packets), len(cases), len(schedules)) == (204, 800, 7), "unexpected sweep size")
    print(len(cases), "timelines,", len(schedules), "distinct schedules,", len(results), "scene replays")
    print("Mode, start, phase, poll advance | final gate, commit, read (ms after generation) | ticks, contacts")
    for key, ticks in applied.items():
        mode, start, phase, advance = key
        if not verbose and (start not in (19, 21) or phase != 25):
            continue
        first, written, ids = packets[mode, start]
        _, read = cases[key]
        elapsed = [(x[2]-generated[2])/MS for x in (first, written, read)]
        print(*key, "|", *(f"{t:.2f}" for t in elapsed), "|", *ticks, contacts[key])
        if verbose:
            for i, (ready, gate, sent, seq, poll, tick) in enumerate(zip(generated, first, written, ids, read, ticks)):
                print(" round", i+1, "ms", *(f"{t/MS:.2f}" for t in (ready, gate, sent, sent+TRANSIT, poll)),
                      "packet", seq, "tick", tick, "contact", contacts[key][i])

    for start, wait in ((19, 0), (21, 25*MS)):
        normal = packets["stream", start]
        checked(normal[1][2] == generated[2]+wait, "last round opportunity changed")
        for mode in ("fit", "lower"):
            checked(packets[mode, start] == normal, f"admission control failed {mode}")
        short = packets["short", start]
        checked(short[0] == normal[0] and short[1][2]-normal[1][2] == TICK, "rollback wait")
        checked(short[2][2] == normal[2][2]+1, "wrong retry packet")
    expected = {
        ("stream", 19, 25, 0): ((1, 3, 5), "TTT"),
        ("short", 19, 25, 0): ((1, 3, 6), "TTC"),
        ("stream", 21, 25, 0): ((1, 3, 6), "TTC"),
        ("short", 21, 25, 0): ((1, 3, 7), "TTC"),
        ("tick", 21, 25, 5): ((1, 3, 5), "TTT"),
        ("tick", 21, 25, 6): ((1, 3, 6), "TTC"),
        ("tick", 21, 19, 0): ((2, 4, 6), "TTC"),
    }
    for key, outcome in expected.items():
        checked((applied[key], contacts[key]) == outcome, f"unexpected outcome {key}")

    print("Mode phase | starts, uneven, final blocked, blocked despite even spacing")
    for mode in ("tick", "stream"):
        for phase in (19, 20, 25, 29):
            counts = Counter()
            for start in range(99):
                key = mode, start, phase, 0
                a, b, c = applied[key]
                counts[b-a != 2 or c-b != 2, contacts[key][-1] == "C"] += 1
            summary = (counts[True, False]+counts[True, True],
                       counts[False, True]+counts[True, True], counts[False, True])
            # Regression expectations for this clock, wall and seed only.
            if phase == 19:
                expected_counts = (0, 99, 99)
            elif mode == "tick":
                expected_counts = (0, 0, 0)
            else:
                expected_counts = (8, 49, 45) if phase == 29 else (8, 74, 70)
            checked(summary == expected_counts, f"phase sweep changed {mode} {phase}: {summary}")
            print(mode, phase, "|", sum(counts.values()), *summary)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("maps", type=Path)
    parser.add_argument("--verbose", action="store_true")
    parser.add_argument("--coverage", action="store_true", help="measure the sender stage only")
    args = parser.parse_args()
    config = br_trace.profile(args.maps)
    with br_timing.executables() as (fire, flight, damage), TemporaryDirectory() as folder:
        tmp = Path(folder)
        content = mp_network.prepare("sender", tmp)
        flags = ("-I", str(HERE), "-I", str(tmp))
        if not args.coverage:
            exe = compile_fixture("br_delivery.cpp", tmp, content, flags)
            inspect(config, fire, flight, damage, lambda data: br_trace.run(exe, data), args.verbose)
            return

        from fixture_coverage import measures, profile_stage, write_report
        rows = []

        def profile_sender(data):
            output, functions = profile_stage("br_delivery.cpp", content, flags, data.encode("ascii"))
            rows.extend(measures(content, selections(mp_network.TIMING), functions))
            bodies = (tmp / "sender.inc").read_text(encoding="utf-8")
            rows.extend(measures(bodies, selections(mp_network.SENDER), functions, include="sender.inc"))
            return output.decode("ascii")

        with redirect_stdout(sys.stderr):
            inspect(config, fire, flight, damage, profile_sender, args.verbose)
        write_report(("br_delivery.cpp", *row) for row in rows)


if __name__ == "__main__":
    main()
