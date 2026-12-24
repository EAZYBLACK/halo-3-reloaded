#ifndef SAVED_GAMES_SAVED_FILM_SLOT_TYPES_H
#define SAVED_GAMES_SAVED_FILM_SLOT_TYPES_H
#include "cseries/async_double_buffer.h"
struct s_saved_film_async_state
{
    s_saved_film_async_state();

    long state;
    long reference_count;
    void *buffer;
    long buffer_length;
    c_async_double_buffer async_buffer;
};

typedef char saved_film_async_state_size[(sizeof(void *) != 4 || ((sizeof(s_saved_film_async_state) == 0x98))) ? 1 : -1];

struct s_saved_film_slot_globals
{
    __forceinline s_saved_film_slot_globals()
    {
        unsigned long count = 2;
        long index = 0;
        do
        {
            --count;
            systems[index].state = 0;
            systems[index].reference_count = 0;
            systems[index].buffer = 0;
            systems[index].buffer_length = 0;
            ++index;
        } while (count != 0);
    }
    ~s_saved_film_slot_globals() {}

    bool initialized;
    void *memory_blocks[1];
    long buffer_length;
    s_saved_film_async_state systems[2];
};


typedef char saved_film_slot_globals_size[(sizeof(void *) != 4 || sizeof(s_saved_film_slot_globals) == 0x13c) ? 1 : -1];
extern "C" s_saved_film_slot_globals g_saved_film_slots;
#endif
