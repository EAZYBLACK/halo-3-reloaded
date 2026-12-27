// networkinglibxbox/network_session_parameters_matchmaking.obj: from the records 0x4136f0 0x4138a8 0x4139e0 0x413ab0 0x413d20 0x413f80 0x413f90 0x414010 0x4140e0 0x414208 0x4144d0 0x414520 0x414670 0x414788 0x4148e0 0x414a68 0x414b08 0x414d50 0x414d60 0x414db8 0x414e88 0x414f60 0x415078 0x415108 0x415298 0x4152e8
   // @compiler xdk6130
// @flags /TP /O2
// @address 0x42aa10 ?matchmaking_requested_hopper_encode_function@@YAXPAVc_bitstream@@PBXJ@Z
// @address 0x42a470 ?set@c_network_session_parameter_matchmaking_hopper_list@@QAA_NPBUs_network_session_matchmaking_hopper_list@@@Z
// @address 0x42a540 ?matchmaking_hopper_list_encode_function@@YAXPAVc_bitstream@@PBXJ@Z
// @address 0x42aa20 ?matchmaking_requested_hopper_decode_function@@YA_NPAVc_bitstream@@PAXJ@Z
// @address 0x42aaa0 ?set@c_network_session_parameter_matchmaking_hopper@@QAA_NPBUs_network_session_matchmaking_hopper@@@Z
// @address 0x42b8b8 ?set@c_network_session_parameter_matchmaking_rematch_data@@QAA_NPBUs_network_session_parameter_matchmaking_rematch_data@@@Z
#include "cseries/cseries_types.h"
#include <string.h>
#include "memory/bitstream.h"
#include "math/integer_math.h"
#include "networking/session/network_session_parameters_matchmaking.h"
#include "game/multiplayer_game_hopper_download_storage.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_progress.h"
#include "networking/logic/logic_matchmaking_seeker.h"


struct s_game_context;
struct s_owner;
extern "C" {
}
#include "networking/session/network_session_parameters.h"
#include "networking/session/network_session_parameter_access.h"
#include "networking/session/network_session_parameter_matchmaking_types.h"


struct s_network_session_matchmaking_requested_hopper
{
    unsigned short identifier;
};


struct s_matchmaking_search_variant {
    long progress_type;
    union {
        s_replicated_life_cycle_matchmaking_progress_searching_for_match basic;
        struct { long give_up_timer_seconds, give_up_timer_maximum_seconds, qos_listener_data_replies_sent; } mixed;
        s_replicated_life_cycle_matchmaking_progress_configuring_match ranked;
        struct { bool countdown_running; long countdown; } flagged;
    };
};


// @address 0x42a180 ?matchmaking_game_list_encode_function@@YAXPAVc_bitstream@@PBXJ@Z
void matchmaking_game_list_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_game_hopper_picked_game_collection *game_list = (const s_game_hopper_picked_game_collection *)update_message;
    for (unsigned long game_index = 0; game_index < 4; game_index++) {
        bitstream->write_integer("map-id", game_list->games[game_index].map_id, 32);
        bitstream->write_string("game-variant-name", game_list->games[game_index].game_variant_name, 32);
        bitstream->write_raw_data("game-variant-hash", game_list->games[game_index].game_variant_hash.hash, 160);
        bitstream->write_string("map-variant-name", game_list->games[game_index].map_variant_name, 32);
        bitstream->write_raw_data("map-variant-hash", game_list->games[game_index].map_variant_hash.hash, 160);
    }
}

// @address 0x42a338 ?matchmaking_game_list_decode_function@@YA_NPAVc_bitstream@@PAXJ@Z
bool matchmaking_game_list_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    bool success = true;
    s_game_hopper_picked_game_collection *game_list = (s_game_hopper_picked_game_collection *)update_message;
    for (unsigned long game_index = 0; game_index < 4; game_index++) {
        game_list->games[game_index].map_id = bitstream->read_integer("map-id", 32);
        bitstream->read_string("game-variant-name", game_list->games[game_index].game_variant_name, 32);
        bitstream->read_raw_data("game-variant-hash", game_list->games[game_index].game_variant_hash.hash, 160);
        bitstream->read_string("map-variant-name", game_list->games[game_index].map_variant_name, 32);
        bitstream->read_raw_data("map-variant-hash", game_list->games[game_index].map_variant_hash.hash, 160);
    }
    success = success && !bitstream->error_occurred();
    return success;
}

