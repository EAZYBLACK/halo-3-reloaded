#ifndef ITEMS_PROJECTILE_DEFINITIONS_H
#define ITEMS_PROJECTILE_DEFINITIONS_H

#include <stddef.h>
#include "objects/object_definitions.h"
#include "game/material_constants.h"

// bits of projectile_definition::targeting_flags, behavior_equipment_projectile_datum::projectile_flags
enum e_projectile_definition_flags
{
    _projectile_oriented_along_velocity_bit = 0,
    _projectile_aim_ballistic_bit,
    _projectile_detonation_max_time_if_attached_bit,
    _projectile_super_combining_explosion_bit,
    _projectile_damage_scales_based_on_distance_bit,
    _projectile_instantaneous_update_bit,
    _projectile_steering_adjusts_orientation_bit,
    _projectile_do_not_error_up_steering_bit,
    _projectile_can_track_behind_itself_bit,
    _projectile_do_robotron_steering_bit,
    _projectile_affected_by_phantom_volumes_bit,
    _projectile_does_chubby_test_bit,
    _projectile_notifies_target_units_bit,
    _projectile_use_ground_detonation_when_attached_bit,
    _projectile_ai_minor_tracking_threat,
    _projectile_dangerous_when_inactive,
    _projectile_ai_stimulus_when_attached,
    _projectile_overpenedetonation_bit,
    _projectile_no_impact_effects_on_bounce_bit,
    _projectile_force_overpenetration_on_units_for_great_justice_bit
};

// values of projectile_definition::detonation_timer_mode
enum e_detonation_timer_modes
{
    _detonation_timer_normal = 0,
    _detonation_timer_once_bounced,
    _detonation_timer_when_at_rest,
    _detonation_timer_once_bounced_anywhere,
    k_detonation_timer_modes_count
};

struct projectile_definition {
  _object_definition object;
  union {
    unsigned long targeting_flags;
    // Xbox big-endian halfword view used by AI projectile attachment.
#if defined(_XBOX) && !defined(__clang__)
    struct { unsigned short targeting_flags_upper; unsigned short targeting_flags_lower; };
#else
    struct { unsigned short targeting_flags_lower; unsigned short targeting_flags_upper; };
#endif
  };
  short detonation_timer_mode;
  short impact_noise;
  float collision_radius;
  float arming_time;
  float danger_radius;
  float detonation_minimum_time;
  float detonation_maximum_time;
  float detonation_minimum_velocity;
  float detonation_maximum_range;
  float bounce_detonation_maximum_range;
  short detonation_noise;
  short super_detonation_projectile_count;
  float super_detonation_time;
  s_tag_reference detonation_timer_started;
  s_tag_reference airborne_detonation_effect;
  s_tag_reference ground_detonation_effect;
  s_tag_reference detonation_damage;
  s_tag_reference attached_detonation_damage;
  s_tag_reference super_detonation_effect;
  s_tag_reference super_detonation_damage;
  s_tag_reference detonation_sound;
  union { unsigned char damage_reporting_type; unsigned char reporting_type; };
  s_tag_reference super_attached_detonation_damage;
  float material_effect_radius;
  s_tag_reference flyby_sound;
  s_tag_reference stationary_impact_effect;
  s_tag_reference object_impact_effect;
  s_tag_reference impact_damage;
  float boarding_detonation_time;
  s_tag_reference boarding_detonation_damage;
  s_tag_reference boarding_attached_detonation_damage;
  float air_gravity_scale;
  float air_minimum_damage_distance;
  float air_maximum_damage_distance;
  float water_gravity_scale;
  float water_minimum_damage_distance;
  float water_maximum_damage_distance;
  float initial_velocity;
  float final_velocity;
  float ai_velocity_scale_normal;
  float ai_velocity_scale_legendary;
  float guided_angular_velocity_lower_bound;
  float guided_angular_velocity_upper_bound;
  float guided_angular_velocity_at_rest;
  float initial_velocity_end_distance;
  float final_velocity_start_distance;
  float runtime_oo_acceleration_distance;
  float leading_fraction;
  float guided_projectile_outer_range_error_radius;
  float autoaim_leading_max_time;
  s_tag_block material_responses;
  s_tag_block brute_grenade;
  s_tag_block fire_bomb_grenade;
  s_tag_block conical_projection;
};


typedef char projectile_definition_initial_velocity_offset[(offsetof(projectile_definition, initial_velocity) == 0x23c) ? 1 : -1];
typedef char projectile_definition_reporting_type_offset[(offsetof(projectile_definition, reporting_type) == 0x1a8) ? 1 : -1];
#if defined(_XBOX) && !defined(__clang__)
typedef char projectile_definition_targeting_upper_offset[(offsetof(projectile_definition, targeting_flags_upper) == 0xf8) ? 1 : -1];
#else
typedef char projectile_definition_targeting_upper_offset[(offsetof(projectile_definition, targeting_flags_upper) == 0xfa) ? 1 : -1];
#endif
typedef char projectile_definition_danger_radius_offset[(offsetof(projectile_definition, danger_radius) == 0x108) ? 1 : -1];
typedef char projectile_definition_targeting_offset[(offsetof(projectile_definition, targeting_flags) == 0xf8) ? 1 : -1];
typedef char projectile_definition_guided_offset[(offsetof(projectile_definition, initial_velocity) == 0x23c) ? 1 : -1];
typedef char projectile_definition_size[(sizeof(projectile_definition) == 0x2a0) ? 1 : -1];
typedef char projectile_collision_radius_offset[(offsetof(projectile_definition, collision_radius) == 0x100) ? 1 : -1];
typedef char projectile_super_detonation_time_offset[(offsetof(projectile_definition, super_detonation_time) == 0x124) ? 1 : -1];
typedef char projectile_detonation_timer_started_offset[(offsetof(projectile_definition, detonation_timer_started) == 0x128) ? 1 : -1];
typedef char projectile_stationary_impact_effect_offset[(offsetof(projectile_definition, stationary_impact_effect) == 0x1d0) ? 1 : -1];
typedef char projectile_air_damage_lower_offset[(offsetof(projectile_definition, air_minimum_damage_distance) == 0x228) ? 1 : -1];
typedef char projectile_water_damage_lower_offset[(offsetof(projectile_definition, water_minimum_damage_distance) == 0x234) ? 1 : -1];
typedef char projectile_acceleration_upper_offset[(offsetof(projectile_definition, final_velocity_start_distance) == 0x25c) ? 1 : -1];
typedef char projectile_autoaim_lead_offset[(offsetof(projectile_definition, autoaim_leading_max_time) == 0x26c) ? 1 : -1];

#endif
