// interfacelibxbox/gui_screen_postgame_lobby.obj: from the records 0x4cb9a0 0x4cbb18 0x4cbbd8 0x4cbe70 0x4cbf70 0x4cbff0 0x4cc260 0x4cc310 0x4cc598 0x4cc6e0 0x4cc770 0x4cc818 0x4cc880
// @flags /TP /O2 /Oc
#include "interface/gui_render_data_size_types.h"
#include "interface/user_interface_controller_globals.h"
#include "interface/user_interface_matchmaking_progress.h"
#include "cseries/cseries_unicode.h"
#include <stddef.h>
#include "interface/hopper_information_types.h"
#include "interface/gui_screens/pregame_lobby/gui_screen_postgame_lobby.h"
#include "interface/user_interface_squad_session.h"
#include "interface/user_interface_controller.h"
#include "interface/user_interface_sound.h"
#include "game/player_types.h"
#include "shell/shell.h"
#include "interface/gui_widget_types.h"
#include "interface/gui_widget.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/gui_data.h"
#include "memory/static_arrays.h"
#include "interface/user_interface_messages.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard.h"
#include "interface/user_interface_memory.h"
#include "interface/user_interface_session.h"
#include "networking/logic/network_session_interface.h"
#include "text/unicode.h"
#include "interface/user_interface_matchmaking.h"
#include "interface/user_interface_networking.h"
#include "networking/logic/network_life_cycle.h"
#include "networking/online/online_xenon.h"
#include "networking/session/network_session.h"
#include "networking/session/network_session_membership.h"
#include "saved_games/content_catalogue.h"
#include "interface/game_tag_parser.h"
#include "interface/c_gui_list_item_widget.h"
#include "interface/c_gui_list_widget.h"
#include "interface/list_widget_definition.h"
#include "interface/gui_roster_list_externs.h"
#include "interface/gui_roster_data.h"
#include "networking/session/network_session_parameter_matchmaking_types.h"
#include "interface/ui_allocation_marker_types.h"
#include "interface/user_interface_allocation.h"
#include "interface/gui_screens/postgame_lobby/gui_screen_postgame_lobby.h"
#include "networking/online/online_guide_xenon.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_progress.h"
#include "math/integer_math_templates.h"
#include "tag_files/string_ids.h"
#include "interface/gui_location_manager.h"
#include "game/game_variant.h"
#include <new>
#include "interface/gui_roster_list_externs.h"
#include "interface/c_gui_text_widget.h"
#include "interface/gui_screens/player_select/player_select_screen_message.h"
typedef char postgame_roster_party_indicators_offset[
    (sizeof(void *) != 4 || ((offsetof(c_gui_roster_list_widget, m_show_party_bar_internal) == 0x143))) ? 1 : -1];

class c_message;

static bool parse_xml_hopper_name(void *context, wchar_t *buffer, long buffer_length);
static bool parse_xml_hopper_population(void *context, wchar_t *buffer, long buffer_length);
static bool parse_xml_party_leader(void *context, wchar_t *buffer, long buffer_length);
enum e_user_interface_sound_effect;
// @address 0x4e3b88 ?initialize@c_gui_screen_postgame_lobby@@UAAXXZ
// @address 0x4e3d00 ?post_initialize@c_gui_screen_postgame_lobby@@UAAXXZ
// @address 0x4e40c8 gui_screen_postgame_lobby_get_local_party_voted_to_party_up
// @address 0x4e4148 ?update_timer@c_gui_screen_postgame_lobby@@AAAXKGPAUs_hopper_information@@PAUs_life_cycle_matchmaking_progress@@@Z
// @address 0x4e43b8 ?handle_dialog_result@c_gui_screen_postgame_lobby@@UAA_NPBVc_dialog_result_message@@@Z
// @address 0x4e46f0 ?handle_list_item_chosen@c_gui_screen_postgame_lobby@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
// @address 0x4e4838 ?parse_xml_hopper_name@@YA_NPAXPA_WJ@Z
// @address 0x4e48c8 ?parse_xml_hopper_population@@YA_NPAXPA_WJ@Z
// @address 0x4e49d8 parse_xml_player_count

