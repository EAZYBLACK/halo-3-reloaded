#ifndef EFFECTS_EFFECT_EVENT_DEFINITIONS_H
#define EFFECTS_EFFECT_EVENT_DEFINITIONS_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

// bits of effect_part_definition::flags
enum e_effect_part_flags
{
    _effect_part_definition_world_down_bit = 0,
    _effect_part_definition_offset_sphere_bit,
    _effect_part_definition_never_attached_bit,
    _effect_part_definition_disabled_for_debugging_bit,
    _effect_part_definition_draw_regardless_of_distance_bit,
    _effect_part_definition_make_every_tick_bit,
    _effect_part_definition_inherit_parent_variant_bit,
    _effect_part_definition_batched_aoe_damage_bit
};

struct effect_acceleration_definition {
    short environment;
    short disposition;
    short location_index;
    float acceleration;
    float inner_cone_angle;
    float outer_cone_angle;
};

// bits of effect_event_definition::flags
enum
{
    _effect_event_definition_disabled_for_debugging_bit = 0,
    _effect_event_definition_particles_die_when_orphaned_bit
};

struct effect_event_definition {
    long name;
    unsigned long flags;
    unsigned char priority;
    float skip_fraction;
    real_bounds delay_bounds;
    real_bounds duration_bounds;
    s_tag_block parts;
    s_tag_block accelerations;
    s_tag_block particle_systems;
};

// bits of effect_location_definition::flags
enum e_effect_location_flags
{
    _effect_location_optional_bit = 0,
    _effect_location_destructible_bit,
    _effect_location_track_subframe_movements_bit
};

struct effect_location_definition {
    long marker_name;
    unsigned long flags;
    unsigned char priority;
};

// bits of effect_part_definition::a_scales, effect_part_definition::b_scales
enum
{
    _effect_part_type_scale_bit = 5
};

struct effect_part_definition {
    short environment;
    short disposition;
    short location_index;
    short secondary_location_index;
    unsigned short flags;
    unsigned char priority;
    unsigned char camera_mode;
    unsigned long runtime_tag_reference_base_class_tag;
    s_tag_reference reference;
    float velocity_lower_bound;
    float velocity_upper_bound;
    real_euler_angles2d velocity_euler_angles;
    float velocity_cone_angle;
    float angular_velocity_lower_bound;
    float angular_velocity_upper_bound;
    float radius_modifier_lower_bound;
    float radius_modifier_upper_bound;
    real_point3d offset;
    struct { float yaw, pitch; } euler_angles;
    unsigned long a_scales;
    unsigned long b_scales;
};

typedef char effect_acceleration_size[(sizeof(effect_acceleration_definition) == 0x14) ? 1 : -1];
typedef char effect_event_parts_offset[(offsetof(effect_event_definition, parts) == 0x20) ? 1 : -1];
typedef char effect_location_size[(sizeof(effect_location_definition) == 0xc) ? 1 : -1];
typedef char effect_location_flags_offset[(offsetof(effect_location_definition, flags) == 4) ? 1 : -1];
typedef char effect_part_tag_offset[(offsetof(effect_part_definition, reference) + offsetof(s_tag_reference, index) == 0x1c) ? 1 : -1];

#endif
