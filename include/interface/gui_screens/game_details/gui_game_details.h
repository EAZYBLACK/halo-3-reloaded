#ifndef INTERFACE_GUI_SCREENS_GAME_DETAILS_GUI_GAME_DETAILS_H
#define INTERFACE_GUI_SCREENS_GAME_DETAILS_GUI_GAME_DETAILS_H

#include "cseries/cseries.h"
#include "interface/c_gui_screen_widget.h"
#include "game/player_configuration.h"
#include <stddef.h>
#include "networking/logic/network_search_types.h"
#include "networking/online/online_invite_task.h"

#include "interface/gui_data.h"

class c_gui_game_details_menu_datasource : public c_gui_ordered_data
{
public:
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_string_id_value(long element_handle, long value_name, long *value);
    void show_only_necessary_fields(const s_network_squad_status_data *game_data, e_controller_index controller_index, long selected_player_index);
protected:
    virtual long get_current_item_count_internal();
};

class c_gui_game_details_info_datasource : public c_gui_ordered_data
{
public:
    virtual void get_column_names(long *const column_names, long *column_count);
    virtual bool get_string_id_value(long element_handle, long value_name, long *value);
    void show_only_necessary_fields(const s_network_squad_status_data *game_data, e_controller_index controller, long player_index);
protected:
    virtual long get_current_item_count_internal();
};

typedef char gui_game_details_menu_datasource_size[(sizeof(c_gui_game_details_menu_datasource) == sizeof(c_gui_ordered_data)) ? 1 : -1];
typedef char gui_game_details_info_datasource_size[(sizeof(c_gui_game_details_info_datasource) == sizeof(c_gui_ordered_data)) ? 1 : -1];

class c_gui_game_details : public c_gui_screen_widget {
protected:
  virtual e_render_data_size get_render_data_size();
public:
  __forceinline c_gui_game_details(long name) :
    c_gui_screen_widget(name),
    m_game_data()
  {
    csmemset(&m_game_data, 0, sizeof(m_game_data));
  }
  virtual bool try_and_get_render_data_emblem_info(c_gui_widget *bitmap_widget, s_emblem_info *emblem_info);
  virtual void initialize();
  virtual void update_render_state(unsigned long current_milliseconds);
  virtual void initialize_datasource();
  virtual c_gui_list_widget *create_list_widget(const s_list_widget_block *definition);
  virtual bool handle_controller_input_message(const c_controller_input_message *message);
  virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);

  long m_selected_player_index;
  s_network_squad_status_data m_game_data;
  s_player_configuration m_player_configuration_storage[16];
  c_invite_task m_invite_task;
};

typedef char game_details_selected_player_offset[(sizeof(void *) != 4 || (offsetof(c_gui_game_details, m_selected_player_index) == 0x1a88)) ? 1 : -1];
typedef char game_details_status_offset[(sizeof(void *) != 4 || (offsetof(c_gui_game_details, m_game_data) == 0x1a90)) ? 1 : -1];
typedef char game_details_configurations_offset[(sizeof(void *) != 4 || (offsetof(c_gui_game_details, m_player_configuration_storage) == 0x2e58)) ? 1 : -1];

typedef char game_details_invite_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_game_details, m_invite_task) == 0x3f58))) ? 1 : -1];
typedef char game_details_screen_size[(sizeof(void *) != 4 || sizeof(c_gui_game_details) == 0x4170) ? 1 : -1];

// Functions defined in tu/interfacelibxbox/gui_game_details.cpp.

extern "C" bool parse_xml_lobby_delaying_player(void *self, wchar_t *buffer, long buffer_length);

class c_gui_screen_widget;

extern "C" bool parse_player_name(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_party_joinable(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
bool parse_party_player_count(void *screen, wchar_t *buffer, long buffer_length);
bool parse_party_player_max(void *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_party_leader(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_mode(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_status(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_level(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_difficulty(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_film(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_playlist(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_time_remaining(void *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_score_to_win(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_leading_score(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_game(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_game_variant(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_map(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_map_variant(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);
extern "C" bool parse_teams(c_gui_screen_widget *screen, wchar_t *buffer, long buffer_length);

extern "C" {
extern const wchar_t k_game_details_tag_selected_player_name[];
extern const wchar_t k_game_details_tag_squad_join_status[];
extern const wchar_t k_game_details_tag_party_player_count[];
extern const wchar_t k_game_details_tag_party_player_max[];
extern const wchar_t k_game_details_tag_first_player_name[];
extern const wchar_t k_game_details_tag_game_mode_name[];
extern const wchar_t k_game_details_tag_game_status_text[];
extern const wchar_t k_game_details_tag_map_name_alias[];
extern const wchar_t k_magic_string_difficulty[];
extern const wchar_t k_game_details_tag_variant_name[];
extern const wchar_t k_game_details_tag_description_text[];
extern const wchar_t k_game_details_tag_time_remaining[];
extern const wchar_t k_game_details_tag_first_detail_number[];
extern const wchar_t k_game_details_tag_second_detail_number[];
extern const wchar_t k_game_details_tag_campaign_name[];
extern const wchar_t k_game_details_tag_campaign_detail_text[];
extern const wchar_t k_magic_string_map_name[];
extern const wchar_t k_game_details_tag_variant_short_name[];
extern const wchar_t k_game_details_tag_team_count[];
}

#endif // INTERFACE_GUI_SCREENS_GAME_DETAILS_GUI_GAME_DETAILS_H
