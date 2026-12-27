#ifndef MAIN_MAIN_RENDER_PREDICTION_TYPES_H
#define MAIN_MAIN_RENDER_PREDICTION_TYPES_H
#include <stddef.h>
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

// Decorator tag layouts shared by visibility rendering and resource prediction.
struct s_decorator_group
{
    unsigned short instance_count;
    unsigned char decorator_set_index;
    unsigned char instance_buffer_index;
    unsigned long instance_buffer_offset;
    real_vector4d instance_shader_parameters;
    real_vector3d instance_shader_parameters_tail;
    real_point3d bounding_center;
};

struct s_decorator_set
{
    // bits of s_decorator_set::render_flags
    enum e_render_flags
    {
        _render_two_sided_bit = 0,
        _render_dont_sample_lighting_through_geometry_bit
    };

    s_tag_reference render_model;
    s_tag_block render_model_instance_names;
    long render_model_instance_name_valid_count;
    s_tag_reference texture;
    unsigned char render_flags;
    unsigned char render_shader;
    unsigned char lighting_sample_pattern;
    unsigned char : 8;
    real_vector4d translucency;
    real_vector4d wave_flow;
    real_vector4d contrast;
    float start_fade_distance;
    float end_fade_distance;
    float early_cull;
    float cull_block_size;
    s_tag_block decorator_types;
};

typedef char decorator_group_size[(sizeof(s_decorator_group) == 0x30) ? 1 : -1];
typedef char decorator_group_center_offset[(offsetof(s_decorator_group, bounding_center) == 0x24) ? 1 : -1];
typedef char decorator_set_texture_offset[(offsetof(s_decorator_set, texture.index) == 0x2c) ? 1 : -1];
typedef char decorator_set_fade_offset[(offsetof(s_decorator_set, start_fade_distance) == 0x64) ? 1 : -1];
#endif
