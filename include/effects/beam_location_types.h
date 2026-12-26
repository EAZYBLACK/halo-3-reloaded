#ifndef EFFECTS_BEAM_LOCATION_TYPES_H
#define EFFECTS_BEAM_LOCATION_TYPES_H
#include <stddef.h>
#include "memory/data_types.h"
#include "effects/beam_types.h"
#include "math/real_math_types.h"

class c_beam_location
{
public:
    // bits of c_beam_location::m_flags
    enum
    {
        _first_person_bit = 0
    };

    static void dispose_from_game();
    void add_sibling(long sibling_index);
    static void destroy(long datum_index);
    static __forceinline c_beam_location *get(long datum_index);
public:
    unsigned short m_identifier;
    unsigned short m_unused;
    long m_next_sibling_index;
    long m_parent_system_index;
    long m_first_beam_index;
    unsigned long m_flags;
    real_point3d m_origin;
    real_vector3d m_direction;
    float m_length_cap;
    __forceinline void set_first_person(bool first_person) { if (first_person) m_flags |= FLAG(_first_person_bit); else m_flags &= ~FLAG(_first_person_bit); }
    __forceinline const real_point3d *get_origin() const { return &m_origin; }
    __forceinline const c_beam_system *get_parent_system() const
    {
        return c_beam_system::get(m_parent_system_index);
    }
};


typedef char beam_location_size[(sizeof(c_beam_location) == 0x30) ? 1 : -1];

#endif