bool c_network_session_parameter_matchmaking_hopper_list::set(const s_network_session_matchmaking_hopper_list *hopper_list)
{
    bool success = false;
    if (this->set_allowed()) {
        if (memcmp(hopper_list, &m_data, sizeof(m_data)) != 0 || !get_allowed()) {
            memcpy(&m_data, hopper_list, sizeof(m_data));
            set_update_required();
        }
        success = true;
    }
    return success;
}

void matchmaking_hopper_list_encode_function(c_bitstream *bitstream,const void *update_message,long update_message_size) {
 const s_network_session_matchmaking_hopper_list *list=(const s_network_session_matchmaking_hopper_list *)update_message;
 bitstream->write_integer("hopper_load_status",list->hopper_load_status,2);
 bitstream->write_integer("session_membership_version",list->session_membership_version,32);
 bitstream->write_integer("visible_category_mask",list->visible_category_mask,16);
 bitstream->write_integer("category_count",list->custom_category_count,3);
 for(long index=0;index<list->custom_category_count;index++) {
  bitstream->write_integer("category_identifier",list->hopper_categories[index].category_identifier,16);
  bitstream->write_string("category_name",list->hopper_categories[index].name,32);
  bitstream->write_integer("category_image_index",list->hopper_categories[index].category_image_index,6);
 }
 bitstream->write_integer("hopper_count",list->hopper_count,6);
 for(long index=0;index<list->hopper_count;index++) {
  const s_network_session_matchmaking_hopper_for_list *h=&list->hoppers[index];
  bitstream->write_integer("hopper_identifier",h->hopper_identifier,16);
  bitstream->write_integer("category_identifier",h->category_identifier,16);
  bitstream->write_integer("presence_identifier",h->presence_hopper_identifier,16);
  bitstream->write_integer("hopper_image_index",h->hopper_image_index,6);
  bitstream->write_bool("is_hopper_visible",h->is_hopper_visible);
  bitstream->write_bool("is_hopper_playable",h->is_hopper_playable);
  bitstream->write_bool("is_hopper_ranked",h->is_hopper_ranked);
  bitstream->write_bool("has_xp_penalty",h->has_xp_penalty);
  bitstream->write_string("hopper_name",h->name,32);
 }
}

// @address 0x42a7b0 ?matchmaking_hopper_list_decode_function@@YA_NPAVc_bitstream@@PAXJ@Z
bool matchmaking_hopper_list_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    bool result = true;
    s_network_session_matchmaking_hopper_list *list = (s_network_session_matchmaking_hopper_list *)update_message;
    list->hopper_load_status = bitstream->read_integer("hopper_load_status", 2);
    list->session_membership_version = bitstream->read_integer("session_membership_version", 32);
    list->visible_category_mask = bitstream->read_integer("visible_category_mask", 16);
    list->custom_category_count = bitstream->read_integer("category_count", 3);
    for (long category_index = 0; category_index < list->custom_category_count; ++category_index) {
        list->hopper_categories[category_index].category_identifier = (unsigned short)bitstream->read_integer("category_identifier", 16);
        bitstream->read_string("category_name", list->hopper_categories[category_index].name, 32);
        list->hopper_categories[category_index].category_image_index = (unsigned short)bitstream->read_integer("category_image_index", 6);
    }
    list->hopper_count = bitstream->read_integer("hopper_count", 6);
    for (long hopper_index = 0; hopper_index < list->hopper_count; ++hopper_index) {
        s_network_session_matchmaking_hopper_for_list *h = &list->hoppers[hopper_index];
        h->hopper_identifier = (unsigned short)bitstream->read_integer("hopper_identifier", 16);
        h->category_identifier = (unsigned short)bitstream->read_integer("category_identifier", 16);
        h->presence_hopper_identifier = (unsigned char)bitstream->read_integer("presence_identifier", 16);
        h->hopper_image_index = bitstream->read_integer("hopper_image_index", 6);
        h->is_hopper_visible = bitstream->read_bool("is_hopper_visible");
        h->is_hopper_playable = bitstream->read_bool("is_hopper_playable");
        h->is_hopper_ranked = bitstream->read_bool("is_hopper_ranked");
        h->has_xp_penalty = bitstream->read_bool("has_xp_penalty");
        char *name = h->name;
        bitstream->read_string("hopper_name", name, 32);
    }
    result = result && list->hopper_load_status >= 0 && list->hopper_load_status < k_network_file_load_count;
    result = result && !bitstream->error_occurred();
    return result;
}

