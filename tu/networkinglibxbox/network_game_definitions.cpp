#include "objects/object_change_color_types.h"
#include "game/player_color_wire.h"
#include "networking/logic/network_search_types.h"
// networkinglibxbox/network_game_definitions.obj: from the records 0x221648 0x247448 0x3c71b0 0x3c7550 0x3c7db0 0x3c82d0 0x3c83c0 0x3c8438 0x3c84d8 0x3c8568 0x3c8638 0x3c8850 0x3c8c80 0x3c8da8 0x3c9048 0x3c9170 0x3c9288 0x3c93f8 0x3c94d8
// @flags /TP /O2 /Oc
#include "cseries/cseries_unicode.h"
#include "text/unicode.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include "networking/network_game_definitions.h"
#include "simulation/simulation.h"
#include "game/players.h"
#include "networking/player_configuration_encoding_types.h"
#include "game/player_identifier_types.h"
#include "game/player_configuration.h"
#include "networking/session/network_session_membership.h"
#include "networking/network_configuration.h"
#include "networking/transport/transport_security.h"
#include <string.h>

struct s_network_squad_status_player_configuration
{
    s_player_configuration_from_client client_configuration;
    s_player_configuration_from_host host_configuration;
};

struct s_network_squad_status_data;
struct utf8;
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x3dfa18 network_session_qos_status_header_verify
// @address 0x3df790 player_appearance_encode
// units/bitstream/unit.h: c_bitstream as the release build declares it (bitstream.obj). Member names and access from
// the March 2007 dev map; the public read/write calls take a name that release does not use and forward to the
// internals, which stay out of line.
// Layout from the records: the position (stream and memory bit positions, the 64-bit window, the bits it holds, the
// next byte) at 0x18, saved by push_position into a four-deep stack at 0x38.

#include "memory/bitstream_wide_strings.h"




#include "networking/network_configuration_types.h"
#include "text/utf8_conversion.h"
#include "game/game_results_player_data.h"
#include "cseries/cseries.h"
#include "game/game_types.h"
#include "networking/logic/logic_matchmaking_seeker_search_types.h"
#include "networking/online/online_nat_types.h"
#include "networking/session/network_session_class.h"
#include "networking/session/network_session_types.h"
#include "interface/experience_grade_types.h"
#include "interface/experience_rank_types.h"
#include "networking/logic/life_cycle/life_cycle_manager.h"
#include "networking/transport/transport_platform_types.h"
// @address 0x45ef8 k_fake_host_name_digits
// @rdata 0x82045ef8..0x82045f3c
extern "C" {
const wchar_t k_fake_host_name_digits[] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '1', '2', '3', '4', '5',
    '6', '7', '8', '9', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '1', 0, 0
};
}
// @rdata-end



// the 64-bit window internals (no name in the March 2007 build)

struct s_network_squad_status_data;



bool c_bitstream::read_bit_internal()
{
    bool result;
    if (m_bitstream_data.accumulator_bit_count < sizeof(m_bitstream_data.accumulator) * 8) {
        result = (m_bitstream_data.accumulator & 0x8000000000000000ui64) != 0;
        m_bitstream_data.accumulator <<= 1;
        m_bitstream_data.accumulator_bit_count++;
        m_bitstream_data.current_stream_bit_position++;
    } else {
        unsigned __int64 value = 0;
        long size;
        unsigned __int64 old_window = m_bitstream_data.accumulator;
        if (m_bitstream_data.next_data + 8 <= m_data_max) {
            value = bitstream_load_word(m_bitstream_data.next_data);
            size = 64;
            m_bitstream_data.next_data += 8;
        } else if (m_bitstream_data.next_data < m_data_max) {
            size = 0;
            while (m_bitstream_data.next_data < m_data_max) {
                value = (value << 8) | *m_bitstream_data.next_data++;
                size += 8;
            }
            value <<= (unsigned long)(64 - size);
        }
        long remaining = m_bitstream_data.accumulator_bit_count - 63;
        m_bitstream_data.accumulator = value << remaining;
        m_bitstream_data.accumulator_bit_count = remaining;
        m_bitstream_data.current_memory_bit_position += size;
        m_bitstream_data.current_stream_bit_position++;
        result = ((value >> (unsigned long)(64 - remaining)) | (old_window >> 63)) != 0;
    }
    return result;
}


static __forceinline long network_game_definitions_read_signed_integer(c_bitstream *packet, const char *debug_string, long size_in_bits)
{
    long value = packet->read_integer(debug_string, size_in_bits);
    if (size_in_bits < 32 && (unsigned long)(value & (1 << (size_in_bits - 1))) != 0)
    {
        long sign_extension = (long)~((1i64 << size_in_bits) - 1);
        value |= sign_extension;
    }
    return value;
}

// @address 0x3de8f0 ?network_session_qos_status_decode_from_block@@YA_NJPBXPAUs_network_squad_status_data@@@Z
bool network_session_qos_status_decode_from_block(long block_size, void const * block_data, struct s_network_squad_status_data * status_data_out)
{
    bool success = false;
    if (block_size > 0 && block_data != 0)
    {
        c_bitstream packet;
        bitstream_initialize(&packet, (const unsigned char *)block_data, block_size);
        packet.reset(3);
        success = squad_status_decode(&packet, status_data_out);
        success = success && !packet.overflowed();
        success = success && !packet.error_occurred();
    }
    return success;
}

// @address 0x3de9e0 ?player_configuration_client_global_stats_encode@@YAXPAVc_bitstream@@PBUs_queried_player_global_statistics@@W4e_player_configuration_encoding_type@@@Z
void player_configuration_client_global_stats_encode(
    c_bitstream *packet, const s_queried_player_global_statistics *global_statistics, e_player_configuration_encoding_type encoding_type)
{
    packet->write_bool("global-stats-valid", global_statistics->valid);
    if (global_statistics->valid)
    {
        if (encoding_type == _player_configuration_encoding_type_full)
        {
            packet->write_integer("global-stats-experience-base", global_statistics->experience_base, 17);
            packet->write_signed_integer("global-stats-experience-penalty", global_statistics->experience_penalty, 18);
        }
        packet->write_integer("global-stats-highest-skill", global_statistics->highest_skill_attained, 6);
    }
}

// @address 0x3dea58 ?player_configuration_client_global_stats_decode@@YA_NPAVc_bitstream@@PAUs_queried_player_global_statistics@@W4e_player_configuration_encoding_type@@@Z
bool player_configuration_client_global_stats_decode(
    c_bitstream *packet, s_queried_player_global_statistics *global_statistics, e_player_configuration_encoding_type encoding_type)
{
    global_statistics->valid = packet->read_bool("global-stats-valid");
    if (global_statistics->valid)
    {
        if (encoding_type == _player_configuration_encoding_type_full)
        {
            global_statistics->experience_base = packet->read_integer("global-stats-experience-base", 17);
            global_statistics->experience_penalty = network_game_definitions_read_signed_integer(packet, "global-stats-experience-penalty", 18);
        }
        global_statistics->highest_skill_attained = packet->read_integer("global-stats-highest-skill", 6);
    }
    return true;
}

