#include "networking/logic/life_cycle/life_cycle_matchmaking_quality.h"
#include "game/multiplayer_game_hopper_globals.h"
// networkinglibxbox/life_cycle_handler_matchmaking_find_and_assemble_match.obj: from the records 0x3e53f8 0x3e5458 0x3e5520 0x3e5628 0x3e56f0 0x3e5888 0x3e5960 0x3e5a38 0x3e5c10 0x3e60a0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "game/player_types.h"
#include "networking/logic/logic_matchmaking_seeker.h"
#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/logic/logic_session_tracker_unsuitable_reason_types.h"
#include "networking/logic/logic_matchmaking_composition_types.h"
#include "cseries/cseries_wrapped.h"
#include "networking/logic/network_session_interface.h"
#include "networking/logic/network_join.h"
#include "networking/logic/network_join_queue_types.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include "networking/session/network_session_membership.h"
#include "networking/session/network_session_parameters.h"
#include "networking/session/network_session_parameters_session.h"
#include "networking/session/network_session.h"
#include "networking/transport/transport_security_types.h"
#include "networking/session_tracker_globals_types.h"
#include "networking/life_cycle_session_address_state_types.h"
#include "networking/life_cycle_qos_request_types.h"
#include "networking/suitable_matchmaking_session_types.h"
#include "networking/logic/life_cycle/life_cycle_manager.h"
#include "cseries/crt_xdk.h"
#include <string.h>
#include "game/hopper_configuration.h"
#include "networking/logic/life_cycle/life_cycle_state_transition_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "networking/logic/port_matchmaking_search.h"
#endif
#include "networking/logic/logic_matchmaking_composition.h"
#include "networking/logic/logic_matchmaking_composition_data_types.h"
#include "networking/logic/logic_matchmaking_seeker_search_types.h"
#include "networking/logic/logic_session_tracker.h"
#include "networking/logic/session_tracker_class.h"
#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"
#include "networking/network_time_types.h"
#include "networking/logic/life_cycle/life_cycle_handler_matchmaking_find_and_assemble_match_internals.h"
#include "networking/transport/transport_platform_types.h"

// @address 0x8e64d8 network_time_globals
// @address 0x3fe150 ?get_established_peer_count@c_network_session_membership@@QBAJXZ
long c_network_session_membership::get_established_peer_count() const
{
    long established_peer_count = 0;
    for (long peer_index = get_first_peer(); peer_index != -1; peer_index = get_next_peer(peer_index))
    {
        if (is_peer_established(peer_index))
            established_peer_count++;
    }
    return established_peer_count;
}

// @address 0x3fe448 ?update_for_state_transition@c_life_cycle_state_handler_matchmaking_find_and_assemble_match@@UAA?AW4e_life_cycle_state_transition_type@@XZ
e_life_cycle_state_transition_type c_life_cycle_state_handler_matchmaking_find_and_assemble_match::update_for_state_transition()
{
    c_life_cycle_state_manager *m_manager = this->m_manager;
    c_network_session *squad = m_manager->m_active_squad_session;
    c_network_session *group = m_manager->m_group_session;
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;
    if (squad->is_host()) {
        switch (squad->get_session_parameters()->m_parameters.session_mode.get()) {
        case _network_session_mode_matchmaking_searching:
            result = _life_cycle_state_transition_unchanged;
            break;
        case _network_session_mode_matchmaking_start:
            {
                int start_mode = 0;
                m_manager->request_state_change(_life_cycle_state_matchmaking_start, 4, &start_mode);
                result = _life_cycle_state_transition_change_requested;
            }
            break;
        case _network_session_mode_matchmaking_slave:
            m_manager->request_state_change(_life_cycle_state_matchmaking_assemble_match, 0, 0);
            result = _life_cycle_state_transition_change_requested;
            break;
        }
        if (result == _life_cycle_state_transition_unchanged && group->is_host() && group->get_session_parameters()->m_parameters.session_mode.get() == _network_session_mode_matchmaking_disbanding) {
            squad->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_matchmaking_start);
            m_manager->request_state_change(_life_cycle_state_matchmaking_start, 12, k_default_matchmaking_start_data);
            result = _life_cycle_state_transition_change_requested;
        }
    }
    return result;
}

