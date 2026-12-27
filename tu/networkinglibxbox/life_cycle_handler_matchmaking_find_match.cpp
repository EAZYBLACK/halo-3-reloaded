// networkinglibxbox/life_cycle_handler_matchmaking_find_match.obj: from the records 0x3e4a78 0x3e4b28 0x3e4bd8 0x3e4d50 0x3e4dc8 0x3e4ea0 0x3e52a8
// @flags /TP /O2 /Oc
// @address 0x3fd880 ?update@c_life_cycle_state_handler_matchmaking_find_match@@UAAXXZ
// @address 0x3fd930 ?update_for_state_transition@c_life_cycle_state_handler_matchmaking_find_match@@UAA?AW4e_life_cycle_state_transition_type@@XZ
// @address 0x3fdb20 ?exit@c_life_cycle_state_handler_matchmaking_find_match@@UAAXPAVc_life_cycle_state_handler@@@Z
#include "cseries/crt_xdk.h"
#include "networking/logic/session_tracker_class.h"
#include "networking/session_tracker_globals_types.h"
#include "networking/logic/logic_session_tracker.h"
#include "networking/logic/logic_matchmaking_seeker.h"
#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/logic/logic_session_tracker_unsuitable_reason_types.h"
#include "networking/logic/logic_matchmaking_composition_types.h"
#include "networking/online/online_nat_types.h"
#include <string.h>
#include "networking/logic/network_session_interface.h"
#include "networking/logic/network_join.h"
#include "networking/session/network_session.h"
#include "networking/session/network_session_parameters.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include "networking/session/network_session_parameters_session.h"
#include "networking/transport/transport_security_types.h"
#include "networking/session_tracker_globals_types.h"
#include "networking/suitable_matchmaking_session_types.h"
#include "networking/logic/logic_matchmaking_composition.h"
class c_matchmaking_quality;


#include "networking/logic/life_cycle/life_cycle_state_transition_types.h"


#include "networking/online/online_xenon.h"
#include "networking/logic/logic_matchmaking_composition_data_types.h"
#include "networking/logic/network_join_queue_types.h"
#include "game/multiplayer_game_hopper_globals.h"
#include "game/multiplayer_game_hopper.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_quality_legacy.h"
#include "networking/network_time_since_access.h"
#include "networking/network_configuration_types.h"
#include "networking/network_configuration.h"
#include "networking/logic/logic_session_tracker.h"
#include "networking/logic/logic_matchmaking_seeker_search_types.h"





#include "networking/logic/life_cycle/life_cycle_handler_matchmaking_find_match.h"
#include "networking/transport/transport_platform_types.h"

// @address 0x8e64d8 network_time_globals













class c_matchmaking_quality;



#pragma pack(push, 4)
#pragma pack(pop)



void c_life_cycle_state_handler_matchmaking_find_match::update()
{
    int buffer[250];
    c_network_session *squad = m_manager->m_active_squad_session;
    c_life_cycle_state_handler *handler = (c_life_cycle_state_handler *)this;

    if (squad->is_host()) {
        bool ok = false;
        if (::network_session_build_matchmaking_composition(
                squad, (s_network_session_matchmaking_composition *)buffer) == _network_session_matchmaking_composition_build_result_success)
        {
            ok = true;
        }
        if (!ok) {
            handler->squad_session_host_abort_matchmaking();
        } else {
            handler->update_matchmaking_search_criteria(false);
            handler->update_search_progress(&m_matchmaking_seeker, (m_flags.m_storage >> _matchmaking_find_match_search_in_desperation_bit) & 1, m_desperation_start_time);
            update_joining();
            update_leaving();
        }
    }
}

e_life_cycle_state_transition_type c_life_cycle_state_handler_matchmaking_find_match::update_for_state_transition()
{
    e_life_cycle_state_transition_type transition = _life_cycle_state_transition_unhandled;
    c_life_cycle_state_manager *manager = m_manager;
    c_network_session *squad = manager->m_active_squad_session;

    if (squad->is_host()) {
        switch (squad->get_session_parameters()->m_parameters.session_mode.get()) {
        case _network_session_mode_matchmaking_start: {
            long request[3];

            request[0] = 1;
            request[1] = m_matchmaking_seeker.get_total_sessions_contacted_count();
            request[2] = m_matchmaking_seeker.get_total_session_search_count() % 63;
            manager->request_state_change(_life_cycle_state_matchmaking_start, sizeof(request), request);
            transition = _life_cycle_state_transition_change_requested;
            break;
        }
        case _network_session_mode_matchmaking_searching:
            transition = _life_cycle_state_transition_unchanged;
            break;
        case _network_session_mode_matchmaking_slave:
            manager->request_state_change(_life_cycle_state_matchmaking_assemble_match, 0, 0);
            transition = _life_cycle_state_transition_change_requested;
            break;
        }
    }
    return transition;
}

