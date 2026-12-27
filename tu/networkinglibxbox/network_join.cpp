// networkinglibxbox/network_join.obj: from the records 0x8d9c8 0x90988 0x913e0 0x92850 0x928b0 0x929e8 0x92a18 0x406d00 0x406df8 0x406fc0 0x407250 0x4073d8 0x407670 0x4079e8 0x407b58 0x407c18
// @flags /TP /O2

#include <string.h>
#include "networking/logic/logic_qos_reply_manager.h"
#include "networking/session/network_session_parameters.h"
#include "networking/session/network_session.h"
#include "networking/session/network_session_join_services.h"
#include "cseries/crt_xdk.h"
#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/online/online_nat_types.h"
#include "networking/online/online_constants.h"
#include "networking/online/managed_session_status_flags.h"
#include "cseries/cseries_types.h"
#include "cseries/cseries.h"
#include <stdlib.h>
#include "saved_games/content_catalogue_types.h"
#include "interface/user_interface.h"
#include "networking/logic/network_join.h"
#include "networking/logic/network_life_cycle.h"
#include "networking/online/online_xenon.h"
#include "networking/session/network_managed_session.h"
#include "networking/transport/transport_address.h"
#include "networking/transport/transport_security.h"
#include "interface/user_interface_networking.h"
#include "networking/messages/network_message_type_collection.h"
#include "networking/session/network_session_types.h"
#include "networking/logic/life_cycle/life_cycle_manager.h"
#include "networking/session/network_session_class.h"
#include "networking/transport/transport_security_types.h"
#include "networking/session/network_session_remote_join_types.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include "networking/transport/transport_platform_types.h"
#include "networking/logic/network_join_dependencies.h"
#include "networking/online/online_managed_session_types.h"
#include "networking/session/network_session_membership.h"
#include "networking/logic/network_join_queue_types.h"
#include "networking/logic/life_cycle/life_cycle_globals_types.h"
#include "main/levels_globals.h"
#include "interface/controller_types.h"
#include "interface/controller_inline.h"
#include "networking/messages/network_messages_session_protocol.h"
#include "networking/messages/network_message_gateway.h"
#include "networking/session/network_session_join_request_types.h"
#include "networking/session/network_session_parameter_observer.h"
#include "networking/network_configuration_types.h"
#include "networking/network_configuration.h"
#include <ppcintrinsics.h>
#include "networking/session/network_session_manager.h"
#include "networking/session/network_session_manager_globals.h"
#include "networking/network_time_types.h"
#include "networking/session/network_session_peer_state_types.h"

#pragma pack(push, 4)
enum e_network_session_class;
struct s_transport_session_description;
enum e_transport_platform;
struct s_matchmaking_gather_party_properties;
class c_network_session;
struct s_transport_secure_identifier;
enum e_matchmaking_desirability_result;
struct s_matchmaking_gather_party_properties;
struct s_matchmaking_search_party_properties;
#pragma pack(pop)
class c_network_session_membership;
class c_network_message_gateway;
struct s_network_session_join_request_payload;



enum e_network_join_online_title_flags { _network_join_online_title_flag_none = 0 };

static __forceinline bool network_join_session_established(const c_network_session *session)
{
  return (unsigned long)session->m_local_state >= _network_session_state_peer_established && (unsigned long)session->m_local_state < _network_session_state_election;
}
static __forceinline bool network_join_session_disconnected(const c_network_session *session)
{
  return session->m_local_state == _network_session_state_none;
}
static __forceinline void network_join_session_disconnect(c_network_session *session)
{
  if (!network_join_session_disconnected(session)) {
    session->m_disconnection_policy = _network_session_disconnection_allow;
    session->disconnect();
  }
}
static __forceinline bool network_join_session_all_players_present(const c_network_session *session)
{
  bool result = false;
  if (network_join_session_established(session))
    result = session->m_session_membership.m_shared_network_membership.peers[session->m_session_membership.m_local_peer_index].peer_connection_state == _network_session_peer_state_established;
  return result;
}
// @address 0x82c160 ?g_network_join_data@@3Us_networking_join_data@@A
s_networking_join_data g_network_join_data = { 0, _join_local_state_none, _life_cycle_join_result_none };
static __forceinline c_network_session *network_life_cycle_get_squad_session(void)
{
  c_network_session *result = 0;
  if (online_presence_life_cycle_globals().initialized)
    result = online_presence_life_cycle_globals().manager.m_active_squad_session;
  return result;
}
static __forceinline long game_type_get(void)
{
  return g_network_join_data.local_join_result;
}

// @address 0x9d950 network_join_get_squad_join_result
long network_join_get_squad_join_result(void)
{
  long result = _life_cycle_join_result_none;
  c_network_session *session;
  if (!online_presence_life_cycle_globals().initialized
      || (session = online_presence_life_cycle_globals().manager.m_active_squad_session) == 0
      || session->m_local_state == _network_session_state_none
      || game_type_get() != 0)
    return game_type_get();
  if (network_join_session_established(session)) {
    const c_network_session_parameters *parameters = session->get_session_parameters();
    if (session->is_leader() && parameters->m_parameters.requested_remote_join_data.get_allowed())
      return parameters->m_parameters.requested_remote_join_data.get()->join_result;
    if (parameters->m_parameters.remote_join_data.get_allowed()) {
      const s_network_session_remote_session_join_data *value = parameters->m_parameters.remote_join_data.get();
      if (value->join_to == _join_type_squad && value->join_result == _life_cycle_join_result_in_progress)
        result = _life_cycle_join_result_in_progress;
    }
  }
  return result;
}

// @address 0xa0878 ?network_join_is_join_to_squad_in_progress@@YA_NXZ
bool network_join_is_join_to_squad_in_progress(void)
{
  c_network_session *session = 0;
  if (online_presence_life_cycle_globals().initialized)
    session = online_presence_life_cycle_globals().manager.m_target_session;
  return session->m_local_state != _network_session_state_none && session->m_session_type == _network_session_type_squad;
}

