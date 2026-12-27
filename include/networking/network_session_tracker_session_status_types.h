#ifndef NETWORKING_NETWORK_SESSION_TRACKER_SESSION_STATUS_TYPES_H
#define NETWORKING_NETWORK_SESSION_TRACKER_SESSION_STATUS_TYPES_H

// values of s_network_session_tracker_session_status::status
enum e_network_session_tracker_session_status
{
    _tracked_session_status_none = 0,
    _tracked_session_qos_needed,
    _tracked_session_completed_probe_only_qos,
    _tracked_session_completed_full_qos,
    _tracked_session_undesireable,
    _tracked_session_unsuitable,
    k_tracked_session_status_count
};

struct s_network_session_tracker_session_status {
    long status;
    long unsuitable_reason;
    long undesirable_reason;
};

#endif // NETWORKING_NETWORK_SESSION_TRACKER_SESSION_STATUS_TYPES_H
