#ifndef PHYSICS_HAVOK_UTILITIES_H
#define PHYSICS_HAVOK_UTILITIES_H

// Functions defined in tu/blamlibxbox/havok_utilities.cpp that other units call.

class c_global_material_type;
class phys_box_volume;
class phys_mat3;
class phys_rigid_body;
class phys_shape;
class phys_transform;
class phys_vec4;
struct real_matrix3x3;
struct real_matrix4x3;
union real_point3d;
union real_vector3d;
struct s_havok_ray_test;
struct phys_hit_point;
struct s_location;
enum e_havok_group;

bool calculate_shape_fixed_position(const phys_shape *shape, long ignore_object_index, e_havok_group havok_group,
    const real_matrix4x3 *new_transform, const real_vector3d *center_of_mass_offset, real_point3d *final_position,
    s_location *location, float minimum_xy_radius, float max_search_radius, bool fix_below_new_position,
    const real_point3d *position_to_raycast_from, long object_to_ignore_in_ray_cast_index);

void calculate_model_region_and_permutation_from_physics_model_region_and_permutation(
    long object_index, long model_definition_index, long physics_model_region_index, long physics_model_permutation_index, long *model_region_index, long *model_permutation_index);

// match: 0x26cb18: noalias preserves collector output stores across this call.
extern "C" __declspec(noalias) bool calculate_havok_surface_collision(bool accept_negative_surface_collisions, bool calculate_material_type,
    bool collide_with_environment, long havok_component_index_to_ignore, const phys_hit_point &cd_point, float maximum_distance,
    float *result_distance, unsigned char *result_is_conveyor_surface, real_vector3d *result_conveyor_surface_velocity, real_point3d *result_contact_position,
    real_vector3d *result_collision_normal, c_global_material_type *result_global_material_type, long *result_havok_component_index,
    long *result_contact_rigid_body_index, long *result_structure_bsp_index, long *result_surface_flags);

void phys_mat3_from_matrix3x3(class phys_mat3 * _sym_p0, struct real_matrix3x3 const * matrix);
bool havok_ray_cast(s_havok_ray_test *ray_test, e_havok_group havok_group, long primary_havok_component_to_ignore_index, long secondary_havok_component_to_ignore_index);
bool havok_ray_cast_in_aabb_phantom(long havok_component_index, s_havok_ray_test *ray_test);
bool havok_ray_cast_in_aabb_phantom(phys_box_volume *aabb_phantom, s_havok_ray_test *ray_test, long primary_havok_component_to_ignore_index, long secondary_havok_component_to_ignore_index);
void havok_object_halt_keyframed_rigid_bodies(long object_index);
void phys_transform_from_matrix4x3(phys_transform *transform, const real_matrix4x3 *matrix);
long havok_object_compute_rigid_body_index_of_node(long object_index, long node_index);
float calculate_acceleration_magnitude(bool govern_velocity, bool acceleration_as_force, float mass, float target,
    float acceleration, float velocity_towards_target, float maximum_velocity, float dead_radius, float hookes_law_e, bool disable_damping, float *scale);
bool calculate_closest_point_and_normal_on_havok_component(long havok_component_index, const real_point3d *origin,
    real_point3d *closest_point, real_vector3d *closest_normal);
bool havok_calculate_sphere_vs_triangle_collision(const real_point3d *sphere_center, float sphere_radius,
    const real_point3d *triangle_vertex0, const real_point3d *triangle_vertex1, const real_point3d *triangle_vertex2, real_vector3d *normal, float *penetration_depth);
float calculate_havok_shape_bounding_sphere_radius(const phys_shape *shape, float *minimum_dimension,
    float *minimum_dimension_of_largest_shape, long *convex_shape_count, long *phantom_shape_count);
void havok_object_keyframed_rigid_bodies_to_node_transforms(long object_index, bool keyframe_immediate);
bool calculate_havok_shape_properties_recursive(const phys_shape *shape, const phys_rigid_body *rigid_body,
    const real_point3d *position, unsigned int key, float *friction, float *restitution, c_global_material_type *global_material_type);
extern "C" int havok_object_havok_group_estimate(long object_index, long rigid_body_size);
extern "C" void calculate_havok_shape_properties(const phys_shape *shape, const phys_rigid_body *rigid_body,
    const real_point3d *position, unsigned long packed_surface, float *friction, float *restitution,
    c_global_material_type *global_material_type);


// An hkVector4 holds a point in its first three lanes.
inline real_point3d *real_point3d_from_hkVector4_in_place(phys_vec4 *v)
{
    return reinterpret_cast<real_point3d *>(v);
}

// Data defined in tu/blamlibxbox/havok_utilities.cpp that other units use.

class c_havok_component;

extern "C" const real_vector3d fudge_vectors[];

bool simple_fix_havok_object_position(long object_index, long object_to_ignore_index, float minimum_xy_radius, e_havok_group havok_group);

extern "C" bool calculate_sphere_fixed_position(float radius, float initial_search_radius, e_havok_group havok_group,
    long maximum_iteration_count, long ignore_object_index,
    const real_point3d *new_position, const real_point3d *position_to_raycast_from, long object_to_ignore_in_ray_cast_index, real_point3d *final_position, bool fix_below_new_position);

#endif // PHYSICS_HAVOK_UTILITIES_H
