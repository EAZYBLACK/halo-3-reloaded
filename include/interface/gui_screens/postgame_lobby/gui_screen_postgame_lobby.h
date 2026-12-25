#ifndef INTERFACE_GUI_SCREENS_POSTGAME_LOBBY_GUI_SCREEN_POSTGAME_LOBBY_H
#define INTERFACE_GUI_SCREENS_POSTGAME_LOBBY_GUI_SCREEN_POSTGAME_LOBBY_H

// Functions defined in tu/interfacelibxbox/gui_screen_postgame_lobby.cpp.

struct s_life_cycle_matchmaking_progress;

extern "C" bool parse_xml_player_count(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool gui_screen_postgame_lobby_get_local_party_voted_to_party_up(s_life_cycle_matchmaking_progress *progress);

#endif // INTERFACE_GUI_SCREENS_POSTGAME_LOBBY_GUI_SCREEN_POSTGAME_LOBBY_H
