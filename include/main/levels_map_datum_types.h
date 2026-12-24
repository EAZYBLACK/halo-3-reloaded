#ifndef MAIN_LEVELS_MAP_DATUM_TYPES_H
#define MAIN_LEVELS_MAP_DATUM_TYPES_H

#include "memory/data_types.h"
#include <stddef.h>

struct levels_map_datum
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
    unsigned char mp_minimum_desired_players;
    unsigned char mp_maximum_desired_players;
    signed char maximum_teams[11];
    // TU2 (guessed name; was padding): set by levels_add_level_from_configuration_file for maps on the disc (not downloadable); such maps
    // can be redirected to a map pack package by the network configuration's map table
    bool try_to_use_fake_o_dlc_path;
};

typedef char levels_map_datum_size[(sizeof(levels_map_datum) == 0x360) ? 1 : -1];
typedef char levels_map_datum_description_offset[(offsetof(levels_map_datum, description) == 0x48) ? 1 : -1];
typedef char levels_map_datum_scenario_file_offset[(offsetof(levels_map_datum, scenario_file) == 0x148) ? 1 : -1];

typedef char levels_map_maximum_teams_offset[(offsetof(levels_map_datum, maximum_teams) == 0x352) ? 1 : -1];
typedef char levels_map_try_to_use_fake_o_dlc_path_offset[(offsetof(levels_map_datum, try_to_use_fake_o_dlc_path) == 0x35d) ? 1 : -1];

#endif // MAIN_LEVELS_MAP_DATUM_TYPES_H
