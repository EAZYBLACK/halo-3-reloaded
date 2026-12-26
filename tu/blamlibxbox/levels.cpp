// blamlibxbox/levels.obj: from the records 0x845a8 0xa6cf8 0xa6e18 0x1e50f8 0x1e51e8 0x1e5208 0x1e5330 0x1e53f0 0x1e5500 0x1e5620 0x1e5768 0x1e5828 0x1e58e8 0x1e5a18 0x1e66a0 0x1e6b28 0x1e7238 0x21bed8 0x4d8ca8
#include "scenario/scenario.h"
#include "memory/runtime_state_allocation.h"
#include "cseries/async_helpers.h"
#include "cseries/byte_swapping.h"
#include "cseries/async_block.h"
// @flags /TP /O2 /Oc
#include "memory/tls_globals.h"
#include "memory/data_types.h"
#include "game/game_globals_storage.h"
#include "game/game_types.h"
#include <string.h>
#include <ppcintrinsics.h>
#include "multithreading/synchronization.h"
#include "multithreading/synchronization_object_types.h"
#include "main/main_flag_state.h"
#include "bink/bink_playback_types.h"
#include "interface/user_interface.h"
#include "text/unicode.h"
#include "text/font_cache.h"
#include "main/levels.h"
#include "saved_games/content_catalogue.h"
#include "cache/cache_files.h"
#include "saved_games/autosave_queue.h"
#include "cseries/cseries.h"
#include "bink/bink_playback.h"
#include "cseries/async.h"
#include "main/levels_map_datum_types.h"
#include "saved_games/iterator_types.h"
#include "memory/wrapped_arrays.h"





#include "multithreading/synchronized_value.h"
#include "scenario/scenario_tag.h"
#include "memory/data.h"

#include "main/levels_globals.h"
#include "cseries/crt_xdk.h"
#include "main/main_runtime_globals.h"
#include "networking/tools/blf_header_types.h"
#include "xbox/language_bridge.h"
#include "cseries/language.h"
#include "cseries/bit_operations.h"
#include "cache/cache_file_resource_element_set.h"
#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"
#include "cache/cache_files_windows_paths.h"
#include "cache/critical_sections_types.h"


// bits of s_campaign_datum::flags
enum e_campaign_flags
{
    _campaign_from_dlc_bit = 0,
    _campaign_unlockable_bit
};

struct s_campaign_datum
{
    short identifier;
    unsigned short flags;
    long campaign_id;
    wchar_t name[64];
    wchar_t description[128];
    long map_ids[64];
};




s_level_globals g_level_globals;
struct _bink_globals;
struct s_synchronization_globals;
// @address 0x76b844 g_runtime_state_allocation
// @address 0x76b578 g_current_language




struct s_blf_chunk_campaign
{
    s_blf_header header;
    unsigned long campaign_id;
    unsigned long flags;
    wchar_t name[12][64];
    wchar_t description[12][128];
    unsigned long scenarios[64];
};

struct s_scenario_insertion_point
{
    bool valid;
    unsigned char flags;
    unsigned short zone_set;
    long pad4;
    wchar_t name[12][32];
    wchar_t description[12][128];
};

struct s_blf_chunk_scenario
{
    s_blf_header header;
    unsigned long map_id;
    unsigned long flags;
    wchar_t name[12][32];
    wchar_t description[12][128];
    char image_file_base[256];
    char scenario_file[256];
    unsigned long presence_context_id;
    unsigned long sort_order;
    unsigned char mp_minimum_desired_players;
    unsigned char mp_maximum_desired_players;
    signed char maximum_teams[11];
    char insertion_alignment[7]; // Align the insertion records to an eight-byte boundary.
    s_scenario_insertion_point insertion_points[4];
};



static __forceinline void levels_critical_section_leave(long index)
{
    s_critical_section_table *globals = (s_critical_section_table *)(&g_synch_globals);
    _InterlockedDecrement(&globals->objects[index].lock_count);
    RtlLeaveCriticalSection((_RTL_CRITICAL_SECTION *)&globals->objects[index].critical_section);
}

// @address 0xb6bf8 levels_initialize
extern "C" void levels_initialize()
{
    memset(&g_level_globals, 0, sizeof(g_level_globals));
    g_level_globals.enumeration_task = -1;
    g_level_globals.campaigns = data_new("campaigns", 4, 0x288, 0, (c_allocation_base *)&g_runtime_state_allocation);
    g_level_globals.campaign_levels = data_new("campaign levels", 64, 0x360, 0, (c_allocation_base *)&g_runtime_state_allocation);
    g_level_globals.campaign_insertions = data_new("campaign insertions", 32, 0x50c, 0, (c_allocation_base *)&g_runtime_state_allocation);
    g_level_globals.multiplayer_levels = data_new("multiplayer levels", 50, 0x360, 0, (c_allocation_base *)&g_runtime_state_allocation);
    data_make_valid(g_level_globals.campaigns);
    data_make_valid(g_level_globals.campaign_levels);
    data_make_valid(g_level_globals.campaign_insertions);
    data_make_valid(g_level_globals.multiplayer_levels);
    g_level_globals.main_menu.flags = FLAG(_level_is_main_menu_bit);
    g_level_globals.main_menu.map_id = _map_id_mainmenu;
    g_maps_directory = "d:\\maps\\";
    csnzprintf(g_level_globals.main_menu.scenario_file, 256, "%s%s", "d:\\maps\\", "mainmenu");
    g_level_globals.initialized = 1;
    g_level_globals.need_to_enumerate_dvd = 1;
}



