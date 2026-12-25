#ifndef MATH_PLANE_INTERSECTIONS_H
#define MATH_PLANE_INTERSECTIONS_H

#include "math/real_math_types.h"

bool point_from_planes3d(const real_plane3d *plane0, const real_plane3d *plane1, const real_plane3d *plane2, real_point3d *point);
bool line_from_planes3d(const real_plane3d *plane0, const real_plane3d *plane1, real_point3d *line_point, real_vector3d *line_vector);

#endif // MATH_PLANE_INTERSECTIONS_H
