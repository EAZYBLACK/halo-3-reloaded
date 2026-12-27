#ifndef PHYSICS_SOFT_CEILING_TRIANGLE_TYPES_H
#define PHYSICS_SOFT_CEILING_TRIANGLE_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

struct s_structure_soft_ceiling_triangle {
    real_plane3d plane;
    real_point3d bounding_sphere_center;
    float bounding_sphere_radius;
    real_point3d vertices[3];
};

// Sphere queries use the center and radius between the plane and vertices.
typedef char soft_ceiling_triangle_bounding_sphere_center_offset[(offsetof(s_structure_soft_ceiling_triangle, bounding_sphere_center) == 0x10) ? 1 : -1];
typedef char soft_ceiling_triangle_bounding_sphere_radius_offset[(offsetof(s_structure_soft_ceiling_triangle, bounding_sphere_radius) == 0x1c) ? 1 : -1];
typedef char soft_ceiling_triangle_size[(sizeof(s_structure_soft_ceiling_triangle) == 0x44) ? 1 : -1];

#endif // PHYSICS_SOFT_CEILING_TRIANGLE_TYPES_H
