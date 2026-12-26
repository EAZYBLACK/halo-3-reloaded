#ifndef AI_CLUMP_DATUM_H
#define AI_CLUMP_DATUM_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "ai/joint_behavior_types.h"
#include "ai/task_group_types.h"

// bits of clump_datum::fought_flags
enum e_clump_fought_flags
{
    _clump_fought_brutes = 0,
    _clump_fought_flood
};

// values of clump_datum::behavior_current_state, c_clump_behavior_state::current_state
enum
{
    _group_state_idle = 0,
    _group_state_postcombat,
    _group_state_searching,
    _group_state_attacking,
    k_group_state_count
};

// Per-clump AI state.
struct clump_datum {
    short identifier;
    short spare_after_identifier;
    real_point3d position;
    short num_members;
    short team_index;
    float nearest_player_distance;
    float membership_radius;
    long first_prop_index;
    long first_actor_index;
    bool active;
    bool giant_clump;
    short refresh_timer;
    long last_active_time;
    float importance_threshold;
    float min_importance;
    float max_salience;
    short importance_threshold_freeze_ticks;
    short fought_flags; // clump_new and clump_update_behavior_state reset this counter.
    union {
        c_clump_behavior_state behavior_state;
        struct {
            short behavior_current_state;
            short state_flags;
            long behavior_state_timer;
        };
    };
    float max_clump_perception_distance;
    long last_new_enemy_sighted_time;
    long last_relevance_time;
    unsigned char contains_disposable;
    bool enemy_sighted_vocalized;
    short death_count;
    long dialogue_state;
    char spare_after_dialogue_state[0x64 - 0x58];
    // behavior_scared_by_leader_deactivate writes game time
    long behavior_check_timer[1];                             // One-entry reference list.
    invitation_data invitations[10];
};
typedef clump_datum s_clump_datum;

typedef char clump_datum_size[(sizeof(clump_datum) == 0x108) ? 1 : -1];
typedef char clump_datum_invitations_offset[(offsetof(clump_datum, invitations) == 0x68) ? 1 : -1];
typedef char clump_datum_scared_time_offset[(offsetof(clump_datum, behavior_check_timer) == 0x64) ? 1 : -1];
typedef char clump_datum_nearest_player_distance_offset[(offsetof(clump_datum, nearest_player_distance) == 0x14) ? 1 : -1];
typedef char clump_datum_active_offset[(offsetof(clump_datum, active) == 0x24) ? 1 : -1];
typedef char clump_datum_giant_clump_offset[(offsetof(clump_datum, giant_clump) == 0x25) ? 1 : -1];
typedef char clump_datum_last_active_offset[(offsetof(clump_datum, last_active_time) == 0x28) ? 1 : -1];
typedef char clump_datum_activation_offset[(offsetof(clump_datum, importance_threshold) == 0x2c) ? 1 : -1];
typedef char clump_datum_min_importance_offset[(offsetof(clump_datum, min_importance) == 0x30) ? 1 : -1];
typedef char clump_datum_max_salience_offset[(offsetof(clump_datum, max_salience) == 0x34) ? 1 : -1];
typedef char clump_datum_acquisition_delay_offset[(offsetof(clump_datum, importance_threshold_freeze_ticks) == 0x38) ? 1 : -1];
typedef char clump_datum_behavior_current_state_offset[(offsetof(clump_datum, behavior_current_state) == 0x3c) ? 1 : -1];
typedef char clump_datum_perception_distance_offset[(offsetof(clump_datum, max_clump_perception_distance) == 0x44) ? 1 : -1];
typedef char clump_datum_visible_enemy_offset[(offsetof(clump_datum, last_relevance_time) == 0x4c) ? 1 : -1];
typedef char clump_datum_disposable_offset[(offsetof(clump_datum, contains_disposable) == 0x50) ? 1 : -1];

typedef char clump_behavior_state_offset[(offsetof(clump_datum, behavior_state) == 0x3c) ? 1 : -1];
typedef char clump_state_counter_offset[(offsetof(clump_datum, fought_flags) == 0x3a) ? 1 : -1];
typedef char clump_last_new_enemy_sighted_time_offset[(offsetof(clump_datum, last_new_enemy_sighted_time) == 0x48) ? 1 : -1];

typedef char clump_fought_flags_offset[(offsetof(clump_datum, fought_flags) == 0x3a) ? 1 : -1];

typedef char clump_datum_behavior_check_timer_offset[(offsetof(clump_datum, behavior_check_timer) == 0x64) ? 1 : -1];

#endif // AI_CLUMP_DATUM_H