static __forceinline bool levels_enumeration_in_progress()
{
    return g_level_globals.enumeration_task != -1 && g_level_globals.finished.peek() == 0;
}

// @address 0x1f5070 levels_dispose
extern "C" void levels_dispose()
{
    if (levels_enumeration_in_progress())
        internal_async_yield_until_done(&g_level_globals.finished, simple_yield_function, 0, 0, 0, 0);
    g_level_globals.initialized = 0;
    g_level_globals.campaigns->valid = 0;
    g_level_globals.campaign_levels->valid = 0;
    g_level_globals.campaign_insertions->valid = 0;
    g_level_globals.multiplayer_levels->valid = 0;
    if (g_level_globals.campaigns)
        data_dispose(g_level_globals.campaigns);
    if (g_level_globals.campaign_levels)
        data_dispose(g_level_globals.campaign_levels);
    if (g_level_globals.campaign_insertions)
        data_dispose(g_level_globals.campaign_insertions);
    if (g_level_globals.multiplayer_levels)
        data_dispose(g_level_globals.multiplayer_levels);
}

// @address 0x1f5160 ?levels_dispose_from_old_map@@YAXXZ
void levels_dispose_from_old_map()
{
    content_catalogue_close_all_dlc(game_globals->options.game_mode == _game_mode_ui_shell);
}

// @address 0x233de8 ?levels_initialize_for_new_map@@YAXXZ
void levels_initialize_for_new_map(void)
{
}

// @address 0x1f52a8 levels_try_and_get_campaign_insertion
extern "C" bool levels_try_and_get_campaign_insertion(long map_id, s_level_insertion_datum *insertion)
{
    bool found = false;
    if (g_level_globals.initialized && map_id != -1) {
        internal_critical_section_enter(k_crit_section_levels);
        c_data_iterator<s_level_insertion_datum> iterator;
        iterator.begin(g_level_globals.campaign_insertions);
        while (iterator.next()) {
            if (iterator.get_datum()->map_id == map_id) {
                memcpy(insertion, iterator.get_datum(), sizeof(s_level_insertion_datum));
                found = true;
                break;
            }
        }
        internal_critical_section_leave(k_crit_section_levels);
    }
    return found;
}

// @address 0x1f5368 levels_get_campaign_id_from_path
extern "C" long levels_get_campaign_id_from_path(const char *path)
{
    long campaign_id = -1;
    if (g_level_globals.initialized) {
        internal_critical_section_enter(k_crit_section_levels);
        c_data_iterator<s_campaign_datum> iterator;
        iterator.begin(g_level_globals.campaigns);
        while (iterator.next() && campaign_id == -1) {
            s_campaign_datum *campaign = iterator.get_datum();
            for (unsigned long index = 0; index < 64 && campaign->map_ids[index] != -1; index++) {
                s_level_datum map_datum;
                if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels, campaign->map_ids[index], &map_datum)
                    && strstr(static_cast<const char *>(map_datum.scenario_file), path) != 0) {
                    campaign_id = campaign->campaign_id;
                    break;
                }
            }
        }
        levels_critical_section_leave(k_crit_section_levels);
    }
    return campaign_id;
}

// @address 0x1f5478 levels_get_campaign_level_index
extern "C" short levels_get_campaign_level_index(long campaign_id, long map_id)
{
    short result = -1;
    if (g_level_globals.initialized && map_id != -1) {
        internal_critical_section_enter(k_crit_section_levels);
        c_data_iterator<s_campaign_datum> iterator;
        iterator.begin(g_level_globals.campaigns);
        while (iterator.next() && result == -1) {
            s_campaign_datum *campaign = iterator.get_datum();
            if (campaign->campaign_id == campaign_id) {
                for (long index = 0; (unsigned long)index < 64 && campaign->map_ids[index] != -1; index++) {
                    s_level_datum map_datum;
                    if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels, campaign->map_ids[index], &map_datum)
                        && map_datum.map_id == map_id) {
                        result = (short)index;
                        break;
                    }
                }
            }
        }
        levels_critical_section_leave(k_crit_section_levels);
    }
    return result;
}

