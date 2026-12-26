#ifndef NETWORKING_LOGIC_LIFE_CYCLE_HANDLER_MATCHMAKING_ARBITRATION_H
#define NETWORKING_LOGIC_LIFE_CYCLE_HANDLER_MATCHMAKING_ARBITRATION_H

#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/online/online_arbitration_types.h"

enum e_network_leaderboard_write_status
{
    _network_leaderboard_write_status_none = 0,
    _network_leaderboard_write_in_progress,
    _network_leaderboard_write_completed,
    k_network_leaderboard_write_status_count
};

// bits of c_life_cycle_state_handler_matchmaking_arbitration::m_flags
enum e_matchmaking_arbitration_flags
{
    _matchmaking_arbitration_entered_as_host_bit = 0,
    _matchmaking_arbitration_initiated_bit,
    _matchmaking_arbitration_blocked_bit,
    _matchmaking_arbitration_complete_bit,
    _matchmaking_arbitration_complete_as_host_bit,
    _matchmaking_arbitration_set_teams_bit,
    _matchmaking_arbitration_repeated_play_set_bit,
    _matchmaking_arbitration_set_initial_participants_bit,
    _matchmaking_arbitration_failed_bit,
    _matchmaking_arbitration_start_match_session_initiated_bit,
    _matchmaking_arbitration_start_match_session_completed_bit,
    _matchmaking_arbitration_start_match_session_failed_bit,
    _matchmaking_arbitration_start_match_initial_stats_write_initiated_bit,
    _matchmaking_arbitration_start_match_initial_stats_write_completed_bit,
    _matchmaking_arbitration_start_match_initial_stats_write_failed_bit,
    _matchmaking_arbitration_start_match_initial_stats_write_blocked_bit,
    _matchmaking_arbitration_failed_not_enough_hosts_bit,
    _matchmaking_arbitration_waiting_for_repeated_play_ready_bit,
    _matchmaking_arbitration_waiting_for_clients_to_arbitrate_bit
};

class c_life_cycle_state_handler_matchmaking_arbitration : public c_life_cycle_state_handler {
public:
    c_life_cycle_state_handler_matchmaking_arbitration() : m_flags(0) {}
    virtual void update();
    virtual e_life_cycle_state_transition_type update_for_state_transition();
    virtual void enter(c_life_cycle_state_handler *from_handler, long entry_data_size, void *entry_data);
    virtual void exit(c_life_cycle_state_handler *next_handler);
    __forceinline void get_progress(s_life_cycle_matchmaking_progress *progress_out) { get_matchmaking_progress_for_setting_up_match(progress_out); }
    virtual const char *get_state_string();
private:
    void mark_arbitration_complete();
    void update_start_match();
    void update_arbitration();
    void update_initial_stats_write();
    bool ready_to_start();
    bool session_membership_matches_arbitration_registration_results();
    void update_repeated_play();
    unsigned int m_flags;
    unsigned long arbitration_start_time;
    unsigned long m_arbitration_waiting_for_completion_start_time;
    s_arbitration_registration_result m_arbitration_registration_results;
};

typedef char matchmaking_arbitration_handler_size[(sizeof(void *) != 4 || ((sizeof(c_life_cycle_state_handler_matchmaking_arbitration) == 0x1c0))) ? 1 : -1];

#endif
