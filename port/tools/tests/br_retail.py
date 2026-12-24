"""Run the BR timing fixture with selected pre-port-fix bodies from repository history."""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile

import br_trace
import shot_events
import trigger_score
import weapon_replay
from source_fixture import HERE, ROOT, compile_fixture, selections, source

DISC_SOURCE = "85cd911927547bfcaa37e8c0ca6f956efb156e56"
# That revision predates these corrected names; its code is otherwise used as it was.
CORRECTED = {
    "_weapon_definition_dual_wield_error_simple": "_weapon_uses_old_dual_weapon_error_bit",
    "_weapon_definition_weapon_ages": "_weapon_ages_with_each_kill_bit",
    "_weapon_barrel_tracks_target": "_weapon_barrel_fires_locked_projectiles_bit",
    "_unit_message_overheat_enter": "_unit_message_weapon_overheating",
    "last_loud_weapon_fire_time": "last_loud_noise_time",
    "linear_velocity": "translational_velocity",
    "cone_direction": "area_of_effect_forward",
    "aim_exists": "predicted_aim_assist_valid",
    "exceeded": "player_velocity_exceeds_motion_sensor_threshold",
    "aim_assist.target": "aim_assist.entity_index",
    "predicted_aim_assist.target": "predicted_aim_assist.entity_index",
    "motion->type": "motion->control_context",
    "projectile->parent_unit_index": "projectile->ignore_object_index",
    "damage.position": "damage.epicenter",
    "damage.object_index": "damage.damage_creating_object_index",
    "damage.scale": "damage.scales",
}


def historical(unit):
    text = subprocess.check_output(["git", "show", DISC_SOURCE + ":tu/" + unit],
                                   cwd=ROOT, encoding="utf-8")
    names = "|".join(map(re.escape, CORRECTED))
    return re.sub(rf"\b(?:{names})\b", lambda name: CORRECTED[name[0]], text)


def substitute(text, functions):
    for unit, name, _, body in selections(functions, read_unit=historical):
        current = next(source({unit: (name,)}))
        if text.count(current) != 1:
            raise ValueError("missing or ambiguous selection " + name)
        text = text.replace(current, body)
    return text


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("maps", type=Path)
    args = parser.parse_args()
    profile = br_trace.profile(args.maps)
    stages = trigger_score.stages()
    fire, _, damage = (next(stages)[1] for _ in range(3))
    fire = substitute(fire, {"objectslibxbox/weapons.cpp": (
        "weapon_update", "weapon_barrel_fire", "weapon_barrel_recover", "weapon_barrel_add_fire_error",
        "weapon_fire_barrels", "weapon_barrel_create_projectiles")})
    events = substitute("\n".join(source(shot_events.FUNCTIONS)), {
        "networkinglibxbox/simulation_game_action.cpp": ("simulation_action_weapon_fire",),
        "networkinglibxbox/simulation_game_weapons.cpp": (
            "c_simulation_weapon_fire_event_definition::apply_game_event",)})
    with tempfile.TemporaryDirectory() as folder:
        tmp = Path(folder)
        vitality = compile_fixture("br_trace_flight.cpp", tmp, damage, ("-DDEPLETION", "-I", str(HERE)))
        profile += br_trace.run(vitality, "")
    with tempfile.TemporaryDirectory() as folder:
        tmp = Path(folder)
        br_trace.prepare(tmp)
        motion = tmp / "motion.inc"
        motion.write_text(substitute(motion.read_text(encoding="utf-8"), {
            "networkinglibxbox/simulation_game_interface.cpp": (
                "simulation_game_build_predicted_weapon", "simulation_game_reconstruct_simulated_action")}),
            encoding="utf-8")
        exe = weapon_replay.compile_weapon(tmp, fire, "br_retail.cpp", events=events)
        print(br_trace.run(exe, profile), end="")


if __name__ == "__main__":
    main()
