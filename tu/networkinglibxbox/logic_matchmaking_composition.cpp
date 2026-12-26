// networkinglibxbox/logic_matchmaking_composition.obj: from the records 0x43ce98 0x43ceb8 0x43d108 0x43d2a0 0x43d4e0 0x43e110 0x43e240 0x43e648 0x43ec80 0x57ae80
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x453c78 ?get_big_squad_size_threshold@c_hopper_configuration@@QBAJXZ
#include <string.h>
#include "game/multiplayer_game_hopper.h"
#include "networking/logic/logic_matchmaking_composition_types.h"
#include "networking/network_team_picker.h"
#include "networking/session/network_session.h"
#include "networking/session/network_session_parameters.h"
#include "networking/logic/logic_matchmaking_composition.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include "game/multiplayer_game_hopper_globals.h"
#include "game/hopper_configuration.h"

#include "networking/logic/logic_matchmaking_composition_data_types.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/network_game_definitions.h"
#include "cseries/maximum.h"
#include "cseries/minimum.h"
struct s_logic_matchmaking_composition_skill_limits { long minimum, maximum; };

#include "networking/network_team_picker_player_types.h"
#include "cseries/cseries.h"
#include "networking/logic/logic_matchmaking_seeker.h"
#include "networking/online/online_service_record.h"
struct c_logic_matchmaking_composition_team_players {
    s_network_team_picker_player elements[16];
    __forceinline s_network_team_picker_player &operator[](long index) { return elements[index]; }
    __forceinline s_network_team_picker_player *begin() { return elements; }
};

// @address 0x453ee8 network_session_matchmaking_composition_build_player_party_indices
extern "C" long network_session_matchmaking_composition_build_player_party_indices(const c_network_session_membership *session_membership,
    const c_hopper_configuration *hopper_configuration, s_network_session_matchmaking_composition *composition_out)
{
 long result=_network_session_matchmaking_composition_build_result_success;
 unsigned __int64 party_ids[16];
 for (long i=0;i<16;i++) party_ids[i]=0;
 if (session_membership->session_type()==_network_session_type_squad) composition_out->party_count=1;
 for (long player_index=0;player_index<16;player_index++) {
  if (((composition_out->session_properties.player_valid_flags[player_index >> 5] & (1 << (player_index & 31))) != 0)) {
   s_matchmaking_session_player_properties *properties_player=&composition_out->session_properties.players[player_index];
   const s_network_session_player *player=session_membership->get_player(player_index);
   const s_network_session_peer *peer=session_membership->get_peer(player->peer_index);
   properties_player->party_index=-1;
   properties_player->peer_index=player->peer_index;
   if (session_membership->session_type()==_network_session_type_squad) properties_player->party_index=0;
   else {
    for (long party_index=0;party_index<composition_out->party_count;party_index++) {
     if (peer->party_nonce==party_ids[party_index]) { properties_player->party_index=party_index; break; }
    }
    if (properties_player->party_index==-1) {
     properties_player->party_index=composition_out->party_count;
     party_ids[composition_out->party_count]=peer->party_nonce;
     composition_out->party_count++;
    }
   }
   s_network_session_party_matchmaking_composition *party=&composition_out->parties[properties_player->party_index];
   party->player_count++;
  }
 }
 for (long party_index=0;party_index<composition_out->party_count;party_index++) {
  s_network_session_party_matchmaking_composition *party=&composition_out->parties[party_index];
  if (party->player_count<hopper_configuration->get_minimum_party_size() || party->player_count>hopper_configuration->get_maximum_party_size()) {
   result=_network_session_matchmaking_composition_build_result_invalid_party_composition;
   break;
  }
 }
 return result;
}
/* Counts the selected units whose state is 9 with either of the 0xc0 flags set, per
   unit and per team; returns 10 when any counted and the option byte is clear, else 18. */


// @address 0x454080 network_session_matchmaking_composition_build_guest_statistics
extern "C" long network_session_matchmaking_composition_build_guest_statistics(
    const c_network_session_membership *session_membership, const c_hopper_configuration *hopper_configuration, s_network_session_matchmaking_composition *composition_out)
{
    long result = _network_session_matchmaking_composition_build_result_success;
    for (long i = 0; i < 16; i++) {
        s_matchmaking_session_player_properties *player = &composition_out->session_properties.players[i];
        if ((1 << (i & 31)) & composition_out->session_properties.player_valid_flags[i >> 5]) {
            unsigned short state = (unsigned short)(session_membership->get_player(i)->player_data.client.xuid >> 48);
            bool counted = (state & 15) == 9 && (state & 0xc0) != 0;
            if (counted) {
                composition_out->guest_count++;
                composition_out->parties[player->party_index].guest_count++;
            }
        }
    }
    if (composition_out->guest_count > 0 && !hopper_configuration->m_universal.guests_allowed)
        result = _network_session_matchmaking_composition_build_result_invalid_guests_not_allowed;
    return result;
}

