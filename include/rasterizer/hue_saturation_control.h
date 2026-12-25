#ifndef RASTERIZER_HUE_SATURATION_CONTROL_H
#define RASTERIZER_HUE_SATURATION_CONTROL_H

struct c_hue_saturation_control {
    float m_current_hue;
    float m_current_saturation;
    float m_current_filter_red;
    float m_current_filter_green;
    float m_current_filter_blue;
};

#endif // RASTERIZER_HUE_SATURATION_CONTROL_H
