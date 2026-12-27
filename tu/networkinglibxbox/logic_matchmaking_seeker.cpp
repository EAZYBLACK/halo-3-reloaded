// OBJ: from the records 0x43ed60 0x43ee28 0x43ef80 0x43f008 0x43f090 0x43f0f0 0x43f1a0 0x43f238 0x43f4f8 0x43f5e0 0x43f7a8 0x43fa38 0x43fac0 0x43fe50 0x43ff88 0x440288
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "networking/online/online_session_results_types.h"
#include "cseries/cseries_types.h"
#include "networking/session_tracker_globals_types.h"
#include "networking/logic/logic_session_tracker.h"
#include "math/real_math.h"
#include "cseries/cseries_wrapped.h"
#include "shell/shell.h"
#include <string.h>
#include <ppcintrinsics.h>
#include <stdlib.h>

#include "game/multiplayer_game_hopper.h"
#include "networking/online/online_session_search_xenon.h"
#include "networking/transport/transport_security.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include "game/hopper_configuration.h"
#include "game/multiplayer_game_hopper_globals.h"
#include "networking/network_session_tracker_session_status_types.h"
#include "networking/session_tracker_globals_types.h"
#include "networking/logic/logic_session_tracker_types.h"
#include "networking/logic/logic_session_tracker_types.h"

#include "networking/logic/logic_matchmaking_seeker.h"
#include "networking/logic/logic_session_tracker_types.h"
#include "networking/transport/transport_security_types.h"
#include "networking/network_time_types.h"
#include "networking/network_configuration_types.h"
#include "networking/network_configuration.h"
#include "networking/online/online_session_search_types.h"
#include "networking/transport/transport_security_globals.h"
#include "networking/network_globals.h"
#include "cseries/cseries.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_quality.h"
// @address 0x8e64d8 network_time_globals
#include "cseries/crt_xdk.h"
#include "networking/network_time_access.h"
#include "networking/online/online_constants.h"
#include "networking/logic/session_tracker_class.h"
#include "networking/online/online_guide_xenon.h"
#include "networking/online/online_session_results.h"
#include "interface/user_interface_controller.h"
#include "networking/online_property_id_types.h"

// Scratch storage for the name and status temporaries:
// two sequential 16-byte slots, never shared. c2 shares the status slot
// into `name` whenever it believes the slot is never written - which is
// exactly what the accepted get_session_status `__restrict` summary claims
// (probe J: opaque call restores status@96). Merging both temporaries into
// one 32-byte struct fixes their relative offsets (name@+0, status@+16)
// and unions their live ranges across both loops, so the packer must place
// the buffer whole at r1+80 and results at r1+112. The two byte ranges are
// used in disjoint phases (ascii name in loop 1, tracker status in loop 2),
// so sharing the buffer is behaviorally identical.
// match: 0x456018: retained accepted name/status storage pairing, documented above.
struct s_seeker_name_status {
    char name[16];
    volatile long status_data[4];
};

#include "networking/logic/logic_session_tracker.h"

static __forceinline long long_interpolate_with_bounds(long start, long end, long rounds, long round)
{
    return (long)((real)(end - start) / (real)rounds * (real)round + (real)start);
}

static __forceinline e_online_nat_type logic_matchmaking_seeker_maximum_compatible_nat_type(e_online_nat_type nat_type)
{
    switch (nat_type)
    {
    case _online_nat_type_open:
        return _online_nat_type_strict;
    case _online_nat_type_moderate:
        return _online_nat_type_moderate;
    case _online_nat_type_none:
    case _online_nat_type_strict:
        return _online_nat_type_open;
    default:
        return _online_nat_type_open;
    }
}

static __forceinline void logic_matchmaking_seeker_get_skill_limits_for_preference(const s_matchmaking_session_properties *session_properties,
    long *minimum_skill_level, long *maximum_skill_level)
{
    network_matchmaking_build_allowed_skill_range(session_properties, g_network_configuration.search_stage_strict_skill_final_desired_skill_range, minimum_skill_level, maximum_skill_level);
}

#if !defined(_XBOX) || defined(__clang__)
extern "C" bool user_interface_matchmaking_get_cached_hopper_population(unsigned short hopper_id, long *out_population);
#endif