// @address 0x454ef0 ?network_session_matchmaking_composition_build_flags@@YA?AW4e_network_session_matchmaking_composition_build_result@@PBVc_network_session_membership@@PBVc_hopper_configuration@@PAUs_network_session_matchmaking_composition@@@Z
e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_flags(
    const c_network_session_membership *session_membership, const c_hopper_configuration *hopper_configuration,
    s_network_session_matchmaking_composition *composition_out)
{
    long player_index = 0;
    do {
        if (((composition_out->session_properties.player_valid_flags[player_index >> 5] & (1 << (player_index & 31))) != 0)) {
            const s_matchmaking_session_player_properties *properties_player = &composition_out->session_properties.players[player_index];
            const s_network_session_player_matchmaking_composition *player_composition = &composition_out->players[player_index];
            s_network_session_party_matchmaking_composition *party = &composition_out->parties[properties_player->party_index];
            if (player_composition->adjusted_skill_level != player_composition->skill_level) {
                composition_out->session_properties.composition_flags |= FLAG(_network_session_matchmaking_composition_mixed_skill_bit);
                party->flags |= FLAG(_network_session_matchmaking_composition_mixed_skill_bit);
            }
            if (party->player_count <= hopper_configuration->m_universal.quitter_filter_maximum_party_size) {
                const s_network_session_player *player = session_membership->get_player(player_index);
                long percentage = 0;
                if (player->player_data.client.hopper_statistics.games_played > 0)
                    percentage = (long)(100.0f -
                        (float)player->player_data.client.hopper_statistics.games_completed /
                            (float)player->player_data.client.hopper_statistics.games_played * 100.0f);
                if (percentage > hopper_configuration->m_universal.quitter_filter_percentage) {
                    composition_out->session_properties.composition_flags |= FLAG(_network_session_matchmaking_composition_session_of_quitters_bit);
                    party->flags |= FLAG(_network_session_matchmaking_composition_session_of_quitters_bit);
                }
            }
        }
        player_index++;
    } while (player_index < 16);
    return _network_session_matchmaking_composition_build_result_success;
}

// @address 0x455020 ?network_session_matchmaking_composition_session_state_ready@@YA_NPBVc_network_session_membership@@PBVc_hopper_configuration@@PAW4e_network_session_matchmaking_composition_build_result@@@Z
bool network_session_matchmaking_composition_session_state_ready(const c_network_session_membership *session_membership,
    const c_hopper_configuration *hopper_configuration, e_network_session_matchmaking_composition_build_result *failure_build_result_out)
{
    bool ready = true;
    bool local_player_unready = false;
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_none;
    long local_peer_index = session_membership->local_peer_index();
    for (long player_index = 0; player_index < 16; player_index++) {
        if (session_membership->is_player_valid(player_index)) {
            const s_network_session_player *player = session_membership->get_player(player_index);
            bool player_ready = true;
            if (!player->player_data.client.global_statistics.valid || !player->player_data.client.hopper_statistics.valid ||
                !player->player_data.host.global_stats_valid || !player->player_data.host.hopper_stats_valid)
                player_ready = false;
            if (!player_ready) {
                result = _network_session_matchmaking_composition_build_result_session_not_ready_no_stats;
                ready = false;
            }
            if (player->player_data.client.ban_flags & FLAG(_network_banhammer_banned_from_matchmaking_bit)) {
                result = _network_session_matchmaking_composition_build_result_session_not_ready_banned;
                ready = false;
            }
            if (player->peer_index == local_peer_index && player->controller_index != -1) {
                bool in_state = ((unsigned short)(player->player_data.client.xuid >> 48) & 15) == 9 &&
                    ((unsigned short)(player->player_data.client.xuid >> 48) & 0xc0) != 0;
                if (!in_state)
                    local_player_unready = true;
            }
        }
        if (!ready)
            break;
    }
    if (ready && !local_player_unready) {
        result = _network_session_matchmaking_composition_build_result_session_not_ready_no_controller;
        ready = false;
    }
    if (!ready)
        *failure_build_result_out = result;
    return ready;
}

extern "C" {
}
namespace {
static __forceinline bool player_in_matchmaking_state(const s_network_session_player *player)
{
    bool in_state = ((unsigned short)(player->player_data.client.xuid >> 48) & 15) == 9 &&
        ((unsigned short)(player->player_data.client.xuid >> 48) & 0xc0) != 0;
    return in_state;
}
}

