#ifndef CAMERA_CAMERA_PAN_NAVIGATOR_H
#define CAMERA_CAMERA_PAN_NAVIGATOR_H

class c_camera_pan_navigator {
public:
    bool set_parameters(float total_time, float ease_in_time, float ease_out_time, float start_velocity_scale, float end_velocity_scale);
    float evaluate(long current_tick_count);
private:
    float m_a;
    float m_x;
    float m_magic_a;
    float m_magic_b;
    short m_ease_in_ticks;
    short m_ease_out_ticks;
    short m_total_ticks;
    bool m_initialized;
};

#endif
