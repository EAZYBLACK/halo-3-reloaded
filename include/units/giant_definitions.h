#ifndef UNITS_GIANT_DEFINITIONS_H
#define UNITS_GIANT_DEFINITIONS_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "units/unit_definitions.h"

struct giant_buckle_parameters
{
    float buckle_lower_time;
    long buckle_lower_curve_type;
    float buckle_raise_time;
    long buckle_raise_curve_type;
    float buckle_pause_time[4];
    float buckle_gravity_scale;
    long buckle_marker;
    float facing_scan_distance;
    float side_scan_distance;
    long forward_scan_step;
    long side_scan_step;
    float buckle_pitch_min;
    float buckle_pitch_max;
    float buckle_roll_min;
    float buckle_roll_max;
    long buckle_animation;
    long descending_overlay_animation;
    long paused_overlay_animation;
    float descending_overlay_scale;
    float paused_overlay_scale;
};

struct giant_definition : unit_definition
{
    unsigned long flags;
    float acceleration_time;
    float deceleration_time;
    float minimum_playback_scale;
    float elevation_change_rate;
    float max_vertical_reach;
    long buckle_settings_count;
    TAG_POINTER(giant_buckle_parameters) buckle_settings;
    TAG_POINTER(void) buckle_settings_definition;
    float ankle_ik_scale;
};

typedef char giant_variant_size[(sizeof(giant_buckle_parameters) == 0x5c) ? 1 : -1];
typedef char giant_variant_buckle_animation_offset[(offsetof(giant_buckle_parameters, buckle_animation) == 0x48) ? 1 : -1];
typedef char giant_variant_descending_overlay_animation_offset[(offsetof(giant_buckle_parameters, descending_overlay_animation) == 0x4c) ? 1 : -1];
typedef char giant_tag_acceleration_time_offset[(offsetof(giant_definition, acceleration_time) == 0x310) ? 1 : -1];
typedef char giant_tag_flags_offset[(offsetof(giant_definition, flags) == 0x30c) ? 1 : -1];
typedef char giant_tag_buckle_settings_offset[(offsetof(giant_definition, buckle_settings) == 0x328) ? 1 : -1];

typedef char giant_tag_buckle_settings_definition_offset[(offsetof(giant_definition, buckle_settings_definition) == 0x32c) ? 1 : -1];
typedef char giant_tag_playback_rate_offset[(offsetof(giant_definition, minimum_playback_scale) == 0x318) ? 1 : -1];
typedef char giant_tag_ankle_ik_scale_offset[(offsetof(giant_definition, ankle_ik_scale) == 0x330) ? 1 : -1];
typedef char giant_tag_size[(sizeof(giant_definition) == 0x334) ? 1 : -1];

#endif // UNITS_GIANT_DEFINITIONS_H
