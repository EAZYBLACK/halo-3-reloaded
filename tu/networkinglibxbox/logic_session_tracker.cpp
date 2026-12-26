#include "networking/logic/network_search_types.h"
// networkinglibxbox/logic_session_tracker.obj: from the records 0x402f68 0x402fd8 0x403068 0x403198 0x403278 0x4032d8 0x403378 0x403448 0x403518 0x403600 0x4036f0 0x403770 0x4037f0 0x4038a0 0x4039b0 0x403b60 0x404028 0x4040f0 0x404160
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "networking/transport/transport_qos_target_types.h"
#include "networking/session_tracker_globals_types.h"
#include "networking/logic/logic_session_tracker.h"
#include "cseries/crt_xdk.h"
#include "networking/logic/logic_session_tracker_unsuitable_reason_types.h"
#include "memory/data_types.h"
#include "memory/static_arrays.h"
#include "cseries/cseries_wrapped.h"
// @address 0x419ee0 ?allocate_storage@c_session_tracker@@QAA_NJJPAX@Z
// @address 0x419fc0 ?release_storage@c_session_tracker@@QAAXXZ
// @address 0x594bc8 ?allocate@c_rockall_heap@@QAAPAXJ@Z
// @address 0x41a260 ?clear@c_session_tracker@@QAAXXZ
// @address 0x41a6f8 ?update_qos_send@c_session_tracker@@AAAXJ@Z
// @address 0x41ad70 ?update_sessions_for_refresh@c_session_tracker@@AAAXXZ
// @address 0x41ae38 ?compare_session_desirability@@YAHPBX0@Z
#include <string.h>
#include "networking/network_game_definitions.h"
#include "networking/network_memory.h"
#include "networking/online/online_guide_xenon.h"
#include "networking/transport/transport_security_types.h"
#include "networking/network_session_tracker_session_status_types.h"
#include "networking/logic/logic_session_tracker_types.h"
#include "networking/logic/matchmaking_desirability_result_types.h"
#include "networking/logic/logic_session_tracker_types.h"
#include "networking/logic/logic_matchmaking_desirability.h"
#include "networking/network_utilities.h"
#include "networking/network_build_identifiers.h"
#include "networking/network_memory_types.h"
#include "networking/logic/life_cycle/life_cycle_globals_types.h"
#include "networking/logic/life_cycle/life_cycle_matchmaking_quality.h"
#include "networking/logic/session_tracker_class.h"

#include "networking/network_configuration.h"
#include "networking/network_configuration_types.h"
#include "networking/transport/transport_qos_types.h"
#include "networking/logic/logic_session_tracker_types.h"
#include "networking/transport/transport_qos.h"
#include "memory/data.h"
#include "memory/data_handle_access.h"
#include "networking/network_time_access.h"
// v_data preserves independent access to the QoS datum array during deletion.
extern "C" {
#include "networking/logic/logic_qos_reply_globals.h"
// @address 0x8e64d8 network_time_globals
// XNetQosRelease uses the transport QoS result layout.
#include "xbox/xnet_services.h"

}
namespace {
#if !defined(_XBOX) || defined(__clang__)
enum { k_tracker_session_capacity = 100 };
#endif
#pragma pack(push, 1)
struct s_xnaddr_secure_address {
    in_addr ina;
    unsigned long ina_online;
    unsigned short port_online;
    unsigned char ab_enet[6];
    unsigned char ab_online[20];
};
#pragma pack(pop)
}

namespace {
__forceinline void session_tracker_qos_delete(long qos_index)
{
    if (transport_qos_globals.initialized) {
        s_transport_qos_attempt *attempt = (s_transport_qos_attempt *)datum_try_and_get_inline(transport_qos_globals.qos_attempt_data, qos_index);
        if (attempt) {
            if (XNetQosRelease(attempt->qos) == 0)
                attempt->qos = 0;
            datum_delete(transport_qos_globals.v_data, qos_index);
        }
    }
}
}

    __forceinline void c_session_tracker::release_qos_attempt(long qos_attempt_index) {
        s_session_tracker_qos_attempt *attempt = &m_qos_attempts[qos_attempt_index];
        if (attempt->qos_index != -1) {
            session_tracker_qos_delete(attempt->qos_index);
            clear_qos_attempt(qos_attempt_index);
        }
    }
    __forceinline long c_session_tracker::get_maximum_qos_target_count(e_transport_qos_type qos_type) {
        long result = 0;
        if (qos_type == _transport_qos_type_probe_only) {
            result = 64;
        } else if (qos_type == _transport_qos_type_default) {
            result = g_network_configuration.maximum_target_sessions_per_default_qos_task;
        }
        return result;
    }