// @address 0x455a60 network_session_matchmaking_composition_build_local_properties
extern "C" long network_session_matchmaking_composition_build_local_properties(
    const c_network_session_membership *session_membership, s_network_session_matchmaking_composition *composition_out)
{
    long result = _network_session_matchmaking_composition_build_result_success;
    bool found_local_player = false;
    long local_peer_index = session_membership->local_peer_index();
    const s_network_session_peer *local_peer = session_membership->get_peer(local_peer_index);
    composition_out->session_properties.language = local_peer->properties.language;
    composition_out->session_properties.nat_type = local_peer->properties.peer_nat_type;
    for (long player_index = (session_membership)->get_first_player(); player_index != -1;
        player_index = (session_membership)->get_next_player(player_index))
    {
        const s_network_session_player *player = session_membership->get_player(player_index);
        if (player->peer_index == local_peer_index && player->controller_index != -1)
        {
            bool in_state = player_in_matchmaking_state(player);
            if (!in_state)
            {
                found_local_player = true;
                composition_out->session_properties.gamer_region = player->player_data.client.gamer_region;
                composition_out->session_properties.gamer_zone = player->player_data.client.gamer_zone;
                break;
            }
        }
    }
    if (!found_local_player)
        result = _network_session_matchmaking_composition_build_result_invalid_no_signed_in_player;
    return result;
}


// @address 0x2b8258 multiplayer_game_hopper_game_set_load_status
extern "C" int multiplayer_game_hopper_game_set_load_status(void)
{
    int result;
    result = _network_file_load_none;
    if (multiplayer_game_hopper_globals.game_set_failed != 0) {
        result = _network_files_load_error;
    } else if (multiplayer_game_hopper_globals.game_set_valid != 0) {
        result = _network_files_load_complete;
    } else {
        if (multiplayer_game_hopper_globals.game_set_downloader.get_download_status() == _http_download_status_pending) {
            result = _network_file_load_in_progress;
        }
    }
    return result;
}

#define LOGIC_MATCHMAKING_COMPOSITION_MAXIMUM(a, b) ((a) > (b) ? (a) : (b))
#define LOGIC_MATCHMAKING_COMPOSITION_MINIMUM(a, b) ((a) < (b) ? (a) : (b))
#define LOGIC_MATCHMAKING_COMPOSITION_LOWER(a, b) ((a) > (b) ? (b) : (a))
#if !defined(_XBOX) || defined(__clang__)
extern "C" bool user_interface_matchmaking_get_cached_hopper_population(unsigned short hopper_id, long *out_population);
extern "C" bool port_is_virtual_bot_address(const void *secure_address);
#endif

