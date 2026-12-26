#ifndef NETWORKING_LOGIC_LIFE_CYCLE_LIFE_CYCLE_HANDLER_MATCHMAKING_FIND_AND_ASSEMBLE_MATCH_INTERNALS_H
#define NETWORKING_LOGIC_LIFE_CYCLE_LIFE_CYCLE_HANDLER_MATCHMAKING_FIND_AND_ASSEMBLE_MATCH_INTERNALS_H

#include "cseries/cseries_wrapped.h"
#include "networking/life_cycle_session_address_state_types.h"
#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_entry_types.h"
#include "networking/logic/life_cycle/life_cycle_state_transition_types.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include "networking/logic/logic_matchmaking_seeker.h"
#include "networking/suitable_matchmaking_session_types.h"

struct s_matchmaking_seeker_search_start_parameters;
struct s_matchmaking_search_party_properties;
struct s_matchmaking_gather_party_properties;
class c_matchmaking_quality;

typedef c_matchmaking_seeker s_find_assemble_matchmaking_seeker;

// bits of c_life_cycle_state_handler_matchmaking_find_and_assemble_match::flags
enum e_matchmaking_find_and_assemble_match_flags
{
    _matchmaking_find_and_assemble_match_qos_reply_block_set_bit = 0,
    _matchmaking_find_and_assemble_match_session_slots_set_bit,
    _matchmaking_find_and_assemble_match_search_started_bit,
    _matchmaking_find_and_assemble_match_permitted_to_join_remote_sessions_bit,
    _matchmaking_find_and_assemble_match_joining_remote_session_bit,
    _matchmaking_find_and_assemble_match_leaving_group_after_joining_another_bit,
    _matchmaking_find_and_assemble_match_search_in_desperation_bit
};

class c_life_cycle_state_handler_matchmaking_find_and_assemble_match : public c_life_cycle_state_handler
{
public:
    __forceinline void notify_qos_reply_block_set() { flags.set(_matchmaking_find_and_assemble_match_qos_reply_block_set_bit, true); }
    c_life_cycle_state_handler_matchmaking_find_and_assemble_match() { flags.clear(); }
    virtual void update();
    virtual const char *get_state_string();
    __forceinline void get_progress(s_life_cycle_matchmaking_progress *progress_out) { get_matchmaking_progress_for_squad_search(progress_out); }
    virtual e_life_cycle_state_transition_type update_for_state_transition();
    bool get_search_party_properties(s_matchmaking_search_party_properties *search_party_properties_out);
    bool get_gather_party_properties(s_matchmaking_gather_party_properties *gather_party_properties_out);
    void exit(c_life_cycle_state_handler *next_handler);
    virtual void enter(c_life_cycle_state_handler *previous_handler, long entry_data_size, void *entry_data);

private:
    void update_gathering();
    void update_joining();
    void update_leaving();
    c_flags_no_init<long, unsigned char, 7> flags;
    char alignment_storage[0x30 - 0x29];
    s_find_assemble_matchmaking_seeker m_matchmaking_seeker;
    char seeker_trailing_storage[0x3488 - sizeof(c_matchmaking_seeker)];
    s_suitable_matchmaking_session m_current_session_join_attempt;
    unsigned long m_gather_start_time;
    unsigned long m_desperation_start_time;
    char leaving_timer_storage[0x4904 - 0x4900];
    s_matchmaking_session_properties m_advertised_session_properties;
    s_find_and_assemble_data m_enter_find_and_assemble_data;
    union
    {
        long session_address_words[9];
        s_qos_listener_data m_qos_listener_data;
    };
};

struct s_find_assemble_quality
{
    char header_storage[8];
    unsigned char aborted;
    char metrics_storage[0x88 - 0x09];
    long search_time;
};

#endif // NETWORKING_LOGIC_LIFE_CYCLE_LIFE_CYCLE_HANDLER_MATCHMAKING_FIND_AND_ASSEMBLE_MATCH_INTERNALS_H