static __forceinline unsigned long find_assemble_network_time_get()
{
    if (network_time_globals.time_locked)
        return network_time_globals.time_locked_timestamp;
    return GetTickCount();
}
static __forceinline long find_assemble_network_time_since(unsigned long time)
{
    return (long)(find_assemble_network_time_get() - time);
}
static __forceinline s_find_assemble_quality *find_assemble_quality(c_life_cycle_state_manager *m_manager)
{
    return (s_find_assemble_quality *)m_manager->get_matchmaking_quality();
}
static __forceinline void find_assemble_seeker_search_end(s_find_assemble_matchmaking_seeker *seeker)
{
    if (seeker->m_flags.test(_matchmaking_seeker_online_search_in_progress_bit))
        seeker->m_flags.set(_matchmaking_seeker_online_search_in_progress_bit, false);
    session_tracker_globals.session_tracker.release_storage();
    seeker->m_flags.set(_matchmaking_seeker_search_in_progress_bit, false);
}
// @address 0x3fe5e0 ?enter@c_life_cycle_state_handler_matchmaking_find_and_assemble_match@@UAAXPAVc_life_cycle_state_handler@@JPAX@Z
void c_life_cycle_state_handler_matchmaking_find_and_assemble_match::enter(c_life_cycle_state_handler *previous_handler, long entry_data_size, void *entry_data)
{
    c_life_cycle_state_handler::enter(previous_handler, 0, 0);
    flags.clear();
    m_gather_start_time = find_assemble_network_time_get();
    m_desperation_start_time = 0;
    m_enter_find_and_assemble_data = *(const s_find_and_assemble_data *)entry_data;
    memset(&m_advertised_session_properties, 0, sizeof(m_advertised_session_properties));
    memset(&m_current_session_join_attempt, 0, sizeof(m_current_session_join_attempt));
    for (long i = 0; i < 9; i++)
        session_address_words[i] = 0;
    network_group_session_set_disable_host_election(_network_session_closed_matchmaking);
    if (g_network_join_data.join_queue_mode != _network_join_queue_joins_to_group)
        network_join_flush_join_queue();
    g_network_join_data.join_queue_mode = _network_join_queue_joins_to_group;
}
// @address 0x3fe6b8 ?exit@c_life_cycle_state_handler_matchmaking_find_and_assemble_match@@UAAXPAVc_life_cycle_state_handler@@@Z
void c_life_cycle_state_handler_matchmaking_find_and_assemble_match::exit(c_life_cycle_state_handler *next_handler)
{
    if (flags.test(_matchmaking_find_and_assemble_match_search_started_bit)) {
        unsigned long search_start_time = m_matchmaking_seeker.get_initial_search_start_time();
        s_find_assemble_quality *quality = find_assemble_quality(m_manager);
        quality->search_time = find_assemble_network_time_since(search_start_time) / 1000;
        m_matchmaking_seeker.add_session_searches_to_matchmaking_quality((c_matchmaking_quality *)quality);
        find_assemble_seeker_search_end(&m_matchmaking_seeker);
        if (next_handler->get_state() != _life_cycle_state_matchmaking_assemble_match) {
            quality->aborted = 1;
            ((c_matchmaking_quality *)quality)->submit_to_webstats();
        }
    }
}
// @address 0x3fee18 ?update_leaving@c_life_cycle_state_handler_matchmaking_find_and_assemble_match@@AAAXXZ
void c_life_cycle_state_handler_matchmaking_find_and_assemble_match::update_leaving()
{
    if (flags.test(_matchmaking_find_and_assemble_match_search_started_bit)) {
        if (m_matchmaking_seeker.get_session_search_stage() == _matchmaking_search_stage_desparation && !flags.test(_matchmaking_find_and_assemble_match_search_in_desperation_bit)) {
            m_desperation_start_time = find_assemble_network_time_get();
            flags.set(_matchmaking_find_and_assemble_match_search_in_desperation_bit, true);
        }
        if (flags.test(_matchmaking_find_and_assemble_match_search_in_desperation_bit) && !flags.test(_matchmaking_find_and_assemble_match_joining_remote_session_bit)) {
            long seconds = find_assemble_network_time_since(m_desperation_start_time) / 1000;
            if (seconds >= g_network_configuration.matchmaking_search_give_up_time_seconds) {
#if !defined(_XBOX) || defined(__clang__)
                if (port_bots_matchmaking_fill_pending(m_manager->m_group_session))
                    return;
#endif
                network_session_parameter_matchmaking_messaging_set(
                    &m_manager->m_active_squad_session->get_session_parameters()->m_parameters.matchmaking_messaging, _network_session_parameter_matchmaking_messaging_search_timed_out);
                squad_session_host_abort_matchmaking();
            }
        }
    }
}

