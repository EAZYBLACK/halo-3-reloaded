#ifndef GAME_DYNAMIC_SPAWN_INFLUENCER_TYPES_H
#define GAME_DYNAMIC_SPAWN_INFLUENCER_TYPES_H

#include "math/matrix_math_types.h"

// values of s_dynamic_spawn_influencer::shape
enum e_dynamic_spawn_influencer_shape
{
    _spawn_influencer_shape_cylinder = 0,
    _spawn_influencer_shape_pill,
    _spawn_influencer_shape_cone,
    _spawn_influencer_shape_box,
    _spawn_influencer_shape_sphere,
    k_spawn_influencer_shape_count
};

struct s_dynamic_spawn_influencer
{
    unsigned char shape;
    unsigned char type;
    short team_designator;
    float full_weight_radius, falloff_radius, height;
    real_matrix4x3 transform;
    float raw_weight;
};

#endif // GAME_DYNAMIC_SPAWN_INFLUENCER_TYPES_H
