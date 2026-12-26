#ifndef AI_AI_POINT3D_H
#define AI_AI_POINT3D_H

#include "math/real_math_types.h"

class c_ai_point3d {
public:
    real_point3d m_point;
    short m_reference_frame;                      // NONE: m_point is a place in the world
    short m_bsp_index;

    __forceinline void set(const real_point3d *point, short reference_frame, short structure_bsp_index) {
        m_point = *point;
        m_reference_frame = reference_frame;
        m_bsp_index = structure_bsp_index;
    }

    __forceinline void set(const real_point3d *point, short reference_frame) {
        m_point = *point;
        m_reference_frame = reference_frame;
        m_bsp_index = -1;
    }

    __forceinline void set(const real_point3d *point) {
        m_point = *point;
        m_reference_frame = -1;
        m_bsp_index = -1;
    }

    __forceinline const real_point3d *point() const { return &m_point; }
    __forceinline short reference_frame() const { return m_reference_frame; }
    __forceinline short bsp_index() const { return m_bsp_index; }
};

typedef char ai_point3d_size[(sizeof(c_ai_point3d) == 0x10) ? 1 : -1];

#endif // AI_AI_POINT3D_H
