#ifndef RENDER_LENS_FLARE_TYPES_H
#define RENDER_LENS_FLARE_TYPES_H
#include "math/real_math_types.h"
// The value stored before the three keys in a lens-flare hash entry.
struct s_lens_flare
{
    int definition_index;
    real_point3d position;
    real_vector3d forward;
    unsigned long tint_color;
    float age_function_input, scale, marker_scale;
    int last_pulse_tick;
    int expected_pixel_count;
    int attached_type_index;
    int attachment_type;
    signed char flags;
    int user_index;
};
typedef char lens_flare_value_size[(sizeof(s_lens_flare) == 68) ? 1 : -1];
#endif