// @address 0x419cb0 ?network_session_tracker_mark_session_unsuitable@@YA_NPBUs_transport_session_description@@W4e_network_session_tracker_session_unsuitable_reason@@@Z
bool network_session_tracker_mark_session_unsuitable(const s_transport_session_description *session_description,
    e_network_session_tracker_session_unsuitable_reason reason)
{
    return session_tracker_globals.session_tracker.mark_session_unsuitable(session_description, reason);
}

// @address 0x419d20 ?network_session_tracker_mark_session_undesirable@@YA_NPBUs_transport_session_description@@W4e_network_session_tracker_session_undesirable_reason@@@Z
bool network_session_tracker_mark_session_undesirable(const s_transport_session_description *session_description,
    e_network_session_tracker_session_undesirable_reason reason)
{
    return session_tracker_globals.session_tracker.mark_session_undesireable(session_description, reason);
}

bool c_session_tracker::initialize(bool verify)
{
    // match: 0x419db0: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    m_sort_method = _network_session_tracker_sort_none;
    m_session_count = 0;
    m_session_storage_size_bytes = 0;
    m_session_storage = 0;
    m_unsuitable_session_count = 0;
    m_unsuitable_session_maximum_count = 0;
    m_unsuitable_session_storage_size_bytes = 0;
    m_unsuitable_session_storage = 0;
    m_maximum_qos_tasks = 0;
    for (long attempt_index = 0; attempt_index < m_qos_attempts.get_count(); ++attempt_index) {
        clear_qos_attempt(attempt_index);
    }
    m_flags.clear();
    return true;
}

bool c_session_tracker::allocate_storage(long sort_method, long expected_qos_data_type, void *matchmaking_quality)
{
    // match: 0x419ee0: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    bool result = false;
    m_sort_method = _network_session_tracker_sort_desirability;
    m_matchmaking_quality = (c_matchmaking_quality *)matchmaking_quality;
    m_expected_qos_data_type = _network_session_qos_status_data_matchmaking;
    m_maximum_qos_tasks = ((g_network_configuration.maximum_qos_tasks > 2
                                       ? g_network_configuration.maximum_qos_tasks
                                       : 2) < 10
            ? (g_network_configuration.maximum_qos_tasks > 2
                      ? g_network_configuration.maximum_qos_tasks
                      : 2)
            : 10);
#if !defined(_XBOX) || defined(__clang__)
    // The pointer in s_transport_qos_result widens each slot on 64-bit hosts.
    m_session_storage_size_bytes = k_tracker_session_capacity * sizeof(*m_session_storage);
#else
    m_session_storage_size_bytes = 0x7f8a0;
#endif
    m_session_storage = (s_session_tracker_session_data *)network_shared_memory_globals.heap->allocate(m_session_storage_size_bytes);
    m_unsuitable_session_maximum_count = g_network_configuration.unsuitable_session_cache_count;
    m_unsuitable_session_storage_size_bytes = m_unsuitable_session_maximum_count * sizeof(s_transport_secure_identifier);
    m_unsuitable_session_storage = (s_transport_secure_identifier *)network_shared_memory_globals.heap->allocate(m_unsuitable_session_storage_size_bytes);
    if (m_session_storage && m_unsuitable_session_storage) {
        m_flags.set(_session_tracker_initialized_bit, true);
        result = true;
    } else {
        release_storage();
    }
    return result;
}

