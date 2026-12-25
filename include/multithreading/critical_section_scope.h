#ifndef MULTITHREADING_CRITICAL_SECTION_SCOPE_H
#define MULTITHREADING_CRITICAL_SECTION_SCOPE_H

#include "multithreading/synchronization.h"

void internal_critical_section_leave(long critical_section_id);

class c_critical_section_scope
{
public:
    c_critical_section_scope(long critical_section, long try_acquire_milliseconds, bool *out_lock_acquired);
    void release();
    __forceinline c_critical_section_scope(long critical_section)
    {
        m_critical_section_index = critical_section;
        internal_critical_section_enter(critical_section);
        m_lock_entered = true;
    }
    __forceinline ~c_critical_section_scope()
    {
        if (m_lock_entered)
            internal_critical_section_leave(m_critical_section_index);
    }

    long m_critical_section_index;
    bool m_lock_entered;
};

#endif // MULTITHREADING_CRITICAL_SECTION_SCOPE_H
