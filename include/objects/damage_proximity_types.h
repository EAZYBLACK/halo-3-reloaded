#ifndef OBJECTS_DAMAGE_PROXIMITY_TYPES_H
#define OBJECTS_DAMAGE_PROXIMITY_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "effects/effect_damage_batch_types.h"

// damage_proximity_object is c_render_batch viewed through proximity names (effects.cpp casts
// the live batch to this type): batches/limit/entries/count/selected/radius/min_distance/
// max_distance overlay entries/count/records/record_count/selected_index/search_radius/
// minimum_distance/maximum_distance, and entry radius overlays the record radius.
struct damage_proximity_entry {
    real_point3d position;
    long batch_index;
    float scale;
};

struct damage_proximity_object {
    s_effect_damage_batch_entry batches[8];
    long batch_count;
    damage_proximity_entry instances[128];
    long instance_count;
    long flush_batch_index;
    float radius;
    float flush_batch_falloff;
    float flush_batch_cutoff;
};
typedef char damage_proximity_object_size[(sizeof(damage_proximity_object) == 0xbb8) ? 1 : -1];
typedef char damage_proximity_batch_count_offset[(offsetof(damage_proximity_object, batch_count) == 0x1a0) ? 1 : -1];

#endif