extern "C" {
// @address 0x26878 g_group_creation_contexts
// @rdata 0x82026878..0x82026888
const s_online_context g_group_creation_contexts[2] = { { _online_context_id_game_mode, _online_context_value_game_mode_non_matchmaking }, { _online_context_id_game_type, _online_context_value_game_type_standard } };
// @rdata-end
// @address 0x75a7ac g_squad_creation_contexts
s_online_context g_squad_creation_contexts[2] = { { _online_context_id_game_mode, _online_context_value_game_mode_non_matchmaking }, { _online_context_id_game_type, _online_context_value_game_type_standard } };
}
static __forceinline unsigned long network_join_time_get();
static __forceinline long network_join_time_since(unsigned long);
static __forceinline c_network_session *network_join_get_squad_session_for_join();
static __forceinline c_network_session *network_join_get_group_session_for_join();
static __forceinline c_network_session *network_join_get_target_session_for_join()
{
  c_network_session *result = 0;
  if (online_presence_life_cycle_globals().initialized) result = online_presence_life_cycle_globals().manager.m_target_session;
  return result;
}
static __forceinline bool network_join_alpha_allowed()
{
  bool result = false;
  if (!g_user_interface_is_alpha || g_eula_accepted) result = true;
  return result;
}
static __forceinline bool network_join_online_title_flag(long flag)
{
  unsigned char result = (g_logic_qos_reply_manager_globals.live_service_qos.flags.bits >> flag) & 1;
  if (result) return true;
  return false;
}
static __forceinline bool network_join_online_title_connected()
{
  bool result = network_join_online_title_flag(_live_service_qos_manager_qos_completed_bit) || network_join_online_title_flag(_live_service_qos_manager_qos_failed_bit);
  return result;
}
static __forceinline bool network_join_managed_session_created(long index)
{
  network_join_managed_session_status status;
  return managed_session_get_status(&status, index)->test(_managed_session_creation_succeeded_bit);
}
static __forceinline void network_join_leave_squad(c_network_session *session)
{
  s_network_life_cycle_globals *globals = &online_presence_life_cycle_globals();
  session->leave_session();
  if (globals->manager.m_current_state != _life_cycle_state_joining)
    globals->manager.enter_joining_state();
}
static __forceinline void network_join_swap_squad_sessions()
{
  if (online_presence_life_cycle_globals().initialized) {
    c_network_session *session = online_presence_life_cycle_globals().manager.m_active_squad_session;
    online_presence_life_cycle_globals().manager.m_active_squad_session = online_presence_life_cycle_globals().manager.m_target_session;
    online_presence_life_cycle_globals().manager.m_target_session = session;
  }
}
static __forceinline void network_join_swap_group_sessions()
{
  if (online_presence_life_cycle_globals().initialized) {
    c_network_session *session = online_presence_life_cycle_globals().manager.m_group_session;
    online_presence_life_cycle_globals().manager.m_group_session = online_presence_life_cycle_globals().manager.m_target_session;
    online_presence_life_cycle_globals().manager.m_target_session = session;
  }
}