// @address 0x1f5598 levels_get_campaign_level_count
extern "C" long levels_get_campaign_level_count()
{
    long map_count = 0;
    if (g_level_globals.initialized) {
        internal_critical_section_enter(k_crit_section_levels);
        c_data_iterator<s_campaign_datum> iterator;
        iterator.begin(g_level_globals.campaigns);
        while (iterator.next()) {
            if (iterator.get_datum()->campaign_id == _campaign_id_default) {
                s_campaign_datum *campaign = iterator.get_datum();
                for (long index = 0; index < 64; index++) {
                    if (campaign->map_ids[index] != 0 && campaign->map_ids[index] != -1) {
                        map_count++;
                    }
                }
                break;
            }
        }
        levels_critical_section_leave(k_crit_section_levels);
    }
    return map_count;
}


// @address 0x1f56e0 levels_get_default_multiplayer_map_id
extern "C" long levels_get_default_multiplayer_map_id(void)
{
    long smallest_map_id = -1;
    if (g_level_globals.initialized)
    {
        internal_critical_section_enter(k_crit_section_levels);
        c_data_iterator<s_level_datum> level_iterator;
        level_iterator.begin(g_level_globals.multiplayer_levels);
        while (level_iterator.next())
        {
            long candidate_map_id = level_iterator.get_datum()->map_id;
            if (levels_get_multiplayer_map_is_allowed(candidate_map_id) &&
                (smallest_map_id == -1 || smallest_map_id > candidate_map_id))
                smallest_map_id = candidate_map_id;
        }
        internal_critical_section_leave(k_crit_section_levels);
    }
    return smallest_map_id;
}


// @address 0x1f57a0 levels_get_multiplayer_map_is_allowed
extern "C" bool levels_get_multiplayer_map_is_allowed(long map_id)
{
    bool result = true;
    if (get_alpha_is_external_beta())
        result = map_id == _map_id_deadlock || map_id == _map_id_riverworld || map_id == _map_id_snowbound;
    else if (get_alpha_is_internal_beta())
        result = map_id == _map_id_deadlock || map_id == _map_id_riverworld || map_id == _map_id_snowbound || map_id == _map_id_salvation || map_id == _map_id_zanzibar;
    return result;
}

// @address 0x1f5860 levels_get_multiplayer_map_ids
extern "C" void levels_get_multiplayer_map_ids(long *out_map_ids, long *in_out_count)
{
    long written = 0;
    if (g_level_globals.initialized) {
        internal_critical_section_enter(k_crit_section_levels);
        long capacity = *in_out_count;
        memset(out_map_ids, -1, capacity * sizeof(long));
        c_data_iterator<s_level_datum> iterator;
        iterator.begin(g_level_globals.multiplayer_levels);
        while (iterator.next() && written < capacity) {
            long unique_id = iterator.get_datum()->map_id;
            bool different = true;
            for (long index = 0; index < written && different; index++) {
                different = (out_map_ids[index] - unique_id) != 0;
            }
            if (different) {
                out_map_ids[written] = unique_id;
                written++;
            }
        }
        levels_critical_section_leave(k_crit_section_levels);
    }
    *in_out_count = written;
}

// @address 0x1f5990 levels_legendary_dlc_maps_available
// guessed name (TU2): whether any listed multiplayer map comes in a map pack of kind 2 (game_results.cpp has an
// inline copy for the TU2 achievement checks)
extern "C" bool levels_legendary_dlc_maps_available()
{
    long map_ids[32];
    long map_count = NUMBEROF(map_ids);
    levels_get_multiplayer_map_ids(map_ids, &map_count);
    for (long index = 0; index < map_count; index++) {
        for (long entry_index = 0; entry_index < NUMBEROF(g_network_configuration.map_list); entry_index++) {
            const s_map_information *entry = &g_network_configuration.map_list[entry_index];
            if (entry->map_id == map_ids[index]) {
                if (entry->dlc_pack == _dlc_pack_legendary)
                    return true;
                break;
            }
        }
    }
    return false;
}

