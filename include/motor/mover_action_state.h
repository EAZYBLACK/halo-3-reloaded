#ifndef MOTOR_MOVER_ACTION_STATE_H
#define MOTOR_MOVER_ACTION_STATE_H

#include "ai/interaction_target.h"
#include "math/real_math_types.h"
#include <stddef.h>

// bits of s_action_state::flags
enum
{
    _unit_action_vehicle_exit_to_standing_bit = 0,
    _unit_action_vehicle_exit_and_detach_bit,
    _unit_action_vehicle_ejection_kill_bit,
    _unit_action_reload_dont_stop_on_interruption_bit,
    _unit_action_suppress_weapon_ready_bit
};

// values of s_action_state::throw_state
enum
{
    _throw_idle = 0,
    _throw_wind_up,
    _throw_in_hand,
    _throw_ending,
    k_throw_state_count
};

// values of s_action_state::smash_type, action_request::smash_direction
enum
{
    _action_smash_forward = 0,
    _action_smash_left,
    _action_smash_right,
    k_action_smash_direction_count
};

// What a character remembers about the actions it is carrying out (mover_datum::action), cleared by mover_new.
struct s_action_state
{
    unsigned long flags;                       // 1 exit to standing, 2 exit and detach, 4 killed by the ejection, 8 reloading, 16 readying a weapon
    short timer;

    // The grenade or equipment being thrown.
    signed char throw_state;
    bool throw_predicted;
    signed char throw_ticks;
    signed char throw_full_power_ticks;
    signed char throw_completion_ticks;
    long throw_object_index;
    long throw_type_index;

    signed char smash_type;
    signed char smash_blind;
    long smash_object_index;
    short smash_object_ticks;

    short resurrection_ticks;
    real_point3d perch_jump_target_point;
    bool phase_destination_valid;
    real_point3d phase_destination;

    // A player's melee strike.
    long player_melee_state;
    signed char player_melee_prediction;
    unsigned char player_melee_scale;
    signed char player_melee_tick;
    signed char player_melee_attack_tick;
    signed char player_melee_combo_tick;
    signed char player_melee_end_tick;
    bool player_melee_reached_attack_frame;
    bool player_melee_resolved;

    short emit_ai_ticks;
    short emit_ai_squad_index;
    short emit_ai_fire_team_index;
    short emit_ai_starting_location_index;
    short berserk_stow_weapon;
    bool turret_deployed;

    long morph_character_definition_index;
    bool morph_propagate;
    bool morph_to_pending;
    bool morph_hostile;

    c_interaction_target interaction_target;   // the hint or object being vaulted or hoisted onto
    long infection_spew_spawner_index;
    long last_player_melee_resolved_time;
};

typedef char mover_action_size[(sizeof(s_action_state) == 0x6c) ? 1 : -1];
typedef char mover_action_throw_state_offset[(offsetof(s_action_state, throw_state) == 0x6) ? 1 : -1];
typedef char mover_action_throw_object_offset[(offsetof(s_action_state, throw_object_index) == 0xc) ? 1 : -1];
typedef char mover_action_smash_type_offset[(offsetof(s_action_state, smash_type) == 0x14) ? 1 : -1];
typedef char mover_action_smash_object_offset[(offsetof(s_action_state, smash_object_index) == 0x18) ? 1 : -1];
typedef char mover_action_smash_object_ticks_offset[(offsetof(s_action_state, smash_object_ticks) == 0x1c) ? 1 : -1];
typedef char mover_action_phase_valid_offset[(offsetof(s_action_state, phase_destination_valid) == 0x2c) ? 1 : -1];
typedef char mover_action_phase_destination_offset[(offsetof(s_action_state, phase_destination) == 0x30) ? 1 : -1];
typedef char mover_action_melee_state_offset[(offsetof(s_action_state, player_melee_state) == 0x3c) ? 1 : -1];
typedef char mover_action_melee_tick_offset[(offsetof(s_action_state, player_melee_tick) == 0x42) ? 1 : -1];
typedef char mover_action_emit_ai_ticks_offset[(offsetof(s_action_state, emit_ai_ticks) == 0x48) ? 1 : -1];
typedef char mover_action_berserk_offset[(offsetof(s_action_state, berserk_stow_weapon) == 0x50) ? 1 : -1];
typedef char mover_action_turret_offset[(offsetof(s_action_state, turret_deployed) == 0x52) ? 1 : -1];
typedef char mover_action_morph_offset[(offsetof(s_action_state, morph_character_definition_index) == 0x54) ? 1 : -1];
typedef char mover_action_interaction_target_offset[(offsetof(s_action_state, interaction_target) == 0x5c) ? 1 : -1];
typedef char mover_action_melee_time_offset[(offsetof(s_action_state, last_player_melee_resolved_time) == 0x68) ? 1 : -1];

#endif // MOTOR_MOVER_ACTION_STATE_H
