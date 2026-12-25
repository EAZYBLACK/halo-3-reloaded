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
          enumeration_file_data(),
          enumeration_complete(0),
          enumerate_info_files(1),
          enumerate_dlc_files(1),
          enabled(0),
          pad703(0)
    {
    }
    s_data_array *campaigns;
    s_data_array *campaign_levels;
    s_data_array *campaign_insertions;
    s_data_array *multiplayer_levels;
    s_level_datum main_menu;
    long enumeration_task;
    s_find_file_data enumeration_file_data;
    c_synchronized_long enumeration_complete;
    unsigned char enumerate_info_files;
    unsigned char enumerate_dlc_files;
    unsigned char enabled;
    unsigned char pad703;
};

typedef char s_levels_main_menu_offset[(sizeof(void *) != 4 || ((offsetof(s_level_globals, main_menu) == 0x10))) ? 1 : -1];
typedef char s_levels_default_map_flags_offset[(offsetof(s_level_datum, flags) == 2) ? 1 : -1];
typedef char s_levels_default_map_id_offset[(offsetof(s_level_datum, map_id) == 4) ? 1 : -1];
typedef char s_levels_task_id_offset[(sizeof(void *) != 4 || ((offsetof(s_level_globals, enumeration_task) == 0x370))) ? 1 : -1];
typedef char s_levels_enumeration_file_data_offset[(sizeof(void *) != 4 || ((offsetof(s_level_globals, enumeration_file_data) == 0x374))) ? 1 : -1];
typedef char s_levels_completion_offset[(sizeof(void *) != 4 || ((offsetof(s_level_globals, enumeration_complete) == 0x6fc))) ? 1 : -1];
typedef char s_levels_info_request_offset[(sizeof(void *) != 4 || ((offsetof(s_level_globals, enumerate_info_files) == 0x700))) ? 1 : -1];

typedef char s_levels_globals_size[(sizeof(void *) != 4 || ((sizeof(s_level_globals) == 0x704))) ? 1 : -1];

extern s_level_globals g_level_globals;

#endif
