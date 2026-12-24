#ifndef EFFECTS_EFFECT_CONTRAIL_PROFILE_TYPES_H
#define EFFECTS_EFFECT_CONTRAIL_PROFILE_TYPES_H

#include <stddef.h>
#include "memory/data_types.h"

struct s_effect_contrail_profile {
    short identifier;
    long effect_index;
    unsigned char event_block_index;
    unsigned char priority;
    unsigned short event_counter;
    long part_block_index;
    long definition_index;
    long location_index;
    union {
        struct { unsigned short flags; unsigned char camera_mode; signed char first_person_user_mask; };
        struct { unsigned long flags : 16; unsigned long render_type : 8; unsigned long first_person_flags : 8; } packed;
    };
    float age;
    float effect_scale_a;
    float effect_scale_b;
    long lod;
};

typedef char effect_contrail_profile_size[(sizeof(void *) != 4 || sizeof(s_effect_contrail_profile) == 44) ? 1 : -1];
typedef char effect_contrail_profile_definition_offset[(sizeof(void *) != 4 || offsetof(s_effect_contrail_profile, effect_index) == 4) ? 1 : -1];
typedef char effect_contrail_profile_next_offset[(sizeof(void *) != 4 || offsetof(s_effect_contrail_profile, part_block_index) == 12) ? 1 : -1];
typedef char effect_contrail_profile_lod_offset[(sizeof(void *) != 4 || offsetof(s_effect_contrail_profile, lod) == 40) ? 1 : -1];

#endif // EFFECTS_EFFECT_CONTRAIL_PROFILE_TYPES_H
