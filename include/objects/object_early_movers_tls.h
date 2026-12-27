#ifndef OBJECTS_OBJECT_EARLY_MOVERS_TLS_H
#define OBJECTS_OBJECT_EARLY_MOVERS_TLS_H

#include "math/matrix_math_types.h"

struct s_object_early_movers_globals
{
    struct s_meta
    {
        real_vector3d current_linear_velocity;
        real_vector3d current_angular_velocity;
        real_point3d current_center_of_mass;
        real_point3d last_frame_center_of_mass;
        real_point3d frame_center_of_mass;
        real_vector3d last_frame_linear_velocity;
        real_vector3d frame_linear_velocity;
        real_vector3d last_frame_angular_velocity;
        real_vector3d frame_angular_velocity;
        real_matrix4x3 last_frame_transform;
        real_matrix4x3 frame_transform;
        real_matrix4x3 step_transform;
        bool valid_last_frame_transform;
        bool valid_frame_transform;
        bool valid_current_velocities;
        long bsp_reference_count;
        long bsp_references[8];
    };

    s_meta meta[32];
    long object_indexes[32];
    long object_index_count;
    bool map_initialized;
};

extern "C" __declspec(thread) s_object_early_movers_globals *g_object_early_movers_globals;

#endif
