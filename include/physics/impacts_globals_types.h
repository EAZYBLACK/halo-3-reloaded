#ifndef PHYSICS_IMPACTS_GLOBALS_TYPES_H
#define PHYSICS_IMPACTS_GLOBALS_TYPES_H
#include <stddef.h>

// The orphaned-impacts resume cursor follows the Havok-visible fields.
struct s_impact_globals
{
    long highest_score_index;
    long sorted_indexes[32];
    bool disconnected_from_physics;
    long object_iteration_next_absolute_index;
};
typedef char impacts_globals_resume_offset[(offsetof(s_impact_globals, object_iteration_next_absolute_index) == 0x88) ? 1 : -1];
typedef char impacts_globals_size[(sizeof(s_impact_globals) == 0x8c) ? 1 : -1];
extern "C" { extern __declspec(thread) s_impact_globals *g_impacts_globals; }

#endif
