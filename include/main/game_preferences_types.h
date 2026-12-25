#ifndef MAIN_GAME_PREFERENCES_TYPES_H
#define MAIN_GAME_PREFERENCES_TYPES_H

#include "main/game_preferences_game_setup.h"
#include "interface/gui_screen_pregame_lobby_mapeditor_types.h"

#include <stddef.h>
#include "tag_files/file_last_modification_date.h"
#include "networking/logic/storage/network_http_request_hash.h"
#include "main/game_preferences.h"
#include "networking/session/network_session_parameters.h"
#include "multithreading/synchronized_value.h"

struct s_game_preferences_snapshot
{
    int type;
    union { char data[64064]; int words[16016]; s_game_preferences_color color; };
};
struct s_global_preferences_data
{
    __forceinline s_global_preferences_data() : last_game_setup(s_gui_game_setup_storage::_file_image) {}

    long version;
    long last_language;
    long last_font_language;
    s_file_last_modification_date fonts_modification_date;
    long build_number;
    long betrayal_count;
    long eviction_count;
    long last_main_menu_item;
    s_gui_game_setup_storage last_game_setup;
    e_gui_network_session_advertisement_mode last_xbox_live_private_privacy_setting;
    long display_brightness;
    long subtitle_setting;
    long saved_game_unique_name_numeral_seed[14];
};
struct s_global_preferences
{
    s_global_preferences();

    s_network_http_request_hash signature;
    s_global_preferences_data data;
    char file_alignment[0x2d000 - 0x2c1a8];
};
struct s_global_preferences_internals_type
{
    bool initialized;
    bool dirty;
    void *file;
    s_global_preferences current;
    s_global_preferences writing;
    long task;
    c_synchronized_long ready_to_write;
    bool need_utility_drive_flush;
};
typedef char preferences_build_number_offset[(offsetof(s_global_preferences_data, build_number) == 0x14) ? 1 : -1];
typedef char preferences_data_size[(sizeof(s_global_preferences_data) == 0x2c190) ? 1 : -1];
typedef char preferences_file_data_offset[(offsetof(s_global_preferences, data) == 0x18) ? 1 : -1];
typedef char preferences_file_size[(sizeof(s_global_preferences) == 0x2d000) ? 1 : -1];
typedef char preferences_primary_offset[(sizeof(void *) != 4 || ((offsetof(s_global_preferences_internals_type, current) == 8))) ? 1 : -1];
typedef char preferences_shadow_offset[(sizeof(void *) != 4 || ((offsetof(s_global_preferences_internals_type, writing) == 0x2d008))) ? 1 : -1];
typedef char preferences_globals_size[(sizeof(void *) != 4 || ((sizeof(s_global_preferences_internals_type) == 0x5a018))) ? 1 : -1];
typedef char s_global_preferences_sync_offset[(sizeof(void *) != 4 || ((offsetof(s_global_preferences_internals_type, ready_to_write) == 0x5a00c))) ? 1 : -1];


static __forceinline const s_game_preferences_mode_settings *game_preferences_get_mode_settings()
{
    return &global_preferences_get_game_setup_storage()->serialized_settings;
}

// Per-thread preferences published by c_global_preferences_scope_lock.
extern __declspec(thread) s_global_preferences_internals_type *thread_global_preferences;

#endif // MAIN_GAME_PREFERENCES_TYPES_H