// @address 0x455c08 ?search_begin@c_matchmaking_seeker@@QAAXPBUs_matchmaking_seeker_search_start_parameters@@PBUs_matchmaking_session_properties@@PAVc_matchmaking_quality@@@Z
void c_matchmaking_seeker::search_begin(const s_matchmaking_seeker_search_start_parameters *search_start_parameters,
    const s_matchmaking_session_properties *session_properties, c_matchmaking_quality *matchmaking_quality)
{
    m_flags.m_storage = 0;
    m_current_session_search_index = -1;
    m_total_session_search_failures = 0;
    m_total_sessions_found = 0;
    m_total_session_searches = 0;
    m_total_session_contacted_count = 0;
    m_current_sessions_contacted_count = 0;
    memset(m_session_searches, 0, sizeof(m_session_searches));
    m_search_stage = _matchmaking_search_stage_strict_skill;
    m_search_stage_round = 0;
    m_search_preference = _matchmaking_search_preference_none;
    m_search_start_time = 0;
    m_current_search_completed_time = 0;
    memset(&m_session_properties, 0, sizeof(m_session_properties));
    e_matchmaking_search_preference search_preference = search_start_parameters->search_preference;
    m_ranked = false;
    m_game_mode = _online_context_value_default;
    m_game_type = _online_context_value_default;
    set_search_properties(session_properties, search_preference);
    unsigned long start_time = network_time_get();
    bool force_desperation = search_start_parameters->force_to_desperation;
    m_search_start_time = start_time;
    if (force_desperation)
    {
        long sessions_found_count = search_start_parameters->initial_desperation_sessions_found_count;
        m_total_session_searches = search_start_parameters->initial_desperation_session_search_count;
        m_total_session_contacted_count = sessions_found_count;
        m_search_stage = _matchmaking_search_stage_any;
        m_search_stage_round = g_network_configuration.search_stage_any_round_limit;
    }
#if !defined(_XBOX) || defined(__clang__)
    else if (m_search_preference != _matchmaking_search_preference_skill /* Best Skill */)
    {
        // In low-population playlists (<= 100 reported players, accounting for bot-inflated counts),
        // skip ~15 slow narrow strict-skill/region queries and jump straight to wide/any search so
        // real humans find each other immediately.
        long hopper_pop = -1;
        bool have_pop = user_interface_matchmaking_get_cached_hopper_population(
            (unsigned short)m_session_properties.hopper_identifier, &hopper_pop);
        if (!have_pop || hopper_pop <= 100)
        {
            m_search_stage = _matchmaking_search_stage_any;
            m_search_stage_round = g_network_configuration.search_stage_any_round_limit > 0
                ? g_network_configuration.search_stage_any_round_limit - 1
                : 0;
        }
    }
#endif
    if (search_start_parameters->expect_local_machine_in_search_results)
        m_flags.m_storage |= FLAG(_matchmaking_seeker_expect_local_machine_in_search_results_bit);
    else
        m_flags.m_storage &= ~FLAG(_matchmaking_seeker_expect_local_machine_in_search_results_bit);
    if (!session_tracker_globals.session_tracker.allocate_storage(_network_session_tracker_sort_desirability, _network_session_qos_status_data_matchmaking, matchmaking_quality))
    {
        m_flags.m_storage |= FLAG(_matchmaking_seeker_search_failed_bit);
        return;
    }
    m_flags.m_storage |= FLAG(_matchmaking_seeker_search_in_progress_bit);
}
void c_matchmaking_seeker::add_session_searches_to_matchmaking_quality(c_matchmaking_quality *matchmaking_quality)
{
    if ((m_flags.m_storage & FLAG(_matchmaking_seeker_search_in_progress_bit)) != 0)
    {
        for (long search_index = 0; search_index <= m_current_session_search_index; ++search_index)
            matchmaking_quality->add_session_search(&m_session_searches[search_index]);
    }
}
unsigned long c_matchmaking_seeker::get_current_search_start_time() const
{
    unsigned long start_time = network_time_get();
    if (m_current_session_search_index >= 0)
        start_time = m_session_searches[m_current_session_search_index].start_timestamp;
    return start_time;
}
// @address 0x455ed0 ?set_session_properties@c_matchmaking_seeker@@QAAXPBUs_matchmaking_session_properties@@@Z
void c_matchmaking_seeker::set_session_properties(const s_matchmaking_session_properties *session_properties)
{
    if ((m_flags.m_storage & FLAG(_matchmaking_seeker_online_search_in_progress_bit)) != 0)
        m_flags.m_storage &= ~FLAG(_matchmaking_seeker_online_search_in_progress_bit);
    m_flags.m_storage &= ~FLAG(_matchmaking_seeker_online_search_results_being_tracked_bit);
    session_tracker_globals.session_tracker.clear();
    set_search_properties(session_properties, m_search_preference);
    if (m_search_stage == _matchmaking_search_stage_desparation)
    {
        long search_index = m_current_session_search_index - 1;
        m_search_stage = _matchmaking_search_stage_any;
        m_search_stage_round = g_network_configuration.search_stage_any_round_limit;
        if (m_current_session_search_index - 1 < 0)
            search_index = 0;
        m_current_session_search_index = search_index;
    }
}
void c_matchmaking_seeker::set_search_properties(const s_matchmaking_session_properties *session_properties, e_matchmaking_search_preference search_preference)
{
    m_session_properties = *session_properties;
    m_search_preference = search_preference;
    const c_hopper_configuration *hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    m_game_mode = online_constant_get_game_mode_by_xlast_index(hopper_configuration->get_xlast_index());
    m_ranked = hopper_configuration->is_ranked();
    m_game_type = online_constant_get_game_type(m_ranked);
}

