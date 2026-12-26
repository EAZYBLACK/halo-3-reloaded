// networkinglibxbox/life_cycle_manager.obj: from the records 0x93650 0x93780 0x93a80 0x93e28 0x93f18 0x94020 0x3cc8b0 0x3dd2b0 0x3dd2e8 0x3dd348 0x3dd3a8 0x3dd3f8 0x3dd420 0x3dd4a8 0x3dd538 0x3dd748 0x3dd7a0 0x3ddaa0 0x3ddc18 0x3ddc90 0x3ddec0 0x3de0c0 0x3de1e0 0x3de348 0x3de3f0 0x3de560 0x3de630 0x3de720 0x3de7c0 0x3de8a0 0x3dedd0 0x3deeb8 0x3ebd18
// @compiler xdk6130
// @flags /TP /O2 /Oc
#define NOMINMAX // keep this unit's max/min below, not windef.h's
#include <xtl.h> // XUSER_DATA_TYPE_* for k_online_property_data_type_map
#include "game/game_types.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_quality.h"
#include "networking/logic/life_cycle/life_cycle_state_transition_types.h"
#include "game/game_globals_storage.h"
#include "networking/session/network_session_parameter_initial_participants_types.h"
#include "networking/session/network_session_parameter_variant_types.h"
#include "networking/logic/logic_matchmaking_seeker.h"
#include "networking/logic/logic_matchmaking_composition_data_types.h"
#include "networking/network_team_picker_player_types.h"
#include "networking/logic/network_join_types.h"
#include "cseries/crt_xdk.h"
#include "networking/logic/logic_matchmaking_composition_types.h"
#include "networking/session/network_game_countdown_delayed_reason_types.h"
#include "networking/transport/transport_security_types.h"
#include "memory/static_arrays.h"
#include "game/game_variant.h"
#include "cseries/cseries_types.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include <string.h>
#include "multithreading/synchronization.h"
#include "simulation/simulation.h"
#include "text/unicode.h"
#include "game/multiplayer_game_hopper.h"
#include "game/multiplayer_game_hopper_globals.h"
#include "networking/online/online_xenon.h"
#include "networking/session/network_managed_session.h"
#include "networking/transport/transport_security.h"
#include "text/font_cache.h"
#include "networking/session/network_session.h"
#include "main/loading.h"
#include "networking/logic/network_join.h"
#include "networking/network_team_picker.h"
#include "networking/session/network_session_types.h"
#include "networking/logic/life_cycle/life_cycle_manager.h"
#include "networking/session/network_session_class.h"
#include "shell/shell.h"
#include "game/game_options.h"
#include "interface/user_interface_error_manager.h"
#include "networking/online_property_id_types.h"
#include "networking/life_cycle_session_address_state_types.h"
#include "networking/life_cycle_qos_request_types.h"
#include "networking/logic/life_cycle/life_cycle_handler_matchmaking_assemble_match.h"
#include "networking/logic/logic_managed_user.h"
#include "networking/logic/network_life_cycle.h"
#include "networking/transport/transport_platform_types.h"
#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/logic/logic_managed_user_types.h"
#include "networking/logic/logic_matchmaking_seeker_search_types.h"
#include "networking/session/network_session_parameter_matchmaking_types.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_progress.h"
#include "networking/session/network_session_parameters_base.h"
#include "game/hopper_configuration.h"
#include "networking/session/network_session_parameters.h"
#include "interface/gui_game_mode_types.h"
#include "networking/session/network_session_parameters_generic_set.h"
#include "networking/online/online_constants.h"
#include "networking/logic/life_cycle_manager_services.h"
#include "networking/network_time_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "networking/network_time_access.h"
#include "networking/logic/port_matchmaking_search.h"
#endif
#include "main/levels_globals.h"
#include "memory/tls_globals.h"
#include "networking/logic/logic_matchmaking_composition.h"
#include "networking/session/session_game_start_error_types.h"
#include "networking/logic/network_session_interface_globals.h"
#include "game/multiplayer_game_hopper.h" // multiplayer_game_hopper_check_required_files
#include "tag_files/string_ids.h"
#include "networking/session/network_session_peer_state_types.h"
#include "cache/critical_sections_types.h"
// @address 0xa3cb8 ?current_state_ready_for_state_transition_or_query@c_life_cycle_state_manager@@QBA_NXZ
// @address 0x3e2e80 ?all_peers_established@c_network_session_membership@@QBA_NXZ
// @address 0x3f6050 ?get_minimum_player_count@c_hopper_configuration@@QBAJXZ
// @address 0x2b7df8 ?get_maximum_player_count@c_hopper_configuration@@QBAJXZ
// @address 0x3f67a8 ?build_player_options@c_life_cycle_state_handler@@KAXPBUs_network_session_player@@KPBUs_machine_identifier@@PBVc_game_variant@@JJ_NJPAUgame_player_options@@@Z
// @address 0x3f6e18 ?update_search_progress@c_life_cycle_state_handler@@IAAXPBVc_matchmaking_seeker@@_NK@Z
#define max(a,b) ((a) > (b) ? (a) : (b))
#define min(a,b) ((a) < (b) ? (a) : (b))

// Values are the 61 longs at 0x8275a6b8 (TU2; TU0 had 59 at 0x8273a6b0). Each entry is an XUSER_DATA_TYPE_* code: the map feeds
// XUSER_DATA.type directly (network_leaderboard_build_property_from_statistic_and_results writes it into XUSER_PROPERTY).
// @address 0x75a6b8 k_online_property_data_type_map
e_online_data_type k_online_property_data_type_map[] =
{
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_UNICODE,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_DOUBLE,
    (e_online_data_type)XUSER_DATA_TYPE_DOUBLE, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    // TU2 (12070): two more 32-bit entries for the two new properties (ids 14 and 15; every entry from 7 to 50 is INT32,
    // so adding them here gives the same table)
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_FLOAT, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_FLOAT, (e_online_data_type)XUSER_DATA_TYPE_FLOAT, (e_online_data_type)XUSER_DATA_TYPE_INT32,
    (e_online_data_type)XUSER_DATA_TYPE_INT32, (e_online_data_type)XUSER_DATA_TYPE_INT64
};


struct s_transport_session_description;
enum e_transport_platform;
struct utf8;
struct game_machine_options;
struct game_player_options;



static __forceinline bool inl_test_flag(unsigned char flags, int bit)
{
    unsigned char result = (flags >> bit) & 1;
    if (result)
        return true;
    return false;
}
static __forceinline bool life_cycle_manager_states_established(const c_network_session *session)
{
    unsigned char result = (unsigned long)session->m_local_state >= _network_session_state_peer_established && (unsigned long)session->m_local_state < _network_session_state_election;
    return result;
}


class c_network_session;
class c_matchmaking_seeker;
class c_life_cycle_state_handler;
struct s_life_cycle_matchmaking_progress;
struct s_matchmaking_session_properties;
struct s_network_session_player;
struct s_machine_identifier;
struct game_player_options;


