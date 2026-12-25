#ifndef EFFECTS_SCREEN_EFFECT_DATUM_H
#define EFFECTS_SCREEN_EFFECT_DATUM_H

#include <stddef.h>
#include "math/real_math_types.h"

// One running screen effect (a tint, blur or exposure change): what it is, how long it has run and where it is.
struct s_screen_effect_datum
{
    bool update_position();
    long get_attached_object_index();

    short identifier;
    unsigned char position_type; // 0 = a fixed place in the world, 1 = carried by an object
    unsigned char unused;
    long definition_index;
    float time_accumulator;
    real_point3d world_position;
    union
    {
        struct
        {
            long object_index;
            short node_index;
            real_point3d node_position;
        } attached_to_object;
    } position;
};

typedef char screen_effect_datum_size[(sizeof(s_screen_effect_datum) == 0x2c) ? 1 : -1];
typedef char screen_effect_datum_object_offset[(offsetof(s_screen_effect_datum, position.attached_to_object.object_index) == 0x18) ? 1 : -1];
typedef char screen_effect_datum_node_position_offset[(offsetof(s_screen_effect_datum, position.attached_to_object.node_position) == 0x20) ? 1 : -1];

#endif // EFFECTS_SCREEN_EFFECT_DATUM_H
