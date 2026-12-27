// networkinglibxbox/logic_matchmaking_desirability.obj: from the records 0x422d88 0x422e10 0x422ea0 0x422f08 0x422ff8 0x4230e8 0x4231f8 0x423a78 0x423b00 0x423ba0 0x423c70 0x423db8
// @flags /TP /O2 /Oc
#include "memory/bitstream.h"
// @address 0x4399a8 network_matchmaking_gather_party_properties_valid
// @address 0x43a5a8 ?network_matchmaking_session_properties_valid@@YA_NPBUs_matchmaking_session_properties@@@Z
// @address 0x439bf0 ?network_matchmaking_build_allowed_skill_range@@YAXPBUs_matchmaking_session_properties@@JPAJ1@Z
// @address 0x43a7a0 ?network_matchmaking_session_properties_encode@@YAXPAVc_bitstream@@PBUs_matchmaking_session_properties@@@Z
// @address 0x439d00 ?network_matchmaking_compute_session_desirability@@YA?AW4e_matchmaking_desirability_result@@PBUs_matchmaking_gather_party_properties@@PBUs_matchmaking_search_party_properties@@PAJ@Z
// @address 0x4589e0 ?network_team_picker_pick_teams@@YA_NJJJJ_N000JPBUs_network_team_picker_player@@PAJ2@Z
// @address 0x2b8c50 ?multiplayer_game_hopper_compute_skill_match_delta@@YAJJ@Z
// @address 0x231d70 ?write_bits_internal@c_bitstream@@AAAXPBEJ@Z
// @address 0x439a10 ?network_matchmaking_gather_party_properties_decode@@YA_NPAVc_bitstream@@PAUs_matchmaking_gather_party_properties@@@Z
// @address 0x439b00 ?network_matchmaking_search_party_properties_decode@@YA_NPAVc_bitstream@@PAUs_matchmaking_search_party_properties@@@Z
#include "networking/network_configuration.h"
#include <math.h>
#include "networking/network_configuration_types.h"
#include <string.h>
#include "game/multiplayer_game_hopper_globals.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include "networking/network_team_picker.h"
#include "networking/logic/matchmaking_desirability_result_types.h"







#include "networking/network_team_picker_player_types.h"

#include "game/hopper_configuration.h"
#include "networking/logic/logic_matchmaking_seeker.h"
#include "cseries/language_types.h"
#include "networking/online/online_gamer_region_types.h"


template<typename t_type> inline const t_type &pin_value(const t_type &value, const t_type &lower, const t_type &upper)
{
    const t_type &pinned = value > lower ? value : lower;
    return pinned < upper ? pinned : upper;
}

const long logic_matchmaking_desirability_skill_level_bounds[2] = { 1, 50 };


// 0x4230e8
void network_matchmaking_build_allowed_skill_range(const s_matchmaking_session_properties *session_properties, long desired_skill_range_outside_party_range,
    long *minimum_skill_level_out, long *maximum_skill_level_out)
{
    long minimum_allowed_skill_level = pin_value(
        session_properties->maximum_skill_level - multiplayer_game_hopper_compute_skill_match_delta(session_properties->maximum_skill_level),
        logic_matchmaking_desirability_skill_level_bounds[0], logic_matchmaking_desirability_skill_level_bounds[1]);
    long maximum_allowed_skill_level = pin_value(
        session_properties->minimum_adjusted_skill_level + multiplayer_game_hopper_compute_skill_match_delta(session_properties->minimum_adjusted_skill_level),
        logic_matchmaking_desirability_skill_level_bounds[0], logic_matchmaking_desirability_skill_level_bounds[1]);
    *maximum_skill_level_out = pin_value(session_properties->maximum_skill_level + desired_skill_range_outside_party_range, minimum_allowed_skill_level, maximum_allowed_skill_level);
    *minimum_skill_level_out = pin_value(session_properties->minimum_adjusted_skill_level - desired_skill_range_outside_party_range, minimum_allowed_skill_level, maximum_allowed_skill_level);
}


