#ifndef AI_TASK_GROUP_STATE_H
#define AI_TASK_GROUP_STATE_H

struct c_clump_behavior_state;

typedef bool (*group_state_override_proc)(float *a, float *b);
typedef short (*group_state_next_state_proc)(c_clump_behavior_state *group, float *a, float *b);
struct group_behavior_state { short state; group_state_override_proc override; group_state_next_state_proc next_state; };

extern "C" { extern group_behavior_state k_task_group_state_definitions[]; }

#endif // AI_TASK_GROUP_STATE_H