void c_session_tracker::release_storage()
{
    // match: 0x419fc0: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
#if !defined(_XBOX) || defined(__clang__)
    // Retire probes before returning either allocation. Rockall stores its
    // free-list links in the returned payload, so clear() must never follow free.
    for (long i = 0; i < m_qos_attempts.get_count(); ++i)
        release_qos_attempt(i);
#endif
    if (m_session_storage) {
        ::network_heap_free_block((void *)(m_session_storage));
    }
    if (m_unsuitable_session_storage) {
        ::network_heap_free_block((void *)(m_unsuitable_session_storage));
    }
#if defined(_XBOX) && !defined(__clang__)
    clear();
#endif
    initialize(true);
}

void c_session_tracker::get_session_status(long tracked_session_index, s_network_session_tracker_session_status *status_out)
{
    // match: 0x41a020: __restrict on output removes alias reloads across status stores
    s_network_session_tracker_session_status *__restrict output = status_out;
    // match: 0x41a020: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    s_session_tracker_session_data *session = &m_session_storage[tracked_session_index];
    memset(output, 0, sizeof(*output));
    if (session->flags.test(_session_tracker_session_unsuitable_bit)) {
        output->status = _tracked_session_unsuitable;
        output->unsuitable_reason = session->unsuitable_reason;
    } else if (session->flags.test(_session_tracker_session_undesirable_bit)) {
        output->status = _tracked_session_undesireable;
        output->undesirable_reason = session->undesirable_reason;
    } else if (!session->qos_received[_transport_qos_type_probe_only]) {
        output->status = _tracked_session_qos_needed;
    } else if (!session->qos_received[_transport_qos_type_default]) {
        output->status = _tracked_session_completed_probe_only_qos;
    } else {
        output->status = _tracked_session_completed_full_qos;
    }
}

// @address 0x41a0c0 ?get_session_data@c_session_tracker@@QAA_NJPAUs_network_session_tracker_session_data@@@Z
bool c_session_tracker::get_session_data(long tracked_session_index, s_network_session_tracker_session_data *session_data_out)
{
    // match: 0x41a0c0: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    bool result = false;
    s_network_session_tracker_session_status status;
    get_session_status(tracked_session_index, &status);
    if (status.status == _tracked_session_completed_full_qos) {
        s_session_tracker_session_data *session = &m_session_storage[tracked_session_index];
        csstrnzcpy(session_data_out->name, session->name, sizeof(session_data_out->name));
        session_data_out->description = session->description;
        session_data_out->qos_result = session->qos_result;
        session_data_out->status_data = session->qos_data;
        session_data_out->desirability = session->desirability;
        result = true;
    }
    return result;
}

// @address 0x41a190 ?update@c_session_tracker@@QAAXXZ
void c_session_tracker::update()
{
    // match: 0x41a190: value range assumption guides branch lowering
    __assume(this == &session_tracker_globals.session_tracker);
    if (m_flags.test(_session_tracker_initialized_bit)) {
        update_sessions_for_refresh();
        for (long qos_attempt_index = 0; qos_attempt_index < m_maximum_qos_tasks; ++qos_attempt_index) {
            update_qos_receive(qos_attempt_index);
            update_qos_send(qos_attempt_index);
        }
        if (m_flags.test(_session_tracker_sort_required_bit)) {
            bool sorted = false;
            switch (m_sort_method) {
            case _network_session_tracker_sort_none:
                sorted = true;
                break;
            case _network_session_tracker_sort_desirability:
                sorted = update_sort_by_desirability();
                break;
            }
            if (sorted) {
                m_flags.set(_session_tracker_sort_required_bit, false);
            }
        }
    }
}

void c_session_tracker::clear()
{
    // match: 0x41a260: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    for (long qos_attempt_index = 0; qos_attempt_index < m_qos_attempts.get_count(); ++qos_attempt_index) {
        release_qos_attempt(qos_attempt_index);
    }
    m_session_count = 0;
#if !defined(_XBOX) || defined(__clang__)
    if (!m_session_storage)
        return;
#endif
    memset(m_session_storage, 0, m_session_storage_size_bytes);
}

