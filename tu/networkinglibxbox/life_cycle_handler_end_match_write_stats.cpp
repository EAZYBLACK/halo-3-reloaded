// networkinglibxbox/life_cycle_handler_end_match_write_stats.obj: from the records 0x3eaca0 0x3eb120 0x3eb1c8 0x3eb258 0x3eb2b8
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "game/game_results_storage_types.h"
#include "game/game_types.h"
#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/session/network_session_boot_reason_types.h"
#include "networking/session/network_session_peer_properties_status_flags_types.h"
#include "networking/logic/life_cycle/peer_property_flag_test_types.h"
#include "networking/online/managed_session_status_flags.h"
#include "game/player_types.h"
#include <string.h>
#include <stdlib.h>
#include "networking/logic/network_session_interface.h"
#include "main/main_game.h"
#include "networking/logic/network_banhammer.h"
#include "networking/logic/network_join.h"
#include "networking/online/online_xenon.h"
#include "networking/session/network_managed_session.h"
#include "networking/session/network_session_membership.h"
#include "networking/session/network_session.h"
#include "networking/session/network_session_parameters.h"
#include "networking/logic/network_leaderboard.h"
#include "networking/logic/life_cycle/life_cycle_manager.h"
#include "game/game_results_types.h"
#include "game/game_results_team_data_types.h"
#include "game/game_results_statistic_types.h"
#include "game/game_results_damage_statistic_types.h"
#include "game/game_results_damage_type_description_types.h"
#include "game/game_results_player_vs_player_statistic_types.h"
#include "game/game_results_damage_breakdown_types.h"
#include "game/game_results_statistic_shared_types.h"
#include "game/game_results.h"
#include "game/game_results_team_statistics_types.h"
#include "networking/logic/write_stats_flags.h"
#include "game/game_results_statistics_types.h"
#include "game/game_lsp.h"
#include "networking/logic/life_cycle/life_cycle_state_transition_types.h"
#include "networking/logic/life_cycle/life_cycle_stats.h"
#include "game/game_results_player_data.h"
#include "game/game_results_finalized.h"
#include "networking/session/network_session_parameter_observer.h"
#include "networking/logic/life_cycle/life_cycle_handler_end_match_write_stats.h"
#include "networking/network_time_types.h"
#include "cseries/crt_xdk.h"
#include "networking/logic/network_join_types.h"
#include "networking/session/network_managed_session_status.h"
#include "networking/session/network_session_interface_types.h"
#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"
#include "networking/logic/life_cycle/life_cycle_handler_matchmaking_arbitration.h"
#if !defined(_XBOX) || defined(__clang__)
extern "C" void port_matchmaking_note_disband(const char *where, int line);
#define PORT_NOTE_DISBAND(where) port_matchmaking_note_disband(where, __LINE__),
#else
#define PORT_NOTE_DISBAND(where)
#endif
// @address 0x403e78 ?update_for_state_transition@c_life_cycle_state_handler_end_match_write_stats@@UAA?AW4e_life_cycle_state_transition_type@@XZ
// @address 0x403fb0 ?exit@c_life_cycle_state_handler_end_match_write_stats@@UAAXPAVc_life_cycle_state_handler@@@Z
// @address 0x404010 ?update_write_stats@c_life_cycle_state_handler_end_match_write_stats@@AAAXXZ
enum e_network_session_mode;
struct s_game_results;
enum e_end_match_write_stats_flags
{
    _end_match_write_stats_write_initiated_bit = 0,
    _end_match_write_stats_write_completed_bit,
    _end_match_write_stats_write_blocked_bit,
    _end_match_write_stats_end_session_initiated_bit,
    _end_match_write_stats_end_session_completed_bit,
    _end_match_write_stats_data_mine_upload_initiated_bit,
    _end_match_write_stats_data_mine_upload_completed_bit,
    _end_match_write_stats_webstats_submitted_bit,
    _end_match_write_stats_initiated_bit,
    _end_match_write_stats_suppressed_bit,
    _end_match_write_stats_completed_bit
};
class c_life_cycle_state_handler;
namespace {

__forceinline void end_match_write_stats_observer_prioritize_upload_bandwidth(
    c_network_observer *observer, bool prioritize) {
    if (observer->m_prioritize_upload_bandwidth != prioritize) {
        observer->m_prioritize_upload_bandwidth = prioritize;
        observer->m_stream_needs_rebalancing = true;
        observer->m_stream_abort_growth = true;
    }
}
__forceinline bool end_match_write_stats_main_game_change_in_progress() {
    return main_game_globals.map_change_pending;
}
}
e_life_cycle_state_transition_type c_life_cycle_state_handler_end_match_write_stats::update_for_state_transition() {
    e_life_cycle_state_transition_type result = _life_cycle_state_transition_unhandled;
    bool completed = m_flags.test(_end_match_write_stats_completed_bit);
    if (!completed) {
        result = _life_cycle_state_transition_unchanged;
    } else {
        c_life_cycle_state_manager *manager = get_manager();
        c_network_session *session = manager->get_group_session();
        e_network_session_mode mode = session->get_session_parameters()->m_parameters.session_mode.get();
        switch (mode) {
        case _network_session_mode_end_game: result = _life_cycle_state_transition_unchanged; break;
        default:
            manager->request_state_change(_life_cycle_state_post_match, 0, 0);
            result = _life_cycle_state_transition_change_requested;
            break;
        }
    }
    return result;
}
void c_life_cycle_state_handler_end_match_write_stats::exit(c_life_cycle_state_handler *handler) {
    c_life_cycle_state_manager *manager = get_manager();
    end_match_write_stats_observer_prioritize_upload_bandwidth(manager->get_observer(), false);
    if (!end_match_write_stats_main_game_change_in_progress())
        ::main_menu_launch();
}
void c_life_cycle_state_handler_end_match_write_stats::update_write_stats() {
    c_life_cycle_state_manager *manager = get_manager();
    c_network_session *session = manager->get_group_session();
    if (!m_flags.test(_end_match_write_stats_write_initiated_bit)) {
        int status = network_leaderboard_get_write_status();
        if (status == _network_leaderboard_write_in_progress) {
            if (!m_flags.test(_end_match_write_stats_write_blocked_bit)) m_flags.set(_end_match_write_stats_write_blocked_bit, true);
        } else {
            const c_game_results *final_game_results = game_results_get_final_results();
            if (m_flags.test(_end_match_write_stats_write_blocked_bit)) m_flags.set(_end_match_write_stats_write_blocked_bit, false);
            network_leaderboard_write_stats(session->managed_session_index(), final_game_results);
            m_flags.set(_end_match_write_stats_write_initiated_bit, true);
        }
    }
    if (m_flags.test(_end_match_write_stats_write_initiated_bit) && !m_flags.test(_end_match_write_stats_write_completed_bit)) {
        int status = network_leaderboard_get_write_status();
        switch (status) {
        case _network_leaderboard_write_in_progress: break;
        case _network_leaderboard_write_completed: m_flags.set(_end_match_write_stats_write_completed_bit, true); break;
        default: m_flags.set(_end_match_write_stats_write_completed_bit, true); break;
        }
    }
}
// @address 0x8e64d8 network_time_globals
static __forceinline unsigned long end_match_write_stats_network_time_get()
{
    if (network_time_globals.time_locked)
        return network_time_globals.time_locked_timestamp;
    return GetTickCount();
}
// @address 0x403f20 ?enter@c_life_cycle_state_handler_end_match_write_stats@@UAAXPAVc_life_cycle_state_handler@@JPAX@Z
void c_life_cycle_state_handler_end_match_write_stats::enter(c_life_cycle_state_handler *previous_handler, long entry_data_size, void *entry_data)
{
    c_life_cycle_state_handler::enter(previous_handler, 0, 0);
    m_flags.clear();
    m_end_match_write_stats_start_time = end_match_write_stats_network_time_get();
    network_group_session_set_disable_host_election(_network_session_closed_matchmaking);
    if (g_network_join_data.join_queue_mode != _network_join_queue_closed_while_in_match)
        network_join_flush_join_queue();
    g_network_join_data.join_queue_mode = _network_join_queue_closed_while_in_match;
    ::network_banhammer_upload_network_statistics();
}
struct s_game_results;
struct s_game_results;
// @address 0xf84c08 g_network_session_interface_local_users
struct s_network_configuration;
static __forceinline bool end_match_write_stats_peer_stats_written(const s_network_session_peer &peer)
{
    return peer.properties.flags.test(_network_session_peer_properties_status_match_stats_written_bit);
}
static __forceinline long end_match_write_stats_network_time_since(unsigned long time)
{
    unsigned long now;
    if (network_time_globals.time_locked)
        now = network_time_globals.time_locked_timestamp;
    else
        now = GetTickCount();
    return now - time;
}
static __forceinline void end_match_write_stats_flag_match_complete()
{
    g_network_session_interface_local_users[0].flags |= 1 << _network_session_peer_properties_status_match_stats_written_bit;
}
// @address 0x4039f8 ?update@c_life_cycle_state_handler_end_match_write_stats@@UAAXXZ
void c_life_cycle_state_handler_end_match_write_stats::update()
{
    c_network_session *group_session = get_manager()->get_group_session();

    if (!m_flags.test(_end_match_write_stats_initiated_bit))
    {
        bool skip_write = false;
        bool stats_available = false;
        if (game_results_get_game_finalized())
        {
            const c_game_results *results = game_results_get_final_results();
            if (results && results->initialized)
                stats_available = true;
        }
        if (!stats_available || !::online_is_connected_to_live())
            skip_write = true;
        m_flags.set(_end_match_write_stats_suppressed_bit, skip_write);
        m_flags.set(_end_match_write_stats_initiated_bit, true);
    }

    c_write_stats_flags flags = m_flags;
    if (!flags.test(_end_match_write_stats_completed_bit))
    {
        if (!flags.test(_end_match_write_stats_suppressed_bit) && !flags.test(_end_match_write_stats_write_completed_bit))
        {
            update_write_stats();
        }
        else if (!flags.test(_end_match_write_stats_suppressed_bit) && !flags.test(_end_match_write_stats_end_session_completed_bit))
        {
            c_life_cycle_state_manager *manager = get_manager();
            long group_managed_session_index = manager->get_group_session()->managed_session_index();
            if (!flags.test(_end_match_write_stats_end_session_initiated_bit))
            {
                managed_session_game_end(group_managed_session_index);
                managed_session_game_end(manager->get_active_squad_session()->managed_session_index());
                m_flags.set(_end_match_write_stats_end_session_initiated_bit, true);
            }
            if (!m_flags.test(_end_match_write_stats_end_session_completed_bit))
            {
                s_managed_session_status status;
                managed_session_get_status(&status.m_storage, group_managed_session_index);
                if (!(status.test(_managed_session_game_end_in_progress_bit)))
                {
                    if (status.test(_managed_session_game_ended_bit))
                        m_flags.set(_end_match_write_stats_end_session_completed_bit, true);
                    else if (status.test(_managed_session_game_end_failed_bit))
                        m_flags.set(_end_match_write_stats_end_session_completed_bit, true);
                }
            }
        }
        else if (!flags.test(_end_match_write_stats_webstats_submitted_bit) && group_session->is_host())
        {
            const c_game_results *results = game_results_get_final_results();
            bool results_ok = true;
            if (results && results->finalized)
                results_ok = ::game_lsp_submit_multiplayer_result((s_game_results const *)results);
            m_flags.set(_end_match_write_stats_webstats_submitted_bit, results_ok);
        }
        else if (!flags.test(_end_match_write_stats_data_mine_upload_completed_bit))
        {
            m_flags.set(_end_match_write_stats_data_mine_upload_initiated_bit, true);
            m_flags.set(_end_match_write_stats_data_mine_upload_completed_bit, true);
        }
        else
        {
            end_match_write_stats_flag_match_complete();
            m_flags.set(_end_match_write_stats_completed_bit, true);
        }
    }

    if (group_session->is_host() && m_flags.test(_end_match_write_stats_completed_bit) && life_cycle_state_handler_all_peers_have_main_menu_ready(this, group_session) &&
        group_session->get_session_membership()->peer_property_flag_test(_peer_property_flag_test_all_peers,
            _network_session_peer_properties_status_match_stats_written_bit))
    {
        group_session->get_session_parameters()->m_parameters.session_mode.set(_network_session_mode_post_game);
    }

    if (end_match_write_stats_network_time_since(m_end_match_write_stats_start_time) > g_network_configuration.end_match_write_stats_boot_threshold_seconds * 1000)
    {
        if (!m_flags.test(_end_match_write_stats_completed_bit))
        {
            end_match_write_stats_flag_match_complete();
            m_flags.set(_end_match_write_stats_completed_bit, true);
        }
        if (group_session->is_host() && life_cycle_state_handler_all_peers_have_main_menu_ready(this, group_session))
        {
            const c_network_session_membership *membership = group_session->get_session_membership();
            if (!end_match_write_stats_peer_stats_written(*membership->get_peer(membership->local_peer_index())))
            {
                group_session->host_boot_machine(membership->local_peer_index(), _network_session_boot_blocking_stats_write);
                PORT_NOTE_DISBAND("end match") disband_group_session();
                return;
            }
            unsigned long failed_peer_mask = 0;
            for (long peer_index = membership->get_first_peer(); peer_index != -1; peer_index = membership->get_next_peer(peer_index))
            {
                if (!end_match_write_stats_peer_stats_written(*membership->get_peer(peer_index)))
                    failed_peer_mask |= 1 << peer_index;
            }
            if (failed_peer_mask)
            {
                for (long peer_index = 0; peer_index < 16; peer_index++)
                {
                    if (failed_peer_mask & (1 << peer_index))
                        group_session->host_boot_machine(peer_index, _network_session_boot_blocking_stats_write);
                }
            }
        }
    }
}
