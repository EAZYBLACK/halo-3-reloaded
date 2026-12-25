#ifndef SAVED_GAMES_SAVED_FILM_SLOT_TYPES_H
#define SAVED_GAMES_SAVED_FILM_SLOT_TYPES_H
#include "cseries/async_double_buffer.h"
// The memory that films (playback history) and the screenshot tool share: only one of them can hold it at a time.
class c_saved_film_scratch_memory
{
public:
    enum e_system
    {
        _system_saved_film_history = 0,
        _system_take_screenshot,
        k_number_of_systems
    };
    enum e_system_state
    {
        _system_state_unused = 0,
        _system_state_acquired
    };
    struct s_system_data
    {
        s_system_data();

        long state;                            // e_system_state
        long reference_count;
        void *buffer;
        long buffer_length;
        c_async_double_buffer buffer_set;
    };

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

    void memory_initialize();
    s_system_data *try_and_acquire(long system);

    bool m_initialized;
    void *m_buffer[1];
    long m_buffer_length;
    s_system_data m_systems[k_number_of_systems];
};

typedef char saved_film_async_state_size[(sizeof(void *) != 4 || ((sizeof(c_saved_film_scratch_memory::s_system_data) == 0x98))) ? 1 : -1];
typedef char saved_film_slot_globals_size[(sizeof(void *) != 4 || sizeof(c_saved_film_scratch_memory) == 0x13c) ? 1 : -1];
extern "C" c_saved_film_scratch_memory g_saved_film_scratch_memory;
#endif