// 0x422d88
// @address 0x439890 network_matchmaking_build_gather_party_properties
extern "C" void network_matchmaking_build_gather_party_properties(
    const s_matchmaking_session_properties *composition, long gather_time_seconds, long preference, s_matchmaking_gather_party_properties *gather_party_properties_out)
{
    gather_party_properties_out->gather_time_seconds = 0;
    memcpy(&gather_party_properties_out->session_properties, composition, sizeof(gather_party_properties_out->session_properties));
    gather_party_properties_out->gather_time_seconds = (gather_time_seconds > 0 ? gather_time_seconds : 0) < 0x1fff ? (gather_time_seconds > 0 ? gather_time_seconds : 0) : 0x1fff;
    gather_party_properties_out->preferences.preference = preference;
    if (preference == _matchmaking_search_preference_skill)
    {
        network_matchmaking_build_allowed_skill_range(composition, g_network_configuration.search_stage_strict_skill_final_desired_skill_range,
            (long *)&gather_party_properties_out->preferences.minimum_skill_level, (long *)&gather_party_properties_out->preferences.maximum_skill_level);
    }
}

// 0x422e10
// @address 0x439918 network_matchmaking_build_search_party_properties
extern "C" void network_matchmaking_build_search_party_properties(
    const s_matchmaking_session_properties *composition, long search_time_seconds, long preference, s_matchmaking_search_party_properties *search_party_properties_out)
{
    memset(&search_party_properties_out->searching_time_seconds, 0, sizeof(search_party_properties_out->searching_time_seconds));
    search_party_properties_out->connection_latency_ms = 1000;
    memcpy(&search_party_properties_out->session_properties, composition, sizeof(search_party_properties_out->session_properties));
    search_party_properties_out->searching_time_seconds = (search_time_seconds > 0 ? search_time_seconds : 0) < 0x3ff ? (search_time_seconds > 0 ? search_time_seconds : 0) : 0x3ff;
    search_party_properties_out->preferences.preference = preference;
    if (preference == _matchmaking_search_preference_skill)
    {
        network_matchmaking_build_allowed_skill_range(composition, g_network_configuration.search_stage_strict_skill_final_desired_skill_range,
            (long *)&search_party_properties_out->preferences.minimum_skill_level, (long *)&search_party_properties_out->preferences.maximum_skill_level);
    }
}

// @address 0x4399a8 network_matchmaking_gather_party_properties_valid
extern "C" bool network_matchmaking_gather_party_properties_valid(const s_matchmaking_gather_party_properties *gather_party_properties)
{
    bool valid = true;
    valid = valid && network_matchmaking_session_properties_valid(&gather_party_properties->session_properties);
    valid = valid && network_matchmaking_session_preferences_valid(&gather_party_properties->preferences);
    return valid;
}

// 0x423a78
bool network_matchmaking_session_properties_valid(const s_matchmaking_session_properties *session_properties)
{
    bool valid = true;
    if (session_properties->player_count < 1 || session_properties->player_count > 16)
        valid = false;
    if (session_properties->average_adjusted_skill_level < 1 || session_properties->average_adjusted_skill_level > 50)
        valid = false;
    if (session_properties->maximum_skill_level < 1 || session_properties->maximum_skill_level > 50)
        valid = false;
    if (session_properties->minimum_adjusted_skill_level < 1 || session_properties->minimum_adjusted_skill_level > 50)
        valid = false;
    if (session_properties->average_experience_rank < 0 || session_properties->average_experience_rank >= 14)
        valid = false;
    return valid;
}

bool network_matchmaking_session_preferences_valid(const s_matchmaking_search_party_preferences *preferences)
{
    bool valid = true;
    valid = valid && preferences->preference >= 0 && preferences->preference < k_matchmaking_search_preference_count;
    if (valid && preferences->preference == _matchmaking_search_preference_skill) {
        valid = valid && preferences->minimum_skill_level >= 1 && preferences->minimum_skill_level <= 50;
        valid = valid && preferences->maximum_skill_level >= 1 && preferences->maximum_skill_level <= 50;
        valid = valid && preferences->minimum_skill_level <= preferences->maximum_skill_level;
    }
    return valid;
}

