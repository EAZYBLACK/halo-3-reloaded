#ifndef RENDER_METHODS_RENDER_METHOD_DEFINITIONS_H
#define RENDER_METHODS_RENDER_METHOD_DEFINITIONS_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "math/function_definitions.h"

struct s_render_method_postprocess_texture
{
    s_tag_reference bitmap_reference;
    unsigned short bitmap_index;
    unsigned char address_mode;
    unsigned char filter_mode;
    unsigned char extern_texture_mode;
    unsigned char texture_transform_constant_index;
    unsigned short texture_transform_overlay_index;
};

// values of s_render_method_animated_parameter::m_parameter_type
enum e_render_method_animated_parameter_type
{
    _render_method_animated_parameter_type_value = 0,
    _render_method_animated_parameter_type_color,
    _render_method_animated_parameter_type_scale_uniform,
    _render_method_animated_parameter_type_scale_x,
    _render_method_animated_parameter_type_scale_y,
    _render_method_animated_parameter_type_translation_x,
    _render_method_animated_parameter_type_translation_y,
    _render_method_animated_parameter_type_frame_index,
    _render_method_animated_parameter_type_alpha,
    k_number_of_render_method_animated_parameter_types,
    _render_method_animated_parameter_type_bitmap_address_mode,
    _render_method_animated_parameter_type_bitmap_address_mode_x,
    _render_method_animated_parameter_type_bitmap_address_mode_y,
    _render_method_animated_parameter_type_bitmap_filter_mode,
    _render_method_animated_parameter_type_bitmap_extern_mode,
    k_number_of_render_method_animated_parameter_types_for_render_method_interface
};

struct s_render_method_animated_parameter
{
    int m_parameter_type;
    int input_name;
    int range_name;
    float m_time_period_in_seconds;
    c_function_definition function;
};

typedef char render_method_texture_size[(sizeof(s_render_method_postprocess_texture) == 0x18) ? 1 : -1];
typedef char render_method_animated_parameter_size[(sizeof(s_render_method_animated_parameter) == 0x24) ? 1 : -1];

// The render method entry points, in the order of the shaders' ENTRY_POINT_* numbers (source\rasterizer\hlsl\entry.fx).
// Names: March render_method_definitions.obj entry-point strings (active_camo .. water_shading); its location is a guess.
enum e_entry_point
{
    _entry_point_default = 0,
    _entry_point_albedo,
    _entry_point_static_lighting_default,
    _entry_point_static_lighting_per_pixel,
    _entry_point_static_lighting_per_vertex,
    _entry_point_static_lighting_sh,
    _entry_point_static_lighting_prt_ambient,
    _entry_point_static_lighting_prt_linear,
    _entry_point_static_lighting_prt_quadratic,
    _entry_point_dynamic_lighting,
    _entry_point_shadow_generate,
    _entry_point_shadow_apply,
    _entry_point_active_camo,
    _entry_point_lightmap_debug_mode,
    _entry_point_vertex_color_lighting,
    _entry_point_water_tessellation,
    _entry_point_water_shading,
    _entry_point_dynamic_lighting_cinematic,
    k_number_of_entry_points
};

// values of s_render_method_routing_info::extern_type, s_extern_description::type
enum e_extern_volatility_level
{
    _extern_volatile_per_node = 0,
    _extern_volatile_per_shader,
    _extern_volatile_per_bsp,
    _extern_volatile_per_view,
    k_max_extern_volatile
};

struct s_render_method_routing_info
{
    unsigned short destination_index;
    unsigned char source_index;
    union
    {
        unsigned char bitmap_flags;
        unsigned char shader_source_index;
        signed char extern_type;
    };
};
struct s_tag_block_index { unsigned short value; };
struct s_render_method_postprocess_pass { s_tag_block_index bitmaps; s_tag_block_index vertex_real_constants; s_tag_block_index pixel_real_constants; };

struct s_render_method_postprocess_definition
{
    // bits of s_render_method_postprocess_definition::m_flags
    enum e_flags
    {
        _alpha_to_coverage_bit = 1,
        k_flags_count
    };

    enum e_runtime_queryable_property
    {
        _query_blend_map,
        _query_albedo_base_map_0,
        _query_albedo_base_map_1,
        _query_albedo_base_map_2,
        _query_albedo_color,
        _query_albedo_base_map_3,
        _query_alpha_map,
        _query_pad
    };
    __forceinline bool query_bitmap_reference(const s_render_method_postprocess_texture **reference) const;
    bool sample_texture(e_runtime_queryable_property property, real_point2d point, long sampler, real_argb_color *color) const;
    bool query_texture_transform(e_runtime_queryable_property property, real_vector4d *transform, long *bitmap_index, long *mipmap) const;
    s_tag_reference m_template;
    s_tag_block m_textures;
    c_typed_tag_block<real_vector4d> m_real_constants;
    s_tag_block m_int_constants;
    unsigned long m_bool_constants;
    s_tag_block m_entry_points;
    c_typed_tag_block<s_render_method_postprocess_pass> m_passes;
    c_typed_tag_block<s_render_method_routing_info> m_routing_info;
    c_typed_tag_block<s_render_method_animated_parameter> m_overlays;
    long m_blend_mode;
    long m_flags;
    unsigned long : 32;
    short m_runtime_queryable_properties[6];
};

typedef char render_method_postprocess_size[(sizeof(s_render_method_postprocess_definition) == 0x80) ? 1 : -1];
typedef char render_method_m_flags_offset_check[(offsetof(s_render_method_postprocess_definition, m_flags) == 0x6c) ? 1 : -1];
typedef char render_method_alpha_blend_offset[(offsetof(s_render_method_postprocess_definition, m_blend_mode) == 0x68) ? 1 : -1];

#endif // RENDER_METHODS_RENDER_METHOD_DEFINITIONS_H