// @address 0xa12d0 ?network_join_update@@YAXXZ
void network_join_update()
{
  s_networking_join_data *data = &g_network_join_data;
  c_network_session_parameters *squad_parameters = 0;
  const s_network_session_remote_session_join_data *squad_host_join_data = 0;
  const s_network_session_remote_session_join_data *squad_requested_join_data = 0;
  c_network_session_parameters *group_parameters = 0;
  const s_network_session_remote_session_join_data *group_host_join_data = 0;
  bool join_disabled = network_join_is_busy() != 0;
  data->disable_joins = join_disabled;
  c_network_session *squad_session = network_join_get_squad_session_for_join();
  c_network_session *group_session = network_join_get_group_session_for_join();
  c_network_session *target_session = network_join_get_target_session_for_join();

  if (network_join_session_established(squad_session)) {
    squad_parameters = squad_session->get_session_parameters();
    if (squad_parameters->m_parameters.remote_join_data.get_allowed())
      squad_host_join_data = squad_parameters->m_parameters.remote_join_data.get();
    if (squad_session->is_host() && squad_parameters->m_parameters.requested_remote_join_data.get_allowed())
      squad_requested_join_data = squad_parameters->m_parameters.requested_remote_join_data.get();
  }
  if (network_join_session_established(group_session)) {
    group_parameters = group_session->get_session_parameters();
    if (group_parameters->m_parameters.remote_join_data.get_allowed())
      group_host_join_data = group_parameters->m_parameters.remote_join_data.get();
  }
  bool can_start_join = data->local_join_state == _join_local_state_none
    && (!squad_host_join_data || squad_host_join_data->join_state == _join_remote_state_none)
    && (!group_host_join_data || group_host_join_data->join_state == _join_remote_state_none)
    && (network_join_session_disconnected(target_session) || data->request_leave_group);
  if (join_disabled || get_alpha_is_locked_down() || !network_join_alpha_allowed())
    can_start_join = false;
  if (can_start_join && online_is_connected_to_live()) {
    if (!network_join_online_title_connected())
      can_start_join = false;
  }
  if (can_start_join) {
    target_session->m_join_refuse_reason = _network_join_refuse_reason_none;
    data->client_already_joining = false;
    data->timeout_start_time = 0;
    if (data->request_leave_group) {
      if (group_parameters) {
        s_network_session_remote_session_join_data new_join_data;
        memset(&new_join_data, 0, sizeof(new_join_data));
        new_join_data.join_state = _join_remote_state_leave_group;
        new_join_data.join_target = data->requested_group_to_leave;
        new_join_data.join_result = _life_cycle_join_result_none;
        group_parameters->m_parameters.remote_join_data.set(&new_join_data);
        if (data->requested_group_to_leave == _join_destination_group) {
          if (network_join_session_established(target_session) && target_session->is_host())
            target_session->get_session_parameters()->m_parameters.remote_join_data.set(&new_join_data);
        }
        group_host_join_data = group_parameters->m_parameters.remote_join_data.get();
        data->timeout_start_time = network_join_time_get();
        data->group_join_result = _life_cycle_join_result_in_progress;
      }
      data->request_leave_group = false;
    } else if (data->queued_squad_join.join_nonce != 0) {
      if (!user_interface_networking_xbox_guide_was_active_recently() &&
          ::managed_session_can_create_session(data->queued_squad_join.session_class))
      {
        data->local_join_state = _join_local_state_start_join_squad;
        data->local_join_result = _life_cycle_join_result_in_progress;
      }
    } else if (squad_requested_join_data && squad_requested_join_data->join_nonce != 0) {
      if (!user_interface_networking_xbox_guide_was_active_recently() && ::managed_session_can_create_session(squad_requested_join_data->session_class)
          && network_join_session_established(squad_session) && squad_session->m_session_membership.m_shared_network_membership.player_count > 0) {
        if (network_join_managed_session_created(squad_session->m_managed_session_index)) {
          s_network_session_remote_session_join_data new_join_data = *squad_requested_join_data;
          new_join_data.join_state = _join_remote_state_party_start_join;
          new_join_data.join_from = _join_type_squad;
          new_join_data.join_to = _join_type_squad;
          new_join_data.join_target = _join_destination_target;
          new_join_data.join_result = _life_cycle_join_result_in_progress;
          squad_parameters->m_parameters.remote_join_data.set(&new_join_data);
          squad_host_join_data = squad_parameters->m_parameters.remote_join_data.get();
          memset(&new_join_data, 0, sizeof(new_join_data));
          new_join_data.join_result = _life_cycle_join_result_in_progress;
          squad_parameters->m_parameters.requested_remote_join_data.set(&new_join_data);
          data->local_join_result = _life_cycle_join_result_none;
        }
      }
    } else if (data->request_join_squad_to_group) {
      s_network_session_remote_session_join_data new_join_data = data->requested_group_join;
      if (!network_join_session_disconnected(squad_session) && squad_session->is_host()) {
        new_join_data.join_state = _join_remote_state_party_start_join;
        new_join_data.join_from = _join_type_squad;
        new_join_data.join_to = _join_type_group;
        new_join_data.join_target = _join_destination_group;
        new_join_data.join_result = _life_cycle_join_result_in_progress;
        squad_parameters->m_parameters.remote_join_data.set(&new_join_data);
        squad_host_join_data = squad_parameters->m_parameters.remote_join_data.get();
        data->group_join_result = _life_cycle_join_result_in_progress;
        data->local_join_result = _life_cycle_join_result_none;
      } else {
        data->group_join_result = _life_cycle_join_result_none;
      }
      memset(&data->requested_group_join, 0, sizeof(data->requested_group_join));
      data->request_join_squad_to_group = false;
    } else if (data->request_join_squad_to_target_group) {
      s_network_session_remote_session_join_data new_join_data = data->requested_group_join;
      if (!network_join_session_disconnected(squad_session) && squad_session->is_host()) {
        new_join_data.join_state = _join_remote_state_party_start_join;
        new_join_data.join_from = _join_type_squad;
        new_join_data.join_to = _join_type_group;
        new_join_data.join_target = _join_destination_target;
        new_join_data.join_result = _life_cycle_join_result_in_progress;
        squad_parameters->m_parameters.remote_join_data.set(&new_join_data);
        squad_host_join_data = squad_parameters->m_parameters.remote_join_data.get();
        data->group_join_result = _life_cycle_join_result_in_progress;
        data->local_join_result = _life_cycle_join_result_none;
      }
      memset(&data->requested_group_join, 0, sizeof(data->requested_group_join));
      data->request_join_squad_to_target_group = false;
    } else if (data->request_join_group_to_group) {
      s_network_session_remote_session_join_data new_join_data = data->requested_group_join;
      if (!network_join_session_disconnected(group_session)) {
        new_join_data.join_state = _join_remote_state_party_start_join;
        new_join_data.join_from = _join_type_group;
        new_join_data.join_to = _join_type_group;
        new_join_data.join_target = _join_destination_target;
        new_join_data.join_result = _life_cycle_join_result_in_progress;
        group_parameters->m_parameters.remote_join_data.set(&new_join_data);
        group_host_join_data = group_parameters->m_parameters.remote_join_data.get();
        data->group_join_result = _life_cycle_join_result_in_progress;
      }
      memset(&data->requested_group_join, 0, sizeof(data->requested_group_join));
      data->request_join_group_to_group = false;
    } else if (data->join_queue_entry_count != 0 && (data->join_queue_mode == _network_join_open_to_join_squad || data->join_queue_mode == _network_join_process_queued_group_joins)) {
      data->local_join_state = _join_local_state_processing_join_to_us;
    }
  }

  if (data->local_join_state != _join_local_state_none) {
    switch (data->local_join_state) {
    case _join_local_state_start_join_squad: {
      bool online = data->queued_squad_join.session_class == _network_session_class_xbox_live;
      c_flags<e_session_creation_flags, unsigned char, 4> flags;
      network_join_session_disconnect(target_session);
      target_session->m_session_type = _network_session_type_squad;
      flags.set(_session_creation_master_bit, true);
      flags.set(_session_creation_uses_presence_bit, online);
      target_session->join_remote_session(flags, data->queued_squad_join.session_class,
        (e_transport_platform)data->queued_squad_join.platform,
        &data->queued_squad_join.session_id, &data->queued_squad_join.session_key, &data->queued_squad_join.host_secure_address,
        data->queued_squad_join.join_nonce, 0, 0, g_group_creation_contexts, 2, data->queued_squad_join.join_to_public_slots);
      data->local_join_state = _join_local_state_joining_squad;
      memset(&data->queued_squad_join, 0, sizeof(data->queued_squad_join));
      break;
    }
    case _join_local_state_joining_squad:
      if (network_join_session_disconnected(target_session)) {
        data->local_join_result = (unsigned long)target_session->m_join_refuse_reason <= _network_join_refuse_reason_user_content_not_permitted
          ? network_join_map_refuse_reason_to_join_result(true, 0, target_session->m_join_refuse_reason) : _life_cycle_join_result_generic_error;
        data->local_join_state = _join_local_state_none;
      } else if (target_session->ready_for_remote_peers_to_join()) {
        if (network_join_session_established(squad_session))
          network_join_leave_squad(squad_session);
        else
          network_join_swap_squad_sessions();
        data->local_join_state = _join_local_state_leaving_old_squad;
      }
      break;
    case _join_local_state_leaving_old_squad:
      if (network_join_session_disconnected(target_session)) {
        data->local_join_result = _life_cycle_join_result_none;
        data->local_join_state = _join_local_state_none;
      }
      break;
    case _join_local_state_processing_join_to_us:
      if (!network_join_process_joins_from_queue()) data->local_join_state = _join_local_state_none;
      break;
    }
  } else {
    c_network_session *source_session = 0;
    c_network_session_parameters *source_parameters = 0;
    const s_network_session_remote_session_join_data *active_join_data = 0;
    c_network_session *destination_session = 0;
    if (squad_host_join_data && squad_host_join_data->join_state != _join_remote_state_none) {
      source_session = squad_session;
      source_parameters = squad_parameters;
      active_join_data = squad_host_join_data;
    } else if (group_host_join_data && group_host_join_data->join_state != _join_remote_state_none) {
      source_session = group_session;
      source_parameters = group_parameters;
      active_join_data = group_host_join_data;
    }
    if (active_join_data) {
      long new_join_state = active_join_data->join_state;
      long new_join_result = active_join_data->join_result;
      if (active_join_data->join_target == _join_destination_target)
        destination_session = target_session;
      else
        destination_session = group_session;
      switch (active_join_data->join_state) {
      case _join_remote_state_party_start_join:
        data->client_already_joining = false;
        data->timeout_start_time = 0;
        if (source_session->is_host()) {
          const s_online_context *contexts;
          if (active_join_data->join_to == _join_type_squad) {
            destination_session->m_session_type = _network_session_type_squad;
            contexts = g_group_creation_contexts;
          } else {
            destination_session->m_session_type = _network_session_type_group;
            contexts = g_squad_creation_contexts;
            const s_network_session_matchmaking_hopper *hopper = source_parameters->m_parameters.matchmaking_hopper.get();
            long game_mode = online_constant_get_game_mode_by_xlast_index(hopper->xlast_index);
            long game_type = online_constant_get_game_type(hopper->is_ranked);
            g_squad_creation_contexts[0].value = game_mode;
            g_squad_creation_contexts[1].value = game_type;
          }
          network_join_session_disconnect(destination_session);
          if (active_join_data->join_nonce == 0) {
            c_flags<e_session_creation_flags, unsigned char, 4> flags;
            bool squad = active_join_data->join_to == _join_type_squad;
            bool group = active_join_data->join_to == _join_type_group;
            flags.set(_session_creation_master_bit, squad);
            flags.set(_session_creation_uses_presence_bit, squad);
            flags.set(_session_creation_uses_arbitration_bit, group);
            flags.set(_session_creation_uses_matchmaking_bit, group);
            destination_session->create_host_session(flags, _network_session_class_xbox_live, _transport_platform_xenon,
              &source_session->m_session_membership, contexts, 2);
            data->timeout_start_time = network_join_time_get();
          } else {
            c_flags<e_session_creation_flags, unsigned char, 4> flags;
            bool squad = active_join_data->join_to == _join_type_squad;
            bool group = active_join_data->join_to == _join_type_group;
            flags.set(_session_creation_master_bit, squad);
            flags.set(_session_creation_uses_presence_bit, squad);
            flags.set(_session_creation_uses_arbitration_bit, group);
            flags.set(_session_creation_uses_matchmaking_bit, group);
            destination_session->join_remote_session(flags, active_join_data->session_class,
              (e_transport_platform)active_join_data->platform, &active_join_data->session_id,
              &active_join_data->session_key, &active_join_data->host_secure_address, active_join_data->join_nonce,
              &source_session->m_session_membership,
              group ? (const s_network_session_join_request_payload *)data->requested_payload : 0,
              contexts, 2, active_join_data->join_to_public_slots);
          }
          new_join_state = _join_remote_state_party_join_host;
        }
        break;
      case _join_remote_state_party_join_host:
        if (source_session->is_host()) {
          if (active_join_data->join_nonce != 0)
            network_join_flush_our_join_from_join_queue(&active_join_data->host_secure_address, active_join_data->join_nonce);
          if (network_join_session_disconnected(destination_session)) {
            data->timeout_start_time = 0;
            new_join_result = (unsigned long)destination_session->m_join_refuse_reason <= _network_join_refuse_reason_user_content_not_permitted
              ? network_join_map_refuse_reason_to_join_result(
                    false, (const c_network_session *)source_session, destination_session->m_join_refuse_reason)
                  : _life_cycle_join_result_generic_error;
            new_join_state = _join_remote_state_party_join_complete;
          } else if (data->timeout_start_time && network_join_time_since(data->timeout_start_time) > g_network_configuration.network_session_migration_wait_timeout_msec) {
            data->timeout_start_time = 0;
            new_join_result = network_join_map_refuse_reason_to_join_result(false,
                (const c_network_session *)source_session, _network_join_refuse_reason_abort_successful);
            new_join_state = _join_remote_state_party_join_complete;
          } else if (destination_session->ready_for_remote_peers_to_join()) {
            data->timeout_start_time = 0;
            if (active_join_data->join_nonce == 0) {
              e_transport_platform platform;
              s_transport_session_description description;
              if (::managed_session_get_security_information(destination_session->m_managed_session_index, false,
                      &description, &platform))
              {
                s_network_session_remote_session_join_data new_join_data = *active_join_data;
                new_join_data.session_id = description.id;
                new_join_data.session_key = description.key;
                new_join_data.host_secure_address = description.host_address;
                new_join_data.platform = platform;
                new_join_data.join_nonce = destination_session->m_host_join_nonce;
                new_join_data.session_class = destination_session->m_session_class;
                source_parameters->m_parameters.remote_join_data.set(&new_join_data);
              } else {
                network_join_session_disconnect(destination_session);
              }
            }
            new_join_state = _join_remote_state_party_join_clients;
          }
        }
        break;
      case _join_remote_state_party_join_clients:
        if (source_session->is_host()) {
          if (active_join_data->join_nonce != 0)
            network_join_flush_our_join_from_join_queue(&active_join_data->host_secure_address, active_join_data->join_nonce);
          if (network_join_session_disconnected(destination_session)) {
            new_join_result = (unsigned long)destination_session->m_join_refuse_reason <= _network_join_refuse_reason_user_content_not_permitted
              ? network_join_map_refuse_reason_to_join_result(
                    false, (const c_network_session *)source_session, destination_session->m_join_refuse_reason)
                  : _life_cycle_join_result_generic_error;
            new_join_state = _join_remote_state_party_join_complete;
          } else if (network_join_session_all_players_present(destination_session)) {
            if (active_join_data->join_to == _join_type_squad) {
              new_join_state = _join_remote_state_party_leave_old_squad;
              data->timeout_start_time = network_join_time_get();
            } else {
              new_join_state = _join_remote_state_party_join_complete;
            }
          }
        } else if (!data->client_already_joining && (active_join_data->join_to == _join_type_squad
            || (source_parameters && source_parameters->m_parameters.matchmaking_hopper.get_allowed()))) {
          c_flags<e_session_creation_flags, unsigned char, 4> flags;
          const s_online_context *contexts;
          if (active_join_data->join_to == _join_type_squad) {
            destination_session->m_session_type = _network_session_type_squad;
            contexts = g_group_creation_contexts;
            flags.set(_session_creation_master_bit, true);
            flags.set(_session_creation_uses_presence_bit, true);
          } else {
            destination_session->m_session_type = _network_session_type_group;
            contexts = g_squad_creation_contexts;
            const s_network_session_matchmaking_hopper *hopper = source_parameters->m_parameters.matchmaking_hopper.get();
            long game_mode = online_constant_get_game_mode_by_xlast_index(hopper->xlast_index);
            long game_type = online_constant_get_game_type(hopper->is_ranked);
            g_squad_creation_contexts[0].value = game_mode;
            g_squad_creation_contexts[1].value = game_type;
            flags.set(_session_creation_uses_arbitration_bit, true);
            flags.set(_session_creation_uses_matchmaking_bit, true);
          }
          network_join_session_disconnect(destination_session);
          destination_session->connect_peer_to_remote_session(flags, active_join_data->session_class,
            (e_transport_platform)active_join_data->platform, &active_join_data->session_id,
            &active_join_data->session_key, &active_join_data->host_secure_address, active_join_data->join_nonce, contexts, 2);
          data->client_already_joining = true;
        }
        break;
      case _join_remote_state_party_leave_old_squad:
        if (source_session->is_host()) {
          if (active_join_data->join_nonce != 0)
            network_join_flush_our_join_from_join_queue(&active_join_data->host_secure_address, active_join_data->join_nonce);
          if (source_session->m_session_membership.m_shared_network_membership.peer_count == 1) {
            network_join_leave_squad(source_session);
          } else if (network_join_time_since(data->timeout_start_time) > g_network_configuration.network_session_migration_disband_timeout_msec) {
            data->timeout_start_time = 0;
            network_join_leave_squad(source_session);
          }
        } else if (!source_session->leaving_session()) {
          network_join_leave_squad(source_session);
        }
        break;
      case _join_remote_state_party_join_complete:
        if (source_session->is_host()) {
          s_network_session_remote_session_join_data new_join_data;
          memset(&new_join_data, 0, sizeof(new_join_data));
          if (active_join_data->join_to == _join_type_squad) {
            new_join_data.join_result = active_join_data->join_result;
            source_parameters->m_parameters.requested_remote_join_data.set(&new_join_data);
            new_join_data.join_result = _life_cycle_join_result_none;
          } else {
            if (active_join_data->join_result != _life_cycle_join_result_in_progress)
              data->group_join_result = active_join_data->join_result;
            else
              data->group_join_result = _life_cycle_join_result_none;
          }
          source_parameters->m_parameters.remote_join_data.set(&new_join_data);
        }
        new_join_state = _join_remote_state_none;
        new_join_result = _life_cycle_join_result_none;
        break;
      case _join_remote_state_leave_group: {
        bool swap_sessions = false;
        if (active_join_data->join_target == _join_destination_group) {
          if (!network_join_session_established(target_session) && network_join_session_established(group_session))
            destination_session = target_session;
          else if (network_join_session_established(target_session) && network_join_session_established(group_session))
            swap_sessions = true;
        }
        if (destination_session->is_host() && network_join_session_established(destination_session)) {
          bool host_ready = destination_session->m_session_membership.m_shared_network_membership.peer_count == 1;
          if (!host_ready) {
            if (network_join_time_since(data->timeout_start_time) > g_network_configuration.network_session_migration_disband_timeout_msec)
              host_ready = true;
          }
          if (host_ready) {
            if (swap_sessions) network_join_swap_group_sessions();
            destination_session->leave_session();
          }
        } else if (network_join_session_established(destination_session)) {
          if (swap_sessions) network_join_swap_group_sessions();
          destination_session->leave_session();
        }
        if (network_join_session_disconnected(destination_session)) {
          new_join_state = _join_remote_state_none;
          data->group_join_result = _life_cycle_join_result_none;
        }
        break;
      }
      }
      if (source_session->is_host() && (new_join_state != active_join_data->join_state
          || new_join_result != active_join_data->join_result)) {
        s_network_session_remote_session_join_data new_join_data = *active_join_data;
        new_join_data.join_state = new_join_state;
        new_join_data.join_result = new_join_result;
        source_parameters->m_parameters.remote_join_data.set(&new_join_data);
      }
    }
  }
  network_join_queue_update();
}

