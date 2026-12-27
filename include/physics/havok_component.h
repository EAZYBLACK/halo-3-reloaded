#ifndef PHYSICS_HAVOK_COMPONENT_H
#define PHYSICS_HAVOK_COMPONENT_H

// Functions defined in tu/blamlibxbox/havok_component.cpp.

class phys_world_object;
struct s_data_array;
extern s_data_array *g_havok_component_data;

long havok_component_new(long object_index);
long havok_entity_get_havok_component_index(class phys_world_object const * _sym_p0);
long havok_entity_get_havok_component_rigid_body_index(class phys_world_object const * _sym_p0);
long havok_entity_get_structure_bsp_index(class phys_world_object const * _sym_p0);
void havok_entity_set_havok_component_index(phys_world_object *world_object, long havok_component_index);
void havok_entity_set_structure_bsp_index(phys_world_object *world_object, long structure_bsp_index);
void havok_component_construct(long havok_component_index);
extern "C" void muffin_datum_update(long muffin_datum_index, float time);
extern "C" bool entity_belongs_in_phantom(long havok_component_index, long body_havok_component_index, long body_rigid_body_index, long physics_model_material_index);
extern "C" void s3tc_compute_dxt5a_palette(unsigned short *colors, unsigned char color_a, unsigned char color_b);

class phys_motor;
struct s_physics_model_instance;
struct s_physics_model_motor_reference;

phys_motor *build_motor_from_motor_reference(const s_physics_model_instance *instance, const s_physics_model_motor_reference *reference, float *power);

class c_havok_component;
class phys_mat3;
class phys_rigid_body;
class phys_shape;
class phys_transform;
class phys_vec4;
union real_point3d;
union real_vector3d;

extern "C" void havok_component_align_rigid_bodies_to_object_tranform(c_havok_component *component, long havok_component_index, bool editor_update, bool ignore_infinite_inertia_tensors);
extern "C" void havok_component_get_rigid_body_pre_simulation_linear_velocity_at_point(c_havok_component *component, long rigid_body_index, real_vector3d *result_linear_velocity, const real_point3d *world_point);
extern "C" phys_rigid_body *havok_component_build_rigid_body(c_havok_component *component, const phys_shape *shape, float maximum_penetration_depth_scale,
    bool can_use_mopps, const phys_vec4 *center_of_mass, float friction, float restitution, const phys_mat3 *inertia_tensor,
    float mass, long motion_type, const phys_transform *transform, long collision_layer, bool does_not_collide_with_self, bool only_collide_with_environment, float linear_damping,
    float angular_damping);
extern "C" void havok_component_update_phantoms(c_havok_component *component, bool phantom_on);
extern "C" void havok_component_force_activate(c_havok_component *component, unsigned char reset_timers);

extern "C" {
extern const float k_maximum_collector_distance;
}

#endif // PHYSICS_HAVOK_COMPONENT_H