// @address 0x455d60 ?get_session_to_join@c_matchmaking_seeker@@QAA_NPAUs_suitable_matchmaking_session@@@Z
bool c_matchmaking_seeker::get_session_to_join(s_suitable_matchmaking_session *session_out)
{
    bool found;
    long session_count;
    found = false;
    session_count = session_tracker_globals.session_tracker.get_session_count();
    if ((m_flags.m_storage & FLAG(_matchmaking_seeker_online_search_results_being_tracked_bit)) != 0)
    {
        update_tracked_sessions();
        // Volatile: the out-param is written through the callee's `__restrict`
        // output pointer;
        // volatile keeps the status read after the call.
        // match: 0x455d60: retained accepted status-load workaround for the restricted callee summary.
        volatile s_network_session_tracker_session_status status;
        long session_index;
        for (session_index = 0; session_index < session_count; ++session_index)
        {
            session_tracker_globals.session_tracker.get_session_status(session_index, (s_network_session_tracker_session_status *)&status);
            if (status.status == _tracked_session_completed_full_qos)
            {
                session_tracker_globals.session_tracker.get_session_data(session_index, (s_network_session_tracker_session_data *)session_out);
                found = true;
                break;
            }
        }
    }
    return found;
}

void c_matchmaking_seeker::update_tracked_sessions(void)
{
    long session_count;
    long session_index;
    bool joinable;
    e_network_session_tracker_session_undesirable_reason reason;
    s_network_session_tracker_session_status status;
    session_count = session_tracker_globals.session_tracker.get_session_count();
    for (session_index = 0; session_index < session_count; ++session_index)
    {
        session_tracker_globals.session_tracker.get_session_status(session_index, &status);
        if (status.status != _tracked_session_completed_full_qos)
            continue;
        s_network_session_tracker_session_data session_data;
        if (!session_tracker_globals.session_tracker.get_session_data(session_index, &session_data))
        {
            network_session_tracker_mark_session_unsuitable(&session_data.description, _session_unsuitable_failed_to_get_session_data);
            continue;
        }
        joinable = true;
        s_matchmaking_session_search &search = m_session_searches[m_current_session_search_index];
        if (!(bool)(_rotl(search.query.query_flags.m_storage, 32 - _matchmaking_session_search_query_connection_threshold_excluded) & 1))
        {
            if (session_data.qos_result.ping_msec_median > search.query.connection_threshold_ms)
            {
#if !defined(_XBOX) || defined(__clang__)
                // While the undesirable flag is clear, remember one pending latency confirmation.
                // Clearing completion keeps this candidate out of join selection until fresh QoS arrives.
                s_session_tracker_session_data &tracked = *session_tracker_globals.session_tracker.get_tracked_session(session_index);
                if (tracked.undesirable_reason != _session_undesirable_latency)
                {
                    tracked.undesirable_reason = _session_undesirable_latency;
                    tracked.qos_received[_transport_qos_type_default] = false;
                    tracked.flags.set(_session_tracker_session_refresh_bit, true);
                    continue;
                }
#endif
                reason = _session_undesirable_latency;
                joinable = false;
            }
        }
        if (!joinable)
            network_session_tracker_mark_session_undesirable(&session_data.description, reason);
    }
}

