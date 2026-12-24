#ifndef CAMERA_CAMERA_PAN_NAVIGATOR_H
#define CAMERA_CAMERA_PAN_NAVIGATOR_H

class c_camera_pan_navigator {
public:
    bool set_parameters(float duration, float acceleration_time, float deceleration_time, float initial_scale, float final_scale);
    float evaluate(long ticks);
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