// @address 0xa33f0 ?update@c_life_cycle_state_manager@@QAAXXZ
void c_life_cycle_state_manager::update()
{
    life_cycle_state_manager_update_messaging(this);
    if (m_matchmaking_quality.m_desires_submission_to_webstats)
        get_matchmaking_quality()->submit_to_webstats();
    if (m_pending_state_change)
    {
        m_pending_state_change = false;
        set_current_state(m_pending_state, m_pending_state_change_entry_data_size, m_pending_state_change_entry_data_size > 0 ? m_pending_state_change_entry_data : 0);
    }
    if (!m_pending_state_change)
        update_handle_session_states();
    if (!m_pending_state_change)
        update_handle_session_parameters();
    if (!m_pending_state_change && current_state_ready_for_state_transition_or_query())
    {
        c_life_cycle_state_handler *handler = get_current_state_handler();
        e_life_cycle_state_transition_type transition = handler->update_for_state_transition();
        if ((unsigned long)transition >= _life_cycle_state_transition_unchanged)
        {
            if ((unsigned long)transition == _life_cycle_state_transition_unchanged && current_state_ready_for_update())
                handler->update();
        }
        else
        {
            set_current_state(_life_cycle_state_none, 0, 0);
        }
    }
}
/* True when every valid peer of the session membership is in connection state 8. */


struct s_game_context;





// @address 0xa3bc8 ?update_handle_session_parameters@c_life_cycle_state_manager@@AAAXXZ
void c_life_cycle_state_manager::update_handle_session_parameters()
{
    e_life_cycle_state current_state = get_current_state();
    bool in_matchmaking = false;
    if (current_state >= _life_cycle_state_matchmaking_start && current_state <= _life_cycle_state_matchmaking_assemble_match)
        in_matchmaking = true;
    if (in_matchmaking)
    {
        c_network_session *squad_session = get_active_squad_session();
        if (squad_session->is_host())
        {
            c_network_session_parameters *parameters = squad_session->get_session_parameters();
            bool abort_requested = false;
            if (parameters->m_parameters.matchmaking_abort_requested.get_allowed())
                abort_requested = *parameters->m_parameters.matchmaking_abort_requested.get();
            if (abort_requested)
            {
                bool clear_abort = false;
                parameters->m_parameters.matchmaking_abort_requested.set(&clear_abort);
                parameters->m_parameters.countdown_timer.set(false, 0, _network_game_countdown_delayed_reason_none, 0);
                parameters->m_parameters.session_mode.set(_network_session_mode_idle);
            }
        }
    }
}

bool c_life_cycle_state_manager::current_state_ready_for_state_transition_or_query() const
{
    
    bool ready = true;
    unsigned char flags = get_current_state_handler()->get_handler_flags();
    if (inl_test_flag(flags, _life_cycle_state_handler_requires_squad_session_bit))
    {
        c_network_session *session = m_active_squad_session;
        const c_network_session_parameter_base *parameters = &session->get_session_parameters()->m_parameters.session_mode;
        ready = ready && life_cycle_manager_states_established(session);
        ready = ready && parameters->get_allowed();
    }
    if (inl_test_flag(flags, _life_cycle_state_handler_requires_group_session_bit))
    {
        c_network_session *session = m_group_session;
        const c_network_session_parameter_base *parameters = &session->get_session_parameters()->m_parameters.session_mode;
        ready = ready && life_cycle_manager_states_established(session);
        ready = ready && parameters->get_allowed();
    }
    return ready;
}

// @address 0xa3dc0 ?current_state_ready_for_update@c_life_cycle_state_manager@@QBA_NXZ
bool c_life_cycle_state_manager::current_state_ready_for_update() const
{
    bool ready = current_state_ready_for_state_transition_or_query();
    if (ready)
    {
        c_life_cycle_state_handler *handler = get_current_state_handler();
        if (handler->test_flag(_life_cycle_state_handler_requires_squad_session_bit))
        {
            c_network_session *squad_session = get_active_squad_session();
            const c_network_session_parameters *parameters = squad_session->get_session_parameters();
            if (!parameters->parameters_valid(handler->get_required_squad_session_parameter_mask()))
            {
                if (squad_session->is_host())
                    handler->handle_missing_required_session_parameter(_network_session_type_squad);
                ready = false;
            }
        }
        if (handler->test_flag(_life_cycle_state_handler_requires_group_session_bit))
        {
            c_network_session *group_session = get_group_session();
            const c_network_session_parameters *parameters = group_session->get_session_parameters();
            if (!parameters->parameters_valid(handler->get_required_group_session_parameter_mask()))
            {
                if (group_session->is_host())
                    handler->handle_missing_required_session_parameter(_network_session_type_group);
                ready = false;
            }
        }
    }
    return ready;
}

bool c_network_session_membership::all_peers_established() const
{
  const c_network_session_membership *membership = this;
  bool result = true;
  for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
       peer_index = (membership)->get_next_peer(peer_index)) {
    if (membership->m_shared_network_membership.peers[peer_index].peer_connection_state != _network_session_peer_state_established) {
      result = false;
      break;
    }
  }
  return result;
}

#if defined(_XBOX) && !defined(__clang__)
inline long c_hopper_configuration::get_maximum_team_imbalance() const
#else
long c_hopper_configuration::get_maximum_team_imbalance() const
#endif
{
    long result = 0;
    switch (get_hopper_type())
    {
    case _hopper_type_unranked_teams:
        if (m_universal.team_configuration.configuration.unranked.allow_uneven_teams)
            result = 15;
        break;
    case _hopper_type_ranked_teams:
        result = m_universal.team_configuration.configuration.ranked.maximum_team_imbalance;
        break;
    }
    return result;
}

#if defined(_XBOX) && !defined(__clang__)
inline long c_hopper_configuration::get_maximum_player_count() const
#else
long c_hopper_configuration::get_maximum_player_count() const
#endif
{
#if defined(_XBOX) && !defined(__clang__)
  // match: 0x455428: the address anchors emit the get_maximum_team_imbalance, get_team_count and get_maximum_team_size COMDATs that build_party_masks calls
  (void)&c_hopper_configuration::get_maximum_team_imbalance;
  (void)&c_hopper_configuration::get_team_count;
  (void)&c_hopper_configuration::get_maximum_team_size;
#endif
  int result = 0;
  switch (m_universal.hopper_type) {
  case _hopper_type_unranked_ffa:
  case _hopper_type_ranked_ffa:
    result = m_universal.team_configuration.minimum_team_size;
    break;
  case _hopper_type_unranked_teams:
  case _hopper_type_ranked_teams:
    result = m_universal.team_configuration.maximum_team_size * m_universal.team_configuration.team_count;
    break;
  }
  if (result >= 16)
    result = 16;
  return result;
}

#if defined(_XBOX) && !defined(__clang__)
inline long c_hopper_configuration::get_team_count() const
#else
long c_hopper_configuration::get_team_count() const
#endif
{
    long result = 0;
    switch (get_hopper_type())
    {
    case _hopper_type_unranked_ffa:
    case _hopper_type_ranked_ffa:
        result = m_universal.team_configuration.minimum_team_size;
        break;
    case _hopper_type_unranked_teams:
        result = m_universal.team_configuration.team_count;
        break;
    case _hopper_type_ranked_teams:
        result = m_universal.team_configuration.team_count;
        break;
    }
    return result;
}

#if defined(_XBOX) && !defined(__clang__)
inline long c_hopper_configuration::get_maximum_team_size() const
#else
long c_hopper_configuration::get_maximum_team_size() const
#endif
{
    long result = 1;
    switch (get_hopper_type())
    {
    case _hopper_type_unranked_teams:
        result = m_universal.team_configuration.maximum_team_size;
        break;
    case _hopper_type_ranked_teams:
        result = m_universal.team_configuration.maximum_team_size;
        break;
    }
    return result;
}

