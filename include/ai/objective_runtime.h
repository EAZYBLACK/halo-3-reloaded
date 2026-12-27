#ifndef AI_OBJECTIVE_RUNTIME_H
#define AI_OBJECTIVE_RUNTIME_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "memory/data_types.h"
#include "cseries/cseries_wrapped.h"
#include "ai/task_group_types.h"

enum e_task_record_flags
{
    _task_record_latched_on_bit = 0,
    _task_record_latched_off_bit = 1,
    _task_record_broken_bit = 2,
    _task_record_script_has_run_bit = 3,
    _task_record_script_needs_to_run_bit = 4,
    _task_record_has_been_active_bit = 5,
    _task_record_has_been_occupied_bit = 6,
    _task_record_dialogue_has_played_bit = 7,
    _task_record_dialogue_needs_to_play_bit = 8,
    _task_record_search_allowed_bit = 9,
    _task_record_search_requested_bit = 10,
    _task_record_engage_allowed_bit = 11
};

// Runtime records, distinct from the scenario s_objective and s_task tag data.
// Objective records are 10 bytes and task records are 56 bytes.
struct s_objective_datum
{
    unsigned short identifier;
    short first_task_record_index;
    short first_squad_index;
    short first_unassigned_squad;
    union
    {
        short last;
        struct { bool changed; };
    };
};

struct s_task_record
{
    long leader;
    short body_count;
    short lowest_rank;
    short highest_rank;
    c_flags_no_init<e_task_record_flags, short, 12> flags;
    long broken_time;
    long tracker_time; // behavior search cooldown.
    long engage_request_time;
    long group_grenade_time;
    short current_count;
    short lifetime_count;
    long mean_position_update_time;
    real_point3d mean_position;
    c_clump_behavior_state behavior_state;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char objective_record_size[(sizeof(s_objective_datum) == 10) ? 1 : -1];
typedef char task_record_size[(sizeof(s_task_record) == 56) ? 1 : -1];
typedef char task_record_behavior_state_offset[(offsetof(s_task_record, behavior_state) == 0x30) ? 1 : -1];
#endif

#endif // AI_OBJECTIVE_RUNTIME_H
