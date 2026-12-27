#ifndef PHYSICS_HAVOK_VEHICLE_PHYSICS_H
#define PHYSICS_HAVOK_VEHICLE_PHYSICS_H

#include "math/matrix_math_types.h"
#include "game/materials.h"
#include "tag_files/tag_types.h"
#include <stddef.h>
#include "cseries/cseries_wrapped.h"

// bits of s_anti_gravity_point_definition::flags
enum
{
    _anti_gravity_point_definition_gets_damage_from_region_bit = 0
};

struct s_anti_gravity_point_definition
{
    long marker_name;
    unsigned long flags;
    float antigrav_strength;
    float antigrav_offset;
    float antigrav_height;
    float antigrav_damp_fraction;
    float antigrav_normal_k1;
    float antigrav_normal_k0;
    float radius;
    // Reserved bytes in the serialized anti-gravity point definition.
    char pad24[0x32 - 0x24];
    short runtime_damage_source_region_index;
    long damage_source_region_name;
    float damage_error[5];
};

enum e_friction_point_definition_flags
{
    _friction_point_definition_gets_damage_from_region_bit,
    _friction_point_powered_bit,
    _friction_point_front_turning_bit,
    _friction_point_rear_turning_bit,
    _friciton_point_attached_to_e_brake_bit,
    _friction_point_can_be_destroyed_bit
};

struct s_friction_point_definition
{
    long marker_name;
    union
    {
        unsigned long flags;
        c_flags_no_init<e_friction_point_definition_flags, unsigned long, 6> m_flags;
    };
    float fraction_of_total_vehicle_mass;
    float radius;
    float damaged_radius;
    short friction_type;
    float moving_friction_velocity_difference;
    float emergency_brake_moving_friction;
    float emergency_brake_friction;
    float emergency_braking_moving_friction_velocity_difference;
    // Reserved bytes in the serialized friction point definition.
    char pad28[0x3c - 0x28];
    long collision_global_material_name;
    c_global_material_type collision_global_material_type;
    short model_state_friction_point_destroyed;
    long destroyed_region_name;
    long destroyed_runtime_region_index;
};

// bits of s_havok_vehicle_physics_definition::flags
enum
{
    _havok_vehicle_physics_definition_invalid_bit = 0
};

// values of s_havok_vehicle_physics_definition::player_training_vehicle_type
enum player_training_vehicle_type
{
    _player_training_vehicle_type_none = 0,
    _player_training_vehicle_type_warthog,
    _player_training_vehicle_type_warthog_turret,
    _player_training_vehicle_type_ghost,
    _player_training_vehicle_type_banshee,
    _player_training_vehicle_type_tank,
    _player_training_vehicle_type_wraith,
    k_player_training_vehicle_type_count
};

struct s_havok_vehicle_physics_definition
{
    long flags;
    float ground_friction;
    float ground_depth;
    float ground_damp_fraction;
    float ground_moving_friction;
    float ground_plane_minimum_k0;
    float ground_plane_minimum_k1;
    float maximum_normal_force_friction_contribution;
    float anti_gravity_bank_lift;
    float steering_bank_reaction_scale;
    float gravity_scale;
    float radius;
    float maximum_update_distance;
    float maximum_update_period;
    float maximum_remote_update_period;
    s_tag_block anti_gravity_points;
    s_tag_block friction_points;
    s_tag_block phantom_shapes_block;
    signed char player_training_vehicle_type;
    signed char vehicle_size;
    signed char complex_suspension_sample_count;
    union
    {
        struct { float minimum_flipping_angular_velocity; float maximum_flipping_angular_velocity; };
        real_bounds flipping_angular_velocity;
    };
    float crouch_transition_time;
};

struct s_anti_gravity_vehicle_physics_point_datum
{
    real_matrix4x3 rotation_matrix;
    real_point3d position;
    real_vector3d radius;
    real_vector3d velocity;
    real_vector3d force;
    real_vector3d torque;
    char pad70[0x80 - 0x70];
    long object_index;
    bool anti_gravitating;
    bool valid;
    real_point3d local_offset;
    real_vector3d powered_force;
    float antigrav_fraction;
    float antigrav_error;
    float antigrav_height_fraction;
};

struct s_friction_vehicle_physics_point_datum
{
    real_matrix4x3 rotation_matrix;
    real_point3d position;
    real_vector3d radius;
    real_vector3d velocity;
    real_vector3d force;
    real_vector3d torque;
    unsigned char moving_surface;
    real_vector3d surface_velocity;
    long object_index;
    bool on_ground;
    bool sliding;
    bool emergency_braking;
    bool braking;
    float ground_depth;
    float current_radius;
    float normal_force_magnitude;
    float ground_friction_velocity;
    float ground_tire_relative_velocity;
    real_vector3d normal_force;
    real_vector3d ground_plane;
    real_point3d ground_position;
    long plane_object_index;
    c_global_material_type ground_global_material_type;
    char padc6[1];
    bool disabled;
    char ground_friction[0xec - 0xc8];
};

