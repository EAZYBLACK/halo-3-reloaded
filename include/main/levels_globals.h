#ifndef MAIN_LEVELS_GLOBALS_H
#define MAIN_LEVELS_GLOBALS_H

#include "memory/data_types.h"
#include "multithreading/synchronized_value.h"
#include "main/levels_map_datum_types.h"
#include "tag_files/file_enumeration_types.h"

struct s_level_globals
{
    s_level_globals()
        : main_menu(),
          enumeration_task(-1),
          find_files_data(),
          finished(0),
          need_to_enumerate_dvd(1),
          need_to_enumerate_dlc(1),
          initialized(0),
          pad703(0)
    {
    }
    s_data_array *campaigns;
    s_data_array *campaign_levels;
    s_data_array *campaign_insertions;
    s_data_array *multiplayer_levels;
    s_level_datum main_menu;
    long enumeration_task;
    s_find_file_data find_files_data;
    c_synchronized_long finished;
    unsigned char need_to_enumerate_dvd;
    unsigned char need_to_enumerate_dlc;
    unsigned char initialized;
    unsigned char pad703;
};

typedef char s_levels_main_menu_offset[(sizeof(void *) != 4 || ((offsetof(s_level_globals, main_menu) == 0x10))) ? 1 : -1];
typedef char s_levels_default_map_flags_offset[(offsetof(s_level_datum, flags) == 2) ? 1 : -1];
typedef char s_levels_default_map_id_offset[(offsetof(s_level_datum, map_id) == 4) ? 1 : -1];
typedef char s_levels_task_id_offset[(sizeof(void *) != 4 || ((offsetof(s_level_globals, enumeration_task) == 0x370))) ? 1 : -1];
typedef char s_levels_find_files_data_offset[(sizeof(void *) != 4 || ((offsetof(s_level_globals, find_files_data) == 0x374))) ? 1 : -1];
typedef char s_levels_completion_offset[(sizeof(void *) != 4 || ((offsetof(s_level_globals, finished) == 0x6fc))) ? 1 : -1];
typedef char s_levels_info_request_offset[(sizeof(void *) != 4 || ((offsetof(s_level_globals, need_to_enumerate_dvd) == 0x700))) ? 1 : -1];

typedef char s_levels_globals_size[(sizeof(void *) != 4 || ((sizeof(s_level_globals) == 0x704))) ? 1 : -1];

extern s_level_globals g_level_globals;

#endif
