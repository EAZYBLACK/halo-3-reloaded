// blamlibxbox/read_write_lock.obj: from the records 0x21c560 0x21c5d8 0x21c690
// @flags /TP /O2 /Oc
// @address 0x22d0a8 ?setup@c_read_write_lock@@QAAXW4e_critical_sections@@W4e_synchronization_semaphore@@@Z
// @address 0x22d120 ?write_lock@c_read_write_lock@@QAAXXZ
// @address 0x22d1d8 ?write_unlock@c_read_write_lock@@QAAXXZ
#include "multithreading/read_write_lock.h"
#include "multithreading/synchronization.h"
#include "multithreading/synchronization_types.h"

static __forceinline void read_write_lock_leave_section(long section)
{
    if (section != -1)
    {
        _InterlockedDecrement(&g_synch_globals.critical_sections[section].lock_count.value);
        RtlLeaveCriticalSection(&g_synch_globals.critical_sections[section].critical_section);
    }
}

void c_read_write_lock::setup(e_critical_sections critical_section_index, e_synchronization_semaphore semaphore_index)
{
    m_max_readers = sempahore_get_max_signal_count(semaphore_index);
    m_write_lock = critical_section_index;
    m_read_lock = semaphore_index;
    for (long index = 0; index < m_max_readers; ++index)
        internal_semaphore_release(m_read_lock);
}

void c_read_write_lock::write_lock()
{
    if (m_write_lock != -1)
        internal_critical_section_enter(m_write_lock);
    for (long index = 0; index < m_max_readers; ++index)
        internal_semaphore_take(m_read_lock);
    read_write_lock_leave_section(m_write_lock);
}

void c_read_write_lock::write_unlock()
{
    for (long index = 0; index < m_max_readers; ++index)
        internal_semaphore_release(m_read_lock);
}
