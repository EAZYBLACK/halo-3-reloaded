#ifndef NETWORKING_LOGIC_SESSION_TRACKER_CLASS_H
#define NETWORKING_LOGIC_SESSION_TRACKER_CLASS_H
#include "memory/static_arrays.h"
#include "networking/logic/logic_session_tracker_types.h"
#include "networking/logic/logic_session_tracker_unsuitable_reason_types.h"
#include "networking/network_session_tracker_session_status_types.h"
#include "networking/transport/transport_qos_types.h"

class c_matchmaking_quality;

// values of c_session_tracker::m_sort_method
enum e_network_session_tracker_sort_method
{
    _network_session_tracker_sort_none = 0,
    _network_session_tracker_sort_desirability,
    k_network_session_tracker_sort_method_count
};

class c_session_tracker {
public:
    bool initialize(bool verify);
    bool allocate_storage(long sort_method, long expected_qos_data_type, void *matchmaking_quality);
    void release_storage();
    __forceinline long get_session_count() const { return m_session_count; }
    // True once a probe or a full check of this session has come back.
    __forceinline bool session_completed_initial_qos(long tracked_session_index) const {
        const s_session_tracker_session_data *session = &m_session_storage[tracked_session_index];
        bool result = false;
        if (session->qos_received[_transport_qos_type_probe_only] || session->qos_received[_transport_qos_type_default])
            result = true;
        return result;
    }
    void get_session_status(long tracked_session_index, s_network_session_tracker_session_status *status_out);
    bool get_session_data(long tracked_session_index, s_network_session_tracker_session_data *session_data_out);
    void update();
    void clear();
    __forceinline void clear_unsuitable_sessions() {
        m_unsuitable_session_count = 0;
        memset(m_unsuitable_session_storage, 0, m_unsuitable_session_storage_size_bytes);
    }
#if !defined(_XBOX) || defined(__clang__)
    s_session_tracker_session_data *get_tracked_session(long session_index) { return &m_session_storage[session_index]; }
#endif
    bool add_session(const char *session_name, const s_transport_session_description *session_description);
    __forceinline bool mark_session_undesireable(const s_transport_session_description *session_description,
        e_network_session_tracker_session_undesirable_reason reason) {
        long session_index = get_tracked_session_index(&session_description->id);
        bool result = false;
        if (session_index != -1) {
            s_session_tracker_session_data *session = &m_session_storage[session_index];
            mark_tracked_session_undesireable(session, reason);
            result = true;
        }
        return result;
    }
    __forceinline bool mark_session_unsuitable(const s_transport_session_description *session_description,
        e_network_session_tracker_session_unsuitable_reason reason) {
        long session_index = get_tracked_session_index(&session_description->id);
        bool result = false;
        if (session_index != -1) {
            s_session_tracker_session_data *session = &m_session_storage[session_index];
            mark_tracked_session_unsuitable(session, reason);
            result = true;
        }
        return result;
    }
private:
    void mark_tracked_session_unsuitable(s_session_tracker_session_data *session,
        e_network_session_tracker_session_unsuitable_reason reason);
    __forceinline void mark_tracked_session_undesireable(s_session_tracker_session_data *session,
        e_network_session_tracker_session_undesirable_reason reason) {
        if (!session->flags.test(_session_tracker_session_undesirable_bit)) {
            session->flags.set(_session_tracker_session_undesirable_bit, true);
            session->undesirable_reason = reason;
            m_flags.set(_session_tracker_sort_required_bit, true);
        }
    }
    __forceinline void add_session_to_unsuitable_sessions(const s_transport_secure_identifier *session_id) {
        if (!session_is_unsuitable(session_id) && m_unsuitable_session_count < m_unsuitable_session_maximum_count) {
            memcpy(&m_unsuitable_session_storage[m_unsuitable_session_count], session_id, sizeof(*session_id));
            ++m_unsuitable_session_count;
        }
    }
    long get_tracked_session_index(const s_transport_secure_identifier *session_id);
    bool session_is_unsuitable(const s_transport_secure_identifier *session_id);
    void build_qos_target_list(e_transport_qos_type qos_type, long *qos_targets_tracked_session_indices_out,
        long max_tracked_session_indices, long *qos_target_count_out);
    __forceinline void clear_qos_attempt(long qos_attempt_index) {
        s_session_tracker_qos_attempt *attempt = &m_qos_attempts[qos_attempt_index];
        attempt->target_count = 0;
        attempt->attempt_timestamp = 0;
        attempt->qos_index = -1;
        attempt->qos_type = -1;
    }
    bool update_sort_by_desirability();
    void update_qos_send(long qos_attempt_index);
    void update_qos_receive(long qos_attempt_index);
    void update_sessions_for_refresh();
    __forceinline void release_qos_attempt(long qos_attempt_index);
    __forceinline long get_maximum_qos_target_count(e_transport_qos_type qos_type);
    long m_sort_method;
    long m_expected_qos_data_type;
public:
    c_flags_no_init<e_session_tracker_flags,unsigned char,2> m_flags;
private:
    c_matchmaking_quality *m_matchmaking_quality;
    long m_session_count;
    long m_session_storage_size_bytes;
    s_session_tracker_session_data *m_session_storage;
    long m_unsuitable_session_count;
    long m_unsuitable_session_maximum_count;
    long m_unsuitable_session_storage_size_bytes;
    s_transport_secure_identifier *m_unsuitable_session_storage;
    long m_maximum_qos_tasks;
    c_static_array<s_session_tracker_qos_attempt,10> m_qos_attempts;
};

typedef char session_tracker_class_size[(sizeof(void *) != 4 || ((sizeof(c_session_tracker) == 0xd0))) ? 1 : -1];
#endif