static __forceinline long network_join_read_state(s_level_globals *globals)
{
  long state = globals->finished.peek();
  return state;
}
static __forceinline bool network_join_globals_idle(void)
{
  s_level_globals *globals = &network_join_levels_globals();
  return globals->enumeration_task != -1 && network_join_read_state(globals) == 0;
}
// @address 0xa2740 network_join_is_busy
extern "C" unsigned char network_join_is_busy(void)
{
  unsigned long busy_catalogue_mask;
  unsigned char result = content_catalogue_enumeration_active_on_controllers(&busy_catalogue_mask);
  // TU2: joining also waits while the level enumeration still has info or DLC files to read.
  const s_level_globals *levels = &network_join_levels_globals();
  bool levels_busy = levels->need_to_enumerate_dvd || levels->need_to_enumerate_dlc || network_join_globals_idle();
  return result | levels_busy;
}

static __forceinline const c_storage_device *network_join_storage_device_get(unsigned long controller_index)
{
  const c_storage_device *result = 0;
  if (controller_index <= _controller3)
    result = &content_catalogues().user_storage_devices[controller_index];
  return result;
}
static __forceinline bool network_join_catalogue_busy(const c_content_catalogue *catalogue)
{
  return catalogue->m_enumeration_task.get_task_state() == _overlapped_task_state_starting
      || catalogue->m_enumeration_task.get_task_state() == _overlapped_task_state_pending
      || catalogue->m_enumeration_task.get_task_state() == _overlapped_task_state_completing;
}
// @address 0xa27d0 content_catalogue_enumeration_active_on_controllers
bool content_catalogue_enumeration_active_on_controllers(unsigned long *out_controller_mask)
{
  *out_controller_mask = 0;
  for (long controller_index = 0; controller_index < k_number_of_controllers; controller_index++) {
    if (controller_in_use(controller_get((e_controller_index)controller_index))) {
      const c_content_catalogue *catalogue = &content_catalogues().user_catalogues[controller_index];
      const c_storage_device *storage_device = network_join_storage_device_get(catalogue->m_controller_index);
      if (storage_device && storage_device->device_id() != 0xcacacaca) {
        unsigned char busy = network_join_catalogue_busy(catalogue);
        unsigned char idle = busy == 0;
        unsigned char active = (idle == 0) && 1;
        if (active || catalogue->m_enumeration_metadata_task != -1)
          *out_controller_mask |= 1 << controller_index;
      }
    }
  }
  return *out_controller_mask != 0;
}

