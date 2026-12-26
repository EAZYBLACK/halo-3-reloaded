// interfacelibxbox/user_interface_session.obj: from the records 0x8c7e8 0x952d8 0x211560 0x24a688 0x3a1660 0x3a2818 0x3b10e0 0x3b1ff8 0x3b5178 0x3b5238 0x3b52f8 0x46b1e0 0x46b2b8 0x46b330 0x46b3b8 0x46b578 0x46b698 0x46b750 0x46b7d8 0x46b830 0x46b890 0x46b8e8 0x46ba10 0x46bc58 0x46bd20 0x46be08 0x46beb0 0x46c010 0x46c0c0 0x46c170 0x46c1f8 0x46c298 0x46c2f8 0x46c3b8 0x46c470 0x46c5e0 0x46c698 0x46c800 0x46c890 0x46c928 0x46c9d0 0x46cb28 0x46cbe0 0x46cd08 0x46cd60 0x46cf38 0x46cf88 0x46d040 0x46d168 0x46d358 0x46d3a8 0x46d590 0x46d680 0x46d740 0x46dad8 0x46db58 0x46dbb8 0x46dc18 0x46dc78 0x46dd68 0x46ddd8 0x46de58 0x46ded8 0x46e080 0x478e48 0x491158 0x4f32f8
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "interface/user_interface_session_dependencies.h"
#include "networking/online/online_cached_user.h"
#include "game/campaign_metagame_player_types.h"
#include "networking/logic/network_search_types.h"
#include "networking/online/online_cached_user_globals.h"
#include "game/campaign_metagame_globals.h"
#include "game/game_engine_variant_lookup.h"
#include "interface/user_interface_squad_session.h"
#include "cseries/cseries_unicode.h"
#include "text/text_group.h"
#include "memory/data_types.h"
#include "networking/logic/squad_join_permission_types.h"
#include "interface/gui_game_mode_types.h"
#include "interface/session_game_mode_types.h"
#include "networking/session/network_game_countdown_delayed_reason_types.h"
#include "memory/tls_globals.h"
#include "memory/data.h"
#include "memory/static_arrays.h"
#include "shell/shell.h"
#include "game/game_types.h"
#include "game/player_types.h"
#include "game/map_variant.h"
#include <string.h>
#include <wchar.h>
#include <stdlib.h>
#include "interface/user_interface.h"
#include "interface/user_interface_session.h"
#include "networking/session/network_game_start_mode_types.h"
#include "networking/logic/network_session_interface.h"
#include "text/unicode.h"
#include "cseries/async_xoverlapped.h"
#include "interface/user_interface_networking.h"
#include "networking/logic/network_life_cycle.h"
#include "networking/online/online_xenon.h"
#include "main/levels.h"
#include "saved_games/saved_film.h"
#include "interface/gui_screens/carnage_report/gui_screen_carnage_report.h"
#include "interface/gui_screens/scoreboard/gui_screen_scoreboard_types.h"
#include "saved_games/content_item.h"
#include "networking/network_configuration_types.h"
#include "interface/user_interface_shared_globals.h"
#include "cseries/cseries.h"
#include "cseries/language.h"
#include "networking/online/online_guide_xenon.h"
#include "interface/gui_screens/player_select/gui_player_select_screen_widget.h"
#include "interface/user_interface_error_manager.h"
#include "interface/controller_types.h"
#include "networking/network_time_types.h"
#include "networking/session/network_session_parameters_generic.h"
#include "networking/session/network_session_types.h"
#include "networking/session/network_session_class.h"
#include "input/input.h"
#include "input/input_globals.h"
#include "cseries/maximum.h"
#include "networking/network_time_access.h"
#include "game/player_identifier_types.h"
#include "interface/online_leaderboard_id_types.h"
#include "main/player_profile_summary_types.h"
#include "networking/logic/network_leaderboard.h"
#include "networking/network_configuration.h"
#include "networking/network_globals.h"
#include "cseries/crt_xdk.h"
#include "networking/network_build_identifiers.h"
#include "networking/session/network_game_simulation_protocol_types.h"
#include "networking/session/network_session_parameters.h"
#include "networking/session/network_session.h"
#include "networking/logic/life_cycle/life_cycle_globals_types.h"
#include "networking/logic/network_session_interface_globals.h"
#include "networking/network_globals_types.h"
#include "networking/session/network_session_membership.h"
#include "networking/logic/network_leaderboard_globals_types.h"
#include "saved_games/saved_film_description.h"
#include "networking/session/network_session_interface_types.h"
#include "networking/logic/network_session_game_setup.h"
#include "interface/user_interface_controller.h"
#include "interface/c_player_profile.h"
#include "interface/user_interface_content_globals.h"
#include "game/game_engine_base_variant.h"
#include "interface/gui_pregame_setup_types.h"
#include "interface/gui_selected_items_game_variant.h"
#include "interface/controller_inline.h"
#include "tag_files/string_ids.h"
#include "saved_games/saved_film_category_types.h"
#include "interface/experience_grade_types.h"
#include "interface/experience_rank_types.h"
#include "networking/session/session_game_start_error_types.h"

enum e_network_session_privacy;
struct s_saved_film_description;
enum e_session_game_start_status;
enum e_session_game_start_error;
class c_network_session_parameters;
class c_network_session;
struct utf8;
struct s_network_globals;
struct s_network_session_host_owner;

// @address 0x3b74e0 ?leaving_session@c_network_session@@QBA_NXZ
// @address 0x3c8408 ?user_interface_squad_get_join_permission@@YA?AW4e_squad_join_permission@@XZ
// @address 0x3b8698 user_interface_leave_squad
// @address 0x483a08 ?user_interface_get_session_game_mode@@YA?AW4e_session_game_mode@@XZ
// @address 0x9c770 ?user_interface_squad_exists@@YA_NXZ
// @address 0x3cb590 ?user_interface_game_settings_get_game_variant@@YAPBVc_game_variant@@XZ
// @tu0-address 0x211560 user_interface_session_get_player_profile_summary
// @address 0x48fdc0 ?user_interface_set_desired_multiplayer_mode@@YAXW4e_network_session_class@@@Z


static __forceinline int game_mode(void)
{
  int mode = 0;
  if (network_life_cycle_globals_get()->initialized)
    mode = network_life_cycle_globals_get()->manager.m_current_state;
  return mode;
}

bool user_interface_squad_exists(void)
{
  bool result = false;
  c_network_session *session = 0;
  if (user_interface_get_squad_session((s_network_session **)&session))
    result = session && !(session)->leaving_session();
  return result;
}

// @tu0-address 0x211560 user_interface_session_get_player_profile_summary

bool user_interface_session_get_player_profile_summary(e_controller_index controller_index,
    s_player_profile_summary *out)
{
  bool result = false;
  do
  {
    long player_index = controller_index != k_no_controller
        ? ::user_interface_session_get_player_at_local_controller(controller_index) : -1;
    if (player_index != -1)
    {
      const s_player_configuration *player_data = user_interface_session_get_player_data(player_index);
      if (player_data && player_data->host.global_stats_valid)
      {
        bool skill_available = false;
        int user_index = g_controller_globals.controller[controller_index].m_user_index;
        if ((unsigned int)user_index <= 3)
        {
          s_network_leaderboard_query_user_statistics *user = &network_leaderboard_globals.query_user_stats[user_index];
          if (user->valid)
          {
            long state = user->highest_skill_update_state;
            if (state == _network_leaderboard_user_highest_skill_update_ready || state == _network_leaderboard_user_highest_skill_update_uploading)
              skill_available = true;
          }
        }
        if (skill_available)
        {
          if (out != 0)
          {
            // match: 0x211560: lets the five player_data loads issue before the stores to out; without it each lwz waits on the previous stw
            s_player_profile_summary *__restrict o = out;
            o->global_rank = player_data->host.rank;
            o->global_grade = player_data->host.grade;
            o->highest_skill = player_data->client.global_statistics.highest_skill_attained;
            o->games_completed = player_data->client.displayed_statistics.matchmade_unranked_games_completed + player_data->client.displayed_statistics.matchmade_ranked_games_completed;
            o->experience_base = player_data->client.global_statistics.experience_base;
          }
          result = true;
          break;
        }
      }
    }
    out->global_rank = _experience_rank_none;
    out->global_grade = _experience_grade_one;
    out->games_completed = 0;
    out->experience_base = 0;
    out->highest_skill = -1;
  } while (false);
  return result;
}

