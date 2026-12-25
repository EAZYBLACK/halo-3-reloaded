#ifndef SAVED_GAMES_GAME_STATE_XENON_TYPES_H
#define SAVED_GAMES_GAME_STATE_XENON_TYPES_H

#include "cache/cache_file_header.h"
#include "cseries/cseries.h"
#include "saved_games/game_state_xenon_globals.h"

struct s_cached_map_file
{
    s_cached_map_file()
    {
        cache_file_header_construct(&header);
    }
    void *handle;
    union
    {
        char buffer[0x3000];
        s_cache_file_header header;
    };
    long bulk_read_handle;
    void *overlapped_handle;
};

struct s_failed_map { c_static_string<256> map_name; long time_in_milliseconds; long count; };

struct s_cache_file_table_of_contents_base
{
    s_cache_file_table_of_contents_base(s_cache_file_table_of_contents *self)
    {
        // match: 0x2037e8: singleton global constructor specialization
        __assume(self == &cache_file_table_of_contents);
    }
};

struct s_cache_file_table_of_contents : s_cache_file_table_of_contents_base
{
    s_cache_file_table_of_contents();
    s_cached_map_file cached_map_files[15];
    long open_map_file_index;
    long locked_map_file_index;
    long pending_map_file_index;
    long pending_action;
    s_failed_map failed_maps[8];
};

typedef char xenon_game_state_file_size_check[(sizeof(void *) != 4 || ((sizeof(s_cached_map_file) == 0x3010))) ? 1 : -1];
typedef char xenon_game_state_file_header_offset_check[(offsetof(s_cached_map_file, header) == 8) ? 1 : -1];
typedef char xenon_game_state_file_io_index_offset_check[(offsetof(s_cached_map_file, bulk_read_handle) == 0x3008) ? 1 : -1];

#endif