#if !defined(_XBOX) || defined(__clang__)
static s_port_matchmaking_search_clock g_search_clock;

unsigned int port_matchmaking_search_elapsed_ms()
{
    return g_search_clock.elapsed(network_time_get());
}

// The port's log (halo3.log) keeps every change of the network life cycle state, and why a matchmaking group was
// broken up: "it found players and then restarted the search" can then be read off a player's log.
extern "C" void port_write_error(const char *text);
static const char *const k_port_life_cycle_state_names[k_life_cycle_state_count] = {
    "none", "pre-game lobby", "start game", "in game", "end game (write stats)", "leaving", "joining",
    "matchmaking: start", "matchmaking: find match (client)", "matchmaking: find match",
    "matchmaking: find and assemble match", "matchmaking: assemble match", "matchmaking: arbitration",
    "matchmaking: select host", "matchmaking: prepare map", "in match", "end match (write stats)", "post-match",
};
extern "C" void port_matchmaking_note_disband(const char *where, int line)
{
    char text[160];
    csnzprintf(text, sizeof(text), "port: matchmaking: group broken up in %s (check %d); the search starts again\n", where, line);
    port_write_error(text);
}
#endif

void c_life_cycle_state_manager::set_current_state(e_life_cycle_state state, long entry_data_size, void *entry_data)
{
    if (m_current_state != state)
    {
#if !defined(_XBOX) || defined(__clang__)
        {
            char text[160];
            long from = (long)get_current_state();
            g_search_clock.transition(state >= _life_cycle_state_matchmaking_start &&
                state <= _life_cycle_state_matchmaking_assemble_match, network_time_get());
            csnzprintf(text, sizeof(text), "port: life cycle: %s -> %s\n",
                (from >= 0 && from < k_life_cycle_state_count) ? k_port_life_cycle_state_names[from] : "?",
                ((long)state >= 0 && (long)state < k_life_cycle_state_count) ? k_port_life_cycle_state_names[state] : "?");
            port_write_error(text);
        }
#endif
        c_life_cycle_state_handler *from_handler = m_handlers[get_current_state()];
        c_life_cycle_state_handler *to_handler = m_handlers[state];
        from_handler->exit(to_handler);
        m_current_state = state;
        to_handler->enter(from_handler, entry_data_size, entry_data);
    }
}

static __forceinline unsigned char life_cycle_manager_online_data_type(long property_id)
{
    return (unsigned char)k_online_property_data_type_map[property_id];
}
static __forceinline void life_cycle_manager_set_integer_property(e_controller_index controller_index, long property_id, long value)
{
    s_online_data data;
    data.type = life_cycle_manager_online_data_type(property_id);
    data.value.integer = value;
    managed_user_set_property(controller_index, (e_online_property_id)property_id, &data);
}
static __forceinline void life_cycle_manager_set_real_property(e_controller_index controller_index, long property_id, float value)
{
    s_online_data data;
    data.type = life_cycle_manager_online_data_type(property_id);
    data.value.real = value;
    managed_user_set_property(controller_index, (e_online_property_id)property_id, &data);
}

// @address 0x3f6240 ?update_advertised_session@c_life_cycle_state_handler@@KAXPBUs_matchmaking_session_properties@@@Z
void c_life_cycle_state_handler::update_advertised_session(const s_matchmaking_session_properties *session_properties)
{
    e_controller_index controller_index = user_interface_controller_get_first_xbox_live_signed_in_non_guest();
    if (controller_index == k_no_controller)
        controller_index = _controller0;
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_hopper_identifier, session_properties->hopper_identifier);
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_lowest_skill_level, session_properties->minimum_adjusted_skill_level);
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_highest_skill_level, session_properties->maximum_skill_level);
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_average_skill_level, session_properties->average_adjusted_skill_level);
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_average_experience_rating, session_properties->average_experience_rank);
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_session_of_quitters, (session_properties->composition_flags >> _network_session_matchmaking_composition_session_of_quitters_bit) & 1);
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_language_override, session_properties->language);
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_gamerzone_override, session_properties->gamer_zone);
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_country_code_override, session_properties->gamer_region);
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_mixed_skill_restricted, (session_properties->composition_flags >> _network_session_matchmaking_composition_enable_mixed_skill_restriction_bit) & 1);
    for (long i = 0; i < 9; i++)
        life_cycle_manager_set_integer_property(controller_index, 41 + i, (session_properties->party_can_join_mask & (1 << i)) != 0);
    life_cycle_manager_set_integer_property(controller_index, _online_property_id_nat_type, session_properties->nat_type);
    life_cycle_manager_set_real_property(controller_index, _online_property_id_average_mu, session_properties->average_mu);
}

// @address 0x3f6450 ?squad_session_host_abort_matchmaking@c_life_cycle_state_handler@@IAAXXZ
void c_life_cycle_state_handler::squad_session_host_abort_matchmaking()
{
    c_network_session *squad_session = get_manager()->get_active_squad_session();
    if (squad_session->is_host())
    {
        c_network_session_parameters *parameters = squad_session->get_session_parameters();
        bool abort_requested = true;
        parameters->m_parameters.matchmaking_abort_requested.request_change(&abort_requested);
    }
}

// @address 0x3f61b0 ?enter@c_life_cycle_state_handler@@UAAXPAV1@JPAX@Z
void c_life_cycle_state_handler::enter(c_life_cycle_state_handler *from_handler, long entry_data_size, void *entry_data)
{
    if (!test_flag(_life_cycle_state_handler_requires_group_session_bit) && !test_flag(_life_cycle_state_handler_allows_group_session_bit))
    {
        c_network_session *group_session = get_manager()->get_group_session();
        if (!group_session->disconnected() && !group_session->leaving_session())
        {
            group_session->leave_session();
        }
    }
}

void c_life_cycle_state_handler::exit(c_life_cycle_state_handler *to_handler)
{
}

// @address 0x233de8 ?handle_missing_required_session_parameter@c_life_cycle_state_handler@@UAAXW4e_network_session_type@@@Z
void c_life_cycle_state_handler::handle_missing_required_session_parameter(e_network_session_type session_type)
{
}

void c_life_cycle_state_handler::build_player_options(const s_network_session_player *player, unsigned long machine_valid_mask,
    const s_machine_identifier *machine_identifiers, const c_game_variant *variant, long matchmaking_hopper_identifier, long player_index, bool modify_skill_update_weight, long game_quality,
    game_player_options *player_options)
{
    player_options->valid = true;
    player_options->player_left_game = false;
    player_options->machine_identifier = machine_identifiers[player->peer_index];
    player_options->user_index = (short)player->peer_user_index;
    player_options->controller_index = player->controller_index;
    memcpy(&player_options->player_identifier, &player->player_identifier, sizeof(player_options->player_identifier));
    memcpy(&player_options->configuration_data, &player->player_data, sizeof(player_options->configuration_data));
    if (modify_skill_update_weight)
    {
        s_calculated_player_hopper_statistics *properties = &player_options->configuration_data.host.matchmaking;
        properties->skill_update_weight = multiplayer_game_hopper_compute_quality_adjusted_skill_update_weight(properties->skill_update_weight, game_quality);
        properties->skill_update_weight = min(max(properties->skill_update_weight * player->player_data.client.repeated_play_coefficient / 100, 1), 100);
    }
    if (!variant) return;
    if (variant->has_teams())
        player_options->configuration_data.host.team_index = min(max(player_options->configuration_data.host.team_index, _multiplayer_team_first), _multiplayer_team_last);
    else
        player_options->configuration_data.host.team_index = player_index;
}