// @address 0x3deaf8 ?player_configuration_client_hopper_stats_encode@@YAXPAVc_bitstream@@PBUs_queried_player_hopper_statistics@@@Z
void player_configuration_client_hopper_stats_encode(c_bitstream *packet, const s_queried_player_hopper_statistics *statistics)
{
    packet->write_bool("hopper-stats-valid", statistics->valid);
    if (statistics->valid)
    {
        packet->write_integer("hopper-identifier", statistics->hopper_identifier, 16);
        unsigned long mu_bits;
        memcpy(&mu_bits, &statistics->mu, sizeof(mu_bits));
        packet->write_integer("hopper-mu", mu_bits, 32);
        unsigned long sigma_bits;
        memcpy(&sigma_bits, &statistics->sigma, sizeof(sigma_bits));
        packet->write_integer("hopper-sigma", sigma_bits, 32);
        packet->write_integer("hopper-old-skill", statistics->old_displayed_skill, 6);
        packet->write_integer("hopper-games-played", statistics->games_played, 17);
        packet->write_integer("hopper-games-completed", statistics->games_completed, 17);
        packet->write_integer("hopper-games-won", statistics->games_won, 17);
    }
}

// @address 0x3deb88 ?player_configuration_client_hopper_stats_decode@@YA_NPAVc_bitstream@@PAUs_queried_player_hopper_statistics@@@Z
bool player_configuration_client_hopper_stats_decode(c_bitstream *packet, s_queried_player_hopper_statistics *statistics)
{
    statistics->valid = packet->read_bool("hopper-stats-valid");
    if (statistics->valid)
    {
        statistics->hopper_identifier = (unsigned short)packet->read_integer("hopper-identifier", 16);
        unsigned long mu_bits = packet->read_integer("hopper-mu", 32);
        memcpy(&statistics->mu, &mu_bits, sizeof(statistics->mu));
        unsigned long sigma_bits = packet->read_integer("hopper-sigma", 32);
        memcpy(&statistics->sigma, &sigma_bits, sizeof(statistics->sigma));
        statistics->old_displayed_skill = packet->read_integer("hopper-old-skill", 6);
        statistics->games_played = packet->read_integer("hopper-games-played", 17);
        statistics->games_completed = packet->read_integer("hopper-games-completed", 17);
        statistics->games_won = packet->read_integer("hopper-games-won", 17);
    }
    return true;
}

// @address 0x3df2a0 ?player_configuration_host_encode@@YAXPAVc_bitstream@@PBUs_player_configuration_from_host@@W4e_player_configuration_encoding_type@@@Z
void player_configuration_host_encode(c_bitstream *packet, const s_player_configuration_from_host *player_configuration_from_host,
    e_player_configuration_encoding_type encoding_type)
{
    packet->write_string_alphanumeric("player-name", (const unsigned short *)player_configuration_from_host->name, 16);
    packet->write_bool("player-team-valid", player_configuration_from_host->team_index + 1 != 0);
    if (player_configuration_from_host->team_index != -1)
    {
        packet->write_integer("player-team", player_configuration_from_host->team_index, 5);
    }
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        packet->write_bool("player-assigned-team-valid", player_configuration_from_host->assigned_team_index + 1 != 0);
        if (player_configuration_from_host->assigned_team_index != -1)
        {
            packet->write_integer("player-assigned-team", player_configuration_from_host->assigned_team_index, 5);
        }
    }
    packet->write_bool("stats-global-valid", player_configuration_from_host->global_stats_valid);
    if (player_configuration_from_host->global_stats_valid)
    {
        packet->write_signed_integer("stats-global-experience", player_configuration_from_host->global_experience, 18);
        packet->write_integer("stats-global-rank", player_configuration_from_host->global_rank, 4);
        packet->write_integer("stats-global-grade", player_configuration_from_host->global_grade, 2);
    }
    packet->write_bool("stats-hopper-valid", player_configuration_from_host->hopper_stats_valid);
    if (player_configuration_from_host->hopper_stats_valid)
    {
        packet->write_integer("stats-hopper-skill-display", player_configuration_from_host->hopper_skill_display, 6);
        if (encoding_type == _player_configuration_encoding_type_full)
        {
            packet->write_integer("stats-hopper-skill", player_configuration_from_host->hopper_skill, 6);
            packet->write_integer("stats-hopper-weight", player_configuration_from_host->hopper_skill_update_weight, 7);
        }
    }
}

// @address 0x3df3c8 ?player_configuration_host_decode@@YA_NPAVc_bitstream@@PAUs_player_configuration_from_host@@W4e_player_configuration_encoding_type@@@Z
bool player_configuration_host_decode(c_bitstream *packet, s_player_configuration_from_host *player_from_host, e_player_configuration_encoding_type encoding_type)
{
    bool success = true;
    packet->read_string_alphanumeric("player-name", (unsigned short *)player_from_host->name, 16);
    if (packet->read_bool("player-team-valid"))
    {
        player_from_host->team_index = packet->read_integer("player-team", 5);
    }
    else
    {
        player_from_host->team_index = -1;
    }
    if (encoding_type == _player_configuration_encoding_type_full && packet->read_bool("player-assigned-team-valid"))
    {
        player_from_host->assigned_team_index = packet->read_integer("player-assigned-team", 5);
    }
    else
    {
        player_from_host->assigned_team_index = -1;
    }
    player_from_host->global_stats_valid = packet->read_bool("stats-global-valid");
    if (player_from_host->global_stats_valid)
    {
        player_from_host->global_experience = network_game_definitions_read_signed_integer(packet, "stats-global-experience", 18);
        player_from_host->global_rank = packet->read_integer("stats-global-rank", 4);
        player_from_host->global_grade = packet->read_integer("stats-global-grade", 2);
    }
    player_from_host->hopper_stats_valid = packet->read_bool("stats-hopper-valid");
    if (player_from_host->hopper_stats_valid)
    {
        player_from_host->hopper_skill_display = packet->read_integer("stats-hopper-skill-display", 6);
        if (encoding_type == _player_configuration_encoding_type_full)
        {
            player_from_host->hopper_skill = packet->read_integer("stats-hopper-skill", 6);
            player_from_host->hopper_skill_update_weight = packet->read_integer("stats-hopper-weight", 7);
        }
    }

    success = success && (player_from_host->team_index == -1 || (player_from_host->team_index >= 0 && player_from_host->team_index < k_maximum_teams));
    success = success && (player_from_host->assigned_team_index == -1 || (player_from_host->assigned_team_index >= 0 && player_from_host->assigned_team_index < k_maximum_teams));
    if (player_from_host->global_stats_valid)
    {
        success = success && player_from_host->global_rank >= 0 && player_from_host->global_rank < k_experience_rank_count;
        success = success && player_from_host->global_grade >= 0 && player_from_host->global_grade < k_experience_grade_count;
    }
    if (player_from_host->hopper_stats_valid)
    {
        success = success && player_from_host->hopper_skill_display >= 1 && player_from_host->hopper_skill_display <= 50;
        if (encoding_type == _player_configuration_encoding_type_full)
        {
            success = success && player_from_host->hopper_skill >= 1 && player_from_host->hopper_skill <= 50;
            success = success && player_from_host->hopper_skill_update_weight >= 0 && player_from_host->hopper_skill_update_weight < 101;
        }
    }
    return success;
}