// @address 0xa2908 get_alpha_eula_accepted
extern "C" bool get_alpha_eula_accepted(void)
{
  bool result = false;
  if (!g_user_interface_is_alpha || g_eula_accepted)
    result = true;
  return result;
}

// @address 0xa2938 network_join_is_leaving_group
static __forceinline c_network_session *network_join_group_session_get(void)
{
  c_network_session *result = 0;
  if (online_presence_life_cycle_globals().initialized)
    result = online_presence_life_cycle_globals().manager.m_group_session;
  return result;
}
extern "C" bool network_join_is_leaving_group(void)
{
  bool result = false;
  c_network_session *session = network_join_group_session_get();
  if (g_network_join_data.local_join_state == _join_local_state_none && network_join_session_established(session) && (session)->is_host()) {
    const c_network_session_parameters *parameters = session->get_session_parameters();
    if (parameters->m_parameters.remote_join_data.get_allowed())
      result = parameters->m_parameters.remote_join_data.get()->join_state == _join_remote_state_leave_group;
  }
  return result;
}

// @address 0x41d7f0 ?network_join_clear_squad_join_result@@YAXXZ
void network_join_clear_squad_join_result(void)
{
  c_network_session *session = network_life_cycle_get_squad_session();
  if (g_network_join_data.local_join_result != _life_cycle_join_result_none) {
    g_network_join_data.local_join_state = _join_local_state_none;
    g_network_join_data.local_join_result = _life_cycle_join_result_none;
    return;
  }
  if (network_join_session_established(session) && session->is_leader()) {
    s_network_session_remote_session_join_data join_data;
    memset(&join_data, 0, sizeof(join_data));
#ifdef HALO3_64BIT
    session->get_session_parameters()->m_parameters.requested_remote_join_data.request_change(&join_data);
#else
    (*(c_network_session_parameter_requested_remote_join_data *)(session->m_session_parameters + (0x65818 - 0x4f08))).request_change(&join_data);
#endif
  }
}