inline bool c_network_session::leaving_session() const
{
  bool leaving = false;
  switch (current_local_state())
  {
  case _network_session_state_peer_join_abort:
  case _network_session_state_peer_leaving:
  case _network_session_state_host_disband:
    leaving = true;
    break;
  case _network_session_state_host_handoff:
    leaving = m_local_state_data.host_handoff.host_leaving;
    break;
  case _network_session_state_host_reestablish:
    leaving = m_local_state_data.host_reestablish.reestablish_host_leaving;
    break;
  }
  return leaving;
}

// @address 0x25bac0 ?established@c_network_session@@QBA_NXZ

extern "C" void user_interface_leave_squad(unsigned char leave_reason)
{
    unsigned char leave_data = leave_reason;
    if (network_life_cycle_globals_get()->manager.m_current_state != _life_cycle_state_leaving) {
        network_life_cycle_globals_get()->manager.m_pending_state_change_entry_data_size = sizeof(leave_data);
        network_life_cycle_globals_get()->manager.m_pending_state_change = 1;
        network_life_cycle_globals_get()->manager.m_pending_state = _life_cycle_state_leaving;
        memset(&network_life_cycle_globals_get()->manager.m_pending_state_change_entry_data, 0,
            sizeof(network_life_cycle_globals_get()->manager.m_pending_state_change_entry_data));
        if (network_life_cycle_globals_get()->manager.m_pending_state_change_entry_data_size > 0) {
            (char *)memcpy((&network_life_cycle_globals_get()->manager.m_pending_state_change_entry_data),
        (char *)&leave_data,
        network_life_cycle_globals_get()->manager.m_pending_state_change_entry_data_size);
        }
    }
    return;
}

static __forceinline bool user_interface_session_in_squad_session(s_network_session **session)
{
  bool result = false;
  if (network_life_cycle_globals_get()->initialized) {
    s_network_session *current = (s_network_session *)network_life_cycle_globals_get()->manager.m_active_squad_session;
    if (!((c_network_session *)current)->disconnected()) {
      if (session)
        *session = current;
      result = true;
    }
  }
  return result;
}

// @address 0x3c74f0 ?user_interface_squad_set_start_mode@@YA_NW4e_network_game_start_mode@@@Z
bool user_interface_squad_set_start_mode(enum e_network_game_start_mode start_mode)
{
  bool result = false;
  if (network_squad_session_can_set_game_settings()) {
    s_network_session *session = 0;
    user_interface_session_in_squad_session(&session);
    result = parameter_request_change(&((c_network_session *)session)->get_session_parameters()->m_parameters.start_mode,
        (const long *)&start_mode);
  }
  return result;
}

e_squad_join_permission user_interface_squad_get_join_permission(void)
{
    if (user_interface_networking_get_closed())
        return _permission_game_closed;
    long privacy_mode = ((long)::network_squad_session_get_privacy_mode());
    if (privacy_mode == _network_session_privacy_invitation_only)
        return _permission_game_invite;
    return privacy_mode == _network_session_privacy_friends_only ? _permission_game_friends : _permission_game_open;
}

const c_game_variant *user_interface_game_settings_get_game_variant(void)
{
  c_network_session *session = 0;
  const c_game_variant *game_variant = 0;
  if (network_life_cycle_in_session(&session) && session->established()) {
    const c_network_session_parameters *parameters = session->get_session_parameters();
    if (parameters->m_parameters.game_variant.get_allowed())
      game_variant = parameters->m_parameters.game_variant.get();
  }
  return game_variant;
}

static __forceinline bool user_interface_session_film_ready(const c_network_session *s)
{
  return (unsigned long)s->current_local_state() >= _network_session_state_peer_established && (unsigned long)s->current_local_state() < _network_session_state_election;
}

// @address 0x3cb650 ?user_interface_game_settings_get_film@@YAPBUs_saved_film_description@@XZ
struct s_saved_film_description const * user_interface_game_settings_get_film(void)
{
  char *result = 0;
  c_network_session *session = 0;
  if (network_life_cycle_in_session(&session)) {
    bool ready = user_interface_session_film_ready(session);
    result = 0;
    if (ready) {
      c_network_session_parameters *p = session->get_session_parameters();
      if (p->m_parameters.saved_film.get_allowed()) {
        c_generic_network_session_parameter<s_network_session_parameter_saved_film> *q = &p->m_parameters.saved_film;
        if (q->get_allowed())
          result = (char *)&q->m_data;
      }
    }
  }
  return (s_saved_film_description const *)result;
}

// @address 0x3cb710 user_interface_game_settings_get_map_variant
char *user_interface_game_settings_get_map_variant(void)
{
  char *result = 0;
  c_network_session *session = 0;
  if (network_life_cycle_in_session(&session)) {
    bool ready = user_interface_session_film_ready(session);
    result = 0;
    if (ready) {
      c_network_session_parameters *p = session->get_session_parameters();
      if (p->m_parameters.map_variant.get_allowed()) {
        c_network_session_parameter_map_variant *q = &p->m_parameters.map_variant;
        if ((q->get_allowed()) && q->m_data.valid)
          result = (char *)&q->m_data.map_variant;
      }
    }
  }
  return result;
}

// @address 0x482138 user_interface_group_exists
bool user_interface_group_exists(void)
{
  bool result = false;
  c_network_session *session = 0;
  if (user_interface_get_group_session((s_network_session **)&session))
    result = session && !(session)->leaving_session();
  return result;
}

static __forceinline long user_interface_session_squad_get_open_player_slot_count(void)
{
  long player_count = 0;
  long maximum_player_count = network_squad_session_get_maximum_player_count();
  network_squad_session_get_membership(0, 0, 0, 0, 0, 0, 0, &player_count, 0, 0);
  return maximum_player_count - player_count;
}
e_network_join_refuse_reason user_interface_squad_is_joinable(void)
{
  e_network_join_refuse_reason reason = network_squad_session_is_joinable();
  if (reason == _network_join_refuse_reason_none && user_interface_session_squad_get_open_player_slot_count() == 0)
    reason = _network_join_refuse_reason_session_full;
  return reason;
}

// @address 0x482238 user_interface_remote_squad_is_joinable
bool user_interface_remote_squad_is_joinable(const s_network_squad_status_data *game_data)
{
  bool result = false;
  if (game_data) {
    short slot_count = game_data->game_details.current_private_players + game_data->game_details.current_public_players + game_data->game_details.open_private_slot_count + game_data->game_details.open_public_slot_count;
    long type = game_data->header.executable_type;
    long build = game_data->header.compatible_version;
    long version = game_data->header.executable_version;
    bool compatible = network_build_is_compatible(type, version, build);
    result = true;
    if (!compatible) {
      result = false;
    } else {
      long maximum_players = slot_count;
      if (maximum_players > 16)
        maximum_players = 16;
      if (game_data->game_details.player_count >= maximum_players || game_data->session_mode != _network_session_qos_status_data_lobby_or_game ||
          (game_data->game_details.game_mode == _gui_game_setup_mode_matchmaking && game_data->game_details.game_state != _session_game_mode_pregame)) {
        result = false;
      } else {
        long join_mode = game_data->game_details.session_privacy_mode;
        if (join_mode != _network_game_privacy_open) {
        if (join_mode == _network_game_privacy_friends_only) {
          result = false;
          for (long player_index = 0; player_index < game_data->game_details.player_count; player_index++) {
            unsigned __int64 user_id = game_data->game_details.players[player_index].configuration_data.client.xuid;
            if (game_data->game_details.players[player_index].configuration_data.client.is_online_enabled) {
              for (long controller_index = 0; controller_index < k_number_of_controllers; controller_index++) {
                if (g_online_cached_users[controller_index].is_signed_in &&
                    online_user_is_friend((e_controller_index)controller_index, user_id)) {
                  result = true;
                  break;
                }
              }
            }
          }
        } else if (join_mode == _network_game_privacy_invitation_only) {
          result = false;
        } else if (join_mode == _network_game_privacy_closed) {
          result = false;
        }
        }
      }
    }
  }
  return result;
}

