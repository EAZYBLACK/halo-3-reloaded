"""CPU-only event writer and paired log checks. Run directly with Python."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile

import mp_network
from source_fixture import HERE, compile_fixture, source

sys.path.insert(0, str(HERE.parent))
from shot_delivery import analyse, elapsed, lines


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
    offset = trace.index("hitreg received ")
    host = trace[offset:] + """hitreg launch tick=20 weapon=88 user=-1 kind=11 shot=3 projectile=-300 zoom=0
hitreg step tick=20 projectile=-300 shot=3 type=4 target=100 node=12 biped=1
hitreg damage tick=20 projectile=-300 shot=3 removed=0 shield=0.6,0.3 body=1,1
hitreg end tick=21 projectile=-300 shot=3 predicted=0
"""
    return trace[:offset], host


def test_delivery():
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
    assert result(omit(host, "linked").replace("accepted=1", "accepted=0")) == "host fire returned false"
    assert result(omit(host, "linked")) == "host fire returned true, no BR launch linked"
    assert result(omit(host, "decision")) == "no host decision recorded"
    assert result(host.replace("kind=11", "kind=12")) == "host projectile record missing"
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


if __name__ == "__main__":
    test_delivery()
    print("BR paired logs passed: disabled, rollback, retry, same packet, rejection, damage and gaps")