// @address 0x3f6970 ?session_has_minimum_player_count_to_start_game_in_hopper@c_life_cycle_state_handler@@KA_NPBVc_network_session@@@Z
bool c_life_cycle_state_handler::session_has_minimum_player_count_to_start_game_in_hopper(const c_network_session *session)
{
    bool result = false;
    const c_hopper_configuration *hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    const c_network_session_membership *membership = session->get_session_membership();
    result = !hopper_configuration->is_ranked() && membership->get_player_count() >= hopper_configuration->get_minimum_player_count();
    return result;
}

void c_life_cycle_state_handler::get_matchmaking_progress_for_squad_search(s_life_cycle_matchmaking_progress *progress_out)
{
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *squad_session = manager->get_active_squad_session();
    const c_network_session_parameters *squad_parameters = squad_session->get_session_parameters();
    if (squad_parameters->m_parameters.matchmaking_search_preference.get_allowed()
        && squad_parameters->m_parameters.matchmaking_progress.get_allowed()
        && squad_parameters->m_parameters.matchmaking_progress_search_criteria.get_allowed()
        && squad_parameters->m_parameters.matchmaking_hopper_list.get_allowed()
        && squad_parameters->m_parameters.matchmaking_hopper.get_allowed())
    {
        const s_replicated_life_cycle_matchmaking_progress *matchmaking_progress = squad_parameters->m_parameters.matchmaking_progress.get();
        if (matchmaking_progress->progress_type == _life_cycle_matchmaking_progress_searching_for_match)
        {
            const e_matchmaking_search_preference *search_preference = squad_parameters->m_parameters.matchmaking_search_preference.get();
            const s_replicated_life_cycle_matchmaking_progress_search_criteria *search_criteria =
                squad_parameters->m_parameters.matchmaking_progress_search_criteria.get();
            progress_out->type = _life_cycle_matchmaking_progress_searching_for_match;
            progress_out->search_preference = *search_preference;
            progress_out->searching_for_match = matchmaking_progress->searching;
            progress_out->replicated_search_criteria = *search_criteria;
            progress_out->replicated_search_criteria.searching_skill_range_min = matchmaking_progress->searching.searching_skill_min;
            progress_out->replicated_search_criteria.searching_skill_range_max = matchmaking_progress->searching.searching_skill_max;
            const c_network_session_membership *membership = squad_session->get_session_membership();
            const s_network_session_matchmaking_hopper_list *hopper_list = squad_parameters->m_parameters.matchmaking_hopper_list.get();
            const s_network_session_matchmaking_hopper *hopper = squad_parameters->m_parameters.matchmaking_hopper.get();
            for (long hopper_index = 0; hopper_index < hopper_list->hopper_count; ++hopper_index)
            {
                if (hopper_list->hoppers[hopper_index].hopper_identifier == hopper->hopper_identifier)
                {
                    ::utf8_string_to_wchar_string(
                        (utf8 const *)hopper_list->hoppers[hopper_index].name, (wchar_t *)(progress_out->hopper_name), 32, (long *)(0));
                    break;
                }
            }
            progress_out->hopper_is_ranked_value = hopper->is_ranked;
            progress_out->hopper_is_team_value = hopper->team_game;
            progress_out->current_group_player_count = 0;
            progress_out->current_squad_player_count = membership->get_player_count();
        }
    }
}

void c_life_cycle_state_handler::get_matchmaking_progress_for_setting_up_match(s_life_cycle_matchmaking_progress *progress_out)
{
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *squad_session = manager->get_active_squad_session();
    c_network_session *group_session = manager->get_group_session();
    const c_network_session_parameters *squad_parameters = squad_session->get_session_parameters();
    const c_network_session_parameters *group_parameters = group_session->get_session_parameters();
    if (group_parameters->m_parameters.matchmaking_progress.get_allowed()
        && squad_parameters->m_parameters.matchmaking_hopper_list.get_allowed()
        && squad_parameters->m_parameters.matchmaking_hopper.get_allowed()
        && squad_parameters->m_parameters.matchmaking_search_preference.get_allowed()
        && squad_parameters->m_parameters.matchmaking_progress_search_criteria.get_allowed())
    {
        const s_replicated_life_cycle_matchmaking_progress *matchmaking_progress = group_parameters->m_parameters.matchmaking_progress.get();
        if (matchmaking_progress->progress_type == _life_cycle_matchmaking_progress_setting_up_match)
        {
            const e_matchmaking_search_preference *search_preference = squad_parameters->m_parameters.matchmaking_search_preference.get();
            const s_replicated_life_cycle_matchmaking_progress_search_criteria *search_criteria =
                squad_parameters->m_parameters.matchmaking_progress_search_criteria.get();
            progress_out->type = _life_cycle_matchmaking_progress_setting_up_match;
            progress_out->replicated_search_criteria = *search_criteria;
            progress_out->search_preference = *search_preference;
            const c_network_session_membership *group_membership = group_session->get_session_membership();
            const c_network_session_membership *squad_membership = squad_session->get_session_membership();
            const s_network_session_matchmaking_hopper_list *hopper_list = squad_parameters->m_parameters.matchmaking_hopper_list.get();
            const s_network_session_matchmaking_hopper *hopper = squad_parameters->m_parameters.matchmaking_hopper.get();
            for (long hopper_index = 0; hopper_index < hopper_list->hopper_count; ++hopper_index)
            {
                if (hopper_list->hoppers[hopper_index].hopper_identifier == hopper->hopper_identifier)
                {
                    ::utf8_string_to_wchar_string(
                        (utf8 const *)hopper_list->hoppers[hopper_index].name, (wchar_t *)(progress_out->hopper_name), 32, (long *)(0));
                    break;
                }
            }
            progress_out->hopper_is_ranked_value = hopper->is_ranked;
            progress_out->hopper_is_team_value = hopper->team_game;
            progress_out->current_squad_player_count = squad_membership->get_player_count();
            progress_out->current_group_player_count = group_membership->get_player_count();
        }
    }
}

void c_life_cycle_state_handler::update_search_progress(const c_matchmaking_seeker *matchmaking_seeker, bool in_desperation, unsigned long desperation_start_time)
{
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *squad_session = manager->get_active_squad_session();
    if (matchmaking_seeker->search_in_progress())
    {
        c_network_session_parameters *squad_parameters = squad_session->get_session_parameters();
        s_replicated_life_cycle_matchmaking_progress progress;
        memset(&progress, 0, sizeof(progress));
        progress.progress_type = _life_cycle_matchmaking_progress_searching_for_match;
        progress.searching.contacted_session_count = matchmaking_seeker->get_total_sessions_contacted_count();
        progress.searching.potential_session_count = matchmaking_seeker->get_current_sessions_joinable_count();
        progress.searching.search_stage = matchmaking_seeker->get_session_search_stage();
        progress.searching.search_queries_submitted = matchmaking_seeker->get_total_session_search_count() % 63;
        matchmaking_seeker->get_current_skill_range(&progress.searching.searching_skill_min, &progress.searching.searching_skill_max);
        squad_parameters->m_parameters.matchmaking_progress.set(&progress);
        bool search_active = false;
        squad_parameters->m_parameters.matchmaking_suppress_progress.set(&search_active);
    }
}

