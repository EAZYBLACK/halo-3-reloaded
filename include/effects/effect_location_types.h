#ifndef EFFECTS_EFFECT_LOCATION_TYPES_H
#define EFFECTS_EFFECT_LOCATION_TYPES_H

#include <stddef.h>
#include "cseries/cseries_wrapped.h"
#include "math/matrix_math_types.h"

struct effect_location_datum
{
    short identifier;
    unsigned short node_designator;
    long intermediate_location_index;
    long next_instance_location_index;
    union {
        real_matrix4x3 matrix;
        struct { float scale; real_vector3d forward, left, up, vector; };
    };
};

typedef char effect_location_size[(sizeof(effect_location_datum) == 0x40) ? 1 : -1];
typedef char effect_location_vector_offset[(offsetof(effect_location_datum, vector) == 0x34) ? 1 : -1];

struct s_effect_intermediate_location {
    // bits of s_effect_intermediate_location::m_flags
    enum e_flags
    {
        _restarted_bit = 0
    };

    short m_next;
    c_flags_no_init<long, short, 1> m_flags;
    real_matrix4x3 m_matrix;
};
typedef char effect_render_location_size[(sizeof(s_effect_intermediate_location) == 0x38) ? 1 : -1];

#endif