static __forceinline long logic_matchmaking_composition_compute_skill_match_delta(long index)
{
    long skill_match_delta = 0;
    if (multiplayer_game_hoppers_get_current_hopper_configuration()) {
        const c_hopper_configuration *configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
        if (configuration->is_ranked()) {
            skill_match_delta = configuration->get_maximum_skill_level_match_delta(index);
#if !defined(_XBOX) || defined(__clang__)
            long hopper_pop = -1;
            bool have_pop = user_interface_matchmaking_get_cached_hopper_population(
                configuration->get_hopper_identifier(), &hopper_pop);
            if ((!have_pop || hopper_pop <= 100) && skill_match_delta < 50)
                skill_match_delta = 50;
#endif
        } else
            skill_match_delta = 50;
    }
    return skill_match_delta;
}
// @address 0x2590c k_matchmaking_skill_limits
// @rdata 0x8202590c..0x82025914
extern "C" {
const s_logic_matchmaking_composition_skill_limits k_matchmaking_skill_limits = { 1, 50 };
}
// @rdata-end
// match: 0x4542c0: without it 8 fadds emit fr0,fr0,fr13 instead of fr0,fr13,fr0
#pragma float_control(precise,on)
// @address 0x4542c0 ?network_session_matchmaking_composition_build_player_statistics@@YA?AW4e_network_session_matchmaking_composition_build_result@@PBVc_network_session_membership@@PBVc_hopper_configuration@@PAUs_network_session_matchmaking_composition@@@Z
e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_player_statistics(
    const c_network_session_membership *session_membership, const c_hopper_configuration *hopper_configuration,
    s_network_session_matchmaking_composition *composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;
    for (long player_index = 0; player_index < 16; player_index++) {
        if (((composition_out->session_properties.player_valid_flags[player_index >> 5] & (1 << (player_index & 31))) != 0)) {
            s_network_session_player_matchmaking_composition *player_composition = &composition_out->players[player_index];
            s_network_session_party_matchmaking_composition *party = &composition_out->parties[composition_out->session_properties.players[player_index].party_index];
            const s_network_session_player *player = session_membership->get_player(player_index);
            const s_player_configuration_from_host *skill_profile = &player->player_data.host;
            player_composition->skill_level = skill_profile->hopper_skill;
            player_composition->experience_rank = skill_profile->global_rank;
            player_composition->mu = player->player_data.client.hopper_statistics.mu;
            composition_out->session_properties.maximum_skill_level = LOGIC_MATCHMAKING_COMPOSITION_MAXIMUM(
                1, LOGIC_MATCHMAKING_COMPOSITION_MAXIMUM(composition_out->session_properties.maximum_skill_level, player_composition->skill_level));
            party->maximum_skill_level = LOGIC_MATCHMAKING_COMPOSITION_MAXIMUM(1, 
                LOGIC_MATCHMAKING_COMPOSITION_MAXIMUM(party->maximum_skill_level, player_composition->skill_level));
        }
    }
    composition_out->session_properties.minimum_adjusted_skill_level = 50;
    for (long party_index = 0; party_index < composition_out->party_count; party_index++) {
        s_network_session_party_matchmaking_composition *party = &composition_out->parties[party_index];
        long skill = party->maximum_skill_level;
        long skill_delta = logic_matchmaking_composition_compute_skill_match_delta(skill);
        // match: 0x4542c0: value range assumption guides branch lowering
        __assume(k_matchmaking_skill_limits.minimum == 1);
    // match: 0x4542c0: value range assumption guides branch lowering
    __assume(k_matchmaking_skill_limits.maximum == 50);
        long lower_skill = minimum(
            maximum(skill - skill_delta, k_matchmaking_skill_limits.minimum),
            k_matchmaking_skill_limits.maximum);
        party->minimum_adjusted_skill_level = 50;
        for (long player_index = 0; player_index < 16; player_index++) {
            if (((composition_out->session_properties.player_valid_flags[player_index >> 5] & (1 << (player_index & 31))) != 0)
                && composition_out->session_properties.players[player_index].party_index == party_index) {
                s_network_session_player_matchmaking_composition *player_composition = &composition_out->players[player_index];
                player_composition->adjusted_skill_level = LOGIC_MATCHMAKING_COMPOSITION_MAXIMUM(player_composition->skill_level, lower_skill);
                composition_out->session_properties.minimum_adjusted_skill_level = LOGIC_MATCHMAKING_COMPOSITION_LOWER(
                    composition_out->session_properties.minimum_adjusted_skill_level, player_composition->adjusted_skill_level);
                party->minimum_adjusted_skill_level = LOGIC_MATCHMAKING_COMPOSITION_LOWER(
                    party->minimum_adjusted_skill_level, player_composition->adjusted_skill_level);
            }
        }
    }
    for (long player_index = 0; player_index < 16; player_index++) {
        if (((composition_out->session_properties.player_valid_flags[player_index >> 5] & (1 << (player_index & 31))) != 0)) {
            const s_network_session_player_matchmaking_composition *player_composition = &composition_out->players[player_index];
            s_network_session_party_matchmaking_composition *party = &composition_out->parties[composition_out->session_properties.players[player_index].party_index];
            composition_out->session_properties.average_experience_rank += player_composition->experience_rank;
            float total_weight = composition_out->session_properties.average_mu;
            total_weight += player_composition->mu;
            composition_out->session_properties.average_mu = total_weight;
            composition_out->session_properties.average_adjusted_skill_level += player_composition->adjusted_skill_level;
            party->average_experience_rank += player_composition->experience_rank;
            party->average_mu += player_composition->mu;
            party->average_adjusted_skill_level += player_composition->adjusted_skill_level;
        }
    }
    composition_out->session_properties.average_experience_rank /= composition_out->session_properties.player_count;
    composition_out->session_properties.average_adjusted_skill_level /= composition_out->session_properties.player_count;
    composition_out->session_properties.average_mu /= (float)composition_out->session_properties.player_count;
    for (long party_index = 0; party_index < composition_out->party_count; party_index++) {
        s_network_session_party_matchmaking_composition *party = &composition_out->parties[party_index];
        party->average_adjusted_skill_level /= party->player_count;
        party->average_experience_rank /= party->player_count;
        party->average_mu /= (float)party->player_count;
    }
    long minimum_limit = LOGIC_MATCHMAKING_COMPOSITION_MINIMUM(
        LOGIC_MATCHMAKING_COMPOSITION_MAXIMUM(
            composition_out->session_properties.maximum_skill_level
                - logic_matchmaking_composition_compute_skill_match_delta(composition_out->session_properties.maximum_skill_level), 1),
        50);
    long maximum_limit = LOGIC_MATCHMAKING_COMPOSITION_MINIMUM(
        LOGIC_MATCHMAKING_COMPOSITION_MAXIMUM(
            composition_out->session_properties.minimum_adjusted_skill_level
                + logic_matchmaking_composition_compute_skill_match_delta(composition_out->session_properties.minimum_adjusted_skill_level), 1),
        50);
    if (composition_out->session_properties.minimum_adjusted_skill_level < minimum_limit || composition_out->session_properties.maximum_skill_level > maximum_limit)
        result = _network_session_matchmaking_composition_build_result_invalid_skill_range;
#if !defined(_XBOX) || defined(__clang__)
    // Virtual bots must never trigger _skill_spread_too_large and disband a high-skill player's ranked lobby
    // in assemble_match when bots' server skill levels are more than delta below the human(s).
    if (result == _network_session_matchmaking_composition_build_result_invalid_skill_range) {
        bool has_virtual_bot = false;
        long human_high = 0;
        long human_low = 51;
        for (long player_index = 0; player_index < 16; player_index++) {
            if ((composition_out->session_properties.player_valid_flags[player_index >> 5] & (1 << (player_index & 31))) == 0)
                continue;
            const s_network_session_player *player = session_membership->get_player(player_index);
            const s_network_session_peer *peer = session_membership->get_peer(player->peer_index);
            if (port_is_virtual_bot_address(&peer->secure_address)) {
                has_virtual_bot = true;
                continue;
            }
            long adjusted = composition_out->players[player_index].adjusted_skill_level;
            long raw = composition_out->players[player_index].skill_level;
            if (raw > human_high) human_high = raw;
            if (adjusted < human_low) human_low = adjusted;
        }
        if (has_virtual_bot) {
            if (human_high < 1 || human_low > 50) {
                result = _network_session_matchmaking_composition_build_result_success;
            } else {
                long h_min_limit = LOGIC_MATCHMAKING_COMPOSITION_MINIMUM(
                    LOGIC_MATCHMAKING_COMPOSITION_MAXIMUM(
                        human_high - logic_matchmaking_composition_compute_skill_match_delta(human_high), 1), 50);
                long h_max_limit = LOGIC_MATCHMAKING_COMPOSITION_MINIMUM(
                    LOGIC_MATCHMAKING_COMPOSITION_MAXIMUM(
                        human_low + logic_matchmaking_composition_compute_skill_match_delta(human_low), 1), 50);
                if (human_low >= h_min_limit && human_high <= h_max_limit)
                    result = _network_session_matchmaking_composition_build_result_success;
            }
        }
    }
#endif
    return result;
}

