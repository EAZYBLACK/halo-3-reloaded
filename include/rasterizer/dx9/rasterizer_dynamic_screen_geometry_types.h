#ifndef RASTERIZER_DX9_DYNAMIC_SCREEN_GEOMETRY_TYPES_H
#define RASTERIZER_DX9_DYNAMIC_SCREEN_GEOMETRY_TYPES_H
#include "math/real_math_types.h"
#include "rasterizer/rasterizer_textures_cache.h"
#include <stddef.h>

// How a flat piece of the screen (a menu picture, a HUD part) is textured, tinted and blended.
// The drawing code uses the first two pictures, their wrapping, the final blend, the filter and the shader choice.
struct rasterizer_dynamic_screen_geometry_parameters
{
    real_vector2d *offset;
    bool map_anchor_screen[3];
    c_rasterizer_texture_ref hardware_formats[3];
    bool map_wrapped[3];
    real_point2d *map_offset[3];
    real_vector2d map_scale[3];
    real_vector2d map_texture_scale[3];
    real_rgb_color *map_tint[2][3];
    real_argb_color plasma_fade;
    bool doing_plasma_effect;
    float *map_fade[3];
    short map0_to_1_blend_function;
    short map1_to_2_blend_function;
    short framebuffer_blend_function;
    bool point_sampled;
    bool using_shader_system;
    long explicit_override_index;
};
typedef char dynamic_screen_geometry_map_texture_scale_offset[
    (sizeof(void *) != 4 || ((offsetof(rasterizer_dynamic_screen_geometry_parameters, map_texture_scale) == 0x3c))) ? 1 : -1];
typedef char dynamic_screen_geometry_alpha_blend_mode_offset[
    (sizeof(void *) != 4 || ((offsetof(rasterizer_dynamic_screen_geometry_parameters, framebuffer_blend_function) == 0x90))) ? 1 : -1];
typedef char dynamic_screen_geometry_size[(sizeof(void *) != 4 || ((sizeof(rasterizer_dynamic_screen_geometry_parameters) == 0x98))) ? 1 : -1];
#endif
