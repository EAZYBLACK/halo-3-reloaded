#ifndef DEVICES_DEVICE_ANIMATION_CONTROL_H
#define DEVICES_DEVICE_ANIMATION_CONTROL_H

struct s_device_animation_control
{
    float current_position;
    float current_velocity;
    float time_remaining;
    float cruise_start_time;
    float cruise_end_time;
    float cruise_velocity;
    float exit_velocity;
    float exit_pos;
};

typedef char s_device_animation_control_size_assert[(sizeof(s_device_animation_control) == 0x20) ? 1 : -1];

#endif // DEVICES_DEVICE_ANIMATION_CONTROL_H