void c_matchmaking_seeker::mark_current_session_search_query_failed(void)
{
    ++m_total_session_search_failures;
    ++m_session_searches[m_current_session_search_index].failure_count;
    m_session_searches[m_current_session_search_index].last_failure_time = network_time_get();
    m_flags.m_storage |= FLAG(_matchmaking_seeker_online_search_failed_bit);
}
void c_matchmaking_seeker::build_query_strict_skill(long search_stage_round, s_matchmaking_session_search_query *query_out)
{
    bool final_step = search_stage_round == g_network_configuration.search_stage_strict_skill_round_limit;

    query_out->stage = _matchmaking_search_stage_strict_skill;
    query_out->stage_round = search_stage_round;
    query_out->search_preference = m_search_preference;
    query_out->hopper_identifier = m_session_properties.hopper_identifier;
    query_out->party_size = m_session_properties.player_count;
    query_out->mixed_skill_party = ((m_session_properties.composition_flags & (1 << _network_session_matchmaking_composition_enable_mixed_skill_restriction_bit)) != 0);
    query_out->nat_type = logic_matchmaking_seeker_maximum_compatible_nat_type((e_online_nat_type)m_session_properties.most_restrictive_nat_type);

    long skill_range = long_interpolate_with_bounds(g_network_configuration.search_stage_strict_skill_initial_desired_skill_range,
        g_network_configuration.search_stage_strict_skill_final_desired_skill_range, g_network_configuration.search_stage_strict_skill_round_limit, search_stage_round);
    network_matchmaking_build_allowed_skill_range(&m_session_properties, skill_range, &query_out->min_skill_level, &query_out->max_skill_level);
    if (final_step)
    {
        long minimum_skill_level = 0;
        long maximum_skill_level = 0;
        logic_matchmaking_seeker_get_skill_limits_for_preference(&m_session_properties, &minimum_skill_level, &maximum_skill_level);
    }

    long skill_level_delta = long_interpolate_with_bounds(g_network_configuration.search_stage_strict_skill_initial_average_skill_range,
        g_network_configuration.search_stage_strict_skill_final_average_skill_range, g_network_configuration.search_stage_strict_skill_round_limit, search_stage_round);
    query_out->min_average_skill_level = PIN(m_session_properties.average_adjusted_skill_level - skill_level_delta, 1, 50);
    query_out->max_average_skill_level = PIN(m_session_properties.average_adjusted_skill_level + skill_level_delta, 1, 50);

    real fraction = (real)search_stage_round / (real)g_network_configuration.search_stage_strict_skill_round_limit;
    real mu_delta = interpolate_linear(g_network_configuration.search_stage_strict_skill_initial_mu_range, g_network_configuration.search_stage_strict_skill_final_mu_range, fraction);
    query_out->average_mu_min = m_session_properties.average_mu - mu_delta;
    query_out->average_mu_max = m_session_properties.average_mu + mu_delta;

    if (m_ranked)
        query_out->query_flags.set(_matchmaking_session_search_query_gamer_zone_excluded, true);

    query_out->gamer_zone = m_session_properties.gamer_zone;
    query_out->gamer_region = m_session_properties.gamer_region;
    query_out->language = m_session_properties.language;
    query_out->connection_threshold_ms = g_network_configuration.search_stage_strict_skill_connection_threshold_ms;
    query_out->session_of_quitters = ((m_session_properties.composition_flags & (1 << _network_session_matchmaking_composition_session_of_quitters_bit)) != 0);

    if (final_step)
    {
        query_out->query_flags.set(_matchmaking_session_search_query_average_experience_excluded, true);
    }
    else
    {
        long experience_delta = long_interpolate_with_bounds(g_network_configuration.search_stage_strict_skill_initial_average_experience_rank_range, 13,
            g_network_configuration.search_stage_strict_skill_round_limit - 1, search_stage_round);
        query_out->min_average_experience_rating = PIN(m_session_properties.average_experience_rank - experience_delta, 0, 13);
        query_out->max_average_experience_rating = PIN(m_session_properties.average_experience_rank + experience_delta, 0, 13);
    }
}

// the record's own views of the skill query and seeker
// Reconciled with the shared query and seeker definition in the owning header.

static __forceinline void logic_matchmaking_seeker_set_query_flag(short *flags, int bit, bool value)
{
    if (value)
        *flags |= 1 << bit;
    else
        *flags &= ~(1 << bit);
}

// @address 0x456c30 ?build_query_skill@c_matchmaking_seeker@@AAAXJPAUs_matchmaking_session_search_query@@@Z
void c_matchmaking_seeker::build_query_skill(long search_stage_round, s_matchmaking_session_search_query *query_out)
{
    bool last = search_stage_round == g_network_configuration.search_stage_skill_round_limit;
    build_query_strict_skill(g_network_configuration.search_stage_strict_skill_round_limit, query_out);
    query_out->stage = _matchmaking_search_stage_skill;
    query_out->stage_round = search_stage_round;
    query_out->search_preference = m_search_preference;
    if (m_search_preference != _matchmaking_search_preference_good_connection)
        query_out->connection_threshold_ms = g_network_configuration.search_stage_skill_connection_threshold_ms;
    if (m_ranked) {
        if (search_stage_round >= 0 || last)
            logic_matchmaking_seeker_set_query_flag(&query_out->query_flags.m_storage, _matchmaking_session_search_query_gamer_region_excluded, true);
        if (m_search_preference != _matchmaking_search_preference_language && (search_stage_round >= 1 || last))
            logic_matchmaking_seeker_set_query_flag(&query_out->query_flags.m_storage, _matchmaking_session_search_query_language_excluded, true);
        if (search_stage_round >= 3 || last)
            logic_matchmaking_seeker_set_query_flag(&query_out->query_flags.m_storage, _matchmaking_session_search_query_session_of_quitters_excluded, true);
    } else {
        if (search_stage_round >= 0 || last) {
            logic_matchmaking_seeker_set_query_flag(&query_out->query_flags.m_storage, _matchmaking_session_search_query_gamer_region_excluded, true);
            logic_matchmaking_seeker_set_query_flag(&query_out->query_flags.m_storage, _matchmaking_session_search_query_gamer_zone_excluded, true);
            logic_matchmaking_seeker_set_query_flag(&query_out->query_flags.m_storage, _matchmaking_session_search_query_session_of_quitters_excluded, true);
            if (m_search_preference != _matchmaking_search_preference_language)
                logic_matchmaking_seeker_set_query_flag(&query_out->query_flags.m_storage, _matchmaking_session_search_query_language_excluded, true);
        }
    }
}