void matchmaking_requested_hopper_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_matchmaking_requested_hopper *hopper = (const s_network_session_matchmaking_requested_hopper *)update_message;
    bitstream->write_integer("requested_hopper_identifier", hopper->identifier, 16);
}

bool matchmaking_requested_hopper_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
  unsigned short *value = (unsigned short *)update_message;
  unsigned char overflow;
  *value = ((c_bitstream *)(bitstream))->read_integer("requested_hopper_identifier", 16);
  overflow = (bitstream->m_bitstream_data.current_memory_bit_position > (bitstream->m_data_size_bytes << 3)) ? 1 : 0;
  if (bitstream->m_data_error_detected)
    overflow = 1;
  return (!overflow && 1) ? 1 : 0;
}

bool c_network_session_parameter_matchmaking_hopper::set(const s_network_session_matchmaking_hopper *hopper)
{
    bool success = false;
    if (this->set_allowed()) {
        if (memcmp(hopper, &m_data, sizeof(m_data)) != 0 || !get_allowed()) {
            memcpy(&m_data, hopper, sizeof(m_data));
            set_update_required();
        }
        success = true;
    }
    return success;
}

// 0x4140e0
// @address 0x42ab70 matchmaking_hopper_encode_function
void matchmaking_hopper_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_matchmaking_hopper *hopper = (const s_network_session_matchmaking_hopper *)update_message;
    bitstream->write_integer("hopper_identifier", hopper->hopper_identifier, 16);
    bitstream->write_integer("xlast_index", hopper->xlast_index, 5);
    bitstream->write_bool("is_ranked", hopper->is_ranked);
    bitstream->write_bool("veto_allowed", hopper->veto_allowed);
    bitstream->write_bool("rematch_allowed", hopper->rematch_allowed);
    bitstream->write_integer("rematch_timer", hopper->rematch_countdown_timer, 10);
    bitstream->write_bool("team_game", hopper->team_game);
    bitstream->write_integer("draw-probability", hopper->draw_probability, 7);
    bitstream->write_raw_data("beta", &hopper->beta, 0x20);
    bitstream->write_raw_data("tau", &hopper->tau, 0x20);
    bitstream->write_integer("experience-base-increment", hopper->experience_base_increment, 30);
    bitstream->write_integer("experience-penalty-decrement", hopper->experience_penalty_decrement, 30);
    bitstream->write_bool("require-hosts-on-multiple-teams", hopper->require_hosts_on_multiple_teams);
    bitstream->write_raw_data("selection-time", &hopper->selection_time, 0x20);
    bitstream->write_integer("max-party-size", (unsigned int)hopper->maximum_party_size - 1, 4);
    bitstream->write_integer("repeated_opponents_to_consider_for_penalty", hopper->repeated_opponents_to_consider_for_penalty, 7);
    bitstream->write_integer("repeated_opponents_experience_threshold", hopper->repeated_opponents_experience_threshold, 4);
    bitstream->write_integer("repeated_opponents_skill_throttle_start", hopper->repeated_opponents_skill_throttle_start, 4);
    bitstream->write_integer("repeated_opponents_skill_throttle_stop", hopper->repeated_opponents_skill_throttle_stop, 4);
    bitstream->write_integer("pre_match_voice_configuration", hopper->pre_match_voice_configuration, 2);
    bitstream->write_integer("in_match_voice_configuration", hopper->in_match_voice_configuration, 2);
    bitstream->write_integer("post_match_voice_configuration", hopper->post_match_voice_configuration, 2);
    bitstream->write_bool("restrict_open_channel", hopper->restrict_open_channel);
}

