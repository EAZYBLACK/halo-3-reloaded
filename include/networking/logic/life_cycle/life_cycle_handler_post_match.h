#ifndef NETWORKING_LOGIC_LIFE_CYCLE_LIFE_CYCLE_HANDLER_POST_MATCH_H
#define NETWORKING_LOGIC_LIFE_CYCLE_LIFE_CYCLE_HANDLER_POST_MATCH_H

#include "networking/logic/life_cycle/life_cycle_handler_types.h"

// Functions defined in tu/networkinglibxbox/life_cycle_handler_post_match.cpp.

class c_network_session_membership;
class c_life_cycle_state_handler_post_match;

extern "C" long get_leader_player_index_from_session_membership(const c_network_session_membership *session_membership, long leader_peer_index);
extern "C" bool life_cycle_state_handler_post_match_squad_host_ready_for_matchmaking_start(c_life_cycle_state_handler_post_match *handler);

struct s_replicated_life_cycle_progress_post_match;

// bits of c_life_cycle_state_handler_post_match::m_flags
enum e_life_cycle_post_match_flags
{
    _life_cycle_post_match_in_main_menu_bit = 0,
    _life_cycle_post_match_timer_countdown_bit,
    _life_cycle_post_match_rematch_squad_host_bit,
    _life_cycle_post_match_rematch_joining_bit,
    _life_cycle_post_match_refreshed_stats_bit,
    _life_cycle_post_match_ready_for_matchmaking_start_bit,
    _life_cycle_post_match_ready_for_next_match_bit,
    _life_cycle_post_match_rematch_expected_bit,
    _life_cycle_post_match_waiting_for_stats_replication_bit
};

class c_life_cycle_state_handler_post_match : public c_life_cycle_state_handler {
    friend bool life_cycle_state_handler_post_match_squad_host_ready_for_matchmaking_start(c_life_cycle_state_handler_post_match *handler);
public:
    c_life_cycle_state_handler_post_match() : m_flags(0) {}
    virtual const char *get_state_string();
    virtual e_life_cycle_state_transition_type update_for_state_transition();
    virtual void exit(c_life_cycle_state_handler *previous_handler);
    virtual void enter(c_life_cycle_state_handler *previous, long entry_data_size, void *entry_data);
    virtual void update();
    void get_progress(s_life_cycle_matchmaking_progress *progress_out);
    __forceinline unsigned short get_flags() const { return m_flags; }
private:
    void update_squad_host();
    void update_group_host();
    long get_peer_rematch_team_index(long peer_index);
    void update_leader_idle_controllers();
    __forceinline long get_player_rematch_team_index(long player_index);
    unsigned short m_flags;
    long m_countdown_seconds_timer;
    long m_rematch_squad_host_update_timer;
    long m_ready_for_next_match_timer;
    long m_waiting_for_stats_replication_timer;
    long m_pre_rematch_squad_peer_count;
    private:
    void get_state_from_progress(struct s_replicated_life_cycle_progress_post_match *progress);

};

#endif // NETWORKING_LOGIC_LIFE_CYCLE_LIFE_CYCLE_HANDLER_POST_MATCH_H