static __forceinline wchar_t *gui_screen_postgame_lobby_ustrncpy(wchar_t *dest,const wchar_t *source,long count) {
 for(long index=0;index<=count;index++) { if(!(dest[index]=*source)) break; ++source; }
 return dest;
}


// @address 0x7e3e7c g_lobby_location_manager
class c_gui_screen_postgame_lobby;



class c_controller_input_message;
class c_gui_list_item_widget;



class c_deletable;


void c_gui_screen_postgame_lobby::initialize()
{
 c_gui_screen_widget::initialize();
 add_game_tag_parser(new(0, 0, _ui_allocation_marker_dummy) c_magic_string_game_tag_parser(L"<hopper-name", this, parse_xml_hopper_name));
 add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
         c_magic_string_game_tag_parser(L"<hopper-population", this, parse_xml_hopper_population));
 add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
         c_magic_string_game_tag_parser(L"<party-leader", this, parse_xml_party_leader));
 add_game_tag_parser(new (0, 0, _ui_allocation_marker_dummy)
         c_magic_string_game_tag_parser(L"<current-players", this, parse_xml_player_count));
}

// 0x4cbb18 ?post_initialize@c_gui_screen_postgame_lobby@@UAAXXZ
void c_gui_screen_postgame_lobby::post_initialize()
{
 c_gui_screen_widget::post_initialize();
 g_lobby_location_manager.set_show_postgame_stats_upon_lobby_entrance(false);
}

// @address 0x4f2878 ?create_list_widget@c_gui_screen_postgame_lobby@@UAAPAVc_gui_list_widget@@PBUs_list_widget_block@@@Z
c_gui_list_widget *c_gui_screen_postgame_lobby::create_list_widget(const s_list_widget_block *definition)
{
    if (definition->override_definition.core.widget_identifier == _string_id_gui__roster) {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_roster_list_widget), 0, 0);
        if (memory)
            return new (memory) c_gui_roster_list_widget(true, false);
    } else {
        void *memory = user_interface_malloc_tracked(sizeof(c_gui_list_widget), 0, 0);
        if (memory)
            return new (memory) c_gui_list_widget;
    }
    return 0;
}

// @address 0x4b0488 ?get_render_data_size@c_gui_screen_postgame_lobby@@MAA?AW4e_render_data_size@@XZ
e_render_data_size c_gui_screen_postgame_lobby::get_render_data_size()
{
    return k_render_data_size_large;
}

// @address 0x4f4778 ?initialize_datasource@c_gui_screen_postgame_lobby@@UAAXXZ
void c_gui_screen_postgame_lobby::initialize_datasource()
{
    c_gui_screen_widget::initialize_datasource();
    void *memory = ::user_interface_malloc_tracked(sizeof(c_gui_squad_roster_data), (char const *)(0), 0);
    c_gui_data *data = memory != 0 ? new(memory) c_gui_squad_roster_data(get_driving_controller()) : 0;
    if (data != 0) {
        if (data->initialize(_string_id_gui__roster))
            add_datasource(data);
        else {
            data->~c_gui_data();
            user_interface_free(data);
        }
    }
}

