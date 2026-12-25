#include "interface/user_interface_matchmaking_progress.h"
#ifndef INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_POSTGAME_LOBBY_H
#define INTERFACE_GUI_SCREENS_PREGAME_LOBBY_GUI_SCREEN_POSTGAME_LOBBY_H

#include "cseries/cseries.h"
#include "interface/c_gui_screen_widget.h"
#include "networking/session/network_session_parameter_matchmaking_types.h"
#include "interface/user_interface_matchmaking.h"
#include "networking/logic/network_session_interface.h"
#include "networking/logic/storage/network_http_blf_simple_downloader.h"
#include "networking/logic/storage/dynamic_matchmaking_hopper_statistics_types.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_progress.h"
#include "tag_files/string_ids.h"

struct s_hopper_information;


class c_gui_screen_postgame_lobby : public c_gui_screen_widget {
public:
 __forceinline c_gui_screen_postgame_lobby(long name) :
  c_gui_screen_widget(name),
  m_downloader(),
  m_last_countdown_value(NONE),
  m_maximum_seen_countdown_timer(1),
  m_last_seen_party_up_mask(0)
 {
 }
 virtual void initialize();
 virtual void post_initialize();
 virtual c_gui_list_widget *create_list_widget(const s_list_widget_block *definition);
 virtual void update(unsigned long current_milliseconds);
 virtual e_gui_location get_gui_location() const { return _gui_location_postgame_lobby; }
 virtual void initialize_datasource();
 virtual bool handle_controller_input_message(const c_controller_input_message *message);
 virtual bool handle_dialog_result(const c_dialog_result_message *dialog_result_message);
 virtual bool handle_list_item_chosen(const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource);
 protected:
 virtual e_render_data_size get_render_data_size();
 public:
 __forceinline const s_matchmaking_single_hopper_statistics *get_hopper_statistics() const
 {
  const s_matchmaking_single_hopper_statistics *statistics = 0;
  if (m_statistics_current_hopper_id != 0xffff && m_statistics_current_hopper_id == network_squad_session_get_hopper())
   statistics = &m_statistics_current_statistics;
  return statistics;
 }
private:
 void update_status(unsigned short current_hopper, s_hopper_information *hopper_information, s_life_cycle_matchmaking_progress *progress);
 void update_timer(unsigned long current_milliseconds, unsigned short current_hopper, s_hopper_information *hopper_information, s_life_cycle_matchmaking_progress *progress);
 public:
 c_http_blf_simple_downloader<s_dynamic_matchmaking_hopper_statistics> m_downloader;
 s_life_cycle_matchmaking_progress m_current_progress;
 long m_last_countdown_value;
 unsigned short m_statistics_current_hopper_id;
 s_matchmaking_single_hopper_statistics m_statistics_current_statistics;
 long m_maximum_seen_countdown_timer;
 long m_last_seen_party_up_mask;
};


#endif
