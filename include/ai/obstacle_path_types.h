#ifndef AI_OBSTACLE_PATH_TYPES_H
#define AI_OBSTACLE_PATH_TYPES_H
#include <stddef.h>
#include "ai/path_obstacle_types.h"
#include "ai/sector_ref.h"
// Full 0x38-byte search node, matching path_obstacle_avoidance.cpp's avoidance_step.
struct obstacle_node
{
    real_point3d point;
    c_sector_ref sector;
    real_vector2d direction;
    float distance;
    short obstacle_index;
    short disc_index;
    bool obstacle_direction_index;
    bool turning_point;
    short obstructed_goal_step_indices[2];
    float total_distance;
    short previous_step_index;
    short child_count, children_failed_count, blocking_obstacle_index;
    bool failed;
};
struct obstacle_path
{
    float radius;
    bool ignore_broken_surfaces;
    const obstacles *obstacles_ref;
    real_point3d goal;
    c_sector_ref goal_sector;
    short goal_obstacle;
    short goal_step_index;
    short best_goal_blocked_step_index;
    float best_goal_blocked_distance;
    short projection_axis;
    bool projection_sign;
    bool goal_found_exactly;
    bool ignore_optional;
    short step_count;
    obstacle_node nodes[64];
    short heap_count;
    short heap[64];
    union { unsigned short partial; short blocking_obstacle_index; };
};
typedef char obstacle_node_size[(sizeof(obstacle_node) == 0x38) ? 1 : -1];
typedef char obstacle_path_nodes_offset[(sizeof(void *) != 4 || ((offsetof(obstacle_path, nodes) == 0x30))) ? 1 : -1];
typedef char obstacle_path_size[(sizeof(void *) != 4 || ((sizeof(obstacle_path) == 0xeb4))) ? 1 : -1];
#endif