// @address 0x4e3d30 ?update@c_gui_screen_postgame_lobby@@UAAXK@Z
void c_gui_screen_postgame_lobby::update(unsigned long current_milliseconds)
{
 c_gui_widget *party_list = this->get_child_widget(_gui_list, _string_id_gui__roster);
 if (party_list)
  ((c_gui_roster_list_widget *)party_list)->m_show_party_bar_internal = true;

 unsigned short hopper_identifier = network_squad_session_get_hopper();
 s_hopper_information hopper_information;
 if (user_interface_matchmaking_get_hopper_information(hopper_identifier, &hopper_information))
 {
  long player_count;
  const s_matchmaking_single_hopper_statistics *statistics = get_hopper_statistics();
  if (statistics && statistics->current_hopper_population > 0)
   player_count = statistics->current_hopper_population;
  else
   player_count = -1;

  s_life_cycle_matchmaking_progress progress;
  network_life_cycle_get_matchmaking_progress(&progress);
  g_user_interface_matchmaking_progress = progress;
  if (progress.type == _life_cycle_matchmaking_progress_post_match)
   m_current_progress = progress;

  update_status(hopper_identifier, &hopper_information, &m_current_progress);
  update_timer(current_milliseconds, hopper_identifier, &hopper_information, &m_current_progress);

  const c_game_variant *game_variant = user_interface_game_settings_get_game_variant();
  bool teams_enabled = game_variant != 0 && game_variant->has_teams();
  long status;
  if (hopper_information.is_ranked && teams_enabled)
   status = _string_id_gui__matchmaking_postgame_tip_ranked_team;
  else if (hopper_information.is_ranked)
   status = _string_id_gui__matchmaking_postgame_tip_ranked_ffa;
  else if (teams_enabled)
   status = _string_id_gui__matchmaking_postgame_tip_unranked_team;
  else
   status = _string_id_gui__matchmaking_postgame_tip_unranked_ffa;
  set_text_widget_string_id(_string_id_gui__tips, status);

  bool show_first;
  if (user_interface_squad_get_player_count() > 1)
   show_first = true;
  else
   show_first = false;
  c_gui_widget *widget = this->get_child_widget(_gui_text, _string_id_gui__party_leader);
  if (widget)
   widget->set_visible(show_first);

  bool show_second;
  if (user_interface_squad_get_player_count() > 1)
   show_second = true;
  else
   show_second = false;
  widget = this->get_child_widget(_gui_bitmap, _string_id_gui__party_leader_underline);
  if (widget)
   widget->set_visible(show_second);

  bool show_timer = m_current_progress.rematch_requested;
  widget = this->get_child_widget(_gui_group, _string_id_gui__preparing_for_rematch);
  if (widget)
   widget->set_visible(show_timer);

  long string_id;
  if (player_count == -1)
   string_id = _string_id_gui__hopper_name;
  else
   string_id = _string_id_gui__hopper_with_population;
  set_text_widget_string_id(_string_id_gui__hopper_name, string_id);

  if (count_bits<unsigned long>(m_current_progress.rematch_party_player_mask) >
      count_bits<unsigned long>(m_last_seen_party_up_mask))
  {
   ::user_interface_play_sound(_ui_global_sound_effect_matchmaking_party_up, m_definition.sound_override_reference_index);
   m_last_seen_party_up_mask = m_current_progress.rematch_party_player_mask;
  }
 }

 user_interface_matchmaking_update_hopper_statistics_for_screen(
  &m_downloader,
  &m_statistics_current_hopper_id, &m_statistics_current_statistics);
 c_gui_screen_widget::update(current_milliseconds);
}

// c_gui_screen_widget::handle_dialog_result (inlined)
static __forceinline bool gui_screen_postgame_lobby_widget_handle_dialog_result(const c_dialog_result_message *message) {
 bool result=false;
 if(message->get_dialog_name()==_string_id_gui_dialog__need_to_select_storage_device_to_save) {
  if(message->get_dialog_result()==_gui_dialog_choice_first) content_catalogue_display_device_selection_guide_interface(message->get_controller());
  result=true;
 }
 return result;
}

// @address 0x4e43b8 ?handle_dialog_result@c_gui_screen_postgame_lobby@@UAA_NPBVc_dialog_result_message@@@Z
bool c_gui_screen_postgame_lobby::handle_dialog_result(const c_dialog_result_message *dialog_result_message) {
 bool handled=false;
 switch(dialog_result_message->get_dialog_name()) {
 case _string_id_gui_dialog__leave_postgame_lobby:
  if(dialog_result_message->get_dialog_result()==_gui_dialog_choice_first) user_interface_leave_squad(false);
  handled=true;
  break;
 case _string_id_gui_dialog__post_game_leave_voted_to_party_up:
  if(dialog_result_message->get_dialog_result()==_gui_dialog_choice_first) user_interface_reset_networking_to_pregame();
  handled=true;
  break;
 }
 if(!handled) handled=gui_screen_postgame_lobby_widget_handle_dialog_result(dialog_result_message);
 return handled;
}

static bool parse_xml_hopper_name(void *context,wchar_t *buffer,long buffer_length) {
 bool success=false;
 unsigned short hopper=network_squad_session_get_hopper();
 if(hopper!=65535) {
  s_hopper_information info;
  if (user_interface_matchmaking_get_hopper_information(hopper, &info))
  {
   gui_screen_postgame_lobby_ustrncpy(buffer, (const wchar_t *)info.name, buffer_length);
   success = true;
  }
 }
 return success;
}

