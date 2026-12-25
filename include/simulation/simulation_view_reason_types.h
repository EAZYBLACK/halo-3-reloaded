#ifndef SIMULATION_SIMULATION_VIEW_REASON_TYPES_H
#define SIMULATION_SIMULATION_VIEW_REASON_TYPES_H

enum e_simulation_view_reason
{
    _simulation_view_reason_none = 0,
    _simulation_view_reason_channel_disconnect = 1,
    _simulation_view_reason_failed_to_join = 3,
    _simulation_view_reason_synchronous_catchup_fail = 5,
    _simulation_view_reason_remote_ended = 6,
    _simulation_view_reason_mode_error = 7,
    _simulation_view_reason_player_activation_error = 8,
    _simulation_view_reason_replication_entity_error = 9,
    _simulation_view_reason_replication_event_error = 10,
    _simulation_view_reason_replication_game_results_error = 11,
    _simulation_view_reason_no_longer_authority = 12,
    _simulation_view_reason_signature_invalid = 13,
};

#endif // SIMULATION_SIMULATION_VIEW_REASON_TYPES_H