bool user_interface_squad_is_booting_allowed(void)
{
  bool result = false;
  if (network_globals.initialized && ::network_life_cycle_squad_local_peer_is_leader()) {
    long state = _life_cycle_state_none;
    if (network_life_cycle_globals_get()->initialized)
      state = network_life_cycle_globals_get()->manager.m_current_state;
    switch (state - 1) {
    case _life_cycle_state_pre_game - 1:
    case _life_cycle_state_in_game - 1:
    case _life_cycle_state_matchmaking_find_match_client - 1:
    case _life_cycle_state_matchmaking_find_match - 1:
    case _life_cycle_state_matchmaking_find_and_assemble_match - 1:
    case _life_cycle_state_matchmaking_assemble_match - 1:
      result = true;
      break;
    }
  }
  return result;
}

// @address 0x4825d0 user_interface_squad_get_join_mode
long user_interface_squad_get_join_mode(void)
{
  switch (user_interface_squad_get_join_permission()) {
  case _permission_game_open:
    return _permission_game_open;
  case _permission_game_friends:
    return _permission_game_friends;
  case _permission_game_invite:
    return _permission_game_invite;
  case _permission_game_closed:
    return _permission_game_closed;
  default:
    // match: 0x4825d0: without it a cmplwi 3 / bgt range check guards the join-permission jump table
    __assume(0);
  }
}

long user_interface_squad_get_countdown_timer(void)
{
    long status = ((long)::user_interface_get_session_game_start_status(0, (unsigned long *)(0)));
    long countdown_timer = -1;
    if (status == _session_game_start_status_countdown)
        countdown_timer = network_squad_session_get_countdown_timer();
    return countdown_timer;
}

long user_interface_squad_get_player_index(const s_player_identifier *identifier)
{
  long result = -1;
  s_network_session *session = 0;
  if (user_interface_get_squad_session(&session))
    result = ::user_interface_session_get_player_index(
        identifier, (const c_network_session *)session);
  return result;
}

static __forceinline bool user_interface_session_membership_player_is_valid(const c_network_session_membership *membership,
        long player_index)
{
  return (membership->m_shared_network_membership.player_valid_flags.get_bits_direct()[player_index >> 5] & (1 << (player_index & 31))) != 0;
}

long user_interface_squad_get_player_count(void)
{
  long player_count = 0;
  network_squad_session_get_membership(0, 0, 0, 0, 0, 0, 0, &player_count, 0, 0);
  return player_count;
}

long user_interface_squad_get_local_player_count(void)
{
  long local_player_count = 0;
  long local_peer_index;
  unsigned long player_valid_mask;
  const s_network_session_player *players;
  if (network_squad_session_get_membership(0, &local_peer_index, 0, 0, 0, 0, 0, 0, &player_valid_mask, &players)) {
    for (long player_index = 0; player_index < 16; player_index++) {
      if ((player_valid_mask & (1 << player_index)) && players[player_index].peer_index == local_peer_index)
        local_player_count++;
    }
  }
  return local_player_count;
}

static __forceinline bool user_interface_session_xuid_is_guest_account(unsigned __int64 xuid)
{
  unsigned long flags = (unsigned long)(xuid >> 48);
  return (flags & 15) == 9 && (flags & 192) != 0;
}
long user_interface_squad_get_leader_player_index(void)
{
  long leader_player_index = -1;
  long lowest_controller_index = -1;
  long leader_peer_index = -1;
  const s_network_session_player *players = 0;
  unsigned long player_valid_mask = 0;
  if (network_squad_session_get_membership(0, 0, 0, &leader_peer_index, 0, 0, 0, 0, &player_valid_mask, &players)) {
    for (long player_index = 0; player_index < 16; player_index++) {
      if ((player_valid_mask & (1 << player_index)) && players[player_index].peer_index == leader_peer_index &&
          (lowest_controller_index == -1 || players[player_index].controller_index < lowest_controller_index) &&
          !user_interface_session_xuid_is_guest_account(players[player_index].player_data.client.xuid)) {
        leader_player_index = player_index;
        lowest_controller_index = players[player_index].controller_index;
      }
    }
  }
  return leader_player_index;
}

long user_interface_squad_get_player_at_local_controller(e_controller_index controller_index)
{
  long player_index = -1;
  long local_peer_index;
  long peer_count;
  unsigned long peer_valid_mask;
  const s_network_session_peer *peers;
  long player_count;
  unsigned long player_valid_mask;
  const s_network_session_player *players;
  if (network_squad_session_get_membership(0,
        &local_peer_index,
        0,
        0,
        &peer_count,
        &peer_valid_mask,
        &peers,
        &player_count,
        &player_valid_mask,
        &players)) {
    for (long user_index = 0; user_index < 4; user_index++) {
      long peer_player_index = peers[local_peer_index].user_player_indices[user_index];
      if (peer_player_index != -1 && players[peer_player_index].controller_index == controller_index) {
        player_index = peer_player_index;
        break;
      }
    }
  }
  return player_index;
}

// @address 0x482ba0 ?user_interface_session_get_player_at_local_controller@@YAJW4e_controller_index@@@Z
long user_interface_session_get_player_at_local_controller(enum e_controller_index controller_index)
{
  long player_index = -1;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session)) {
    long local_peer_index;
    long peer_count;
    unsigned long peer_valid_mask;
    const s_network_session_peer *peers;
    long player_count;
    unsigned long player_valid_mask;
    const s_network_session_player *players;
    if (network_session_get_membership((const s_network_session *)session, 0, &local_peer_index, 0, 0, &peer_count,
        &peer_valid_mask,
            &peers, &player_count, &player_valid_mask, &players))
    {
      for (long user_index = 0; user_index < 4; user_index++) {
        long peer_player_index = peers[local_peer_index].user_player_indices[user_index];
        if (peer_player_index != -1 && players[peer_player_index].controller_index == controller_index) {
          player_index = peer_player_index;
          break;
        }
      }
    }
  }
  return player_index;
}

e_controller_index user_interface_squad_get_controller_index(long player_index)
{
  unsigned long absolute_index = player_index & 0xffff;
  e_controller_index controller_index = k_no_controller;
  unsigned long player_valid_mask;
  const s_network_session_player *players;
  if (network_squad_session_get_membership(0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        &player_valid_mask,
        &players) && (player_valid_mask & (1 << absolute_index)))
    controller_index = (e_controller_index)players[absolute_index].controller_index;
  return controller_index;
}

bool user_interface_squad_is_local_player(long session_player_index)
{
  bool result = false;
  long local_peer_index;
  unsigned long player_valid_mask;
  const s_network_session_player *players;
  if (network_squad_session_get_membership(0, &local_peer_index, 0, 0, 0, 0, 0, 0, &player_valid_mask, &players) &&
      (player_valid_mask & (1 << session_player_index)) && players[session_player_index].peer_index == local_peer_index)
    result = true;
  return result;
}

bool user_interface_group_is_local_player(long session_player_index)
{
  bool result = false;
  long local_peer_index;
  unsigned long player_valid_mask;
  const s_network_session_player *players;
  if (network_group_session_get_membership(0, &local_peer_index, 0, 0, 0, 0, 0, 0, &player_valid_mask, &players) &&
      (player_valid_mask & (1 << session_player_index)) && players[session_player_index].peer_index == local_peer_index)
    result = true;
  return result;
}

// @address 0x482ff0 user_interface_session_is_local_player
extern "C" bool user_interface_session_is_local_player(long session_player_index)
{
  bool result = false;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session)) {
    const c_network_session_membership *membership = session->get_session_membership();
    if (user_interface_session_membership_player_is_valid(membership, session_player_index) &&
        membership->m_local_peer_index == membership->m_shared_network_membership.players[session_player_index].peer_index)
      result = true;
  }
  return result;
}

// @address 0x483078 user_interface_session_is_silver_or_gold_live
extern "C" __int64 user_interface_session_is_silver_or_gold_live(long session_player_index)
{
  __int64 result = -1;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session)) {
    const c_network_session_membership *membership = session->get_session_membership();
    if (user_interface_session_membership_player_is_valid(membership, session_player_index))
      result = membership->m_shared_network_membership.peers[membership->m_shared_network_membership.players[session_player_index].peer_index].party_nonce;
  }
  return result;
}