// @address 0x1f5ab8 levels_get_path
// TU2: a disc map that the network configuration's map table places in a map pack is loaded from that pack's
// content package ("<package>:\<file>") instead of from the map directory
extern "C" char *levels_get_path(long campaign_id, long map_id, char *path, long maximum_characters)
{
    internal_critical_section_enter(k_crit_section_levels);
    path[0] = 0;
    if (map_id == _map_id_mainmenu) {
        strncpy(path, g_level_globals.main_menu.scenario_file, maximum_characters);
        path[maximum_characters - 1] = 0;
    } else {
        c_data_iterator<s_level_datum> iterator;
        iterator.begin(campaign_id == -1 ? g_level_globals.multiplayer_levels : g_level_globals.campaign_levels);
        while (iterator.next()) {
            if (iterator.get_datum()->map_id == map_id) {
                s_level_datum *map = iterator.get_datum();
                bool use_original_path = true;
                if (map->try_to_use_fake_o_dlc_path) {
                    const s_map_information *entry = NULL;
                    for (long entry_index = 0; entry_index < NUMBEROF(g_network_configuration.map_list); entry_index++) {
                        if (g_network_configuration.map_list[entry_index].map_id == map->map_id) {
                            entry = &g_network_configuration.map_list[entry_index];
                            break;
                        }
                    }
                    if (entry && entry->dlc_path_index != -1) {
                        char package_name[256];
                        package_name[0] = 0;
                        if (entry->dlc_path_index >= 0 && entry->dlc_path_index < NUMBEROF(g_network_configuration.dlc_paths)) {
                            strncpy(package_name, g_network_configuration.dlc_paths[entry->dlc_path_index], sizeof(package_name));
                            package_name[sizeof(package_name) - 1] = 0;
                        }
                        const char *map_directory = cache_files_map_directory();
                        if (strstr(map->scenario_file, map_directory) == map->scenario_file) {
                            use_original_path = false;
                            csnzprintf(path, maximum_characters, "%s:\\%s", package_name, map->scenario_file + strlen(map_directory));
                        }
                    }
                }
                if (use_original_path) {
                    strncpy(path, map->scenario_file, maximum_characters);
                    path[maximum_characters - 1] = 0;
                }
                break;
            }
        }
    }
    internal_critical_section_leave(k_crit_section_levels);
    return path;
}

// @address 0x1f5cb8 levels_get_real_physical_path
// guessed name: TU0's levels_get_path, unchanged in TU2 (no map pack redirection). Only
// content_catalogue_close_all_dlc_packages still calls it, always with a 256-byte buffer.
extern "C" char *levels_get_real_physical_path(long campaign_id, long map_id, char *path, long maximum_characters)
{
    internal_critical_section_enter(k_crit_section_levels);
    path[0] = 0;
    if (map_id == _map_id_mainmenu) {
        strncpy(path, g_level_globals.main_menu.scenario_file, maximum_characters);
        path[maximum_characters - 1] = 0;
    } else {
        c_data_iterator<s_level_datum> iterator;
        iterator.begin(campaign_id == -1 ? g_level_globals.multiplayer_levels : g_level_globals.campaign_levels);
        while (iterator.next()) {
            if (iterator.get_datum()->map_id == map_id) {
                s_level_datum *map = iterator.get_datum();
                strncpy(path, map->scenario_file, maximum_characters);
                path[maximum_characters - 1] = 0;
                break;
            }
        }
    }
    internal_critical_section_leave(k_crit_section_levels);
    return path;
}

// @address 0x1f5d98 levels_path_find_dlc_map_id
// guessed name (TU2): the last map in the array whose (possibly redirected) scenario path is the given path
static bool levels_path_find_dlc_map_id(const char *original_dlc_path, long campaign_id, s_data_array *level_data_array, s_level_datum *out_level_datum)
{
    bool found = false;
    c_data_iterator<s_level_datum> iterator;
    iterator.begin(level_data_array);
    while (iterator.next()) {
        char scenario_path[128];
        levels_get_path(campaign_id, iterator.get_datum()->map_id, scenario_path, sizeof(scenario_path));
        if (csstricmp(scenario_path, original_dlc_path) == 0) {
            memcpy(out_level_datum, iterator.get_datum(), sizeof(s_level_datum));
            found = true;
        }
    }
    return found;
}

// @address 0x1f5e40 levels_path_find_dlc_level_datum
// guessed name (TU2): turns a map path that levels_get_path redirected into a map pack back into
// the map's own path; any other path is copied unchanged
extern "C" char *levels_path_find_dlc_level_datum(const char *original_dlc_path, char *out_level_datum)
{
    bool found = false;
    if (levels_path_is_dlc(original_dlc_path)) {
        internal_critical_section_enter(k_crit_section_levels);
        s_level_datum map;
        bool map_found = false;
        if (levels_path_find_dlc_map_id(original_dlc_path, -1, g_level_globals.multiplayer_levels, &map) ||
            levels_path_find_dlc_map_id(original_dlc_path, _campaign_id_default, g_level_globals.campaign_levels, &map))
            map_found = true;
        if (map_found) {
            strncpy(out_level_datum, map.scenario_file, 256);
            found = true;
            out_level_datum[255] = 0;
        }
        internal_critical_section_leave(k_crit_section_levels);
    }
    if (!found) {
        strncpy(out_level_datum, original_dlc_path, 256);
        out_level_datum[255] = 0;
    }
    return out_level_datum;
}

