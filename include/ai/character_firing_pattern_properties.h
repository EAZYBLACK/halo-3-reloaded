#ifndef AI_CHARACTER_FIRING_PATTERN_PROPERTIES_H
#define AI_CHARACTER_FIRING_PATTERN_PROPERTIES_H

#include "tag_files/tag_types.h"

struct character_firing_pattern {
 float rate_of_fire, target_track_fraction, target_lead_fraction, burst_origin_radius;
 float burst_origin_angle, burst_return_length_lower_bound, burst_return_length_upper_bound, burst_return_angle;
 float burst_duration_lower_bound, burst_duration_upper_bound, burst_separation_lower_bound, burst_separation_upper_bound;
 float weapon_damage_modifier, projectile_error_angle, burst_maximum_angular_velocity, burst_maximum_error_angle;
};

struct character_firing_pattern_properties
{
    s_tag_reference weapon;
    c_typed_tag_block<character_firing_pattern> firing_patterns;
};

typedef char character_firing_pattern_properties_size[(sizeof(character_firing_pattern_properties) == 0x1c) ? 1 : -1];

#endif
