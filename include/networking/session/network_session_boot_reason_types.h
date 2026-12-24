#ifndef NETWORKING_SESSION_NETWORK_SESSION_BOOT_REASON_TYPES_H
#define NETWORKING_SESSION_NETWORK_SESSION_BOOT_REASON_TYPES_H

enum e_network_session_boot_reason
{
    _network_session_boot_reason_none = -1,
    _network_session_boot_user_request_in_game = 0,
    _network_session_boot_reason_in_game_join_timed_out = 1,
    _network_session_boot_failed_to_load_map = 2,
    _network_session_boot_blocking_stats_write = 3,
    _network_session_boot_from_ui = 4,
    _network_session_boot_quick_disconnect = 5,
    _network_session_boot_for_join = 6,
    _network_session_boot_for_join_abort = 7,
    _network_session_boot_simulation_aborted = 8,
    k_network_session_boot_reason_count
};

#endif // NETWORKING_SESSION_NETWORK_SESSION_BOOT_REASON_TYPES_H