extern "C" {

}
// @address 0x3df668 matchmaking_calculate_best_possible_host
void matchmaking_calculate_best_possible_host(
    const c_network_session_membership *session_membership, long *out_peer_index, long *out_downstream_bandwidth_bps, long *out_upstream_bandwidth_bps, long *out_maximum_player_count, long *out_good_host_count)
{
 const c_network_session_membership *m = session_membership;
 long best_host=m->host_peer_index();
     long best_downstream_bandwidth_bps=m->get_host_peer()->properties.peer_estimated_downstream_bandwidth_bps;
     long best_upstream_bandwidth_bps=m->get_host_peer()->properties.peer_estimated_upstream_bandwidth_bps;
     long max=0;
     long good_count=0;
 for (long i = (session_membership)->get_first_peer(); i != -1;
     i = (session_membership)->get_next_peer(i))
 {
     const s_network_session_peer *p = m->get_peer(i);
     bool skip = g_network_configuration.perform_nat_check;
     if (skip && p->properties.peer_nat_type == _online_nat_type_strict)
         continue;
 if (p->properties.peer_estimated_downstream_bandwidth_bps >= g_network_configuration.minimum_host_downstream_bandwidth_bps &&
     p->properties.peer_estimated_upstream_bandwidth_bps >= g_network_configuration.minimum_host_upstream_bandwidth_bps
     && p->properties.peer_connectivity.peer_to_peer_connectivity_mask == m->get_peer_valid_mask())
 {
     if (p->properties.peer_estimated_downstream_bandwidth_bps >= g_network_configuration.good_host_downstream_bandwidth_bps &&
         p->properties.peer_estimated_upstream_bandwidth_bps >= g_network_configuration.good_host_upstream_bandwidth_bps)
         good_count++;
     if (p->properties.peer_estimated_upstream_bandwidth_bps >= best_upstream_bandwidth_bps + g_network_configuration.minimum_host_delegation_advantage_bps)
     {
         best_host = i;
         best_downstream_bandwidth_bps = p->properties.peer_estimated_downstream_bandwidth_bps;
         best_upstream_bandwidth_bps = p->properties.peer_estimated_upstream_bandwidth_bps;
     }
 }
 }
 for(long i=16;i>0;i--) {if(best_upstream_bandwidth_bps>=g_network_configuration.upstream_bandwidth_requirement_bps[i]) {max=i;break;}}
 max=max>g_network_configuration.minimum_player_restricted_count?max:g_network_configuration.minimum_player_restricted_count;
 if(out_downstream_bandwidth_bps) *out_downstream_bandwidth_bps=best_downstream_bandwidth_bps;if(out_upstream_bandwidth_bps) *out_upstream_bandwidth_bps=best_upstream_bandwidth_bps;if(out_good_host_count) *out_good_host_count=good_count;
}



void player_appearance_encode(c_bitstream *packet, const s_player_appearance *appearance, e_player_configuration_encoding_type encoding_type)
{
#if !defined(_XBOX) || defined(__clang__)
    s_player_appearance wire = *appearance;
    player_colors_to_wire(wire, encoding_type == _player_configuration_encoding_type_full);
    appearance = &wire;
#endif
    packet->write_bool("player-is-female", (appearance->flags & FLAG(_female_voice_bit)) != 0);
    packet->write_integer("primary-color", appearance->change_color_index[_object_change_color_primary] + 1, 6);
    packet->write_integer("secondary-color", appearance->change_color_index[_object_change_color_secondary] + 1, 6);
    packet->write_integer("tertiary-color", appearance->change_color_index[_object_change_color_tertiary] + 1, 6);
    packet->write_integer("player-model-choice", appearance->player_model_choice, 1);
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        const char *model_area_names[2][4] =
        {
            {"spartan-model-area0", "spartan-model-area1", "spartan-model-area2", "spartan-model-area3"},
            {"elite-model-area0", "elite-model-area1", "elite-model-area2", "elite-model-area3"}
        };
        for (long model_index = 0; model_index < 2; model_index++)
        {
            for (long area_index = 0; area_index < 4; area_index++)
            {
                packet->write_integer(model_area_names[model_index][area_index], appearance->model_permutations[model_index][area_index], 5);
            }
        }
    }
    packet->write_string_alphanumeric("service-tag", (const unsigned short *)appearance->service_tag, 4);
    packet->write_integer("foreground-emblem", appearance->emblem_info.foreground_emblem_index, 7);
    packet->write_integer("background-emblem", appearance->emblem_info.background_emblem_index, 7);
    packet->write_integer("emblem-flags", appearance->emblem_info.emblem_info_flags, 3);
    packet->write_integer("emblem-primary-color", appearance->emblem_info.primary_color_index, 6);
    packet->write_integer("emblem-secondary-color", appearance->emblem_info.secondary_color_index, 6);
    packet->write_integer("emblem-background-color", appearance->emblem_info.background_color_index, 6);
}

// @address 0x3df8a8 ?player_appearance_decode@@YA_NPAVc_bitstream@@PAUs_player_appearance@@W4e_player_configuration_encoding_type@@@Z
bool player_appearance_decode(c_bitstream *packet, s_player_appearance *appearance, e_player_configuration_encoding_type encoding_type)
{
    memset(appearance, 0, sizeof(*appearance));
    if (packet->read_bool("player-is-female"))
        appearance->flags |= FLAG(_female_voice_bit);
    else
        appearance->flags &= ~FLAG(_female_voice_bit);
    appearance->change_color_index[_object_change_color_primary] = (signed char)(packet->read_integer("primary-color", 6) - 1);
    appearance->change_color_index[_object_change_color_secondary] = (signed char)(packet->read_integer("secondary-color", 6) - 1);
    appearance->change_color_index[_object_change_color_tertiary] = (signed char)(packet->read_integer("tertiary-color", 6) - 1);
    appearance->player_model_choice = (signed char)packet->read_integer("player-model-choice", 1);
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        const char *model_area_names[2][4] =
        {
            {"spartan-model-area0", "spartan-model-area1", "spartan-model-area2", "spartan-model-area3"},
            {"elite-model-area0", "elite-model-area1", "elite-model-area2", "elite-model-area3"}
        };
        for (long model_index = 0; model_index < 2; model_index++)
        {
            for (long area_index = 0; area_index < 4; area_index++)
            {
                long permutation = packet->read_integer(model_area_names[model_index][area_index], 5);
                appearance->model_permutations[model_index][area_index] = (unsigned char)permutation;
            }
        }
    }
    packet->read_string_alphanumeric("service-tag", (unsigned short *)appearance->service_tag, 4);
    appearance->emblem_info.foreground_emblem_index = (unsigned char)packet->read_integer("foreground-emblem", 7);
    appearance->emblem_info.background_emblem_index = (unsigned char)packet->read_integer("background-emblem", 7);
    appearance->emblem_info.emblem_info_flags = (unsigned char)packet->read_integer("emblem-flags", 3);
    appearance->emblem_info.primary_color_index = (signed char)packet->read_integer("emblem-primary-color", 6);
    appearance->emblem_info.secondary_color_index = (signed char)packet->read_integer("emblem-secondary-color", 6);
    appearance->emblem_info.background_color_index = (signed char)packet->read_integer("emblem-background-color", 6);
