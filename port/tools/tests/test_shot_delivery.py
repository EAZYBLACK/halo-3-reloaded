"""CPU-only event writer and paired log checks. Run directly with Python."""
import argparse
from collections import Counter
import os
from pathlib import Path
import subprocess
import sys
import tempfile

import mp_network
from source_fixture import HERE, compile_fixture, source

sys.path.insert(0, str(HERE.parent))
from shot_delivery import analyse, elapsed, lines, describe


def capture(tmp):
    world = (HERE / "mp_network_delivery.cpp").read_text(encoding="utf-8").split("int main()")[0]
    world = world.replace('#include "decisions.inc"', '#include "items/shot_delivery_trace.h"\n#include "decisions.inc"')
    (tmp / "world.inc").write_text(world, encoding="utf-8")
    queue = {
        "networkinglibxbox/simulation_queue_events.cpp": (
            "simulation_entity_references_get_gamestate_indices", "simulation_queue_event_insert"),
        "networkinglibxbox/simulation_world.cpp": (
            "c_simulation_world::simulation_queue_enqueue", "simulation_queue_event_apply"),
    }
    (tmp / "queue.inc").write_text("\n".join(source(queue)), encoding="utf-8")
    exe = compile_fixture("shot_delivery.cpp", tmp, mp_network.prepare("delivery", tmp))
    env = os.environ.copy()
    env.pop("HALO3_HITREG_TRACE", None)
    assert not subprocess.check_output([exe], env=env)
    env["HALO3_HITREG_TRACE"] = "1"
    trace = subprocess.check_output([exe], env=env, text=True)
    assert trace.count("hitreg packed ") == 2 and trace.count("hitreg received ") == 1
    assert "hitreg ready " not in subprocess.check_output([exe, "5"], env=env, text=True)
    env["HALO3_HITREG_TRACE"] = "all"
    for kind in (0, 5, 6, 8, 11, 12, 13, 14, 15, 18, 20, 21, 22, 23, 39, 48):
        sample = subprocess.check_output([exe, str(kind)], env=env, text=True)
        assert sample == trace.replace("kind=11 ", f"kind={kind} ")
    refused = subprocess.check_output([exe, "11", "refuse"], env=env, text=True)
    first, retry = analyse(refused.splitlines(), refused.splitlines())
    assert retry["result"] == "host refused while recovering and before the firing interval elapsed"
    assert (retry["recovery"], retry["recovery_duration"], retry["firing"], retry["firing_duration"]) == (4, 6, 1, 3)
    assert "projectile" not in retry and first["result"] == "no matching host event"
    empty = subprocess.check_output([exe, "11", "empty"], env=env, text=True)
    _, retry = analyse(empty.splitlines(), empty.splitlines())
    assert retry["result"] == "host accepted, barrel did not fire (0 loaded)"
    offset = trace.index("hitreg received ")
    host = trace[offset:] + """hitreg launch tick=20 weapon=88 user=-1 kind=11 shot=3 projectile=-300 zoom=0 host=1 barrel=0 route=2
hitreg step tick=20 projectile=-300 shot=3 type=4 target=100 node=12 biped=1
hitreg damage tick=20 projectile=-300 shot=3 removed=0 shield=0.6,0.3 body=1,1
hitreg end tick=21 projectile=-300 shot=3 predicted=0
"""
    return trace[:offset], host