static bool parse_xml_hopper_population(void *context, wchar_t *buffer, long buffer_length)
{
 long population;
 const s_matchmaking_single_hopper_statistics *statistics = ((c_gui_screen_postgame_lobby *)context)->get_hopper_statistics();
 if (statistics && statistics->current_hopper_population >= 0)
  population = statistics->current_hopper_population;
 else
  population = 0;

 c_static_wchar_string<256> string;
 string.print(L"%d", population);
 string.copy_to(buffer, buffer_length);
 return true;
}

// @address 0x4e4970 ?parse_xml_party_leader@@YA_NPAXPA_WJ@Z
static bool parse_xml_party_leader(void *context, wchar_t *buffer, long buffer_length)
{
 bool success = false;
 if ((unsigned char)user_interface_squad_exists() != 0) {
  int index = ::user_interface_squad_get_leader_player_index();
  if (index != -1) {
   const s_player_configuration *entry = ::user_interface_squad_get_player_data(index);
   if (entry != 0) {
    ustrnzcpy(buffer, entry->host.name, buffer_length);
    success = true;
   }
  }
 }
 return success;
}

bool parse_xml_player_count(void *context, wchar_t *buffer, long buffer_length)
{
 bool result = false;
 int tr5 = 0;
 c_network_session *session;
 session = 0;
 if ((unsigned char)user_interface_session_try_and_get_session(&session) != 0) {
  tr5 = 1;
 }
 if ((unsigned int)(tr5 & 255) != 0) {
  long value = 0;
  session = 0;
  if ((unsigned char)user_interface_session_try_and_get_session(&session) != 0) {
   const c_network_session_membership *membership = session->get_session_membership();
   if (membership != 0) {
    value = membership->get_player_count();
   }
  }
  usnzprintf(buffer, buffer_length, L"%d", value);
  result = true;
 }
 return result;
}

// @address 0x4e3fc8 ?update_status@c_gui_screen_postgame_lobby@@AAAXGPAUs_hopper_information@@PAUs_life_cycle_matchmaking_progress@@@Z
void c_gui_screen_postgame_lobby::update_status(unsigned short current_hopper, s_hopper_information *hopper_information, s_life_cycle_matchmaking_progress *progress)
{
 bool local_peer_is_leader = ::network_life_cycle_squad_local_peer_is_leader();
 bool leader_has_voted = gui_screen_postgame_lobby_get_local_party_voted_to_party_up(progress);
 long status = -1;

 if (progress->rematch_requested && leader_has_voted)
  status = _string_id_gui__matchmaking_postgame_status_preparing_for_rematch_voted;
 else if (progress->rematch_requested)
  status = _string_id_gui__matchmaking_postgame_status_preparing_for_rematch;
 else if (!progress->rematch_enabled)
  status = _string_id_gui__matchmaking_postgame_status_rematch_disabled;
 else if (!progress->rematch_available_to_squad_leader)
  status = _string_id_gui__matchmaking_postgame_status_prepare_to_deploy;
 else if (leader_has_voted)
  status = _string_id_gui__matchmaking_postgame_status_party_has_voted_to_join;
 else if (local_peer_is_leader && hopper_information->is_ranked)
  status = _string_id_gui__matchmaking_postgame_status_press_x_to_join_ranked;
 else if (local_peer_is_leader)
  status = _string_id_gui__matchmaking_postgame_status_press_x_to_join_unranked;
 else
  status = _string_id_gui__matchmaking_postgame_status_party_leader_can_join;

 if (status != -1)
  set_text_widget_string_id(_string_id_gui__status, status);
}

