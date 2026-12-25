#ifndef RASTERIZER_HUE_SATURATION_CONTROL_H
#define RASTERIZER_HUE_SATURATION_CONTROL_H

struct c_hue_saturation_control {
    static c_hue_saturation_control x_exposed_to_hs;
    static c_hue_saturation_control x_default;
    float m_current_hue;
    float m_current_saturation;
    float m_current_filter_red;
    float m_current_filter_green;
    float m_current_filter_blue;
};

#endif // RASTERIZER_HUE_SATURATION_CONTROL_H