// @address 0x1f7700 levels_try_and_get_by_map_id
extern "C" bool levels_try_and_get_by_map_id(s_data_array *data_array, int map_id, s_level_datum *level)
{
    bool found = false;
    if (g_level_globals.initialized && map_id != -1) {
        internal_critical_section_enter(k_crit_section_levels);
        c_data_iterator<s_level_datum> iterator;
        iterator.begin(data_array);
        while (iterator.next()) {
            if (iterator.get_datum()->map_id == map_id) {
                memcpy(level, iterator.get_datum(), sizeof(s_level_datum));
                found = true;
                break;
            }
        }
        internal_critical_section_leave(k_crit_section_levels);
    }
    return found;
}


e_map_id levels_get_campaign_next_map_id(e_campaign_id campaign_id, e_map_id map_id)
{
    long next_map_id = -1;
    if (g_level_globals.initialized && campaign_id != -1 && map_id != -1) {
        internal_critical_section_enter(k_crit_section_levels);
        c_data_iterator<s_campaign_datum> iterator;
        iterator.begin(g_level_globals.campaigns);
        while (iterator.next()) {
            if (iterator.get_datum()->campaign_id == campaign_id) {
                break;
            }
        }
        if (iterator.get_datum()) {
            s_campaign_datum *campaign = iterator.get_datum();
            for (unsigned long index = 0; index < 64; index++) {
                if (campaign->map_ids[index] == map_id) {
                    next_map_id = index < 63 ? campaign->map_ids[index + 1] : -1;
                    break;
                }
            }
        }
        internal_critical_section_leave(k_crit_section_levels);
    }
    return (e_map_id)next_map_id;
}

static __forceinline bool levels_index_in_range(long index, long base, long count)
{
    return index - base >= 0 && index - base < count;
}

// @address 0x22ca20 cache_file_resource_uber_location_table_usable_location
extern "C" unsigned char cache_file_resource_uber_location_table_usable_location(const c_cache_file_resource_uber_location_table *set, long location_index)
{
    bool result = false;
    if (levels_index_in_range(location_index, 0, set->m_file_location_table->m_file_locations.count())) {
        result = true;
    } else {
        long base = set->m_file_location_table->m_file_locations.count();
        if (levels_index_in_range(location_index, base, set->m_shared_location_table->m_header_file_locations->actual_count)) {
            result = location_index >= base && location_index < set->m_shared_location_table->m_header_file_locations->actual_count + base;
        } else {
            long size = set->m_shared_location_table->m_header_file_locations->maximum_count;
            long start = size + base;
            if (levels_index_in_range(location_index, start, set->m_prefetch_location_table->m_header_file_locations->actual_count)) {
                result = location_index >= start && location_index < set->m_prefetch_location_table->m_header_file_locations->actual_count + size + base;
            }
        }
    }
    return result;
}




// @address 0x4f10a8 parse_xml_level
extern "C" bool parse_xml_level(long unused, wchar_t *name, long name_size)
{
    bool result = false;
    game_globals_storage *globals = tls_game_globals();
    name[0] = 0;
    if (globals->options.game_mode == _game_mode_campaign) {
        s_level_datum datum;
        long map_id = globals->options.map_id;
        if (levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map_id, &datum)) {
            ustrnzcpy(name, datum.name, name_size);
        }
        result = true;
    }
    return result;
}

static __forceinline unsigned char levels_campaign_map_list_busy()
{
    unsigned char busy = g_level_globals.enumeration_task != -1 && g_level_globals.finished.peek() == 0;
    return busy;
}

// @address 0x1f5180 levels_get_campaign_map_ids
extern "C" void levels_get_campaign_map_ids(long campaign_id, long *out_map_ids, long *in_out_count)
{
    long map_count = 0;
    if (g_level_globals.initialized) {
        if (!levels_campaign_map_list_busy() && campaign_id != -1) {
            c_data_iterator<s_campaign_datum> iterator;
            iterator.begin(g_level_globals.campaigns);
            s_campaign_datum *campaign = NULL;
            while (iterator.next()) {
                if (iterator.get_datum()->campaign_id == campaign_id) {
                    campaign = iterator.get_datum();
                    break;
                }
            }
            if (campaign) {
                long max_count = *in_out_count;
                if (max_count > 0) {
                    memset(out_map_ids, -1, max_count * sizeof(*out_map_ids));
                    while (map_count < max_count) {
                        long map_id = campaign->map_ids[map_count];
                        if (map_id == 0 || map_id == -1)
                            break;
                        out_map_ids[map_count] = map_id;
                        map_count++;
                    }
                }
            }
        }
    }
    *in_out_count = map_count;
}

