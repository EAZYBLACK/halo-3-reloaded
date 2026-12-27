#ifndef OBJECTS_OBJECT_CLUSTER_PAYLOAD_H
#define OBJECTS_OBJECT_CLUSTER_PAYLOAD_H

#include "math/real_math_types.h"

// bits of s_object_cluster_payload::object_visibility_cull_flags
enum
{
    _object_payload_visibility_invisible_bit = 0,
    _object_payload_visibility_shadowless_bit,
    _object_payload_visibility_dead_biped_bit,
    _object_payload_visibility_predict_resources_bit
};

struct s_object_cluster_payload
{
    signed char object_type;
    unsigned char object_visibility_cull_flags;
    unsigned short object_collision_cull_flags;
    union { real_point3d bounding_sphere_center; long center_words[3]; };
    float bounding_sphere_radius;
};

#endif