struct s_havok_vehicle_physics_instance
{
    long vehicle_index;
    s_havok_vehicle_physics_definition *physics;
    real_matrix4x3 world_matrix;
    real_matrix3x3 inertia_tensor;
    real_point3d world_center_of_mass;
    float mass;
    float wheel_total_frictional_torque;
    real_vector3d throttle;
    float steering;
    bool is_e_braking;
    bool antigravity_disabled;
    unsigned char cache_invalid;
    long anti_gravity_points_on_slip_surface_count;
    long friction_points_on_slip_surface_count;
    s_anti_gravity_vehicle_physics_point_datum anti_gravity_points[16];
    s_friction_vehicle_physics_point_datum friction_points[16];
};

typedef char havok_vehicle_anti_gravity_point_definition_size[
    (sizeof(s_anti_gravity_point_definition) == 0x4c) ? 1 : -1];
typedef char havok_vehicle_anti_gravity_point_region_offset[
    (offsetof(s_anti_gravity_point_definition, runtime_damage_source_region_index) == 0x32) ? 1 : -1];
typedef char havok_vehicle_friction_point_definition_size[
    (sizeof(s_friction_point_definition) == 0x4c) ? 1 : -1];
typedef char havok_vehicle_physics_definition_size[
    (sizeof(s_havok_vehicle_physics_definition) == 0x70) ? 1 : -1];
typedef char havok_vehicle_anti_gravity_point_size[
    (sizeof(s_anti_gravity_vehicle_physics_point_datum) == 0xac) ? 1 : -1];
typedef char havok_vehicle_friction_point_size[
    (sizeof(s_friction_vehicle_physics_point_datum) == 0xec) ? 1 : -1];
typedef char havok_vehicle_physics_instance_size[
    (sizeof(void *) != 4 || sizeof(s_havok_vehicle_physics_instance) == 0x1a10) ? 1 : -1];
typedef char havok_vehicle_physics_world_matrix_offset[
    (sizeof(void *) != 4 || offsetof(s_havok_vehicle_physics_instance, world_matrix) == 0x08) ? 1 : -1];
typedef char havok_vehicle_physics_inertia_tensor_offset[
    (sizeof(void *) != 4 || offsetof(s_havok_vehicle_physics_instance, inertia_tensor) == 0x3c) ? 1 : -1];
typedef char havok_vehicle_physics_center_of_mass_offset[
    (sizeof(void *) != 4 || offsetof(s_havok_vehicle_physics_instance, world_center_of_mass) == 0x60) ? 1 : -1];
typedef char havok_vehicle_physics_mass_offset[
    (sizeof(void *) != 4 || offsetof(s_havok_vehicle_physics_instance, mass) == 0x6c) ? 1 : -1];
typedef char havok_vehicle_physics_load_torque_offset[
    (sizeof(void *) != 4 || offsetof(s_havok_vehicle_physics_instance, wheel_total_frictional_torque) == 0x70) ? 1 : -1];
typedef char havok_vehicle_physics_throttle_offset[
    (sizeof(void *) != 4 || offsetof(s_havok_vehicle_physics_instance, throttle) == 0x74) ? 1 : -1];
typedef char havok_vehicle_physics_anti_gravity_offset[
    (sizeof(void *) != 4 || offsetof(s_havok_vehicle_physics_instance, anti_gravity_points) == 0x90) ? 1 : -1];
typedef char havok_vehicle_physics_friction_offset[
    (sizeof(void *) != 4 || offsetof(s_havok_vehicle_physics_instance, friction_points) == 0xb50) ? 1 : -1];
typedef char havok_vehicle_friction_material_offset[
    (offsetof(s_friction_vehicle_physics_point_datum, ground_global_material_type) == 0xc4) ? 1 : -1];
typedef char havok_vehicle_friction_surface_material_offset[
    (offsetof(s_friction_vehicle_physics_point_datum, disabled) == 0xc7) ? 1 : -1];
typedef char havok_vehicle_friction_reserved_tail_offset[
    (offsetof(s_friction_vehicle_physics_point_datum, ground_friction) == 0xc8) ? 1 : -1];
typedef char havok_vehicle_anti_gravity_local_physics_object_offset[
    (offsetof(s_anti_gravity_vehicle_physics_point_datum, object_index) == 0x80) ? 1 : -1];
typedef char havok_vehicle_anti_gravity_node_position_offset[
    (offsetof(s_anti_gravity_vehicle_physics_point_datum, local_offset) == 0x88) ? 1 : -1];
typedef char havok_vehicle_friction_contact_velocity_offset[
    (offsetof(s_friction_vehicle_physics_point_datum, surface_velocity) == 0x74) ? 1 : -1];
typedef char havok_vehicle_physics_previous_active_count_offset[
    (sizeof(void *) != 4 || offsetof(s_havok_vehicle_physics_instance, anti_gravity_points_on_slip_surface_count) == 0x88)
        ? 1 : -1];

bool havok_vehicle_physics_instance_new(
    s_havok_vehicle_physics_instance *instance, long vehicle_index, bool is_e_braking, bool update_aabb_phantom);
void havok_vehicle_physics_update(long vehicle_index, s_havok_vehicle_physics_instance *instance, float stopping_force_fraction,
    bool affected_by_slip_surfaces, const real_vector3d *magic_force, const real_vector3d *magic_torque,
    const real_point3d *anti_gravity_point_force_position);

#endif // PHYSICS_HAVOK_VEHICLE_PHYSICS_H