void c_life_cycle_state_handler_matchmaking_find_match::update_leaving()
{
    if (m_flags.m_storage & FLAG(_matchmaking_find_match_search_started_bit)) {
        if (m_matchmaking_seeker.get_session_search_stage() == _matchmaking_search_stage_desparation && (m_flags.m_storage & FLAG(_matchmaking_find_match_search_in_desperation_bit)) == 0) {
            m_desperation_start_time = network_time_get();
            m_flags.set(_matchmaking_find_match_search_in_desperation_bit, true);
        }
        if ((m_flags.m_storage & FLAG(_matchmaking_find_match_search_in_desperation_bit)) != 0 && (m_flags.m_storage & FLAG(_matchmaking_find_match_joining_remote_session_bit)) == 0) {
            long elapsed_seconds = network_time_since(m_desperation_start_time) / 1000;
            const s_hopper_universal_configuration *hopper = multiplayer_game_hoppers_get_current_hopper_configuration()->get_hopper_configuration();

            if (online_get_nat_type() == _online_nat_type_strict) {
                if (elapsed_seconds >= g_network_configuration.matchmaking_search_give_up_time_seconds) {
                    c_network_session *session = m_manager->m_active_squad_session;
                    network_session_parameter_matchmaking_messaging_set(
                        &session->get_session_parameters()->m_parameters.matchmaking_messaging, _network_session_parameter_matchmaking_messaging_search_timed_out);
                    this->squad_session_host_abort_matchmaking();
                }
            } else if (elapsed_seconds >= hopper->maximum_total_matchmaking_seconds) {
                c_network_session *session = m_manager->m_active_squad_session;
                c_network_session_parameters *parameters = session->get_session_parameters();
                parameters->m_parameters.session_mode.set(_network_session_mode_matchmaking_start);
                bool value = true;
                parameters->m_parameters.matchmaking_suppress_progress.set(&value);
            }
        }
    }
}

// @address 0x3fdaa8 ?enter@c_life_cycle_state_handler_matchmaking_find_match@@UAAXPAVc_life_cycle_state_handler@@JPAX@Z
void c_life_cycle_state_handler_matchmaking_find_match::enter(c_life_cycle_state_handler *from_handler, long entry_data_size, void *entry_data)
{
    c_life_cycle_state_handler::enter(from_handler, 0, 0);
    m_flags.m_storage = 0;
    m_desperation_start_time = 0;
    memset(&m_current_session_join_attempt, 0, sizeof(m_current_session_join_attempt));
    network_group_session_set_disable_host_election(_network_session_closed_matchmaking);
    if (g_network_join_data.join_queue_mode != _network_join_queue_closed_while_in_match)
        network_join_flush_join_queue();
    g_network_join_data.join_queue_mode = _network_join_queue_closed_while_in_match;
}



static __forceinline void life_cycle_handler_matchmaking_find_match_seeker_search_end(c_matchmaking_seeker *seeker)
{
    if (seeker->m_flags.m_storage & FLAG(_matchmaking_seeker_online_search_in_progress_bit)) {
        seeker->m_flags.m_storage &= ~FLAG(_matchmaking_seeker_online_search_in_progress_bit);
    }
    session_tracker_globals.session_tracker.release_storage();
    seeker->m_flags.m_storage &= ~FLAG(_matchmaking_seeker_search_in_progress_bit);
}

void c_life_cycle_state_handler_matchmaking_find_match::exit(c_life_cycle_state_handler *life_cycle_state_handler)
{
    if (m_flags.m_storage & FLAG(_matchmaking_find_match_search_started_bit)) {
        unsigned long start_time = m_matchmaking_seeker.m_search_start_time;
        c_matchmaking_quality *quality = m_manager->get_matchmaking_quality();
        quality->m_search_time = network_time_since(start_time) / 1000;
        m_matchmaking_seeker.add_session_searches_to_matchmaking_quality((c_matchmaking_quality *)quality);
        life_cycle_handler_matchmaking_find_match_seeker_search_end(&m_matchmaking_seeker);
        if (life_cycle_state_handler->get_state() != _life_cycle_state_matchmaking_assemble_match) {
            quality->m_aborted = 1;
            quality->submit_to_webstats();
        }
    }
}


