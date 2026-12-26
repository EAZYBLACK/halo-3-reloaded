#ifndef NETWORKING_SESSION_NETWORK_SESSION_PARAMETER_OBSERVER_H
#define NETWORKING_SESSION_NETWORK_SESSION_PARAMETER_OBSERVER_H
#include "networking/delivery/network_channel.h"
#include "networking/transport/transport_security_types.h"
#include "networking/network_observer_owner_types.h"
#include "networking/observer_state_types.h"
#include "networking/messages/network_message_type_collection.h"
#include "networking/session/network_observer_configuration.h"
#include "networking/network_statistics.h"
#include "networking/logic/network_bandwidth_globals.h"
#include "networking/transport/transport_qos_types.h"
#include "networking/logic/network_quality_statistics_types.h"
#include "cseries/crt_xdk.h"
#include <string.h>
#include <stddef.h>
#include "networking/transport/transport_unique_identifier_types.h"
#include "cseries/cseries.h"
class c_network_channel_owner;
class c_network_observer_owner;
class c_network_link;
class c_network_message_gateway;
class c_network_message_handler;
class c_network_message_type_collection;
struct s_network_message_connect_request;


// Why a connection lost speed; indexes s_channel_observer::bandwidth_event_counters.
enum e_observer_bandwidth_event
{
    _observer_bandwidth_event_none = 0,
    _observer_bandwidth_event_disconnection,
    _observer_bandwidth_event_interruption,
    _observer_bandwidth_event_constriction,
    _observer_bandwidth_event_limitation,
    k_observer_bandwidth_event_count
};

// values of c_network_observer::m_probe_state
enum e_observer_probe_state
{
    _observer_probe_state_none = 0,
    _observer_probe_state_start,
    _observer_probe_state_probe,
    _observer_probe_state_settle,
    _observer_probe_state_recover,
    _observer_probe_state_throttle,
    k_observer_probe_state_count
};

class c_network_observer
{
public:
    // bits of c_network_observer::s_channel_observer::flags, c_network_observer::s_channel_observer::owner_flags
    enum e_observer_flags
    {
        _observer_initiate_connection_bit = 0,
        _observer_owners_connected_bit,
        _observer_ever_connected_bit,
        _observer_qos_complete_bit,
        _observer_qos_successful_bit,
        _observer_use_new_security_bit
    };

    c_network_observer();
    struct s_channel_observer;
    __forceinline bool get_simple_status(long observer_index, long *current_rtt_msec, float *current_packet_rate, long *current_throughput_bps, long *current_packet_loss_percentage)
    {
        bool result = false;
        if (observer_index >= 0 && observer_index < 32) {
            s_channel_observer *observer = &m_channel_observers[observer_index];
            if (observer->is_established() && observer->is_connected() && observer->get_latency_threshold() != -1) {
                *current_rtt_msec = observer->get_rtt();
                *current_packet_rate = observer->get_packet_rate();
                *current_throughput_bps = observer->get_bandwidth();
                *current_packet_loss_percentage = (long)(observer->packet_loss_statistics.average_values_in_window() * 100.0f);
                result = true;
            }
        }
        return result;
    }