// @address 0x41d8e8 ?network_join_to_remote_squad@@YAE_N00W4e_network_session_class@@PBUs_transport_secure_identifier@@PBUs_transport_secure_key@@PBUs_transport_secure_address@@@Z
unsigned char network_join_to_remote_squad(bool join_local_machine_only, bool join_to_public_slots, bool enforce_leader_restriction,
    e_network_session_class session_class, const s_transport_secure_identifier *session_id,
    const s_transport_secure_key *session_key, const s_transport_secure_address *remote_address)
{
  c_network_session *current_session;
  c_network_session_manager *manager;
  unsigned char join_started;
  s_transport_secure_identifier identifier;
  c_network_session *squad_session;
  unsigned char request_join;
  int start_join;
  s_network_session_remote_session_join_data *join_data_address;
  s_network_session_remote_session_join_data join_data;
  squad_session = 0;
  if (online_presence_life_cycle_globals().initialized) {
    current_session = online_presence_life_cycle_globals().manager.m_active_squad_session;
    if (current_session->m_local_state != _network_session_state_none)
      squad_session = current_session;
  }
  start_join = 0;
  request_join = 0;
  manager = g_network_session_manager;
  if (manager->get_session(session_id) == 0) {
    if (join_local_machine_only) {
      start_join = 1;
    } else if ((!enforce_leader_restriction || ::network_life_cycle_squad_local_peer_is_leader()) && squad_session) {
      if (squad_session->m_session_membership.m_shared_network_membership.peer_count == 1)
        start_join = 1;
      else
        request_join = 1;
    }
  }
  join_started = ((unsigned char)start_join);
  if (join_started != 0) {
    g_network_join_data.queued_squad_join.session_class = session_class;
    g_network_join_data.queued_squad_join.session_id = *session_id;
    g_network_join_data.queued_squad_join.session_key = *session_key;
    g_network_join_data.queued_squad_join.host_secure_address = *remote_address;
    g_network_join_data.queued_squad_join.join_nonce = transport_secure_nonce_generate();
    g_network_join_data.queued_squad_join.platform = _transport_platform_xenon;
    g_network_join_data.queued_squad_join.join_to_public_slots = join_to_public_slots;
  } else if (request_join != 0) {
    join_data_address = &join_data;
    memset(join_data_address, 0, sizeof(join_data));
    identifier = *session_id;
    join_data.session_class = session_class;
    join_data.session_id = identifier;
    join_data.session_key = *session_key;
    join_data.host_secure_address = *remote_address;
    join_data.join_nonce = transport_secure_nonce_generate();
    join_data.join_to_public_slots = join_to_public_slots;
    join_data.platform = _transport_platform_xenon;
    squad_session->get_session_parameters()->m_parameters.requested_remote_join_data.request_change(&join_data);
  }
  long result;
  if (join_started != 0 || request_join != 0)
    result = 1;
  else
    result = 0;
  return result;
}

// @address 0x41dab0 network_join_map_refuse_reason_to_join_result
extern "C" long network_join_map_refuse_reason_to_join_result(bool joining_group, const c_network_session *s, long reason)
{
  // match: 0x41dab0: value range assumption guides branch lowering
  __assume((unsigned long)reason <= 30);
  long result;
  switch (reason) {
  case _network_join_refuse_reason_tried_to_join_self:
  case _network_join_refuse_reason_session_not_joinable:
  case _network_join_refuse_resason_no_split_screen_on_alpha:
  case _network_join_refuse_reason_address_invalid:
  case _network_join_refuse_reason_address_decode_failed:
  case _network_join_refuse_reason_too_many_observers:
  case _network_join_refuse_reason_wrong_payload_type:
  case _network_join_refuse_reason_no_reservation:
  case _network_join_refuse_reason_player_count_zero:
  case _network_join_refuse_reason_player_add_pending:
  case _network_join_refuse_reason_player_add_failed:
  case _network_join_refuse_reason_holding_in_queue:
  result = _life_cycle_join_result_generic_error;
  break;
  // match: 0x41dab0: unreachable hint omits dead branch check
  default: __assume(0);
  case _network_join_refuse_reason_unable_to_connect:
    if (!joining_group && s && s->m_session_membership.m_shared_network_membership.peer_count != 1) {
      const c_network_session_membership *members = &s->m_session_membership;
      long nat_type = _online_nat_type_open;
      for (long peer_index = ((c_network_session_membership const *)members)->get_first_peer(); peer_index != -1;
          peer_index = ((c_network_session_membership const *)members)->get_next_peer(peer_index))
      {
        long peer_nat_type = members->m_shared_network_membership.peers[peer_index].properties.peer_nat_type;
        nat_type = peer_nat_type > nat_type ? peer_nat_type : nat_type;
      }
      switch (nat_type) {
      case _online_nat_type_moderate: result = _life_cycle_join_result_unable_to_connect_party_moderate_nat; break;
      case _online_nat_type_strict: result = _life_cycle_join_result_unable_to_connect_party_strict_nat; break;
      default: result = _life_cycle_join_result_unable_to_connect_party_open_nat; break;
      }
    } else {
      switch (online_get_nat_type()) {
      case _online_nat_type_moderate: result = _life_cycle_join_result_unable_to_connect_moderate_nat; break;
      case _online_nat_type_strict: result = _life_cycle_join_result_unable_to_connect_strict_nat; break;
      default: result = _life_cycle_join_result_unable_to_connect_open_nat; break;
      }
    }
    break;
  case _network_join_refuse_reason_none:
  case _network_join_refuse_reason_join_timed_out:
  case _network_join_refuse_reason_session_boot:
  case _network_join_refuse_reason_abort_successful:
  case _network_join_refuse_reason_abort_ignored:
  case _network_join_refuse_reason_host_timed_out: result = _life_cycle_join_result_host_timed_out; break;
  case _network_join_refuse_reason_peer_version_too_low: result = _life_cycle_join_result_peer_version_too_low; break;
  case _network_join_refuse_reason_host_version_too_low: result = _life_cycle_join_result_host_version_too_low; break;
  case _network_join_refuse_reason_session_not_found: case _network_join_refuse_reason_session_disbanded: case _network_join_refuse_reason_rejected: result = _life_cycle_join_result_failed_to_find_session; break;
  case _network_join_refuse_reason_session_privacy: result = _life_cycle_join_result_game_not_open; break;
  case _network_join_refuse_reason_session_full: result = _life_cycle_join_result_not_enough_space; break;
  case _network_join_refuse_reason_in_matchmaking: result = _life_cycle_join_result_target_is_matchmaking; break;
  case _network_join_refuse_reason_player_not_online_enabled: result = _life_cycle_join_result_player_not_online_enabled; break;
  case _network_join_refuse_reason_user_content_not_permitted: result = _life_cycle_join_result_user_content_not_permitted; break;
  case _network_join_refuse_reason_film_in_progress: result = _life_cycle_join_result_target_has_film_in_progress; break;
  case _network_join_refuse_reason_campaign_in_progress: result = _life_cycle_join_result_target_has_campaign; break;
  }
  return result;
}

