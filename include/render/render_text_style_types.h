#ifndef RENDER_RENDER_TEXT_STYLE_TYPES_H
#define RENDER_RENDER_TEXT_STYLE_TYPES_H

#include "math/real_math_types.h"

struct s_render_fullscreen_text_context
{
    const char *string;
    const real_rgb_color *text_color;
    const real_rgb_color *shadow_color;
    float font_scale;
};

#endif // RENDER_RENDER_TEXT_STYLE_TYPES_H
