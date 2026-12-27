#ifndef EFFECTS_CONTRAIL_LOCATION_H
#define EFFECTS_CONTRAIL_LOCATION_H

#include <stddef.h>

#include "memory/data.h"
#include "math/matrix_math_types.h"
#include "effects/effect_array_globals.h"
#include "gpu_particle/gpu_particle_globals.h"

class c_contrail;
class c_contrail_profile;
class c_contrail_states;

class c_contrail_location {
public:
    // bits of c_contrail_location::flags
    enum
    {
        _contrail_location_should_frame_advance_bit = 0
    };

    static void initialize_for_map();
    static void dispose_from_game();
    long identifier;
    long m_next_sibling_index;
    long m_parent_system_index;
    long m_first_contrail_index;
    unsigned long flags;
    real_matrix4x3 matrix;
    real_vector3d velocity;
    real_point3d origin;
    void frame_advance(float delta_time);
    __forceinline void set_should_frame_advance(bool should_frame_advance) { if (should_frame_advance) flags |= FLAG(_contrail_location_should_frame_advance_bit); else flags &= ~FLAG(_contrail_location_should_frame_advance_bit); }
    static __forceinline c_contrail_location *get(long datum_index)
    {
        // match: 0x2cb648: unsigned short truncation keeps the second location_index load as lwz + clrlwi; the bare & 0xffff index narrows it to lhz +22
        return datum_get<c_contrail_location>(g_contrail_location_data, (unsigned short)datum_index);
    }
    static void dispose_from_map();
    static void destroy(long datum_index);
    void add_sibling(long sibling_index);
    static long create(unsigned char priority, long parent_index, const real_matrix4x3 *matrix, unsigned long random_seed);
public:
  void submit();
};


typedef char contrail_location_size[(sizeof(c_contrail_location) == 0x60) ? 1 : -1];
typedef char contrail_location_origin_offset[(offsetof(c_contrail_location, origin) == 0x54) ? 1 : -1];

#endif