    friend class c_network_session;
    friend class c_network_session_membership;
    friend class c_simulation_view;
    friend void network_memory_recreate_channels();
    __forceinline void destroy_channels();
    __forceinline c_network_channel *channel_iterate(const c_network_channel *channel);
    __forceinline s_network_quality_statistics *quality_statistics_get()
    {
        return &m_quality_statistics;
    }
    __forceinline void notify_channel_packet_received(c_network_channel *channel, long bytes_on_wire);
    __forceinline void notify_channel_packet_sent(c_network_channel *channel, long size_on_wire, long game_bits, long filler_bits, long voice_bytes);
    __forceinline void observer_channel_release(e_network_observer_owner owner_type, long observer_index)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        observer->owner_flags &= ~(1 << owner_type);
    }
    __forceinline void observer_clear_security_flags()
    {
        for (long i = 0; i < 32; ++i)
            m_channel_observers[i].flags &= ~FLAG(_observer_use_new_security_bit);
    }
    __forceinline c_network_channel *observer_channel_get_network_channel(e_network_observer_owner owner_type, long observer_channel_index)
    {
        return &m_channel_observers[observer_channel_index].channel;
    }
    __forceinline void destroy_observer()
    {
        for (long observer_index = 0; observer_index < 32; ++observer_index)
            if (m_channel_observers[observer_index].state)
                release_observer(observer_index);
        for (long owner_index = 0; owner_index < 4; ++owner_index)
        {
            m_owners[owner_index].owner = 0;
            m_owners[owner_index].managed_session_index = -1;
        }
        m_configuration = 0;
        m_message_types = 0;
        m_link = 0;
    }
    __forceinline void register_owner(e_network_observer_owner owner_type, c_network_channel_owner *owner)
    {
        m_owners[owner_type].owner = (c_network_observer_owner *)owner;
        m_owners[owner_type].managed_session_index = -1;
    }
    __forceinline void update_owner(e_network_observer_owner owner_type, long managed_session_index)
    {
        m_owners[owner_type].managed_session_index = managed_session_index;
    }
    s_channel_observer *get_observer(e_network_observer_owner owner_type, long observer_index)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        return observer;
    }
    bool observer_channel_connected(e_network_observer_owner owner_type, long observer_index) const
    {
        return get_observer(owner_type, observer_index)->state == _observer_state_connected;
    }
    __forceinline bool observer_channel_dead(e_network_observer_owner owner_type, long observer_index) const
    {
        return m_channel_observers[observer_index].state == _observer_state_dead;
    }
    void quality_statistics_notify_peer_left_gracefully(e_network_observer_owner owner_type, long observer_index); // TU2 0x3f1fd8
    __forceinline void observer_channel_set_observer_is_bad_client(long observer_channel_index, bool ignored)
    {
        m_channel_observers[observer_channel_index].is_bad_client = ignored;
    }
    __forceinline void observer_channel_set_peer_properties(long observer_channel_index, long downstream_bandwidth_bps, long upstream_bandwidth_bps)
    {
        s_channel_observer *channel_observer = &m_channel_observers[observer_channel_index];
        channel_observer->remote_machine_upstream_bandwidth_bps = upstream_bandwidth_bps;
        channel_observer->remote_machine_downstream_bandwidth_bps = downstream_bandwidth_bps;
    }
    __forceinline void observer_channel_set_waiting_on_backlog(long index, long type)
    {
        s_channel_observer *observer = &m_channel_observers[index];
        if (observer->channel.get_state() == _network_channel_state_connected)
        {
            unsigned __int64 waiting = observer->message_backlog_mask;
            if ((waiting & (1ui64 << type)) == 0)
                observer->message_backlog_mask = waiting | (1ui64 << type);
        }
    }
    void observer_channel_set_waiting_on_backlog(e_network_observer_owner owner_type, long observer_index, e_network_message_type message_type)
    {
        s_channel_observer *observer = get_observer(owner_type, observer_index);
        c_network_channel *channel = &observer->channel;
        if (channel->connected())
        {
            if (!(observer->message_backlog_mask & (1i64 << message_type)))
                observer->message_backlog_mask |= (1i64 << message_type);
        }
    }
    struct s_stream_parameters
    {
        bool active;
        bool is_load_bearing;
        bool is_simulation;
        bool is_simulation_authority;
        bool is_simulation_client;
        bool is_synchronous;
        bool is_synchronous_joining;
        bool saturate_stream;
        long current_bandwidth_bps;
        float current_packet_rate;
        bool current_packet_rate_limiting;
        bool period_bandwidth_restricted;
        long period_transmission_bytes;
        long period_throughput_bytes;
        long period_minimum_average_rtt_msec;
        long period_maximum_average_rtt_msec;
        long period_minimum_lost_packet_rate;
        long period_maximum_lost_packet_rate;
        long period_start_average_rtt_msec;
        long mini_period_initial_rtt_msec;
        long mini_period_initial_lost_packet_rate;
        long mini_period_delivered_packet_count;
        long mini_period_lost_packet_count;
        long mini_period_maximum_average_rtt;
        long mini_period_maximum_average_rtt_fast_deviation;
        long mini_period_last_maximum_average_rtt;
        long mini_period_bits_transmitted_game;
        long mini_period_bits_transmitted_fill;
        long mini_period_bits_transmitted_voice;
        long packet_data_game_ratio;
        long packet_data_fill_ratio;
        long packet_data_voice_ratio;
        long average_lost_packet_rate_unshifted;
        long average_lost_packet_rate;
        long average_lost_packet_rate_deviation;
        bool recent_period_bandwidth_restricted;
        long recent_period_transmission_bps;
        long recent_period_throughput_bps;
        long probe_maximum_rtt_msec;
        long related_probe_maximum_rtt_msec;
        long congest_at_rtt_msec;
        long congest_at_lost_packet_rate;
        bool congest_at_rtt_locked;
        long last_known_good_lost_packet_rate;
        long last_known_good_lost_packet_rate_deviation;
        long last_known_good_lost_packet_rate_bandwidth_bps;
        unsigned char has_completed_initial_probe;
        bool has_set_initial_bandwidth;
        long overprobe_bps;
        long allocated_bandwidth_bps;
        long maximum_bandwidth_bps;
        long maximum_bandwidth_find_duplicate_count;
        unsigned long time_to_grow_bandwidth_base;
        long time_to_grow_bandwidth_delta;
        long packet_loss_spike_count;
        long upstream_bandwidth_failures;
        long downstream_bandwidth_failures;
        long latency_failures;
        long packet_loss_failures;
        long packet_loss_spike_failures;
        long consecutive_probe_failures;
        long consecutive_probe_successes;
        long consecutive_congested_bandwidth_throttles;
        long probe_previous_bandwidth;
        bool stream_requires_more_bandwidth;
    };
    struct s_channel_observer
    {
        __forceinline bool is_established() const { return state != _observer_state_none; }
        __forceinline bool is_connected() const { return stream.active; }
        __forceinline long get_latency_threshold() const { return stream.congest_at_rtt_msec; }
        __forceinline long get_rtt() const { return average_rtt_msec; }
        __forceinline float get_packet_rate() const { return stream.current_packet_rate; }
        __forceinline long get_bandwidth() const { return stream.recent_period_throughput_bps; }
        c_network_channel channel;
        e_observer_state state;
        unsigned long state_entry_timestamp;
        unsigned char flags;
        unsigned char owner_flags;
        short connection_attempts;
        unsigned long owner_connection_identifier;
        s_transport_secure_address remote_secure_address;
        unsigned long secure_connection_discarded_owner_mask;
        long secure_connection_owner;
        transport_address secure_connection_address;
        unsigned long last_acknowledgement_timestamp;
        long average_rtt_msec;
        long average_rtt_fast_deviation_msec;
        long average_rtt_deviation_msec;
        long average_rtt_interval_msec;
        long current_timeout_msec;
        bool is_bad_client;
        long remote_machine_upstream_bandwidth_bps;
        long remote_machine_downstream_bandwidth_bps;
        long qos_attempt_index;
        s_transport_qos_result qos_result;
        unsigned long last_inactive_timestamp;
        unsigned long undesired_connection_timestamp;
        unsigned long undesired_connection_empty_timestamp;
        c_network_time_statistics received_bytes_statistics;
        c_network_time_statistics transmitted_bytes_statistics;
        c_network_time_statistics acknowledged_bytes_statistics;
        c_network_window_statistics packet_loss_statistics;
        c_network_window_statistics packet_warning_statistics;
        long bandwidth_monitor_interval_count;
        long bandwidth_monitor_period_count;
        long bandwidth_monitor_throughput_minimum_bps;
        long bandwidth_monitor_throughput_maximum_bps;
        long bandwidth_monitor_previous_maximum_bps;
        long bandwidth_event_counters[k_observer_bandwidth_event_count];
        unsigned long last_packet_slot_timestamp;
        s_stream_parameters stream;
        bool badness_reported_connectivity;
        bool badness_reported_squad_host;
        bool badness_reported_squad_client;
        bool badness_reported_group_host;
        bool badness_reported_group_client;
        bool badness_was_ever_game_squad_host;
        bool badness_was_ever_game_squad_client;
        bool badness_was_ever_game_group_host;
        bool badness_was_ever_game_group_client;
        unsigned __int64 message_backlog_mask;
    };
    const s_channel_observer *get_observer(e_network_observer_owner owner_type, long observer_index) const
    {
        const s_channel_observer *observer = &m_channel_observers[observer_index];
        return observer;
    }
    __forceinline long observer_channel_find_by_machine_identifier(e_network_observer_owner owner_type, const s_transport_unique_identifier *identifier) const;
    __forceinline const c_network_channel *observer_channel_get_network_channel(e_network_observer_owner owner_type, long observer_channel_index) const
    {
        return &m_channel_observers[observer_channel_index].channel;
    }
    friend long network_observer_stream_balance_set_observer_bandwidth(c_network_observer *, long, long, long, long, long, const char *);
    friend long network_observer_stream_balance_all_stream_bandwidth(c_network_observer *observer, long total_bandwidth_bps, long stable_bandwidth_bps, bool stable,
        bool voice, long stream_count, long host_count, long client_count, unsigned long growing_mask, long requiring_count);
    static bool initialize_observer(c_network_observer *observer, c_network_link *link, c_network_message_type_collection *message_types,
        c_network_message_gateway *message_gateway, c_network_message_handler *message_handler,
        const s_observer_configuration *configuration);
    void set_online_network_environment(bool online_network_environment) { m_online_network_environment = online_network_environment; }
    void reset_bandwidth();
    static void monitor(c_network_observer *observer);
    void observer_channel_initiate_connection(e_network_observer_owner owner_type, long observer_index);
    void observer_channel_send_message(e_network_observer_owner owner_type, long observer_channel_index, bool out_of_band,
        e_network_message_type message_type, long message_size, const void *message_payload);
    long observer_channel_find_by_network_channel(e_network_observer_owner owner_type, c_network_channel *channel) const;
    static bool voice_data_available(long observer_index, bool potentially_available, long *voice_bytes_available);
    void quality_statistics_get_ratings(long *out_connectivity_badness_rating, long *out_host_badness_rating, long *out_client_badness_rating);
    bool observer_channel_backlogged(e_network_observer_owner owner_type, long observer_index, e_network_message_type message_type) const;
    bool observer_channel_currently_alive(e_network_observer_owner owner_type, long observer_index) const;
    void handle_packet_event(c_network_channel *channel, e_network_packet_event packet_event, long sequence_number, long packet_size_bytes,
        long round_trip_msec);
    void handle_connect_request(const transport_address *address, const s_network_message_connect_request *request);
    bool channel_should_send_packet(c_network_channel *channel, bool immediate_data_available, bool delay_safe_data_available, bool data_requires_acknowledgement,
        bool *out_send_sequenced_packet, bool *out_force_fill_packet, long *out_game_data_size_bytes, long *out_voice_data_size_bytes,
        long voice_data_buffer_size, void *voice_data_buffer);

