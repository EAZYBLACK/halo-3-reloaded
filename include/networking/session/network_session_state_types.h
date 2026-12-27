#ifndef NETWORKING_SESSION_NETWORK_SESSION_STATE_TYPES_H
#define NETWORKING_SESSION_NETWORK_SESSION_STATE_TYPES_H

// Host-state payloads for handoff and reestablishment.
struct s_local_state_data_host_handoff
{
    bool host_leaving;                                      // March assert
    unsigned long handoff_eligible_peer_mask;
    long host_preference;
    bool handoff_stable_state;
    long host_handoff_entered_timestamp;                   // zeroed with the state; newer than the March 2007 44-byte state; no reader is attested
    unsigned long handoff_selection_timestamp;
    long handoff_peer_index;
    bool handoff_force_selection_for_game;                                           // change_local_state_host_handoff arguments
    bool handoff_use_random_selection;
    bool handoff_initiated;
    unsigned long handoff_initiated_timestamp;
    unsigned long handoff_initiate_acknowledged_peer_flags;                   // replies OR in peer bits
    bool handoff_transition_sent;
    unsigned long handoff_transition_timestamp;
};

// values of s_local_state_data_host_reestablish::reestablish_state
enum e_host_reestablish_state
{
    _host_reestablish_state_none = 0,
    _host_reestablish_state_waiting_for_old_migration_to_destroy,
    _host_reestablish_state_creating_host_migration,
    k_host_reestablish_state_count
};

struct s_local_state_data_host_reestablish
{
    long reestablish_state;
    bool reestablish_host_leaving;                          // March assert
    bool reestablish_handoff_upon_establishment;
    long reestablish_original_host_peer_index;
    unsigned long reestablish_timestamp;
    long reestablish_optional_peer_mask;
    unsigned long reestablish_sent_peer_flags;
    unsigned long reestablish_acknowledged_peer_flags;
    unsigned long reestablish_leaving_peer_flags;                           // peers leaving during reestablishment
};

typedef char network_session_host_handoff_size[(sizeof(s_local_state_data_host_handoff) == 48) ? 1 : -1];
typedef char network_session_host_reestablish_size[(sizeof(s_local_state_data_host_reestablish) == 32) ? 1 : -1];

#endif