// @address 0x3fe1b0 ?get_search_party_properties@c_life_cycle_state_handler_matchmaking_find_and_assemble_match@@QAA_NPAUs_matchmaking_search_party_properties@@@Z
bool c_life_cycle_state_handler_matchmaking_find_and_assemble_match::get_search_party_properties(s_matchmaking_search_party_properties *search_party_properties_out)
{
    bool result = false;
    c_life_cycle_state_manager *state_manager = m_manager;
    c_network_session *squad = state_manager->m_active_squad_session;
    s_network_session_matchmaking_composition composition;
    if (squad->is_host() && state_manager->m_group_session->is_host() &&
        network_session_build_matchmaking_composition(squad, &composition) == _network_session_matchmaking_composition_build_result_success) {
        long seconds = find_assemble_network_time_since(m_matchmaking_seeker.get_initial_search_start_time()) / 1000;
        network_matchmaking_build_search_party_properties(&composition.session_properties, seconds, m_matchmaking_seeker.m_search_preference, search_party_properties_out);
        result = true;
    }
    return result;
}

// @address 0x3fe278 ?get_gather_party_properties@c_life_cycle_state_handler_matchmaking_find_and_assemble_match@@QAA_NPAUs_matchmaking_gather_party_properties@@@Z
bool c_life_cycle_state_handler_matchmaking_find_and_assemble_match::get_gather_party_properties(s_matchmaking_gather_party_properties *gather_party_properties_out)
{
    bool result = false;
    c_network_session *group = m_manager->m_group_session;
    s_network_session_matchmaking_composition composition;
    if (m_manager->m_active_squad_session->is_host() && group->is_host() &&
        network_session_build_matchmaking_composition(group, &composition) == _network_session_matchmaking_composition_build_result_success) {
        long seconds = find_assemble_network_time_since(m_gather_start_time) / 1000;
        const c_network_session_parameters *parameters = group->get_session_parameters();
        long preference = _matchmaking_search_preference_none;
        if (parameters->m_parameters.matchmaking_search_preference.get_allowed())
            preference = *parameters->m_parameters.matchmaking_search_preference.get();
        network_matchmaking_build_gather_party_properties(&composition.session_properties, seconds, preference, gather_party_properties_out);
        result = true;
    }
    return result;
}

static __forceinline s_networking_join_data *life_cycle_handler_matchmaking_find_and_assemble_match_join_data()
{
    return &g_network_join_data;
}
static __forceinline void life_cycle_handler_matchmaking_find_and_assemble_match_leave_group(long reason)
{
    s_networking_join_data *join = life_cycle_handler_matchmaking_find_and_assemble_match_join_data();
    join->request_leave_group = true;
    join->requested_group_to_leave = reason;
    join->request_join_squad_to_group = false;
    join->request_join_squad_to_target_group = false;
    join->request_join_group_to_group = false;
}
#if !defined(_XBOX) || defined(__clang__)
extern "C" void port_bots_matchmaking_find_update(void *group_session, void *squad_session, long elapsed_ms);
#endif

