#ifndef AI_OBSTACLE_PROFILE_H
#define AI_OBSTACLE_PROFILE_H

#include "math/real_math.h"
struct special_movement;
struct biped_datum;

struct s_obstacle_profile
{
    real_point3d center;
    float radius;
    special_movement *movement;
    long flags;
    biped_datum *biped;
    short ignore_size;
    short swipable_size;
    short leapable_size_min;
    short leapable_size_max;
    bool moving_along_facing;
    bool broadly_moving_along_facing;
    real_vector3d movement_direction;
    real_vector3d facing_direction;
    bool in_vehicle;
    long ignore_source_object_index;
    long ignore_target_object_index;
    float projected_min_z;
    float projected_max_z;
    __forceinline float forward_projection(const real_vector3d *vector) const
    {
        return dot_product3d(vector, &movement_direction);
    }
};

typedef char obstacle_profile_size[(sizeof(void *) != 4 || ((sizeof(s_obstacle_profile) == 0x54))) ? 1 : -1];
#endif