static __forceinline e_online_data_type logic_matchmaking_seeker_get_property_data_type(long property_id)
{
    return k_online_property_data_type_map[property_id];
}
void c_matchmaking_seeker::build_online_query_from_query(const s_matchmaking_session_search_query *query, s_online_session_search_parameters *online_query_out)
{
    long hopper_identifier = query->hopper_identifier;
    online_query_out->controller_index = user_interface_controller_get_first_xbox_live_signed_in_non_guest();
    if (online_query_out->controller_index == -1)
        online_query_out->controller_index = _controller0;
    online_query_out->query = _online_session_search_query_id_playlist;
    online_query_out->context_count = 0;
    online_query_out->contexts[online_query_out->context_count].id = _online_context_id_game_type;
    online_query_out->contexts[online_query_out->context_count].value = m_game_type;
    ++online_query_out->context_count;
    online_query_out->contexts[online_query_out->context_count].id = _online_context_id_game_mode;
    online_query_out->contexts[online_query_out->context_count].value = m_game_mode;
    ++online_query_out->context_count;
    online_query_out->property_count = 0;
    online_query_out->properties[online_query_out->property_count].id = _online_property_id_hopper_identifier;
    online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_hopper_identifier);
    online_query_out->properties[online_query_out->property_count].value_as_long = hopper_identifier;
    ++online_query_out->property_count;
    online_query_out->properties[online_query_out->property_count].id = _online_property_id_min_skill_level;
    online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_min_skill_level);
    online_query_out->properties[online_query_out->property_count].value_as_long = query->min_skill_level;
    ++online_query_out->property_count;
    online_query_out->properties[online_query_out->property_count].id = _online_property_id_max_skill_level;
    online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_max_skill_level);
    online_query_out->properties[online_query_out->property_count].value_as_long = query->max_skill_level;
    ++online_query_out->property_count;
    online_query_out->properties[online_query_out->property_count].id = _online_property_id_mixed_skill_restricted;
    online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_mixed_skill_restricted);
    online_query_out->properties[online_query_out->property_count].value_as_long = query->mixed_skill_party != 0;
    ++online_query_out->property_count;
    online_query_out->properties[online_query_out->property_count].id = _online_property_id_nat_type;
    online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_nat_type);
    online_query_out->properties[online_query_out->property_count].value_as_long = query->nat_type;
    ++online_query_out->property_count;
    if (query->party_size > 8)
    {
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_joinable_party_size_9;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_joinable_party_size_9);
    }
    else
    {
        long hopper_ranking_property = query->party_size + 40;
        online_query_out->properties[online_query_out->property_count].id = hopper_ranking_property;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(hopper_ranking_property);
    }
    online_query_out->properties[online_query_out->property_count].value_as_long = 1;
    ++online_query_out->property_count;
    if (!(bool)(_rotl(query->query_flags.m_storage, 32 - _matchmaking_session_search_query_session_of_quitters_excluded) & 1))
    {
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_session_of_quitters;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_session_of_quitters);
        online_query_out->properties[online_query_out->property_count].value_as_long = query->session_of_quitters != 0;
        ++online_query_out->property_count;
    }
    if (!(bool)(_rotl(query->query_flags.m_storage, 32 - _matchmaking_session_search_query_language_excluded) & 1))
    {
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_language_override;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_language_override);
        online_query_out->properties[online_query_out->property_count].value_as_long = query->language;
        ++online_query_out->property_count;
    }
    if (!(bool)(_rotl(query->query_flags.m_storage, 32 - _matchmaking_session_search_query_gamer_zone_excluded) & 1))
    {
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_gamerzone_override;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_gamerzone_override);
        online_query_out->properties[online_query_out->property_count].value_as_long = query->gamer_zone;
        ++online_query_out->property_count;
    }
    if (!(bool)(_rotl(query->query_flags.m_storage, 32 - _matchmaking_session_search_query_gamer_region_excluded) & 1))
    {
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_country_code_override;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_country_code_override);
        online_query_out->properties[online_query_out->property_count].value_as_long = query->gamer_region;
        ++online_query_out->property_count;
    }
    if (!(bool)(query->query_flags.m_storage & FLAG(_matchmaking_session_search_query_average_skill_excluded)))
    {
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_min_average_skill_level;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_min_average_skill_level);
        online_query_out->properties[online_query_out->property_count].value_as_long = query->min_average_skill_level;
        ++online_query_out->property_count;
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_max_average_skill_level;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_max_average_skill_level);
        online_query_out->properties[online_query_out->property_count].value_as_long = query->max_average_skill_level;
        ++online_query_out->property_count;
    }
    if (!(bool)(_rotl(query->query_flags.m_storage, 32 - _matchmaking_session_search_query_average_experience_excluded) & 1))
    {
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_min_average_experience_rating;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_min_average_experience_rating);
        online_query_out->properties[online_query_out->property_count].value_as_long = query->min_average_experience_rating;
        ++online_query_out->property_count;
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_max_average_experience_rating;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_max_average_experience_rating);
        online_query_out->properties[online_query_out->property_count].value_as_long = query->max_average_experience_rating;
        ++online_query_out->property_count;
    }
    if (!(bool)(_rotl(query->query_flags.m_storage, 32 - _matchmaking_session_search_query_average_mu_excluded) & 1))
    {
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_min_average_mu;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_min_average_mu);
        online_query_out->properties[online_query_out->property_count].value_as_real = query->average_mu_min;
        ++online_query_out->property_count;
        online_query_out->properties[online_query_out->property_count].id = _online_property_id_max_average_mu;
        online_query_out->properties[online_query_out->property_count].type = logic_matchmaking_seeker_get_property_data_type(_online_property_id_max_average_mu);
        online_query_out->properties[online_query_out->property_count].value_as_real = query->average_mu_max;
        ++online_query_out->property_count;
    }
}

