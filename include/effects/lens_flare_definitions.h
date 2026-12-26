#ifndef EFFECTS_LENS_FLARE_DEFINITIONS_H
#define EFFECTS_LENS_FLARE_DEFINITIONS_H

#include <stddef.h>
#include "cseries/cseries.h"
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"
#include "math/function_definitions.h"

struct s_lens_flare_color_function
{
    string_id input_string_id;
    string_id range_string_id;
    short output_modifier_type;
    short pad10;
    string_id output_modifier_string_id;
    c_function_definition function;
};

// bits of s_lens_flare_reflection::flags
enum
{
    _lens_flare_reflection_rotate_from_center_of_screen_bit = 0,
    _lens_flare_reflection_radius_scaled_by_distance_bit,
    _lens_flare_reflection_radius_scaled_by_occlusion_bit,
    _lens_flare_reflection_unused_bit,
    _lens_flare_reflection_ignore_external_color_bit,
    _lens_flare_reflection_unused1_bit
};

struct s_lens_flare_reflection
{
    word flags;
    short pad2;
    short bitmap_index;
    short pad6;
    float rotation_offset;
    float radius_lower_bounds;
    float radius_upper_bounds;
    float brightness_lower_bounds;
    float brightness_upper_bounds;
    float modulation_factor;
    real_rgb_color color;
    float tint_power;
};

// bits of s_lens_flare_definition::animation_flags
enum
{
    _lens_flare_animation_synchronized_bit = 0
};

// bits of s_lens_flare_definition::flags
enum
{
    _lens_flare_sun_bit = 0,
    _lens_flare_no_occlusion_test_bit,
    _lens_flare_only_render_in_first_person_bit,
    _lens_flare_only_render_in_third_person_bit,
    _lens_flare_fade_in_more_quickly_bit,
    _lens_flare_fade_out_more_quickly_bit,
    _lens_flare_scale_by_marker_bit
};

struct s_lens_flare_definition
{
    float falloff_angle;
    float cutoff_angle;
    union { float occlusion_offset_radius; float direction_offset; };
    union { float occlusion_offset_direction; struct { short orientation; short occlusion_inner_radius_scale_enum; }; };
    float near_fade_begin_distance;
    float near_fade_end_distance;
    float far_fade_begin_distance;
    float far_fade_end_distance;
    s_tag_reference bitmap;
    word flags;
    short runtime_flags;
    short corona_rotation_function;
    short corona_rotation_pad;
    float corona_rotation_function_scale;
    short effect_falloff_function;
    short effect_pad;
    s_tag_block reflections;
    word animation_flags;
    short animation_pad;
    s_tag_block time_brightness_animation;
    s_tag_block age_brightness_animation;
    s_tag_block time_color_animation;
    s_tag_block age_color_animation;
    s_tag_block time_rotation_animation;
    s_tag_block age_rotation_animation;
};

typedef char lens_flare_falloff_offset[(offsetof(s_lens_flare_definition, effect_falloff_function) == 0x3c) ? 1 : -1];
typedef char lens_flare_definition_size[(sizeof(s_lens_flare_definition) == 0x98) ? 1 : -1];

#endif
