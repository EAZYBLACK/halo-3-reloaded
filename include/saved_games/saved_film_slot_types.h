#ifndef SAVED_GAMES_SAVED_FILM_SLOT_TYPES_H
#define SAVED_GAMES_SAVED_FILM_SLOT_TYPES_H
#include "cseries/async_double_buffer.h"
// The original calls this s_system_data.
struct s_saved_film_async_state
{
    s_saved_film_async_state();

    long state;
    long reference_count;
    void *buffer;
    long buffer_length;
    c_async_double_buffer buffer_set;
};

typedef char saved_film_async_state_size[(sizeof(void *) != 4 || ((sizeof(s_saved_film_async_state) == 0x98))) ? 1 : -1];

struct c_saved_film_scratch_memory
{
    __forceinline c_saved_film_scratch_memory()
    {
        unsigned long count = 2;
        long index = 0;
        do
        {
            --count;
            m_systems[index].state = 0;
            m_systems[index].reference_count = 0;
            m_systems[index].buffer = 0;
            m_systems[index].buffer_length = 0;
            ++index;
        } while (count != 0);
    }
    ~c_saved_film_scratch_memory() {}

    bool m_initialized;
    void *m_buffer[1];
    long m_buffer_length;
    s_saved_film_async_state m_systems[2];
};


typedef char saved_film_slot_globals_size[(sizeof(void *) != 4 || sizeof(c_saved_film_scratch_memory) == 0x13c) ? 1 : -1];
extern "C" c_saved_film_scratch_memory g_saved_film_scratch_memory;
#endif
