#ifndef INTERFACE_USER_INTERFACE_CLOCK_H
#define INTERFACE_USER_INTERFACE_CLOCK_H

#include "multithreading/synchronized_value.h"
#include "interface/user_interface_data.h"
#include "interface/user_interface_main_menu_music.h"
#include <stddef.h>

// Global user-interface state, including the datasource registry.
struct s_user_interface_globals {
    // bits of s_user_interface_globals::flags
    enum e_ui_global_flags
    {
        _render_title_safe_bounds_bit = 0,
        _display_element_bounds_bit,
        _bad_download_bit,
        _defer_storage_device_selector_ui_bit
    };

    c_synchronized_long flags;
    c_synchronized_long m_reload_from_persistent_storage_controller_at_next_map_load;
    c_synchronized_long m_current_milliseconds;
    c_synchronized_long last_event_handled_milliseconds;
    c_synchronized_long last_scenario_load_time_milliseconds; // UI clock when the current map was initialized
    long show_game_end_scoreboard_at_game_time; // game time tick until which the scoreboard stays blocked; INT_MAX when inactive
    c_synchronized_long m_selected_campaign_id; // campaign of the map being loaded; -1 when none
    c_synchronized_long m_selected_campaign_map_id; // map being loaded; -1 when none
    c_synchronized_long m_selected_campaign_difficulty; // difficulty of the selected campaign; -1 when none
    c_user_interface_main_menu_music music_manager;
    c_synchronized_long last_fancy_render_time;
    c_gui_tag_datasource global_datasources[32];
    int global_datasources_count;
    long user_interface_shutdown_start_time;
    long active_user_count;
    bool campaign_custom_music_warning_shown;
    __forceinline s_user_interface_globals()
    {
    }
    __forceinline ~s_user_interface_globals() {}
};

typedef char ui_globals_music_offset[(offsetof(s_user_interface_globals, music_manager) == 0x24) ? 1 : -1];
typedef char ui_globals_global_datasources_offset[(offsetof(s_user_interface_globals, global_datasources) == 0x40) ? 1 : -1];
typedef char ui_globals_global_datasources_count_offset[(sizeof(void *) != 4 || offsetof(s_user_interface_globals, global_datasources_count) == 0x2240) ? 1 : -1];
typedef char ui_globals_size[(sizeof(void *) != 4 || sizeof(s_user_interface_globals) == 0x2250) ? 1 : -1];

extern s_user_interface_globals g_user_interface_globals;

#endif // INTERFACE_USER_INTERFACE_CLOCK_H
