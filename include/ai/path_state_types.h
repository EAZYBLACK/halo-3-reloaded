#ifndef AI_PATH_STATE_TYPES_H
#define AI_PATH_STATE_TYPES_H

#include <stddef.h>
#include "ai/path_types.h"
#include "ai/path_result.h"
#include "ai/path_flying.h"
#include "ai/special_movement_types.h"
#include "ai/reserved_hints.h"

struct path_debug_storage;

// Search records and scratch state, as indexed by path.cpp's heap and hash walkers.
struct path_node
{
    short child_node_index;
    short parent_node_index;
    c_sector_ref parent_node_sector_ref;
    c_sector_ref sector_ref;
    bool step_sector;
    bool perch_sector;
    bool use_distance_metric;
    path_step_source source;
    c_ai_point3d entry_point;
    float linear_distance_to_entry_point, closest_approach_to_attractor, path_distance_from_origin, cumulative_cost;
    float total_cost_estimate;
    short quantized_cost_estimate;
    short depth;
    short heap_location;
    short pad42;
};

struct path_heap_element { short node_index; short quantized_cost_estimate; };

struct path_state
{
    path_input input;
    path_debug_storage *debug;
    c_path_destination destination;
    bool destination_valid;
    path_error_info error_info;
    short closest_node_index;
    float closest_distance, closest_cost_estimate;
    c_ai_point3d closest_point;
    bool force_destructible;
    char padb1;
    short node_count;
    path_node node_list[2048];
    short heap_count;
    path_heap_element heap[2049];
    unsigned short hash_table[8192];
    special_movement movement;
    s_hint_penalty_cache penalty_cache;
    flight_evaluation_cache flight_cache;
};

typedef char path_node_size[(sizeof(path_node) == 0x44) ? 1 : -1];
typedef char path_node_entry_point_offset[(offsetof(path_node, entry_point) == 0x18) ? 1 : -1];
typedef char path_state_size[(sizeof(void *) != 4 || ((sizeof(path_state) == 0x281dc))) ? 1 : -1];
typedef char path_state_error_info_offset[(sizeof(void *) != 4 || ((offsetof(path_state, error_info) == 0x78))) ? 1 : -1];
typedef char path_state_nodes_offset[(sizeof(void *) != 4 || ((offsetof(path_state, node_list) == 0xb4))) ? 1 : -1];
typedef char path_state_cache_offset[(sizeof(void *) != 4 || ((offsetof(path_state, flight_cache) == 0x280ea))) ? 1 : -1];

#endif // AI_PATH_STATE_TYPES_H
