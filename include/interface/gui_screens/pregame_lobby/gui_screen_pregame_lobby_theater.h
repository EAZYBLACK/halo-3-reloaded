#ifndef INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_LOBBY_THEATER_H
#define INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_LOBBY_THEATER_H

#include "interface/gui_game_mode_types.h"
#include "interface/gui_screens/pregame_lobby/gui_screen_pregame_lobby.h"
#include "tag_files/string_ids.h"

// Functions defined in tu/interfacelibxbox/gui_screen_pregame_lobby_theater.cpp.

class c_gui_screen_pregame_lobby_theater : public c_gui_screen_pregame_lobby
{
public:
    __forceinline c_gui_screen_pregame_lobby_theater(long name)
        : c_gui_screen_pregame_lobby(name), m_recent_film_set(false) {}

    virtual void initialize();
    virtual void initialize_datasource();
    virtual void update(unsigned long current_milliseconds);
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name,
        c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool advanced_options_enabled() { return false; }
    virtual long get_lobby_header();
    virtual long get_lobby_title();
    virtual long get_start_button_name();
    virtual long get_options_button_name(bool is_leader);
    virtual long get_gui_game_mode() { return _gui_game_setup_mode_theater; }

protected:
    virtual bool team_switching_allowed() { return false; }

private:
    bool m_recent_film_set;
};

typedef char pregame_lobby_theater_size[(sizeof(void *) != 4 || sizeof(c_gui_screen_pregame_lobby_theater) == 0x1a98) ? 1 : -1];

extern "C" bool parse_xml_lobby_theater_film(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_lobby_theater_game(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_lobby_theater_film_length(void *context, wchar_t *buffer, long buffer_length);

extern "C" const wchar_t k_theater_film_name_tag[];
extern "C" const wchar_t k_theater_map_name_tag[];
extern "C" const wchar_t k_theater_film_map_title_tag[];
extern "C" const wchar_t k_theater_film_duration_tag[];
#endif // INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_LOBBY_THEATER_H