// @address 0x43a6d0 network_matchmaking_search_party_preferences_decode
bool network_matchmaking_search_party_preferences_decode(c_bitstream *bitstream, s_matchmaking_search_party_preferences *search_party_preferences_out)
{
    search_party_preferences_out->preference = bitstream->read_integer("skill-preference", 2);
    if (search_party_preferences_out->preference == _matchmaking_search_preference_skill)
    {
        search_party_preferences_out->minimum_skill_level = bitstream->read_integer("skill-minimum", 6);
        search_party_preferences_out->maximum_skill_level = bitstream->read_integer("skill-maximum", 6);
    }
    bool success = true;
    success = success && !bitstream->error_occurred();
    success = success && network_matchmaking_session_preferences_valid(search_party_preferences_out);
    return success;
}

void network_matchmaking_session_properties_encode(c_bitstream *bitstream, const s_matchmaking_session_properties *session_properties)
{
    bitstream->write_integer("hopper-identifier", session_properties->hopper_identifier, 16);
    bitstream->write_bool("hopper-ranked", session_properties->hopper_ranked);
    bitstream->write_integer("player-count", session_properties->player_count - 1, 4);
    bitstream->write_integer("player-valid-flags", session_properties->player_valid_flags[0], 16);
    long player_index = 0;
    const s_matchmaking_session_player_properties *player = session_properties->players;
    do
    {
        if (session_properties->player_valid_flags[player_index >> 5] & (1 << (player_index & 31)))
        {
            bitstream->write_integer("player-peer-index", player->peer_index, 5);
            bitstream->write_integer("player-party-index", player->party_index, 4);
        }
        player_index++;
        player++;
    } while (player_index < 16);
    bitstream->write_integer("average-adjusted-skill-level", session_properties->average_adjusted_skill_level, 6);
    bitstream->write_integer("maximum-skill-level", session_properties->maximum_skill_level, 6);
    bitstream->write_integer("minimum-adjusted-skill-level", session_properties->minimum_adjusted_skill_level, 6);
    bitstream->write_raw_data("average-mu", &session_properties->average_mu, 32);
    bitstream->write_integer("average-experience-rank", session_properties->average_experience_rank, 4);
    bitstream->write_integer("party-needed-mask", session_properties->party_needed_mask, 16);
    bitstream->write_integer("party-can-join-mask", session_properties->party_can_join_mask, 16);
    bitstream->write_integer("good-host-count", session_properties->good_host_count, 5);
    bitstream->write_integer("most-restrictive-nat-type", session_properties->most_restrictive_nat_type, 2);
    bitstream->write_integer("gamer-zone", session_properties->gamer_zone, 3);
    bitstream->write_integer("gamer-region", session_properties->gamer_region, 7);
    bitstream->write_integer("language", session_properties->language, 4);
    bitstream->write_integer("nat-type", session_properties->nat_type, 2);
    bitstream->write_integer("flags", session_properties->composition_flags, 4);
}

static __forceinline void logic_matchmaking_desirability_read_raw_data(c_bitstream *packet, const char *debug_string, void *raw_data, long size_in_bits)
{
    unsigned char *data = (unsigned char *)raw_data;
    if ((unsigned long)size_in_bits >= 64)
    {
        unsigned long word_count = (unsigned long)size_in_bits / 64;
        size_in_bits -= word_count * 64;
        do
        {
            *(unsigned __int64 *)data = bitstream_read_accumulator_from_memory(packet, 64);
            data += sizeof(unsigned __int64);
        } while (--word_count != 0);
    }
    if (size_in_bits != 0)
    {
        unsigned __int64 value = bitstream_read_accumulator_from_memory(packet, size_in_bits) << (unsigned long)(64 - size_in_bits);
        if (size_in_bits >= 8)
        {
            unsigned long byte_count = (unsigned long)size_in_bits / 8;
            size_in_bits -= byte_count * 8;
            do
            {
                *data++ = (unsigned char)(value >> 56);
                value <<= 8;
            } while (--byte_count != 0);
        }
        if (size_in_bits != 0)
            *data = (unsigned char)(value >> 56);
    }
}

