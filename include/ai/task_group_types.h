#ifndef AI_TASK_GROUP_TYPES_H
#define AI_TASK_GROUP_TYPES_H

struct c_clump_behavior_state
{
    short current_state;
    short flags;
    long state_timer;
};

typedef char task_group_size[(sizeof(c_clump_behavior_state) == 8) ? 1 : -1];

#endif // AI_TASK_GROUP_TYPES_H
