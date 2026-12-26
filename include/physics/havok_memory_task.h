#ifndef PHYSICS_HAVOK_MEMORY_TASK_H
#define PHYSICS_HAVOK_MEMORY_TASK_H

#include "physics/havok_memory_level_types.h"

extern "C" { extern __declspec(thread) long *g_havok_game_state; }
// Two task timestamps: structure BSP initialization and garbage collection.
static __forceinline long *havok_memory_task_times() { return g_havok_game_state; }
extern "C" unsigned char havok_cull_objects(int, unsigned char, int, int);
#endif
