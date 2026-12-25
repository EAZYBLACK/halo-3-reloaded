#ifndef CACHE_CACHE_FILE_PROGRESS_TYPES_H
#define CACHE_CACHE_FILE_PROGRESS_TYPES_H

enum e_scenario_type
{
    _scenario_type_solo = 0,
    _scenario_type_multiplayer = 1,
    _scenario_type_main_menu = 2,
    _scenario_type_multiplayer_shared = 3,
    _scenario_type_single_player_shared = 4
};

enum e_cache_file_progress_type
{
    _cache_file_progress_completed = 0,
    _cache_file_megabytes_remaining = 1
};

float cache_file_map_progress_helper(e_scenario_type scenario_type, const char *map_name, e_cache_file_progress_type progress_type);

#endif // CACHE_CACHE_FILE_PROGRESS_TYPES_H
