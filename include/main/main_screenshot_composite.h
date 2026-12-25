#ifndef MAIN_MAIN_SCREENSHOT_COMPOSITE_H
#define MAIN_MAIN_SCREENSHOT_COMPOSITE_H
#include "rasterizer/rasterizer.h"
#include "math/real_math_types.h"
struct s_observer_depth_of_field;
// Preserve the full-register distortion argument used by screenshot rendering.
extern "C" bool screen_postprocess_postprocess_final_composite(long explicit_shader_index, c_rasterizer::e_surface display_surface, c_rasterizer::e_surface bloom_surface, float inherent_scale,
    long use_tone_curve, long true_sRGB_output, bool use_depth_of_field, float z_near, float z_far, const rectangle2d *target_rect,
    const real_rectangle2d *window_rect, const s_observer_depth_of_field *observer_depth_of_field);
#endif
