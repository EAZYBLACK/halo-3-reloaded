#ifndef AI_PATH_DEBUG_STORAGE_H
#define AI_PATH_DEBUG_STORAGE_H

#include <stddef.h>
#include "ai/path_state_types.h"
#include "ai/path_result.h"
#include "ai/obstacle_path_types.h"

// March ai_debug.obj initializes actor_index, time and valid; path.obj saves
// state, then result and 40/4/4 raw/smoothed/avoided path steps, and
// locked at +0x28808, as accessed by path_obstacles.cpp.
struct path_debug_storage
{
    long actor_index;
    long path_time;
    long last_render_id;
    bool valid;
    bool failure;
    short structure_bsp_index;
    short path_traverse_result;
    short path_build_result;
    path_state path_state;
    path_result result;
    short raw_step_count;
    path_step raw_steps[40];
    short smoothed_step_count;
    path_step smoothed_steps[4];
    short avoided_step_count;
    path_step avoided_steps[4];
    bool debug_use_stored_obstacles;
    unsigned short stored_obstacle_step_count;
    struct obstacles path_obstacles[4];
    obstacle_path path_obstacle_paths[4];
};

typedef char path_debug_storage_valid_offset[(offsetof(path_debug_storage, valid) == 0xc) ? 1 : -1];
typedef char path_debug_storage_traverse_result_offset[(offsetof(path_debug_storage, path_traverse_result) == 0x10) ? 1 : -1];
typedef char path_debug_storage_path_state_offset[(sizeof(void *) != 4 || ((offsetof(path_debug_storage, path_state) == 0x14))) ? 1 : -1];
typedef char path_debug_storage_debug_use_stored_obstacles_offset[(sizeof(void *) != 4 || ((offsetof(path_debug_storage, debug_use_stored_obstacles) == 0x28808))) ? 1 : -1];
typedef char path_debug_storage_path_obstacles_offset[(sizeof(void *) != 4 || ((offsetof(path_debug_storage, path_obstacles) == 0x2880c))) ? 1 : -1];

#endif // AI_PATH_DEBUG_STORAGE_H
