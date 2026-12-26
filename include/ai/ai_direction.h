#ifndef AI_AI_DIRECTION_H
#define AI_AI_DIRECTION_H

#include "ai/ai_point3d.h"
#include "math/real_math_globals.h"

enum e_ai_direction_mode;

// values of c_ai_direction::m_type
enum e_ai_direction
{
    _ai_direction_none = -1,
    _ai_direction_movement,
    _ai_direction_prop,
    _ai_direction_target,
    _ai_direction_point,
    _ai_direction_ai_point,
    _ai_direction_vector,
    _ai_direction_danger,
    _ai_direction_object,
    k_direction_type_count
};

// 20-byte AI direction: a type tag plus an object, point, or vector payload.
class c_ai_direction {
public:
    union {
        long direction_type;
        long m_type;
    };
    union {
        long object_index;
        long m_object_index;
        real_vector3d vector;
        real_point3d point;
        c_ai_point3d m_ai_point;
    };

    // valid(): March 82ecbf70.
    __forceinline void clear() { direction_type = -1; m_ai_point.set((const real_point3d *)global_forward3d); } // Reset to invalid, facing forward.
    __forceinline bool valid() { return direction_type != -1; }
    void flush_object(long object_index);
    bool get(long actor_index, e_ai_direction_mode mode, const real_point3d *estimated_actor_position, real_vector3d *direction, bool *point_valid_ref, real_point3d *point_target_ref);

    __forceinline void to_movement() { direction_type = _ai_direction_movement; }
    __forceinline void to_prop(long prop_ref_index) { direction_type = _ai_direction_prop; object_index = prop_ref_index; }
    __forceinline void to_target() { direction_type = _ai_direction_target; }
    __forceinline void to_point(const real_point3d *p) { direction_type = _ai_direction_point; point = *p; }
    __forceinline void set_point(const real_point3d *p) { m_type = _ai_direction_point; m_ai_point.m_point = *p; }
    __forceinline void to_vector(const real_vector3d *v) { direction_type = _ai_direction_vector; vector = *v; }
    __forceinline void to_danger() { direction_type = _ai_direction_danger; }
    __forceinline void to_object(long index) { direction_type = _ai_direction_object; object_index = index; }
};

typedef char ai_direction_size[(sizeof(c_ai_direction) == 0x14) ? 1 : -1];

#endif // AI_AI_DIRECTION_H