bool c_session_tracker::add_session(const char *session_name, const s_transport_session_description *session_description)
{
    // match: 0x41a348: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    bool result = false;
#if !defined(_XBOX) || defined(__clang__)
    if (m_session_storage && m_session_count < k_tracker_session_capacity) {
#else
    if (m_session_count < 100) {
#endif
        s_session_tracker_session_data *tracked_session = &m_session_storage[m_session_count];
        memset(tracked_session, 0, sizeof(*tracked_session));
        csstrnzcpy(tracked_session->name, session_name, sizeof(tracked_session->name));
        tracked_session->description = *session_description;
        tracked_session->insertion_index = m_session_count;
        tracked_session->qos_attempt_index = -1;
        tracked_session->qos_attempt_target_index = -1;
        tracked_session->flags.set(_session_tracker_session_unsuitable_bit,
            session_is_unsuitable(&session_description->id));
        if (tracked_session->flags.test(_session_tracker_session_unsuitable_bit)) {
            tracked_session->unsuitable_reason = _session_unsuitable_previously_marked_unsuitable;
        }
        tracked_session->flags.set(_session_tracker_session_valid_bit, true);
        ++m_session_count;
    }
    return result;
}

long c_session_tracker::get_tracked_session_index(const s_transport_secure_identifier *session_id)
{
    // match: 0x41a438: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    long result = -1;
    for (long index = 0; index < m_session_count; ++index) {
        s_session_tracker_session_data *session = &m_session_storage[index];
        if (memcmp(&m_session_storage[index].secure_identifier, session_id, sizeof(*session_id)) == 0) {
            result = index;
            break;
        } else {
            continue;
        }
    }
    return result;
}

bool c_session_tracker::session_is_unsuitable(const s_transport_secure_identifier *session_id)
{
    // match: 0x41a4b8: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    bool result = false;
    for (long index = 0; index < m_unsuitable_session_count; ++index) {
        if (memcmp(&m_unsuitable_session_storage[index], session_id, sizeof(*session_id)) == 0) {
            result = true;
            break;
        } else {
            continue;
        }
    }
    return result;
}

void c_session_tracker::mark_tracked_session_unsuitable(s_session_tracker_session_data *session,
    e_network_session_tracker_session_unsuitable_reason reason)
{
    // match: 0x41a538: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    if (!session->flags.test(_session_tracker_session_unsuitable_bit)) {
        add_session_to_unsuitable_sessions(&session->secure_identifier);
        session->flags.set(_session_tracker_session_unsuitable_bit, true);
        session->unsuitable_reason = reason;
        m_flags.set(_session_tracker_sort_required_bit, true);
    }
}

void c_session_tracker::build_qos_target_list(e_transport_qos_type qos_type,
    long *qos_targets_tracked_session_indices_out, long max_tracked_session_indices, long *qos_target_count_out)
{
    // match: 0x41a5e8: __restrict on targets removes alias reloads in target fill loop
    long *__restrict targets = qos_targets_tracked_session_indices_out;
    // match: 0x41a5e8: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    // match: 0x41a5e8: fixes max_tracked_session_indices bound so c2 folds count checks
    __assume(max_tracked_session_indices == 64);
    long maximum_qos_target_count = get_maximum_qos_target_count(qos_type);
    long count = 0;
    for (long index = 0; index < m_session_count; ++index) {
        s_session_tracker_session_data *session = &m_session_storage[index];
        if (session->qos_attempt_index == -1 && !session->flags.test(_session_tracker_session_unsuitable_bit)
            && !session->flags.test(_session_tracker_session_undesirable_bit)) {
            bool add_target = false;
            if (count < maximum_qos_target_count && count < max_tracked_session_indices) {
                if (!session->qos_received[qos_type]) {
                    add_target = true;
                }
                if (qos_type == _transport_qos_type_default) {
                    if (session->flags.test(_session_tracker_session_refresh_bit)) {
                        add_target = true;
                    }
                    add_target = add_target && session->qos_received[_transport_qos_type_probe_only];
                }
                if (add_target) {
                    targets[count] = index;
                    ++count;
                }
                continue;
            } else {
                break;
            }
        } else {
            continue;
        }
    }
    *qos_target_count_out = count;
}

