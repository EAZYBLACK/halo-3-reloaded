#ifndef NETWORKING_LOGIC_LOGIC_SESSION_TRACKER_UNSUITABLE_REASON_TYPES_H
#define NETWORKING_LOGIC_LOGIC_SESSION_TRACKER_UNSUITABLE_REASON_TYPES_H

enum e_network_session_tracker_session_unsuitable_reason
{
    _session_unsuitable_reason_none = 0,
    _session_unsuitable_qos_refused = 1,
    _session_unsuitable_qos_unreachable = 2,
    _session_unsuitable_qos_failed_to_get_result = 3,
    _session_unsuitable_qos_payload_empty = 4,
    _session_unsuitable_qos_payload_failed_to_decode = 5,
    _session_unsuitable_qos_payload_wrong_type = 6,
    _session_unsuitable_qos_timeout = 7,
    _session_unsuitable_qos_incompatible_version = 8,
    _session_unsuitable_previously_marked_unsuitable = 9,
    _session_unsuitable_join_failed = 10,
    _session_unsuitable_failed_to_get_session_data = 11
};

#endif // NETWORKING_LOGIC_LOGIC_SESSION_TRACKER_UNSUITABLE_REASON_TYPES_H
