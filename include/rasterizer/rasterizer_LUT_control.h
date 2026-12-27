#ifndef RASTERIZER_RASTERIZER_LUT_CONTROL_H
#define RASTERIZER_RASTERIZER_LUT_CONTROL_H

#include "math/real_math_types.h"

// The gamma lookup-table control and the functions defined in tu/graphicslibxbox/rasterizer_LUT_control.cpp.

struct _D3DGAMMARAMP;
struct _D3DPWLGAMMA;

enum e_buffer_gamma_mode
{
    _buffer_gamma_true_sRGB = 0,
    _buffer_gamma_piecewise_linear_sRGB,
    _buffer_gamma_7e3,
};

enum
{
    k_gamma_setting_count = 5,
};

// Scale and black-offset values for each of the five gamma settings
extern "C" float k_gamma_setting_scales[k_gamma_setting_count];
extern "C" float k_gamma_setting_black_offsets[k_gamma_setting_count];

class c_rasterizer_LUT_control
{
public:
    void compute_LUT(_D3DGAMMARAMP &ramp);
    void compute_LUT(_D3DPWLGAMMA &ramp);

    e_buffer_gamma_mode m_buffer_gamma_curve;
    float m_buffer_gamma;
    float m_screen_gamma;
    long m_display_brightness;
    real_rgb_color m_color_balance;
    real_rgb_color m_black_level;
};

float get_linear_buffer_value_from_true_sRGB(long index, long maximum, float brightness);
float get_linear_buffer_value_from_piecewise_linear_sRGB(long index, long maximum, float brightness);
float get_linear_buffer_value_from_7e3(long index, long maximum, float brightness);

#endif // RASTERIZER_RASTERIZER_LUT_CONTROL_H