def test_delivery(maps=None):
    with tempfile.TemporaryDirectory() as folder:
        tmp = Path(folder)
        sender, host = capture(tmp)
        a, b = tmp / "sender.log", tmp / "host.log"
        a.write_text(sender, encoding="utf-16")
        b.write_text(host, encoding="utf-8-sig")
        first, retry = analyse(lines(a), lines(b))
        assert first["result"] == "no matching host event" and first["send_ms"] == 7
        assert first["id"] == retry["id"] and retry["attempt"] == 2 and retry["slot"] == 1
        assert retry["rollbacks"] == 1 and retry["shot"] == 7 and retry["projectile"] == -300
        assert retry["eligible_ms"] == 5 and retry["packed_ms"] == 58 and retry["send_ms"] == 60
        assert retry["decode_ms"] == 3 and retry["queue_ms"] == 15
        assert retry["result"] == "damage observed"
        output = subprocess.check_output([sys.executable, "-B", HERE.parent / "shot_delivery.py", a, b], text=True)
        assert "BR 1 / attempt 1 | sent after 7 ms | no matching host event" in output
        assert "BR 1 / attempt 2 | sent after 60 ms | host queue 15 ms | damage observed" in output
        assert "Shooter IDs 1 | Packed attempts 2 | Matched host events 1" in output

    def result(trace=host, local=sender):
        return list(analyse(local.splitlines(), trace.splitlines()))[-1]["result"]

    def omit(text, stage):
        return "\n".join(line for line in text.splitlines() if not line.startswith("hitreg " + stage + " "))

    for original, change in (("from=11", "from=21"), ("to=22", "to=11"), ("seq=11", "seq=267"),
                             ("ord=1", "ord=0"), ("entity=101", "entity=103"), ("ord=1", "ord=?")):
        assert result(host.replace(original, change)) == "no matching host event"
    assert result(host + host) == "ambiguous host event"
    assert result(local=sender + sender) == "ambiguous shooter trace"
    assert result(local=omit(sender, "wire")) == "send unconfirmed"
    assert result(local=omit(sender, "packed")) == "no packed event recorded"
    assert result(omit(host, "inserted")) == "no queue entry recorded"
    assert result(omit(host, "apply")) == "no host application recorded"
    refused = omit(host, "linked").replace("accepted=1", "accepted=0") + "\n"
    assert result(refused) == "host refused, reason unavailable"
    record = "hitreg blocked id=2 gate=timing recovery=3 recovery_duration=6 firing=-1 firing_duration=-1\n"
    assert result(refused + record) == "host refused while weapon was recovering"
    interval = record.replace("recovery_duration=6", "recovery_duration=-1").replace("firing_duration=-1", "firing_duration=3")
    assert result(refused + interval) == "host refused before the firing interval elapsed"
    assert result(refused + record.replace("timing", "inactive")) == "host refused - weapon slot no longer selected"
    assert result(refused + record.replace("id=2", "id=3")) == "host refused, reason unavailable"
    assert result(host + record) == "inconsistent host trace"
    assert result(refused + record + record) == "ambiguous host trace"
    assert result(omit(host, "linked")) == "host accepted, no launch linked"
    assert result(omit(host, "decision")) == "no host decision recorded"
    assert result(host.replace("kind=11", "kind=12")) == "host launch mismatch"
    assert result(host.replace("barrel=0", "barrel=1")) == "host launch mismatch"
    assert result(host.replace("host=1", "host=0")) == "host launch mismatch"
    assert result(host.replace(" host=1 barrel=0 route=2", ""), sender.replace(" kind=11 barrel=0", "")) == "damage observed"
    assert result(omit(host, "launch")) == "host projectile record missing"
    assert result(host + host[host.index("hitreg linked"):].replace("-300", "-301").replace(
        "hitreg decision", "skip decision")) == "2 x damage observed"
    assert result(host + next(line for line in host.splitlines() if "linked" in line)) == "ambiguous projectile"
    rocket = omit(host, "damage").replace("kind=11", "kind=20").replace("hitreg end",
        "hitreg blast tick=20 shot=3 projectile=-300 kind=20\nhitreg end")
    assert result(rocket, sender.replace("kind=11", "kind=20")) == "blast requested, player damage unknown"
    for kind, name in ((5, "Magnum"), (6, "Plasma pistol"), (8, "Mauler"), (12, "Carbine"),
                       (13, "Shotgun"), (14, "Sniper"), (15, "Beam rifle"), (23, "Flamethrower")):
        local = sender.replace("kind=11", f"kind={kind}")
        remote = host.replace("kind=11", f"kind={kind}")
        _, retry = analyse(local.splitlines(), remote.splitlines())
        assert describe(retry).startswith(name + " ") and retry["result"] == "damage observed"
    independent = Counter()
    auto = host[host.index("hitreg launch"):].replace("kind=11", "kind=16").replace("route=2", "route=1")
    client = auto.replace("host=1", "host=0").replace("predicted=0", "predicted=1")
    assert not list(analyse(client.splitlines(), auto.splitlines(), independent))
    assert independent == {("Shooter", "Assault rifle", "predicted only"): 1,
                           ("Host", "Assault rifle", "damage observed"): 1}
    if maps:
        check_inventory(maps, sender, host, rocket)
    assert result(host + "hitreg launch tick=20 weapon=88 user=-1 kind=11 shot=3 projectile=-300 zoom=0") == "ambiguous projectile"
    assert result(host.replace("predicted=0", "predicted=1")) == "predicted only"
    assert result(host.replace("0.6,0.3", "0.6,0.6")) == "no vitality decrease"
    assert result(omit(host, "end")) == "incomplete"
    assert elapsed(0xfffffffe, 1) == 3 and elapsed(100, 99) is None
    # Two rounds on the same channel, packet, entity and tick. Separate by event order.
    extra = sender.splitlines()[0].replace("id=1 ", "id=8 ") + "\n"
    extra += next(line for line in sender.splitlines() if "packed" in line and "seq=11" in line)
    extra = extra.replace("id=1 ", "id=8 ").replace("ord=1", "ord=2")
    other = host.replace("id=2 ", "id=9 ").replace("ord=1", "ord=2").replace("-300", "-301")
    rows = list(analyse((sender + extra).splitlines(), (host + omit(other, "damage")).splitlines()))
    assert [r["result"] for r in rows] == ["no matching host event", "damage observed", "biped contact without damage record"]


