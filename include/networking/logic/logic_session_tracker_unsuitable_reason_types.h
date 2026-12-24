#ifndef NETWORKING_LOGIC_LOGIC_SESSION_TRACKER_UNSUITABLE_REASON_TYPES_H
#define NETWORKING_LOGIC_LOGIC_SESSION_TRACKER_UNSUITABLE_REASON_TYPES_H

enum e_network_session_tracker_session_unsuitable_reason
{
    _session_unsuitable_none = 0,
    _session_unsuitable_qos_refused = 1,
    _session_unsuitable_qos_unreachable = 2,
    _session_unsuitable_qos_result_failed = 3,
    _session_unsuitable_qos_payload_empty = 4,
    _session_unsuitable_qos_decode_failed = 5,
    _session_unsuitable_qos_payload_wrong_type = 6,
    _session_unsuitable_qos_timed_out = 7,
    _session_unsuitable_qos_version_incompatible = 8,
    _session_previously_unsuitable = 9,
    _session_unsuitable_join_failed = 10,
    _session_unsuitable_failed_to_get_session_data = 11
};

#endif // NETWORKING_LOGIC_LOGIC_SESSION_TRACKER_UNSUITABLE_REASON_TYPES_H