static __forceinline bool life_cycle_manager_session_established(const c_network_session *session)
{
    return (unsigned long)session->m_local_state >= _network_session_state_peer_established && (unsigned long)session->m_local_state < _network_session_state_election;
}

// @address 0x3f6f38 ?all_squad_peers_established_in_group@c_life_cycle_state_handler@@IAA_NXZ
bool c_life_cycle_state_handler::all_squad_peers_established_in_group()
{
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *squad_session = manager->get_active_squad_session();
    const c_network_session_membership *squad_membership = squad_session->get_session_membership();
    c_network_session *group_session = manager->get_group_session();
    const c_network_session_membership *group_membership = group_session->get_session_membership();
    bool result = false;
    if (life_cycle_manager_session_established(squad_session)
        && squad_membership->all_peers_established()
        && life_cycle_manager_session_established(group_session)
        && group_membership->all_peers_established())
    {
        result = true;
        for (long squad_peer_index = (squad_membership)->get_first_peer(); squad_peer_index != -1;
             squad_peer_index = (squad_membership)->get_next_peer(squad_peer_index))
        {
            bool found = false;
            const s_network_session_peer *squad_peer = squad_membership->get_peer(squad_peer_index);
            for (long group_peer_index = (group_membership)->get_first_peer(); group_peer_index != -1;
                 group_peer_index = (group_membership)->get_next_peer(group_peer_index))
            {
                const s_network_session_peer *group_peer = group_membership->get_peer(group_peer_index);
                if (transport_secure_address_compare(&squad_peer->secure_address, &group_peer->secure_address))
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                result = false;
                break;
            }
        }
    }
    return result;
}





// @address 0x3f70a0 ?get_searching_party_values@@YAXPBUs_network_session_matchmaking_composition@@PBVc_hopper_configuration@@PAJ2PA_N@Z
void get_searching_party_values(const s_network_session_matchmaking_composition *composition,
    const c_hopper_configuration *hopper_configuration, long *searching_party_size_min_out, long *searching_party_size_max_out, bool *search_party_big_and_mixed_out)
{
    long minimum = -1;
    long maximum = -1;
    bool flag = (composition->session_properties.composition_flags & (1 << _network_session_matchmaking_composition_enable_mixed_skill_restriction_bit)) != 0;
    for (long party_size = hopper_configuration->m_universal.minimum_party_size; party_size <=
        hopper_configuration->m_universal.maximum_party_size; party_size++)
    {
        if (composition->session_properties.party_can_join_mask & (1 << (party_size - 1)))
        {
            if (minimum == -1 || minimum > party_size)
                minimum = party_size;
            if (maximum == -1 || maximum <= party_size)
                maximum = party_size;
        }
    }
    if (minimum == -1)
        minimum = 1;
    if (maximum == -1)
        maximum = 1;
    *searching_party_size_min_out = minimum;
    *searching_party_size_max_out = maximum;
    *search_party_big_and_mixed_out = flag;
}
// @address 0x8e64d8 network_time_globals
// @address 0x3f7388 life_cycle_state_handler_update_group_qos_listener_data
extern "C" void life_cycle_state_handler_update_group_qos_listener_data(c_life_cycle_state_handler *handler, s_qos_listener_data *qos_listener_data)
{
    unsigned long last_update = qos_listener_data->update_time;
    unsigned long now = network_time_globals.time_locked ? network_time_globals.time_locked_timestamp : GetTickCount();
    if ((long)(now - last_update) >= 1000)
    {
        s_transport_session_description description;
        s_transport_qos_listener_stats address;
        if (::managed_session_get_security_information(handler->get_manager()->get_group_session()->managed_session_index(), false,
                &description, 0) &&
            transport_qos_listener_get_stats(&description, &address))
        {
            if (!qos_listener_data->logged_initial)
                qos_listener_data->logged_initial = true;
            qos_listener_data->qos_listener_stats = address;
        }
        qos_listener_data->update_time = network_time_globals.time_locked ? network_time_globals.time_locked_timestamp : GetTickCount();
    }
}

// @address 0x3f7478 life_cycle_state_handler_all_peers_have_main_menu_ready
extern "C" bool life_cycle_state_handler_all_peers_have_main_menu_ready(c_life_cycle_state_handler *handler, c_network_session *session)
{
    bool result = true;
    const c_network_session_membership *membership = session->get_session_membership();
    for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
        peer_index = (membership)->get_next_peer(peer_index))
    {
        const s_network_session_peer *peer = &membership->m_shared_network_membership.peers[peer_index];
        if (peer->properties.peer_map_id != _map_id_mainmenu)
            return false;
        if (peer->properties.peer_map_status == _network_session_map_status_none || peer->properties.peer_map_status == _network_session_map_status_precaching)
            result = false;
    }
    return result;
}


struct s_game_context;


struct s_owner;




// @address 0x3f7c10 ?set@?$c_generic_network_session_parameter@Us_replicated_life_cycle_matchmaking_progress_search_criteria@@@@QAA_NPBUs_replicated_life_cycle_matchmaking_progress_search_criteria@@@Z
template<> bool c_generic_network_session_parameter<s_replicated_life_cycle_matchmaking_progress_search_criteria>::set(const
    s_replicated_life_cycle_matchmaking_progress_search_criteria *settings)
{
    bool success = false;
    if (this->set_allowed()) {
        if (memcmp(&m_data, settings, sizeof(m_data)) != 0 || !(m_flags & FLAG(_network_session_parameter_valid_bit))) {
            m_data = *settings;
            m_flags |= FLAG(_network_session_parameter_valid_bit);
            for (int i = 0; i < 16; i++)
                m_transmitted_peer_updates[i] = 0;
            notify_set_update_required();
        }
        success = true;
    }
    return success;
}

// @address 0x3f7b28 ?set@?$c_generic_network_session_parameter@Us_replicated_life_cycle_matchmaking_progress@@@@QAA_NPBUs_replicated_life_cycle_matchmaking_progress@@@Z
template<> bool c_generic_network_session_parameter<s_replicated_life_cycle_matchmaking_progress>::set(const
    s_replicated_life_cycle_matchmaking_progress *settings)
{
    bool success = false;
    if (this->set_allowed()) {
        if (memcmp(&m_data, settings, sizeof(m_data)) != 0 || !(m_flags & FLAG(_network_session_parameter_valid_bit))) {
            m_data = *settings;
            m_flags |= FLAG(_network_session_parameter_valid_bit);
            for (int i = 0; i < 16; i++)
                m_transmitted_peer_updates[i] = 0;
            notify_set_update_required();
        }
        success = true;
    }
    return success;
}

// @address 0x3f6920 ?disband_group_session@c_life_cycle_state_handler@@IAAXXZ
void c_life_cycle_state_handler::disband_group_session()
{
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *group_session = manager->get_group_session();
    c_network_session_parameters *parameters = group_session->get_session_parameters();
    group_session->get_session_membership_for_update()->set_slot_counts(0, 0, false);
    parameters->m_parameters.session_mode.set(_network_session_mode_matchmaking_disbanding);
}