void c_session_tracker::update_qos_send(long qos_attempt_index)
{
    // match: 0x41a6f8: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    s_session_tracker_qos_attempt *qos_attempt = &m_qos_attempts[qos_attempt_index];
    if (qos_attempt->qos_index == -1) {
        long qos_target_indices[64];
        long qos_target_count = 0;
        e_transport_qos_type qos_type = _transport_qos_type_probe_only;
        build_qos_target_list(_transport_qos_type_probe_only, qos_target_indices, 64, &qos_target_count);
        if (qos_target_count == 0) {
            build_qos_target_list(_transport_qos_type_default, qos_target_indices, 64, &qos_target_count);
            qos_type = _transport_qos_type_default;
        }
        if (qos_target_count > 0) {
            s_transport_qos_target qos_targets[64];
            for (long target_index = 0; target_index < qos_target_count; ++target_index) {
                long qos_target_index = qos_target_indices[target_index];
                s_session_tracker_session_data *session = &m_session_storage[qos_target_index];
                qos_targets[target_index].id = session->description.id;
                memcpy(&qos_targets[target_index].key, &session->description.key, sizeof(qos_targets[target_index].key));
                memcpy(&qos_targets[target_index].address, &session->description.host_address, sizeof(qos_targets[target_index].address));
            }
            qos_attempt->qos_index = transport_qos_target_new(qos_type, qos_target_count, qos_targets,
                g_network_configuration.qos_bps);
            if (qos_attempt->qos_index != -1) {
                for (long target_index = 0; target_index < qos_target_count; ++target_index) {
                    long qos_target_index = qos_target_indices[target_index];
                    s_session_tracker_session_data *session = &m_session_storage[qos_target_index];
                    session->qos_attempt_index = qos_attempt_index;
                    session->qos_attempt_target_index = target_index;
                    session->qos_target_status = _transport_qos_target_status_pending;
                }
                qos_attempt->target_count = qos_target_count;
                qos_attempt->attempt_timestamp = network_time_get();
                qos_attempt->qos_type = qos_type;
            }
        }
    }
}

void c_matchmaking_quality::set_matchmaking_quality_address_from_secure_address(
    const s_transport_secure_address *secure_address,
    s_matchmaking_quality_address *matchmaking_quality_address_out)
{
    const s_xnaddr_secure_address *xnaddr = (const s_xnaddr_secure_address *)secure_address;
    matchmaking_quality_address_out->ina = xnaddr->ina;
    matchmaking_quality_address_out->inaOnline = xnaddr->ina_online;
    matchmaking_quality_address_out->wPortOnline = xnaddr->port_online;
    memcpy(matchmaking_quality_address_out->abOnline, xnaddr->ab_online, sizeof(matchmaking_quality_address_out->abOnline));
}

void c_matchmaking_quality::add_qos_result(
    const s_transport_session_description *session_description,
    const s_transport_qos_result *qos_result)
{
    if (m_qos_sample_count < m_qos_samples.get_count()) {
        s_matchmaking_quality_qos_sample *sample = &m_qos_samples[m_qos_sample_count];
        set_matchmaking_quality_address_from_secure_address(&session_description->host_address, &sample->address);
        sample->qos_result = *qos_result;
        ++m_qos_sample_count;
    }
}

