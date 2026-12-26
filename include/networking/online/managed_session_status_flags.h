#ifndef NETWORKING_ONLINE_MANAGED_SESSION_STATUS_FLAGS_H
#define NETWORKING_ONLINE_MANAGED_SESSION_STATUS_FLAGS_H

enum e_managed_session_status_flags
{
    _managed_session_creation_in_progress_bit = 0,
    _managed_session_creation_succeeded_bit,
    _managed_session_creation_failed_bit,
    _managed_session_host_migration_in_progress_bit,
    _managed_session_host_migration_session_created_bit,
    _managed_session_players_add_in_progress_bit,
    _managed_session_players_add_succeeded_bit,
    _managed_session_players_add_failed_bit,
    _managed_session_game_start_in_progress_bit,
    _managed_session_game_started_bit,
    _managed_session_game_start_failed_bit,
    _managed_session_game_end_in_progress_bit,
    _managed_session_game_ended_bit,
    _managed_session_game_end_failed_bit
};

#endif // NETWORKING_ONLINE_MANAGED_SESSION_STATUS_FLAGS_H