// @address 0x483118 user_interface_group_get_player_index
long user_interface_group_get_player_index(const s_player_identifier *identifier)
{
  long result = -1;
  s_network_session *session = 0;
  if (user_interface_get_group_session(&session))
    result = ::user_interface_session_get_player_index(
        identifier, (const c_network_session *)session);
  return result;
}

bool user_interface_squad_is_player_valid(long session_player_index)
{
  bool valid = false;
  if (session_player_index != -1) {
    unsigned long player_valid_mask = 0;
    if (network_squad_session_get_membership(0, 0, 0, 0, 0, 0, 0, 0, &player_valid_mask, 0)) {
      bool in_range = session_player_index >= 0 && session_player_index < 16;
      valid = in_range && (player_valid_mask & (1 << session_player_index)) != 0;
    }
  }
  return valid;
}

bool user_interface_group_is_player_valid(long session_player_index)
{
  bool valid = false;
  unsigned long player_valid_mask;
  if (session_player_index != -1 && network_group_session_get_membership(0, 0, 0, 0, 0, 0, 0, 0, &player_valid_mask, 0)) {
    bool in_range = session_player_index >= 0 && session_player_index < 16;
    valid = in_range && (player_valid_mask & (1 << session_player_index)) != 0;
  }
  return valid;
}

static __forceinline bool user_interface_session_get_membership(
    const c_network_session *session, unsigned long *player_valid_mask, const s_network_session_player **players);
bool user_interface_session_is_player_valid(long session_player_index)
{
  bool valid = false;
  if (session_player_index != -1) {
    c_network_session *session = 0;
    if (user_interface_session_try_and_get_session(&session)) {
      unsigned long player_valid_mask;
      const s_network_session_player *players;
      if (user_interface_session_get_membership(session, &player_valid_mask, &players)) {
        bool in_range = session_player_index >= 0 && session_player_index < 16;
        valid = in_range && (player_valid_mask & (1 << session_player_index)) != 0;
      }
    }
  }
  return valid;
}

// @address 0x483578 user_interface_session_get_player_identifier
extern "C" const s_player_identifier *user_interface_session_get_player_identifier(long session_player_index)
{
  user_interface_session_identifier_provider provider = network_session_interface_identifier_provider();
  if (provider != user_interface_session_get_player_identifier)
    return provider(session_player_index);
  const s_player_identifier *result = 0;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session) && user_interface_session_is_player_valid(session_player_index)) {
    unsigned long player_valid_mask;
    const s_network_session_player *players;
    if (user_interface_session_get_membership(session, &player_valid_mask, &players)) {
      if (player_valid_mask & (1 << session_player_index))
        result = &players[session_player_index].player_identifier;
    }
  }
  return result;
}

const s_player_identifier *user_interface_squad_get_player_identifier(long session_player_index)
{
  const s_player_identifier *result = 0;
  unsigned long player_valid_mask;
  const s_network_session_player *players;
  if (user_interface_squad_is_player_valid(session_player_index) &&
      network_squad_session_get_membership(0, 0, 0, 0, 0, 0, 0, 0, &player_valid_mask, &players) &&
      ((1 << session_player_index) & player_valid_mask))
  {
    result = &players[session_player_index].player_identifier;
  }
  return result;
}

// @address 0x4836e0 user_interface_session_player_get_usable_player_xuid
extern "C" unsigned __int64 user_interface_session_player_get_usable_player_xuid(long player_index)
{
  unsigned __int64 result = 0;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session)) {
    const c_network_session_membership *membership = session->get_session_membership();
    if (user_interface_session_membership_player_is_valid(membership, player_index))
      result = membership->m_shared_network_membership.players[player_index].player_data.client.xuid;
  }
  return result;
}

static __forceinline unsigned __int64 user_interface_session_membership_get_usable_player_xuid(
    const c_network_session_membership *membership, long player_index)
{
  unsigned __int64 xuid = 0;
  const s_network_session_player *player = &membership->m_shared_network_membership.players[player_index];
  if (player->player_data.client.is_silver_or_gold_live || membership->m_local_peer_index == player->peer_index)
    xuid = player->player_data.client.xuid;
  return xuid;
}
// @address 0x483770 user_interface_session_get_usable_player_xuid
extern "C" unsigned __int64 user_interface_session_get_usable_player_xuid(long session_player_index)
{
  unsigned __int64 result = 0;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session)) {
    const c_network_session_membership *membership = session->get_session_membership();
    if (user_interface_session_membership_player_is_valid(membership, session_player_index))
      result = user_interface_session_membership_get_usable_player_xuid(membership, session_player_index);
  }
  return result;
}

const s_player_configuration *user_interface_squad_get_player_data(long session_player_index)
{
  const s_player_configuration *result = 0;
  unsigned long player_valid_mask;
  const s_network_session_player *players;
  if (network_squad_session_get_membership(0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        &player_valid_mask,
        &players) && (player_valid_mask & (1 << session_player_index)))
    result = &players[session_player_index].player_data;
  return result;
}

static __forceinline bool user_interface_session_peer_visible(const c_network_session_membership *membership,
    long peer_index)
{
  long state = membership->m_shared_network_membership.peers[peer_index].peer_connection_state;
  return state == _network_session_peer_state_established || state == _network_session_peer_state_rejoining;
}
static __forceinline bool user_interface_session_get_membership(
    const c_network_session *session, unsigned long *player_valid_mask, const s_network_session_player **players)
{
  bool result = false;
  if (session->established()) {
    const c_network_session_membership *membership = session->get_session_membership();
    if (players)
      *players = membership->m_shared_network_membership.players;
    if (player_valid_mask) {
      unsigned long current_player_valid_mask = membership->m_shared_network_membership.player_valid_flags.get_bits_direct()[0];
      for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
          peer_index = (membership)->get_next_peer(peer_index))
      {
        if (!user_interface_session_peer_visible(membership,
            peer_index) && peer_index != membership->m_local_peer_index) {
          const s_network_session_peer *peer = &membership->m_shared_network_membership.peers[peer_index];
          for (unsigned long player = 0; player < 4; player++) {
            long player_index = peer->user_player_indices[player];
            if (player_index != -1)
              current_player_valid_mask &= ~(1 << player_index);
          }
        }
      }
      *player_valid_mask = current_player_valid_mask;
    }
    result = true;
  }
  return result;
}

// @address 0x4838b0 ?user_interface_session_get_player_data@@YAPBUs_player_configuration@@J@Z
const s_player_configuration *user_interface_session_get_player_data(long session_player_index)
{
  const s_player_configuration *result = 0;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session)) {
    unsigned long player_valid_mask;
    const s_network_session_player *players;
    if (user_interface_session_get_membership(session, &player_valid_mask, &players)) {
      if (player_valid_mask & (1 << session_player_index))
        result = &players[session_player_index].player_data;
    }
  }
  return result;
}

// @address 0x482d30 user_interface_session_get_controller_index
long user_interface_session_get_controller_index(short player_index)
{
  long result = -1;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session)) {
    unsigned int absolute_index = (unsigned short)player_index;
    unsigned long player_valid_mask;
    const s_network_session_player *players;
    if (user_interface_session_get_membership(session, &player_valid_mask, &players)) {
      if (player_valid_mask & (1 << absolute_index))
        result = players[absolute_index].controller_index;
    }
  }
  return result;
}

e_session_game_mode user_interface_get_session_game_mode(void)
{
  int result = _session_game_mode_none;
  if (network_globals.initialized) {
    switch (game_mode()) {
    case _life_cycle_state_none:
    case _life_cycle_state_leaving:
    case _life_cycle_state_joining:
      result = _session_game_mode_none;
      break;
    case _life_cycle_state_pre_game:
    case _life_cycle_state_start_game:
      result = _session_game_mode_pregame;
      break;
    case _life_cycle_state_matchmaking_start:
    case _life_cycle_state_matchmaking_find_match_client:
    case _life_cycle_state_matchmaking_find_match:
    case _life_cycle_state_matchmaking_find_and_assemble_match:
    case _life_cycle_state_matchmaking_assemble_match:
    case _life_cycle_state_matchmaking_arbitration:
    case _life_cycle_state_matchmaking_select_host:
    case _life_cycle_state_matchmaking_prepare_map:
      result = _session_game_mode_matchmaking;
      break;
    case _life_cycle_state_in_game:
    case _life_cycle_state_end_game_write_stats:
    case _life_cycle_state_in_match:
    case _life_cycle_state_end_match_write_stats:
      result = _session_game_mode_ingame;
      break;
    case _life_cycle_state_post_match:
      result = _session_game_mode_postgame;
      break;
    default:
      // match: 0x483a08: without it a cmplwi 17 / bgtlr range check guards the life-cycle-state jump table
      __assume(0);
    }
  }
  return (e_session_game_mode)result;
}

