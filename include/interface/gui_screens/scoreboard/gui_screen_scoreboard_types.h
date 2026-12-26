#ifndef INTERFACE_GUI_SCREEN_SCOREBOARD_TYPES_H
#define INTERFACE_GUI_SCREEN_SCOREBOARD_TYPES_H

#include "cseries/cseries.h"
#include "game/player_types.h"
#include "interface/gui_data.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/gui_render_data_size_types.h"
#include "tag_files/string_ids.h"

#pragma pack(push, 4)
class c_font_cache_base;
class c_gui_screen_scoreboard;
class c_gui_screen_scoreboard : public c_gui_screen_widget
{
public:
 __forceinline c_gui_screen_scoreboard(long name) : c_gui_screen_widget(name), m_current_scoreboard_mode(_scoreboard_mode_none)
 {
  m_is_interactive = false;
  m_render_in_screenshot = true;
 }
 virtual ~c_gui_screen_scoreboard() {}
 virtual void update(unsigned long current_milliseconds);
 virtual void initialize_datasource();
 virtual void post_initialize();
 virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
 virtual bool handle_controller_input_message(const c_controller_input_message *message);
 virtual void update_render_state(unsigned long current_milliseconds);
 enum e_scoreboard_mode {
  _scoreboard_mode_none = 0,
  _scoreboard_mode_game,
  _scoreboard_mode_game_film,
  _scoreboard_mode_session,
  _scoreboard_mode_session_film,
 };
 static c_gui_screen_scoreboard *get_scoreboard_screen(e_controller_index controller_index);
 static void hide_scoreboard(e_controller_index controller_index);
 static bool is_scoreboard_displayed(e_controller_index controller_index);
 static void show_scoreboard(e_controller_index controller_index, bool is_interactive);
 static float get_scoreboard_alpha(e_controller_index controller_index)
 {
  float alpha = m_scoreboard_alpha[controller_index];
  if (!(alpha > m_any_controller_scoreboard_alpha))
   alpha = m_any_controller_scoreboard_alpha;
  return alpha;
 }
 static float m_scoreboard_alpha[k_number_of_controllers];
 static float m_any_controller_scoreboard_alpha;
private:
 void set_scoreboard_mode(e_scoreboard_mode scoreboard_mode);
 void update_score_message();
 void update_player_list();
 void update_button_key();
 void translate_widget_recursive(c_gui_widget *gui_widget, long x, long y);
 bool select_player_in_scoreboard(e_controller_index controller_index, const s_player_identifier *target_player_identifier);
public:
 long m_current_scoreboard_mode;
 bool m_is_interactive;
 __forceinline bool screen_transitioning_out() { return transitioning_out(); }
 __forceinline bool get_is_interactive() { return m_is_interactive && !screen_transitioning_out(); }
protected:
 virtual e_render_data_size get_render_data_size() { return k_render_data_size_large; }
public:
 // PC port: draws the Bungie.net mark on a person's row (update_player_list)
 virtual bool try_and_get_render_data_emblem_info(c_gui_widget *widget, s_emblem_info *emblem_info);
};
#pragma pack(pop)
class c_gui_scoreboard_data : public c_gui_ordered_data {
public:
 enum e_player_row_type
 {
  _player_row_type_player = 0,
  _player_row_type_team_bar,
 };
 struct s_player_row
 {
  long player_row_type;
  long game_player_index;
  long session_player_index;
  s_player_appearance appearance;
  c_static_wchar_string<48> name;
  c_static_wchar_string<48> service_tag;
  long base_color_index;
  long team_index;
  bool show_team;
  long local_controller_index;
  long voice_state;
  long connectivity_rating;
  c_static_wchar_string<48> place;
  c_static_wchar_string<48> score;
  c_static_wchar_string<48> round_score;
  bool is_dead;
  bool left_game;
 };
 enum e_voice_talking_state
 {
  _voice_state_none = 0,
  _voice_state_has_voice,
  _voice_state_talking,
  _voice_state_away_in_private_chat,
  _voice_state_muted
 };
 c_gui_scoreboard_data(e_controller_index driving_controller) : m_current_scoreboard_mode(c_gui_screen_scoreboard::_scoreboard_mode_none), m_player_count(0), m_driving_controller(driving_controller) {}
 void update_for_scoreboard_mode(bool use_session, bool include_score);
 e_voice_talking_state get_voice_for_player(long session_player_index);
 bool add_player_internal(long player_row_type, long game_player_index, long session_player_index, const s_player_appearance *appearance,
  const wchar_t *name, const wchar_t *service_tag, long base_color_index, long team_index, bool show_team,
  long local_controller_index, long voice_state, long connectivity_rating, const wchar_t *place, const wchar_t *score,
  const wchar_t *round_score, bool is_dead, bool left_game);
 virtual void update();
 virtual long get_current_item_count_internal();
 virtual void get_column_names(long *const column_names, long *column_count);
 virtual bool get_integer_value(long element_handle, long value_name, long *value);
 virtual bool get_text_value(long element_handle, long value_name, c_static_wchar_string<1024> *value);
 virtual bool get_player_appearance(long element_handle, s_player_appearance *appearance);
 long m_current_scoreboard_mode;
 s_player_row m_players[25];
 long m_player_count;
 e_controller_index m_driving_controller;
 static int scoreboard_sort_proc(const void *a, const void *b);
};

typedef char scoreboard_row_session_index_offset[(offsetof(c_gui_scoreboard_data::s_player_row, session_player_index) == 8) ? 1 : -1];
typedef char scoreboard_row_team_index_offset[(offsetof(c_gui_scoreboard_data::s_player_row, team_index) == 0xf0) ? 1 : -1];

#endif
