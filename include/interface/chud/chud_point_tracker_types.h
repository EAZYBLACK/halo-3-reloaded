#ifndef INTERFACE_CHUD_CHUD_POINT_TRACKER_TYPES_H
#define INTERFACE_CHUD_CHUD_POINT_TRACKER_TYPES_H

#include "math/real_math_types.h"
#include <stddef.h>

class c_chud_point_tracker
{
public:
    __forceinline void prepare_for_draw(float circular_clamp);
    void update(const real_point3d *position, bool active)
    {
        m_active = active;
        m_position = *position;
    }
    void get_position_virtual(real_point2d *position_virtual) const { *position_virtual = m_position_virtual; }
    float get_offscreen_amount() const { return m_offscreen_amount; }

public:
    bool m_active;
    real_point3d m_position;
    real_point2d m_position_screenspace;
    real_point2d m_position_virtual;
    float m_offscreen_amount;
    bool m_behind_camera;
    float m_behind_camera_yaw_sign;
};

typedef char chud_point_tracker_size[(sizeof(c_chud_point_tracker) == 0x2c) ? 1 : -1];
typedef char chud_point_tracker_position_offset[(offsetof(c_chud_point_tracker, m_position_virtual) == 0x18) ? 1 : -1];

#endif
