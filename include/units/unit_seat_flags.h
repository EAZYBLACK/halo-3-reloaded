#ifndef UNITS_UNIT_SEAT_FLAGS_H
#define UNITS_UNIT_SEAT_FLAGS_H

enum e_unit_seat_flags
{
    _unit_seat_is_invisible_bit = 0,
    _unit_seat_is_locked_bit,
    _unit_seat_is_driver_bit,
    _unit_seat_is_gunner_bit,
    _unit_seat_has_third_person_camera_bit,
    _unit_seat_allows_weapons_bit,
    _unit_seat_third_person_on_enter_bit,
    _unit_seat_slave_first_person_camera_bit,
    _unit_seat_allow_vehicle_communication_animations_bit,
    _unit_seat_not_valid_without_driver_bit,
    _unit_seat_allow_noncombatants_bit,
    _unit_seat_boarding_bit,
    _unit_seat_ai_firing_disabled_at_full_acceleration,
    _unit_seat_boarding_enter_seat_bit,
    _unit_seat_boarding_must_have_passenger,
    _unit_seat_occupant_causes_open_close_bit,
    _unit_seat_not_for_player_bit,
    _unit_seat_not_for_non_player_bit,
    _unit_seat_is_player_only_gunner_bit,
    _unit_seat_is_invisible_under_major_damage_bit,
    _unit_seat_rider_can_be_melee_instant_killed_bit,
    _unit_seat_leader_preference,
    _unit_seat_allows_exit_and_detach,
    _unit_seat_blocks_headshots_bit,
    _unit_seat_exits_to_ground,
    _unit_seat_close_early_open_late_bit,
    _unit_seat_bounds_relative_to_attachment_bit,
    _unit_seat_ai_firing_disabled,
    _unit_seat_close_early_open_early_bit,
    _unit_seat_close_late_open_late_bit,
    _unit_seat_prevents_stowing_bit
};

#endif // UNITS_UNIT_SEAT_FLAGS_H
