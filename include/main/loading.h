#ifndef MAIN_LOADING_H
#define MAIN_LOADING_H

enum e_map_load_type
{
    _map_load_type_precache = 0,
    _map_load_type_pending,
    _map_load_type_immediate,
    k_map_load_type_count
};

// Functions defined in tu/blamlibxbox/loading.cpp that other units call.

extern "C" void loading_get_campaign_map(int *campaign_id, int *map_id);
extern "C" long main_load_map_with_insertion_point(short campaign_insertion_point_index,const char *map_name,long map_load_type);
extern "C" long main_load_map_status_with_insertion_point(short campaign_insertion_point_index, const char *map_name);
extern "C" char *get_next_scenario_path(char *path,long maximum_characters);
extern "C" void loading_basic_progress_update_size(unsigned int bytes_remaining);

enum e_cache_file_load_action
{
    _cache_file_load_action_none = -1,
    _cache_file_load_action_precache_level,
    _cache_file_load_action_request_level,
    _cache_file_load_action_console_command,
    _cache_file_load_action_precache_single_player_shared_level,
    _cache_file_load_action_introduction,
    _cache_file_load_action_precache_multiplayer_shared_level,
    _cache_file_load_action_precache_main_menu,

    k_cache_file_load_action_count
};

struct s_main_loading_action
{
    char map_name[256];
    e_cache_file_load_action action;
    bool start_only; // leave a copy that is already under way alone
    bool kill_intro_and_campaign;
};

extern "C" bool main_loading_get_action(s_main_loading_action *out_action);

struct s_user_interface_foreign_globals
{
    long last_campaign_id;
    long last_map_id;
    char last_scenario_path[260];
};


extern "C" s_user_interface_foreign_globals g_loading_map_path_cache;

#endif // MAIN_LOADING_H