// @address 0x42ac98 matchmaking_hopper_decode_function
bool matchmaking_hopper_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_network_session_matchmaking_hopper *hopper = (s_network_session_matchmaking_hopper *)update_message;
    hopper->hopper_identifier = bitstream->read_integer("hopper_identifier", 16);
    hopper->xlast_index = bitstream->read_integer("xlast_index", 5);
    hopper->is_ranked = bitstream->read_bool("is_ranked");
    hopper->veto_allowed = bitstream->read_bool("veto_allowed");
    hopper->rematch_allowed = bitstream->read_bool("rematch_allowed");
    hopper->rematch_countdown_timer = bitstream->read_integer("rematch_timer", 10);
    hopper->team_game = bitstream->read_bool("team_game");
    hopper->draw_probability = bitstream->read_integer("draw-probability", 7);
    read_bytes32(bitstream, (unsigned char *)&hopper->beta);
    read_bytes32(bitstream, (unsigned char *)&hopper->tau);
    hopper->experience_base_increment = bitstream->read_integer("experience-base-increment", 30);
    hopper->experience_penalty_decrement = bitstream->read_integer("experience-penalty-decrement", 30);
    hopper->require_hosts_on_multiple_teams = bitstream->read_bool("require-hosts-on-multiple-teams");
    read_bytes32(bitstream, (unsigned char *)&hopper->selection_time);
    hopper->maximum_party_size = bitstream->read_integer("max-party-size", 4) + 1;
    hopper->repeated_opponents_to_consider_for_penalty = bitstream->read_integer("repeated_opponents_to_consider_for_penalty", 7);
    hopper->repeated_opponents_experience_threshold = bitstream->read_integer("repeated_opponents_experience_threshold", 4);
    hopper->repeated_opponents_skill_throttle_start = bitstream->read_integer("repeated_opponents_skill_throttle_start", 4);
    hopper->repeated_opponents_skill_throttle_stop = bitstream->read_integer("repeated_opponents_skill_throttle_stop", 4);
    hopper->pre_match_voice_configuration = bitstream->read_integer("pre_match_voice_configuration", 2);
    hopper->in_match_voice_configuration = bitstream->read_integer("in_match_voice_configuration", 2);
    hopper->post_match_voice_configuration = bitstream->read_integer("post_match_voice_configuration", 2);
    hopper->restrict_open_channel = bitstream->read_bool("restrict_open_channel");
    bool success = true;
    success = success && !bitstream->error_occurred();
    success = success && hopper->pre_match_voice_configuration >= 0 && hopper->pre_match_voice_configuration < k_hopper_voice_configuration_count;
    success = success && hopper->in_match_voice_configuration >= 0 && hopper->in_match_voice_configuration < k_hopper_voice_configuration_count;
    success = success && hopper->post_match_voice_configuration >= 0 && hopper->post_match_voice_configuration < k_hopper_voice_configuration_count;
    return success;
}

// 0x4144d0
// @address 0x42afd0 matchmaking_search_preference_decode_function
bool matchmaking_search_preference_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    long *status = (long *)update_message;
    *status = bitstream->read_integer("matchmaking-search-preference", 2);
    return *status >= 0 && *status < 4;
}

// 0x414520
// @address 0x42b020 matchmaking_progress_decode_searching_for_match
bool matchmaking_progress_decode_searching_for_match(c_bitstream *bitstream, s_replicated_life_cycle_matchmaking_progress_searching_for_match *searching)
{
    searching->search_stage = bitstream->read_integer("search_stage", 2);
    searching->searching_skill_min = bitstream->read_integer("searching_skill_min", 6);
    searching->searching_skill_max = bitstream->read_integer("searching_skill_max", 6);
    searching->contacted_session_count = bitstream->read_integer("contacted_session_count", 10);
    searching->potential_session_count = bitstream->read_integer("potential_session_count", 6);
    searching->search_queries_submitted = bitstream->read_integer("search_queries_submitted", 6);
    bool success = true;
    success = success && !bitstream->error_occurred();
    success = success && searching->search_stage >= 0 && searching->search_stage <= _matchmaking_search_stage_desparation;
    success = success && searching->searching_skill_min >= 1 && searching->searching_skill_min <= 50;
    success = success && searching->searching_skill_max >= 1 && searching->searching_skill_max <= 50;
    return success;
}

