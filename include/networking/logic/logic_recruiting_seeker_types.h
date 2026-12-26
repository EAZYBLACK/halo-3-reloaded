#ifndef NETWORKING_LOGIC_RECRUITING_SEEKER_TYPES_H
#define NETWORKING_LOGIC_RECRUITING_SEEKER_TYPES_H

#include "networking/transport/transport_security_types.h"


#include "networking/logic/logic_matchmaking_seeker.h"
struct s_recruiting_session_search_status {
    long session_count;                     /* (session_search.count in the search) */
    unsigned long start_timestamp;
    unsigned long completed_timestamp;
    long failure_count;                  /* (0x10 in the search) */
    long retry_count;
    unsigned long last_failure_time;
    long qos_desired_count, probe_only_qos_completed_count, full_qos_completed_count, unsuitable_session_count;
    c_static_array<long, 12> unsuitable_reasons_count;
    long undesirable_session_count;
    c_static_array<long, 2> undesirable_reasons_count;
    long join_results[20];
};
struct s_recruiting_session_search_query {
    long nop;
};
struct s_recruiting_session_search {
    s_recruiting_session_search_query query;
    s_recruiting_session_search_status status;
    s_online_session_search_parameters online_query;
    long unused_last;
};

#include <string.h>
#include "interface/user_interface_controller.h"
class c_matchmaking_quality;
enum e_recruiting_seeker_flags {
    _recruiting_seeker_search_in_progress_bit,
    _recruiting_seeker_expect_local_machine_in_search_results_bit,
    _recruiting_seeker_online_search_in_progress_bit,
    _recruiting_seeker_online_search_failed_bit,
    _recruiting_seeker_online_search_results_being_tracked_bit,
    _recruiting_seeker_search_failed_bit,
    k_recruiting_seeker_search_flags_count
};
// bits of c_recruiting_seeker::m_squad_search_flags
enum e_available_squad_search_flags
{
    _restrict_language_bit = 0,
    _restrict_gamerzone_bit,
    _restrict_rating_bit,
    _restrict_game_mode_campaign_bit,
    _restrict_game_mode_custom_game_bit,
    _restrict_game_mode_map_editor_bit,
    _restrict_game_mode_theater_bit,
    _restrict_game_size_small_bit,
    _restrict_game_size_medium_bit,
    _restrict_game_size_large_bit,
    _restrict_map_size_small_bit,
    _restrict_map_size_medium_bit,
    _restrict_map_size_large_bit,
    _restrict_game_rules_ctf_bit,
    _restrict_game_rules_slayer_bit,
    _restrict_game_rules_oddball_bit,
    _restrict_game_rules_king_bit,
    _restrict_game_rules_sandbox_bit,
    _restrict_game_rules_vip_bit,
    _restrict_game_rules_juggernaut_bit,
    _restrict_game_rules_territories_bit,
    _restrict_game_rules_assault_bit,
    _restrict_game_rules_infection_bit
};

class c_recruiting_seeker {
public:
 c_flags<e_recruiting_seeker_flags, unsigned char, k_recruiting_seeker_search_flags_count> flags;
 long m_squad_search_flags;
 e_controller_index m_controller_index;
 long m_session_search_count,m_current_session_search_index,m_total_session_search_failures,m_total_session_searches,m_total_sessions_found,m_current_sessions_contacted_count,m_total_session_contacted_count;
 unsigned long m_search_start_time;
 long m_current_search_completed_time;
 s_recruiting_session_search m_session_searches[16];
 long m_game_mode,m_game_type;
 __forceinline void initialize() {
  flags.clear(); m_squad_search_flags=0; m_controller_index=::user_interface_controller_get_first_xbox_live_signed_in_non_guest();
  m_session_search_count=0; m_current_session_search_index=-1; m_total_session_search_failures=0; m_total_session_searches=0; m_total_session_contacted_count=0; m_total_sessions_found=0; m_current_sessions_contacted_count=0;
  memset(m_session_searches,0,sizeof(m_session_searches)); m_search_start_time=0; m_current_search_completed_time=0; m_game_mode=_online_context_value_default; m_game_type=_online_context_value_default;
 }
 bool search_begin(e_controller_index controller_index, long squad_search_flags, bool, c_matchmaking_quality *matchmaking_quality);
private:
 friend void network_recruiting_search_update(void);
 void update_online_session_search_initiate();
 void build_online_query_from_query(const s_recruiting_session_search_query *query, s_online_session_search_parameters *online_query_out);
 void update_session_search();
 void update_online_session_search();
 void update_tracked_session_statistics();
 void mark_current_session_search_query_failed();
};
#endif