// @address 0xb6ad8 levels_update
extern "C" void levels_update(void)
{
    long handle;
    s_async_task task;
    unsigned char busy;
    unsigned char blocked;
    if (g_level_globals.need_to_enumerate_dvd == 0 || main_globals.startup_sequence_performed == 0)
    {
        handle = g_level_globals.enumeration_task;
    }
    else
    {
        handle = g_level_globals.enumeration_task;
        busy = handle != -1 && g_level_globals.finished.peek() == 0;
        if (!busy)
        {
            blocked = bink_globals.initialized != 0 && bink_globals.playing != 0;
            if (!blocked)
            {
                task.enumerate_levels.stage = 0;
                task.enumerate_levels.enumeration_data = &g_level_globals.find_files_data;
                handle = async_task_add_ex(_async_priority_important_non_blocking, &task, _async_category_saved_games,
                    reinterpret_cast<e_async_completion (*)(s_async_task *)>(levels_dvd_enumeration_callback),
                    &g_level_globals.finished, true);
                g_level_globals.enumeration_task = handle;
                if (handle == -1)
                {
                    levels_begin_dlc_enumeration();
                    return;
                }
                g_level_globals.need_to_enumerate_dvd = 0;
            }
        }
    }
    if (handle != -1 && g_level_globals.finished.peek() == 1)
        g_level_globals.enumeration_task = -1;
    levels_begin_dlc_enumeration();
}

static __forceinline void levels_byte_swap_wide_string(wchar_t *string, long count)
{
    for (long i = count - 1; i >= 0; i--)
    {
        wchar_t character = string[i];
        string[i] = (wchar_t)((character << 8) | (character >> 8));
    }
}

// @address 0x1f6ac0 levels_add_campaign_from_configuration_file
extern "C" void levels_add_campaign_from_configuration_file(const s_blf_chunk_campaign *campaign_data, bool must_byte_swap, const char *source_directory_path, bool dlc_content)
{
    internal_critical_section_enter(k_crit_section_levels);
    long campaign_index = datum_new(g_level_globals.campaigns);
    if (campaign_index != -1)
    {
        long language = get_current_language();
        s_campaign_datum *campaign = datum_get<s_campaign_datum>(g_level_globals.campaigns, campaign_index);
        unsigned long flags = campaign_data->flags;
        if (must_byte_swap)
            flags = byte_swap_long(flags);
        campaign->flags = 0;
        operation_flag_set(campaign->flags, _campaign_from_dlc_bit, dlc_content);
        operation_flag_set(campaign->flags, _campaign_unlockable_bit, ((flags >> _campaign_unlockable_bit) & 1) != 0);
        if (must_byte_swap)
        {
            campaign->campaign_id = byte_swap_long(campaign_data->campaign_id);
            ustrnzcpy_inline(campaign->name, campaign_data->name[language], 64);
            levels_byte_swap_wide_string(campaign->name, 64);
            ustrnzcpy_inline(campaign->description, campaign_data->description[language], 128);
            levels_byte_swap_wide_string(campaign->description, 128);
            for (long i = 0; i < 64; i++)
                campaign->map_ids[i] = (campaign_data->scenarios[i] >> 24) | ((campaign_data->scenarios[i] >> 8) & 0xff00) |
                    ((campaign_data->scenarios[i] << 8) & 0xff0000) | (campaign_data->scenarios[i] << 24);
        }
        else
        {
            campaign->campaign_id = campaign_data->campaign_id;
            ustrnzcpy_inline(campaign->name, campaign_data->name[language], 64);
            ustrnzcpy_inline(campaign->description, campaign_data->description[language], 128);
            memset(campaign->map_ids, -1, sizeof(campaign->map_ids));
            for (long i = 0; i < 64; i++)
                campaign->map_ids[i] = campaign_data->scenarios[i];
        }
    }
    levels_critical_section_leave(k_crit_section_levels);
}

static __forceinline unsigned short levels_byte_swap_word(unsigned short value)
{
    return (unsigned short)((value << 8) | (value >> 8));
}

static __forceinline wchar_t *levels_map_ustrnzcpy(wchar_t *dest, const wchar_t *source, long size)
{
    for (long index = 0; index <= size - 1; index++)
    {
        wchar_t c = *source;
        dest[index] = c;
        if (c == 0)
            break;
        source++;
    }
    dest[size - 1] = 0;
    return dest;
}

static __forceinline const char *levels_get_default_map_directory()
{
    g_maps_directory = "d:\\maps\\";
    return "d:\\maps\\";
}