// 0x414670
// @address 0x42b170 matchmaking_progress_decode_configuring_match
bool matchmaking_progress_decode_configuring_match(c_bitstream *bitstream, s_replicated_life_cycle_matchmaking_progress_configuring_match *configuring)
{
    configuring->state = bitstream->read_integer("state", 3);
    configuring->map_load_progress_percentage = bitstream->read_integer("map_load_progress_percentage", 7);
    configuring->countdown_timer = bitstream->read_integer("countdown_timer", 10);
    configuring->current_veto_count = bitstream->read_integer("current_veto_count", 5);
    configuring->max_veto_count = bitstream->read_integer("max_veto_count", 5);
    configuring->current_game_map_index = bitstream->read_integer("game-map-index", 2);
    configuring->encountered_load_failure = bitstream->read_bool("load-failure-encountered");
    bool success = true;
    success = success && !bitstream->error_occurred();
    success = success && configuring->map_load_progress_percentage >= 0 && configuring->map_load_progress_percentage <= 100;
    return success;
}

// 0x414788
// @address 0x42b288 matchmaking_progress_encode_function
void matchmaking_progress_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_matchmaking_search_variant *criteria = (const s_matchmaking_search_variant *)update_message;
    bitstream->write_integer("progress-type", criteria->progress_type, 3);
    switch (criteria->progress_type) {
    case _life_cycle_matchmaking_progress_searching_for_match:
        bitstream->write_integer("search_stage", criteria->basic.search_stage, 2);
        bitstream->write_integer("searching_skill_min", criteria->basic.searching_skill_min, 6);
        bitstream->write_integer("searching_skill_max", criteria->basic.searching_skill_max, 6);
        bitstream->write_integer("contacted_session_count", criteria->basic.contacted_session_count, 10);
        bitstream->write_integer("potential_session_count", criteria->basic.potential_session_count, 6);
        bitstream->write_integer("search_queries_submitted", criteria->basic.search_queries_submitted, 6);
        break;
    case _life_cycle_matchmaking_progress_assembling_match:
        bitstream->write_integer("give_up_timer_seconds", criteria->mixed.give_up_timer_seconds, 10);
        bitstream->write_integer("give_up_timer_maximum_seconds", criteria->mixed.give_up_timer_maximum_seconds, 10);
        bitstream->write_integer("qos_listener_data_replies_sent", criteria->mixed.qos_listener_data_replies_sent, 8);
        break;
    case _life_cycle_matchmaking_progress_configuring_match:
        bitstream->write_integer("state", criteria->ranked.state, 3);
        bitstream->write_integer("map_load_progress_percentage", criteria->ranked.map_load_progress_percentage, 7);
        bitstream->write_integer("countdown_timer", criteria->ranked.countdown_timer, 10);
        bitstream->write_integer("current_veto_count", criteria->ranked.current_veto_count, 5);
        bitstream->write_integer("max_veto_count", criteria->ranked.max_veto_count, 5);
        bitstream->write_integer("game-map-index", criteria->ranked.current_game_map_index, 2);
        bitstream->write_bool("load-failure-encountered", criteria->ranked.encountered_load_failure);
        break;
    case _life_cycle_matchmaking_progress_post_match:
        bitstream->write_bool("countdown-running", criteria->flagged.countdown_running);
        bitstream->write_integer("countdown", criteria->flagged.countdown, 10);
        break;
    }
}