// 0x4cbff0 ?update_timer@c_gui_screen_postgame_lobby@@AAAXKGPAUs_hopper_information@@PAUs_life_cycle_matchmaking_progress@@@Z
void c_gui_screen_postgame_lobby::update_timer(unsigned long current_milliseconds, unsigned short current_hopper,
    s_hopper_information *hopper_information, s_life_cycle_matchmaking_progress *progress)
{
 c_gui_widget *timer = this->get_child_widget(_gui_group, _string_id_gui__progress);
 bool timer_active = m_current_progress.type == _life_cycle_matchmaking_progress_post_match && progress->countdown_started && !m_current_progress.rematch_requested;
 long seconds = timer_active ? progress->countdown_timer : 0;
 c_static_wchar_string<1024> text;
 text.print(L"%d", (seconds - 1) > 0 ? (seconds - 1) : 0);
 set_text_widget_string_id(_string_id_gui__timer_next_match,
  timer_active ? _string_id_gui__timer_next_match : _string_id_gui__timer_waiting);
 c_gui_widget *widget = this->get_child_widget(_gui_text, _string_id_gui__timer_next_match);
 if (widget)
  widget->set_visible(timer_active);
 widget = this->get_child_widget(_gui_text, _string_id_gui__timer);
 if (widget)
  ((c_gui_text_widget *)widget)->set_text(text.m_string);
 widget = this->get_child_widget(_gui_text, _string_id_gui__timer);
 if (widget)
  widget->set_visible(timer_active);
 if (timer_active && seconds != m_last_countdown_value)
 {
  long sound_threshold = get_constants_datasource_integer(_string_id_global__warn);
  if (seconds <= sound_threshold && seconds > 0)
   ::user_interface_play_sound((e_user_interface_sound_effect)(seconds == 1 ? _ui_global_sound_effect_alternate_countdown_timer_zero : _ui_global_sound_effect_alternate_countdown_timer), m_definition.sound_override_reference_index);
 }
 if (timer)
 {
  if (m_current_progress.type == _life_cycle_matchmaking_progress_post_match && timer_active)
  {
   long maximum = m_current_progress.countdown_timer;
   long old_maximum = m_maximum_seen_countdown_timer;
   long remaining = maximum;
   maximum = maximum > old_maximum ? maximum : old_maximum;
   m_maximum_seen_countdown_timer = maximum;
   if (maximum == 0)
   {
    remaining = 0;
    maximum = 1;
   }
   timer->start_animation_at_time(_custom_animation0,
       (unsigned long)((float)current_milliseconds - (1.0f - (float)remaining / (float)maximum) * 999.0f), true);
   timer->set_visible(true);
  }
  else
   timer->set_visible(false);
 }
 m_last_countdown_value = seconds;
}


bool gui_screen_postgame_lobby_get_local_party_voted_to_party_up(s_life_cycle_matchmaking_progress *progress)
{
 bool result = false;
 long leader_index = ::user_interface_squad_get_leader_player_index();
 if (leader_index != -1)
 {
  const s_player_identifier *identifier = user_interface_squad_get_player_identifier(leader_index);
  if (identifier != 0 && user_interface_group_exists())
  {
   long player_index = user_interface_group_get_player_index(identifier);
   if (player_index != -1)
    result = ((1 << player_index) & progress->rematch_requested_player_mask) != 0;
  }
 }
 return result;
}



// @address 0x4e46f0 ?handle_list_item_chosen@c_gui_screen_postgame_lobby@@UAA_NPBVc_controller_input_message@@JPAVc_gui_list_item_widget@@PAVc_gui_data@@@Z
bool c_gui_screen_postgame_lobby::handle_list_item_chosen(
    const c_controller_input_message *message, long list_name, c_gui_list_item_widget *list_item_widget, c_gui_data *datasource)
{
 bool handled = false;
 if (list_name == _string_id_gui__roster) {
  long selected = -1;
  if (datasource->get_integer_value(list_item_widget->get_element_handle(), _string_id_gui__player_index, &selected)) {
   long player = ::user_interface_session_get_player_at_local_controller(message->get_controller());
   if (player != -1) {
    const s_player_identifier *local_id = user_interface_session_get_player_identifier(player);
    const s_player_identifier *selected_id = user_interface_session_get_player_identifier(selected);
    if (local_id != 0 && selected_id != 0) {
     c_load_player_select_screen_message *load = (c_load_player_select_screen_message *)user_interface_malloc_tracked(sizeof(c_load_player_select_screen_message), 0, 0);
     if (load) {
      long layer = this->m_name;
      long controller = message->get_controller();
      c_load_player_select_screen_message *posted = new (load) c_load_player_select_screen_message(
          _string_id_gui__player_select, (e_controller_index)controller, this->get_render_window(), layer, local_id, selected_id, true);
      if (posted) {
       posted->set_parent_screen_index(this->m_screen_index);
       ::user_interface_messaging_post((c_message const *)(c_deletable *)posted);
      }
     }
    } else {
     ::user_interface_play_sound(_ui_global_sound_effect_failure, this->m_definition.sound_override_reference_index);
    }
   }
  }
  handled = true;
 }
 if (!handled) handled = c_gui_screen_widget::handle_list_item_chosen(message, list_name, list_item_widget, datasource);
 return handled;
}