def check_inventory(maps, sender, host, rocket):
    """Disc scenario barrel routes and categories, with synthetic trace outcomes."""
    from weapon_replay import block, inventory, reference
    profiles = set()
    levels = set()
    for level, group, path, cache, tag, indices in inventory(maps):
        if level[0].isdigit() or group != b"weap":
            continue
        levels.add(level)
        for i, b in enumerate(block(cache, tag + 0x45c, 308)):
            p = reference(cache, indices, b + 0xa4)
            if p is not None:
                profiles.add((path, i, cache.unpack(b + 52, "h")[0], cache.read(b + 148, 1)[0],
                              cache.read(p + 0x1a8, 1)[0], bool(reference(cache, indices, p + 0x164)),
                              bool(reference(cache, indices, p + 0x1fc))))
    routes = Counter()
    assert profiles
    for path, barrel, route, kind, projectile_kind, blast, direct in sorted(profiles):
        assert route in (0, 1, 2)
        routes[route] += 1
        def mode(text):
            return text.replace("kind=11 ", f"kind={kind} ").replace("barrel=0", f"barrel={barrel}").replace(
                "route=2", f"route={route}").replace("hitreg step ", f"hitreg step kind={projectile_kind} ")
        local = mode(sender)
        remote = mode(rocket.replace("kind=20", "kind=11") if blast else host)
        expected = "blast requested, player damage unknown" if blast else "damage observed"
        if not blast and not direct:
            remote = "\n".join(line for line in remote.splitlines() if not line.startswith("hitreg damage "))
            expected = "biped contact without damage record"
        if route == 1:
            counts = Counter()
            assert not list(analyse([], remote.splitlines(), counts))
            assert sum(counts.values()) == 1 and next(iter(counts))[2] == expected
        else:
            _, retry = analyse(local.splitlines(), remote.splitlines())
            assert retry["projectile"] == -300 and retry["kind"] == kind and retry["barrel"] == barrel
            assert retry["result"] == expected
    print(f"{len(levels)} multiplayer caches, {len({p[0] for p in profiles})} weapon paths, "
          f"{len(profiles)} projectile modes, {routes[0]+routes[2]} event and {routes[1]} independent")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--maps", type=Path, help="Also exercise reporting categories from installed disc maps")
    test_delivery(parser.parse_args().maps)
    print("Weapon logs passed: opt-in, retry, grouping, independent fire, blast, damage and gaps")
