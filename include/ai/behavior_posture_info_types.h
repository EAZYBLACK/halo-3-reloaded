#ifndef AI_BEHAVIOR_POSTURE_INFO_TYPES_H
#define AI_BEHAVIOR_POSTURE_INFO_TYPES_H

#include <stddef.h>

// behavior.cpp owns the 20-byte posture records. actor_get_posture searches the
// name at +4; unit_update_aiming reads peek_type at +8 from the same table.
struct behavior_posture_info
{
    long posture;
    long posture_name;
    long category;
    short involuntary_vocalization_index;
    bool use_posture_physics;
    union {
        char raw[5];
        struct {
            char disallow_targeting;
            union { unsigned char debilitated_value; bool debilitated; };
            char spare[3];
        };
    };
};

typedef char behavior_posture_info_size[(sizeof(behavior_posture_info) == 0x14) ? 1 : -1];
typedef char behavior_posture_info_posture_name_offset[(offsetof(behavior_posture_info, posture_name) == 4) ? 1 : -1];
typedef char behavior_posture_info_category_offset[(offsetof(behavior_posture_info, category) == 8) ? 1 : -1];
typedef char behavior_posture_info_debilitated_value_offset[(offsetof(behavior_posture_info, debilitated_value) == 0x10) ? 1 : -1];
typedef char behavior_posture_info_use_posture_physics_offset[(offsetof(behavior_posture_info, use_posture_physics) == 0xe) ? 1 : -1];

extern "C" behavior_posture_info k_behavior_posture_info[];

#endif // AI_BEHAVIOR_POSTURE_INFO_TYPES_H
