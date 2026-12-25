#ifndef SAVED_GAMES_GAME_STATE_PROCS_H
#define SAVED_GAMES_GAME_STATE_PROCS_H

#include "saved_games/game_state_procs_types.h"

// Functions defined in tu/blamlibxbox/game_state_procs.cpp.

void restricted_region_handle_gamestate_load();
void _optional_cache_free(long index, void *pointer);

struct s_game_state_compressed_buffer;

class c_screenshots_loader_optional_cache_callback : public c_optional_cache_user_callback
{
public:
    virtual void get_memory_configuration(e_map_memory_configuration configuration, s_optional_cache_user_memory_configuration *memory_configuration);
    virtual void idle(const void *);
    virtual void terminate(const void *);
};

extern c_screenshots_loader_optional_cache_callback g_screenshots_optional_cache_callback;

struct c_fallback_optional_cache_backend;
extern c_fallback_optional_cache_backend g_fallback_optional_cache;

extern "C" unsigned char game_state_compressor_lock(s_game_state_compressed_buffer *buffer);
extern "C" void game_state_compressor_unlock(s_game_state_compressed_buffer *buffer);
extern "C" void game_state_call_after_save_procs(long game_state_proc_flags);
extern "C" void game_state_call_before_save_procs(int game_state_proc_flags);
extern "C" void optional_cache_terminate_allocations(void);
extern "C" void *_optional_cache_try_to_allocate(long index, long priority, long allocation_size, c_optional_cache_user_callback *listener);
extern "C" void cache_file_copy_allocate_buffer(long desired_buffer_size);
extern "C" void game_state_dispose_shared_lock(void);
extern "C" void game_state_dispose_stream_state(void);

enum e_map_memory_configuration;

extern "C" void optional_cache_initialize(void);
extern "C" void optional_cache_memory_initialize(e_map_memory_configuration map_configuration);
extern "C" void optional_cache_memory_dispose(void);
extern "C" void screenshots_loader_initialize(void);
extern "C" void screenshots_loader_dispose(void);

#endif // SAVED_GAMES_GAME_STATE_PROCS_H
