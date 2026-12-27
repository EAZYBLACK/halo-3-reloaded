#ifndef MATH_COLLISIONS_SIMPLE_H
#define MATH_COLLISIONS_SIMPLE_H

// Functions defined in tu/blamlibxbox/collisions_simple.cpp that other units call.

struct real_matrix4x3;
union real_point3d;
union real_vector3d;

bool collision_point_in_sphere(const real_point3d *point, const real_point3d *sphere_center, float sphere_radius);
bool collision_point_in_cylinder(const real_point3d *point, const real_matrix4x3 *cylinder_matrix, float cylinder_radius, float cylinder_height, float *out_distance_from_axis);
bool collision_point_in_pill(const real_point3d *point, const real_matrix4x3 *pill_matrix, float pill_radius, float height, float *);
bool collision_point_in_cone(const real_point3d *point, const real_matrix4x3 *cone_matrix, const real_vector3d *cone_axis, float cone_length,
	float base_radius, float *out_axial_distance_from_endpoint, float *out_radial_distance_from_cone_axis);
bool collision_point_in_box(const real_point3d *point, const real_matrix4x3 *box_matrix, float width, float length, float height);

#endif // MATH_COLLISIONS_SIMPLE_H
