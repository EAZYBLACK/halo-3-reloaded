#ifndef MOTOR_MOVER_ACTION_STATE_H
#define MOTOR_MOVER_ACTION_STATE_H

#include "ai/interaction_target.h"
#include "math/real_math_types.h"
#include "units/action_request.h"
#include <stddef.h>

// The mover's action block (mover_datum::action): 108 bytes, cleared by mover_new.
struct s_action_state
{
    char header_bytes[12];
    long throw_object_index;
    long throw_type_index;
    union {
        char action_flags_bytes[4];
        struct { signed char smash_type; unsigned char smash_blind; } smash;
    };
    long smash_object_index;
    union {
        char task_storage[32];
        short smash_object_ticks;
        struct {
            char task_prefix_storage[16];
            bool phase_destination_valid;
            char vector_alignment[3];
            real_point3d phase_destination;
        } surge;
    };
    long player_melee_state;
    union {
        char target_storage[28];
        bool prediction_active;
        struct {
            char target_prefix_storage[8];
            short emit_ai_ticks;
            short squad_index;
            short fire_team_index;
            short location_index;
        } emit_ai;
        struct { char target_prefix_storage[18]; unsigned char deployed; } turret;
        struct { char target_prefix_storage[16]; short stow_weapon; } berserk;
        struct {
            char target_prefix_storage[20];
            long morph_character_definition_index;
            unsigned char morph_propagate;
            bool morph_to_pending;
            bool morph_hostile;
        } morph;
    };
    union {
        c_interaction_target interaction_target;
        s_action_hoist_reference hoist_target;
    };
    long infection_spew_spawner_index;
    long last_player_melee_resolved_time;
};

typedef char mover_prediction_active_offset[(offsetof(s_action_state, prediction_active) == 64) ? 1 : -1];

// Layout checks for the action-specific views of the shared unions.
typedef char mover_action_size[(sizeof(s_action_state) == 0x6c) ? 1 : -1];
typedef char mover_smash_target_offset[(offsetof(s_action_state, smash_object_index) == 0x18) ? 1 : -1];
typedef char mover_smash_object_ticks_offset[(offsetof(s_action_state, smash_object_ticks) == 0x1c) ? 1 : -1];
typedef char mover_surge_flag_offset[(offsetof(s_action_state, surge.phase_destination_valid) == 0x2c) ? 1 : -1];
typedef char mover_surge_phase_destination_offset[(offsetof(s_action_state, surge.phase_destination) == 0x30) ? 1 : -1];
typedef char mover_emit_emit_ai_ticks_offset[(offsetof(s_action_state, emit_ai.emit_ai_ticks) == 0x48) ? 1 : -1];
typedef char mover_emit_flags_offset[(offsetof(s_action_state, turret.deployed) == 0x52) ? 1 : -1];
typedef char mover_berserk_offset[(offsetof(s_action_state, berserk.stow_weapon) == 0x50) ? 1 : -1];
typedef char mover_morph_offset[(offsetof(s_action_state, morph.morph_character_definition_index) == 0x54) ? 1 : -1];
typedef char mover_hoist_offset[(offsetof(s_action_state, hoist_target) == 0x5c) ? 1 : -1];

#endif // MOTOR_MOVER_ACTION_STATE_H