// @address 0x4563c0 ?update_tracked_session_statistics@c_matchmaking_seeker@@AAAXXZ
void c_matchmaking_seeker::update_tracked_session_statistics()
{
    long session_count = session_tracker_globals.session_tracker.get_session_count();
    s_matchmaking_session_search &search = m_session_searches[m_current_session_search_index];
    m_current_sessions_contacted_count = 0;
    search.qos_desired_count = 0;
    search.probe_only_qos_completed_count = 0;
    search.full_qos_completed_count = 0;
    search.undesireable_session_count = 0;
    search.unsuitable_reasons_count.set_all(0);
    search.unsuitable_session_count = 0;
    search.unsuitable_reasons_count.set_all(0);
    for (long index = 0; index < session_count; ++index) {
        if (session_tracker_globals.session_tracker.session_completed_initial_qos(index))
            ++m_current_sessions_contacted_count;
        // Volatile: the out-param is written through the callee's `__restrict`
        // output pointer;
        // volatile keeps the status reads after the call.
        // match: 0x4563c0: retained accepted status-load workaround for the restricted callee summary.
        volatile s_network_session_tracker_session_status status;
        session_tracker_globals.session_tracker.get_session_status(index, (s_network_session_tracker_session_status *)&status);
        switch (status.status) {
        case _tracked_session_qos_needed: ++search.qos_desired_count; break;
        case _tracked_session_completed_probe_only_qos: ++search.probe_only_qos_completed_count; break;
        case _tracked_session_completed_full_qos: ++search.full_qos_completed_count; break;
        case _tracked_session_unsuitable:
            ++search.unsuitable_session_count;
            ++search.unsuitable_reasons_count[status.unsuitable_reason];
            break;
        case _tracked_session_undesireable:
            ++search.undesireable_session_count;
            ++search.undesirable_reasons_count[status.undesirable_reason];
            break;
        default:
            // match: 0x4563c0: retained accepted unreachable-status assumption.
            __assume(0);
        }
    }
    if (search.unsuitable_session_count + search.undesireable_session_count == session_count)
        m_flags.m_storage &= ~FLAG(_matchmaking_seeker_online_search_results_being_tracked_bit);
}

// @address 0x81d3e8 g_transport_security_globals

// Returns the local secure address; a unit-prefixed
// `static __forceinline` helper with the same body keeps the inline
// boundary.
static __forceinline const void *logic_matchmaking_seeker_inl_address_get() { return &g_transport_security_globals.local_secure_address; }

