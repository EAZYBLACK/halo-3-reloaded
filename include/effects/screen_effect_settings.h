#ifndef EFFECTS_SCREEN_EFFECT_SETTINGS_H
#define EFFECTS_SCREEN_EFFECT_SETTINGS_H

#include "math/real_math_types.h"

// Everything the active screen effects add up to: exposure, colour grading and gamma for one view.
struct s_screen_effect_settings
{
    void accumulate_settings(const s_screen_effect_settings *settings, float weight);
    __forceinline void set_defaults(const float &zero, const float &one);

    float exposure_boost;
    float hue_left;
    float hue_right;
    float saturate;
    float desaturate;
    float contrast_enhance;
    float gamma_enhance;
    float gamma_reduce;
    real_rgb_color color_filter;
    real_rgb_color color_floor;
};

extern "C" void screen_effect_sample(
    const real_point3d *position, const real_vector3d *forward, s_screen_effect_settings *settings, long player_index);

#endif // EFFECTS_SCREEN_EFFECT_SETTINGS_H
