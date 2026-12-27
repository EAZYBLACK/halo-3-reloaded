#ifndef AI_TASK_GROUP_TYPES_H
#define AI_TASK_GROUP_TYPES_H

// bits of c_clump_behavior_state::flags
enum e_group_behavior_state_flags
{
    _group_behavior_combat_started_bit = 0
};

struct c_clump_behavior_state
{
    short current_state;
    short flags;
    long state_timer;
};

typedef char task_group_size[(sizeof(c_clump_behavior_state) == 8) ? 1 : -1];

#endif // AI_TASK_GROUP_TYPES_H
