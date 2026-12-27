#ifndef NETWORKING_SESSION_NETWORK_SESSION_PARAMETER_PAYLOAD_TYPES_H
#define NETWORKING_SESSION_NETWORK_SESSION_PARAMETER_PAYLOAD_TYPES_H

#include "game/player_identifier_types.h"
#include "networking/logic/network_game_privacy_types.h"
#include "saved_games/saved_film_description.h"
#include <stddef.h>

enum e_network_game_countdown_delayed_reason;

// values of s_network_session_privacy_mode::closed_mode
enum e_network_session_closed_status
{
    _network_session_closed_none = -1,
    _network_session_closed_not_closed,
    _network_session_closed_campaign,
    _network_session_closed_theater,
    _network_session_closed_matchmaking,
    k_network_session_closed_count
};

// Replicated payload layouts shared by the parameter owner and its consumers.
struct s_network_session_privacy_mode
{
    e_network_session_privacy privacy_mode;
    long closed_mode;
    long maximum_player_count;
    bool is_closed_by_user;
};
struct s_network_session_parameter_synchronous_out_of_sync
{
    bool out_of_sync;
    bool determinism_failure;
};
typedef char network_session_privacy_mode_size[(sizeof(s_network_session_privacy_mode) == 0x10) ? 1 : -1];
typedef char network_session_synchronous_out_of_sync_size[(sizeof(s_network_session_parameter_synchronous_out_of_sync) == 2) ? 1 : -1];
struct s_network_session_parameter_saved_film
{
    s_saved_film_description film;
};
typedef char network_session_parameter_saved_film_size[(sizeof(s_network_session_parameter_saved_film) == 536) ? 1 : -1];

struct s_network_ui_state { unsigned char game_setup_changing; };
struct s_network_session_parameter_countdown_timer
{
    long countdown_timer;
    e_network_game_countdown_delayed_reason countdown_delayed_reason;
    long countdown_delayed_timer;
    s_player_identifier countdown_delayed_culprit;
    bool countdown_timer_running;
};
struct s_network_session_parameter_voice_repeater
{
    long peer_index;
};
// values of s_network_session_parameter_matchmaking_messaging::type
enum e_network_session_parameter_matchmaking_messaging_type
{
    _network_session_parameter_matchmaking_messaging_idle_controller = 0,
    _network_session_parameter_matchmaking_messaging_search_timed_out,
    _network_session_parameter_matchmaking_messaging_restarting_search,
    _network_session_parameter_matchmaking_messaging_rematch_error,
    _network_session_parameter_matchmaking_messaging_campaign_quit_error,
    k_network_session_parameter_matchmaking_messaging_type_count
};

struct s_network_session_parameter_matchmaking_messaging
{
    long type;
    long display_cookie;
    long player_sequence_number;
};
// values of s_network_session_parameter_request_campaign_quit::quit_reason
enum e_network_session_request_campaign_quit_reason
{
    _campaign_quit_reason_none = 0,
    _campaign_quit_reason_quit_from_ui,
    _campaign_quit_reason_quit_from_command,
    _campaign_quit_reason_player_left,
    k_campaign_quit_reason_count
};

struct s_network_session_parameter_request_campaign_quit
{
    long quit_reason;
    long quitting_peer;
};
struct s_network_session_parameter_leader_properties
{
    char override_hopper_directory[64];
};
typedef char network_session_parameter_request_campaign_quit_size[(sizeof(s_network_session_parameter_request_campaign_quit) == 8) ? 1 : -1];
typedef char network_session_parameter_voice_repeater_size[(sizeof(s_network_session_parameter_voice_repeater) == 4) ? 1 : -1];
typedef char network_session_parameter_matchmaking_messaging_size[(sizeof(s_network_session_parameter_matchmaking_messaging) == 12) ? 1 : -1];
typedef char network_session_parameter_matchmaking_message_data_offset[
    (offsetof(s_network_session_parameter_matchmaking_messaging, player_sequence_number) == 8) ? 1 : -1];
typedef char network_session_parameter_leader_properties_size[(sizeof(s_network_session_parameter_leader_properties) == 64) ? 1 : -1];
typedef char network_session_parameter_countdown_size[(sizeof(s_network_session_parameter_countdown_timer) == 24) ? 1 : -1];
typedef char network_session_parameter_countdown_countdown_delayed_culprit[(offsetof(s_network_session_parameter_countdown_timer, countdown_delayed_culprit) == 12) ? 1 : -1];
typedef char network_session_parameter_countdown_countdown_timer_running[(offsetof(s_network_session_parameter_countdown_timer, countdown_timer_running) == 20) ? 1 : -1];

#endif