#if !defined(_XBOX) || defined(__clang__)
    if (encoding_type == _player_configuration_encoding_type_full)
        player_colors_from_wire(*appearance);
#endif
    bool valid = player_appearance_valid(appearance);
    return valid;
}


bool network_session_qos_status_header_verify(const s_network_squad_status_data::s_header *header)
{
    bool valid = true;
    valid = valid && header != 0;
    valid = valid && (short)header->network_platform >= 0 && (short)header->network_platform < k_transport_platform_count;
    valid = valid && header->executable_type >= 0 && header->executable_type < k_network_executable_type_count;
    valid = valid && (header->executable_version == -1 || (header->executable_version > 0 && header->executable_version <= 65534));
    valid = valid && (header->compatible_version == -1 || (header->compatible_version > 0 && header->executable_version <= 65534));
    return valid;
}


// @address 0x3dfaf8 network_session_qos_status_header_decode
bool network_session_qos_status_header_decode(c_bitstream *packet, s_network_squad_status_data::s_header *header)
{
    header->network_protocol_version = (unsigned short)packet->read_integer("protocol", 8);
    header->network_platform = (unsigned short)packet->read_integer("platform", 2);
    header->executable_type = packet->read_integer("executable-type", 3);
    header->executable_version = packet->read_integer("executable-version", 16) - 1;
    header->compatible_version = packet->read_integer("compatible-version", 16) - 1;
    return !packet->error_occurred() && network_session_qos_status_header_verify(header);
}

struct s_matchmaking_gather_party_properties;






// @address 0x3dd7d0 squad_status_verify
extern "C" bool squad_status_verify(const s_network_squad_status_data *squad_status_data)

{
  int executable_version_value;
  unsigned int is_valid;
  
  is_valid = true;
  is_valid = (unsigned char)is_valid && squad_status_data != 0;
  is_valid = (unsigned char)is_valid && (short)squad_status_data->header.network_platform >= 0 && (short)squad_status_data->header.network_platform < k_transport_platform_count;
  is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->header.executable_type >= 0 && squad_status_data->header.executable_type < k_network_executable_type_count;
  if (((unsigned char)is_valid) &&
      ((executable_version_value = squad_status_data->header.executable_version, executable_version_value == -1
      || ((executable_version_value >= 0 && (executable_version_value < 0xffff))))))
     {
    is_valid = true;
  }
  else {
    is_valid = false;
  }
  if (((unsigned char)is_valid) &&
     ((squad_status_data->header.compatible_version == -1 ||
      ((squad_status_data->header.executable_version >= 0 && (squad_status_data->header.executable_version < 0xffff)))))) {
    is_valid = true;
  }
  else {
    is_valid = false;
  }
  is_valid = (unsigned char)is_valid;
  if (squad_status_data->session_mode == _network_session_qos_status_data_lobby_or_game) {
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.session_class >= 0 && squad_status_data->game_details.session_class < k_network_session_class_count;
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.session_type >= 0 && squad_status_data->game_details.session_type < k_network_session_type_count;
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.session_privacy_mode >= 0 && squad_status_data->game_details.session_privacy_mode < k_network_game_privacy_count;
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.life_cycle_state >= 0 && squad_status_data->game_details.life_cycle_state < k_life_cycle_state_count;
    is_valid = (unsigned char)(unsigned char)is_valid && ((short)squad_status_data->game_details.open_public_slot_count) >= 0
        && ((short)squad_status_data->game_details.open_public_slot_count) < 17;
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.open_private_slot_count >= 0 && squad_status_data->game_details.open_private_slot_count < 17;
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.current_public_players >= 0 && squad_status_data->game_details.current_public_players < 17;
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.current_private_players >= 0 && squad_status_data->game_details.current_private_players < 17;
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.network_game_type >= 0 && squad_status_data->game_details.network_game_type < k_network_game_type_count;
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.game_timer_type >= 0 && squad_status_data->game_details.game_timer_type < k_game_engine_timer_count;
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.game_timer_seconds >= 0;
    is_valid = (unsigned char)(unsigned char)is_valid && squad_status_data->game_details.player_count >= 0 && squad_status_data->game_details.player_count < 17;
    is_valid = (unsigned char)(unsigned char)is_valid && (squad_status_data->game_details.valid_team_mask & 0xffffff00) == 0;
    return (unsigned char)is_valid &&
        (squad_status_data->game_details.campaign_difficulty_level == -1
            || (squad_status_data->game_details.campaign_difficulty_level >= 0 && squad_status_data->game_details.campaign_difficulty_level < k_campaign_difficulty_levels_count));
  }
  else if (squad_status_data->session_mode == _network_session_qos_status_data_matchmaking) {
    return (unsigned char)is_valid &&
        (network_matchmaking_gather_party_properties_valid(&squad_status_data->matchmaking.gather_party_properties) !=
            0);
  }
  return false;
}