static __forceinline void logic_matchmaking_composition_initialize_team_player(
    s_network_team_picker_player *team_player, const s_matchmaking_session_player_properties *player)
{
    long squad_index = player->party_index;
    long peer_index = player->peer_index;
    team_player->skill = 1;
    team_player->peer_index = peer_index;
    team_player->squad_index = squad_index;
}
// match: 0x455428: these are c_hopper_configuration::get_maximum_team_imbalance, get_team_count and get_maximum_team_size
// (life_cycle_manager.cpp). Called by name, they share their setup and the argument
// moves before network_team_picker_can_add_whole_squad (image check, 2026-11-14).
static __forceinline long logic_matchmaking_composition_team_count(const c_hopper_configuration *hopper)
{
    long result = 0;
    switch (hopper->get_hopper_type()) {
    case _hopper_type_unranked_ffa: case _hopper_type_ranked_ffa: result = hopper->m_universal.team_configuration.minimum_team_size; break;
    case _hopper_type_unranked_teams: case _hopper_type_ranked_teams: result = hopper->m_universal.team_configuration.team_count; break;
    }
    return result;
}
static __forceinline long logic_matchmaking_composition_team_size(const c_hopper_configuration *hopper)
{
    long result = 1;
    switch (hopper->get_hopper_type()) {
    case _hopper_type_unranked_teams: result = hopper->m_universal.team_configuration.maximum_team_size; break;
    case _hopper_type_ranked_teams: result = hopper->m_universal.team_configuration.maximum_team_size; break;
    }
    return result;
}
static __forceinline long logic_matchmaking_composition_team_imbalance(const c_hopper_configuration *hopper)
{
    long result = 0;
    switch (hopper->get_hopper_type()) {
    case _hopper_type_unranked_teams: if (hopper->m_universal.team_configuration.configuration.unranked.allow_uneven_teams) result = 15; break;
    case _hopper_type_ranked_teams: result = hopper->m_universal.team_configuration.configuration.ranked.maximum_team_imbalance; break;
    }
    return result;
}
static __forceinline long logic_matchmaking_composition_big_squad_imbalance(const c_hopper_configuration *hopper)
{
    long result = 0;
    if (hopper->get_hopper_type() == _hopper_type_ranked_teams) result = hopper->m_universal.team_configuration.configuration.ranked.maximum_big_squad_imbalance;
    return result;
}
static __forceinline bool logic_matchmaking_composition_big_squad_mixed_skill(const c_hopper_configuration *hopper)
{
    bool result = false;
    if (hopper->get_hopper_type() == _hopper_type_ranked_teams) result = hopper->m_universal.team_configuration.configuration.ranked.enable_big_squad_mixed_skill_restrictions;
    return result;
}
static __forceinline bool logic_matchmaking_composition_has_teams(const c_hopper_configuration *hopper)
{
    return hopper->get_hopper_type() == _hopper_type_unranked_teams || hopper->get_hopper_type() == _hopper_type_ranked_teams;
}
static __forceinline bool logic_matchmaking_composition_ranked(const c_hopper_configuration *hopper)
{
    return hopper->get_hopper_type() == _hopper_type_ranked_ffa || hopper->get_hopper_type() == _hopper_type_ranked_teams;
}
static __forceinline bool logic_matchmaking_composition_teams_equal(const c_hopper_configuration *hopper)
{
    bool result = false;
    switch (hopper->get_hopper_type()) {
    case _hopper_type_ranked_ffa: case _hopper_type_ranked_teams: result = false; break;
    case _hopper_type_unranked_ffa: case _hopper_type_unranked_teams: result = true; break;
    }
    return result;
}
static __forceinline long logic_matchmaking_composition_multiply(long a, long b)
{
    return a * b;
}
static __forceinline long logic_matchmaking_composition_volatile_players(const c_hopper_configuration *hopper)
{
    return *(const long *)&hopper->m_universal.team_configuration.team_count;
}
static __forceinline const c_hopper_configuration *logic_matchmaking_composition_hopper_alias(const c_hopper_configuration *hopper)
{
    return hopper;
}
static __forceinline long logic_matchmaking_composition_maximum_players(const c_hopper_configuration *hopper)
{
    long result = 0;
    switch (hopper->get_hopper_type()) {
    case _hopper_type_unranked_ffa: case _hopper_type_ranked_ffa: result = hopper->m_universal.team_configuration.minimum_team_size; if (result >= 16) result = 16; break;
    case _hopper_type_unranked_teams:
    result = hopper->m_universal.team_configuration.team_count * hopper->m_universal.team_configuration.maximum_team_size;
    if (result >= 16)
        result = 16;
    break;
    case _hopper_type_ranked_teams:
    result = hopper->m_universal.team_configuration.team_count * hopper->m_universal.team_configuration.maximum_team_size;
    if (result >= 16)
        result = 16;
    break;
    }
    return result;
}
static __forceinline long logic_matchmaking_composition_big_squad_threshold(const c_hopper_configuration *hopper)
{
    long result = 16;
    if (hopper->get_hopper_type() == _hopper_type_ranked_teams) result = hopper->m_universal.team_configuration.configuration.ranked.big_squad_size_threshold;
    return result;
}
static __forceinline void logic_matchmaking_composition_add_party_size(c_flags_no_init<long, unsigned long, 32> *mask, long party_size)
{
    mask->set((party_size ? party_size : 0) - 1, true);
}
// @address 0x455428 ?network_session_matchmaking_composition_build_party_masks@@YA?AW4e_network_session_matchmaking_composition_build_result@@PBVc_network_session_membership@@PBVc_hopper_configuration@@PAUs_network_session_matchmaking_composition@@@Z
e_network_session_matchmaking_composition_build_result network_session_matchmaking_composition_build_party_masks(
    const c_network_session_membership *session_membership, const c_hopper_configuration *hopper_configuration,
    s_network_session_matchmaking_composition *composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;
    bool big_squads_only = false;
    if (hopper_configuration->get_hopper_type() == _hopper_type_ranked_teams && hopper_configuration->m_universal.team_configuration.configuration.ranked.big_squad_size_threshold != 16) {
        long maximum_big_squad_size = 0;
        long minimum_big_squad_size = 16;
        for (long party_index = 0; party_index < composition_out->party_count; party_index++) {
            const s_network_session_party_matchmaking_composition *party = &composition_out->parties[party_index];
            if (party->player_count >= hopper_configuration->get_big_squad_size_threshold()) {
                composition_out->big_party_count++;
                maximum_big_squad_size = maximum_big_squad_size > party->player_count ? maximum_big_squad_size : party->player_count;
                minimum_big_squad_size = minimum_big_squad_size <= party->player_count ? minimum_big_squad_size : party->player_count;
            }
        }
        composition_out->big_party_imbalance = maximum_big_squad_size - minimum_big_squad_size;
        if (composition_out->big_party_count > 0 && composition_out->big_party_count < logic_matchmaking_composition_team_count(hopper_configuration)) {
            long maximum_imbalance = logic_matchmaking_composition_big_squad_imbalance(hopper_configuration);
            if (logic_matchmaking_composition_big_squad_mixed_skill(hopper_configuration) && composition_out->session_properties.flags.test(_network_session_matchmaking_composition_mixed_skill_bit))
                composition_out->session_properties.flags.set(_network_session_matchmaking_composition_enable_mixed_skill_restriction_bit, true);
            for (long party_size = logic_matchmaking_composition_big_squad_threshold(hopper_configuration); party_size <= hopper_configuration->get_maximum_party_size(); party_size++) {
                if (maximum_big_squad_size - party_size <= maximum_imbalance && party_size - minimum_big_squad_size <= maximum_imbalance)
                    composition_out->session_properties.party_needed_flags.m_storage |= 1 << (party_size - 1);
            }
            big_squads_only = true;
            composition_out->session_properties.party_can_join_flags = composition_out->session_properties.party_needed_flags;
        }
        if (big_squads_only && composition_out->party_count != composition_out->big_party_count)
            result = _network_session_matchmaking_composition_build_result_invalid_big_party_needs_more_big_parties_before_rabble;
        else if (composition_out->big_party_count > logic_matchmaking_composition_team_count(hopper_configuration))
            result = _network_session_matchmaking_composition_build_result_invalid_big_party_count_exceeds_team_count;
        else if (composition_out->big_party_imbalance > logic_matchmaking_composition_big_squad_imbalance(hopper_configuration))
            result = _network_session_matchmaking_composition_build_result_invalid_big_party_imbalance_exceeded;
    }
    c_logic_matchmaking_composition_team_players players;
    memset(players.begin(), 0, sizeof(players));
    long team_player_count = 0;
    for (long player_index = 0; player_index < 16; player_index++) {
        if (((composition_out->session_properties.player_valid_flags[player_index >> 5] & (1 << (player_index & 31))) != 0)) {
            const s_matchmaking_session_player_properties *player = &composition_out->session_properties.players[player_index];
            long squad_index = player->party_index;
            long peer_index = player->peer_index;
            players[team_player_count].skill = 1;
            players[team_player_count].squad_index = squad_index;
            players[team_player_count].peer_index = peer_index;
            team_player_count++;
        }
    }
    if (logic_matchmaking_composition_has_teams(hopper_configuration)) {
        if (!network_team_picker_pick_teams(logic_matchmaking_composition_team_count(hopper_configuration), 0,
            logic_matchmaking_composition_team_size(hopper_configuration), logic_matchmaking_composition_team_imbalance(hopper_configuration),
            !logic_matchmaking_composition_teams_equal(hopper_configuration), false, false, false,
            composition_out->session_properties.player_count, players.begin(), &composition_out->team_imbalance, 0))
        {
            result = _network_session_matchmaking_composition_build_result_invalid_cannot_pick_teams;
        }
    } else composition_out->team_imbalance = 0;
    if (result == _network_session_matchmaking_composition_build_result_success && !big_squads_only) {
        long players_needed = composition_out->team_imbalance <= logic_matchmaking_composition_team_imbalance(hopper_configuration)
            ? 0
            : composition_out->team_imbalance - logic_matchmaking_composition_team_imbalance(hopper_configuration);
        long player_space_available = logic_matchmaking_composition_maximum_players(hopper_configuration) - composition_out->session_properties.player_count;
        if (players_needed > player_space_available) {
            result = _network_session_matchmaking_composition_build_result_invalid_cannot_even_out_teams;
        }
        else if (logic_matchmaking_composition_ranked(hopper_configuration)) {
            if (logic_matchmaking_composition_has_teams(hopper_configuration)) {
                long party_size = hopper_configuration->get_minimum_party_size();
                long maximum_party_size = hopper_configuration->get_maximum_party_size();
                if (hopper_configuration->get_hopper_type() == _hopper_type_ranked_teams
                    && hopper_configuration->m_universal.team_configuration.configuration.ranked.big_squad_size_threshold != 16)
                    maximum_party_size = hopper_configuration->m_universal.team_configuration.configuration.ranked.big_squad_size_threshold - 1;
                for (; party_size <= maximum_party_size; party_size++) {
                    if (party_size <= player_space_available) {
                        bool can_add = network_team_picker_can_add_whole_squad(party_size, hopper_configuration->get_team_count(), hopper_configuration->get_maximum_team_size(),
                            hopper_configuration->get_maximum_team_imbalance(), composition_out->session_properties.player_count, players.begin());
                        if (can_add) logic_matchmaking_composition_add_party_size(&composition_out->session_properties.party_can_join_flags, party_size);
                    }
                }
            } else if (player_space_available > 0) composition_out->session_properties.party_can_join_flags.set_unsafe(1);
        } else composition_out->session_properties.party_can_join_flags.set_unsafe((1 << player_space_available) - 1);
    }
    return result;
}
inline long c_hopper_configuration::get_big_squad_size_threshold() const
{
    long threshold = 16;
    if (get_hopper_type() == _hopper_type_ranked_teams)
        threshold = m_universal.team_configuration.configuration.ranked.big_squad_size_threshold;
    return threshold;
}




