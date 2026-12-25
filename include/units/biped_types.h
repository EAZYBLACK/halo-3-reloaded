#ifndef UNITS_BIPED_TYPES_H
#define UNITS_BIPED_TYPES_H

#include <stddef.h>

#include "units/unit_types.h"
#include "ai/sector_ref.h"
#include "physics/character_physics_component.h"
#include "math/matrix_math_types.h"

enum e_biped_flag {
    _biped_pathfinding_ground_collision_valid_bit = 3,
    _biped_falling_to_his_death_bit = 4,
    _biped_out_of_map = 5,
    _biped_turn_on_pivot_point = 6,
    // Set by the climb program before a hard ping and by an interrupted custom animation; the dead program reads
    // them: 11 lets relaxation start without a relaxable contact, 12 resets the airborne state on activation.
    _biped_request_immediate_ragdoll_bit = 11,
    _biped_request_immediate_dead_airborne_bit = 12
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
    // Filler between the lean input and the camera offset; no in-tree reader uses these bytes.
    char camera_offset_padding[0x4b4 - 0x498];
    real_vector3d first_person_camera_offset;
    c_character_physics_component physics;
    // Filler between the physics component and the simulation interpolation block; no in-tree reader uses these bytes.
    char interpolation_padding[0x540 - 0x53c];
    // Simulation interpolation storage.
    s_object_block_reference simulation_interpolation_storage;
    real_point3d root_offset;
    real_vector3d ground_fit_normal;
    float pivot_on_foot_scale;
    float pivot_on_foot_scale_boost;
    real_point3d pivot_point;
    real_vector2d pivot_fixup;
    real_matrix4x3 left_foot_target;
    real_matrix4x3 right_foot_target;
    union {
        struct {
            real_point3d leap_destination;                  // (leap_anticipation_submit)
            real_vector3d leap_destination_normal;
        };
        real_vector3d leap_arrival_velocity;                // (leap_anticipation_finished)
    };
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
