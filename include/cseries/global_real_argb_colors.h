#ifndef CSERIES_GLOBAL_REAL_ARGB_COLORS_H
#define CSERIES_GLOBAL_REAL_ARGB_COLORS_H

#include "math/real_math_types.h"

// The shared colour table in .rdata; the global_real_argb_* pointers in cseries.h point into it.
enum e_global_color
{
    _global_color_white,
    _global_color_grey,
    _global_color_black,
    _global_color_red,
    _global_color_green,
    _global_color_blue,
    _global_color_cyan,
    _global_color_yellow,
    _global_color_magenta,
    _global_color_pink,
    _global_color_lightblue,
    _global_color_orange,
    _global_color_purple,
    _global_color_aqua,
    _global_color_darkgreen,
    _global_color_salmon,
    _global_color_violet,

    k_number_of_global_colors
};

extern "C" const real_argb_color global_real_argb_colors[k_number_of_global_colors];

#endif // CSERIES_GLOBAL_REAL_ARGB_COLORS_H