private:
    void clear_observer(long observer_index)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        memset(observer, 0, sizeof(*observer));
        new (&observer->channel) c_network_channel;
        observer->qos_attempt_index = -1;
    }
    long find_observer_index_by_observer(const s_channel_observer *observer) const { return observer - m_channel_observers; }
    bool observer_desires_heartbeat(long observer_index) const;
    void stream_packet_bandwidth_restricted(long observer_index) { m_channel_observers[observer_index].stream.period_bandwidth_restricted = true; }
    long voice_data_build(long observer_index, long max_size, void *voice_data_buffer) const;
    void stream_update();
    void stream_probe_overhead(long observer_index, long *overhead) const;
    void stream_backoff_update(long observer_index, long backoff_tolerance_bps, long maximum_backoff_level, long backoff_time);
    long stream_get_current_latency_threshold(long observer_index, bool growing) const;
    void update_observer_secure_state(long observer_index);
    void update_observer_connection_state(long observer_index);
    void update_observer_connection_initiation(long observer_index);
    bool acquire_secure_connection(long observer_index);
    bool build_secure_connection(e_network_observer_owner owner_type, bool use_new_security_key, const s_transport_secure_address *remote_secure_address,
        transport_address *secure_connection_address) const;
    e_transport_secure_connection get_secure_connection_status(long observer_index) const;
    float packet_rate_maximum() const { return 30.0f; }
    float packet_rate_get_maximum_given_bandwidth_bps(long bandwidth_bps, bool is_simulation, bool is_client) const;
    void quality_statistics_notify_established_connectivity(long observer_index, bool connected);
    s_channel_observer *find_observer_by_channel(const c_network_channel *channel)
    {
        s_channel_observer *observer = (s_channel_observer *)channel;
        return observer;
    }
    const s_channel_observer *find_observer_by_channel(const c_network_channel *channel) const
    {
        const s_channel_observer *observer = (const s_channel_observer *)channel;
        return observer;
    }
    bool packet_rate_is_limiting(float packet_rate, bool is_load_bearing, bool is_simulation, bool is_client) const
    {
        float maximum_packet_rate = packet_rate_maximum();
        float limiting_packet_rate = maximum_packet_rate * m_configuration->desired_minimum_packet_rate_multiplier;
        bool limiting = false;
        if (is_load_bearing && packet_rate + 0.0001f < limiting_packet_rate)
            limiting = true;
        if (is_simulation)
        {
            if (is_client)
                maximum_packet_rate = maximum_packet_rate / 2.0f;
            if (packet_rate + 0.0001f < maximum_packet_rate)
                limiting = true;
        }
        return limiting;
    }
    __forceinline void stream_set_parameters(long observer_index, long bandwidth_bps, float packet_rate)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        long minimum_bandwidth_bps = m_configuration->stream_minimum_bps;
        long stream_bandwidth_bps = bandwidth_bps;
        if (bandwidth_bps <= minimum_bandwidth_bps)
            stream_bandwidth_bps = minimum_bandwidth_bps;
        bool limiting = packet_rate_is_limiting(packet_rate, observer->stream.is_load_bearing, observer->stream.is_simulation, observer->stream.is_simulation_client);
        observer->stream.current_bandwidth_bps = stream_bandwidth_bps;
        observer->stream.current_packet_rate = packet_rate;
        observer->stream.current_packet_rate_limiting = limiting;
    }
    bool stream_check_stream_channel_connections(bool *out_reset_streams);
    __forceinline void stream_dispose(long observer_index, bool disconnected, const char *reason);
    __forceinline void stream_report_bad(long observer_index, const char *reason)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        if (observer->stream.active && observer->stream.is_simulation)
            quality_statistics_report_badness(observer_index, true, reason);
    }
    void release_observer(long observer_index);
    long allocate_observer(e_network_observer_owner owner_type, const s_transport_secure_address *remote_secure_address);
    void update_observer_qos(long observer_index);
    void stream_initialize(long observer_index);
    void stream_set_bandwidth(long observer_index, long stream_bandwidth_bps);
    void update_voice_repeater_use();
    void quality_statistics_report_badness(long observer_index, bool bad_not_good, const char *reason);
    void change_observer_state(long observer_index, e_observer_state new_state);
    void update_observer_timeout(long observer_index);
    bool update_undesired_connection_timers(long observer_index, e_network_channel_closure_reason closure_reason);
    void discard_secure_connection(long observer_index, bool connection_failed, e_network_channel_closure_reason channel_closure_reason);
    void record_throughput_bandwidth(long throughput_bps, long stream_count, long satiated_stream_count, long period_duration);
    void bandwidth_monitor_events(long observer_index, long transmission_bps, long throughput_bps);
    __forceinline void network_observer_bandwidth_monitor_start(long observer_index)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        observer->bandwidth_monitor_interval_count = 0;
        observer->bandwidth_monitor_period_count = 0;
        observer->bandwidth_monitor_throughput_minimum_bps = 0x100000;
        observer->bandwidth_monitor_throughput_maximum_bps = 0;
        observer->bandwidth_monitor_previous_maximum_bps = 0;
    }
    __forceinline void network_observer_bandwidth_monitor_stop(long observer_index)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        observer->bandwidth_event_counters[_observer_bandwidth_event_disconnection]++;
        observer->bandwidth_monitor_interval_count = 0;
        observer->bandwidth_monitor_period_count = 0;
        observer->bandwidth_monitor_throughput_minimum_bps = 0x100000;
        observer->bandwidth_monitor_throughput_maximum_bps = 0;
        observer->bandwidth_monitor_previous_maximum_bps = 0;
    }
    __forceinline void network_observer_stream_dispose(long observer_index)
    {
        s_channel_observer *observer = &m_channel_observers[observer_index];
        if (observer->stream.is_simulation)
            network_observer_bandwidth_monitor_stop(observer_index);
        observer->stream.active = false;
    }

    struct s_observer_owner
    {
        c_network_observer_owner *owner;
        long managed_session_index;
    };
