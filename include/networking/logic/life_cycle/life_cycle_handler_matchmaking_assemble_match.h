#ifndef NETWORKING_LOGIC_LIFE_CYCLE_LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_MATCH_H
#define NETWORKING_LOGIC_LIFE_CYCLE_LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_MATCH_H

// Functions defined in tu/networkinglibxbox/life_cycle_handler_matchmaking_assemble_match.cpp that other units call.

#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/logic/logic_matchmaking_composition_types.h"
#include "networking/logic/logic_matchmaking_composition_data_types.h"
#include "networking/life_cycle_session_address_state_types.h"

struct s_transport_qos_listener_stats;

// bits of c_life_cycle_state_handler_matchmaking_assemble_match::m_flag_bits
enum e_matchmaking_assemble_match_flags
{
    _matchmaking_assemble_match_qos_reply_block_set_bit = 0,
    _matchmaking_assemble_match_session_slots_set_bit,
    _matchmaking_assemble_match_ready_to_start_bit,
    _matchmaking_assemble_match_ready_to_lockdown_bit,
    _matchmaking_assemble_match_attempted_peer_eviction_bit,
    _matchmaking_assemble_match_evicting_peers_bit,
    _matchmaking_assemble_match_hit_giveup_timer_bit
};

class c_life_cycle_state_handler_matchmaking_assemble_match : public c_life_cycle_state_handler {
public:
    __forceinline void notify_qos_reply_block_set() { m_flag_bits.set(_matchmaking_assemble_match_qos_reply_block_set_bit, true); }
    c_life_cycle_state_handler_matchmaking_assemble_match() : m_flags(0) {}
    virtual const char *get_state_string();
    virtual e_life_cycle_state_transition_type update_for_state_transition();
    virtual void update();
    bool get_gather_party_properties(s_matchmaking_gather_party_properties *gather_party_properties_out);
    void get_progress(struct s_life_cycle_matchmaking_progress *progress);
    virtual void exit(c_life_cycle_state_handler *life_cycle_state_handler);
    void handle_missing_required_session_parameter(e_network_session_type network_session_type);
    virtual void enter(c_life_cycle_state_handler *from_handler, long entry_data_size, void *entry_data);
private:
    void update_progress();
    bool ready_to_lockdown();
    bool ready_to_start();
    bool continue_assembling();
    bool pick_games();
    unsigned long get_peer_mask_to_evict_for_team_balance();
    union { unsigned char m_flags; c_flags_no_init<long, unsigned char, 7> m_flag_bits; };
    unsigned long m_gather_start_time;
    unsigned long m_ready_to_start_time;
    s_matchmaking_session_properties m_advertised_session_properties;
    unsigned long m_qos_listener_stats_query_time;
    unsigned long m_last_qos_listener_data_replies_sent;
    // match: 0x3ff8b0: the address state is eight-byte aligned and cleared with doubleword stores.
    __declspec(align(8)) s_qos_listener_data m_qos_listener_data;
};

extern "C" bool transport_qos_listener_get_stats(const void *secure_id, s_transport_qos_listener_stats *transport_qos_listener_stats_out);

#endif // NETWORKING_LOGIC_LIFE_CYCLE_LIFE_CYCLE_HANDLER_MATCHMAKING_ASSEMBLE_MATCH_H
