#ifndef OBJECTS_LIGHT_GEOMETRY_TYPES_H
#define OBJECTS_LIGHT_GEOMETRY_TYPES_H

#include "math/matrix_math_types.h"
#include "math/real_math_types.h"
#include "memory/data_types.h"
#include "objects/light_intermediate_geometry_types.h"

struct light_geometry {
    long geometry_type;
    float frustum_near_width;
    float frustum_height_scale;
    float field_of_view;
    float falloff_distance;
    float cutoff_distance;
    bool valid;
    real_vector3d basis_right;
    float origin_offset;
    real_point3d origin;
    light_intermediate_geometry intermediate;
};

#endif // OBJECTS_LIGHT_GEOMETRY_TYPES_H
