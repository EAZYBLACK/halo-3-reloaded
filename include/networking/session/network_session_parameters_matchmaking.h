#ifndef NETWORKING_SESSION_NETWORK_SESSION_PARAMETERS_MATCHMAKING_H
#define NETWORKING_SESSION_NETWORK_SESSION_PARAMETERS_MATCHMAKING_H

// Functions defined in tu/networkinglibxbox/network_session_parameters_matchmaking.cpp.

class c_bitstream;

void matchmaking_game_list_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size);
bool matchmaking_game_list_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);
void matchmaking_hopper_list_encode_function(c_bitstream *bitstream,const void *update_message,long update_message_size);
bool matchmaking_hopper_list_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);
void matchmaking_requested_hopper_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size);
bool matchmaking_requested_hopper_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);
void matchmaking_rematch_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size);
bool matchmaking_rematch_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);

struct s_replicated_life_cycle_matchmaking_progress_searching_for_match;
struct s_replicated_life_cycle_matchmaking_progress_configuring_match;

extern "C" bool matchmaking_progress_decode_searching_for_match(c_bitstream *bitstream, s_replicated_life_cycle_matchmaking_progress_searching_for_match *searching);
extern "C" bool matchmaking_progress_decode_configuring_match(c_bitstream *bitstream, s_replicated_life_cycle_matchmaking_progress_configuring_match *configuring);
extern "C" bool matchmaking_progress_search_criteria_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);

extern "C" void matchmaking_hopper_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size);
extern "C" bool matchmaking_hopper_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);
extern "C" bool matchmaking_search_preference_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);
extern "C" void matchmaking_progress_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size);
extern "C" bool matchmaking_progress_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);
extern "C" void matchmaking_progress_search_criteria_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size);
extern "C" void matchmaking_assembly_peer_evict_mask_encode_function(c_bitstream *stream, const void *data, long size);
extern "C" bool matchmaking_assembly_peer_evict_mask_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);
extern "C" void matchmaking_messaging_encode_function(c_bitstream *bitstream, const void *update_message, long update_message_size);
extern "C" bool matchmaking_messaging_decode_function(c_bitstream *bitstream, void *update_message, long update_message_size);

#endif // NETWORKING_SESSION_NETWORK_SESSION_PARAMETERS_MATCHMAKING_H