static __forceinline bool user_interface_session_in_group_session(s_network_session **session)
{
  bool result = false;
  if (network_life_cycle_globals_get()->initialized) {
    s_network_session *current = (s_network_session *)network_life_cycle_globals_get()->manager.m_group_session;
    if (!((c_network_session *)current)->disconnected()) {
      if (session)
        *session = current;
      result = true;
    }
  }
  return result;
}

static __forceinline bool user_interface_session_peer_established(const s_network_session *session)
{
  bool result = false;
  switch (((const c_network_session *)session)->current_local_state()) {
  case _network_session_state_none:
  case _network_session_state_peer_creating:
  case _network_session_state_peer_joining:
  case _network_session_state_peer_join_abort:
    result = false;
    break;
  case _network_session_state_peer_established:
  case _network_session_state_peer_leaving:
  case _network_session_state_host_established:
  case _network_session_state_host_disband:
  case _network_session_state_host_handoff:
  case _network_session_state_host_reestablish:
  case _network_session_state_election:
    result = true;
    break;
  default:
    // match: 0x484c58: without it a cmplwi 10 / bgt range check guards the session-state jump table (every inlined caller)
    __assume(0);
  }
  return result;
}

namespace {
static __forceinline long network_life_cycle_get_state()
{
    long state = _life_cycle_state_none;
    if (network_life_cycle_globals_get()->initialized)
        state = network_life_cycle_globals_get()->manager.m_current_state;
    return state;
}
}

namespace {
static __forceinline e_campaign_difficulty_level network_life_cycle_session_get_campaign_difficulty()
{
  c_network_session *session = 0;
  e_campaign_difficulty_level difficulty = (e_campaign_difficulty_level)NONE;
  if (network_life_cycle_in_session(&session) && session->established()) {
    c_network_session_parameters *parameters = session->get_session_parameters();
    if (parameters->m_parameters.campaign_difficulty.get_allowed())
      difficulty = *parameters->m_parameters.campaign_difficulty.get();
  }
  return difficulty;
}
}
// @address 0x484620 ?user_interface_game_settings_get_campaign_difficulty@@YA?AW4e_campaign_difficulty_level@@XZ
e_campaign_difficulty_level user_interface_game_settings_get_campaign_difficulty()
{
  e_campaign_difficulty_level difficulty = network_life_cycle_session_get_campaign_difficulty();
  return difficulty;
}

bool user_interface_squad_in_or_after_countdown(void)
{
    long life_cycle_state = _life_cycle_state_none;
    long game_start_status = ((long)::user_interface_get_session_game_start_status(0, (unsigned long *)(0)));
    bool result = false;
    if (network_globals.initialized)
        life_cycle_state = network_life_cycle_get_state();
    if (game_start_status == _session_game_start_status_countdown)
        result = true;
    else if (life_cycle_state == _life_cycle_state_in_game || life_cycle_state == _life_cycle_state_start_game)
        result = true;
    return result;
}

long user_interface_session_player_get_player_index(const s_player_identifier *player_identifier)
{
  long player_index = -1;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session))
    player_index = ::user_interface_session_get_player_index(player_identifier, session);
  return player_index;
}

bool user_interface_interactive_session_is_group(void)
{
  bool result = false;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session))
    result = session->session_type() == _network_session_type_group;
  return result;
}

// @address 0x484a98 user_interface_interactive_session_is_squad
extern "C" bool user_interface_interactive_session_is_squad(void)
{
  bool result = false;
  c_network_session *session = 0;
  if (user_interface_session_try_and_get_session(&session))
    result = session->session_type() == _network_session_type_squad;
  return result;
}

// @address 0x484af8 user_interface_session_set_name
bool user_interface_session_set_name(const wchar_t *player_name, const wchar_t *squad_name)
{
  if (network_globals.initialized) {
    wchar_t machine_name[16];
    if (player_name)
      ustrnzcpy_inline(machine_name, player_name, 16);
    else
      usnzprintf(machine_name, 16, L"%S", "");
    wchar_t display_name[32];
    ustrnzcpy_inline(display_name, squad_name, 32);
    network_session_interface_set_player_and_session_names(machine_name, display_name);
    return true;
  }
  return false;
}

// @address 0x484c58 user_interface_get_squad_session
bool user_interface_get_squad_session(s_network_session **session)
{
  return user_interface_session_in_squad_session(session) && user_interface_session_peer_established(*session);
}

// @address 0x484cd8 user_interface_get_group_session
bool user_interface_get_group_session(s_network_session **session)
{
  return user_interface_session_in_group_session(session) && user_interface_session_peer_established(*session);
}

// @address 0x483ac0 ?user_interface_get_session_game_start_status@@YA?AW4e_session_game_start_status@@PAW4e_session_game_start_error@@PAK@Z
enum e_session_game_start_status user_interface_get_session_game_start_status(enum e_session_game_start_error * out_error,
        unsigned long * out_player_error_mask)
{
    long status = _session_game_start_status_none;
    long error = _session_game_start_error_none;
    long mode = user_interface_get_session_game_mode();
    unsigned long players = 0;
    s_network_session *current = 0;
    if (mode == _session_game_mode_none || !user_interface_get_squad_session(&current))
        status = _session_game_start_status_none;
    else if (mode != _session_game_mode_pregame)
        status = _session_game_start_status_not_pregame;
    else {
        const s_network_session_parameter_game_start_status *data = 0;
        c_network_session_parameters *parameters = ((c_network_session *)current)->get_session_parameters();
        if (parameters->m_parameters.game_start_status.get_allowed()) {
            data = parameters->m_parameters.game_start_status.get();
            status = data->game_start_status;
            error = data->game_start_error;
            players = data->player_error_mask;
            if (status == _session_game_start_status_ready && !((c_network_session *)current)->is_leader())
                status = _session_game_start_status_not_leader;
        }
    }
    if (((long *)out_error))
        *((long *)out_error) = error;
    if (out_player_error_mask)
        *out_player_error_mask = players;
    return (e_session_game_start_status)status;
}

// 0x46cd08
bool user_interface_squad_set_map(e_campaign_id campaign_id, e_map_id map_id)
{
  bool result = false;
  char scenario_path[256];
  levels_get_path(campaign_id, map_id, scenario_path, sizeof(scenario_path));
  if (scenario_path[0])
    result = network_squad_session_set_map(campaign_id, map_id, scenario_path);
  return result;
}

// @address 0x483e68 ?user_interface_session_parameters_are_valid_for_ui_game_mode@@YA_NPBVc_network_session_parameters@@@Z
bool user_interface_session_parameters_are_valid_for_ui_game_mode(class c_network_session_parameters const * session_parameters)
{
  bool valid = false;
  switch (*session_parameters->m_parameters.ui_game_mode.get())
  {
  case _gui_game_setup_mode_campaign:
    valid = session_parameters->parameters_valid(0x7ff80);
    break;
  case _gui_game_setup_mode_matchmaking:
    valid = session_parameters->parameters_valid(0xbfffc000000ui64);
    break;
  case _gui_game_setup_mode_multiplayer:
    valid = session_parameters->parameters_valid(0x182780);
    break;
  case _gui_game_setup_mode_theater:
    valid = session_parameters->parameters_valid(FLAG(_network_session_parameter_map) | FLAG(_network_session_parameter_saved_film) | FLAG(_network_session_parameter_saved_film_game_options));
    break;
  case _gui_game_setup_mode_mapeditor:
    valid = session_parameters->parameters_valid(0x182780);
    break;
  }
  return valid;
}

