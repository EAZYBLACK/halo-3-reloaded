#ifndef MEMORY_OPAQUE_DATA_H
#define MEMORY_OPAQUE_DATA_H

#include "cseries/placement_new.h"
#include "cseries/pointer_utilities.h"

// Room for one object that is constructed and destroyed on demand.
// k_size includes the slack needed to align the object to 1 << k_alignment_bits bytes.
template <typename t_type, long k_size, long k_alignment_bits>
class c_typed_opaque_data
{
public:
    __forceinline c_typed_opaque_data() : m_live_object(0) {}

    __forceinline bool alive() const { return m_live_object != 0; }
    __forceinline t_type *get() const { return m_live_object; }

    __forceinline t_type *construct()
    {
        m_live_object = new (align_pointer(m_opaque_data, k_alignment_bits)) t_type();
        return m_live_object;
    }
    template <typename t_argument>
    inline t_type *construct(t_argument argument)
    {
        t_type *object = new (align_pointer(m_opaque_data, k_alignment_bits)) t_type(argument);
        m_live_object = object;
        return object;
    }

    __forceinline void destruct()
    {
        m_live_object->t_type::~t_type();
        m_live_object = 0;
    }
    inline void destruct_if_alive()
    {
        if (m_live_object != 0)
            destruct();
    }

    char m_opaque_data[k_size];
    t_type *m_live_object;
};

#endif // MEMORY_OPAQUE_DATA_H