// @address 0x41dd40 ?network_join_queue_update@@YAXXZ
extern "C" {
// @address 0x8e64d8 network_time_globals
}
static __forceinline unsigned long network_join_time_get(void)
{
  if (network_time_globals.time_locked)
    return network_time_globals.time_locked_timestamp;
  return GetTickCount();
}
static __forceinline long network_join_time_since(unsigned long time)
{
  return network_join_time_get() - time;
}
static __forceinline c_network_session *network_join_get_squad_session_for_join(void)
{
  c_network_session *result = 0;
  if (online_presence_life_cycle_globals().initialized)
    result = online_presence_life_cycle_globals().manager.m_active_squad_session;
  return result;
}
static __forceinline c_network_session *network_join_get_group_session_for_join(void)
{
  c_network_session *result = 0;
  if (online_presence_life_cycle_globals().initialized)
    result = online_presence_life_cycle_globals().manager.m_group_session;
  return result;
}
void network_join_queue_update(void)
{
  s_networking_join_data *join_data = &g_network_join_data;
  c_network_session *session = 0;
  if (join_data->join_queue_mode == _network_join_open_to_join_squad)
    session = network_join_get_squad_session_for_join();
  else if (join_data->join_queue_mode == _network_join_process_queued_group_joins)
    session = network_join_get_group_session_for_join();

  long queue_index = 0;
  while (queue_index < join_data->join_queue_entry_count) {
    s_networking_join_queue_entry *entry = &join_data->join_queue[queue_index];
    if (network_join_time_since(entry->time_inserted_into_the_queue) > g_network_configuration.join_time_to_hold_in_join_queue_msec) {
      if (session)
        session->acknowledge_join_request(&entry->address, _network_join_refuse_reason_host_timed_out);
      network_join_remove_join_from_queue_internal(entry);
    } else if (entry->time_client_was_last_notified != -1
        && network_join_time_since(entry->time_client_was_last_notified) <= g_network_configuration.join_notify_client_join_in_queue_interval_msec) {
      queue_index++;
    } else {
      if (session)
        session->acknowledge_join_request(&entry->address, _network_join_refuse_reason_holding_in_queue);
      entry->time_client_was_last_notified = network_join_time_get();
      queue_index++;
    }
  }
}

// Local copy of c_network_session::acknowledge_join_request: the image inlines the
// refuse-send body at the 3 call sites below while keeping out-of-line calls at the other
// sites in this file, and the linker does not reproduce that selective inline from calls.
static __forceinline void network_join_acknowledge_join_request(c_network_session *session, const transport_address *incoming_address, long refuse_reason)
{
  s_network_message_join_refuse refuse;
  memset(&refuse, 0, sizeof(refuse));
  managed_session_get_id(session->m_managed_session_index, &refuse.session_id);
  refuse.join_refuse_reason = (e_network_join_refuse_reason)refuse_reason;
  c_network_message_gateway *gateway = session->m_message_gateway;
  gateway->send_message_directed(incoming_address, _network_message_join_refuse, sizeof(refuse), &refuse);
}
static __forceinline bool network_join_get_matchmaking_gather_party_properties(s_matchmaking_gather_party_properties *properties)
{
  bool result = false;
  if (online_presence_life_cycle_globals().initialized) {
    switch (online_presence_life_cycle_globals().manager.m_current_state) {
    case _life_cycle_state_matchmaking_find_and_assemble_match:
    result = (&online_presence_life_cycle_globals().life_cycle_state_handler_matchmaking_find_and_assemble_match)->get_gather_party_properties(properties);
    break;
    case _life_cycle_state_matchmaking_assemble_match:
    result = (&online_presence_life_cycle_globals().life_cycle_state_handler_matchmaking_assemble_match)->get_gather_party_properties(properties);
    break;
    }
  }
  return result;
}
// @address 0x41e160 ?network_join_add_join_to_queue@@YAXPAVc_network_session@@PBUtransport_address@@PBUs_network_session_join_request@@@Z
struct s_network_session_host_owner;
void network_join_add_join_to_queue(c_network_session *session, const transport_address *incoming_address, const s_network_session_join_request *join_request)
{
  s_networking_join_data *data = &g_network_join_data;
  long entry_count = data->join_queue_entry_count;
  long refuse_reason = network_session_get_join_refuse_reason((s_network_session_host_owner *)session);
  if (refuse_reason == _network_join_refuse_reason_none) {
    switch (data->join_queue_mode) {
    case _network_join_closed_to_all_joins:
      refuse_reason = _network_join_refuse_reason_session_not_joinable;
      break;
    case _network_join_open_to_join_squad:
      if (session->m_session_type != _network_session_type_squad)
        refuse_reason = _network_join_refuse_reason_in_matchmaking;
      break;
    case _network_join_queue_joins_to_group:
    case _network_join_process_queued_group_joins:
      if (session->m_session_type != _network_session_type_group)
        refuse_reason = _network_join_refuse_reason_in_matchmaking;
      break;
    case _network_join_queue_closed_while_in_match:
      refuse_reason = _network_join_refuse_reason_in_matchmaking;
      break;
    }
  }
  if (refuse_reason == _network_join_refuse_reason_none) {
    const c_network_session_membership *membership = &session->m_session_membership;
    bool already_joined = false;
    for (long peer_index = ((c_network_session_membership const *)membership)->get_first_peer(); peer_index != -1;
        peer_index = ((c_network_session_membership const *)membership)->get_next_peer(peer_index))
    {
      if (join_request->join_nonce == membership->m_shared_network_membership.peers[peer_index].join_nonce) {
        already_joined = true;
        break;
      }
    }
    if (!already_joined) {
      for (long entry_index = 0; entry_index < entry_count; entry_index++) {
        if (join_request->join_nonce == data->join_queue[entry_index].join_nonce) {
          already_joined = true;
          break;
        }
      }
    }
    if (!already_joined) {
      s_networking_join_queue_entry *entry = &data->join_queue[entry_count];
      memset(entry, 0, sizeof(s_networking_join_queue_entry));
      entry->address = *incoming_address;
      memcpy(&entry->join_nonce, join_request, sizeof(*join_request));
      entry->time_inserted_into_the_queue = network_join_time_get();
      entry->time_client_was_last_notified = -1;
      data->join_queue_entry_count++;
      data->number_of_peers_expected_in_membership_at_last_desiribility_calculation = -1;
      if (data->join_queue_entry_count == 32) {
        long worst_desirability = -1;
        unsigned long oldest_time = -1;
        s_networking_join_queue_entry *entry_to_delete = 0;
        if (data->join_queue_mode != _network_join_open_to_join_squad)
          network_join_calculate_full_queue_desirability(membership);
        for (unsigned long entry_index = 0; entry_index < 32; entry_index++) {
          s_networking_join_queue_entry *queued = &data->join_queue[entry_index];
          if (queued->desirability > worst_desirability) {
            entry_to_delete = queued;
            worst_desirability = queued->desirability;
            oldest_time = queued->time_inserted_into_the_queue;
          } else if (queued->desirability == worst_desirability && oldest_time > queued->time_inserted_into_the_queue) {
            entry_to_delete = queued;
            oldest_time = queued->time_inserted_into_the_queue;
          }
        }
        network_join_acknowledge_join_request(session, &entry_to_delete->address, _network_join_refuse_reason_rejected);
        network_join_remove_join_from_queue_internal(entry_to_delete);
      }
    }
  }
  else
    network_join_acknowledge_join_request(session, incoming_address, refuse_reason);
}