// @address 0x483f20 user_interface_session_can_new_user_join
// whether the local user user_index may take part: not while the squad refuses joins, not past the local player limit,
// and not while the user's slot is in state 1
bool user_interface_session_can_new_user_join(long user_index)
{
  bool result = true;
  long local_player_count = 0;
  s_network_session *session;
  if (user_interface_get_squad_session(&session)
      && network_session_get_join_refuse_reason((s_network_session_host_owner *)session) != _network_join_refuse_reason_none)
    result = false;
  if (result == true)
  {
    for (e_controller_index controller_index = first_controller();
      controller_index != k_no_controller;
      controller_index = next_controller(controller_index))
    {
      if (input_has_gamepad((short)controller_index))
      {
        if (g_controller_globals.controller[controller_index].m_user_index == user_index)
          break;
        local_player_count++;
        if (local_player_count > g_network_configuration.maximum_multiplayer_split_screen)
        {
          result = false;
          break;
        }
      }
    }
  }
  if (result == true)
  {
    if (user_index != -1)
      return session_interface_globals.users[user_index].user_state != _network_session_interface_user_state_exists;
  }
  return result;
}

static __forceinline long user_interface_session_controller_user_index(e_controller_index controller_index)
{
  return (short)g_controller_globals.controller[controller_index].m_user_index;
}

bool user_interface_squad_start_countdown_timer(e_controller_index controller_index, long countdown_timer,
    long accelerate_countdown_timer)
{
  long game_start_error;
  long game_start_status = ((long)::user_interface_get_session_game_start_status((e_session_game_start_error *)&game_start_error,
        (unsigned long *)(0)));
  long user_index = user_interface_session_controller_user_index(controller_index);
  bool result = false;
  if (user_index != -1) {
    if (game_start_status == _session_game_start_status_ready) {
      if (::network_life_cycle_squad_local_peer_is_leader()) {
        if (network_squad_session_set_countdown_timer(true, countdown_timer,
            _network_game_countdown_delayed_reason_none, user_index))
          result = true;
      }
    }
    else if (game_start_status == _session_game_start_status_countdown) {
      long current_timer = maximum(user_interface_squad_get_countdown_timer(), 0L);
      if (current_timer > accelerate_countdown_timer) {
        if (network_squad_session_set_countdown_timer(true, current_timer - 1,
            _network_game_countdown_delayed_reason_none, user_index))
          result = true;
      }
    }
  }
  return result;
}

bool user_interface_squad_stop_countdown_timer(e_controller_index controller_index, long countdown_timer,
    bool keep_countdown)
{
  bool result = false;
  long user_index = user_interface_session_controller_user_index(controller_index);
  if (user_index != -1 && network_squad_session_get_countdown_timer() != -1) {
    bool allowed = false;
    e_network_game_countdown_delayed_reason delayed_reason = _network_game_countdown_delayed_reason_none;
    bool delayed;
    if (::network_life_cycle_squad_local_peer_is_leader()) {
      allowed = true;
      delayed = false;
    }
    else if (((long)::user_interface_get_session_game_start_status(0, (unsigned long *)(0))) == _session_game_start_status_countdown) {
      allowed = true;
      delayed = true;
      delayed_reason = _network_game_countdown_delayed_reason_player;
    }
    if (allowed) {
      if (network_squad_session_set_countdown_timer(delayed, 6, delayed_reason, user_index))
        result = true;
    }
  }
  return result;
}

bool user_interface_get_interactive_session(c_network_session **session)
{
  bool result = false;
  long life_cycle_state = network_life_cycle_get_state();
  switch (life_cycle_state - 1) {
  case _life_cycle_state_pre_game - 1:
  case _life_cycle_state_start_game - 1:
  case _life_cycle_state_in_game - 1:
  case _life_cycle_state_end_game_write_stats - 1:
  case _life_cycle_state_matchmaking_start - 1:
  case _life_cycle_state_matchmaking_find_match_client - 1:
  case _life_cycle_state_matchmaking_find_match - 1:
  case _life_cycle_state_matchmaking_find_and_assemble_match - 1:
  case _life_cycle_state_matchmaking_assemble_match - 1:
  case _life_cycle_state_matchmaking_arbitration - 1:
  case _life_cycle_state_matchmaking_select_host - 1:
    result = network_life_cycle_in_squad_session(session);
    break;
  case _life_cycle_state_matchmaking_prepare_map - 1:
  case _life_cycle_state_in_match - 1:
  case _life_cycle_state_end_match_write_stats - 1:
  case _life_cycle_state_post_match - 1:
    result = network_life_cycle_in_group_session(session);
    break;
  case _life_cycle_state_leaving - 1:
  case _life_cycle_state_joining - 1:
  default:
    break;
  }
  return result;
}

// @address 0x484be8 user_interface_session_try_and_get_session
bool user_interface_session_try_and_get_session(c_network_session **session)
{
  return user_interface_get_interactive_session(session) && (*session)->established();
}

// @address 0x484d58 ?user_interface_session_get_player_index@@YAJPBUs_player_identifier@@PBVc_network_session@@@Z
long user_interface_session_get_player_index(struct s_player_identifier const * identifier,
    class c_network_session const * session)
{
  long result = -1;
  if (identifier && session && session->established()) {
    unsigned long valid_mask;
    const s_network_session_player *players;
    if (user_interface_session_get_membership(session, &valid_mask, &players)) {
      for (long index = 0; index < 16; index++) {
        if ((valid_mask & (1 << index))
            && player_identifier_compare(&players[index].player_identifier, identifier))
          result = index;
      }
    }
  }
  return result;
}

// @address 0x48fdc0 ?user_interface_set_desired_multiplayer_mode@@YAXW4e_network_session_class@@@Z

static __forceinline long user_interface_controller_get_next_controller(long controller_index)
{
  long next;
  switch (controller_index)
  {
  case k_no_controller: next = _controller0; break;
  case _controller0: next = _controller1; break;
  case _controller1: next = _controller2; break;
  case _controller2: next = _controller3; break;
  default: next = k_no_controller; break;
  }
  return next;
}

// @address 0x482060 user_interface_create_new_squad
extern "C" int user_interface_create_new_squad(int session_class)
{
  network_life_cycle_end();
  int result = ((int (*)(e_network_session_class))network_life_cycle_create_local_squad)((e_network_session_class)session_class);
  unsigned char created = (unsigned char)result;
  if (created != 0)
  {
    long controller = _controller0;
    do
    {
      const wchar_t *name = user_interface_controller_get_player_profile_name((e_controller_index)controller);
      if (name && wcslen(name))
      {
        user_interface_session_set_name(name, name);
        break;
      }
      long next_controller;
      switch (controller + 1)
      {
      case _controller0: next_controller = _controller0; break;
      case _controller1: next_controller = _controller1; break;
      case _controller2: next_controller = _controller2; break;
      case _controller3: next_controller = _controller3; break;
      default: next_controller = k_no_controller; break;
      }
      controller = next_controller;
    } while (controller != -1);
  }
  return result;
}

void user_interface_set_desired_multiplayer_mode(e_network_session_class desired_mode)
{
  for (long controller = user_interface_controller_get_next_controller(-1);
       controller != -1;
       controller = user_interface_controller_get_next_controller(controller))
  {
    const wchar_t *name = user_interface_controller_get_player_profile_name((e_controller_index)controller);
    if (name && wcslen(name))
    {
      user_interface_session_set_name(name, name);
      break;
    }
  }

  if (desired_mode == _network_session_class_offline)
  {
    ::user_interface_squad_set_start_mode(_network_game_start_mode_custom_game);
    if (::network_life_cycle_squad_local_peer_is_leader())
    {
      e_network_game_simulation_protocol protocol = _network_game_simulation_protocol_synchronous;
      if (network_squad_session_can_set_game_settings())
      {
        s_network_session *squad = 0;
        if (user_interface_session_in_squad_session(&squad))
          (&((c_network_session *)squad)->get_session_parameters()->m_parameters.simulation_protocol)->request_change(&protocol);
      }
    }
  }
  else if (desired_mode == _network_session_class_system_link)
  {
    ::user_interface_squad_set_start_mode(_network_game_start_mode_custom_game);
  }
  else if (desired_mode == _network_session_class_xbox_live)
  {
    ::user_interface_squad_set_start_mode(_network_game_start_mode_matchmaking);
  }
  else if (desired_mode == k_network_session_class_count)
  {
    ::user_interface_squad_set_start_mode(_network_game_start_mode_film);
  }
}

