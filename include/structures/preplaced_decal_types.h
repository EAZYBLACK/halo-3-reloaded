#ifndef STRUCTURES_PREPLACED_DECAL_TYPES_H
#define STRUCTURES_PREPLACED_DECAL_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

struct scenario_decal
{
    short palette_index;
    real_orientation orientation;
};

typedef char preplaced_decal_orientation_offset[(offsetof(scenario_decal, orientation) == 4) ? 1 : -1];
typedef char preplaced_decal_size[(sizeof(scenario_decal) == 0x24) ? 1 : -1];

#endif
