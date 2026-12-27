#ifndef SAVED_GAMES_GAME_STATE_PROCS_TYPES_H
#define SAVED_GAMES_GAME_STATE_PROCS_TYPES_H

#include <stddef.h>
#include "cache/optional_cache.h"

// Layout shared with the owning game_state_procs.cpp.

// The spare memory a map leaves over: one user at a time per slot, lent by the backend of the current map.
struct c_optional_cache_backend
{
    virtual void initialize(e_map_memory_configuration configuration, s_optional_cache_user_memory_configuration *user_memory_configurations) = 0;
    virtual void dispose() = 0;
    virtual void *try_to_allocate(long user, long priority, long size, c_optional_cache_user_callback *callback) = 0;
    virtual void deallocate(long user, void *memory) = 0;
};

struct s_optional_cache_user
{
    c_optional_cache_user_callback *callback;
    void *allocated_memory;
};

struct s_optional_cache_globals
{
    c_optional_cache_backend *cache_backends[2];
    c_optional_cache_backend *volatile active_cache_backend;
    s_optional_cache_user cache_users[k_number_of_optional_cache_users];
    unsigned long active_cache_users[1];
};

typedef char optional_cache_user_size[(sizeof(void *) != 4 || ((sizeof(s_optional_cache_user) == 8))) ? 1 : -1];
typedef char optional_cache_users_offset[(sizeof(void *) != 4 || ((offsetof(s_optional_cache_globals, cache_users) == 0xc))) ? 1 : -1];
typedef char optional_cache_globals_size[(sizeof(void *) != 4 || ((sizeof(s_optional_cache_globals) == 0x40))) ? 1 : -1];

#endif // SAVED_GAMES_GAME_STATE_PROCS_TYPES_H
