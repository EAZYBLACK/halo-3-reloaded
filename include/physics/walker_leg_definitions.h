#ifndef PHYSICS_WALKER_LEG_DEFINITIONS_H
#define PHYSICS_WALKER_LEG_DEFINITIONS_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "math/matrix_math_types.h"
#include "tag_files/tag_types.h"

struct s_walker_physics_leg
{
    signed char leg_group;
    signed char leg_side;
    signed char leg_side_order;
    bool valid;
    long hip_node_a_name;
    long hip_node_b_name;
    long knee_node_a_name;
    long knee_node_b_name;
    long knee_marker_names[16];
    unsigned long flags;
    real_vector3d initial_hip_to_foot_offset;
    real_vector3d initial_origin_to_hip_offset;
    float upper_leg_length;
    float lower_leg_length;
    float ankle_offset;
    float lift_height;
    short runtime_foot_marker_group_index;
    short runtime_foot_node_index;
    short runtime_hip_node_index;
    short runtime_knee_node_index;
    real_point3d plant_constraint_position;
    real_vector3d planted_normal;
};

typedef char walker_leg_initial_hip_to_foot_offset_offset[(offsetof(s_walker_physics_leg, initial_hip_to_foot_offset) == 0x58) ? 1 : -1];
typedef char walker_leg_upper_leg_length_offset[(offsetof(s_walker_physics_leg, upper_leg_length) == 0x70) ? 1 : -1];
typedef char walker_leg_runtime_foot_node_index_offset[(offsetof(s_walker_physics_leg, runtime_foot_node_index) == 0x82) ? 1 : -1];
typedef char walker_leg_definition_size[(sizeof(s_walker_physics_leg) == 0xa0) ? 1 : -1];

struct s_walker_constraint_bodies
{
    long name;
    short rigid_body_a;
    short rigid_body_b;
    real_matrix4x3 bodies[2];
};

#endif // PHYSICS_WALKER_LEG_DEFINITIONS_H
