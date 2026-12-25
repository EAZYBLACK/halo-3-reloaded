#ifndef AI_PATH_DESTINATION_H
#define AI_PATH_DESTINATION_H

#include "ai/ai_point3d.h"
#include "ai/sector_ref.h"
#include "math/real_math_globals.h"

class c_path_destination
{
public:
    c_ai_point3d m_point;
    real_vector3d m_alignment;
    c_sector_ref m_sector_ref;
    float m_target_radius;
    void set(const c_ai_point3d *new_point, const c_sector_ref *new_sector, float distance)
    {
        m_point = *new_point;
        m_sector_ref = *new_sector;
        m_alignment = *global_zero_vector3d;
        this->m_target_radius = distance;
    }
};

typedef char path_destination_size[(sizeof(c_path_destination) == 0x24) ? 1 : -1];

#endif
