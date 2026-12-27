#ifndef CACHE_MAP_FILE_INDEX_TYPES_H
#define CACHE_MAP_FILE_INDEX_TYPES_H

enum e_map_file_index
{
    k_no_cached_map_file_index = -1,
    _first_ui_cached_map_file = 0,
    _first_multiplayer_shared_cached_map_file = 1,
    _first_single_player_shared_cached_map_file = 2,
    _first_multiplayer_cached_map_file = 3,
    _last_multiplayer_cached_map_file = 12,
    _first_single_player_cached_map_file = 13,
    _last_single_player_cached_map_file = 14,
    k_cached_map_files_count = 15,
    k_maximum_cached_map_files_count = 20
};

#endif // CACHE_MAP_FILE_INDEX_TYPES_H