// @address 0x50d1c0 parse_xml_lobby_film_party_leader_requirement
bool parse_xml_lobby_film_party_leader_requirement(void *context, wchar_t *buffer, long buffer_length)
{
  bool success = false;
  if (user_interface_squad_exists()) {
    long player_index = network_squad_session_get_host_player_index();
    if (player_index != -1) {
      const s_player_configuration *player_data = user_interface_squad_get_player_data(player_index);
      if (player_data) {
        ustrnzcpy(buffer, player_data->host.name, buffer_length);
        success = true;
      }
    }
  }
  return success;
}

// @address 0x4a83d0 player_xuid_get

extern "C" unsigned __int64 player_xuid_get(const s_player_identifier *target_player_id)
{
  c_network_session *session = 0;
  unsigned __int64 result = 0;
  long player_index;
  if (user_interface_session_try_and_get_session(&session)) {
    player_index = ::user_interface_session_get_player_index(target_player_id, session);
    if (player_index != -1)
      result = user_interface_session_get_usable_player_xuid(player_index);
  }
  // match: 0x4a83d0: retain the existing compiler barrier across the optional XUID lookup.
  void _ReadWriteBarrier(void);
  _ReadWriteBarrier();
  if (result == 0) {
    c_data_iterator<player_datum> players;
    players.begin(tls_player_data());
    while (players.next()) {
      if (player_identifier_compare(&players.get_datum()->player_identifier, target_player_id)) {
        result = players.get_datum()->configuration.client.xuid;
        break;
      }
    }
  }
  return result;
}

// @address 0x483e18 user_interface_squad_set_multiplayer_map
extern "C" unsigned char user_interface_squad_set_multiplayer_map(const c_map_variant *variant)
{
  bool enabled = network_squad_session_get_session_class() == _network_session_class_xbox_live && !variant->m_built_in;
  return user_interface_squad_set_multiplayer_map_internal(variant, enabled);
}

static __forceinline bool user_interface_session_global_string(long id, c_static_wchar_string<1024> *text)
{
  bool result = false;
  text->m_string[0] = 0;
  const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
  if (globals && globals->ui_string_list.index != -1)
    result = string_list_get_interface_string(globals->ui_string_list.index, id, text);
  return result;
}

static __forceinline c_game_engine_base_variant *user_interface_session_game_writeable(c_game_variant *variant)
{
  ((c_game_engine_base_variant *)variant->m_variant_storage)->m_flags.set(_built_in_variant_bit, false);
  return (c_game_engine_base_variant *)variant->m_variant_storage;
}

// match: 0x484f00: calling the converter directly merges the two map description buffers and shrinks the frame by 0x100.
static __forceinline void user_interface_session_description_to_utf8(const wchar_t *source, char *destination)
{
  wchar_string_to_utf8_string(source, destination, 128, 0);
}
static __forceinline void user_interface_session_map_description(c_map_variant *variant, const wchar_t *text)
{
  char description[128];
  user_interface_session_description_to_utf8(text, description);
  memset(variant->m_metadata.description, 0, sizeof(variant->m_metadata.description));
  strncpy(variant->m_metadata.description, description, 128);
  variant->m_metadata.description[127] = 0;
  variant->m_built_in = false;
}
extern "C"
{
  // @address 0x1700 k_user_interface_session_source_file
  const char k_user_interface_session_source_file[] = "..\\interface\\user_interface_session.cpp";
}

static __forceinline void user_interface_session_post_verification_error(long error)
{
  g_gui_error_manager.post_error_with_custom_message(error, 0, 0, k_any_controller, false, true);
}

// @address 0x484f00 user_interface_session_string_verify_update
extern "C" void user_interface_session_string_verify_update()
{
  e_gui_game_mode mode = ::network_life_cycle_squad_session_get_ui_game_mode();
  const s_gui_game_setup_storage *preferences = global_preferences_get_game_setup_storage();
  for (long index = 0; index < 3; index++)
  {
    s_user_interface_content_globals::s_task_slot &task_slot = g_ui_session_globals.tasks[index];
    c_string_verify_task *task = &task_slot.task;
    if (task_slot.state == 2 && !task->busy())
    {
      const c_static_wchar_string<16> *name = &task_slot.name;
      const c_static_wchar_string<128> *description = &task_slot.description;
      if ((name->length() && wcsncmp(name->m_string, task->m_strings_to_verify[0], 16)) ||
          (static_cast<long>(content_item_get_string_length(reinterpret_cast<const unsigned short *>(description->m_string))) &&
           wcsncmp(description->m_string, task->m_strings_to_verify[1], 128)))
      {
        task_slot.state = 1;
      }
      else
      {
        c_static_wchar_string<1024> text;
        bool name_valid = !task_slot.name.length() || task->m_results[0];
        bool description_valid =
            !static_cast<long>(content_item_get_string_length(reinterpret_cast<const unsigned short *>(task_slot.description.m_string))) ||
            task->m_results[1];
        if (index == 0)
        {
          bool error_posted = false;
          const c_game_variant *source =
              mode == _gui_game_setup_mode_multiplayer ? &preferences->multiplayer.game_variant_settings.variant : 0;
          if (source)
          {
            c_game_variant variant;
            variant.copy_from_and_validate(source);
            if (name_valid)
              gui_screen_game_options_set_variant_name(user_interface_session_game_writeable(&variant),
                  task_slot.name.m_string);
            else
            {
              user_interface_session_post_verification_error(_string_id_gui_alert__network_string_failed_game_variant_name);
              error_posted = true;
              if (user_interface_session_global_string(_string_id_gui__game_variant_name_invalid, &text))
              {
                gui_screen_game_options_set_variant_name(user_interface_session_game_writeable(&variant),
                    text.m_string);
                name_valid = true;
              }
            }
            char description[128];
            if (description_valid)
            {
              wchar_string_to_utf8_string(task_slot.description.m_string, description, 128, 0);
              game_engine_base_variant_set_description(user_interface_session_game_writeable(&variant), description);
            }
            else
            {
              if (!error_posted)
                user_interface_session_post_verification_error(_string_id_gui_alert__network_string_failed_game_variant_description);
              if (user_interface_session_global_string(_string_id_gui__game_variant_description_invalid, &text))
              {
                wchar_string_to_utf8_string(text.m_string, description, 128, 0);
                game_engine_base_variant_set_description(user_interface_session_game_writeable(&variant), description);
                description_valid = true;
              }
            }
            if (name_valid || description_valid)
              user_interface_squad_set_game_variant_internal(&variant, false);
          }
        }
        else if (index == 1)
        {
          bool error_posted = false;
          const c_map_variant *source =
              mode == _gui_game_setup_mode_multiplayer ? &preferences->multiplayer.map_variant_settings.map_variant :
              mode == _gui_game_setup_mode_mapeditor ? &preferences->mapeditor.map_variant_settings.map_variant : 0;
          if (source)
          {
            c_map_variant variant;
            source->save_to(&variant);
            if (name_valid)
              game_engine_set_map_info_name(&variant.m_metadata, task_slot.name.m_string);
            else
            {
              user_interface_session_post_verification_error(_string_id_gui_alert__network_string_failed_map_variant_name);
              error_posted = true;
              if (user_interface_session_global_string(_string_id_gui__map_variant_name_invalid, &text))
              {
                game_engine_set_map_info_name(&variant.m_metadata, text.m_string);
                name_valid = true;
              }
            }
            if (description_valid)
            {
              user_interface_session_map_description(&variant, task_slot.description.m_string);
            }
            else
            {
              if (!error_posted)
                user_interface_session_post_verification_error(_string_id_gui_alert__network_string_failed_map_variant_description);
              if (user_interface_session_global_string(_string_id_gui__map_variant_description_invalid, &text))
              {
                user_interface_session_map_description(&variant, text.m_string);
                description_valid = true;
              }
            }
            if (name_valid || description_valid)
              user_interface_squad_set_multiplayer_map_internal(&variant, false);
          }
        }
        else if (index == 2)
        {
          const s_saved_film_description *source = ::user_interface_game_settings_get_film();
          if (source)
          {
            s_saved_film_description film = *source;
            if (name_valid)
            {
              memset(film.film_name, 0, sizeof(film.film_name));
              ustrnzcpy(film.film_name, task_slot.name.m_string, 16);
            }
            else
            {
              user_interface_session_post_verification_error(_string_id_gui_alert__network_string_failed_film_name);
              if (user_interface_session_global_string(_string_id_gui__film_name_invalid, &text))
              {
                memset(film.film_name, 0, sizeof(film.film_name));
                ustrnzcpy(film.film_name, text.m_string, 128);
                name_valid = true;
              }
            }
            if (name_valid)
              user_interface_squad_set_film_internal(&film, false);
          }
        }
        task_slot.state = 0;
      }
    }
    if (task_slot.state == 1 && !task->busy())
    {
      const wchar_t *strings[2] = { task_slot.name.m_string, task_slot.description.m_string };
      string_verify_task_initialize(task, get_current_language(), strings, 2);
      if (overlapped_task_start_internal(task, k_user_interface_session_source_file, 3218))
        task_slot.state = 2;
    }
  }
}

