// blamlibxbox/loading.obj: from the records 0x843f0 0x1efd58 0x1efe08 0x1f0188 0x1f0370 0x1f0998
// @flags /TP /O2 /Oc
#include "bink/bink_playback_types.h"
#include "game/game_types.h"
#include "math/real_math_constants.h"
#include "shell/utility_drive.h"
#include "memory/tls_globals.h"
#include <string.h>
#include "game/game_globals_storage.h"
#include "networking/logic/network_session_interface.h"
#include "cache/cache_files_windows.h"
#include "main/main.h"
#include "saved_games/game_state_xenon.h"
#include "main/loading.h"
#include "main/loading_progress.h"
#include "tag_files/tag_resource_cache_paging.h"
#include "bink/bink_playback.h"
#include "main/levels.h"
#include "main/levels_globals.h"
#include "cseries/crt_xdk.h"
#include "scenario/scenario_tag.h"
#include "cache/geometry_globals.h"
#include "scenario/scenario.h"
#include "cache/cache_files_windows_paths.h"
#include "interface/user_interface_global_flags_types.h"
#include "main/levels_map_datum_types.h"
#include "cache/cache_file_tag_resource_runtime_interface.h"
#include "cache/tag_resource_page_table.h"
#include "cache/tag_resource_cache_new.h"
#include "main/game_preferences_types.h"
#include "main/game_preferences_game_setup.h"
#include "interface/gui_pregame_setup_types.h"
#include "game/game_state_accessors.h"
#include "cache/cache_file_progress_types.h"
#include "networking/session/network_session_interface_globals_types.h"
// @address 0x8c3f05 g_utility_drive_mounted
// @address 0x76b8d0 g_resource_runtime_manager
// @address 0x9900b8 ?g_level_globals@@3Us_level_globals@@A
// @address 0x200e68 loading_basic_progress_update_size
// @address 0x91ac8 cache_files_copy_do_work

struct s_cache_files_windows_load_status;
extern "C" {
// @address 0x7fc66c loading_globals
loading_progress_globals loading_globals = {};
}

// @address 0x8b8f38 g_loading_map_path_cache
extern "C" { s_user_interface_foreign_globals g_loading_map_path_cache; }

