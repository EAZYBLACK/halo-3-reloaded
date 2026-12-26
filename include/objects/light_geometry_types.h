#ifndef OBJECTS_LIGHT_GEOMETRY_TYPES_H
#define OBJECTS_LIGHT_GEOMETRY_TYPES_H

#include "math/matrix_math_types.h"
#include "math/real_math_types.h"
#include "memory/data_types.h"
#include "objects/light_intermediate_geometry_types.h"

// values of light_geometry::geometry_type, light_definition::geometry_type
enum
{
    _light_type_spherical = 0,
    _light_type_frustum,
    NUMBER_OF_LIGHT_TYPES
};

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
