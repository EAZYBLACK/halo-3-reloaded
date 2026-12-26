#ifndef NETWORKING_LOGIC_LOGIC_MATCHMAKING_SEEKER_H
#define NETWORKING_LOGIC_LOGIC_MATCHMAKING_SEEKER_H

#include "networking/online/online_context_types.h"
#include "networking/online/online_search_parameters.h"

#include "cseries/cseries_types.h"
#include "cseries/cseries_wrapped.h"
#include "memory/static_arrays.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include "networking/logic/logic_matchmaking_seeker_search_types.h"
#include <stddef.h>
#include "networking/online/online_nat_types.h"
#include "cseries/cseries.h"

enum e_network_session_matchmaking_composition_flags
{
    _network_session_matchmaking_composition_session_of_quitters_bit = 0,
    _network_session_matchmaking_composition_mixed_skill_bit,
    _network_session_matchmaking_composition_enable_mixed_skill_restriction_bit,
    _network_session_matchmaking_composition_valid_bit,
    k_network_session_matchmaking_composition_flags_count
};

enum e_matchmaking_session_search_query_flags
{
    _matchmaking_session_search_query_average_skill_excluded = 0,
    _matchmaking_session_search_query_average_mu_excluded,
    _matchmaking_session_search_query_average_experience_excluded,
    _matchmaking_session_search_query_gamer_zone_excluded,
    _matchmaking_session_search_query_gamer_region_excluded,
    _matchmaking_session_search_query_language_excluded,
    _matchmaking_session_search_query_connection_threshold_excluded,
    _matchmaking_session_search_query_session_of_quitters_excluded,
    k_matchmaking_session_search_query_flags_count = 9
};

enum { _online_nat_type_none = _online_nat_type_unknown };

enum e_matchmaking_seeker_flags
{
    _matchmaking_seeker_search_in_progress_bit,
    _matchmaking_seeker_expect_local_machine_in_search_results_bit,
    _matchmaking_seeker_online_search_in_progress_bit,
    _matchmaking_seeker_online_search_failed_bit,
    _matchmaking_seeker_online_search_results_being_tracked_bit,
    _matchmaking_seeker_online_search_blocked_bit,
    _matchmaking_seeker_search_failed_bit,
    k_matchmaking_seeker_search_flags_count
};

struct s_matchmaking_session_search_query
{
    long stage;
    long stage_round;
    unsigned short hopper_identifier;
    long min_skill_level;
    long max_skill_level;
    long party_size;
    bool mixed_skill_party;
    long nat_type;
    long min_average_skill_level;
    long max_average_skill_level;
    real average_mu_min;
    real average_mu_max;
    long min_average_experience_rating;
    long max_average_experience_rating;
    long gamer_zone;
    long gamer_region;
    long language;
    long connection_threshold_ms;
    bool session_of_quitters;
    long search_preference;
    c_flags<e_matchmaking_session_search_query_flags, short, k_matchmaking_session_search_query_flags_count> query_flags;
    short pad52;
    long pad54;
};

#pragma pack(push, 4)

struct s_matchmaking_session_search {          /* 824 bytes */
    long session_count;
    unsigned long start_timestamp;
    unsigned long completed_timestamp;
    long failure_count;
    long retry_count;
    unsigned long last_failure_time;
    long stage;
    long qos_desired_count;
    long probe_only_qos_completed_count;
    long full_qos_completed_count;
    long unsuitable_session_count;
    c_static_array<long, 12> unsuitable_reasons_count;
    long undesireable_session_count;
    c_static_array<long, 2> undesirable_reasons_count;
    long join_results[20];
    s_matchmaking_session_search_query query;
    s_online_session_search_parameters online_query;
    long pad334;
};
#pragma pack(pop)

class c_matchmaking_quality;
struct s_suitable_matchmaking_session;

// values of c_matchmaking_seeker::m_search_stage, s_matchmaking_session_search_query::stage
enum e_matchmaking_search_stage
{
    _matchmaking_search_stage_strict_skill = 0,
    _matchmaking_search_stage_skill,
    _matchmaking_search_stage_any,
    _matchmaking_search_stage_desparation,
    k_matchmaking_search_stage_count
};