// @address 0x41a8a8 ?update_qos_receive@c_session_tracker@@AAAXJ@Z
void c_session_tracker::update_qos_receive(long qos_attempt_index)
{
    // match: 0x41a8a8: value range assumption guides branch lowering
    __assume(this == &session_tracker_globals.session_tracker);
    s_session_tracker_qos_attempt *qos_attempt = &m_qos_attempts[qos_attempt_index];
    if (qos_attempt->qos_index != -1) {
        bool complete = transport_qos_is_complete(qos_attempt->qos_index);
        for (long session_index = 0; session_index < m_session_count; ++session_index) {
            s_session_tracker_session_data *tracked_session = &m_session_storage[session_index];
            if (tracked_session->qos_attempt_index == qos_attempt_index) {
                e_transport_qos_target_status target_status = transport_qos_get_target_status(
                    qos_attempt->qos_index, tracked_session->qos_attempt_target_index);
                if (target_status != tracked_session->qos_target_status) {
                    bool finished = true;
                    tracked_session->qos_target_status = target_status;
                    switch (target_status) {
                    case _transport_qos_target_status_pending:
                    case _transport_qos_target_status_in_progress_wait:
                    case _transport_qos_target_status_in_progress_partial:
                        finished = false;
                        break;
                    case _transport_qos_target_status_refused:
                        mark_tracked_session_unsuitable(tracked_session, _session_unsuitable_qos_refused);
                        break;
                    case _transport_qos_target_status_unreachable:
                        mark_tracked_session_unsuitable(tracked_session, _session_unsuitable_qos_unreachable);
                        break;
                    case _transport_qos_target_status_succeeded: {
                        bool got_result = transport_qos_get_result(
                            qos_attempt->qos_index, tracked_session->qos_attempt_target_index,
                            &tracked_session->qos_result);
                        if (!got_result) {
                            mark_tracked_session_unsuitable(tracked_session, _session_unsuitable_qos_failed_to_get_result);
                        } else if (tracked_session->qos_result.data_block_size == 0) {
                            mark_tracked_session_unsuitable(tracked_session, _session_unsuitable_qos_payload_empty);
                        } else {
                            s_network_squad_status_data status_data;
                            if (network_session_qos_status_decode_from_block(tracked_session->qos_result.data_block_size,
                                    tracked_session->qos_result.data_block, &status_data)) {
                                if (network_build_is_compatible(
                                        status_data.header.executable_type, status_data.header.executable_version,
                                        status_data.header.compatible_version)) {
                                    if (m_expected_qos_data_type == status_data.session_mode) {
                                        if (m_matchmaking_quality != 0
                                            && qos_attempt->qos_type == _transport_qos_type_default
                                            && !(tracked_session->flags.m_storage & (1 << _session_tracker_session_refresh_bit))) {
                                            m_matchmaking_quality->add_qos_result(
                                                &tracked_session->description,
                                                &tracked_session->qos_result);
                                        }
                                        memcpy(&tracked_session->qos_data, &status_data, sizeof(tracked_session->qos_data));
                                        tracked_session->flags.set(_session_tracker_session_refresh_bit, false);
                                        tracked_session->status_data_timestamp = network_time_get();
                                        tracked_session->qos_received[qos_attempt->qos_type] = 1;
                                    } else {
                                        mark_tracked_session_unsuitable(tracked_session,
                                            _session_unsuitable_qos_payload_wrong_type);
                                    }
                                } else {
                                    mark_tracked_session_unsuitable(tracked_session,
                                        _session_unsuitable_qos_incompatible_version);
                                }
                            } else {
                                mark_tracked_session_unsuitable(tracked_session,
                                    _session_unsuitable_qos_payload_failed_to_decode);
                            }
                            tracked_session->qos_result.data_block_size = 0;
                            tracked_session->qos_result.data_block = 0;
                            m_flags.set(_session_tracker_sort_required_bit, true);
                        }
                        break;
                    }
                    default:
                        // match: 0x41a8a8: unreachable hint omits dead branch check
                        __assume(0);
                    }
                    if (finished) {
                        tracked_session->qos_attempt_index = -1;
                        tracked_session->qos_attempt_target_index = -1;
                    }
                }
            }
        }
        bool timed_out = false;
        if (!complete && qos_attempt->qos_type == _transport_qos_type_default
            && network_time_since_inline(qos_attempt->attempt_timestamp) > g_network_configuration.full_qos_timeout_msec) {
            timed_out = true;
        }
        if (complete || timed_out) {
            for (long session_index = 0; session_index < m_session_count; ++session_index) {
                s_session_tracker_session_data *tracked_session = &m_session_storage[session_index];
                if (tracked_session->qos_attempt_index == qos_attempt_index
                    && !(tracked_session->flags.m_storage & (1 << _session_tracker_session_unsuitable_bit))
                    && !(tracked_session->flags.m_storage & (1 << _session_tracker_session_undesirable_bit))) {
                    if (timed_out) {
                        mark_tracked_session_unsuitable(tracked_session, _session_unsuitable_qos_timeout);
                    }
                    tracked_session->qos_attempt_index = -1;
                    tracked_session->qos_attempt_target_index = -1;
                }
            }
            release_qos_attempt(qos_attempt_index);
        }
    }
}

