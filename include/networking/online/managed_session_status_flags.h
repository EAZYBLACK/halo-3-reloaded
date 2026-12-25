#ifndef NETWORKING_ONLINE_MANAGED_SESSION_STATUS_FLAGS_H
#define NETWORKING_ONLINE_MANAGED_SESSION_STATUS_FLAGS_H

enum e_managed_session_status_flags
{
    _managed_session_creation_succeeded_bit = 1,
    _managed_session_game_end_in_progress_bit = 11,
    _managed_session_game_ended_bit = 12,
    _managed_session_game_end_failed_bit = 13
};

#endif // NETWORKING_ONLINE_MANAGED_SESSION_STATUS_FLAGS_H