public:
    c_network_link *m_link;
    c_network_message_gateway *m_message_gateway;
    c_network_message_handler *m_message_handler;
    c_network_message_type_collection *m_message_types;
    const s_observer_configuration *m_configuration;
    s_observer_owner m_owners[4];
    s_channel_observer m_channel_observers[32];
    bool m_quality_statistics_are_set;
    s_network_quality_statistics m_quality_statistics;
    long m_expansion_state;
    long m_probe_state;
    bool m_prioritize_upload_bandwidth;
    bool m_online_network_environment;
    bool m_bandwidth_estimate_reliable;
    unsigned char m_allow_bandwidth_estimate_override;
    long m_bandwidth_estimated_bps;
    long m_bandwidth_maximum_throughput_bps;
    long m_bandwidth_congestion_bps;
    unsigned long m_bandwidth_satiation_timestamp;
    bool m_bandwidth_satiation_setting;
    long m_bandwidth_satiation_count[2];
    char spare_after_bandwidth_probe_counts[0x21e2c - 0x21e28];
    bool m_has_simulation_stream;
    unsigned long m_recently_probed_streams;
    unsigned long m_time_of_expansion;
    unsigned long m_time_of_probe;
    unsigned long m_time_of_probe_delay;
    unsigned long m_time_of_end_of_last_probe;
    long m_time_to_delay_next_probe;
    long m_bandwidth_known_good_kbps;
    long m_bandwidth_known_bad_kbps;
    long m_bandwidth_target_kbps;
    c_network_time_statistics m_bandwidth_statistics;
    long m_allocated_observer_count;
    long m_allocated_bandwidth_bps;
    float m_allocated_rate_authority;
    float m_allocated_rate_client;
    long m_allocated_upstream_bandwidth;
    long m_allocated_upload_bandwidth;
    unsigned long m_stream_period_start_timestamp;
    unsigned long m_stream_mini_period_start_timestamp;
    bool m_stream_needs_rebalancing;
    bool m_stream_abort_growth;
    bool m_stream_period_restart_flag;
    bool m_stream_period_restart_abort_expansion_flag;
    bool m_stream_period_restart_record_congestion_flag;
    char spare_after_stream_expansion_blocked[0x21f60 - 0x21f55];
    unsigned long m_stream_reset_timestamp;
    bool m_stream_all_streams_are_stable;
    unsigned long m_streams_that_are_still_growing;
};
typedef char observer_channel_size[(sizeof(void *) != 4 || ((sizeof(c_network_observer::s_channel_observer) == 0x10e8))) ? 1 : -1];
typedef char observer_channels_offset[(sizeof(void *) != 4 || ((offsetof(c_network_observer, m_channel_observers) == 0x38))) ? 1 : -1];
typedef char observer_quality_valid_offset[(sizeof(void *) != 4 || ((offsetof(c_network_observer, m_quality_statistics_are_set) == 0x21d38))) ? 1 : -1];
typedef char observer_quality_statistics_offset[(sizeof(void *) != 4 || ((offsetof(c_network_observer, m_quality_statistics) == 0x21d40))) ? 1 : -1];
typedef char observer_downstream_offset[
    (sizeof(void *) != 4 || ((offsetof(c_network_observer::s_channel_observer, remote_machine_upstream_bandwidth_bps) == 0xadc))) ? 1 : -1];