void c_session_tracker::update_sessions_for_refresh()
{
    // match: 0x41ad70: pins this to session_tracker_globals for direct global addressing
    __assume(this == &session_tracker_globals.session_tracker);
    for (long session_index = 0; session_index < m_session_count; ++session_index) {
        s_session_tracker_session_data *session = &m_session_storage[session_index];
        if (session->qos_received[_transport_qos_type_default]
            && !session->flags.test(_session_tracker_session_unsuitable_bit)
            && !session->flags.test(_session_tracker_session_undesirable_bit)
            && !session->flags.test(_session_tracker_session_refresh_bit)
            && network_time_since_inline(session->status_data_timestamp) > g_network_configuration.default_qos_refresh_interval_msec)
            {
            session->flags.set(_session_tracker_session_refresh_bit, true);
        }
    }
}

int compare_session_desirability(const void *element_1, const void *element_2)
{
    const s_session_tracker_session_data *session_a = (const s_session_tracker_session_data *)element_1;
    const s_session_tracker_session_data *session_b = (const s_session_tracker_session_data *)element_2;
    int result;
    if (!session_a->desirability_valid && !session_b->desirability_valid) {
        result = 0;
    } else if (session_a->desirability_valid && !session_b->desirability_valid) {
        result = -1;
    } else if (!session_a->desirability_valid && session_b->desirability_valid) {
        result = 1;
    } else if (session_a->desirability == session_b->desirability) {
        result = 0;
    } else if (session_a->desirability > session_b->desirability) {
        result = -1;
    } else {
        result = 1;
    }
    return result;
}

// @address 0x41aea8 ?update_sort_by_desirability@c_session_tracker@@AAA_NXZ
bool c_session_tracker::update_sort_by_desirability()
{
    bool result = false;
    bool have_search_properties = false;
    long computed_desirability[1];
    s_network_session_tracker_session_status session_status;
    s_matchmaking_search_party_properties search_party_properties;
    if (g_network_life_cycle_globals.initialized) {
        int mode = g_network_life_cycle_globals.manager.m_current_state;
        if (mode != _life_cycle_state_matchmaking_find_match) {
            if (mode == _life_cycle_state_matchmaking_find_and_assemble_match) {
                have_search_properties = g_network_life_cycle_globals.life_cycle_state_handler_matchmaking_find_and_assemble_match
                    .get_search_party_properties(&search_party_properties);
            }
        } else {
            have_search_properties = g_network_life_cycle_globals.life_cycle_state_handler_matchmaking_find_match
                .get_search_party_properties(&search_party_properties);
        }
    }
    if (have_search_properties) {
        int i = 0;
        result = _matchmaking_desirability_temporarily_undesirable;
        for (; i < m_session_count; i++) {
            s_session_tracker_session_data *session = &m_session_storage[i];
            get_session_status(i, &session_status);
            int type = (int)session_status.status;
            session->desirability_valid = false;
            if (type == _tracked_session_completed_probe_only_qos || type == _tracked_session_completed_full_qos) {
                long connection_latency;
                computed_desirability[0] = 0;
                connection_latency = 0;
                if (type == _tracked_session_completed_full_qos) {
                    connection_latency = session->qos_result.ping_msec_median;
                }
                search_party_properties.connection_latency_ms = connection_latency;
                if (network_matchmaking_compute_session_desirability(
                        &session->qos_data.matchmaking.gather_party_properties,
                        &search_party_properties, computed_desirability) == _matchmaking_desirability_desirable) {
                    long value = computed_desirability[0];
                    session->desirability_valid = true;
                    session->desirability = value;
                }
            }
        }
        qsort(m_session_storage, (unsigned int)m_session_count,
            sizeof(s_session_tracker_session_data), compare_session_desirability);
    }
    return result;
}

// @address 0x83125398 ?session_tracker_globals@@3Us_session_tracker_globals@@A
s_session_tracker_globals session_tracker_globals;