// @address 0x3dee70 ?player_configuration_client_decode@@YA_NPAVc_bitstream@@PAUs_player_configuration_from_client@@W4e_player_configuration_encoding_type@@@Z
bool player_configuration_client_decode(
    c_bitstream *packet, s_player_configuration_from_client *player_from_client, e_player_configuration_encoding_type encoding_type)
{
    bool success = true;
    if (encoding_type == _player_configuration_encoding_type_full)
        packet->read_string_alphanumeric("player-name", (unsigned short *)player_from_client->name, 16);
    bool appearance_valid = player_appearance_decode(packet, &player_from_client->appearance, encoding_type);
    packet->read_raw_data("player-xuid", &player_from_client->xuid, 64);
    player_from_client->is_silver_or_gold_live = packet->read_bool("is-silver-or-gold-live");
    player_from_client->is_online_enabled = packet->read_bool("is-online-enabled");
    player_from_client->is_controller_attached = packet->read_bool("is-controller-attached");
    if (packet->read_bool("player-last-team-valid"))
        player_from_client->user_selected_team_index = (signed char)packet->read_integer("player-last-team", 5);
    else
        player_from_client->user_selected_team_index = -1;
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        player_from_client->desires_veto = packet->read_bool("desires-veto");
        player_from_client->desires_rematch = packet->read_bool("desires-rematch");
        player_from_client->hopper_access_flags = (unsigned char)packet->read_integer("hopper-access-flags", 8);
        player_from_client->is_free_live_gold_account = packet->read_bool("is-free-live-gold-account");
        player_from_client->is_user_created_content_allowed = packet->read_bool("is-user-created-content-allowed");
        player_from_client->is_friend_created_content_allowed = packet->read_bool("is-friend-created-content-allowed");
        player_from_client->is_griefer = packet->read_bool("player-is-griefer") != 0;
        player_from_client->bungienet_user = packet->read_integer("bungienet-user-role", 32);
        player_from_client->cheat_flags = packet->read_integer("cheat-flags", 1);
        player_from_client->ban_flags = packet->read_integer("ban-flags", 10);
        player_from_client->gamer_region = packet->read_integer("gamer-region", 7);
        player_from_client->gamer_zone = packet->read_integer("gamer-zone", 3);
        player_from_client->repeated_play_coefficient = packet->read_integer("repeated_play_coefficient", 7) - 1;
        player_from_client->experience_growth_banned = packet->read_bool("experience_growth_banned");
    }
    player_from_client->campaign_difficulty_completed = (signed char)packet->read_integer("campaign-completion", 4);
    success = success && player_configuration_client_global_stats_decode(packet, &player_from_client->global_statistics, encoding_type);
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        player_from_client->displayed_statistics.valid = packet->read_bool("displayed-stats-valid");
        if (player_from_client->displayed_statistics.valid)
        {
            player_from_client->displayed_statistics.matchmade_ranked_games_completed = packet->read_integer("displayed-stats-ranked-completed", 17);
            player_from_client->displayed_statistics.matchmade_unranked_games_completed = packet->read_integer("displayed-stats-unranked-completed", 17);
            player_from_client->displayed_statistics.custom_games_completed = packet->read_integer("displayed-stats-custom-completed", 17);
            player_from_client->displayed_statistics.matchmade_ranked_games_won = packet->read_integer("displayed-stats-ranked-won", 17);
            player_from_client->displayed_statistics.hopper_experience_base = packet->read_integer("hopper-experience-base", 17);
            player_from_client->displayed_statistics.hopper_experience_penalty = packet->read_integer("hopper-experience-penalty", 17);
            player_from_client->displayed_statistics.matchmade_ranked_games_played = packet->read_integer("displayed-stats-ranked-played", 17);
            player_from_client->displayed_statistics.matchmade_unranked_games_played = packet->read_integer("displayed-stats-unranked-played", 17);
            player_from_client->displayed_statistics.first_game_played_date = packet->read_integer("displayed-stats-first-played", 32);
            player_from_client->displayed_statistics.last_game_played_date = packet->read_integer("displayed-stats-last-played", 32);
        }
    }
    success = success &&
        (encoding_type == _player_configuration_encoding_type_full
                ? player_configuration_client_hopper_stats_decode(packet, &player_from_client->hopper_statistics)
                : true);
    success = success && wcslen(player_from_client->name) < 16;
    success = success && appearance_valid;
    success = success && (player_from_client->user_selected_team_index == -1 || (player_from_client->user_selected_team_index >= 0 && player_from_client->user_selected_team_index < k_maximum_teams));
    success = success && player_from_client->campaign_difficulty_completed >= 0 && player_from_client->campaign_difficulty_completed < k_campaign_progress_complete_count;
    if (encoding_type == _player_configuration_encoding_type_full)
        success = success &&
            (player_from_client->repeated_play_coefficient == -1 ||
                (player_from_client->repeated_play_coefficient >= 0 && player_from_client->repeated_play_coefficient <= 100));
    if (player_from_client->global_statistics.valid)
        success = success && player_from_client->global_statistics.highest_skill_attained >= 1 && player_from_client->global_statistics.highest_skill_attained <= 50;
    return success;
}

// @address 0x258088 game_results_decode_player_data

void game_results_decode_player_data(c_bitstream *bitstream, s_game_results_player_data *player_data)
{
    player_data->exists = bitstream->read_bool("player-exists");
    player_data->machine_index = (signed char)(bitstream->read_integer("player-machine-index", 5) - 1);
    bitstream->read_raw_data("player-identifier", player_data->identifier, 64);
    player_configuration_client_decode(bitstream, &player_data->configuration.client, _player_configuration_encoding_type_full);
    player_configuration_host_decode(bitstream, &player_data->configuration.host, _player_configuration_encoding_type_full);
    player_data->standing = (signed char)(bitstream->read_integer("player-standing", 5) - 1);
    unsigned char *buffer = (unsigned char *)&player_data->score;
    unsigned __int64 value = bitstream_read_accumulator_from_memory(bitstream, 16) << 48;
    unsigned long bytes = 2;
    do {
        *buffer++ = (unsigned char)(value >> 56);
        value <<= 8;
        --bytes;
    } while (bytes != 0);
}

// the March 2007 debug name is player_configuration_client_encode


