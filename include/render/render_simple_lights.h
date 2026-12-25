#ifndef RENDER_RENDER_SIMPLE_LIGHTS_H
#define RENDER_RENDER_SIMPLE_LIGHTS_H

#include "math/real_math_types.h"

struct s_simple_light {
    real_point3d m_position;
    float m_light_source_size;
    real_vector3d m_inv_direction;
    float m_sphere;
    real_rgb_color m_color;
    float m_cone_smooth;
    float m_distance_scale, m_cone_scale, m_distance_offset, m_cone_offset, m_bounding_radius2;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
};
typedef char simple_light_size_check[(sizeof(s_simple_light) == 80) ? 1 : -1];

void render_lights_submit_simple_light_draw_list_to_shader(const float *lights, long count);

#endif