class c_matchmaking_seeker
{
public:
    c_flags<e_matchmaking_seeker_flags, unsigned char, k_matchmaking_seeker_search_flags_count> m_flags;
    long m_current_session_search_index;
    long m_search_stage;
    long m_search_stage_round;
    long m_total_sessions_found;
    long m_total_session_search_failures;
    long m_total_session_searches;
    long m_current_sessions_contacted_count;
    long m_total_session_contacted_count;
    unsigned long m_search_start_time;
    long m_current_search_completed_time;
    long pad44;
    s_matchmaking_session_search m_session_searches[16];
    s_matchmaking_session_properties m_session_properties;
    e_matchmaking_search_preference m_search_preference;
    bool m_ranked;
    long m_game_mode;
    long m_game_type;
public:
    __forceinline unsigned long get_initial_search_start_time() const { return m_search_start_time; }
    __forceinline bool search_in_progress() const { return (m_flags.m_storage & FLAG(_matchmaking_seeker_search_in_progress_bit)) != 0; }
    __forceinline long get_total_sessions_contacted_count() const
    {
        long count = 0;
        if (search_in_progress()) count = m_current_sessions_contacted_count + m_total_session_contacted_count;
        return count;
    }
    __forceinline long get_current_sessions_joinable_count() const
    {
        long count = 0;
        if (m_current_session_search_index >= 0)
            count = m_session_searches[m_current_session_search_index].full_qos_completed_count;
        return count;
    }
    __forceinline long get_session_search_stage() const { return m_search_stage; }
    __forceinline long get_total_session_search_count() const
    {
        long count = 0;
        if (search_in_progress()) count = m_total_session_searches;
        return count;
    }
    __forceinline void get_current_skill_range(long *skill_min_out, long *skill_max_out) const
    {
        *skill_min_out = 1;
        *skill_max_out = 1;
        if (m_current_session_search_index >= 0)
        {
            *skill_min_out = m_session_searches[m_current_session_search_index].query.min_skill_level;
            *skill_max_out = m_session_searches[m_current_session_search_index].query.max_skill_level;
        }
    }
    void search_begin(const s_matchmaking_seeker_search_start_parameters *search_start_parameters,
        const s_matchmaking_session_properties *session_properties, c_matchmaking_quality *matchmaking_quality);
    bool get_session_to_join(s_suitable_matchmaking_session *session_out);
    void add_session_searches_to_matchmaking_quality(c_matchmaking_quality *matchmaking_quality);
    unsigned long get_current_search_start_time() const;
    void set_session_properties(const s_matchmaking_session_properties *session_properties);
    void update();
private:
    void set_search_properties(const s_matchmaking_session_properties *session_properties, e_matchmaking_search_preference search_preference);
    void mark_current_session_search_query_failed();
    void update_tracked_sessions();
    void build_query_strict_skill(long search_stage_round, s_matchmaking_session_search_query *query_out);
    void build_online_query_from_query(const s_matchmaking_session_search_query *query, s_online_session_search_parameters *online_query_out);
    void update_online_session_search();
    void update_tracked_session_statistics();
    void update_online_session_search_initiate();
    void build_query_skill(long search_stage_round, s_matchmaking_session_search_query *query_out);
    void build_query_any(long search_stage_round, s_matchmaking_session_search_query *query_out);
};

typedef char matchmaking_online_property_size[(sizeof(s_online_property) == 24) ? 1 : -1];
typedef char matchmaking_search_join_results_offset[(offsetof(s_matchmaking_session_search, join_results) == 0x68) ? 1 : -1];
typedef char matchmaking_seeker_search_index_offset[(offsetof(c_matchmaking_seeker, m_current_session_search_index) == 4) ? 1 : -1];
typedef char matchmaking_seeker_searches_offset[(offsetof(c_matchmaking_seeker, m_session_searches) == 0x30) ? 1 : -1];
typedef char matchmaking_session_search_query_size[(sizeof(s_matchmaking_session_search_query) == 0x58) ? 1 : -1];
typedef char matchmaking_session_search_size[(sizeof(s_matchmaking_session_search) == 0x338) ? 1 : -1];
typedef char matchmaking_session_search_query_offset[(offsetof(s_matchmaking_session_search, query) == 0xb8) ? 1 : -1];
typedef char matchmaking_session_search_online_query_offset[(offsetof(s_matchmaking_session_search, online_query) == 0x110) ? 1 : -1];

enum e_online_data_type;
extern e_online_data_type k_online_property_data_type_map[];
#endif // NETWORKING_LOGIC_LOGIC_MATCHMAKING_SEEKER_H