// @address 0x3f7518 life_cycle_state_handler_update_main_menu_precaching
extern "C" void life_cycle_state_handler_update_main_menu_precaching(void)
{
    bool active = false;
    game_globals_storage *globals = tls_game_globals();
    char path[128];
    if (globals != 0 && globals->game_in_progress && !globals->initializing && globals->map_active)
        active = true;
    if (active && globals->options.game_mode == _game_mode_multiplayer && globals->game_finished != 0) {
        internal_critical_section_enter(k_crit_section_levels);
        path[0] = 0;
        strncpy(path, g_level_globals.main_menu.scenario_file, 128);
        path[127] = 0;
        internal_critical_section_leave(k_crit_section_levels);
        main_load_map_with_insertion_point(-1, path, _map_load_type_pending);
    }
}


static __forceinline const c_game_variant *life_cycle_manager_get_variant(const c_network_session_parameter_game_variant *parameter)
{
    const c_game_variant *result = 0;
    if (parameter->get_allowed() && parameter->m_data.valid)
        result = &parameter->m_data.game_variant;
    return result;
}

static __forceinline void life_cycle_manager_extract_machine_identifier(const s_transport_secure_address *address, s_machine_identifier *identifier)
{
    memcpy(identifier, address->identifier, sizeof(*identifier));
}

static __forceinline bool life_cycle_manager_participants_available(long session_type, const c_network_session_parameters *parameters)
{
    bool result = false;
    if (session_type == _network_session_type_squad && parameters->m_parameters.initial_participants.get_allowed())
    {
        const game_machine_options *machines = 0;
        const game_player_options *players = 0;
        if (parameters->m_parameters.initial_participants.get(&machines, &players) && machines && players)
            result = true;
    }
    return result;
}

static __forceinline bool life_cycle_manager_session_is_squad(long type)
{
    unsigned char result = type == _network_session_type_squad;
    return result;
}

// @rdata 0x82026950..0x82026958
extern "C" {
const long life_cycle_manager_skill_bounds[2] = { 1, 50 };
}
// @rdata-end
static __forceinline const long &life_cycle_manager_pin_skill(const long &value)
{
    const long &pinned = value > life_cycle_manager_skill_bounds[0] ? value : life_cycle_manager_skill_bounds[0];
    return pinned < life_cycle_manager_skill_bounds[1] ? pinned : life_cycle_manager_skill_bounds[1];
}



static __forceinline bool life_cycle_manager_team_based(const c_hopper_configuration *hopper)
{
    return hopper->m_universal.hopper_type == _hopper_type_unranked_teams || hopper->m_universal.hopper_type == _hopper_type_ranked_teams;
}
static __forceinline long life_cycle_manager_minimum_team_size(const c_hopper_configuration *hopper)
{
    long result = 1;
    if (hopper->m_universal.hopper_type == _hopper_type_unranked_teams || hopper->m_universal.hopper_type == _hopper_type_ranked_teams)
        result = hopper->m_universal.team_configuration.minimum_team_size;
    return result;
}
static __forceinline bool life_cycle_manager_keep_parties(const c_hopper_configuration *hopper)
{
    bool result = false;
    switch (hopper->m_universal.hopper_type)
    {
    case _hopper_type_ranked_ffa: case _hopper_type_ranked_teams: result = false; break;
    case _hopper_type_unranked_ffa: case _hopper_type_unranked_teams: result = true; break;
    }
    return result;
}

static __forceinline long life_cycle_manager_team_count(const c_hopper_configuration *hopper)
{
    long result = 0;
    switch (hopper->m_universal.hopper_type)
    {
    case _hopper_type_unranked_ffa: case _hopper_type_ranked_ffa: result = hopper->m_universal.team_configuration.minimum_team_size; break;
    case _hopper_type_unranked_teams: case _hopper_type_ranked_teams: result = hopper->m_universal.team_configuration.team_count; break;
    }
    return result;
}
static __forceinline long life_cycle_manager_maximum_team_size(const c_hopper_configuration *hopper)
{
    long result = 1;
    if (hopper->m_universal.hopper_type == _hopper_type_unranked_teams || hopper->m_universal.hopper_type == _hopper_type_ranked_teams)
        result = hopper->m_universal.team_configuration.maximum_team_size;
    return result;
}
static __forceinline long life_cycle_manager_team_imbalance(const c_hopper_configuration *hopper)
{
    long result = 0;
    switch (hopper->m_universal.hopper_type)
    {
    case _hopper_type_unranked_teams: if (hopper->m_universal.team_configuration.configuration.unranked.allow_uneven_teams) result = 15; break;
    case _hopper_type_ranked_teams: result = hopper->m_universal.team_configuration.configuration.ranked.maximum_team_imbalance; break;
    }
    return result;
}

static __forceinline bool life_cycle_manager_single_unranked_party(
    const c_hopper_configuration *hopper, const s_network_session_matchmaking_composition *composition)
{
    bool result = false;
    if (!hopper->is_ranked() && composition->party_count == 1)
        result = true;
    return result;
}

static __forceinline bool life_cycle_manager_not(const bool &value) { return !value; }

// @address 0x3f75f8 ?pick_teams_for_group_internal@c_life_cycle_state_handler@@AAA_N_NK@Z
bool c_life_cycle_state_handler::pick_teams_for_group_internal(bool apply_teams_to_session, unsigned long party_exclude_mask)
{
    bool result = false;
    c_network_session *session = get_manager()->get_group_session();
    const c_hopper_configuration *hopper = multiplayer_game_hoppers_get_hopper_configuration(
        session->get_session_parameters()->m_parameters.matchmaking_hopper.get()->hopper_identifier);
    s_network_session_matchmaking_composition composition;
    network_session_build_matchmaking_composition(session, &composition);
    long teams[16];
    memset(teams, -1, sizeof(teams));
    if (life_cycle_manager_team_based(hopper))
    {
        long player_count = 0;
        s_network_team_picker_player players[16];
        memset(players, 0, sizeof(players));
        for (long player_index = 0; player_index < 16; ++player_index)
        {
            if ((composition.session_properties.player_valid_flags[player_index >> 5] & (1 << (player_index & 31))) != 0)
            {
                const s_matchmaking_session_player_properties *properties = &composition.session_properties.players[player_index];
                const s_network_session_player_matchmaking_composition *player = &composition.players[player_index];
                if (!(party_exclude_mask & (1 << properties->party_index)))
                {
                    players[player_count].skill = player->skill_level;
                    players[player_count].squad_index = properties->party_index;
                    players[player_count].peer_index = properties->peer_index;
                    ++player_count;
                }
            }
        }
        if (player_count > 0)
            result = network_team_picker_pick_teams(life_cycle_manager_team_count(hopper), life_cycle_manager_minimum_team_size(hopper),
                life_cycle_manager_maximum_team_size(hopper), life_cycle_manager_team_imbalance(hopper),
                    !life_cycle_manager_keep_parties(hopper), life_cycle_manager_single_unranked_party(hopper, &composition),
                true, true, player_count, players, 0, teams);
    }
    else
    {
        long count = 0;
        for (long player_index = 0; player_index < 16; ++player_index)
        {
            if ((composition.session_properties.player_valid_flags[player_index >> 5] & (1 << (player_index & 31))) != 0)
            {
                teams[count] = count;
                ++count;
            }
        }
        result = true;
    }
    if (result && apply_teams_to_session)
    {
        c_network_session_membership *membership = session->get_session_membership_for_update();
        long count = 0;
        for (long player_index = 0; player_index < 16; ++player_index)
        {
            if (membership->is_player_valid(player_index))
                membership->m_shared_network_membership.players[player_index].player_data.host.team_index = teams[count++];
        }
        membership->increment_update();
    }
    return result;
}






