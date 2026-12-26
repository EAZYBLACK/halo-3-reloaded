#ifndef NETWORKING_ONLINE_ONLINE_MANAGED_SESSION_FLAGS_H
#define NETWORKING_ONLINE_ONLINE_MANAGED_SESSION_FLAGS_H

enum e_online_managed_session_flags
{
    _online_managed_session_allocated_bit = 0,
    _online_managed_session_master_bit,
    _online_managed_session_pending_retry_bit,
    _online_managed_session_force_create_offline_bit,
    _online_managed_session_created_bit,
    _online_managed_session_creation_failed_bit,
    _online_managed_session_host_migration_in_process_bit,
    _online_managed_session_host_migration_session_created_bit,
    _online_managed_session_host_migration_must_delete_session_bit,
    _online_managed_session_host_migration_using_new_session_bit,
    _online_managed_session_players_add_pending_bit,
    _online_managed_session_players_add_succeeded_bit,
    _online_managed_session_players_add_failed_bit,
    _online_managed_session_game_started_bit,
    _online_managed_session_game_start_failed_bit,
    _online_managed_session_game_ended_bit,
    _online_managed_session_game_end_failed_bit,
    _online_managed_session_locking_flags_bit,
    _online_managed_session_flags_locked_bit,
    k_online_managed_session_flags_count
};

enum e_online_managed_session_operation_flags
{
    _online_managed_session_delete_bit = 0,
    _online_managed_session_free_bit,
    _online_managed_session_create_bit,
    _online_managed_session_delete_host_migration_bit,
    _online_managed_session_create_host_migration_bit,
    _online_managed_session_recreate_players_bit,
    _online_managed_session_players_remove_bit,
    _online_managed_session_modify_session_bit,
    _online_managed_session_players_add_bit,
    _online_managed_session_game_end_bit,
    _online_managed_session_game_start_bit,
    k_online_managed_session_operation_flags_count
};

#endif // NETWORKING_ONLINE_ONLINE_MANAGED_SESSION_FLAGS_H
