#ifndef INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_LOBBY_H
#define INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_LOBBY_H

#include "cseries/cseries.h"
#include "interface/c_gui_screen_widget.h"
#include "game/game_types.h"
#include <stddef.h>
#include "tag_files/string_ids.h"

class c_game_variant;
class c_gui_roster_list_widget;

// Shared lobby storage from the owning unit. March's method inventory attests
// this base, which holds the countdown and widget visibility state.
class __declspec(novtable) c_gui_screen_pregame_lobby : public c_gui_screen_widget {
public:
    __forceinline c_gui_screen_pregame_lobby(long name) : c_gui_screen_widget(name), m_last_countdown_value(NONE),
        m_is_fading(false), m_advanced_options_visible(false), m_change_teams_visible(false), m_postgame_stats_visible(false) {}
    virtual bool handle_controller_input_message(const c_controller_input_message *message);
    virtual void initialize();
    virtual void post_initialize();
    virtual void dispose();
    virtual void update(unsigned long current_milliseconds);
    virtual void initialize_datasource();
#if !defined(_XBOX) || defined(__clang__)
    virtual bool get_string_by_string_id(long id, c_static_wchar_string<1024> *text);
#endif
    virtual e_gui_location get_gui_location() const { return _gui_location_pregame_lobby; }
    virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
    virtual bool handle_dialog_result(const c_dialog_result_message *dialog_result_message);
    virtual void submenu_invoked(c_gui_list_widget *submenu_widget);
    virtual c_gui_bitmap_widget *create_bitmap_widget(const s_runtime_bitmap_widget_definition *definition);
    virtual c_gui_list_widget *create_list_widget(const s_list_widget_block *definition);
protected:
    virtual e_render_data_size get_render_data_size();
    virtual bool team_switching_allowed();
public:
    virtual bool advanced_options_enabled() { return true; }
    // TU2 (12070): new virtual (vtable slot 0xd0); the campaign lobby overrides it (0x4dd330).
    virtual void update_status();
    virtual long get_lobby_header() = 0;
    virtual long get_lobby_title() = 0;
    virtual long get_start_button_name() = 0;
    virtual long get_options_button_name(bool is_leader) = 0;
    virtual long get_gui_game_mode() = 0;
    virtual void start_fade_during_countdown();
    virtual void stop_fade_during_countdown();
protected:
    const c_game_variant *get_current_variant();
    e_map_id get_current_map_id();
    void load_game_variant_editing_screen(e_controller_index controller_index);
private:
    bool handle_back_out(e_controller_index controller_index);
    void update_widget_visiblility();
public:
    static long get_start_status_text(bool is_leader);
private:
    long m_last_countdown_value;
    bool m_is_fading;
    bool m_advanced_options_visible;
    bool m_change_teams_visible;
    bool m_postgame_stats_visible;
};

typedef char pregame_lobby_base_size[(sizeof(void *) != 4 || sizeof(c_gui_screen_pregame_lobby) == 0x1a90) ? 1 : -1];

// Functions defined in tu/interfacelibxbox/gui_screen_pregame_lobby.cpp.

class c_gui_screen_widget;
class c_gui_widget;

extern "C" void gui_screen_pregame_lobby_update_precaching(c_gui_widget *widget, long current_milliseconds);
extern "C" const c_game_variant *gui_pregame_lobby_get_current_variant();
extern "C" bool parse_xml_lobby_header(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_lobby_title(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_lobby_network(void *context, wchar_t *buffer, long buffer_length);
bool parse_xml_lobby_party_leader(void *context, wchar_t *buffer, long buffer_length);
bool parse_xml_lobby_start_button_name(void *context, wchar_t *buffer, long buffer_length);
bool parse_xml_lobby_current_players(void *context, wchar_t *buffer, long buffer_length);
bool parse_xml_lobby_max_players(void *context, wchar_t *buffer, long buffer_length);
bool parse_xml_lobby_countdown_remaining(void *context, wchar_t *buffer, long buffer_length);
extern "C" bool parse_xml_lobby_percent_loaded(void *context, wchar_t *buffer, long buffer_length);

#endif // INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_PREGAME_LOBBY_H