// 0x4148e0
static __forceinline bool network_session_parameters_matchmaking_progress_overflowed(c_bitstream *stream)
{
    bool overflowed = stream->m_bitstream_data.current_memory_bit_position > (stream->m_data_size_bytes << 3);
    if (stream->m_data_error_detected)
        overflowed = true;
    return overflowed;
}
// @address 0x42b3e0 matchmaking_progress_decode_function
bool matchmaking_progress_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_matchmaking_search_variant *progress = (s_matchmaking_search_variant *)update_message;
    bool success = true;
    unsigned int progress_type = bitstream->read_integer("progress-type", 3);
    int criteria_result = progress_type - 1;
    progress->progress_type = progress_type;
    if ((unsigned int)criteria_result <= 4) {
        do {
            switch (criteria_result) {
            case 0:
                criteria_result = (unsigned char)matchmaking_progress_decode_searching_for_match(bitstream, &progress->basic);
                break;
            case 1:
                progress->mixed.give_up_timer_seconds = bitstream->read_integer("give_up_timer_seconds", 10);
                progress->mixed.give_up_timer_maximum_seconds = bitstream->read_integer("give_up_timer_maximum_seconds", 10);
                progress->mixed.qos_listener_data_replies_sent = bitstream->read_integer("qos_listener_data_replies_sent", 8);
                criteria_result = !network_session_parameters_matchmaking_progress_overflowed(bitstream);
                break;
            case 3:
                criteria_result = (unsigned char)matchmaking_progress_decode_configuring_match(bitstream, &progress->ranked);
                break;
            case 4:
                progress->flagged.countdown_running = bitstream->read_bool("countdown-running");
                progress->flagged.countdown = bitstream->read_integer("countdown", 10);
                criteria_result = !network_session_parameters_matchmaking_progress_overflowed(bitstream);
                break;
            case 2:
                continue;
            }
            success = success && criteria_result != 0;
        } while (false);
    }
    return success && !network_session_parameters_matchmaking_progress_overflowed(bitstream);
}

// @address 0x42b568 matchmaking_progress_search_criteria_encode_function
void matchmaking_progress_search_criteria_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_replicated_life_cycle_matchmaking_progress_search_criteria *settings = (const s_replicated_life_cycle_matchmaking_progress_search_criteria *)update_message;
    bitstream->write_integer("party_skill_range_min", settings->party_skill_range_min, 6);
    bitstream->write_integer("party_skill_range_max", settings->party_skill_range_max, 6);
    bitstream->write_integer("searching_skill_range_min", settings->searching_skill_range_min, 6);
    bitstream->write_integer("searching_skill_range_max", settings->searching_skill_range_max, 6);
    bitstream->write_integer("searching_party_size_min", settings->searching_party_size_min - 1, 4);
    bitstream->write_integer("searching_party_size_max", settings->searching_party_size_max - 1, 4);
    bitstream->write_bool("search_party_big_and_mixed", settings->search_party_big_and_mixed);
    bitstream->write_integer("hopper_required_player_count", settings->hopper_required_player_count - 1, 4);
    bitstream->write_integer("hopper_preferred_player_count", settings->hopper_preferred_player_count - 1, 4);
}