typedef char observer_stream_active_offset[(sizeof(void *) != 4 || ((offsetof(c_network_observer::s_channel_observer, stream.active) == 0xfec))) ? 1 : -1];
typedef char observer_stream_is_simulation_offset[(sizeof(void *) != 4 || ((offsetof(c_network_observer::s_channel_observer, stream.is_simulation) == 0xfee))) ? 1 : -1];
typedef char observer_upstream_offset[
    (sizeof(void *) != 4 || ((offsetof(c_network_observer::s_channel_observer, remote_machine_downstream_bandwidth_bps) == 0xae0))) ? 1 : -1];
typedef char observer_status_latency_offset[(sizeof(void *) != 4 || ((offsetof(c_network_observer::s_channel_observer, average_rtt_msec) == 0xac4))) ? 1 : -1];
typedef char observer_status_window_offset[(sizeof(void *) != 4 || ((offsetof(c_network_observer::s_channel_observer, packet_loss_statistics) == 0xda0))) ? 1 : -1];
typedef char observer_status_bandwidth_offset[
    (sizeof(void *) != 4 || ((offsetof(c_network_observer::s_channel_observer, stream.recent_period_throughput_bps) == 0x1064))) ? 1 : -1];
typedef char observer_status_threshold_offset[
    (sizeof(void *) != 4 || ((offsetof(c_network_observer::s_channel_observer, stream.congest_at_rtt_msec) == 0x1070))) ? 1 : -1];
