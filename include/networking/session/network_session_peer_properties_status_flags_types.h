#ifndef NETWORKING_SESSION_NETWORK_SESSION_PEER_PROPERTIES_STATUS_FLAGS_TYPES_H
#define NETWORKING_SESSION_NETWORK_SESSION_PEER_PROPERTIES_STATUS_FLAGS_TYPES_H

enum e_network_session_peer_properties_status_flags
{
    _network_session_peer_properties_status_game_stats_written_bit = 0,
    _network_session_peer_properties_status_match_ready_to_start_bit = 1,
    _network_session_peer_properties_status_match_arbitration_failed_bit = 3,
    _network_session_peer_properties_status_match_teams_selected_bit = 4,
    _network_session_peer_properties_status_match_repeated_play_set_bit = 5,
    _network_session_peer_properties_status_match_started_bit = 6,
    _network_session_peer_properties_status_match_start_failed_bit = 7,
    _network_session_peer_properties_status_match_initial_stats_written_bit = 8,
    _network_session_peer_properties_status_match_initial_stats_write_failed_bit = 9,
    _network_session_peer_properties_status_match_stats_written_bit = 10,
    _network_session_peer_properties_status_match_has_idle_controller_bit = 13,
    k_network_session_peer_properties_status_flags_count = 14,

    _network_session_peer_properties_status_match_ready_for_next_match_bit = 14
};

#endif // NETWORKING_SESSION_NETWORK_SESSION_PEER_PROPERTIES_STATUS_FLAGS_TYPES_H