// 0x414b08
// @address 0x42b608 matchmaking_progress_search_criteria_decode_function
bool matchmaking_progress_search_criteria_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    bool success = true;
    s_replicated_life_cycle_matchmaking_progress_search_criteria *criteria = (s_replicated_life_cycle_matchmaking_progress_search_criteria *)update_message;
    criteria->party_skill_range_min = bitstream->read_integer("party_skill_range_min", 6);
    criteria->party_skill_range_max = bitstream->read_integer("party_skill_range_max", 6);
    criteria->searching_skill_range_min = bitstream->read_integer("searching_skill_range_min", 6);
    criteria->searching_skill_range_max = bitstream->read_integer("searching_skill_range_max", 6);
    criteria->searching_party_size_min = bitstream->read_integer("searching_party_size_min", 4) + 1;
    criteria->searching_party_size_max = bitstream->read_integer("searching_party_size_max", 4) + 1;
    criteria->search_party_big_and_mixed = bitstream->read_bool("search_party_big_and_mixed");
    criteria->hopper_required_player_count = bitstream->read_integer("hopper_required_player_count", 4) + 1;
    criteria->hopper_preferred_player_count = bitstream->read_integer("hopper_preferred_player_count", 4) + 1;
    success = success && !bitstream->error_occurred();
    success = success && criteria->party_skill_range_min >= 1 && criteria->party_skill_range_min <= 50;
    success = success && criteria->party_skill_range_max >= 1 && criteria->party_skill_range_max <= 50;
    success = success && criteria->searching_skill_range_min >= 1 && criteria->searching_skill_range_min <= 50;
    success = success && criteria->searching_skill_range_max >= 1 && criteria->searching_skill_range_max <= 50;
    success = success && criteria->searching_party_size_min >= 1 && criteria->searching_party_size_min <= 16;
    success = success && criteria->searching_party_size_max >= 1 && criteria->searching_party_size_max <= 16;
    success = success && criteria->hopper_required_player_count >= 1 && criteria->hopper_required_player_count <= 16;
    success = success && criteria->hopper_preferred_player_count >= 1 && criteria->hopper_preferred_player_count <= 16;
    return success;
}

// @address 0x42b850 matchmaking_assembly_peer_evict_mask_encode_function
void matchmaking_assembly_peer_evict_mask_encode_function(c_bitstream *stream, const void *data, long size)
{
    const long *value = (const long *)data;
    stream->write_integer("matchmaking-assembly-peer-evict-mask", *value, 16);
}

// @address 0x42b860 matchmaking_assembly_peer_evict_mask_decode_function
bool matchmaking_assembly_peer_evict_mask_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    long *value = (long *)update_message;
    unsigned long identifier = bitstream->read_integer("matchmaking-assembly-peer-evict-mask", 16);
    *value = identifier;
    return identifier != 0 && count_bits(identifier) < 16;
}

bool c_network_session_parameter_matchmaking_rematch_data::set(const s_network_session_parameter_matchmaking_rematch_data *rematch_data)
{
    bool success = false;
    if (this->set_allowed()) {
        if (memcmp(rematch_data, &m_data, sizeof(m_data)) != 0 || !get_allowed()) {
            memcpy(&m_data, rematch_data, sizeof(m_data));
            set_update_required();
        }
        success = true;
    }
    return success;
}


// @address 0x42b988 ?handle_change_request_payload@c_network_session_parameter_matchmaking_rematch_data@@EAA_NPBX@Z
bool c_network_session_parameter_matchmaking_rematch_data::handle_change_request_payload(const void *payload)
{
    bool result = true;
    const s_network_session_parameter_matchmaking_rematch_data *requested = (const s_network_session_parameter_matchmaking_rematch_data *)payload;
    if (change_request_data_valid(requested)) {
        for (long team_index = 0; team_index < 16; team_index++) {
            if ((requested->team_valid_mask & (1 << team_index)) == 0)
                continue;
            s_network_session_parameter_matchmaking_rematch_data current =
                m_data;
            if ((current.team_valid_mask & (1 << team_index)) == 0)
                break;
            const s_network_session_parameter_matchmaking_rematch_team_data *requested_team = &requested->team_data[team_index];
            s_network_session_parameter_matchmaking_rematch_team_data *team = &current.team_data[team_index];
            if (team->host_peer_index != requested_team->host_peer_index)
                break;
            const s_transport_session_description *host_description = &requested_team->host_description;
            team->host_join_data_valid = true;
            memcpy(&team->host_description, host_description, sizeof(team->host_description));
            result = set(&current);
            break;
        }
    }
    return result;
}

