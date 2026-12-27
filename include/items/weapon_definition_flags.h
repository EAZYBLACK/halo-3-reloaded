#ifndef ITEMS_WEAPON_DEFINITION_FLAGS_H
#define ITEMS_WEAPON_DEFINITION_FLAGS_H

enum e_weapon_definition_flags
{
    _weapon_vertical_heat_display_bit = 0,
    _weapon_mutually_exclusive_triggers_bit,
    _weapon_attacks_on_bump_bit,
    _weapon_must_be_readied_bit,
    _weapon_doesnt_count_toward_maximum_bit,
    _weapon_aim_assists_only_when_zoomed_bit,
    _weapon_prevents_grenade_throwing_bit,
    _weapon_must_be_picked_up_bit,
    _weapon_holds_triggers_when_dropped_bit,
    _weapon_prevents_melee_attack_bit,
    _weapon_detonates_when_dropped_bit,
    _weapon_cannot_fire_at_maximum_age_bit,
    _weapon_secondary_trigger_overrides_grenades_bit,
    _weapon_support_bit,
    _weapon_enables_unit_integrated_night_vision_bit,
    _weapon_non_players_use_melee_damage_bit,
    _weapon_forces_no_binoculars_bit,
    _weapon_loop_first_person_firing_animation,
    _weapon_prevents_crouching_bit,
    _weapon_cannot_fire_while_boosting_bit,
    _weapon_use_empty_melee_when_empty,
    _weapon_uses_third_person_camera_bit,
    _weapon_can_be_dual_wielded_bit,
    _weapon_can_only_be_dual_wielded_bit,
    _weapon_melee_only_bit,
    _weapon_cannot_fire_if_parent_dead_bit,
    _weapon_ages_with_each_kill_bit,
    _weapon_uses_old_dual_weapon_error_bit,
    _weapon_allows_unaimed_lunge_bit,
    _weapon_cannot_be_used_by_player_bit,
    _weapon_hold_first_person_firing_animation,
    _weapon_has_strict_deviation_angle_bit
};

#endif // ITEMS_WEAPON_DEFINITION_FLAGS_H