static __forceinline bool logic_matchmaking_composition_target_session_valid(
    const c_network_session *session, e_network_session_matchmaking_composition_build_result *result_out)
{
    bool valid = true;
    const c_hopper_configuration *hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_session_state_not_ready;
    if (valid)
    {
        valid = hopper_configuration != 0;
        if (!valid) result = _network_session_matchmaking_composition_build_result_session_no_hopper_configuration;
    }
    if (valid)
    {
        const s_network_session_matchmaking_hopper *hopper = session->get_session_parameters()->m_parameters.matchmaking_hopper.get();
        bool hopper_matches;
        if (hopper && hopper->hopper_identifier == hopper_configuration->get_hopper_identifier()) hopper_matches = true;
        else hopper_matches = false;
        valid = hopper_matches;
        if (!valid) result = _network_session_matchmaking_composition_build_result_session_hopper_mismatch;
    }
    if (valid)
    {
        long load_status = multiplayer_game_hopper_game_set_load_status();
        valid = load_status == _network_files_load_complete;
        if (!valid) result = _network_session_matchmaking_composition_build_result_session_no_game_set;
    }
    if (!valid) *result_out = result;
    return valid;
}

static __forceinline e_network_session_matchmaking_composition_build_result logic_matchmaking_composition_target_build_players(
    const c_network_session_membership *membership, const c_hopper_configuration *hopper_configuration,
    s_network_session_matchmaking_composition *composition)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_success;
    composition->session_properties.player_count = membership->get_player_count();
    composition->session_properties.player_valid_flags[0] = membership->get_player_valid_mask();
    if (composition->session_properties.player_count > hopper_configuration->get_maximum_player_count())
        result = _network_session_matchmaking_composition_build_result_invalid_player_count;
    if (result == _network_session_matchmaking_composition_build_result_success)
        result = (e_network_session_matchmaking_composition_build_result)network_session_matchmaking_composition_build_player_party_indices(
            membership, hopper_configuration, composition);
    if (result == _network_session_matchmaking_composition_build_result_success)
        result = (e_network_session_matchmaking_composition_build_result)network_session_matchmaking_composition_build_guest_statistics(
            membership, hopper_configuration, composition);
    if (result == _network_session_matchmaking_composition_build_result_success)
        result = network_session_matchmaking_composition_build_player_statistics(membership, hopper_configuration, composition);
    if (result == _network_session_matchmaking_composition_build_result_success)
        result = network_session_matchmaking_composition_build_flags(membership, hopper_configuration, composition);
    return result;
}