static __forceinline void life_cycle_manager_join_local_squad()
{
    g_network_join_data.group_join_result = _life_cycle_join_result_in_progress;
    memset(&g_network_join_data.requested_group_join, 0, sizeof(g_network_join_data.requested_group_join));
    g_network_join_data.request_join_squad_to_group = true;
    g_network_join_data.request_join_group_to_group = false;
    g_network_join_data.requested_group_join.session_class = _network_session_class_xbox_live;
}

// @address 0x3f64a8 ?setup_initial_participants@c_life_cycle_state_handler@@IAA_NPAVc_network_session@@@Z
bool c_life_cycle_state_handler::setup_initial_participants(c_network_session *session)
{
    bool result = false;
    if (session->m_local_state == _network_session_state_host_established)
    {
        const c_network_session_membership *membership = session->get_session_membership();
        c_network_session_parameters *parameters = session->get_session_parameters();
        do
        {
            if (session->m_session_type == _network_session_type_squad && parameters->m_parameters.ui_game_mode.get() && *parameters->m_parameters.ui_game_mode.get() == _gui_game_setup_mode_theater)
                break;
            if (session->m_session_type == _network_session_type_squad && parameters->m_parameters.initial_participants.get_allowed())
            {
                const game_machine_options *existing_machines = 0;
                const game_player_options *existing_players = 0;
                if (parameters->m_parameters.initial_participants.get(&existing_machines, &existing_players) && existing_machines && existing_players)
                    break;
            }
            const c_game_variant *variant = 0;
            unsigned long hopper = 0xffff;
            game_player_options players[16];
            game_machine_options machines;
            memset(&machines, 0, sizeof(machines));
            memset(players, 0, sizeof(players));
            if (session->m_session_type == _network_session_type_group)
                hopper = parameters->m_parameters.matchmaking_hopper.get()->hopper_identifier;
            if (session->m_session_type == _network_session_type_squad && parameters->m_parameters.game_variant.get_allowed())
            {
                variant = life_cycle_manager_get_variant(&parameters->m_parameters.game_variant);
            }
            unsigned long machine_valid_mask = membership->get_peer_valid_mask();
            machines.machine_valid_mask = machine_valid_mask;
            long peer = (membership)->get_first_peer();
            if (peer != -1)
            {
                for (; peer != -1; peer = (membership)->get_next_peer(peer))
                {
                    const s_transport_secure_address *address = membership->get_peer_address(peer);
                    life_cycle_manager_extract_machine_identifier(address, &machines.machine_identifiers[peer]);
                }
                machine_valid_mask = machines.machine_valid_mask;
            }
            long quality = 0;
            bool adjust_skill = false;
            if (session->m_session_type == _network_session_type_group)
            {
                adjust_skill = true;
                quality = multiplayer_game_hopper_compute_match_quality(membership);
            }
            for (long player = (membership)->get_first_player(); player != -1;
                player = (membership)->get_next_player(player))
            {
                const s_network_session_player *session_player = &membership->m_shared_network_membership.players[player];
                if (membership->m_shared_network_membership.players[player].controller_index != -1)
                    build_player_options(session_player, machine_valid_mask, machines.machine_identifiers, variant, hopper, player, adjust_skill,
                        quality, &players[player]);
            }
            parameters->m_parameters.initial_participants.set(&machines, players);
        } while (false);
        result = true;
    }
    return result;
}

// @address 0xa3820 ?update_handle_session_states@c_life_cycle_state_manager@@AAAXXZ
void c_life_cycle_state_manager::update_handle_session_states()
{
    c_network_session *group = get_group_session();
    c_network_session *squad = get_active_squad_session();
    c_life_cycle_state_handler *handler = get_current_state_handler();
    if (inl_test_flag(handler->get_handler_flags(), _life_cycle_state_handler_live_disconnection_returns_to_pre_game_bit) && !online_is_connected_to_live())
    {
        bool leaving = false;
        request_state_change(_life_cycle_state_leaving, sizeof(leaving), &leaving);
    }
    unsigned char handler_flags = handler->get_handler_flags();
    if (inl_test_flag(handler_flags, _life_cycle_state_handler_requires_group_session_bit))
    {
        if (group->disconnected())
        {
            if (inl_test_flag(handler_flags, _life_cycle_state_handler_group_session_disconnect_recreates_group_bit))
            {
                long squad_state = squad->m_local_state;
                if (life_cycle_manager_states_established(squad) && squad->get_session_parameters()->m_parameters.matchmaking_hopper.get_allowed())
                    life_cycle_manager_join_local_squad();
                else
                {
                    if (squad_state != _network_session_state_none)
                        squad->disband_and_reestablish_as_host(false);
                    else
                        network_life_cycle_create_local_squad(_network_session_class_xbox_live);
                    request_state_change(_life_cycle_state_none, 0, 0);
                    squad->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_idle);
                }
            }
            if (inl_test_flag(handler->get_handler_flags(), _life_cycle_state_handler_group_session_disconnect_leaves_squad_bit))
            {
                long squad_state = squad->m_local_state;
                if (life_cycle_manager_states_established(squad) && squad->is_host() && squad->get_session_membership()->get_peer_count() == 1)
                {
                    request_state_change(_life_cycle_state_matchmaking_start, sizeof(k_default_matchmaking_start_data), k_default_matchmaking_start_data);
                    squad->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_matchmaking_start);
                }
                else
                {
                    if (squad_state != _network_session_state_none)
                        squad->disband_and_reestablish_as_host(false);
                    else
                        network_life_cycle_create_local_squad(_network_session_class_xbox_live);
                    request_state_change(_life_cycle_state_none, 0, 0);
                    squad->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_idle);
                }
            }
        }
    }
    else if ((handler_flags & (1 << _life_cycle_state_handler_allows_group_session_bit)) == 0 && !group->disconnected() && !group->leaving_session())
    {
        group->leave_session();
    }
    if (inl_test_flag(handler->get_handler_flags(), _life_cycle_state_handler_requires_squad_session_bit))
    {
        if (squad->leaving_session())
        {
            bool leaving = false;
            request_state_change(_life_cycle_state_leaving, sizeof(leaving), &leaving);
        }
        else if (squad->disconnected())
            request_state_change(_life_cycle_state_none, 0, 0);
    }
}

