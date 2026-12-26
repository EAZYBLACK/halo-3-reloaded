#ifndef MAIN_LEVELS_MAP_DATUM_TYPES_H
#define MAIN_LEVELS_MAP_DATUM_TYPES_H

#include "memory/data_types.h"
#include <stddef.h>

// bits of s_level_datum::flags
enum e_level_flags
{
    _level_from_dlc_bit = 0,
    _level_unlockable_bit,
    _level_visible_in_ui,
    _level_allows_saved_films,
    _level_is_main_menu_bit,
    _level_is_campaign_bit,
    _level_is_multiplayer_bit,
    _level_in_dlc_directory_bit,
    _level_in_test_directory_bit,
    _level_in_temp_directory_bit
};

struct s_level_datum
{
    short identifier;
    unsigned short flags;
    long map_id;
    // levels.cpp copies 32 name characters and 128 description characters.
    wchar_t name[32];
    wchar_t description[128];
    char scenario_file[256];
    char image_file_base[256];
    unsigned long presence_context_id;
    unsigned long sort_order;
    unsigned char minimum_desired_players;
    unsigned char maximum_desired_players;
    signed char maximum_teams[11];
    // TU2 (was padding): set by levels_add_level_from_configuration_file for maps on the disc (not downloadable); such maps
    // can be redirected to a map pack package by the network configuration's map table
    bool try_to_use_fake_o_dlc_path;
};

typedef char levels_map_datum_size[(sizeof(s_level_datum) == 0x360) ? 1 : -1];
typedef char levels_map_datum_description_offset[(offsetof(s_level_datum, description) == 0x48) ? 1 : -1];
typedef char levels_map_datum_scenario_file_offset[(offsetof(s_level_datum, scenario_file) == 0x148) ? 1 : -1];

typedef char levels_map_maximum_teams_offset[(offsetof(s_level_datum, maximum_teams) == 0x352) ? 1 : -1];
typedef char levels_map_try_to_use_fake_o_dlc_path_offset[(offsetof(s_level_datum, try_to_use_fake_o_dlc_path) == 0x35d) ? 1 : -1];

#endif // MAIN_LEVELS_MAP_DATUM_TYPES_H
