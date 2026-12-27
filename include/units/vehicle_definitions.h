#ifndef UNITS_VEHICLE_DEFINITIONS_H
#define UNITS_VEHICLE_DEFINITIONS_H

#include <stddef.h>
#include "units/unit_seat.h"
#include "physics/havok_vehicle_physics.h"
#include "units/unit_definitions.h"

struct s_vehicle_human_jeep_definition;

enum e_vehicle_definition_flags
{
    _vehicle_frictionless_with_driver_bit = 0,
    _vehicle_can_trigger_automatically_opening_doors_bit,
    _vehicle_autoaim_when_teamless_bit,
    _vehicle_ai_weapon_cannot_rotate_bit,
    _vehicle_ai_does_not_require_driver_bit,
    _vehicle_ai_driver_enable_bit,
    _vehicle_ai_driver_flying_bit,
    _vehicle_ai_driver_nondirectional_bit,
    _vehicle_ai_driver_hovering_bit,
    _vehicle_noncombat_bit,
    _vehicle_does_not_cause_collision_damage_bit,
    _vehicle_in_huge_vehicle_physics_group_bit,
    _vehicle_allows_wheelie_popping_bit,
    _vehicle_ai_auto_turret
};

struct vehicle_definition : unit_definition
{
    union {
        unsigned long flags;
        c_flags_no_init<e_vehicle_definition_flags, unsigned long, 12> definition_flags;
    };
    union {
        struct {
            s_tag_block human_tank;
            long jeep_count;
            TAG_POINTER(s_vehicle_human_jeep_definition) jeep;
            TAG_POINTER(void) jeep_definition;
            s_tag_block human_plane;
            s_tag_block alien_scout;
            s_tag_block alien_fighter;
            s_tag_block turret;
            s_tag_block mantis;
            s_tag_block vtol;
            s_tag_block chopper;
            s_tag_block guardian;
        };
        s_tag_block physics_types[10];
    };
    s_havok_vehicle_physics_definition physics;
    float runtime_crouch_transition_velocity;                         // vehicle_program_update, +0x3f8
    float seat_entrance_acceleration_scale;
    float seat_exit_acceleration_scale;
    float blur_speed;                              // vehicle_program_update, +0x404
    long flip_message;
    s_tag_reference suspension_sound;
    s_tag_reference special_effect;
    s_tag_reference driver_boost_damage_effect_or_response;
    s_tag_reference rider_boost_damage_effect_or_response;
};

typedef char vehicle_definition_radius_offset[(offsetof(vehicle_definition, bounding_radius) == 4) ? 1 : -1];

typedef char vehicle_definition_model_offset[(offsetof(vehicle_definition, model.index) == 0x40) ? 1 : -1];
typedef char vehicle_definition_ai_properties_offset[(offsetof(vehicle_definition, ai_properties) == 0xa0) ? 1 : -1];
typedef char vehicle_definition_boost_peak_power_offset[(offsetof(vehicle_definition, boost_peak_power) == 0x2d0) ? 1 : -1];
typedef char vehicle_definition_flags_offset[(offsetof(vehicle_definition, flags) == 0x30c) ? 1 : -1];
typedef char vehicle_definition_human_tank_offset[(offsetof(vehicle_definition, human_tank) == 0x310) ? 1 : -1];
typedef char vehicle_definition_jeep_offset[(offsetof(vehicle_definition, jeep) == 0x320) ? 1 : -1];
typedef char vehicle_definition_guardian_offset[(offsetof(vehicle_definition, guardian) == 0x37c) ? 1 : -1];
typedef char vehicle_definition_physics_offset[(offsetof(vehicle_definition, physics) == 0x388) ? 1 : -1];
typedef char vehicle_definition_gravity_scale_offset[(offsetof(vehicle_definition, physics.gravity_scale) == 0x3b0) ? 1 : -1];
typedef char vehicle_definition_friction_count_offset[(offsetof(vehicle_definition, physics.friction_points.count) == 0x3d0) ? 1 : -1];
typedef char vehicle_definition_vehicle_size_offset[(offsetof(vehicle_definition, physics.vehicle_size) == 0x3e9) ? 1 : -1];

typedef char vehicle_definition_physics_types_offset[(offsetof(vehicle_definition, physics_types) == 0x310) ? 1 : -1];

typedef char vehicle_definition_special_effect_offset[(offsetof(vehicle_definition, special_effect.index) == 0x428) ? 1 : -1];

typedef char vehicle_power_rate_offset[(offsetof(vehicle_definition, runtime_crouch_transition_velocity) == 0x3f8) ? 1 : -1];
typedef char vehicle_damage_threshold_offset[(offsetof(vehicle_definition, blur_speed) == 0x404) ? 1 : -1];
typedef char vehicle_suspension_sound_offset[(offsetof(vehicle_definition, suspension_sound.index) == 0x418) ? 1 : -1];

typedef char vehicle_definition_seats_offset[(offsetof(vehicle_definition, seats) == 0x2a0) ? 1 : -1];
typedef char vehicle_flip_message_offset[(offsetof(vehicle_definition, flip_message) == 0x408) ? 1 : -1];
typedef char vehicle_seat_entrance_acceleration_scale_offset[(offsetof(vehicle_definition, seat_entrance_acceleration_scale) == 0x3fc) ? 1 : -1];
typedef char vehicle_seat_exit_acceleration_scale_offset[(offsetof(vehicle_definition, seat_exit_acceleration_scale) == 0x400) ? 1 : -1];
typedef char vehicle_driver_boost_damage_effect_or_response_offset[(offsetof(vehicle_definition, driver_boost_damage_effect_or_response.index) == 0x438) ? 1 : -1];
typedef char vehicle_rider_boost_damage_effect_or_response_offset[(offsetof(vehicle_definition, rider_boost_damage_effect_or_response.index) == 0x448) ? 1 : -1];

#endif