// @address 0x3dec58 player_configuration_client_encode
void player_configuration_client_encode(c_bitstream *packet,
    const s_network_game_definitions_client_configuration *player_from_client,
    e_player_configuration_encoding_type encoding_type)
{
    const s_player_configuration_from_client *player_configuration_from_client =
        (const s_player_configuration_from_client *)player_from_client;
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        packet->write_string_alphanumeric("player-name", (const unsigned short *)player_configuration_from_client->name, 16);
    }
    player_appearance_encode(packet, &player_configuration_from_client->appearance, encoding_type);
    packet->write_raw_data("player-xuid", &player_configuration_from_client->xuid, 64);
    packet->write_bool("is-silver-or-gold-live", player_configuration_from_client->is_silver_or_gold_live);
    packet->write_bool("is-online-enabled", player_configuration_from_client->is_online_enabled);
    packet->write_bool("is-controller-attached", player_configuration_from_client->is_controller_attached);
    packet->write_bool("player-last-team-valid", player_configuration_from_client->user_selected_team_index + 1 != 0);
    if (player_configuration_from_client->user_selected_team_index != -1)
    {
        packet->write_integer("player-last-team", player_configuration_from_client->user_selected_team_index, 5);
    }
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        packet->write_bool("desires-veto", player_configuration_from_client->desires_veto);
        packet->write_bool("desires-rematch", player_configuration_from_client->desires_rematch);
        packet->write_integer("hopper-access-flags", player_configuration_from_client->hopper_access_flags, 8);
        packet->write_bool("is-free-live-gold-account", player_configuration_from_client->is_free_live_gold_account);
        packet->write_bool("is-user-created-content-allowed", player_configuration_from_client->is_user_created_content_allowed);
        packet->write_bool("is-friend-created-content-allowed", player_configuration_from_client->is_friend_created_content_allowed);
        packet->write_bool("player-is-griefer", (signed char)player_configuration_from_client->is_griefer > 0);
        packet->write_integer("bungienet-user-role", player_configuration_from_client->bungienet_user, 32);
        packet->write_integer("cheat-flags", player_configuration_from_client->cheat_flags, 1);
        packet->write_integer("ban-flags", player_configuration_from_client->ban_flags, 10);
        packet->write_integer("gamer-region", player_configuration_from_client->gamer_region, 7);
        packet->write_integer("gamer-zone", player_configuration_from_client->gamer_zone, 3);
        packet->write_integer("repeated_play_coefficient", player_configuration_from_client->repeated_play_coefficient + 1, 7);
        packet->write_bool("experience_growth_banned", player_configuration_from_client->experience_growth_banned);
    }
    packet->write_integer("campaign-completion", player_configuration_from_client->campaign_difficulty_completed, 4);
    player_configuration_client_global_stats_encode(packet, &player_configuration_from_client->global_statistics, encoding_type);
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        packet->write_bool("displayed-stats-valid", player_configuration_from_client->displayed_statistics.valid);
        if (player_configuration_from_client->displayed_statistics.valid)
        {
            packet->write_integer("displayed-stats-ranked-completed", player_configuration_from_client->displayed_statistics.matchmade_ranked_games_completed, 17);
            packet->write_integer("displayed-stats-unranked-completed", player_configuration_from_client->displayed_statistics.matchmade_unranked_games_completed, 17);
            packet->write_integer("displayed-stats-custom-completed", player_configuration_from_client->displayed_statistics.custom_games_completed, 17);
            packet->write_integer("displayed-stats-ranked-won", player_configuration_from_client->displayed_statistics.matchmade_ranked_games_won, 17);
            packet->write_integer("hopper-experience-base", player_configuration_from_client->displayed_statistics.hopper_experience_base, 17);
            packet->write_integer("hopper-experience-penalty", player_configuration_from_client->displayed_statistics.hopper_experience_penalty, 17);
            packet->write_integer("displayed-stats-ranked-played", player_configuration_from_client->displayed_statistics.matchmade_ranked_games_played, 17);
            packet->write_integer("displayed-stats-unranked-played", player_configuration_from_client->displayed_statistics.matchmade_unranked_games_played, 17);
            packet->write_integer("displayed-stats-first-played", player_configuration_from_client->displayed_statistics.first_game_played_date, 32);
            packet->write_integer("displayed-stats-last-played", player_configuration_from_client->displayed_statistics.last_game_played_date, 32);
        }
        player_configuration_client_hopper_stats_encode(packet, &player_configuration_from_client->hopper_statistics);
    }
}








static __forceinline void network_game_definitions_player_configuration_client_encode(c_bitstream *packet,
    const s_player_configuration_from_client *player_configuration_from_client,
    e_player_configuration_encoding_type encoding_type)
{
    const unsigned __int64 *const &xuid_ptr = &player_configuration_from_client->xuid;
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        packet->write_string_alphanumeric("player-name", (const unsigned short *)player_configuration_from_client->name, 16);
    }
    player_appearance_encode(packet, &player_configuration_from_client->appearance, encoding_type);
    packet->write_raw_data("player-xuid", xuid_ptr, 64);
    packet->write_bool("is-silver-or-gold-live", player_configuration_from_client->is_silver_or_gold_live);
    packet->write_bool("is-online-enabled", player_configuration_from_client->is_online_enabled);
    packet->write_bool("is-controller-attached", player_configuration_from_client->is_controller_attached);
    packet->write_bool("player-last-team-valid", player_configuration_from_client->user_selected_team_index + 1 != 0);
    if (player_configuration_from_client->user_selected_team_index != -1)
    {
        packet->write_integer("player-last-team", player_configuration_from_client->user_selected_team_index, 5);
    }
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        packet->write_bool("desires-veto", player_configuration_from_client->desires_veto);
        packet->write_bool("desires-rematch", player_configuration_from_client->desires_rematch);
        packet->write_integer("hopper-access-flags", player_configuration_from_client->hopper_access_flags, 8);
        packet->write_bool("is-free-live-gold-account", player_configuration_from_client->is_free_live_gold_account);
        packet->write_bool("is-user-created-content-allowed", player_configuration_from_client->is_user_created_content_allowed);
        packet->write_bool("is-friend-created-content-allowed", player_configuration_from_client->is_friend_created_content_allowed);
        packet->write_bool("player-is-griefer", (signed char)player_configuration_from_client->is_griefer > 0);
        packet->write_integer("bungienet-user-role", player_configuration_from_client->bungienet_user, 32);
        packet->write_integer("cheat-flags", player_configuration_from_client->cheat_flags, 1);
        packet->write_integer("ban-flags", player_configuration_from_client->ban_flags, 10);
        packet->write_integer("gamer-region", player_configuration_from_client->gamer_region, 7);
        packet->write_integer("gamer-zone", player_configuration_from_client->gamer_zone, 3);
        packet->write_integer("repeated_play_coefficient", player_configuration_from_client->repeated_play_coefficient + 1, 7);
        packet->write_bool("experience_growth_banned", player_configuration_from_client->experience_growth_banned);
    }
    packet->write_integer("campaign-completion", player_configuration_from_client->campaign_difficulty_completed, 4);
    packet->write_bool("global-stats-valid", player_configuration_from_client->global_statistics.valid);
    if (player_configuration_from_client->global_statistics.valid)
    {
        if (encoding_type == _player_configuration_encoding_type_full)
        {
            packet->write_integer("global-stats-experience-base", player_configuration_from_client->global_statistics.experience_base, 17);
            packet->write_signed_integer("global-stats-experience-penalty", player_configuration_from_client->global_statistics.experience_penalty, 18);
        }
        packet->write_integer("global-stats-highest-skill", player_configuration_from_client->global_statistics.highest_skill_attained, 6);
    }
    if (encoding_type == _player_configuration_encoding_type_full)
    {
        packet->write_bool("displayed-stats-valid", player_configuration_from_client->displayed_statistics.valid);
        if (player_configuration_from_client->displayed_statistics.valid)
        {
            packet->write_integer("displayed-stats-ranked-completed", player_configuration_from_client->displayed_statistics.matchmade_ranked_games_completed, 17);
            packet->write_integer("displayed-stats-unranked-completed", player_configuration_from_client->displayed_statistics.matchmade_unranked_games_completed, 17);
            packet->write_integer("displayed-stats-custom-completed", player_configuration_from_client->displayed_statistics.custom_games_completed, 17);
            packet->write_integer("displayed-stats-ranked-won", player_configuration_from_client->displayed_statistics.matchmade_ranked_games_won, 17);
            packet->write_integer("hopper-experience-base", player_configuration_from_client->displayed_statistics.hopper_experience_base, 17);
            packet->write_integer("hopper-experience-penalty", player_configuration_from_client->displayed_statistics.hopper_experience_penalty, 17);
            packet->write_integer("displayed-stats-ranked-played", player_configuration_from_client->displayed_statistics.matchmade_ranked_games_played, 17);
            packet->write_integer("displayed-stats-unranked-played", player_configuration_from_client->displayed_statistics.matchmade_unranked_games_played, 17);
            packet->write_integer("displayed-stats-first-played", player_configuration_from_client->displayed_statistics.first_game_played_date, 32);
            packet->write_integer("displayed-stats-last-played", player_configuration_from_client->displayed_statistics.last_game_played_date, 32);
        }
        player_configuration_client_hopper_stats_encode(packet, &player_configuration_from_client->hopper_statistics);
    }
}