// @address 0x3fd7d0 ?get_search_party_properties@c_life_cycle_state_handler_matchmaking_find_match@@QAA_NPAUs_matchmaking_search_party_properties@@@Z
bool c_life_cycle_state_handler_matchmaking_find_match::get_search_party_properties(s_matchmaking_search_party_properties *search_party_properties_out)
{
    bool result = false;
    c_network_session *squad = m_manager->m_active_squad_session;
    s_network_session_matchmaking_composition composition;
    if (squad->is_host() &&
        network_session_build_matchmaking_composition((c_network_session *)squad, &composition) ==
            _network_session_matchmaking_composition_build_result_success) {
        long seconds = network_time_since(m_matchmaking_seeker.m_search_start_time) / 1000;
        network_matchmaking_build_search_party_properties(&composition.session_properties, seconds, m_matchmaking_seeker.m_search_preference, search_party_properties_out);
        result = true;
    }
    return result;
}


static __forceinline bool life_cycle_handler_matchmaking_find_match_pending_qoses(const c_matchmaking_seeker *seeker)
{
    bool result = false;
    if (seeker->m_current_session_search_index >= 0) {
        const s_matchmaking_session_search *search = &seeker->m_session_searches[seeker->m_current_session_search_index];
        result = search->qos_desired_count > 0 || search->probe_only_qos_completed_count > 0;
    }
    return result;
}
static __forceinline long life_cycle_handler_matchmaking_find_match_joinable_count(const c_matchmaking_seeker *seeker)
{
    long count = 0;
    if (seeker->m_current_session_search_index >= 0)
        count = seeker->m_session_searches[seeker->m_current_session_search_index].full_qos_completed_count;
    return count;
}
static __forceinline void life_cycle_handler_matchmaking_find_match_notify_join_failed(
    c_matchmaking_seeker *seeker, const s_transport_session_description *description, long reason)
{
    ++seeker->m_session_searches[seeker->m_current_session_search_index].join_results[reason];
    network_session_tracker_mark_session_unsuitable(description, _session_unsuitable_join_failed);
}
static __forceinline s_networking_join_data *life_cycle_handler_matchmaking_find_match_join_data()
{
    return &g_network_join_data;
}
static __forceinline bool life_cycle_handler_matchmaking_find_match_flag(unsigned char flags, long bit)
{
    return (flags & (1 << bit)) != 0;
}
static __forceinline void life_cycle_handler_matchmaking_find_match_begin_join(const s_transport_secure_identifier *secure_identifier,
    const s_transport_secure_address *host_address, const s_transport_secure_key *key, const s_matchmaking_search_party_properties *properties)
{
    s_networking_join_data *join = life_cycle_handler_matchmaking_find_match_join_data();
    join->group_join_result = _life_cycle_join_result_in_progress;
    join->requested_group_join.session_class = _network_session_class_xbox_live;
    join->requested_group_join.session_id = *secure_identifier;
    memcpy(&join->requested_group_join.session_key, key, sizeof(join->requested_group_join.session_key));
    memcpy(&join->requested_group_join.host_secure_address, host_address, sizeof(join->requested_group_join.host_secure_address));
    join->requested_group_join.join_nonce = transport_secure_nonce_generate();
    join->requested_group_join.platform = _transport_platform_xenon;
    join->requested_group_join.join_to_public_slots = true;
    join->group_join_state = 2;
    memcpy(&join->search_properties, properties, sizeof(*properties));
    join->request_join_squad_to_group = true;
    join->request_join_squad_to_target_group = false;
    join->request_join_group_to_group = false;
}