// 0x423db8
// @address 0x43a8e8 ?network_matchmaking_session_properties_decode@@YA_NPAVc_bitstream@@PAUs_matchmaking_session_properties@@@Z
bool network_matchmaking_session_properties_decode(c_bitstream *bitstream, s_matchmaking_session_properties *session_properties_out)
{
    bool valid = true;
    session_properties_out->hopper_identifier = (unsigned short)bitstream->read_integer("hopper-identifier", 16);
    session_properties_out->hopper_ranked = bitstream->read_bool("hopper-ranked");
    session_properties_out->player_count = bitstream->read_integer("player-count", 4) + 1;
    session_properties_out->player_valid_flags[0] = bitstream->read_integer("player-valid-flags", 16);
    for (long player_index = 0; player_index < 16; player_index++)
    {
        if (session_properties_out->player_valid_flags[player_index >> 5] & (1 << (player_index & 31)))
        {
            s_matchmaking_session_player_properties *player = &session_properties_out->players[player_index];
            player->peer_index = bitstream->read_integer("player-peer-index", 5);
            player->party_index = bitstream->read_integer("player-party-index", 4);
        }
    }
    session_properties_out->average_adjusted_skill_level = bitstream->read_integer("average-adjusted-skill-level", 6);
    session_properties_out->maximum_skill_level = bitstream->read_integer("maximum-skill-level", 6);
    session_properties_out->minimum_adjusted_skill_level = bitstream->read_integer("minimum-adjusted-skill-level", 6);
    logic_matchmaking_desirability_read_raw_data(bitstream, "average-mu", &session_properties_out->average_mu, 32);
    session_properties_out->average_experience_rank = bitstream->read_integer("average-experience-rank", 4);
    session_properties_out->party_needed_mask = bitstream->read_integer("party-needed-mask", 16);
    session_properties_out->party_can_join_mask = bitstream->read_integer("party-can-join-mask", 16);
    session_properties_out->good_host_count = bitstream->read_integer("good-host-count", 5);
    session_properties_out->most_restrictive_nat_type = bitstream->read_integer("most-restrictive-nat-type", 2);
    session_properties_out->gamer_zone = bitstream->read_integer("gamer-zone", 3);
    session_properties_out->gamer_region = bitstream->read_integer("gamer-region", 7);
    session_properties_out->language = bitstream->read_integer("language", 4);
    session_properties_out->nat_type = bitstream->read_integer("nat-type", 2);
    session_properties_out->composition_flags = (unsigned char)bitstream->read_integer("flags", 4);
    valid = valid && !bitstream->error_occurred();
    valid = valid && session_properties_out->player_count >= 1 && session_properties_out->player_count <= 16;
    valid = valid && session_properties_out->average_adjusted_skill_level >= 1 && session_properties_out->average_adjusted_skill_level <= 50;
    valid = valid && session_properties_out->maximum_skill_level >= 1 && session_properties_out->maximum_skill_level <= 50;
    valid = valid && session_properties_out->minimum_adjusted_skill_level >= 1 && session_properties_out->minimum_adjusted_skill_level <= 50;
    valid = valid && session_properties_out->average_experience_rank >= 0 && session_properties_out->average_experience_rank < 14;
    valid = valid && session_properties_out->good_host_count >= 0 && session_properties_out->good_host_count < 16;
    valid = valid && session_properties_out->most_restrictive_nat_type >= 0 && session_properties_out->most_restrictive_nat_type < k_online_nat_type_count;
    valid = valid && session_properties_out->nat_type >= 0 && session_properties_out->nat_type < k_online_nat_type_count;
    valid = valid && session_properties_out->gamer_zone >= 0 && session_properties_out->gamer_zone < k_gamer_zone_count;
    valid = valid && session_properties_out->gamer_region >= 0 && session_properties_out->gamer_region < k_gamer_region_count;
    valid = valid && session_properties_out->language >= 0 && session_properties_out->language < k_language_count;
    return valid;
}

// 0x422f08
bool network_matchmaking_gather_party_properties_decode(c_bitstream *bitstream, s_matchmaking_gather_party_properties *gather_party_properties_out)
{
    bool success = true;
    success = success && network_matchmaking_search_party_preferences_decode(bitstream, &gather_party_properties_out->preferences);
    success = success && network_matchmaking_session_properties_decode(bitstream, &gather_party_properties_out->session_properties);
    gather_party_properties_out->gather_time_seconds = bitstream->read_integer("gather-seconds", 13);
    success = success && !bitstream->error_occurred();
    success = success && network_matchmaking_gather_party_properties_valid(gather_party_properties_out);
    return success;
}