// @address 0x456018 ?update_online_session_search@c_matchmaking_seeker@@AAAXXZ
void c_matchmaking_seeker::update_online_session_search()
{
    // The out-param is written through the accepted callee's `__restrict`
    // output pointer;
    // only the post-call field load goes through a volatile pointer, pinning
    // it below the call. Copied to a temp so the two compares share a
    // single load.
    s_seeker_name_status buffer;
    e_online_session_search_status search_status = online_session_search_get_status();
    bool search_complete = false;
    bool cleanup = true;
    bool failed = false;
    switch (search_status) {
    case _online_session_search_none: failed = true; break;
    case _online_session_search_in_progress: cleanup = false; break;
    case _online_session_search_complete: search_complete = true; break;
    case _online_session_search_failed: failed = true; break;
    default:
        // match: 0x456018: retained accepted unreachable-search-status assumption.
        __assume(0);
    }
    if (search_complete) {
        s_online_session_search_results results;
        results.result_count = 0;
        memset(results.results, 0, sizeof(results.results));
        if (!online_session_build_search_result_from_results_buffer((const char *)online_session_search_globals.session_search_overlapped_task + 8,
            &results)) {
            failed = true;
        } else {
            m_flags.m_storage |= FLAG(_matchmaking_seeker_online_search_results_being_tracked_bit);
            m_session_searches[m_current_session_search_index].session_count = results.result_count;
            m_session_searches[m_current_session_search_index].completed_timestamp = network_time_get();
            m_current_search_completed_time = network_time_get();
            m_total_sessions_found += results.result_count;
            const void *local_address = logic_matchmaking_seeker_inl_address_get();
            for (long index = 0; index < (long)results.result_count; ++index) {
                s_online_session_search_result *result = &results.results[index];
                strncpy(buffer.name, "UNKNOWN", 16);
                buffer.name[15] = 0;
                const wchar_t *input = result->session_name;
                char *output = buffer.name;
                long remaining = 16;
                wchar_t character;
                do {
                    character = *input;
                    if (remaining == 1) *output = 0;
                    else if (character <= 127) *output = (char)character;
                    else *output = '?';
                    ++input;
                    ++output;
                    --remaining;
                } while (character && remaining > 0);
                if (!transport_secure_address_compare(
                        (const s_transport_secure_address *)local_address, &result->description.host_address))
                    session_tracker_globals.session_tracker.add_session(buffer.name, &result->description);
            }
            long session_count = session_tracker_globals.session_tracker.get_session_count();
            if (session_count > 0) {
                long unsuitable = 0;
                long undesirable = 0;
                for (long index = 0; index < session_count; ++index) {
                    session_tracker_globals.session_tracker.get_session_status(index, (s_network_session_tracker_session_status *)buffer.status_data);
                    // match: 0x456018: retained accepted post-call status load for the restricted summary.
                    long type = buffer.status_data[0];
                    if (type == _tracked_session_unsuitable) ++unsuitable;
                    else if (type == _tracked_session_undesireable) ++undesirable;
                }
                if (unsuitable > 0 && unsuitable + undesirable == session_count) {
                    session_tracker_globals.session_tracker.clear_unsuitable_sessions();
                }
            }
        }
    }
    if (failed) mark_current_session_search_query_failed();
    if (cleanup) m_flags.m_storage &= ~FLAG(_matchmaking_seeker_online_search_in_progress_bit);
}

// @address 0x456d68 ?build_query_any@c_matchmaking_seeker@@AAAXJPAUs_matchmaking_session_search_query@@@Z
void c_matchmaking_seeker::build_query_any(long search_stage_round, s_matchmaking_session_search_query *query_out)
{
    bool last = search_stage_round == g_network_configuration.search_stage_any_round_limit;
    build_query_skill(g_network_configuration.search_stage_skill_round_limit, query_out);
    query_out->stage = _matchmaking_search_stage_any;
    query_out->stage_round = search_stage_round;
    query_out->search_preference = m_search_preference;
    if (query_out->search_preference != _matchmaking_search_preference_skill) {
        long delta = long_interpolate_with_bounds(g_network_configuration.search_stage_strict_skill_final_desired_skill_range,
            multiplayer_game_hopper_compute_skill_match_delta(m_session_properties.minimum_adjusted_skill_level),
            g_network_configuration.search_stage_any_round_limit, search_stage_round);
        network_matchmaking_build_allowed_skill_range(
            &m_session_properties, delta, &query_out->min_skill_level, &query_out->max_skill_level);
    }
    if (m_search_preference != _matchmaking_search_preference_good_connection) {
        if (last)
            logic_matchmaking_seeker_set_query_flag(&query_out->query_flags.m_storage, _matchmaking_session_search_query_connection_threshold_excluded, true);
        else {
            long limit = long_interpolate_with_bounds(g_network_configuration.search_stage_skill_connection_threshold_ms,
                g_network_configuration.search_stage_any_final_connection_threshold_ms, g_network_configuration.search_stage_any_round_limit - 1, search_stage_round);
            query_out->connection_threshold_ms = limit;
        }
    }
    if (last)
        logic_matchmaking_seeker_set_query_flag(&query_out->query_flags.m_storage, _matchmaking_session_search_query_average_mu_excluded, true);
    else {
        float fraction = (float)search_stage_round / (float)(g_network_configuration.search_stage_any_round_limit - 1);
        float delta = interpolate_linear(g_network_configuration.search_stage_strict_skill_final_mu_range,
            g_network_configuration.search_stage_any_final_mu_range, fraction);
        query_out->average_mu_min = m_session_properties.average_mu - delta;
        query_out->average_mu_max = m_session_properties.average_mu + delta;
    }
    if (last)
        logic_matchmaking_seeker_set_query_flag(&query_out->query_flags.m_storage, _matchmaking_session_search_query_average_skill_excluded, true);
    else {
        long delta = long_interpolate_with_bounds(g_network_configuration.search_stage_strict_skill_final_average_skill_range,
            g_network_configuration.search_stage_any_final_average_skill_range, g_network_configuration.search_stage_any_round_limit - 1, search_stage_round);
        query_out->min_average_skill_level = (m_session_properties.average_adjusted_skill_level - delta > 1 ? m_session_properties.average_adjusted_skill_level - delta : 1) < 50
            ? (m_session_properties.average_adjusted_skill_level - delta > 1 ? m_session_properties.average_adjusted_skill_level - delta : 1)
            : 50;
        query_out->max_average_skill_level = (m_session_properties.average_adjusted_skill_level + delta > 1 ? m_session_properties.average_adjusted_skill_level + delta : 1) < 50
            ? (m_session_properties.average_adjusted_skill_level + delta > 1 ? m_session_properties.average_adjusted_skill_level + delta : 1)
            : 50;
    }
}