// @address 0x42ba60 ?change_request_data_valid@c_network_session_parameter_matchmaking_rematch_data@@SA_NPBUs_network_session_parameter_matchmaking_rematch_data@@@Z
bool c_network_session_parameter_matchmaking_rematch_data::change_request_data_valid(const s_network_session_parameter_matchmaking_rematch_data *rematch_change_request)
{
    bool valid = false;
    if (count_bits(rematch_change_request->team_valid_mask) == 1) {
        bool found = false;
        for (long team_index = 0; team_index < 16; team_index++) {
            if (rematch_change_request->team_valid_mask & (1 << team_index)) {
                const s_network_session_parameter_matchmaking_rematch_team_data *team = &rematch_change_request->team_data[team_index];
                if (team->host_join_data_valid && team->host_peer_index >= 0 && team->host_peer_index < 16 && team->rematch_peer_mask != 0)
                    valid = true;
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }
    return valid;
}

// @address 0x42bb78 ?matchmaking_rematch_encode_function@@YAXPAVc_bitstream@@PBXJ@Z
void matchmaking_rematch_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_matchmaking_rematch_data *rematch = (const s_network_session_parameter_matchmaking_rematch_data *)update_message;
    bitstream->write_integer("team-rematch-mask", rematch->team_valid_mask, 16);
    for (long team_index = 0; team_index < 16; team_index++) {
        if (rematch->team_valid_mask & (1 << team_index)) {
            const s_network_session_parameter_matchmaking_rematch_team_data *team = &rematch->team_data[team_index];
            bitstream->write_integer("host-peer-index", team->host_peer_index, 4);
            bitstream->write_integer("rematch-peer-mask", team->rematch_peer_mask, 16);
            bitstream->write_bool("join-data-valid", team->host_join_data_valid);
            if (team->host_join_data_valid)
                bitstream->write_raw_data("host-description", &team->host_description, 480);
        }
    }
}

// @address 0x42bc08 ?matchmaking_rematch_decode_function@@YA_NPAVc_bitstream@@PAXJ@Z
bool matchmaking_rematch_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    bool success = true;
    s_network_session_parameter_matchmaking_rematch_data *rematch = (s_network_session_parameter_matchmaking_rematch_data *)update_message;
    rematch->team_valid_mask = bitstream->read_integer("team-rematch-mask", 16);
    for (long team_index = 0; team_index < 16; team_index++) {
        if (rematch->team_valid_mask & (1 << team_index)) {
            s_network_session_parameter_matchmaking_rematch_team_data *team = &rematch->team_data[team_index];
            team->host_peer_index = bitstream->read_integer("host-peer-index", 4);
            team->rematch_peer_mask = bitstream->read_integer("rematch-peer-mask", 16);
            team->host_join_data_valid = bitstream->read_bool("join-data-valid");
            if (team->host_join_data_valid)
                bitstream->read_raw_data("host-description", &team->host_description, 480);
        }
    }
    success = success && !bitstream->error_occurred();
    return success;
}

// 0x415298
// @address 0x42bda0 matchmaking_messaging_encode_function
void matchmaking_messaging_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size)
{
    const s_network_session_parameter_matchmaking_messaging *values = (const s_network_session_parameter_matchmaking_messaging *)update_message;
    bitstream->write_integer("message_type", values->type, 3);
    bitstream->write_integer("display_cookie", values->display_cookie, 4);
    bitstream->write_integer("player_sequence_number", values->player_sequence_number, 0x14);
}

// 0x4152e8
static __forceinline bool network_session_parameters_matchmaking_valid_type(const long *type)
{
    return *type >= 0 && *type < 5;
}
static __forceinline bool network_session_parameters_matchmaking_stream_overflow(c_bitstream *stream)
{
    bool overflow = stream->m_bitstream_data.current_memory_bit_position > (stream->m_data_size_bytes << 3);
    if (stream->m_data_error_detected)
        overflow = true;
    return overflow;
}
// @address 0x42bdf0 matchmaking_messaging_decode_function
bool matchmaking_messaging_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size)
{
    s_network_session_parameter_matchmaking_messaging *values = (s_network_session_parameter_matchmaking_messaging *)update_message;
    values->type = bitstream->read_integer("message_type", 3);
    values->display_cookie = bitstream->read_integer("display_cookie", 4);
    unsigned int message_data = bitstream->read_integer("player_sequence_number", 20);
    values->player_sequence_number = message_data;
    return network_session_parameters_matchmaking_valid_type(&values->type) && !network_session_parameters_matchmaking_stream_overflow(bitstream);
}