// @address 0x484048 user_interface_squad_set_game_variant_internal
extern "C" bool user_interface_squad_set_game_variant_internal(const c_game_variant *source, bool needs_verification)
{
  bool result;
  if (source)
  {
    c_game_variant variant;
    result = true;
    variant.copy_from_and_validate(source);
    if (needs_verification)
    {
      if (online_is_connected_to_live())
      {
        c_static_wchar_string<1024> description;
        result = false;
        c_static_wchar_string<1024> name;
        if (user_interface_session_global_string(_string_id_gui__game_variant_name_verifying, &name) &&
            user_interface_session_global_string(_string_id_gui__game_variant_description_verifying, &description))
        {
          g_ui_session_globals.tasks[0].name.set(
              ((const c_game_engine_base_variant *)source->m_variant_storage)->m_metadata.display_name);
          ::utf8_string_to_wchar_string((utf8 const *)((const c_game_engine_base_variant *)source->m_variant_storage)->m_metadata.description,
        g_ui_session_globals.tasks[0].description.m_string,
        128,
        (long *)(0));
          gui_screen_game_options_set_variant_name(user_interface_session_game_writeable(&variant), name.m_string);
          char utf8_description[128];
          wchar_string_to_utf8_string(description.m_string, utf8_description, 128, 0);
          game_engine_base_variant_set_description(user_interface_session_game_writeable(&variant), utf8_description);
          result = true;
          g_ui_session_globals.tasks[0].state = 1;
        }
      }
      else
      {
        e_game_engine_type type = (e_game_engine_type)source->m_game_engine_index;
        if (game_engine_tag_defined_variant_get_default_variant_count(type) > 0)
          game_engine_tag_defined_variant_get_built_in_variant(type, 0, &variant);
        else
          build_default_game_variant(&variant, type);
        result = network_squad_session_set_game_variant(&variant);
      }
    }
    if (result)
      result = network_squad_session_set_game_variant(&variant);
  }
  else
    result = network_squad_session_set_game_variant(0);
  return result;
}

// @address 0x484238 user_interface_squad_set_game_variant
extern "C" bool user_interface_squad_set_game_variant(const c_game_variant *variant)
{
  bool enabled = network_squad_session_get_session_class() == _network_session_class_xbox_live &&
                 !(((const c_game_engine_base_variant *)variant->m_variant_storage)->m_flags.test(_built_in_variant_bit));
  return user_interface_squad_set_game_variant_internal(variant, enabled);
}
// @address 0x483c40 user_interface_squad_set_multiplayer_map_internal
extern "C" unsigned char user_interface_squad_set_multiplayer_map_internal(const c_map_variant *source, bool needs_verification)
{
  char utf8_description[128];
  char scenario_path[256];
  bool ready = true;
  c_map_variant variant;
  source->save_to(&variant);
  if (needs_verification)
  {
    ready = false;
    if (online_is_connected_to_live())
    {
      c_static_wchar_string<1024> description;
      c_static_wchar_string<1024> name;
      if (user_interface_session_global_string(_string_id_gui__map_variant_name_verifying, &name) &&
          user_interface_session_global_string(_string_id_gui__map_variant_description_verifying, &description))
      {
        g_ui_session_globals.tasks[1].name.set(source->m_metadata.display_name);
        ::utf8_string_to_wchar_string((utf8 const *)source->m_metadata.description,
        g_ui_session_globals.tasks[1].description.m_string,
        128,
        (long *)(0));
        game_engine_set_map_info_name(&variant.m_metadata, name.m_string);
        wchar_string_to_utf8_string(description.m_string, utf8_description, 128, 0);
        memset(variant.m_metadata.description, 0, sizeof(variant.m_metadata.description));
        strncpy(variant.m_metadata.description, utf8_description, 128);
        variant.m_metadata.description[127] = 0;
        variant.m_built_in = false;
        g_ui_session_globals.tasks[1].state = 1;
        ready = true;
      }
    }
    else
    {
      variant.create_default(source->m_map_id);
      ready = true;
    }
  }
  unsigned char result;
  if (ready)
  {
    result = 0;
    levels_get_path(_campaign_id_none, variant.map_id, scenario_path, sizeof(scenario_path));
    if (scenario_path[0])
    {
      bool map_set = network_squad_session_set_map(_campaign_id_none, variant.m_map_id, scenario_path);
      result = network_squad_session_set_map_variant(&variant) & map_set;
    }
  }
  else
    result = ready;
  return result;
}

// @address 0x484288 user_interface_squad_set_film_internal
extern "C" bool user_interface_squad_set_film_internal(const s_saved_film_description *description, bool needs_verification)
{
  bool result = false;
  bool valid = true;
  if (description->category != _saved_film_category_none)
  {
    if (description->category == _saved_film_category_invalid)
      valid = false;
    else if (description->controller_index != -1)
      valid = saved_film_manager_film_valid(description->controller_index, description->film_path);
  }
  s_saved_film_description film;
  if (valid)
  {
    result = true;
    film = *description;
    if (needs_verification)
    {
      result = false;
      if (online_is_connected_to_live())
      {
        c_static_wchar_string<1024> name;
        if (user_interface_session_global_string(_string_id_gui__film_name_verifying, &name))
        {
          g_ui_session_globals.tasks[2].name.set(description->film_name);
          g_ui_session_globals.tasks[2].description.set(L"");
          memset(film.film_name, 0, sizeof(film.film_name));
          ustrnzcpy(film.film_name, name.m_string, 128);
          g_ui_session_globals.tasks[2].state = 1;
          result = true;
        }
      }
    }
    if (result)
    {
      result = false;
      if (network_squad_session_set_film(&film))
      {
        session_interface_globals.saved_film = film;
        unsigned long now = network_time_get();
        session_interface_globals.film_reset_time = now;
        result = true;
      }
    }
  }
  if (!result)
  {
    memset(&film, 0, sizeof(film));
    film.difficulty = _campaign_difficulty_level_normal;
    film.controller_index = -1;
    film.category = valid ? _saved_film_category_none : _saved_film_category_invalid;
    return network_squad_session_set_film(&film);
  }
  return result;
}

bool (c_network_session::*user_interface_session_leaving_session_ref())(void) const
{
  return &c_network_session::leaving_session;
}

// @address 0x4823f8 ?user_interface_remote_squad_contains_local_peer@@YA_NPBUs_network_squad_status_data@@@Z
bool user_interface_remote_squad_contains_local_peer(const s_network_squad_status_data *game_data)
{
    bool result = false;
    if (game_data)
    {
        for (long player_index = 0; player_index < game_data->game_details.player_count && !result; player_index++)
        {
            const s_player_information *player = &game_data->game_details.players[player_index];
            for (e_controller_index index = first_controller(); index != k_no_controller && !result;
                index = next_controller(index))
            {
                const c_controller_interface *controller = (const c_controller_interface *)&g_controller_globals.controller[index];
                if (controller_in_use(controller))
                {
                    s_player_identifier identifier;
                    result = player_identifier_compare(&player->identifier, controller->get_player_identifier(&identifier));
                }
            }
        }
    }
    return result;
}

__forceinline s_user_interface_content_globals::s_user_interface_content_globals()
{
}

// @address 0x119af44 g_ui_session_globals
extern "C" {
s_user_interface_content_globals g_ui_session_globals;
}

