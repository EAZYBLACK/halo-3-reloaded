#ifndef CACHE_OPTIONAL_CACHE_H
#define CACHE_OPTIONAL_CACHE_H

#include "cache/map_memory_configuration.h"

// Who may borrow the spare memory, in slot order.
enum e_optional_cache_user
{
    _optional_cache_user_cache_file_copying,
    _optional_cache_user_bink,
    _optional_cache_user_screenshots,
    _optional_cache_user_game_state_saving,
    _optional_cache_user_game_state_loading,
    _optional_cache_user_game_state_compressor,
    k_number_of_optional_cache_users
};

enum e_optional_cache_user_priority
{
    _optional_cache_user_can_fail,
    _optional_cache_user_cant_fail_nonblocking,
    _optional_cache_user_cant_fail_blocking,
    k_number_of_optional_cache_user_priorities
};

struct s_optional_cache_user_memory_configuration
{
    long maximum_priority;
    unsigned long maximum_size;
};

class c_optional_cache_user_callback
{
public:
    virtual void get_memory_configuration(e_map_memory_configuration configuration,
        s_optional_cache_user_memory_configuration *memory_configuration) = 0;
    virtual void idle(const void *memory) = 0;
    virtual void terminate(const void *memory) = 0;
};

typedef char optional_cache_user_memory_configuration_size[
    (sizeof(s_optional_cache_user_memory_configuration) == 8) ? 1 : -1];
typedef char optional_cache_user_callback_size[
    (sizeof(c_optional_cache_user_callback) == sizeof(void *)) ? 1 : -1];

#endif // CACHE_OPTIONAL_CACHE_H
