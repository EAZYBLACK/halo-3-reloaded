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
    long mode;
    bool sub_initialized;
    const s_character_physics_definition *definition;
    unsigned long flags;
    long early_mover_object_index;
    long accepted_early_mover_object_index;
    long havok_component_index;
    const c_animation_manager *animation_manager;
    union {
        float scale;
        float speed;
    };
    e_havok_group havok_group;
    float bank;
    real_point3d position;
    real_point3d animation_position;
    real_vector3d desired_velocity;
    // The sentinel animation starts cleared to NONE/NONE.
    c_animation_id animation;
    long support_component;
    long support_body;
    real_matrix4x3 support_matrix;
    real_vector3d ground_plane;
    float stun_fraction;
    real_vector3d movement_forward;
    float adhesion_velocity_scale;
    bool affected_by_phantom_this_tick;
    real_vector3d resting_surface_normal;
    bool update_size;
    bool in_relaxation_state;
    union {
        bool has_target;
        struct {
            bool has_target;
            union { float physics_radius; float radius; };
            union { float target_physics_radius; float target_radius; };
            real_point3d target_position;
            real_vector3d target_velocity;
        } melee;
    };
    float target_distance;
    real_vector3d throttle;
    union {
        real_point3d current_position;
        real_point3d origin;
        real_point3d target;
    };
    real_vector3d forward;
    real_vector3d up;
    real_vector3d facing;
    real_vector3d aiming;
    union {
        real_vector3d external_velocity;
        real_vector3d target_velocity;
    };
    union {
        real_vector3d early_velocity;
        real_vector3d early_mover_localized_velocity;
    };
    float gravity;
    float boost_power;
    union {
        struct {
            real_vector3d acceleration;
            float acceleration_maximum;
        };
        struct {
            real_vector3d desired_movement_speed;
            float acceleration;
        } flying;
    };
    float airborne_acceleration_maximum;
    const phys_shape *shape;
};

typedef char char_phys_input_size[
    (sizeof(void *) != 4 || ((sizeof(s_character_physics_update_input_datum) == 0x16c) )) ? 1 : -1];
typedef char char_phys_input_definition_offset[
    (sizeof(void *) != 4 || offsetof(s_character_physics_update_input_datum, definition) == 0x8) ? 1 : -1];
typedef char char_phys_input_desired_up_offset[
    (sizeof(void *) != 4 || offsetof(s_character_physics_update_input_datum, resting_surface_normal) == 0xb4) ? 1 : -1];
typedef char char_phys_input_melee_offset[
    (sizeof(void *) != 4 || offsetof(s_character_physics_update_input_datum, melee) == 0xc4) ? 1 : -1];
typedef char char_phys_input_movement_magnitude_offset[
    (sizeof(void *) != 4 || offsetof(s_character_physics_update_input_datum, target_distance) == 0xe8) ? 1 : -1];
typedef char char_phys_input_melee_time_offset[
    (sizeof(void *) != 4 || ((offsetof(s_character_physics_update_input_datum, melee.physics_radius) == 0xc8) )) ? 1 : -1];
typedef char char_phys_input_melee_position_offset[
    (sizeof(void *) != 4 || ((offsetof(s_character_physics_update_input_datum, melee.target_position) == 0xd0) )) ? 1 : -1];
typedef char char_phys_input_melee_velocity_offset[
    (sizeof(void *) != 4 || ((offsetof(s_character_physics_update_input_datum, melee.target_velocity) == 0xdc) )) ? 1 : -1];
typedef char char_phys_input_flying_throttle_offset[
    (sizeof(void *) != 4 || ((offsetof(s_character_physics_update_input_datum, flying.desired_movement_speed) == 0x154) )) ? 1 : -1];
typedef char char_phys_input_flying_acceleration_offset[
    (sizeof(void *) != 4 || ((offsetof(s_character_physics_update_input_datum, flying.acceleration) == 0x160) )) ? 1 : -1];

#endif // PHYSICS_CHARACTER_PHYSICS_INPUT_H