static __forceinline bool logic_matchmaking_desirability_search_party_properties_valid(const s_matchmaking_search_party_properties *properties)
{
    bool valid = true;
    valid = valid && network_matchmaking_session_properties_valid(&properties->session_properties);
    valid = valid && network_matchmaking_session_preferences_valid(&properties->preferences);
    return valid;
}

// 0x422ff8
bool network_matchmaking_search_party_properties_decode(c_bitstream *bitstream, s_matchmaking_search_party_properties *search_party_properties_out)
{
    bool success = true;
    search_party_properties_out->searching_time_seconds = bitstream->read_integer("search-seconds", 10);
    search_party_properties_out->connection_latency_ms = bitstream->read_integer("search-latency", 13);
    success = success && network_matchmaking_search_party_preferences_decode(bitstream, &search_party_properties_out->preferences);
    success = success && network_matchmaking_session_properties_decode(bitstream, &search_party_properties_out->session_properties);
    success = success && logic_matchmaking_desirability_search_party_properties_valid(search_party_properties_out);
    return success;
}


#define ABS(x) ((x) >= 0 ? (x) : -(x))



extern "C" {
}

static __forceinline long logic_matchmaking_desirability_hopper_type(const c_hopper_configuration *hopper) { return hopper->m_universal.hopper_type; }

static __forceinline bool logic_matchmaking_desirability_hopper_is_team_based(const c_hopper_configuration *hopper)
{
    return hopper->m_universal.hopper_type == _hopper_type_unranked_teams || hopper->m_universal.hopper_type == _hopper_type_ranked_teams;
}

static __forceinline bool logic_matchmaking_desirability_hopper_is_ranked(const c_hopper_configuration *hopper)
{
    return hopper->m_universal.hopper_type == _hopper_type_ranked_ffa || hopper->m_universal.hopper_type == _hopper_type_ranked_teams;
}

static __forceinline bool logic_matchmaking_desirability_hopper_is_unranked(const c_hopper_configuration *hopper)
{
    bool result = false;
    switch (logic_matchmaking_desirability_hopper_type(hopper)) {
    case _hopper_type_ranked_ffa:
    case _hopper_type_ranked_teams:
        result = false;
        break;
    case _hopper_type_unranked_ffa:
    case _hopper_type_unranked_teams:
        result = true;
        break;
    }
    return result;
}

static __forceinline bool logic_matchmaking_desirability_hopper_big_squad_restrictions(const c_hopper_configuration *hopper)
{
    bool result = false;
    if (logic_matchmaking_desirability_hopper_type(hopper) == _hopper_type_ranked_teams)
        result = hopper->m_universal.team_configuration.configuration.ranked.enable_big_squad_mixed_skill_restrictions;
    return result;
}

static __forceinline long logic_matchmaking_desirability_hopper_maximum_team_imbalance(const c_hopper_configuration *hopper)
{
    long result = 0;
    switch (logic_matchmaking_desirability_hopper_type(hopper)) {
    case _hopper_type_unranked_teams:
        if (hopper->m_universal.team_configuration.configuration.unranked.allow_uneven_teams)
            result = 15;
        break;
    case _hopper_type_ranked_teams:
        result = hopper->m_universal.team_configuration.configuration.ranked.maximum_team_imbalance;
        break;
    }
    return result;
}

static __forceinline long logic_matchmaking_desirability_hopper_team_count(const c_hopper_configuration *hopper)
{
    long result = 0;
    switch (logic_matchmaking_desirability_hopper_type(hopper)) {
    case _hopper_type_unranked_ffa:
    case _hopper_type_ranked_ffa:
        result = hopper->m_universal.team_configuration.minimum_team_size;
        break;
    case _hopper_type_unranked_teams:
    case _hopper_type_ranked_teams:
        result = hopper->m_universal.team_configuration.team_count;
        break;
    }
    return result;
}

