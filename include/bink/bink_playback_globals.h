#ifndef BINK_BINK_PLAYBACK_GLOBALS_H
#define BINK_BINK_PLAYBACK_GLOBALS_H

#include "saved_games/game_state_procs_types.h"

union real_vector4d;

// Game-state proc listener of the bink movie buffer (slot 1, vtable 0x3e298).
class c_bink_optional_cache_callback : public c_optional_cache_user_callback
{
public:
    virtual void get_memory_configuration(e_map_memory_configuration map_configuration, s_optional_cache_user_memory_configuration *out_memory_configuration);
    virtual void idle(const void *);
    virtual void terminate(const void *);
};

extern "C" {
extern unsigned long g_bink_last_activity_time;
extern c_bink_optional_cache_callback g_bink_optional_cache_callback;
extern long last_attract_movie;
extern real_vector4d g_bink_pixel_shader_constants[4];
}

extern "C" {
extern unsigned long g_bink_available_physical_memory;
extern void *g_bink_allocations[16];
extern long g_bink_allocation_count;
}


#endif // BINK_BINK_PLAYBACK_GLOBALS_H
