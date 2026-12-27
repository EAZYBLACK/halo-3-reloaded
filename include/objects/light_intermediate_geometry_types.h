#ifndef OBJECTS_LIGHT_INTERMEDIATE_GEOMETRY_TYPES_H
#define OBJECTS_LIGHT_INTERMEDIATE_GEOMETRY_TYPES_H

#include "math/real_math_types.h"

struct light_intermediate_geometry {
    bool valid;
    union {
        struct {
            float diffuse_radius;
            float specular_radius;
            float maximum_radius;
        } sphere;
        struct {
            real_vector3d skew;
            float length;
            real_vector2d projection;
            float inverse_aspect;
            real_point2d size;
            float falloff_distance;
            float cutoff_distance;
            real_point2d cutoff_size;
            real_point3d cutoff_position;
        } frustum;
    };
};

#endif // OBJECTS_LIGHT_INTERMEDIATE_GEOMETRY_TYPES_H