static __forceinline long logic_matchmaking_desirability_hopper_maximum_team_size(const c_hopper_configuration *hopper)
{
    long result = 1;
    long hopper_type = logic_matchmaking_desirability_hopper_type(hopper);
    if (hopper_type == _hopper_type_unranked_teams || hopper_type == _hopper_type_ranked_teams)
        result = hopper->m_universal.team_configuration.maximum_team_size;
    return result;
}



static __forceinline long logic_matchmaking_desirability_maximum_compatible_nat_type(long nat_type)
{
    switch (nat_type) {
    case _online_nat_type_open:
        return _online_nat_type_strict;
    case _online_nat_type_moderate:
        return _online_nat_type_moderate;
    case _online_nat_type_unknown:
    case _online_nat_type_strict:
        return _online_nat_type_open;
    default:
        return _online_nat_type_open;
    }
}


// @address 0x439d00 ?network_matchmaking_compute_session_desirability@@YA?AW4e_matchmaking_desirability_result@@PBUs_matchmaking_gather_party_properties@@PBUs_matchmaking_search_party_properties@@PAJ@Z
e_matchmaking_desirability_result network_matchmaking_compute_session_desirability(
    const s_matchmaking_gather_party_properties *gather_party_properties,
    const s_matchmaking_search_party_properties *search_party_properties, long *desirability_out)
{
    e_matchmaking_desirability_result result = _matchmaking_desirability_desirable;
    long score = 0;
    long search_count = search_party_properties->session_properties.player_count;
    const c_hopper_configuration *hopper;
    long total_count;
    if (!(gather_party_properties->session_properties.party_can_join_mask & (1 << (search_count - 1))))
        result = _matchmaking_desirability_temporarily_undesirable;

    if (result == _matchmaking_desirability_desirable) {
        if (gather_party_properties->preferences.preference == _matchmaking_search_preference_skill &&
            (search_party_properties->session_properties.minimum_adjusted_skill_level < gather_party_properties->preferences.minimum_skill_level ||
             search_party_properties->session_properties.maximum_skill_level > gather_party_properties->preferences.maximum_skill_level))
            result = _matchmaking_desirability_undesirable;
        if (search_party_properties->preferences.preference == _matchmaking_search_preference_skill &&
            (gather_party_properties->session_properties.minimum_adjusted_skill_level < search_party_properties->preferences.minimum_skill_level ||
             gather_party_properties->session_properties.maximum_skill_level > search_party_properties->preferences.maximum_skill_level))
            result = _matchmaking_desirability_undesirable;
        // TU2: unless the configuration says either party's latency preference counts (the TU0 rule), a searcher
        // that asked for low latency is turned away by a gatherer that did not, and only the gatherer's preference
        // applies the latency limit.
        bool latency_check;
        if (g_network_configuration.disable_prefer_good_connection_changes) {
            latency_check = gather_party_properties->preferences.preference == _matchmaking_search_preference_good_connection || search_party_properties->preferences.preference == _matchmaking_search_preference_good_connection;
        } else {
            if (search_party_properties->preferences.preference == _matchmaking_search_preference_good_connection && gather_party_properties->preferences.preference != _matchmaking_search_preference_good_connection)
                result = _matchmaking_desirability_undesirable;
            latency_check = gather_party_properties->preferences.preference == _matchmaking_search_preference_good_connection;
        }
        if (latency_check && search_party_properties->connection_latency_ms > g_network_configuration.search_stage_strict_skill_connection_threshold_ms)
            result = _matchmaking_desirability_undesirable;
        if ((gather_party_properties->preferences.preference == _matchmaking_search_preference_language || search_party_properties->preferences.preference == _matchmaking_search_preference_language) &&
            gather_party_properties->session_properties.language != search_party_properties->session_properties.language)
            result = _matchmaking_desirability_undesirable;
    }
    if (result == _matchmaking_desirability_desirable) {
        hopper = multiplayer_game_hoppers_get_current_hopper_configuration();
        long minimum_count = hopper->get_minimum_player_count();
        long gather_count = gather_party_properties->session_properties.player_count;
        total_count = gather_count + search_count;
        long maximum_count = hopper->get_maximum_player_count();
        if (total_count > maximum_count)
            result = _matchmaking_desirability_temporarily_undesirable;
        else {
            score = g_network_configuration.matchmaking_desirability.add_to_match_desirability_bonus +
                g_network_configuration.matchmaking_desirability.combined_player_count_per_player_desirability_bonus * total_count;
            if (gather_count < minimum_count && total_count >= minimum_count)
                score += g_network_configuration.matchmaking_desirability.fill_out_match_desirability_bonus;
        }
    }
    if (result == _matchmaking_desirability_desirable) {
        long high = (gather_party_properties->session_properties.minimum_adjusted_skill_level > search_party_properties->session_properties.minimum_adjusted_skill_level ?
            search_party_properties->session_properties.minimum_adjusted_skill_level : gather_party_properties->session_properties.minimum_adjusted_skill_level);
        long low = (gather_party_properties->session_properties.maximum_skill_level > search_party_properties->session_properties.maximum_skill_level ?
            gather_party_properties->session_properties.maximum_skill_level : search_party_properties->session_properties.maximum_skill_level);
        long allowed_low = pin_value(low - multiplayer_game_hopper_compute_skill_match_delta(low),
            logic_matchmaking_desirability_skill_level_bounds[0], logic_matchmaking_desirability_skill_level_bounds[1]);
        long allowed_high = pin_value(high + multiplayer_game_hopper_compute_skill_match_delta(high),
            logic_matchmaking_desirability_skill_level_bounds[0], logic_matchmaking_desirability_skill_level_bounds[1]);
        if (high < allowed_low || low > allowed_high)
            result = _matchmaking_desirability_undesirable;
    }
    if (result == _matchmaking_desirability_desirable && logic_matchmaking_desirability_hopper_big_squad_restrictions(hopper) &&
        ((gather_party_properties->session_properties.composition_flags & (1 << _network_session_matchmaking_composition_enable_mixed_skill_restriction_bit)) != 0) != ((search_party_properties->session_properties.composition_flags & (1 << _network_session_matchmaking_composition_enable_mixed_skill_restriction_bit)) != 0))
        result = _matchmaking_desirability_temporarily_undesirable;
    if (result == _matchmaking_desirability_desirable && gather_party_properties->session_properties.nat_type >
        logic_matchmaking_desirability_maximum_compatible_nat_type(search_party_properties->session_properties.most_restrictive_nat_type))
        result = _matchmaking_desirability_undesirable;

    if (result == _matchmaking_desirability_desirable && logic_matchmaking_desirability_hopper_is_team_based(hopper)) {
        s_network_team_picker_player players[16];
        long count = 0;
        long highest_party = 0;
        memset(players, 0, sizeof(players));
        for (long i = 0; i < 16; ++i) {
            if (((gather_party_properties->session_properties.player_valid_flags[i >> 5] & (1 << (i & 31))) != 0)) {
                const s_matchmaking_session_player_properties *player = &gather_party_properties->session_properties.players[i];
                players[count].skill = 1;
                players[count].squad_index = player->party_index;
                players[count].peer_index = player->peer_index;
                highest_party = (highest_party > player->party_index ? highest_party : player->party_index);
                ++count;
            }
        }
        long party_base = highest_party + 1;
        for (long i = 0; i < 16; ++i) {
            if (((search_party_properties->session_properties.player_valid_flags[i >> 5] & (1 << (i & 31))) != 0)) {
                const s_matchmaking_session_player_properties *player = &search_party_properties->session_properties.players[i];
                players[count].skill = 1;
                players[count].squad_index = party_base + player->party_index;
                players[count].peer_index = player->peer_index;
                ++count;
            }
        }
        if (!network_team_picker_pick_teams(logic_matchmaking_desirability_hopper_team_count(hopper), 0,
            logic_matchmaking_desirability_hopper_maximum_team_size(hopper), logic_matchmaking_desirability_hopper_maximum_team_imbalance(hopper),
            !logic_matchmaking_desirability_hopper_is_unranked(hopper), false, false, false, total_count, players, NULL, NULL))
            result = _matchmaking_desirability_temporarily_undesirable;
    }
    if (result == _matchmaking_desirability_desirable) {
        if (gather_party_properties->session_properties.party_needed_mask & (1 << (search_party_properties->session_properties.player_count - 1)))
            score += g_network_configuration.matchmaking_desirability.needed_party_size_desirability_bonus;
        if (gather_party_properties->gather_time_seconds >= g_network_configuration.matchmaking_desirability.gather_time_bonus_threshold_seconds)
            score += g_network_configuration.matchmaking_desirability.gather_time_desirability_bonus;
        if (search_party_properties->searching_time_seconds >= g_network_configuration.matchmaking_desirability.search_time_bonus_threshold_seconds)
            score += g_network_configuration.matchmaking_desirability.search_time_desirability_bonus;
        long skill_difference = ABS(gather_party_properties->session_properties.average_adjusted_skill_level - search_party_properties->session_properties.average_adjusted_skill_level);
        if (skill_difference <= g_network_configuration.matchmaking_desirability.average_skill_range_for_desirability_bonus)
            score += (g_network_configuration.matchmaking_desirability.average_skill_range_for_desirability_bonus - skill_difference) *
                g_network_configuration.matchmaking_desirability.average_skill_desirability_bonus_factor;
#if !defined(_XBOX) || defined(__clang__)
        // Across the widened 1-50 range, keep preferring closer-skill lobbies monotonically without overriding
        // fullness or retail's strict +-2 skill bonus.
        if (skill_difference < 50)
            score += (50 - skill_difference) / 2;
#endif
        float experience_difference = fabsf(gather_party_properties->session_properties.average_mu - search_party_properties->session_properties.average_mu);
        if (!(experience_difference > g_network_configuration.matchmaking_desirability.average_mu_range_for_desirability_bonus))
            score += (g_network_configuration.matchmaking_desirability.average_mu_range_for_desirability_bonus - experience_difference) *
                g_network_configuration.matchmaking_desirability.average_mu_desirability_bonus_factor;
        long rank_difference = ABS(gather_party_properties->session_properties.average_experience_rank - search_party_properties->session_properties.average_experience_rank);
        if (rank_difference <= g_network_configuration.matchmaking_desirability.average_experience_rank_range_for_desirability_bonus)
            score += (g_network_configuration.matchmaking_desirability.average_experience_rank_range_for_desirability_bonus - rank_difference) *
                g_network_configuration.matchmaking_desirability.average_experience_rank_desirability_bonus_factor;
        if (gather_party_properties->session_properties.good_host_count + search_party_properties->session_properties.good_host_count == 1)
            score += g_network_configuration.matchmaking_desirability.good_host_desirability_bonus;
        if (gather_party_properties->session_properties.language == search_party_properties->session_properties.language)
            score += g_network_configuration.matchmaking_desirability.language_match_desirability_bonus;
        score += g_network_configuration.matchmaking_desirability.gamer_region_match_desirability_bonus;
        if (!logic_matchmaking_desirability_hopper_is_ranked(hopper) && gather_party_properties->session_properties.gamer_zone == search_party_properties->session_properties.gamer_zone)
            score += g_network_configuration.matchmaking_desirability.gamer_zone_match_desirability_bonus;
        if (!logic_matchmaking_desirability_hopper_is_ranked(hopper) &&
            ((gather_party_properties->session_properties.composition_flags & (1 << _network_session_matchmaking_composition_session_of_quitters_bit)) != 0) ==
                ((search_party_properties->session_properties.composition_flags & (1 << _network_session_matchmaking_composition_session_of_quitters_bit)) != 0))
            score += g_network_configuration.matchmaking_desirability.quitter_match_desirability_bonus;
        if (search_party_properties->connection_latency_ms <= g_network_configuration.matchmaking_desirability.maximum_ping_for_desirability_bonus)
            score += g_network_configuration.matchmaking_desirability.maximum_ping_for_desirability_bonus -
                search_party_properties->connection_latency_ms * g_network_configuration.matchmaking_desirability.desirability_bonus_per_ping_interval /
                    (float)g_network_configuration.matchmaking_desirability.ping_desirability_bonus_interval;
        *desirability_out = score;
    }
    return result;
}