// @address 0x3fdbf8 ?update_joining@c_life_cycle_state_handler_matchmaking_find_match@@AAAXXZ
void c_life_cycle_state_handler_matchmaking_find_match::update_joining()
{
    c_life_cycle_state_manager *manager = m_manager;
    c_network_session *squad = manager->m_active_squad_session;
    s_network_session_matchmaking_composition composition;
    if (!(m_flags.m_storage & FLAG(_matchmaking_find_match_search_started_bit))) {
        network_session_build_matchmaking_composition((c_network_session *)squad, &composition);
        s_matchmaking_seeker_search_start_parameters parameters;
        memset(&parameters, 0, sizeof(parameters));
        parameters.search_preference = *squad->get_session_parameters()->m_parameters.matchmaking_search_preference.get();
        m_matchmaking_seeker.search_begin(&parameters, &composition.session_properties,
            manager->get_matchmaking_quality());
        m_flags.m_storage |= FLAG(_matchmaking_find_match_search_started_bit);
    }
    if (m_flags.m_storage & FLAG(_matchmaking_find_match_search_started_bit)) {
        network_session_build_matchmaking_composition((c_network_session *)squad, &composition);
        if (memcmp(&m_matchmaking_seeker.m_session_properties, &composition.session_properties, sizeof(composition.session_properties)))
            m_matchmaking_seeker.set_session_properties(&composition.session_properties);
        m_matchmaking_seeker.update();
        long search_time = network_time_since(m_matchmaking_seeker.get_current_search_start_time());
        bool stale = search_time >= g_network_configuration.matchmaking_find_match_search_results_stale_ms;
        bool can_join = !life_cycle_handler_matchmaking_find_match_pending_qoses(&m_matchmaking_seeker) ||
            life_cycle_handler_matchmaking_find_match_joinable_count(&m_matchmaking_seeker) >= g_network_configuration.matchmaking_find_match_joinable_session_threshold ||
            network_time_since(search_time) >= g_network_configuration.matchmaking_find_match_join_wait_time_ms;
        if (stale && !(m_flags.m_storage & FLAG(_matchmaking_find_match_joining_remote_session_bit))) {
            if (m_matchmaking_seeker.m_flags.m_storage & FLAG(_matchmaking_seeker_online_search_in_progress_bit))
                m_matchmaking_seeker.m_flags.m_storage &= ~FLAG(_matchmaking_seeker_online_search_in_progress_bit);
            m_matchmaking_seeker.m_flags.m_storage &= ~FLAG(_matchmaking_seeker_online_search_results_being_tracked_bit);
            session_tracker_globals.session_tracker.clear();
        }
        if (!life_cycle_handler_matchmaking_find_match_flag(m_flags.m_storage, _matchmaking_find_match_joining_remote_session_bit) && !stale && can_join &&
            !network_join_is_join_to_squad_in_progress()) {
            if (m_matchmaking_seeker.get_session_to_join(&m_current_session_join_attempt)) {
                s_matchmaking_search_party_properties properties;
                memset(&properties, 0, sizeof(properties));
                if (!get_search_party_properties(&properties)) {
                    life_cycle_handler_matchmaking_find_match_notify_join_failed(&m_matchmaking_seeker, &m_current_session_join_attempt.description, _life_cycle_join_result_generic_error);
                } else {
                    properties.connection_latency_ms = m_current_session_join_attempt.qos_result.ping_msec_median;
                    life_cycle_handler_matchmaking_find_match_begin_join(&m_current_session_join_attempt.description.id,
                        &m_current_session_join_attempt.description.host_address, &m_current_session_join_attempt.description.key, &properties);
                    m_flags.m_storage |= FLAG(_matchmaking_find_match_joining_remote_session_bit);
                }
            }
        } else if (life_cycle_handler_matchmaking_find_match_flag(m_flags.m_storage, _matchmaking_find_match_joining_remote_session_bit)) {
            s_networking_join_data *join = life_cycle_handler_matchmaking_find_match_join_data();
            long result = join->group_join_result;
            if (result != _life_cycle_join_result_in_progress) {
                if (result != _life_cycle_join_result_none) {
                    life_cycle_handler_matchmaking_find_match_notify_join_failed(&m_matchmaking_seeker, &m_current_session_join_attempt.description, result);
                } else {
                    manager->m_matchmaking_quality.m_ping_msec = m_current_session_join_attempt.qos_result.ping_msec_median;
                    squad->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_matchmaking_slave);
                }
                m_flags.m_storage &= ~FLAG(_matchmaking_find_match_joining_remote_session_bit);
                join->group_join_result = _life_cycle_join_result_none;
            }
        }
    }
}