// @address 0x3fe7b0 ?update_gathering@c_life_cycle_state_handler_matchmaking_find_and_assemble_match@@AAAXXZ
void c_life_cycle_state_handler_matchmaking_find_and_assemble_match::update_gathering()
{
    c_network_session *group = m_manager->m_group_session;
    c_network_session *squad = m_manager->m_active_squad_session;
    c_network_session_membership *group_membership = group->get_session_membership_for_update();
    c_network_session_parameters *squad_parameters = squad->get_session_parameters();
    s_networking_join_data *join = life_cycle_handler_matchmaking_find_and_assemble_match_join_data();
    if (join->join_queue_mode == _network_join_queue_joins_to_group && find_assemble_network_time_since(m_gather_start_time) >= g_network_configuration.join_request_wait_time_ms) {
        if (join->join_queue_mode != _network_join_process_queued_group_joins && join->join_queue_mode != _network_join_queue_joins_to_group)
            network_join_flush_join_queue();
        join->join_queue_mode = _network_join_process_queued_group_joins;
    }
#if !defined(_XBOX) || defined(__clang__)
    if (!flags.test(_matchmaking_find_and_assemble_match_joining_remote_session_bit) && !flags.test(_matchmaking_find_and_assemble_match_leaving_group_after_joining_another_bit) && !join->join_queue_entry_count)
        port_bots_matchmaking_find_update(group, squad, port_matchmaking_search_elapsed_ms());
#endif
    if (group_membership->get_established_peer_count() > squad->get_session_membership()->get_peer_count() ||
        (group_membership->all_peers_established() && session_has_minimum_player_count_to_start_game_in_hopper(group))) {
        if (flags.test(_matchmaking_find_and_assemble_match_joining_remote_session_bit))
            flags.set(_matchmaking_find_and_assemble_match_joining_remote_session_bit, false);
        flags.set(_matchmaking_find_and_assemble_match_permitted_to_join_remote_sessions_bit, false);
        life_cycle_handler_matchmaking_find_and_assemble_match_leave_group(_join_destination_target);
        squad_parameters->m_parameters.session_mode.set(_network_session_mode_matchmaking_slave);
    }
    s_matchmaking_gather_party_properties properties;
    if (get_gather_party_properties(&properties) &&
        memcmp(&properties.session_properties, &m_advertised_session_properties, sizeof(properties.session_properties))) {
        memcpy(&m_advertised_session_properties, &properties.session_properties, sizeof(properties.session_properties));
        update_advertised_session(&m_advertised_session_properties);
    }
    if (!flags.test(_matchmaking_find_and_assemble_match_session_slots_set_bit) && flags.test(_matchmaking_find_and_assemble_match_qos_reply_block_set_bit)) {
        group_membership->set_slot_counts(0, multiplayer_game_hoppers_get_current_hopper_configuration()->get_maximum_player_count(), false);
        flags.set(_matchmaking_find_and_assemble_match_session_slots_set_bit, true);
    }
}
static __forceinline void life_cycle_handler_matchmaking_find_and_assemble_match_notify_join_failed(
    c_matchmaking_seeker *seeker, const s_transport_session_description *description, long reason)
{
    ++seeker->m_session_searches[seeker->m_current_session_search_index].join_results[reason];
    network_session_tracker_mark_session_unsuitable(description, _session_unsuitable_join_failed);
}
static __forceinline void network_join_local_squad_to_remote_target_group(const s_transport_secure_identifier *session_id,
    const s_transport_secure_address *remote_address, const s_transport_secure_key *key, const s_matchmaking_search_party_properties *properties)
{
    s_networking_join_data *join = life_cycle_handler_matchmaking_find_and_assemble_match_join_data();
    join->group_join_result = _life_cycle_join_result_in_progress;
    join->requested_group_join.session_class = _network_session_class_xbox_live;
    join->requested_group_join.session_id = *session_id;
    memcpy(&join->requested_group_join.session_key, key, sizeof(join->requested_group_join.session_key));
    memcpy(&join->requested_group_join.host_secure_address, remote_address, sizeof(join->requested_group_join.host_secure_address));
    join->requested_group_join.join_nonce = transport_secure_nonce_generate();
    join->requested_group_join.platform = _transport_platform_xenon;
    join->requested_group_join.join_to_public_slots = true;
    join->group_join_state = 2;
    memcpy(&join->search_properties, properties, sizeof(*properties));
    join->request_join_squad_to_group = false;
    join->request_join_squad_to_target_group = true;
    join->request_join_group_to_group = false;
}
// @address 0x3fe988 ?update_joining@c_life_cycle_state_handler_matchmaking_find_and_assemble_match@@AAAXXZ
void c_life_cycle_state_handler_matchmaking_find_and_assemble_match::update_joining()
{
    c_life_cycle_state_manager *state_manager = m_manager;
    c_network_session *squad = state_manager->m_active_squad_session;
    s_network_session_matchmaking_composition composition;
    if (!flags.test(_matchmaking_find_and_assemble_match_search_started_bit)) {
        network_session_build_matchmaking_composition(squad, &composition);
        s_matchmaking_seeker_search_start_parameters parameters;
        memset(&parameters, 0, sizeof(parameters));
        parameters.search_preference = (e_matchmaking_search_preference)*squad->get_session_parameters()->m_parameters.matchmaking_search_preference.get();
        parameters.force_to_desperation = m_enter_find_and_assemble_data.force_seeker_to_desperation;
        parameters.initial_desperation_session_search_count = m_enter_find_and_assemble_data.initial_desperation_session_search_count;
        parameters.initial_desperation_sessions_found_count = m_enter_find_and_assemble_data.initial_desperation_sessions_found_count;
        parameters.expect_local_machine_in_search_results = true;
        m_matchmaking_seeker.search_begin(&parameters, &composition.session_properties, state_manager->get_matchmaking_quality());
        flags.set(_matchmaking_find_and_assemble_match_search_started_bit, true);
    }
    if (flags.test(_matchmaking_find_and_assemble_match_search_started_bit)) {
        network_session_build_matchmaking_composition(squad, &composition);
        if (memcmp(&m_matchmaking_seeker.m_session_properties, &composition.session_properties, sizeof(composition.session_properties)))
            m_matchmaking_seeker.set_session_properties(&composition.session_properties);
        m_matchmaking_seeker.update();
        bool can_join = find_assemble_network_time_since(m_matchmaking_seeker.get_initial_search_start_time()) > g_network_configuration.matchmaking_gather_join_wait_time_ms;
        bool stale = find_assemble_network_time_since(m_matchmaking_seeker.get_current_search_start_time()) >= g_network_configuration.matchmaking_find_match_search_results_stale_ms;
        bool alone = squad->get_session_membership()->get_peer_count() == state_manager->m_group_session->get_session_membership()->get_peer_count();
        if (stale && !flags.test(_matchmaking_find_and_assemble_match_joining_remote_session_bit)) {
            if (m_matchmaking_seeker.m_flags.m_storage & FLAG(_matchmaking_seeker_online_search_in_progress_bit))
                m_matchmaking_seeker.m_flags.m_storage &= ~FLAG(_matchmaking_seeker_online_search_in_progress_bit);
            m_matchmaking_seeker.m_flags.m_storage &= ~FLAG(_matchmaking_seeker_online_search_results_being_tracked_bit);
            session_tracker_globals.session_tracker.clear();
        }
        flags.set(_matchmaking_find_and_assemble_match_permitted_to_join_remote_sessions_bit, can_join);
        s_networking_join_data *join = life_cycle_handler_matchmaking_find_and_assemble_match_join_data();
        if (flags.test(_matchmaking_find_and_assemble_match_permitted_to_join_remote_sessions_bit) && !flags.test(_matchmaking_find_and_assemble_match_joining_remote_session_bit) && !flags.test(_matchmaking_find_and_assemble_match_leaving_group_after_joining_another_bit) && !stale &&
            !network_join_is_join_to_squad_in_progress() && join->join_queue_entry_count == 0 && alone) {
            if (m_matchmaking_seeker.get_session_to_join(&m_current_session_join_attempt)) {
                s_matchmaking_search_party_properties properties;
                memset(&properties, 0, sizeof(properties));
                if (!get_search_party_properties(&properties)) {
                    life_cycle_handler_matchmaking_find_and_assemble_match_notify_join_failed(&m_matchmaking_seeker, &m_current_session_join_attempt.description, _life_cycle_join_result_generic_error);
                } else {
                    properties.connection_latency_ms = m_current_session_join_attempt.qos_result.ping_msec_median;
                    network_join_local_squad_to_remote_target_group(&m_current_session_join_attempt.description.id,
                        &m_current_session_join_attempt.description.host_address, &m_current_session_join_attempt.description.key, &properties);
                    flags.set(_matchmaking_find_and_assemble_match_joining_remote_session_bit, true);
                }
            }
        } else if (flags.test(_matchmaking_find_and_assemble_match_joining_remote_session_bit)) {
            long result = join->group_join_result;
            if (result != _life_cycle_join_result_in_progress) {
                if (result != _life_cycle_join_result_none) {
                    life_cycle_handler_matchmaking_find_and_assemble_match_notify_join_failed(&m_matchmaking_seeker, &m_current_session_join_attempt.description, result);
                } else {
                    c_network_session *group = state_manager->m_group_session;
                    if (group->is_host())
                        group->get_session_membership_for_update()->set_slot_counts(0, 0, false);
                    life_cycle_handler_matchmaking_find_and_assemble_match_leave_group(_join_destination_group);
                    state_manager->m_matchmaking_quality.m_ping_msec = m_current_session_join_attempt.qos_result.ping_msec_median;
                    flags.set(_matchmaking_find_and_assemble_match_leaving_group_after_joining_another_bit, true);
                }
                flags.set(_matchmaking_find_and_assemble_match_joining_remote_session_bit, false);
                join->group_join_result = _life_cycle_join_result_none;
            }
        } else if (flags.test(_matchmaking_find_and_assemble_match_leaving_group_after_joining_another_bit) && !network_join_is_leaving_group()) {
            flags.set(_matchmaking_find_and_assemble_match_leaving_group_after_joining_another_bit, false);
            squad->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_matchmaking_slave);
        }
    }
}

