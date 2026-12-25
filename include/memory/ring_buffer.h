#ifndef MEMORY_RING_BUFFER_H
#define MEMORY_RING_BUFFER_H

#include <stddef.h>

// March ring_buffer.obj supplies the methods; network_memory's constructor
// Layout is capacity, first-element index, then live element count.
class c_ring_buffer
{
public:
    c_ring_buffer(long maximum_size) { m_ring_size = maximum_size; clear(); }
    ~c_ring_buffer() {}

    long size() const { return m_ring_size; }
    long count() const { return m_element_count; }
    bool empty() const { return count() == 0; }
    bool full() const { return count() == m_ring_size; }
    long first_element() const { return empty() ? -1 : m_head_index; }
    long last_element() const
    {
        return empty() ? -1 : (m_head_index + count() - 1) % count();
    }
    long next_element(long element_index) const
    {
        long next_element_index = -1;
        if (element_index != -1)
        {
            long index = (element_index - m_head_index + m_ring_size) % m_ring_size;
            if (index >= 0 && index < m_element_count - 1)
                next_element_index = (element_index + 1) % m_ring_size;
        }
        return next_element_index;
    }
    long previous_element(long element_index) const
    {
        long previous_element_index = -1;
        if (element_index != -1)
        {
            long index = (element_index - m_head_index + m_ring_size) % m_ring_size;
            if (index > 0 && index < m_element_count)
                previous_element_index = (element_index + m_ring_size - 1) % m_ring_size;
        }
        return previous_element_index;
    }
    void clear() { m_head_index = 0; m_element_count = 0; }
    long add_element()
    {
        long result = (m_head_index + m_element_count) % m_ring_size;
        ++m_element_count;
        return result;
    }
    long remove_element()
    {
        long result = -1;
        if (!empty())
        {
            result = m_head_index;
            m_head_index = (m_head_index + 1) % m_ring_size;
            --m_element_count;
        }
        return result;
    }
    long add_elements(long add_element_count)
    {
        long result = (m_head_index + m_element_count) % m_ring_size;
        m_element_count += add_element_count;
        return result;
    }
    long remove_elements(long remove_element_count)
    {
        long result = -1;
        if (m_element_count >= remove_element_count)
        {
            result = m_head_index;
            m_head_index = (m_head_index + remove_element_count) % m_ring_size;
            m_element_count -= remove_element_count;
        }
        return result;
    }

    long m_ring_size;
    long m_head_index;
    long m_element_count;
};

typedef char ring_buffer_size[(sizeof(c_ring_buffer) == 12) ? 1 : -1];
typedef char ring_buffer_first_offset[(offsetof(c_ring_buffer, m_head_index) == 4) ? 1 : -1];
typedef char ring_buffer_count_offset[(offsetof(c_ring_buffer, m_element_count) == 8) ? 1 : -1];

#endif // MEMORY_RING_BUFFER_H