// @address 0x41e4d8 network_join_calculate_full_queue_desirability
extern "C" void network_join_calculate_full_queue_desirability(const c_network_session_membership *session_membership)
{
  s_networking_join_data *data = &g_network_join_data;
  c_network_session *group = network_join_get_group_session_for_join();
  s_matchmaking_gather_party_properties properties;
  bool valid = network_join_get_matchmaking_gather_party_properties(&properties);
  long index = 0;
  while (index < data->join_queue_entry_count) {
    s_networking_join_queue_entry *entry = &data->join_queue[index];
    long score = 0;
    long result;
    if (!valid)
      result = _matchmaking_desirability_temporarily_undesirable;
    else
      result = ::network_matchmaking_compute_session_desirability(&properties,
          &entry->search_properties,
          (long *)(&score));
    if (result == _matchmaking_desirability_undesirable) {
      network_join_acknowledge_join_request(group, &entry->address, _network_join_refuse_reason_session_full);
      network_join_remove_join_from_queue_internal(entry);
    } else {
      if (result == _matchmaking_desirability_temporarily_undesirable)
        entry->desirability = -1;
      else if (result == _matchmaking_desirability_desirable)
        entry->desirability = score;
      index++;
    }
  }
  data->number_of_peers_expected_in_membership_at_last_desiribility_calculation = session_membership->m_shared_network_membership.peer_count;
}

// @address 0x41e648 ?network_join_flush_join_queue@@YAXXZ
void network_join_flush_join_queue(void)
{
  s_networking_join_data *join_data = &g_network_join_data;
  if (join_data->join_queue_mode != _network_join_closed_to_all_joins && join_data->join_queue_mode != _network_join_queue_closed_while_in_match) {
    c_network_session *session = 0;
    if (join_data->join_queue_mode == _network_join_open_to_join_squad)
      session = network_join_get_squad_session_for_join();
    else if (join_data->join_queue_mode == _network_join_process_queued_group_joins)
      session = network_join_get_group_session_for_join();
    if (session) {
      for (long queue_index = 0; queue_index < join_data->join_queue_entry_count; queue_index++)
        session->acknowledge_join_request(&join_data->join_queue[0].address, _network_join_refuse_reason_session_disbanded);
    }
    join_data->join_queue_entry_count = 0;
  }
}

// @address 0x41e708 ?network_join_flush_our_join_from_join_queue@@YAXPBUs_transport_secure_address@@_K@Z
void network_join_flush_our_join_from_join_queue(const s_transport_secure_address *host_we_are_joining, unsigned __int64 our_join_nonce)
{
  s_networking_join_data *join_data = &g_network_join_data;
  if (join_data->join_queue_mode != _network_join_closed_to_all_joins && join_data->join_queue_mode != _network_join_queue_closed_while_in_match) {
    c_network_session *session = 0;
    if (join_data->join_queue_mode == _network_join_open_to_join_squad)
      session = network_join_get_squad_session_for_join();
    else if (join_data->join_queue_mode == _network_join_process_queued_group_joins)
      session = network_join_get_group_session_for_join();
    if (session) {
      for (long queue_index = 0; queue_index < join_data->join_queue_entry_count; queue_index++) {
        s_networking_join_queue_entry *entry = &join_data->join_queue[0];
        for (long peer_index = 0; peer_index < entry->joining_peer_count; peer_index++) {
          if (transport_secure_address_compare(&entry->joining_peers[peer_index].secure_address, host_we_are_joining)) {
            if (our_join_nonce > entry->join_nonce) {
              session->acknowledge_join_request(&entry->address, _network_join_refuse_reason_session_boot);
              network_join_remove_join_from_queue_internal(entry);
            }
            return;
          }
        }
      }
    }
  }
}

static __forceinline bool network_join_process_session_transition(long state)
{
  return state == _network_session_state_host_handoff || state == _network_session_state_host_disband || state == _network_session_state_host_reestablish;
}
// @address 0x41dec8 ?network_join_process_joins_from_queue@@YA_NXZ
bool network_join_process_joins_from_queue()
{
  bool join_in_progress = false;
  s_networking_join_data *join_data = &g_network_join_data;
  c_network_session *session = 0;
  s_networking_join_queue_entry *chosen = 0;
  bool observer_ready = false;
  if (join_data->join_queue_mode == _network_join_open_to_join_squad)
    session = network_join_get_squad_session_for_join();
  else if (join_data->join_queue_mode == _network_join_process_queued_group_joins)
    session = network_join_get_group_session_for_join();
  if (online_presence_life_cycle_globals().initialized && online_presence_life_cycle_globals().manager.get_observer())
    observer_ready = online_presence_life_cycle_globals().manager.get_observer()->m_expansion_state == _observer_expansion_state_stable;
  if (join_data->join_queue_entry_count != 0 && session && (!network_join_session_established(session) || !session->is_host())) {
    network_join_flush_join_queue();
  } else if (session) {
    if (network_join_session_established(session) && session->is_host() && !network_join_process_session_transition(session->m_local_state)) {
      const c_network_session *join_session = (const c_network_session *)session;
      const c_network_session_membership *membership = &join_session->m_session_membership;
      join_in_progress = session->is_peer_joining_this_session();
      bool ready = !join_in_progress && observer_ready && join_data->join_queue_entry_count != 0;
      if (ready && join_data->join_queue_mode == _network_join_process_queued_group_joins && membership->m_shared_network_membership.peer_count != join_data->number_of_peers_expected_in_membership_at_last_desiribility_calculation) {
        network_join_calculate_full_queue_desirability(membership);
        if (!join_data->join_queue_entry_count)
          ready = false;
      }
      if (ready) {
        if (join_data->join_queue_mode == _network_join_process_queued_group_joins) {
          long best_score = -1;
          for (long i = 0; i < join_data->join_queue_entry_count; ++i) {
            s_networking_join_queue_entry *entry = &join_data->join_queue[i];
            if (entry->desirability > best_score) { chosen = entry; best_score = entry->desirability; }
          }
        } else {
          chosen = &join_data->join_queue[0];
        }
        if (chosen) {
          session->join_accept((const s_network_session_join_request *)&chosen->join_nonce, &chosen->address);
          network_join_remove_join_from_queue_internal(chosen);
          join_in_progress = true;
        }
      }
    }
  }
  return join_in_progress;
}