// @address 0x943f0 loading_get_campaign_map
extern "C" void loading_get_campaign_map(int *campaign_id, int *map_id)
{
    const s_gui_game_setup_storage::s_campaign_settings *setup =
        &global_preferences_get_game_setup_storage()->campaign;
    int current_campaign_id = setup->campaign_id;
    int current_map_id = setup->map_id;
    char valid = setup->valid;
    *campaign_id = current_campaign_id;
    *map_id = current_map_id;
    if (valid == 0 || current_campaign_id == -1 || current_map_id == -1) {
        *campaign_id = 1;
        *map_id = 0xbbd;
    }
}
// @address 0x200220 get_next_scenario_path
char *get_next_scenario_path(char *path,long maximum_characters)
{
    const game_options *options = &tls_game_globals()->options;
    path[0] = 0;
    if (options && options->game_mode == _game_mode_campaign) {
        long campaign = options->campaign_id;
        long map = options->map_id;
        if (campaign == -1) campaign = levels_get_campaign_id_from_path(options->scenario_path);
        if (campaign != -1) {
            e_map_id next_map = levels_get_campaign_next_map_id((e_campaign_id)campaign,(e_map_id)map);
            if (next_map != _map_id_none) {
                s_level_datum level;
                if (levels_try_and_get_by_map_id((s_data_array *)g_level_globals.campaign_levels,next_map,&level)) csstrnzcpy(path,level.scenario_file,256);
            }
        }
    }
    return path;
}
static __forceinline bool loading_bink_playing()
{
    return bink_globals.initialized && bink_globals.playing;
}
static __forceinline long loading_cached_level(const char *path)
{
    long cached = cache_files_get_current_load_action(path);
    if (cached == -1)
        cached = cache_files_get_pending_load_action(path);
    return cached;
}
static __forceinline void main_loading_action_set(s_main_loading_action *action, const char *map_name, e_cache_file_load_action load_action)
{
    strncpy(action->map_name, map_name, 256);
    action->action = load_action;
    action->map_name[255] = 0;
}
// @address 0x2002d0 main_loading_get_action
extern "C" bool main_loading_get_action(s_main_loading_action *out_action)
{
    scenario *current = global_scenario;
    bool has_scenario = current != 0;
    bool is_mainmenu = false;
    bool is_campaign = false;
    long intro_state = cache_files_get_file_status("levels\\solo\\005_intro\\005_intro");
    bool is_intro;
    {
        int campaign_id;
        int map_id;
        loading_get_campaign_map(&campaign_id, &map_id);
        is_intro = campaign_id == _campaign_id_default && map_id == _map_id_first;
    }
    bool matchmaking = network_life_cycle_in_matchmaking();
    {
        e_campaign_id session_campaign_id;
        e_map_id session_map_id;
        if (network_life_cycle_session_get_map(&session_campaign_id, &session_map_id)) {
            if (session_map_id != _map_id_first)
                is_intro = false;
            if (!matchmaking) {
                s_level_datum level;
                matchmaking = levels_try_and_get_by_map_id((s_data_array *)g_level_globals.multiplayer_levels, session_map_id, &level);
            }
        }
    }
    if (has_scenario) {
        is_mainmenu = current->type == _scenario_type_main_menu;
        is_campaign = _scenario_type_solo == current->type;
    }
    s_main_loading_action result;
    result.start_only = true;
    result.kill_intro_and_campaign = false;
    result.map_name[0] = 0;
    result.action = _cache_file_load_action_precache_level;
    if (cache_files_get_file_status("levels\\shared\\shared\\shared") == _cache_file_not_loaded)
        main_loading_action_set(&result, "levels\\shared\\shared\\shared", _cache_file_load_action_precache_multiplayer_shared_level);
    else if (cache_files_get_file_status("levels\\ui\\mainmenu\\mainmenu") == _cache_file_not_loaded)
        main_loading_action_set(&result, "levels\\ui\\mainmenu\\mainmenu", _cache_file_load_action_precache_main_menu);
    else if (matchmaking)
        result.kill_intro_and_campaign = true;
    else if ((is_mainmenu || !has_scenario) && is_intro && (intro_state == _cache_file_not_loaded || intro_state == _cache_file_pending))
        main_loading_action_set(&result, "levels\\solo\\005_intro\\005_intro", _cache_file_load_action_introduction);
    else if (is_mainmenu && !is_intro && loading_cached_level("levels\\solo\\005_intro\\005_intro") == _cache_file_load_action_introduction) {
        result.start_only = false;
        main_loading_action_set(&result, "levels\\solo\\005_intro\\005_intro", _cache_file_load_action_precache_level);
    }
    else if (cache_files_get_file_status("levels\\shared\\shared\\campaign") == _cache_file_not_loaded)
        main_loading_action_set(&result, "levels\\shared\\shared\\campaign", _cache_file_load_action_precache_single_player_shared_level);
    else if (is_campaign) {
        char name[256];
        get_next_scenario_path(name, 256);
        if (name[0] != 0)
            main_loading_action_set(&result, name, _cache_file_load_action_precache_level);
    }
    else if (is_mainmenu && !loading_bink_playing()) {
        char map_name[256];
        int campaign;
        int map;
        loading_get_campaign_map(&campaign, &map);
        if (campaign != -1 && map != -1) {
            if (campaign == g_loading_map_path_cache.last_campaign_id && map == g_loading_map_path_cache.last_map_id) {
                strncpy(map_name, g_loading_map_path_cache.last_scenario_path, 260);
            }
            else {
                map_name[0] = 0;
                levels_get_path(campaign, map, map_name, 256);
                strncpy(g_loading_map_path_cache.last_scenario_path, map_name, 260);
                g_loading_map_path_cache.last_campaign_id = campaign;
                g_loading_map_path_cache.last_map_id = map;
            }
        }
        if (map_name[0] != 0)
            main_loading_action_set(&result, map_name, _cache_file_load_action_precache_level);
    }
    if (out_action)
        *out_action = result;
    return true;
}
// @rdata 0x8202496c k_loading_progress_epsilon
static const float k_loading_progress_epsilon = 0.0001f;

