#ifndef MAIN_GAME_PREFERENCES_H
#define MAIN_GAME_PREFERENCES_H

#include "interface/gui_network_session_advertisement_types.h"
#include "game/game_types.h"

// Functions defined in tu/blamlibxbox/game_preferences.cpp.

long global_preferences_get_betrayal_count();
void global_preferences_flush(void);
bool can_save_settings(e_game_engine_type game_engine_type);
void global_preferences_init(void);

class c_gui_pregame_setup_manager;
struct s_global_preferences_internals_type;

extern "C" {
extern char g_global_preferences_storage[];
}

void global_preferences_update(void);
long global_preferences_get_ejection_count(void);
void global_preferences_set_betrayal_count(long betrayal_count);
void global_preferences_set_eviction_count(long eviction_count);
extern "C" void global_preferences_update_last_game_setup(const struct s_gui_single_game_setup_storage *setup);
extern "C" void gui_pregame_setup_manager_restore_from_last(c_gui_pregame_setup_manager *manager, int lobby);
extern "C" int global_preferences_get_subtitle_setting(void);
extern "C" int global_preferences_get_display_brightness(void);
extern "C" unsigned char shell_mount_utility_drive(unsigned char format);
extern "C" void shell_initialize_utility_drive(void);
extern "C" void global_preferences_set_last_font_language(long language);
extern "C" int global_preferences_get_last_font_language(void);
extern "C" void global_preferences_set_last_main_menu_item(long item);
extern "C" void global_preferences_write(void);
void global_preferences_set_xbox_live_private_privacy_setting(e_gui_network_session_advertisement_mode privacy_setting);

#include "main/game_preferences_types.h"
#endif // MAIN_GAME_PREFERENCES_H
