#ifndef PHYSICS_CHARACTER_PHYSICS_INPUT_H
#define PHYSICS_CHARACTER_PHYSICS_INPUT_H

#include <stddef.h>

#include "animations/animation_id.h"
#include "physics/havok_group_types.h"
#include "math/matrix_math_types.h"

struct s_character_physics_definition;
class c_animation_manager;
class phys_shape;

struct s_character_physics_update_input_datum {
    // bits of s_character_physics_update_input_datum::flags
    enum e_flag
    {
        _connected_to_physics_bit = 0,
        _at_rest_bit,
        _airborne_bit,
        _has_contact_with_ground_bit,
        _slipping_bit,
        _stunned_bit,
        _climb_anything_bit,
        _ground_plane_relative_slopes_bit,
        _urgent_transition_to_idle_state_bit,
        _physically_controlled_rotation_bit,
        _has_early_mover_localized_velocity_bit,
        _magic_deceleration_bit
    };

    long mode;
    bool sub_initialized;
    const s_character_physics_definition *character_physics_definition;
    unsigned long flags;
    long early_mover_object_index;
    long accepted_early_mover_object_index;
    long havok_component_index;
    const c_animation_manager *animation_manager;
    float movement_scale;
    e_havok_group havok_group;
    struct s_flying {
        float bank;
    } flying;
    struct s_sentinel {
        real_point3d position;
        real_point3d animation_position;
        real_vector3d desired_velocity;
        // The sentinel animation starts cleared to NONE/NONE.
        c_animation_id animation_id;
    } sentinel;
    struct s_ground {
        long last_support_havok_component_index;
        long last_support_rigid_body_index;
        real_matrix4x3 last_support_havok_component_matrix;
        real_vector3d ground_plane;
        float stun_fraction;
        real_vector3d movement_forward;
        float adhesion_velocity_scale;
        bool affected_by_phantom_this_tick;
    } ground;
    struct s_dead {
        real_vector3d resting_surface_normal;
        bool update_size;
        bool in_relaxation_state;
    } dead;
    struct s_melee {
        bool has_target;
        float physics_radius;
        float target_physics_radius;
        real_point3d target_position;
        real_vector3d target_velocity;
        float target_distance;
    } melee;
    real_vector3d throttle;
    real_point3d position;
    real_vector3d forward;
    real_vector3d up;
    real_vector3d desired_facing_vector;
    real_vector3d aiming;
    real_vector3d velocity;
    real_vector3d early_mover_localized_velocity;
    float gravity;
    float boost_power;
    real_vector3d desired_movement_speed;
    float acceleration_maximum;
    float airborne_acceleration_maximum;
    const phys_shape *shape_switch_request;
};

typedef char char_phys_input_size[
    (sizeof(void *) != 4 || ((sizeof(s_character_physics_update_input_datum) == 0x16c) )) ? 1 : -1];
typedef char char_phys_input_definition_offset[
    (sizeof(void *) != 4 || offsetof(s_character_physics_update_input_datum, character_physics_definition) == 0x8) ? 1 : -1];
typedef char char_phys_input_desired_up_offset[
    (sizeof(void *) != 4 || offsetof(s_character_physics_update_input_datum, dead.resting_surface_normal) == 0xb4) ? 1 : -1];
typedef char char_phys_input_melee_offset[
    (sizeof(void *) != 4 || offsetof(s_character_physics_update_input_datum, melee) == 0xc4) ? 1 : -1];
typedef char char_phys_input_movement_magnitude_offset[
    (sizeof(void *) != 4 || offsetof(s_character_physics_update_input_datum, melee.target_distance) == 0xe8) ? 1 : -1];
typedef char char_phys_input_melee_time_offset[
    (sizeof(void *) != 4 || ((offsetof(s_character_physics_update_input_datum, melee.physics_radius) == 0xc8) )) ? 1 : -1];
typedef char char_phys_input_melee_position_offset[
    (sizeof(void *) != 4 || ((offsetof(s_character_physics_update_input_datum, melee.target_position) == 0xd0) )) ? 1 : -1];
typedef char char_phys_input_melee_velocity_offset[
    (sizeof(void *) != 4 || ((offsetof(s_character_physics_update_input_datum, melee.target_velocity) == 0xdc) )) ? 1 : -1];
typedef char char_phys_input_flying_throttle_offset[
    (sizeof(void *) != 4 || ((offsetof(s_character_physics_update_input_datum, desired_movement_speed) == 0x154) )) ? 1 : -1];
typedef char char_phys_input_flying_acceleration_offset[
    (sizeof(void *) != 4 || ((offsetof(s_character_physics_update_input_datum, acceleration_maximum) == 0x160) )) ? 1 : -1];

#endif // PHYSICS_CHARACTER_PHYSICS_INPUT_H
