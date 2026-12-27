#ifndef MULTITHREADING_READ_WRITE_LOCK_H
#define MULTITHREADING_READ_WRITE_LOCK_H

#include "cache/critical_sections_types.h"
#include "cache/synchronization_semaphore_types.h"
#include "multithreading/semaphore_definitions.h"
#include "multithreading/synchronization.h"

// March read_write_lock.cpp: section, semaphore and maximum signal count.
class c_read_write_lock
{
public:
    __forceinline c_read_write_lock() : m_write_lock(k_invalid_critical_section), m_read_lock(k_invalid_semaphore), m_max_readers(-1) {}
    __forceinline ~c_read_write_lock()
    {
        m_write_lock = k_invalid_critical_section;
        m_read_lock = k_invalid_semaphore;
        m_max_readers = -1;
    }

    void setup(e_critical_sections critical_section_index, e_synchronization_semaphore semaphore_index);
    __forceinline void read_lock() { internal_semaphore_take(m_read_lock); }
    __forceinline void read_unlock() { internal_semaphore_release(m_read_lock); }
    void write_lock();
    void write_unlock();

private:
    e_critical_sections m_write_lock;
    e_synchronization_semaphore m_read_lock;
    long m_max_readers;
};

typedef char read_write_lock_size[(sizeof(long) != 4 || (sizeof(c_read_write_lock) == 12)) ? 1 : -1];

#endif // MULTITHREADING_READ_WRITE_LOCK_H