// @address 0x1f6f48 levels_add_level_from_configuration_file
extern "C" void levels_add_level_from_configuration_file(const s_blf_chunk_scenario *level_data, bool must_byte_swap, const char *source_directory_path, bool dlc_content)
{
    internal_critical_section_enter(k_crit_section_levels);
    long language = get_current_language();
    unsigned long flags = level_data->flags;
    if (must_byte_swap)
        flags = byte_swap_long(flags);

    s_level_datum *map = NULL;
    if (flags & (1 << _level_is_main_menu_bit))
    {
        map = &g_level_globals.main_menu;
    }
    else if ((flags & (1 << _level_is_campaign_bit)) || (flags & (1 << _level_is_multiplayer_bit)))
    {
        s_data_array *levels_data = (flags & (1 << _level_is_campaign_bit)) ? g_level_globals.campaign_levels : g_level_globals.multiplayer_levels;
        // TU2: a downloadable map whose id is already listed as a multiplayer map is not added again
        // (TU2 really does the same multiplayer lookup twice)
        bool add_map = true;
        if (dlc_content)
        {
            long map_id = must_byte_swap ? byte_swap_long(level_data->map_id) : level_data->map_id;
            s_level_datum existing_map;
            add_map = !(g_level_globals.initialized &&
                (levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, &existing_map) ||
                 levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, &existing_map)));
        }
        if (add_map)
        {
            long map_index = datum_new(levels_data);
            if (map_index != -1)
                map = datum_get<s_level_datum>(levels_data, map_index);
        }
    }

    if (map != NULL)
    {
        map->flags = 0;
        operation_flag_set(map->flags, _level_from_dlc_bit, dlc_content);
        operation_flag_set(map->flags, _level_unlockable_bit, ((flags >> _level_unlockable_bit) & 1) != 0);
        operation_flag_set(map->flags, _level_visible_in_ui, ((flags >> _level_visible_in_ui) & 1) != 0);
        operation_flag_set(map->flags, _level_allows_saved_films, ((flags >> _level_allows_saved_films) & 1) != 0);
        if (flags & (1 << _level_is_main_menu_bit))
            map->flags |= (1 << _level_is_main_menu_bit);
        else if (flags & (1 << _level_is_campaign_bit))
            map->flags |= (1 << _level_is_campaign_bit);
        else if (flags & (1 << _level_is_multiplayer_bit))
            map->flags |= (1 << _level_is_multiplayer_bit);

        if (flags & (1 << _level_in_dlc_directory_bit))
            map->flags |= (1 << _level_in_dlc_directory_bit);
        else if (flags & (1 << _level_in_test_directory_bit))
            map->flags |= (1 << _level_in_test_directory_bit);
        else if (flags & (1 << _level_in_temp_directory_bit))
            map->flags |= (1 << _level_in_temp_directory_bit);

        if (must_byte_swap)
        {
            map->map_id = byte_swap_long(level_data->map_id);
            levels_map_ustrnzcpy(map->name, level_data->name[language], 32);
            levels_byte_swap_wide_string(map->name, 32);
            levels_map_ustrnzcpy(map->description, level_data->description[language], 128);
            levels_byte_swap_wide_string(map->description, 128);
            map->presence_context_id = byte_swap_long(level_data->presence_context_id);
            map->sort_order = byte_swap_long(level_data->sort_order);
            map->minimum_desired_players = level_data->mp_minimum_desired_players;
            map->maximum_desired_players = level_data->mp_maximum_desired_players;
            for (long i = 0; i < 11; i++)
                map->maximum_teams[i] = level_data->maximum_teams[i];
        }
        else
        {
            map->map_id = level_data->map_id;
            levels_map_ustrnzcpy(map->name, level_data->name[language], 32);
            levels_map_ustrnzcpy(map->description, level_data->description[language], 128);
            map->presence_context_id = level_data->presence_context_id;
            map->sort_order = level_data->sort_order;
            map->minimum_desired_players = level_data->mp_minimum_desired_players;
            map->maximum_desired_players = level_data->mp_maximum_desired_players;
            for (long i = 0; i < 11; i++)
                map->maximum_teams[i] = level_data->maximum_teams[i];
        }

        if (bit_test(map->flags, _level_is_campaign_bit))
        {
            long insertion_datum_index = datum_new(g_level_globals.campaign_insertions);
            if (insertion_datum_index != -1)
            {
                s_level_insertion_datum *insertion = datum_get<s_level_insertion_datum>(
                    g_level_globals.campaign_insertions, insertion_datum_index);
                short insertion_count = 0;
                for (short insertion_index = 0; insertion_index < 4; insertion_index++)
                {
                    const s_scenario_insertion_point *entry = &level_data->insertion_points[insertion_index];
                    if (entry->valid)
                    {
                        if (must_byte_swap)
                        {
                            wchar_t *name = insertion->insertion_point_names[insertion_index];
                            wchar_t *description = insertion->insertion_point_descriptions[insertion_index];
                            levels_map_ustrnzcpy(name, entry->name[language], 32);
                            levels_byte_swap_wide_string(name, 32);
                            levels_map_ustrnzcpy(description, entry->description[language], 128);
                            levels_byte_swap_wide_string(description, 128);
                            insertion->insertion_point_initial_zone_set[insertion_index] = (unsigned char)levels_byte_swap_word(entry->zone_set);
                        }
                        else
                        {
                            levels_map_ustrnzcpy(insertion->insertion_point_names[insertion_index], entry->name[language], 32);
                            levels_map_ustrnzcpy(insertion->insertion_point_descriptions[insertion_index], entry->description[language], 128);
                            insertion->insertion_point_initial_zone_set[insertion_index] = (unsigned char)entry->zone_set;
                        }
                        insertion_count++;
                    }
                }
                insertion->map_id = map->map_id;
                insertion->insertion_point_count = insertion_count;
            }
        }

        if (dlc_content)
        {
            csnzprintf(map->scenario_file, 256, "%s\\%s", source_directory_path, level_data->scenario_file);
            csnzprintf(map->image_file_base, 256, "%s\\%s", source_directory_path, level_data->image_file_base);
        }
        else
        {
            csnzprintf(map->scenario_file, 256, "%s%s", levels_get_default_map_directory(), level_data->scenario_file);
            csnzprintf(map->image_file_base, 256, "%simages\\%s", levels_get_default_map_directory(), level_data->image_file_base);
            map->try_to_use_fake_o_dlc_path = true; // TU2
        }
    }

    levels_critical_section_leave(k_crit_section_levels);
}

