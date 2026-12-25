#ifndef RASTERIZER_RASTERIZER_HUE_SATURATION_H
#define RASTERIZER_RASTERIZER_HUE_SATURATION_H

#include "math/real_math_types.h"
#include "rasterizer/hue_saturation_control.h"

// Functions and data defined in tu/graphicslibxbox/rasterizer_hue_saturation.cpp that other units use.

extern "C" void hue_saturation_control_set_hue_saturaton_and_color_filters(const c_hue_saturation_control *parameters, float hue_bias,
    float saturation_bias, float contrast_enhance, const real_rgb_color *color_scale, const real_rgb_color *color_offset);

// The neutral color tweaking (no hue shift, full saturation, white filter) that resets copy from.

extern "C" {
extern __declspec(thread) c_hue_saturation_control *g_hue_saturation_control_in_gamestate;
}

#endif // RASTERIZER_RASTERIZER_HUE_SATURATION_H
