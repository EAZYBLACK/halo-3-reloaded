#ifndef NETWORKING_LOGIC_NETWORK_SEARCH_TYPES_H
#define NETWORKING_LOGIC_NETWORK_SEARCH_TYPES_H

#include <stddef.h>
#include "game/player_configuration.h"
#include "networking/transport/transport_security.h"
#include "networking/transport/transport_security_types.h"
#include "game/player_identifier_types.h"
#include "networking/logic/logic_matchmaking_desirability.h"

// Session status, shared by the search slots and UI readers.
// local/types/catalog/s_network_squad_status_data.h and the accepted search/browser accesses.
struct s_player_information
{
    s_player_identifier identifier;
    s_player_configuration configuration_data;
};
// values of s_network_squad_status_data_game_details::session_privacy_mode
enum e_network_game_privacy
{
    _network_game_privacy_open = 0,
    _network_game_privacy_friends_only,
    _network_game_privacy_invitation_only,
    _network_game_privacy_closed,
    k_network_game_privacy_count
};

// values of s_network_squad_status_data_game_details::network_game_type
enum e_network_game_type
{
    _network_game_type_none = 0,
    _network_game_type_custom_game,
    _network_game_type_matchmaking,
    _network_game_type_film,
    k_network_game_type_count
};

// values of s_network_squad_status_data_game_details::game_timer_type
enum
{
    _game_engine_timer_none = 0,
    _game_engine_timer_elapsed,
    _game_engine_timer_remaining,
    k_game_engine_timer_count
};

struct s_network_squad_status_data_game_details {
  long session_class;
  long session_type;
  long session_privacy_mode;
  wchar_t session_name[32];
  short life_cycle_state;
  s_transport_secure_identifier session_id;
  s_transport_secure_address secure_address;
  s_transport_secure_key session_key;
  unsigned short open_public_slot_count;
  short open_private_slot_count;
  short current_public_players;
  short current_private_players;
  short game_mode;
  unsigned short game_state;
  short network_game_type;
  short connection_quality;
  char playlist_name[16];
  short hopper_alignment;
  long game_engine_type;
  wchar_t game_engine_variant_name[16];
  long campaign_id;
  long campaign_difficulty_level;
  long map_id;
  wchar_t map_variant_name[16];
  wchar_t saved_film_name[16];
  bool game_has_teams;
  char team_alignment;
  short game_team_count;
  short target_score;
  short current_score;
  short player_count;
  short player_alignment;
  s_player_information players[16];
  long game_timer_type;
  long game_timer_seconds;
  unsigned long valid_team_mask;
  long team_scores[8];
};
struct s_network_squad_status_data_matchmaking {
  s_matchmaking_gather_party_properties gather_party_properties;
};

// values of s_network_squad_status_data::session_mode, c_session_tracker::m_expected_qos_data_type
enum e_network_session_qos_status_data_type
{
    _network_session_qos_status_data_none = 0,
    _network_session_qos_status_data_lobby_or_game,
    _network_session_qos_status_data_matchmaking,
    k_network_session_qos_status_data_type_count
};

// values of s_network_squad_status_data::s_header::executable_type, s_blf_chunk_saved_film_header::executable_type
enum
{
    _network_executable_type_tags = 0,
    _network_executable_type_debug,
    _network_executable_type_test,
    _network_executable_type_play,
    _network_executable_type_profile,
    _network_executable_type_release,
    k_network_executable_type_count
};

struct s_network_squad_status_data {
  struct s_header {
    unsigned short network_protocol_version;
    unsigned short network_platform;
    long executable_type;
    long executable_version;
    long compatible_version;
  };

  s_header header;
  long session_mode;
  s_network_squad_status_data_game_details game_details;
  s_network_squad_status_data_matchmaking matchmaking;
};
class c_bitstream;
extern "C" bool network_session_qos_status_header_verify(const s_network_squad_status_data::s_header *header);
extern "C" bool network_session_qos_status_header_decode(c_bitstream *packet, s_network_squad_status_data::s_header *header);

struct s_available_session
{
    bool session_valid;
    unsigned long last_update_timestamp;
    bool connect_established;
    char session_description[0x30 - 9];
    bool status_data_valid;
    // Alignment before the eight-aligned status payload.
    s_network_squad_status_data status_data;
};
// values of s_network_search_globals::search_category
enum e_session_search_category
{
    _category_system_link = 0,
    _category_xbox_live,
    _category_dummy_sessions,
    k_number_of_session_search_categories
};

struct s_network_search_globals
{
    long search_category;
    long reference_count;
    long maximum_sessions;
    long squad_search_flags;
    const void *available_sessions_allocator;
    long available_sessions_count;
    s_available_session *available_sessions;
};
typedef char network_search_status_game_details_offset[(offsetof(s_network_squad_status_data, game_details) == 0x18) ? 1 : -1];
typedef char network_search_status_players_offset[(offsetof(s_network_squad_status_data_game_details, players) == 0x128) ? 1 : -1];
typedef char network_search_status_count_offset[(offsetof(s_network_squad_status_data, game_details.player_count) == 0x13c) ? 1 : -1];
typedef char network_search_slot_reply_time_offset[(offsetof(s_available_session, last_update_timestamp) == 4) ? 1 : -1];
typedef char network_search_slot_status_data_valid_offset[(offsetof(s_available_session, status_data_valid) == 0x30) ? 1 : -1];
typedef char network_search_slot_status_data_offset[(offsetof(s_available_session, status_data) == 0x38) ? 1 : -1];
typedef char network_search_slot_pending_offset[
    (offsetof(s_available_session, status_data) + offsetof(s_network_squad_status_data, header.network_platform) == 0x3a) ? 1 : -1];
typedef char network_search_slot_size[(sizeof(s_available_session) == 0x1400) ? 1 : -1];
typedef char network_search_globals_available_sessions_count_offset[(sizeof(void *) != 4 || offsetof(s_network_search_globals, available_sessions_count) == 0x14) ? 1 : -1];

typedef char network_search_status_session_type_offset[(offsetof(s_network_squad_status_data, game_details.session_type) == 0x1c) ? 1 : -1];
typedef char network_search_status_session_privacy_mode_offset[(offsetof(s_network_squad_status_data, game_details.session_privacy_mode) == 0x20) ? 1 : -1];
typedef char network_search_player_user_id_offset[
    (offsetof(s_player_information, configuration_data) + offsetof(s_player_configuration_from_client, xuid) == 0x48) ? 1 : -1];
typedef char network_search_status_size[(sizeof(s_network_squad_status_data) == 0x13c8) ? 1 : -1];
typedef char network_search_player_size[(sizeof(s_player_information) == 0x118) ? 1 : -1];
typedef char network_search_gather_offset[(offsetof(s_network_squad_status_data, matchmaking.gather_party_properties) == 0x12f0) ? 1 : -1];

#endif
