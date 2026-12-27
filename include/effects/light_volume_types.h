#ifndef EFFECTS_LIGHT_VOLUME_TYPES_H
#define EFFECTS_LIGHT_VOLUME_TYPES_H

#include <stddef.h>
#include "memory/data_types.h"
#include "math/real_math_types.h"
#include "effects/effect_runtime_storage.h"

// One light volume effect: a system owns a chain of locations, and each location a chain of light volumes.
class c_light_volume_system
{
public:
    // bits of c_light_volume_system::m_flags
    enum
    {
        _light_volume_system_should_live_bit = 0,
        _light_volume_system_should_frame_advance_bit,
        _light_volume_system_should_render_bit,
        _light_volume_system_ever_frame_advanced_bit
    };

    short m_identifier;
    long m_effect_index;
    unsigned char m_event_block_index;
    unsigned char m_priority;
    unsigned short m_event_counter;
    long m_part_block_index;
    long m_definition_index;
    long m_first_location_index;
    union {
        struct { unsigned short m_flags; unsigned char m_camera_mode; signed char m_first_person_user_mask; };
        struct { unsigned long flags : 16; unsigned long render_type : 8; unsigned long first_person_flags : 8; } packed;
    };
    float m_age;
    float m_effect_scale_a;
    float m_effect_scale_b;
    long m_lod;
};

typedef char light_volume_system_size[(sizeof(c_light_volume_system) == 0x2c) ? 1 : -1];
typedef char light_volume_system_effect_offset[(offsetof(c_light_volume_system, m_effect_index) == 4) ? 1 : -1];
typedef char light_volume_system_part_offset[(offsetof(c_light_volume_system, m_part_block_index) == 0xc) ? 1 : -1];
typedef char light_volume_system_definition_offset[(offsetof(c_light_volume_system, m_definition_index) == 0x10) ? 1 : -1];
typedef char light_volume_system_lod_offset[(offsetof(c_light_volume_system, m_lod) == 0x28) ? 1 : -1];

// Allocated by light_volume_location_create, which copies position and forward direction from the spawn matrix.
class c_light_volume_location
{
public:
    s_datum_header header;
    short pad2;
    long m_next_sibling_index;
    long m_parent_system_index;
    long m_first_light_volume_index;
    long m_flags;
    real_point3d m_origin;
    real_vector3d m_direction;
};

typedef char light_volume_location_size[(sizeof(c_light_volume_location) == 0x2c) ? 1 : -1];
typedef char light_volume_location_system_offset[(offsetof(c_light_volume_location, m_parent_system_index) == 8) ? 1 : -1];
typedef char light_volume_location_first_offset[(offsetof(c_light_volume_location, m_first_light_volume_index) == 0xc) ? 1 : -1];
typedef char light_volume_location_origin_offset[(offsetof(c_light_volume_location, m_origin) == 0x14) ? 1 : -1];
typedef char light_volume_location_direction_offset[(offsetof(c_light_volume_location, m_direction) == 0x20) ? 1 : -1];

class c_light_volume
{
public:
    long m_identifier;
    long m_next_sibling_index;
    long m_light_volume_gpu_index;
    long m_definition_block_index;
    long m_parent_location_index;
    long m_flags;
    float m_length;
    float m_offset;
    float m_profile_density;
    float m_profile_length;
    unsigned long m_random_seed_starter;
    float m_random_seed[2];
};

typedef char light_volume_size[(sizeof(c_light_volume) == 0x34) ? 1 : -1];
typedef char light_volume_location_index_offset[(offsetof(c_light_volume, m_parent_location_index) == 0x10) ? 1 : -1];
typedef char light_volume_length_offset[(offsetof(c_light_volume, m_length) == 0x18) ? 1 : -1];

#endif // EFFECTS_LIGHT_VOLUME_TYPES_H
