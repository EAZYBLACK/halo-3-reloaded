#ifndef MEMORY_WRAPPED_FLAGS_H
#define MEMORY_WRAPPED_FLAGS_H

template <typename t_type> class c_basic_buffer;

#include <stddef.h>
#include <string.h>

class c_wrapped_flags
{
public:
    __forceinline c_wrapped_flags() : m_bit_storage(NULL), m_bit_count(0) {}

    __forceinline void set_bits(void *storage, unsigned long bit_count)
    {
        m_bit_storage = static_cast<unsigned long *>(storage);
        m_bit_count = bit_count;
    }
    __forceinline void set_bits(c_basic_buffer<void> storage, unsigned long max_bit_count);

    __forceinline bool test(long index) const
    {
        return (m_bit_storage[index >> 5] & (1 << (index & 31))) != 0;
    }
    __forceinline void set(long index, bool value)
    {
        unsigned long mask = 1 << (index & 31);
        unsigned long *words = m_bit_storage;
        value ? (words[index >> 5] |= mask) : (words[index >> 5] &= ~mask);
    }
    __forceinline void clear() { memset(m_bit_storage, 0, (((unsigned long)m_bit_count + 31) >> 3) & 0x1ffffffc); }

    __forceinline void set_bits(long index, unsigned long mask)
    {
        unsigned long *bits = m_bit_storage;
        bits[index >> 5] |= mask;
    }

    unsigned long *m_bit_storage;
    long m_bit_count;
};

#endif // MEMORY_WRAPPED_FLAGS_H