// @address 0x3ddb70 ?squad_status_encode@@YAXPAVc_bitstream@@PBUs_network_squad_status_data@@@Z
void squad_status_encode(c_bitstream *packet, const s_network_squad_status_data *status_data)
{
// match: 0x3ddb70: value range assumption guides branch lowering
__assume(packet != 0);
    packet->write_integer("protocol", status_data->header.network_protocol_version, 8);
    packet->write_integer("platform", status_data->header.network_platform, 2);
    packet->write_integer("executable-type", status_data->header.executable_type, 3);
    packet->write_integer("executable-version", status_data->header.executable_version + 1, 16);
    packet->write_integer("compatible-version", status_data->header.compatible_version + 1, 16);
    packet->write_integer("session-mode", status_data->session_mode, 2);
    if (status_data->session_mode == _network_session_qos_status_data_lobby_or_game)
    {
        packet->write_integer("session-class", status_data->game_details.session_class, 2);
        packet->write_integer("session-type", status_data->game_details.session_type, 2);
        packet->write_integer("privacy-mode", status_data->game_details.session_privacy_mode, 2);
        char session_name[32];
        wchar_string_to_utf8_string(status_data->game_details.session_name, session_name, 32, 0);
        packet->write_string("session-name", session_name, 32);
        packet->write_integer("life-cycle-state", status_data->game_details.life_cycle_state, 5);
        packet->write_raw_data("session-id", &status_data->game_details.session_id, 64);
        packet->write_raw_data("session-key", &status_data->game_details.session_key, 128);
        packet->write_raw_data("host-address", &status_data->game_details.secure_address, 288);
        packet->write_integer("public-slots", ((short)status_data->game_details.open_public_slot_count), 5);
        packet->write_integer("private-slots", status_data->game_details.open_private_slot_count, 5);
        packet->write_integer("public-players", status_data->game_details.current_public_players, 5);
        packet->write_integer("private-players", status_data->game_details.current_private_players, 5);
        packet->write_string("playlist-name", status_data->game_details.playlist_name, 16);
        packet->write_integer("game-mode", status_data->game_details.game_mode + 1, 3);
        packet->write_integer("game-state", ((short)status_data->game_details.game_state), 3);
        packet->write_integer("network-game-type", status_data->game_details.network_game_type, 2);
        packet->write_integer("connection-quality", status_data->game_details.connection_quality, 3);
        packet->write_integer("game-engine-type", status_data->game_details.game_engine_type, 4);
        packet->write_string_wchar("game-engine-variant-name", ((unsigned short *)status_data->game_details.game_engine_variant_name), 16);
        packet->write_integer("campaign-id", status_data->game_details.campaign_id, 32);
        packet->write_integer("campaign-difficulty-level", status_data->game_details.campaign_difficulty_level + 1, 3);
        packet->write_integer("map-id", status_data->game_details.map_id, 32);
        packet->write_string_wchar("map-variant-name", ((unsigned short *)status_data->game_details.map_variant_name), 16);
        packet->write_string_wchar("saved-film-name", ((unsigned short *)status_data->game_details.saved_film_name), 16);
        packet->write_bool("game-has-teams", status_data->game_details.game_has_teams);
        packet->write_integer("game-team-count", status_data->game_details.game_team_count, 5);
        packet->write_integer("target-score", ((unsigned short)status_data->game_details.target_score), 16);
        packet->write_integer("current-score", ((unsigned short)status_data->game_details.current_score), 16);
        packet->write_integer("player-count", status_data->game_details.player_count, 5);
        long player_encoded_count = status_data->game_details.player_count;
        packet->write_integer("player-encoded-count", player_encoded_count, 5);
        for (long player_index = 0; player_index < player_encoded_count; player_index++)
        {
            if (player_index < status_data->game_details.player_count)
            {
                packet->write_raw_data("player-identifier", &status_data->game_details.players[player_index].identifier, 64);
                network_game_definitions_player_configuration_client_encode(packet,
                    &((s_network_squad_status_player_configuration &)status_data->game_details.players[player_index].configuration_data).client_configuration,
                    _player_configuration_encoding_type_for_squad_status);
                player_configuration_host_encode(
                    packet,
                    &((s_network_squad_status_player_configuration &)status_data->game_details.players[player_index].configuration_data).host_configuration,
                    _player_configuration_encoding_type_for_squad_status);
            }
            else
            {
                s_player_information *player = (s_player_information *)&status_data->game_details.players[player_index];
                if (player_index > 0)
                {
                    player->identifier = status_data->game_details.players[0].identifier;
                    ((s_network_squad_status_player_configuration &)player->configuration_data)
                        = ((s_network_squad_status_player_configuration &)status_data->game_details.players[0].configuration_data);
                }
                s_player_configuration_from_host *fake_host_configuration
                    = &((s_network_squad_status_player_configuration &)player->configuration_data).host_configuration;
                usnzprintf((wchar_t *)fake_host_configuration->name, 16, k_fake_host_name_digits);
                packet->write_raw_data("player-identifier", &player->identifier, 64);
                network_game_definitions_player_configuration_client_encode(
                    packet,
                    &((s_network_squad_status_player_configuration &)player->configuration_data).client_configuration,
                    _player_configuration_encoding_type_for_squad_status);
                player_configuration_host_encode(packet, fake_host_configuration, _player_configuration_encoding_type_for_squad_status);
            }
        }
        packet->write_integer("game-timer-type", status_data->game_details.game_timer_type, 2);
        packet->write_integer("game-timer-seconds", status_data->game_details.game_timer_seconds, 32);
        packet->write_integer("team-mask", status_data->game_details.valid_team_mask, 8);
        unsigned long team_encoded_mask = status_data->game_details.valid_team_mask;
        packet->write_integer("team-encoded-mask", team_encoded_mask, 8);
        for (long team_index = 0; team_index < 8; team_index++)
        {
            long team_bit = 1 << team_index;
            long score = 0;
            if ((status_data->game_details.valid_team_mask & team_bit) != 0)
            {
                score = status_data->game_details.team_scores[team_index];
            }
            if ((team_encoded_mask & team_bit) != 0)
            {
                packet->write_integer("score", score, 32);
            }
        }
    }
    else if (status_data->session_mode == _network_session_qos_status_data_matchmaking)
    {
        const s_matchmaking_gather_party_properties *gather_party = &status_data->matchmaking.gather_party_properties;
        packet->write_integer("skill-preference", gather_party->preferences.preference, 2);
        if (gather_party->preferences.preference == _matchmaking_search_preference_skill)
        {
            packet->write_integer("skill-minimum", gather_party->preferences.minimum_skill_level, 6);
            packet->write_integer("skill-maximum", gather_party->preferences.maximum_skill_level, 6);
        }
        network_matchmaking_session_properties_encode(packet, &gather_party->session_properties);
        packet->write_integer("gather-seconds", gather_party->gather_time_seconds, 13);
    }
}


