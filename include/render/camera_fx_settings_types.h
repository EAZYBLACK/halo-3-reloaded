#ifndef RENDER_CAMERA_FX_SETTINGS_TYPES_H
#define RENDER_CAMERA_FX_SETTINGS_TYPES_H
#include <stddef.h>
#include "math/real_math_types.h"
class c_exposure;
class c_camera_fx_settings {
public:
        // bits of c_camera_fx_settings::m_bling_count
        enum e_parameter_flags
        {
            _parameter_use_default_bit = 0,
            _parameter_blend_limit_relative_bit,
            _parameter_auto_bit,
            _parameter_double_sided_star_bit,
            _parameter_fixed_bit
        };

struct s_real_parameter {
    unsigned short flags;
    unsigned short reserved;
    float target;
    float blend_limit;
    float blend_speed;

    void set(float v, float m, float i, unsigned short f)
    {
        target = v;
        blend_limit = m;
        blend_speed = i;
        flags = f;
    }

    float calculate_new_value(float current_value, float target_value) const;
};
struct s_real_exposure_parameter : s_real_parameter {
    float target_min;
    float target_max;
    float auto_exposure_target_brightness;
    float auto_exposure_delay;
    void calculate_new_value(c_exposure &exposure, unsigned long flags, float exposure_target, float auto_exposure_screen_brightness, float exposure_min, float exposure_max) const;
};
struct s_real_instant_parameter {
    unsigned short flags;
    unsigned short reserved;
    float target;
    void set(float v, unsigned short f)
    {
        target = v;
        flags = f;
    }
};
struct s_color_parameter {
    unsigned short flags;
    unsigned short reserved;
    union
    {
        real_rgb_color color;
        struct { float red, green, blue; };
    };
    void set(float r, float g, float b, unsigned short f)
    {
        red = r;
        green = g;
        blue = b;
        flags = f;
    }
};
struct s_word_parameter {
    unsigned short flags;
    unsigned short target;
    void set(unsigned short v, unsigned short f)
    {
        target = v;
        flags = f;
    }
};
s_real_exposure_parameter m_exposure;
s_real_instant_parameter m_auto_exposure_sensitivity;
s_real_instant_parameter m_exposure_anti_bloom;
s_real_parameter m_bloom_point;
s_real_parameter m_bloom_inherent;
s_real_parameter m_bloom_intensity;
s_color_parameter m_bloom_large_color;
s_color_parameter m_bloom_medium_color;
s_color_parameter m_bloom_small_color;
s_real_parameter m_bling_intensity;
s_real_parameter m_bling_size;
s_real_parameter m_bling_angle;
s_word_parameter m_bling_count;
s_real_parameter m_self_illum_preferred;
s_real_parameter m_self_illum_scale;

void set_defaults(bool enabled);
};
typedef char camera_fx_settings_m_exposure_anti_bloom_offset[(offsetof(c_camera_fx_settings, m_exposure_anti_bloom) == 40) ? 1 : -1];
typedef char camera_fx_settings_m_bloom_large_color_offset[(offsetof(c_camera_fx_settings, m_bloom_large_color) == 96) ? 1 : -1];
typedef char camera_fx_settings_word_parameter_offset[(offsetof(c_camera_fx_settings, m_bling_count) == 192) ? 1 : -1];
#endif
