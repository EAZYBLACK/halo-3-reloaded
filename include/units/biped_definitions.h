#ifndef UNITS_BIPED_DEFINITIONS_H
#define UNITS_BIPED_DEFINITIONS_H

#include <stddef.h>

#include "tag_files/tag_types.h"
#include "physics/character_physics_definition_types.h"
#include "units/unit_definitions.h"

// bits of biped_definition::flags
enum e_biped_definition_flags
{
    _biped_turns_without_animating_bit = 0,
    _biped_unused4_bit,
    _biped_immune_to_falling_damage_bit,
    _biped_unused0_bit,
    _biped_unused1_bit,
    _biped_unused2_bit,
    _biped_random_speed_increase_bit,
    _biped_unused3_bit,
    _biped_spawn_children_on_destroy_bit,
    _biped_stunned_by_emp_damage_bit,
    _biped_dead_physics_when_stunned_bit,
    _biped_always_ragdoll_when_dead_bit,
    _biped_snap_turns_bit
};

// Biped movement, camera, collision, and leap settings.
struct biped_definition
{
    unit_definition unit;
    float moving_turning_speed;
    unsigned long flags;                         // biped_falling_danger tests bit 2
    float stationary_turning_threshold;
    float jump_velocity;
    float maximum_soft_landing_time;
    float maximum_hard_landing_time;
    float minimum_soft_landing_velocity;
    float minimum_hard_landing_velocity;
    float maximum_hard_landing_velocity;
    float death_hard_landing_velocity;
    float stun_duration;
    float standing_camera_height;
    float crouching_camera_height;
    float crouch_transition_time;
    float fp_camera_interpolation_start_angle;
    float fp_camera_interpolation_end_angle;
    float fp_camera_forward_move_amount;
    float fp_camera_side_move_amount;
    float fp_camera_vertical_move_amount;
    float fp_camera_exclusion_distance;
    float autoaim_width;
    long autoaim_flags;
    float lock_on_distance;
    short runtime_physics_control_node_index;
    float runtime_cosine_stationary_turning_threshold;               // biped_update_turning: flying turn rate when not overridden
    float runtime_crouch_transition_velocity;
    short runtime_pelvis_node_index;
    short runtime_head_node_index;
    float head_shot_death_acceleration_scale;
    s_tag_reference area_damage_effect;
    s_character_physics_definition physics;       // biped_update_turning passes &physics.flying (+0x410)
    s_tag_block contact_points;                   // bipeds.cpp s_biped_definition
    s_tag_reference reanimation_character;        // a dead biped is infectable only with one (swarm_behavior prop_ref_infectable)
    s_tag_reference muffin_reference;    // creature_ground_motor_program infect request
    s_tag_reference death_spawn_character;
    unsigned short death_spawn_count;
    unsigned long leap_flags;
    float interpolation_scale;
    float roll_delay;
    float cannonball_off_axis_scale;
    float cannonball_off_track_scale;
    float cannonball_speed_bounds_lower;
    float cannonball_speed_bounds_upper;
    float anticipation_ratio_bounds_lower;
    float anticipation_ratio_bounds_upper;
    float impact_recovery_bounds_lower;
    float impact_recovery_bounds_upper;
    float leap_arc_value;                    // leap ballistic aim time bound
    float ground_normal_dampening;
    float root_offset_max;
    float root_offset_dampening;
    float root_offset_camera_scale;
    float root_leaning_scale;
    float max_foot_roll_adjustment;
    float max_foot_pitch_adjustment;
    float pivot_on_foot_scale;
    float pivot_min_foot_delta;
    float pivot_stride_length_scale;
    float pivot_throttle_scale;
    float pivot_offset_scale;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char biped_definition_offset_runtime_cosine_stationary_turning_threshold[(offsetof(biped_definition, runtime_cosine_stationary_turning_threshold) == 0x36c) ? 1 : -1];
typedef char biped_definition_offset_moving_turning_speed[(offsetof(biped_definition, moving_turning_speed) == 0x30c) ? 1 : -1];
typedef char biped_definition_offset_flags[(offsetof(biped_definition, flags) == 0x310) ? 1 : -1];
typedef char biped_definition_offset_camera_height[(offsetof(biped_definition, standing_camera_height) == 0x338) ? 1 : -1];
typedef char biped_definition_offset_autoaim_nodes[(offsetof(biped_definition, runtime_pelvis_node_index) == 0x374) ? 1 : -1];
typedef char biped_definition_offset_ground_dampening[(offsetof(biped_definition, ground_normal_dampening) == 0x4b0) ? 1 : -1];
typedef char biped_definition_offset_muffin_reference[(offsetof(biped_definition, muffin_reference) == 0x45c) ? 1 : -1];
typedef char biped_definition_offset_physics_flying[(offsetof(biped_definition, physics.flying) == 0x410) ? 1 : -1];
#endif
typedef char biped_definition_offset_jump_velocity[(offsetof(biped_definition, jump_velocity) == 0x318) ? 1 : -1];
typedef char biped_definition_offset_landing_recovery[(offsetof(biped_definition, maximum_soft_landing_time) == 0x31c) ? 1 : -1];
typedef char biped_definition_offset_maximum_landing[(offsetof(biped_definition, maximum_hard_landing_velocity) == 0x32c) ? 1 : -1];
typedef char biped_definition_offset_contact_points[(offsetof(biped_definition, contact_points) == 0x440) ? 1 : -1];
typedef char biped_definition_offset_reanimation_character[(offsetof(biped_definition, reanimation_character) == 0x44c) ? 1 : -1];

typedef char biped_anticipation_ratio_bounds_lower_offset[(offsetof(biped_definition, anticipation_ratio_bounds_lower) == 0x49c) ? 1 : -1];
typedef char biped_impact_recovery_bounds_lower_offset[(offsetof(biped_definition, impact_recovery_bounds_lower) == 0x4a4) ? 1 : -1];
typedef char biped_anticipation_ratio_bounds_upper_offset[(offsetof(biped_definition, anticipation_ratio_bounds_upper) == 0x4a0) ? 1 : -1];
typedef char biped_impact_recovery_bounds_upper_offset[(offsetof(biped_definition, impact_recovery_bounds_upper) == 0x4a8) ? 1 : -1];
typedef char biped_leap_leap_arc_value_offset[(offsetof(biped_definition, leap_arc_value) == 0x4ac) ? 1 : -1];

typedef char biped_autoaim_flags_offset[(offsetof(biped_definition, autoaim_flags) == 0x360) ? 1 : -1];
typedef char biped_lock_on_distance_offset[(offsetof(biped_definition, lock_on_distance) == 0x364) ? 1 : -1];
typedef char biped_runtime_crouch_transition_velocity_offset[(offsetof(biped_definition, runtime_crouch_transition_velocity) == 0x370) ? 1 : -1];
typedef char biped_head_shot_acceleration_offset[(offsetof(biped_definition, head_shot_death_acceleration_scale) == 0x378) ? 1 : -1];
typedef char biped_death_spawn_character_offset[(offsetof(biped_definition, death_spawn_character.index) == 0x478) ? 1 : -1];
typedef char biped_death_spawn_count_offset[(offsetof(biped_definition, death_spawn_count) == 0x47c) ? 1 : -1];
typedef char biped_stationary_turning_offset[(offsetof(biped_definition, stationary_turning_threshold) == 0x314) ? 1 : -1];
typedef char biped_death_landing_offset[(offsetof(biped_definition, death_hard_landing_velocity) == 0x330) ? 1 : -1];
typedef char biped_crouch_transition_offset[(offsetof(biped_definition, crouch_transition_time) == 0x340) ? 1 : -1];
typedef char biped_area_damage_effect_offset[(offsetof(biped_definition, area_damage_effect.index) == 0x388) ? 1 : -1];
typedef char biped_leap_flags_offset[(offsetof(biped_definition, leap_flags) == 0x480) ? 1 : -1];
typedef char biped_cannonball_roll_offset[(offsetof(biped_definition, cannonball_speed_bounds_lower) == 0x494) ? 1 : -1];
typedef char biped_definition_size[(sizeof(biped_definition) == 0x4e0) ? 1 : -1];
#endif // UNITS_BIPED_DEFINITIONS_H