typedef char observer_bandwidth_history_offset[
    (sizeof(void *) != 4 || ((offsetof(c_network_observer, m_quality_statistics.bandwidth_data) == 0x21d90))) ? 1 : -1];

typedef char observer_packet_statistics_layout[
    (sizeof(void *) != 4 || offsetof(c_network_observer::s_channel_observer, received_bytes_statistics) == 0xb18) ? 1 : -1];
typedef char observer_period_layout[
    (sizeof(void *) != 4 || offsetof(c_network_observer::s_channel_observer, stream.period_transmission_bytes) == 0x1000) ? 1 : -1];
typedef char observer_stream_received_layout[
    (sizeof(void *) != 4 || offsetof(c_network_observer::s_channel_observer, stream.recent_period_transmission_bps) == 0x1060) ? 1 : -1];
typedef char observer_best_loss_layout[
    (sizeof(void *) != 4 || offsetof(c_network_observer::s_channel_observer, stream.last_known_good_lost_packet_rate) == 0x107c) ? 1 : -1];
typedef char observer_overprobe_layout[
    (sizeof(void *) != 4 || offsetof(c_network_observer::s_channel_observer, stream.overprobe_bps) == 0x108c) ? 1 : -1];
typedef char observer_message_flags_layout[
    (sizeof(void *) != 4 || offsetof(c_network_observer::s_channel_observer, message_backlog_mask) == 0x10e0) ? 1 : -1];
typedef char observer_probe_counts_layout[
    (sizeof(void *) != 4 || offsetof(c_network_observer, m_bandwidth_satiation_count) == 0x21e20) ? 1 : -1];
typedef char observer_stream_mask_layout[
    (sizeof(void *) != 4 || offsetof(c_network_observer, m_recently_probed_streams) == 0x21e30) ? 1 : -1];
typedef char observer_bandwidth_statistics_layout[
    (sizeof(void *) != 4 || offsetof(c_network_observer, m_bandwidth_statistics) == 0x21e58) ? 1 : -1];
typedef char observer_unstable_mask_layout[
    (sizeof(void *) != 4 || offsetof(c_network_observer, m_streams_that_are_still_growing) == 0x21f68) ? 1 : -1];

#endif