static __forceinline e_network_session_matchmaking_composition_build_result logic_matchmaking_composition_target_build_peers(
    const c_network_session_membership *membership, s_network_session_matchmaking_composition *composition)
{
    long maximum_nat_type = _online_nat_type_unknown;
    for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
        peer_index = (membership)->get_next_peer(peer_index))
    {
        const s_network_session_peer *peer = membership->get_peer(peer_index);
        maximum_nat_type = maximum_nat_type > peer->properties.peer_nat_type ? maximum_nat_type : peer->properties.peer_nat_type;
    }
    composition->session_properties.most_restrictive_nat_type = maximum_nat_type;
    matchmaking_calculate_best_possible_host(membership, 0, &composition->best_host_estimated_downstream_bandwidth_bps, &composition->best_host_estimated_upstream_bandwidth_bps, 0,
        &composition->session_properties.good_host_count);
    return _network_session_matchmaking_composition_build_result_success;
}

// @address 0x453c98 ?network_session_build_matchmaking_composition@@YA?AW4e_network_session_matchmaking_composition_build_result@@PBVc_network_session@@PAUs_network_session_matchmaking_composition@@@Z
e_network_session_matchmaking_composition_build_result network_session_build_matchmaking_composition(
    const c_network_session *session, s_network_session_matchmaking_composition *composition_out)
{
    e_network_session_matchmaking_composition_build_result result = _network_session_matchmaking_composition_build_result_none;
    const c_hopper_configuration *hopper_configuration = 0;
    memset(composition_out, 0, sizeof(s_network_session_matchmaking_composition));
    const c_network_session_membership *membership = session->get_session_membership();
    if (logic_matchmaking_composition_target_session_valid(session, &result))
    {
        hopper_configuration = multiplayer_game_hoppers_get_current_hopper_configuration();
        if (network_session_matchmaking_composition_session_state_ready(membership, multiplayer_game_hoppers_get_current_hopper_configuration(), &result))
            result = _network_session_matchmaking_composition_build_result_success;
    }
    if (result == _network_session_matchmaking_composition_build_result_success)
    {
        composition_out->session_properties.hopper_identifier = hopper_configuration->get_hopper_identifier();
        composition_out->session_properties.hopper_ranked = hopper_configuration->is_ranked();
        result = logic_matchmaking_composition_target_build_players(membership, hopper_configuration, composition_out);
        if (result == _network_session_matchmaking_composition_build_result_success)
        {
            result = network_session_matchmaking_composition_build_party_masks(membership, hopper_configuration, composition_out);
            if (result == _network_session_matchmaking_composition_build_result_success)
            {
                result = logic_matchmaking_composition_target_build_peers(membership, composition_out);
                if (result == _network_session_matchmaking_composition_build_result_success)
                {
                    result = (e_network_session_matchmaking_composition_build_result)network_session_matchmaking_composition_build_local_properties(
                        membership, composition_out);
                    if (result == _network_session_matchmaking_composition_build_result_success)
                        composition_out->session_properties.flags.set(_network_session_matchmaking_composition_valid_bit, true);
                }
            }
        }
    }
    return result;
}