// match: 0x456588: retain the accepted Boolean predicate boundary using the shared layout's scalar fields.
static __forceinline bool logic_matchmaking_seeker_sequence_holding(long search_index, unsigned char flags)
{
    if (search_index == -1)
        return false;
    return (flags >> _matchmaking_seeker_online_search_failed_bit) & 1;
}


// @address 0x456588 ?update_online_session_search_initiate@c_matchmaking_seeker@@AAAXXZ
void c_matchmaking_seeker::update_online_session_search_initiate()
{
    bool advance = false;
    bool repeat = false;
    if (m_current_session_search_index != -1) {
        if (logic_matchmaking_seeker_sequence_holding(m_current_session_search_index, m_flags.m_storage)) {
            long start = m_session_searches[m_current_session_search_index].last_failure_time;
            if ((int)network_time_get() - start > g_network_configuration.failed_session_search_wait_time_ms) {
                repeat = true;
                advance = true;
            }
        } else {
            long start = m_current_search_completed_time;
            if ((int)network_time_get() - start > g_network_configuration.session_search_wait_time_ms)
                advance = true;
        }
    } else {
        advance = true;
    }
    if (advance && m_search_stage == _matchmaking_search_stage_desparation) {
        long start = m_session_searches[m_current_session_search_index].start_timestamp;
        if ((int)network_time_get() - start < g_network_configuration.final_session_search_query_minimum_time_ms)
            advance = false;
        else
            repeat = true;
    }
    if (!advance)
        return;
    m_total_session_searches++;
    m_flags.m_storage &= ~FLAG(_matchmaking_seeker_online_search_failed_bit);
    session_tracker_globals.session_tracker.clear();
    m_total_session_contacted_count += m_current_sessions_contacted_count;
    m_current_sessions_contacted_count = 0;
    if (repeat) {
        m_session_searches[m_current_session_search_index].retry_count++;
    } else {
        long steps;
        m_current_session_search_index++;
        s_matchmaking_session_search *entry = &m_session_searches[m_current_session_search_index];
        switch (m_search_stage) {
        case _matchmaking_search_stage_strict_skill:
            build_query_strict_skill(m_search_stage_round, &entry->query);
            steps = g_network_configuration.search_stage_strict_skill_round_limit;
            break;
        case _matchmaking_search_stage_skill:
            build_query_skill(m_search_stage_round, &entry->query);
            steps = g_network_configuration.search_stage_skill_round_limit;
            break;
        default:
            build_query_any(m_search_stage_round, &entry->query);
            steps = g_network_configuration.search_stage_any_round_limit;
            break;
        }
        build_online_query_from_query(&entry->query, &entry->online_query);
        if (++m_search_stage_round > steps) {
            m_search_stage_round = 0;
            m_search_stage++;
        }
    }
    s_matchmaking_session_search *current = &m_session_searches[m_current_session_search_index];
    if (!online_session_search_initiate(&current->online_query)) {
        mark_current_session_search_query_failed();
        return;
    }
    m_session_searches[m_current_session_search_index].start_timestamp = (int)network_time_get();
    m_session_searches[m_current_session_search_index].stage = m_session_searches[m_current_session_search_index].query.stage;
    m_flags.m_storage |= FLAG(_matchmaking_seeker_online_search_in_progress_bit);
}

// --- 0x43ed60 c_matchmaking_seeker::update ---
// @address 0x455b40 ?update@c_matchmaking_seeker@@QAAXXZ
void c_matchmaking_seeker::update(void)
{
    unsigned char flags = m_flags.m_storage;
    if ((flags & FLAG(_matchmaking_seeker_search_failed_bit)) == 0) {
        if ((flags & FLAG(_matchmaking_seeker_online_search_in_progress_bit)) == 0 && (flags & FLAG(_matchmaking_seeker_online_search_results_being_tracked_bit)) == 0) {
            if (online_session_search_get_status() == _online_session_search_in_progress) {
                if ((flags & FLAG(_matchmaking_seeker_online_search_blocked_bit)) == 0)
                    m_flags.m_storage = flags | FLAG(_matchmaking_seeker_online_search_blocked_bit);
            } else {
                if ((flags & FLAG(_matchmaking_seeker_online_search_blocked_bit)) != 0)
                    m_flags.m_storage = flags & 0xdf;
                update_online_session_search_initiate();
            }
        }
        if ((m_flags.m_storage & FLAG(_matchmaking_seeker_online_search_in_progress_bit)) != 0)
            update_online_session_search();
        if ((m_flags.m_storage & FLAG(_matchmaking_seeker_online_search_results_being_tracked_bit)) != 0) {
            update_tracked_sessions();
            update_tracked_session_statistics();
        }
    }
}