#if !defined(_XBOX) || defined(__clang__)
#include "cache/cache_file_mods.h"
#include "cache/map_mod_catalog.h"

extern "C" void __cdecl port_mod_enumerate_info(
    void (__cdecl *visit)(const char *, const unsigned char *, unsigned int, int));
extern "C" int __cdecl port_mod_map_exists(const char *stem);

// Called on the level enumeration worker, after the signed disc catalog.
// Keep local records out of the downloaded-content and network BLF paths.
static bool levels_mod_campaign_exists(unsigned long id)
{
    c_data_iterator<s_campaign_datum> iterator;
    iterator.begin(g_level_globals.campaigns);
    while (iterator.next())
        if ((unsigned long)iterator.get_datum()->campaign_id == id)
            return true;
    return false;
}

static void __cdecl levels_read_local_mod(const char *name, const unsigned char *data, unsigned int size, int campaign)
{
    unsigned int length = 0;
    const unsigned char *chunk = map_mod_blf(data, size, campaign != 0, &length);
    if (!chunk || length < (campaign ? sizeof(s_blf_chunk_campaign) : offsetof(s_blf_chunk_scenario, insertion_points)))
        return cache_file_mod_log(name, "invalid or truncated Xbox 360 BLF");
    const unsigned long id = map_mod_be32(chunk + 12);
    if (id == 0xffffffffu || id == 0x10231971)
        return cache_file_mod_log(name, "reserved ID");

    if (campaign)
    {
        internal_critical_section_enter(k_crit_section_levels);
        const bool duplicate = levels_mod_campaign_exists(id);
        if (!duplicate)
            levels_add_campaign_from_configuration_file((const s_blf_chunk_campaign *)chunk, true, "", false);
        const bool added = levels_mod_campaign_exists(id);
        levels_critical_section_leave(k_crit_section_levels);
        return cache_file_mod_log(name, duplicate ? "duplicate campaign ID" :
            (added ? "registered campaign" : "campaign catalog full"));
    }

    const s_blf_chunk_scenario *source = (const s_blf_chunk_scenario *)chunk;
    const unsigned int kind = map_mod_be32(chunk + 16) & 0x70;
    if (kind != 0x20 && kind != 0x40)
        return cache_file_mod_log(name, "expected a campaign or multiplayer level");
    if (kind == 0x20)
    {
        if (length < sizeof(*source))
            return cache_file_mod_log(name, "missing campaign insertion data");
        for (unsigned int i = 0; i < 4; ++i)
            if (chunk[offsetof(s_blf_chunk_scenario, insertion_points) + i * sizeof(s_scenario_insertion_point)] > 1)
                return cache_file_mod_log(name, "invalid campaign insertion flag");
    }
    if (!map_mod_stem_valid(source->scenario_file) || !map_mod_stem_valid(source->image_file_base, true))
        return cache_file_mod_log(name, "invalid map or image filename stem");
    if (!port_mod_map_exists(source->scenario_file))
        return cache_file_mod_log(name, "matching file missing from mods/maps");
    s_level_datum existing;
    internal_critical_section_enter(k_crit_section_levels);
    const bool duplicate = levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, id, &existing) ||
        levels_try_and_get_by_map_id(g_level_globals.campaign_levels, id, &existing);
    if (!duplicate)
        levels_add_level_from_configuration_file(source, true, "", false);
    const bool added = levels_try_and_get_by_map_id(kind == 0x20 ? g_level_globals.campaign_levels :
        g_level_globals.multiplayer_levels, id, &existing);
    levels_critical_section_leave(k_crit_section_levels);
    c_static_string<256> result;
    result.print("%s (ID %u, %s)", duplicate ? "duplicate map ID" : (added ? "registered" : "catalog full"),
        id, source->scenario_file);
    cache_file_mod_log(name, result.get_string());
}

extern "C" void __cdecl levels_enumerate_local_mods()
{
    if (port_config_modded_maps())
        port_mod_enumerate_info(levels_read_local_mod);
}
#endif
