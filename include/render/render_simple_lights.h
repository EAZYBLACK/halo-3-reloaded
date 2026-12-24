#ifndef RENDER_RENDER_SIMPLE_LIGHTS_H
#define RENDER_RENDER_SIMPLE_LIGHTS_H

#include "math/real_math_types.h"

struct s_simple_light {
    real_point3d position;
    float light_source_size;
    real_vector3d inv_direction;
    float sphere;
    real_rgb_color color;
    float cone_smooth;
    float distance_scale, cone_scale, distance_offset, cone_offset, bounding_radius2;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
};
typedef char simple_light_size_check[(sizeof(s_simple_light) == 80) ? 1 : -1];

void render_lights_submit_simple_light_draw_list_to_shader(const float *lights, long count);

#endif
