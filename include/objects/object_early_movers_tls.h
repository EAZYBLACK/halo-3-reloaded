#ifndef OBJECTS_OBJECT_EARLY_MOVERS_TLS_H
#define OBJECTS_OBJECT_EARLY_MOVERS_TLS_H

#include "math/matrix_math_types.h"

struct s_mover
{
    real_vector3d current_linear_velocity, angular_velocity;
    real_point3d center;
    real_point3d last_frame_center_of_mass;
    real_point3d frame_center_of_mass;
    real_vector3d last_frame_linear_velocity, frame_linear_velocity, last_frame_angular_velocity, angular_velocity2;
    real_matrix4x3 last_frame_transform, transform, step_transform;
    bool valid_last_frame_transform, valid_frame_transform, valid_current_velocities;
    long bsp_count;
    long bsps[8];
};

struct s_object_early_movers_globals
{
    s_mover meta[32];
    long object_indexes[32];
    long object_index_count;
    bool map_initialized;
};

extern "C" __declspec(thread) s_object_early_movers_globals *g_object_early_movers_globals;

#endif
