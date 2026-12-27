#ifndef OBJECTS_DAMAGE_ACCELERATION_TYPES_H
#define OBJECTS_DAMAGE_ACCELERATION_TYPES_H

#include "math/real_math_types.h"
#include "memory/static_arrays.h"

// bits of s_damage_acceleration::flags
enum
{
    _damage_acceleration_damage_aftermath_area_of_effect_bit = 0,
    _damage_acceleration_detonate_explosives_bit,
    _damage_acceleration_biped_magic_deceleration_bit
};

// A push that damage gives an object. While the queue is open they are kept, and applied together when it closes.
struct s_damage_acceleration {
    real_point3d epicenter;
    real_vector3d acceleration;
    long object_index;
    short node_index;
    unsigned short flags;
};

struct s_damage_globals
{
    long damage_acceleration_count;
    s_damage_acceleration damage_accelerations[64];
    c_static_flags<64> damage_accelerations_evictable;
    bool damage_acceleration_queue_active;
};

typedef char damage_globals_size[(sizeof(s_damage_globals) == 0x810) ? 1 : -1];

extern "C" {
extern __declspec(thread) s_damage_globals *damage_globals;
}

#endif // OBJECTS_DAMAGE_ACCELERATION_TYPES_H
