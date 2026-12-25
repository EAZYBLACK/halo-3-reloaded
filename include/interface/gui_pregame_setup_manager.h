#ifndef INTERFACE_GUI_PREGAME_SETUP_MANAGER_H
#define INTERFACE_GUI_PREGAME_SETUP_MANAGER_H

// Functions defined in tu/interfacelibxbox/gui_pregame_setup_manager.cpp that other units call.

struct s_gui_game_setup_storage;
class c_gui_pregame_setup_manager;

extern c_gui_pregame_setup_manager g_gui_pregame_setup_manager;

void global_preferences_set_last_game_setup(const s_gui_game_setup_storage *last_game_setup);
extern "C" bool parse_xml_lobby_theater_map(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool user_interface_networking_enter_pregame_location(long lobby);

#endif // INTERFACE_GUI_PREGAME_SETUP_MANAGER_H
