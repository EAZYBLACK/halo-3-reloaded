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
    "_animation_frame_event_type_primary_keyframe": "_animation_frame_event_primary_key_frame_bit",
    "_unit_message_idle": "_unit_message_weapon_idle",
    "_unit_message_overheat_exit": "_unit_message_weapon_overheated_exit",
    "_weapon_definition_cannot_fire_at_maximum_age": "_weapon_cannot_fire_at_maximum_age_bit",
    "_weapon_definition_cannot_fire_while_boosting": "_weapon_cannot_fire_while_boosting_bit",
    "_weapon_definition_detonates_when_dropped": "_weapon_detonates_when_dropped_bit",
    "s_object_header": "object_header_datum",
    "s_weapon_barrel_definition": "weapon_barrel_definition",
    "s_weapon_magazine_definition": "weapon_magazine_definition",
    "s_weapon_trigger_definition": "weapon_trigger_definition",
    "weapon_set_state_update_timer": "weapon_delay_predicted_state",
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
    "model_target": "model_target_index",
    "motion->type": "motion->control_context",
    "projectile->parent_unit_index": "projectile->ignore_object_index",
    "damage.position": "damage.epicenter",
    "damage.object_index": "damage.damage_creating_object_index",
    "damage.scale": "damage.scales",
    "combat_aim_mode": "fire_state",
    "owner)->targeting": "owner)->aim_assist_data",
    "game_campaign_is_multiplayer": "game_is_cooperative",
    "game_engine_player_has_infinite_ammo": "weapon_has_infinite_ammo",
    "game_engine_player_set_fade_state": "game_engine_set_player_waypoint_action",
    "director_get_perspective": "player_mapping_get_next_output_user",
    "effect_create_on_object": "effect_new_from_object_explicit",
    "havok_component_update_phantom_state": "havok_component_update_phantoms",
    "unit_cause_self_damage": "unit_create_reflexive_damage",
    "unit_set_facing": "unit_set_aiming_vectors",
    "weapon_barrel_is_ready_to_fire": "weapon_barrel_can_fire_this_tick_predicted",
    "weapon_interrupt_reload_and_clear_timer": "simulation_weapon_prepare_for_interruption",
    "s_barrel_firing_effect": "barrel_firing_effect",
    "s_weapon_barrel": "weapon_barrel",
    "s_weapon_magazine": "weapon_magazine",
    "s_weapon_trigger": "weapon_trigger",
    "s_simulation_weapon_fire_impact_target": "s_simulation_projectile_fire_predicted_impact_target",
    "s_simulation_weapon_fire_projectile": "s_simulation_projectile_fire_predicted_data",
    "firing_error_fraction": "current_error",
    "illumination_fraction": "illumination",
    "current_firing_effect_shots": "firing_effect_shots_remaining",
    "current_firing_effect": "firing_effect_index",
    "shot_count_lower_bound": "shots_lower_bound",
    "shot_count_upper_bound": "shots_upper_bound",
    "state_1": "state",
    "delay_msec": "cancel_timer_milliseconds",
    "encoding_type": "impact_encoding_type",
    "].entity_index": "].impact_entity_index",
    "event_object_index)].object_type": "event_object_index)].type",
    ")->object_type": ")->type",
    "].prediction_type": "].barrel_prediction_type",
    "impact_target_count": "predicted_impact_target_count",
    "impact_targets": "predicted_impact_targets",
    "projectile_id": "projectile_creation_id",
    "tracked_data_valid": "tracked_projectile_data_valid",
    "trigger_mispredict_time": "weapon_trigger_recent_spew_time",
}
# Members of that revision, by the variable they are read through.
CORRECTED_MEMBERS = {
    "action->": {"facing": "desired_facing_angles", "flags": "control_flags",
        "unit_flags": "control_context_identifier", "unit_valid": "control_context",
        "velocity_exceeds_motion_tracker_threshold": "player_velocity_exceeds_motion_sensor_threshold",
        "aim_assist": "aim_assist_data",
        "extra_short": "map_editor_data.flags", "move_vector": "throttle",
        "weapons": "desired_weapon_set", "zoom": "desired_zoom_level"},
    "aim_assist->": {"target_object_index": "object_index"},
    "aim_assist.": {"target_object_index": "object_index"},
    "barrel->": {"prediction_type": "barrel_prediction_type", "active": "firing_idle_ticks", "error": "angle_change_scale",
        "extra_shots": "bonus_shot_count", "fire_time": "bonus_shot_fraction",
        "firing_effect_index": "effect_index", "firing_effect_mask": "firing_effects_used_flags",
        "projectile_counter": "sequential_non_tracer_rounds", "rate_fraction": "rate_of_fire",
        "recovery_delay_ticks": "predicted_recovery_timer", "recovery_fraction": "recovery_overflow",
        "ejection_port": "ejection_port_position", "shot_count": "staggered_marker_offset", "ticks": "state_timer", "value": "fire_count"},
    "barrel_definition->": {"amount_a": "age_generated_per_round",
        "amount_b": "age_generated_per_round_campaign", "crate_velocity": "crate_projectile_speed",
        "direction_error_lower": "damage_error_lower_bound",
        "direction_error_upper": "damage_error_upper_bound",
        "dual_error_decay_rate": "runtime_dual_error_deceleration_rate",
        "dual_error_minimum": "projectile_dual_error_inner_cone_angle",
        "ejection_port_recovery_time": "illumination_recovery_time",
        "ejection_port_threshold": "ejection_port_recovery_time",
        "error_decay_rate": "runtime_angle_change_deceleration_rate",
        "error_decay_rate_b": "runtime_error_deceleration_rate",
        "error_minimum": "projectile_error_inner_cone_angle",
        "error_rate": "runtime_angle_change_acceleration_rate",
        "error_rate_b": "runtime_error_acceleration_rate", "firing_effect_threshold": "blurred_rate_of_fire",
        "firing_noise_scale": "barrel_spin_scale", "firing_recoil_function": "angle_change_function",
        "firing_recoil_maximum": "final_angle_change_per_shot",
        "firing_recoil_minimum": "initial_angle_change_per_shot",
        "heat_recovery_threshold": "heat_generated_per_round", "minimum_rounds": "rounds_per_shot",
        "projectile_count": "projectiles_per_shot", "rounds_per_shot": "minimum_rounds_loaded_per_shot",
        "spread_angle": "projectile_distribution_angle", "tracer_frequency": "rounds_between_tracers",
        "crate_index": "crate_projectile_index", "damage_reporting_type": "damage_effect_reporting_type",
        "distribution_function": "projectile_distribution_function",
        "dual_damage_scale": "dual_weapon_damage_scale",
        "dual_error_lower": "projectile_dual_error_angle_lower_bound",
        "dual_error_upper": "projectile_dual_error_angle_upper_bound",
        "dual_error_rate": "runtime_dual_error_acceleration_rate",
        "ejection_port_recovery_rate": "runtime_ejection_port_recovery_rate",
        "error_lower": "projectile_error_angle_lower_bound",
        "error_upper": "projectile_error_angle_upper_bound", "firing_effect_count": "firing_effects_count",
        "first_person_offset_count": "first_person_weapon_offset_block_count",
        "first_person_offsets": "first_person_weapon_offset_block",
        "illumination_recovery_rate": "runtime_illumination_recovery_rate",
        "prediction_type": "barrel_prediction_type",
        "rate_of_fire_acceleration": "runtime_rate_of_fire_acceleration_rate",
        "rate_of_fire_deceleration": "runtime_rate_of_fire_deceleration_rate",
        "recovery_fraction": "soft_recovery_fraction", "recovery_time": "fire_recovery_time",
        "secondary_projectile_index": "optional_secondary_projectile_index",
        "shots_minimum": "minimum_shots_per_fire"},
    "busy_weapon->": {"ready_ticks": "state_timer", "time_184": "weapon_disabled_by_reload_timer"},
    "definition->": {"overheated_threshold": "heat_overheated_threshold", "tracking_type": "weapon_tracking_type",
        "misfire_chance": "age_misfire_chance", "misfire_start": "age_misfire_start",
        "heat_detonation_fraction": "overheated_explosion_fraction",
        "heat_loss_age_scale": "age_heat_recovery_penalty", "reload_interrupt_mode": "weapon_type",
        "turn_off_effect": "weapon_power_off_effect", "turn_on_effect": "weapon_power_on_effect",
        "turn_off_speed": "runtime_weapon_power_off_velocity",
        "turn_on_speed": "runtime_weapon_power_on_velocity"},
    "event_data.": {"primary_trigger_byte": "barrel_should_recover",
        "projectile_count": "predicted_projectile_fire_data_count", "projectiles": "predicted_projectile_fire_data"},
    "g_network_configuration.": {"event_relevance": "simulation_events"},
    "item.": {"owner_relation": "inventory_state", "unit_object_index": "inventory_unit_index"},
    "magazine->": {"pending_reload": "shotgun_chambered_timer",
        "predicted_rounds_inventory": "rounds_inventory_delayed",
        "predicted_rounds_loaded": "rounds_loaded_delayed"},
    "iterator.": {"passenger_index": "m_passenger_unit_index"},
    "damage.": {"reporting_info": "damage_reporting_info"},
    "motion->": {"aim_assist": "predicted_aim_assist", "facing": "desired_facing_angles", "flags": "motion_flags",
        "fire": "predicted_weapon_fire", "identifier": "control_context_identifier",
        "zoom": "zoom_level"},
    "other_barrel->": {"crate_index": "crate_projectile_index",
        "secondary_projectile_index": "optional_secondary_projectile_index"},
    "object.": {"object_type": "type"},
    "parent_header->": {"object_type": "type"},
    "target_header->": {"object_type": "type"},
    "options.": {"simulation_type": "game_simulation"},
    "player_motion->": {"aim_assist": "predicted_aim_assist", "fire": "predicted_weapon_fire"},
    "predicted->": {"conical_valid": "conical_random_seed_valid", "impact_valid": "impact_position_valid"},
    "prediction->": {"conical_valid": "conical_random_seed_valid", "impact_valid": "impact_position_valid"},
    "projectile->": {"collision_node": "simulation_collision_object_node_index",
        "collision_object": "simulation_collision_object_index",
        "collision_position": "simulation_collision_object_position", "conical_valid": "conical_data_valid",
        "impact_valid": "impact_data_valid", "object_node_index": "impact_node_index"},
    "result->": {"conical_valid": "conical_data_valid", "impact_valid": "impact_data_valid"},
    "result.": {"conical_valid": "conical_data_valid", "impact_valid": "impact_data_valid"},
    "projectile_definition->": {"conical_distribution": "conical_projection",
        "reporting_type": "damage_reporting_type"},
    "target->": {"entity_index": "impact_entity_index", "gamestate_index": "impact_gamestate_index"},
    "trigger->": {"mispredict_ticks": "recent_spew_timer", "timer": "state_timer", "tracking_ticks": "utility_timer"},
    "trigger_definition->": {"prediction_type": "trigger_prediction_type",
        "charging_damage_response": "charging_continuous_damage_effect_index",
        "cancelled_trigger_throw": "cancel_trigger_throw_cutoff", "charging_effect": "charging_effect_index",
        "barrel_index": "secondary_barrel_index", "primary_barrel": "primary_barrel_index",
        "charging_age_degeneration": "charged_drain_rate",
        "tracking_time": "lock_on_grace_period"},
    "weapon_fire_data->": {"aim_assist": "reconstructed_aim_assist", "primary_trigger": "barrel_should_recover",
        "projectile_count": "predicted_projectile_fire_data_count", "projectiles": "predicted_projectile_fire_data"},
    "unit.": {"gunner_object_index": "weapon_control_unit_index", "targeting": "aim_assist_data"},
    "w->": {"predicted_age": "delayed_age", "prediction_ticks": "predicted_delay_timer"},
    "weapon->": {"trigger_direction": "primary_trigger_direction", "trigger_ticks": "primary_trigger_down_ticks",
        "analog_trigger": "primary_trigger", "analog_value": "barrel_spin",
        "current_state_ticks": "tracked_model_target_index", "f198": "overcharged", "f1a0": "desired_power",
        "prediction_ticks": "predicted_delay_timer", "previous_analog_trigger": "last_primary_trigger",
        "queued_projectile_count": "alternate_shots_loaded", "ready_ticks": "state_timer",
        "time_184": "weapon_disabled_by_reload_timer"},
}


def corrected_members(use):
    parts = re.split(r"(->|\.)", use[0])
    for i in range(len(parts) - 1, 1, -2):
        parts[i] = CORRECTED_MEMBERS.get(parts[i - 2] + parts[i - 1], {}).get(parts[i], parts[i])
    return "".join(parts)


def historical(unit):
    text = subprocess.check_output(["git", "show", DISC_SOURCE + ":tu/" + unit],
                                   cwd=ROOT, encoding="utf-8")
    names = "|".join(map(re.escape, CORRECTED))
    text = re.sub(rf"\b(?:{names})\b", lambda name: CORRECTED[name[0]], text)
    return re.sub(r"\b\w+(?:(?:->|\.)\w+)+", corrected_members, text)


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