class c_game_results;

// @address 0x4e4468 ?handle_controller_input_message@c_gui_screen_postgame_lobby@@UAA_NPBVc_controller_input_message@@@Z
bool c_gui_screen_postgame_lobby::handle_controller_input_message(const c_controller_input_message *message) {
 bool handled = false;
 if (message->get_event_type() == _event_type_button_press) {
  switch (message->get_component()) {
  case _controller_component_button_b:
   if (::network_life_cycle_squad_local_peer_is_leader()) {
    if (gui_screen_postgame_lobby_get_local_party_voted_to_party_up(&this->m_current_progress)) {
     c_load_dialog_screen_message *dialog;
     void *memory = ::user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), (char const *)(0), 0);
     if (memory) {
      long name = this->m_name;
      long controller = message->get_controller();
      dialog = new (memory) c_load_dialog_screen_message((e_controller_index)controller, this->get_render_window(), name,
       _string_id_gui_dialog__post_game_leave_voted_to_party_up, name);
     } else
      dialog = 0;
     if (dialog) {
      dialog->set_parent_screen_index(this->m_screen_index);
      ::user_interface_messaging_post((c_message const *)(c_deletable *)dialog);
     }
    } else
     user_interface_reset_networking_to_pregame();
    handled = true;
   } else {
    c_load_dialog_screen_message *dialog;
    void *memory = ::user_interface_malloc_tracked(sizeof(c_load_dialog_screen_message), (char const *)(0), 0);
    if (memory) {
     long name = this->m_name;
     long controller = message->get_controller();
     dialog = new (memory) c_load_dialog_screen_message((e_controller_index)controller, this->get_render_window(), name,
      _string_id_gui_dialog__leave_postgame_lobby, name);
    } else
     dialog = 0;
    if (dialog) {
     dialog->set_parent_screen_index(this->m_screen_index);
     ::user_interface_messaging_post((c_message const *)(c_deletable *)dialog);
    }
    handled = true;
   }
   break;
  case _controller_component_button_back:
   if (user_interface_networking_get_final_game_results()) {
    c_load_screen_message *load;
    void *memory = ::user_interface_malloc_tracked(sizeof(c_load_screen_message), (char const *)(0), 0);
    if (memory) {
     long name = this->m_name;
     load = new (memory) c_load_screen_message(_string_id_gui__carnage_report, k_any_controller, this->get_render_window(), name);
    } else
     load = 0;
    if (load)
     ::user_interface_messaging_post((c_message const *)(c_deletable *)load);
    handled = true;
   }
   break;
  case _controller_component_button_x:
   if (::network_life_cycle_squad_local_peer_is_leader()) {
    long controller = message->get_controller();
    s_user_interface_controller *state = &g_user_interface_controller_globals.controllers[controller];
    unsigned char old = state->desires_rematch;
    unsigned char changed = old != 1;
    state->desires_rematch = true;
    if (changed)
     user_interface_controller_update_network_properties((e_controller_index)controller);
    handled = true;
   }
   break;
  case _controller_component_button_y:
   if (::online_is_connected_to_live())
    online_guide_show_friends_ui(message->get_controller());
   break;
  }
 }
 if (!handled)
  handled = this->c_gui_screen_widget::handle_controller_input_message(message);
 return handled;
}

typedef char gui_postgame_hopper_image_index_offset[(offsetof(s_hopper_information, image_index) == 0x4c) ? 1 : -1];
typedef char gui_postgame_progress_seconds_offset[(offsetof(s_life_cycle_matchmaking_progress, countdown_timer) == 0x54) ? 1 : -1];
typedef char gui_postgame_hopper_statistics_offset[(sizeof(void *) != 4 || ((offsetof(c_gui_screen_postgame_lobby, m_statistics_current_statistics) == 0x2bc8) )) ? 1 : -1];