void loading_basic_progress_update_size(unsigned int bytes_remaining)
{
    if (!loading_globals.visible) return;
    if ((unsigned long)loading_globals.stage > _basic_loading_phase_resource_load) return;
    float weight[3][2] = { {0.0f, 8388608.0f}, {8388608.0f, 16777216.0f}, {8388608.0f, 16777216.0f} };
    float maximum = loading_globals.maximum[loading_globals.stage];
    float value = (float)bytes_remaining;
    loading_globals.maximum[loading_globals.stage] = value > maximum ? value : maximum;
    loading_globals.current[loading_globals.stage] = value;
    float total = 0.0f;
    float loaded = 0.0f;
    for (unsigned long i = 0; i < 3; i++) {
        float w = weight[i][g_utility_drive_mounted];
        total += loading_globals.maximum[i] * (1.0f / w);
        loaded += loading_globals.current[i] * (1.0f / w);
    }
    if (total > k_loading_progress_epsilon) {
        loading_globals.progress = 1.0f - loaded / total;
        return;
    }
    loading_globals.progress = 0.0f;
}
// @address 0x200650 main_load_map_with_insertion_point
extern "C" long main_load_map_with_insertion_point(short campaign_insertion_point_index,const char *map_name,long map_load_type)
{
    long result = 1;
    long state = cache_files_get_file_status(map_name);
    if (state != _cache_file_loaded && state != _cache_file_failed_to_load) {
        bool full = false;
        long level;
        switch (map_load_type) {
        case _map_load_type_precache:
            level = _cache_file_load_action_precache_level;
            break;
        case _map_load_type_pending:
            level = _cache_file_load_action_request_level;
            break;
        default:
            level = _cache_file_load_action_console_command;
            full = true;
            break;
        }
        long cached = cache_files_get_current_load_action(map_name);
        if (cached == -1)
            cached = cache_files_get_pending_load_action(map_name);
        if (cached < level)
            cache_files_copy_map(map_name,level);
        if (full) {
            long total = cache_files_individual_map_size(map_name);
            if (loading_globals.visible) {
                loading_globals.stage = _basic_loading_phase_map_copy;
                loading_basic_progress_update_size((unsigned int)total);
            }
            float one = 1.0f;
            do {
                float done_fraction = cache_files_individual_map_progress(map_name);
                float remain = one - done_fraction;
                unsigned int done = (unsigned int)cache_files_individual_map_size(map_name);
                loading_basic_progress_update_size((unsigned int)((float)done * remain));
                main_loading_idle();
                state = cache_files_get_file_status(map_name);
                if (state == _cache_file_not_loaded)
                    cache_files_copy_map(map_name,level);
                cache_files_copy_do_work();
                SwitchToThread();
                main_loop_pregame();
                state = cache_files_get_file_status(map_name);
            } while (state == _cache_file_loading || state == _cache_file_pending || state == _cache_file_not_loaded);
            if (loading_globals.visible) {
                loading_basic_progress_update_size(0);
                loading_globals.stage = (unsigned long)-1;
            }
            state = cache_files_get_file_status(map_name);
        }
    }
    if (map_load_type == _map_load_type_immediate) {
        if (state == _cache_file_failed_to_load)
            result = 0;
    }
    else if (map_load_type == _map_load_type_pending && g_resource_runtime_manager.m_live_object != 0) {
        cache_file_tag_resource_runtime_manager_start_prefetching_map((s_cache_files_windows_load_status *)g_resource_runtime_manager.m_live_object,campaign_insertion_point_index,map_name);
    }
    return result;
}

static __forceinline unsigned char loading_resources_loaded(c_cache_file_tag_resource_runtime_manager *manager, short map_index, const char *path)
{
    unsigned char result = false;
    if (manager->m_cache_file_resource_gestalt_index != -1) {
        char name[256];
        name[0] = 0;
        canonicalize_map_path(path, (c_static_string<256> *)name);
        if (!manager->m_dirty_prefetch_map_state && strncmp(manager->m_prefetching_state.active_prefetch.map_name.get_string(), name, 256) == 0 &&
            (map_index == -1 || manager->m_prefetching_state.active_prefetch.insertion_point_index == map_index))
            result = tag_resource_page_table_all_pending_pages_processed(&manager->m_threaded_tag_resource_cache.m_cache_page_table);
    }
    return result;
}
// @address 0x200838 main_load_map_status_with_insertion_point
extern "C" long main_load_map_status_with_insertion_point(short campaign_insertion_point_index, const char *map_name)
{
    long result;
    switch (cache_files_get_file_status(map_name)) {
    case _cache_file_not_loaded:
        result = _map_load_status_none;
        break;
    case _cache_file_pending:
    case _cache_file_loading:
        result = _map_load_status_loading;
        break;
    case _cache_file_loaded:
        result = _map_load_status_loaded;
        break;
    case _cache_file_failed_to_load:
        result = _map_load_status_failed_to_load;
        break;
    default:
        // match: 0x200838: unreachable hint omits dead branch check
        __assume(0);
    }
    if (game_in_progress_inline() && result == _map_load_status_loaded) {
        unsigned char loaded = true;
        if (g_resource_runtime_manager.m_live_object)
            loaded = loading_resources_loaded(g_resource_runtime_manager.m_live_object, campaign_insertion_point_index, map_name);
        result = (loaded != 0) + 2;
    }
    return result;
}