static __forceinline unsigned long network_game_definitions_read_score(c_bitstream *packet, const char *name)
{
    unsigned long value = packet->read_integer(name, 16);
    if (value & 0x8000)
        value |= 0xffff0000;
    return value;
}

// @address 0x3de3d0 ?squad_status_decode@@YA_NPAVc_bitstream@@PAUs_network_squad_status_data@@@Z
bool squad_status_decode(c_bitstream *packet, s_network_squad_status_data *status_data)
// match: 0x3de3d0: value range assumption guides branch lowering
{ __assume(packet != 0);
    bool success = true;
    network_session_qos_status_header_decode(packet, &status_data->header);
    status_data->session_mode = packet->read_integer("session-mode", 2);
    if (status_data->session_mode == _network_session_qos_status_data_lobby_or_game)
    {
        char session_name[32] = {0};
        status_data->game_details.session_class = packet->read_integer("session-class", 2);
        status_data->game_details.session_type = packet->read_integer("session-type", 2);
        status_data->game_details.session_privacy_mode = packet->read_integer("privacy-mode", 2);
        packet->read_string("session-name", session_name, 32);
        ::utf8_string_to_wchar_string((utf8 const *)(const unsigned char *)session_name,
            (wchar_t *)(((unsigned short *)status_data->game_details.session_name)), 32, (long *)(0));
        status_data->game_details.life_cycle_state = (short)packet->read_integer("life-cycle-state", 5);
        packet->read_raw_data("session-id", &status_data->game_details.session_id, 64);
        packet->read_raw_data("session-key", &status_data->game_details.session_key, 128);
        packet->read_raw_data("host-address", &status_data->game_details.secure_address, 288);
        status_data->game_details.open_public_slot_count = (short)packet->read_integer("public-slots", 5);
        status_data->game_details.open_private_slot_count = (short)packet->read_integer("private-slots", 5);
        status_data->game_details.current_public_players = (short)packet->read_integer("public-players", 5);
        status_data->game_details.current_private_players = (short)packet->read_integer("private-players", 5);
        packet->read_string("playlist-name", status_data->game_details.playlist_name, 16);
        status_data->game_details.game_mode = (short)(packet->read_integer("game-mode", 3) - 1);
        status_data->game_details.game_state = (short)packet->read_integer("game-state", 3);
        status_data->game_details.network_game_type = (short)packet->read_integer("network-game-type", 2);
        status_data->game_details.connection_quality = (short)packet->read_integer("connection-quality", 3);
        status_data->game_details.game_engine_type = packet->read_integer("game-engine-type", 4);
        packet->read_string_wchar("game-engine-variant-name", ((unsigned short *)status_data->game_details.game_engine_variant_name), 16);
        status_data->game_details.campaign_id = packet->read_integer("campaign-id", 32);
        status_data->game_details.campaign_difficulty_level = packet->read_integer("campaign-difficulty-level", 3) - 1;
        status_data->game_details.map_id = packet->read_integer("map-id", 32);
        packet->read_string_wchar("map-variant-name", ((unsigned short *)status_data->game_details.map_variant_name), 16);
        packet->read_string_wchar("saved-film-name", ((unsigned short *)status_data->game_details.saved_film_name), 16);
        status_data->game_details.game_has_teams = packet->read_bool("game-has-teams");
        status_data->game_details.game_team_count = (short)packet->read_integer("game-team-count", 5);
        status_data->game_details.target_score = (unsigned short)network_game_definitions_read_score(packet, "target-score");
        status_data->game_details.current_score = (unsigned short)network_game_definitions_read_score(packet, "current-score");
        status_data->game_details.player_count = (short)packet->read_integer("player-count", 5);
        success = success && status_data->game_details.player_count >= 0 && status_data->game_details.player_count <= 16;
        long player_encoded_count = packet->read_integer("player-encoded-count", 5);
        success = success && player_encoded_count >= status_data->game_details.player_count && player_encoded_count <= 16;
        player_encoded_count = (player_encoded_count > status_data->game_details.player_count ? player_encoded_count : status_data->game_details.player_count) < 16
            ? (player_encoded_count > status_data->game_details.player_count ? player_encoded_count : status_data->game_details.player_count) : 16;
        {
            for (long player_index = 0; success && player_index < player_encoded_count; player_index++)
            {
                packet->read_raw_data("player-identifier", &status_data->game_details.players[player_index].identifier, 64);
                player_configuration_client_decode(packet,
                    (s_player_configuration_from_client *)&((s_network_squad_status_player_configuration &)
                        status_data->game_details.players[player_index].configuration_data)
                    .client_configuration,
                    _player_configuration_encoding_type_for_squad_status);
                player_configuration_host_decode(
                    packet,
                    &((s_network_squad_status_player_configuration &)status_data->game_details.players[player_index].configuration_data).host_configuration,
                    _player_configuration_encoding_type_for_squad_status);
            }
        }
        status_data->game_details.game_timer_type = packet->read_integer("game-timer-type", 2);
        status_data->game_details.game_timer_seconds = packet->read_integer("game-timer-seconds", 32);
        status_data->game_details.valid_team_mask = packet->read_integer("team-mask", 8);
        unsigned long team_encoded_mask = packet->read_integer("team-encoded-mask", 8);
        for (long team_index = 0; team_index < 8; team_index++)
        {
            long team_bit = 1 << team_index;
            if (team_encoded_mask & team_bit)
            {
                long score = packet->read_integer("score", 32);
                if (status_data->game_details.valid_team_mask & team_bit)
                    status_data->game_details.team_scores[team_index] = score;
            }
        }
    }
    else if (status_data->session_mode == _network_session_qos_status_data_matchmaking)
    {
        network_matchmaking_gather_party_properties_decode(packet, &status_data->matchmaking.gather_party_properties);
    }
    success = success && !packet->error_occurred();
    success = success && squad_status_verify(status_data);
    return success;
}