static __forceinline bool life_cycle_handler_matchmaking_find_and_assemble_match_composition_valid(const c_network_session *session)
{
    s_network_session_matchmaking_composition composition;
    bool valid = false;
    if (network_session_build_matchmaking_composition(session, &composition) == _network_session_matchmaking_composition_build_result_success)
        valid = true;
    return valid;
}

// @address 0x3fe380 ?update@c_life_cycle_state_handler_matchmaking_find_and_assemble_match@@UAAXXZ
void c_life_cycle_state_handler_matchmaking_find_and_assemble_match::update()
{
    c_life_cycle_state_manager *state_manager = m_manager;
    c_network_session *squad = state_manager->m_active_squad_session;
    if (squad->is_host()) {
        if (!life_cycle_handler_matchmaking_find_and_assemble_match_composition_valid(squad)) {
            squad_session_host_abort_matchmaking();
            return;
        }
        c_network_session *group = state_manager->m_group_session;
        update_matchmaking_search_criteria(false);
        update_search_progress(&m_matchmaking_seeker, flags.test(_matchmaking_find_and_assemble_match_search_in_desperation_bit), m_desperation_start_time);
        update_joining();
        update_leaving();
        if (group->is_host()) {
            life_cycle_state_handler_update_group_qos_listener_data(this, &m_qos_listener_data);
            update_gathering();
        }
    }
}
