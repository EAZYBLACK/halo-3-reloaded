#ifndef UNITS_BIPED_TYPES_H
#define UNITS_BIPED_TYPES_H

#include <stddef.h>

#include "units/unit_types.h"
#include "ai/sector_ref.h"
#include "physics/character_physics_component.h"
#include "math/matrix_math_types.h"

enum e_biped_flag
{
    _biped_player_accept_melee_aiming_from_unit_bit = 0,
    _biped_ejected_from_seat_bit,
    _biped_effected_by_phantom_this_tick_bit,
    _biped_pathfinding_ground_collision_valid_bit,
    _biped_falling_to_his_death_bit,
    _biped_outside_map_bit,
    _biped_turn_on_pivot_point,
    _biped_debug_melee_in_range_bit,
    _biped_first_person_camera_offset_valid_bit,
    _biped_setting_relaxation_pose_bit,
    _biped_contact_with_ground_bit,
    // Set by the climb program before a hard ping and by an interrupted custom animation; the dead program reads
    // them: 11 lets relaxation start without a relaxable contact, 12 resets the airborne state on activation.
    _biped_request_immediate_ragdoll_bit,
    _biped_request_immediate_dead_airborne_bit,
    _biped_force_ground_fitting_on_bit,
    _biped_magic_deceleration_bit
};

struct _biped_datum {
    union {
        unsigned short flags;
        unsigned char flags_bytes[2];
        c_flags_no_init<e_biped_flag, unsigned short, 11> m_flags;
    };
    short pathfinding_structure_index;
    long last_pathfinding_attempt_time;
    long pathfinding_surface_index;
    c_sector_ref pathfinding_sector;
    long pathfinding_instanced_geometry_index;              // (March biped_verify_surface_reference assert)
    long pathfinding_object_index;
    unsigned long pathfinding_bsp_reference;                // (same assert)
    real_point3d pathfinding_point;
    real_vector3d pathfinding_ground_collision_normal;
    real_point3d pathfinding_ground_collision_point;
    long last_falling_communication_time;
    long bump_object_index;
    signed char bump_ticks;
    signed char jump_control_ticks;
    unsigned char stun_ticks;
    signed char last_known_speed_scale;
    float lean;
    real_vector3d max_analog_movement_controller;
    real_vector3d next_analog_movement_controller;
    long analog_movement_controller_age;
    real_vector3d first_person_camera_offset;
    c_character_physics_component physics;
    // Filler between the physics component and the simulation interpolation block; no in-tree reader uses these bytes.
    char interpolation_padding[0x540 - 0x53c];
    // Simulation interpolation storage.
    object_header_block_reference simulation_interpolation_storage;
    real_point3d root_offset;
    real_vector3d ground_fit_normal;
    float pivot_on_foot_scale;
    float pivot_on_foot_scale_boost;
    real_point3d pivot_point;
    real_vector2d pivot_fixup;
    real_matrix4x3 left_foot_target;
    real_matrix4x3 right_foot_target;
    real_point3d leap_destination;
    real_vector3d leap_destination_normal;
    union {
        struct {
            real_matrix4x3 camera_a;
            real_matrix4x3 camera_b;
            real_matrix4x3 camera_e;
        };
        real_matrix4x3 root_matrix_history[3];
    };
    float landing_recovery_offset;
    float pendulum_scale;
    real_vector3d pendulum_vector;
    float gravity_scale;
    long character_definition_index;                                 // (hs_function swarm branch)
    short death_squad_index;
    unsigned char airborne_intentional_ticks;
    unsigned char ai_combat_status;
};

// Biped state extends the common object and unit state.
struct biped_datum {
    object_datum object;
    _unit_datum unit;
    _biped_datum biped;
};

typedef char biped_types_size[(sizeof(biped_datum) == 0x6b4) ? 1 : -1];
typedef char biped_types_speech_time_offset[(offsetof(biped_datum, biped.last_falling_communication_time) == 0x488) ? 1 : -1];
typedef char biped_types_falling_cooldown_offset[(offsetof(biped_datum, biped.airborne_intentional_ticks) == 0x6b2) ? 1 : -1];
typedef char biped_types_offset_unit[(offsetof(biped_datum, unit) == 0x160) ? 1 : -1];
typedef char biped_types_offset_biped[(offsetof(biped_datum, biped) == 0x448) ? 1 : -1];
typedef char biped_types_offset_physics[(offsetof(biped_datum, biped.physics) == 0x4c0) ? 1 : -1];
typedef char biped_types_offset_camera[(offsetof(biped_datum, biped.root_offset) == 0x544) ? 1 : -1];
typedef char biped_types_offset_leap_destination[(offsetof(biped_datum, biped.leap_destination) == 0x5e0) ? 1 : -1];
typedef char biped_types_offset_leap_destination_normal[(offsetof(biped_datum, biped.leap_destination_normal) == 0x5ec) ? 1 : -1];
typedef char biped_types_offset_swarm_actor[(offsetof(biped_datum, biped.character_definition_index) == 0x6ac) ? 1 : -1];

typedef char biped_types_offset_gravity_scale[(offsetof(biped_datum, biped.gravity_scale) == 0x6a8) ? 1 : -1];
typedef char biped_types_offset_squad[(offsetof(biped_datum, biped.death_squad_index) == 0x6b0) ? 1 : -1];

typedef char biped_types_interpolation_offset[(offsetof(biped_datum, biped.simulation_interpolation_storage) == 0x540) ? 1 : -1];

#endif // UNITS_BIPED_TYPES_H