// @address 0x3f7148 ?update_matchmaking_search_criteria@c_life_cycle_state_handler@@IAAX_N@Z
void c_life_cycle_state_handler::update_matchmaking_search_criteria(bool use_group_for_party_size)
{
    const c_hopper_configuration *hopper = multiplayer_game_hoppers_get_current_hopper_configuration();
    if (hopper)
    {
        c_life_cycle_state_manager *manager = get_manager();
        c_network_session *squad = manager->get_active_squad_session();
        c_network_session_parameters *parameters = squad->get_session_parameters();
        s_network_session_matchmaking_composition composition;
        if (network_session_build_matchmaking_composition(squad, &composition) == _network_session_matchmaking_composition_build_result_success)
        {
            s_replicated_life_cycle_matchmaking_progress_search_criteria criteria = {};
            long minimum_skill = composition.session_properties.maximum_skill_level;
            long maximum_skill = composition.session_properties.minimum_adjusted_skill_level;
            criteria.party_skill_range_min = maximum_skill;
            criteria.party_skill_range_max = minimum_skill;
            criteria.searching_skill_range_min = life_cycle_manager_pin_skill(minimum_skill -
                multiplayer_game_hopper_compute_skill_match_delta(minimum_skill));
            criteria.searching_skill_range_max = life_cycle_manager_pin_skill(maximum_skill +
                multiplayer_game_hopper_compute_skill_match_delta(maximum_skill));
            if (use_group_for_party_size && network_session_build_matchmaking_composition(manager->get_group_session(), &composition) !=
                _network_session_matchmaking_composition_build_result_success)
            {
                criteria.searching_party_size_min = hopper->m_universal.minimum_party_size;
                criteria.searching_party_size_max = hopper->m_universal.maximum_party_size;
            }
            else
                get_searching_party_values(&composition, hopper, &criteria.searching_party_size_min, &criteria.searching_party_size_max,
                    &criteria.search_party_big_and_mixed);
            criteria.hopper_required_player_count = hopper->get_minimum_player_count();
            criteria.hopper_preferred_player_count = hopper->get_maximum_player_count();
            parameters->m_parameters.matchmaking_progress_search_criteria.set(&criteria);
        }
    }
}


static __forceinline unsigned short life_cycle_manager_get_current_hopper_identifier()
{
    unsigned short hopper_identifier = 0xffff;
    if (multiplayer_game_hoppers_get_current_hopper_configuration())
        hopper_identifier = multiplayer_game_hoppers_get_current_hopper_configuration()->m_universal.hopper_identifier;
    return hopper_identifier;
}

static __forceinline void life_cycle_manager_set_ready_hopper_identifier(unsigned short hopper_identifier, e_session_game_start_error error)
{
    session_interface_globals.peer.hopper_identifier = hopper_identifier;
    session_interface_globals.peer.hopper_error = error;
}

// @address 0x3f72b8 ?matchmaking_update_required_files_for_hopper@c_life_cycle_state_handler@@IAAXXZ
void c_life_cycle_state_handler::matchmaking_update_required_files_for_hopper()
{
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *squad = manager->get_active_squad_session();
    c_network_session_parameters *parameters = squad->get_session_parameters();
    unsigned short hopper_identifier = 0xffff;
    unsigned short current_hopper_identifier = life_cycle_manager_get_current_hopper_identifier();
    if (parameters->m_parameters.matchmaking_hopper.get_allowed())
        hopper_identifier = parameters->m_parameters.matchmaking_hopper.get()->hopper_identifier;
    if (hopper_identifier != 0xffff && hopper_identifier != current_hopper_identifier)
        multiplayer_game_hopper_set_active_hopper_and_request_game_set(hopper_identifier, false, 0);
    e_session_game_start_error error = multiplayer_game_hopper_check_required_files(true, hopper_identifier != 0xffff);
    life_cycle_manager_set_ready_hopper_identifier(hopper_identifier, error);
}
// @address 0xa3520 life_cycle_state_manager_update_messaging
extern "C" void life_cycle_state_manager_update_messaging(c_life_cycle_state_manager *manager)
{
    c_network_session *squad = manager->get_active_squad_session();
    if (life_cycle_manager_states_established(squad) && game_in_progress() && tls_game_globals()->options.game_mode == _game_mode_ui_shell) {
        c_network_session_parameters *parameters = squad->get_session_parameters();
        s_transport_secure_identifier identifier;
        if (managed_session_get_id(squad->managed_session_index(), &identifier)) {
            manager->m_matchmaking_messaging_session_identifier = identifier;
            manager->m_matchmaking_messaging_session_identifier_valid = true;
        }
        if (manager->m_matchmaking_messaging_session_identifier_valid) {
            if (parameters->m_parameters.matchmaking_messaging.get_allowed()) {
                const s_network_session_parameter_matchmaking_messaging *game_end = parameters->m_parameters.matchmaking_messaging.get();
                c_network_session_membership *membership = squad->get_session_membership_for_update();
                long local_peer = membership->m_local_peer_index;
                long player_sequence = 0x100000;
                for (long player = (membership)->get_first_player(); player != -1;
                    player = (membership)->get_next_player(player))
                {
                    if (membership->m_shared_network_membership.players[player].peer_index == local_peer &&
                        player_sequence > membership->m_shared_network_membership.players[player].player_sequence_number)
                        player_sequence = membership->m_shared_network_membership.players[player].player_sequence_number;
                }
                if (game_end->display_cookie != manager->m_matchmaking_messaging_current_cookie && player_sequence < game_end->player_sequence_number) {
                    switch (game_end->type) {
                    case _network_session_parameter_matchmaking_messaging_idle_controller: g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__party_leader_idle_controller, 0, 0, k_any_controller, false, true); break;
                    case _network_session_parameter_matchmaking_messaging_search_timed_out: g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__matchmaking_search_timed_out, 0, 0, k_any_controller, false, true); break;
                    case _network_session_parameter_matchmaking_messaging_restarting_search: g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__toast_restarting_search, 0, 0, k_any_controller, false, false); break;
                    case _network_session_parameter_matchmaking_messaging_rematch_error: g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__rematch_error_encountered, 0, 0, k_any_controller, false, false); break;
                    case _network_session_parameter_matchmaking_messaging_campaign_quit_error:
                        if (parameters->m_parameters.request_campaign_quit.get_allowed()) {
                            const s_network_session_parameter_request_campaign_quit *campaign_quit = parameters->m_parameters.request_campaign_quit.get();
                            if (campaign_quit->quit_reason != _campaign_quit_reason_none) {
                                if (campaign_quit->quit_reason == _campaign_quit_reason_quit_from_ui) {
                                    if (campaign_quit->quitting_peer != squad->get_session_membership_for_update()->m_local_peer_index)
                                        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__player_quit_from_campaign_error, 0, 0, k_any_controller, false, true);
                                } else if (campaign_quit->quit_reason == _campaign_quit_reason_player_left)
                                    g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__player_dropped_from_campaign_error, 0, 0, k_any_controller, false, true);
                            }
                        }
                        break;
                    }
                }
                manager->m_matchmaking_messaging_current_cookie = game_end->display_cookie;
            } else manager->m_matchmaking_messaging_current_cookie = -1;
        }
    }
    e_life_cycle_state state = manager->get_current_state();
    bool matchmaking = false;
    if (state >= _life_cycle_state_matchmaking_assemble_match && (state <= _life_cycle_state_matchmaking_prepare_map || state == _life_cycle_state_post_match)) matchmaking = true;
    if (matchmaking && manager->get_group_session()->m_local_state == _network_session_state_election)
        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__toast_matchmaking_problem_migration, 0, 0, k_any_controller, false, false);
}

// @address 0x2691c k_default_matchmaking_start_data
