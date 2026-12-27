#ifndef NETWORKING_SESSION_NETWORK_OBSERVER_CONFIGURATION_H
#define NETWORKING_SESSION_NETWORK_OBSERVER_CONFIGURATION_H
#include <stddef.h>

// values of c_network_observer::m_expansion_state; the first four index s_observer_configuration::stream_parameters.
enum e_observer_expansion_state
{
    _observer_expansion_state_stable = 0,
    _observer_expansion_state_initial,
    _observer_expansion_state_fast,
    _observer_expansion_state_slow,
    _observer_expansion_state_balance,
    k_observer_expansion_state_count
};

// How far a connection has got; indexes s_observer_configuration::initiation_retry.
enum
{
    _observer_retry_idle = 0,
    _observer_retry_never_connected,
    _observer_retry_no_simulation_stream,
    _observer_retry_was_connected,
    k_observer_retry_count
};

struct s_network_observer_stream_parameters
{
    long growth_base_bps;
    long growth_shift;
    long maximum_growth_shift;
    long probe_time;
    long recover_time;
    long settle_time;
    float settle_scale;
    long backoff_bps;
    long stable_time;
    long overprobe_minimum_bps;
    long overprobe_maximum_bps;
    long overprobe_percentage;
};
struct s_observer_connection_initiation_retry_parameters
{
    long retry_count;
    long retry_timeouts[8];
};
struct s_observer_configuration
{
    s_observer_connection_initiation_retry_parameters initiation_retry[k_observer_retry_count];
    long death_recovery_time;
    long heartbeat_send_timeout;
    long connection_active_send_timeout;
    long connection_alive_send_timeout;
    long connection_alive_receive_timeout;
    long connection_drop_minimum_active_time;
    long connection_drop_receive_timeout;
    long synchronous_connection_drop_minimum_active_time;
    long synchronous_connection_drop_receive_timeout;
    long minimum_undesired_connection_timeout_msec;
    long maximum_undesired_connection_timeout_msec;
    float safety_window_threshold;
    float safety_packet_interval;
    float safety_packet_maximum_interval;
    long packet_rate_multiplier_count;
    float packet_rate_multipliers[16];
    long packet_window_minimum_bytes;
    float voice_fraction_authority;
    float voice_fraction_client;
    float voice_fraction_non_simulation;
    float voice_maximum_packet_rate;
    long voice_receive_fast_acknowledge_time;
    long bandwidth_interval;
    long loss_detection_window_size;
    long flood_max_aperture_msec;
    float flood_packet_fraction;
    long desired_payload_bytes_out_of_game;
    long desired_payload_bytes_simulation;
    float desired_minimum_packet_rate_multiplier;
    long minimum_bandwidth_bps;
    long bandwidth_adjust_interval;
    float bandwidth_flood_channel_fraction;
    long bandwidth_flood_check_threshold;
    long bandwidth_flood_backoff_kbps;
    long bandwidth_flood_backoff_repeat_interval;
    long bandwidth_clear_check_threshold;
    long bandwidth_check_threshold_maximum;
    long bandwidth_initial_backoff_kbps;
    long bandwidth_known_good_minimum_kbps;
    long bandwidth_increment_known_bad_threshold_kbps;
    long bandwidth_increment_kbps;
    bool generate_stream_events;
    long observer_stream_expansion_interval_msec;
    long stream_minimum_bps;
    long stream_maximum_bps;
    long stream_initial_startup_msec;
    long stream_initial_bps;
    long stream_initial_total_bps_unreliable;
    long stream_initial_total_bps_reliable;
    long stream_initial_minimum_bps_per_stream;
    long stream_minimum_great_bandwidth_bps;
    long stream_out_of_game_upstream_bandwidth_bps;
    long stream_distributed_client_upstream_bandwidth_bps;
    long stream_distributed_host_upstream_bandwidth_bps;
    long stream_synchronous_client_initial_upstream_bandwidth_bps;
    long stream_synchronous_host_initial_upstream_bandwidth_bps;
    long stream_synchronous_joining_host_initial_upstream_bandwidth_bps;
    long stream_synchronous_client_upstream_bandwidth_bps;
    long stream_synchronous_host_upstream_bandwidth_bps;
    long stream_synchronous_joining_host_upstream_bandwidth_bps;
    long stream_synchronous_non_joining_host_upstream_bandwidth_bps;
    long stream_synchronous_client_minimum_upstream_bandwidth_bps;
    long stream_synchronous_host_minimum_upstream_bandwidth_bps;
    long stream_rtt_noise_msec;
    long stream_minimum_rtt_msec;
    long stream_rtt_average_gain_bits;
    long stream_loss_window_size;
    float stream_loss_throttle_fraction;
    long stream_throttle_rtt_multiplier;
    float stream_throttle_reduce_multiplier;
    long stream_throttle_cookie_event_count;
    long stream_throttle_cookie_backoff_threshold;
    long stream_bandwidth_step_bps;
    float stream_bandwidth_step_max_fraction;
    long stream_bandwidth_backoff_bps;
    float stream_bandwidth_backoff_max_fraction;
    long stream_period_maximum_msec;
    long stream_growth_period_minimum_msec;
    long stream_throughput_recording_period_minimum_msec;
    long stream_throughput_satiated_bandwidth_bps;
    float stream_throughput_satiated_stream_fraction;
    long stream_satiation_timeout_msec;
    long stream_congestion_bandwidth_average_gain_bits;
    long stream_congestion_offender_bandwidth_increment_bps;
    long stream_congestion_offender_timeout_msec;
    long stream_growth_maximum_count;
    float stream_growth_maximum_fraction;
    float stream_growth_desire_maximum;
    long stream_growth_desire_delay_multiplier;
    float stream_growth_desire_penalty_bandwidth_multiplier;
    long stream_growth_out_of_game_maximum_rtt_increase_msec;
    long stream_growth_simulation_maximum_rtt_increase_msec;
    long stream_non_growth_simulation_maximum_rtt_increase_msec;
    long stream_growth_backoff_rtt_event_threshold;
    long stream_growth_incremental_rtt_event_threshold;
    long stream_growth_incremental_rtt_increase_msec;
    long stream_cautious_expansion_limited_periods_count;
    long stream_cautious_expansion_instability_timeout_msec;
    long bandwidth_monitor_period_count;
    long bandwidth_monitor_limitation_bps;
    float bandwidth_monitor_constriction_fraction;
    long bandwidth_monitor_constriction_threshold_bps;
    long client_badness_rating_threshold;
    long bad_bandwidth_throughput_threshold;
    bool disable_bad_client_anticheating;
    bool disable_bad_connectivity_anticheating;
    bool disable_bad_bandwidth_anticheating;
    long initial_timeout;
    long mini_period_minimum_duration;
    long mini_period_minimum_rtt_deviation;
    long stream_wants_more_bandwidth_fudge_factor;
    long stream_wants_more_bandwidth_fudge_factor_small;
    long stream_wants_more_allocation_fudge_factor;
    long stream_wants_more_allocation_fudge_factor_small;
    long stream_maximum_instability_value;
    long stream_probe_failure_limit;
    long stream_rebalance_interval_msec;
    long packet_loss_rate_gain_bits;
    long packet_loss_rate_deviation_gain_bits;
    long maximum_rtt_increase_msec;
    long maximum_lost_packet_rate_increase;
    long minimum_packet_loss_deviation;
    long minimum_probe_packet_loss_deviation;
    long stream_maximum_bandwidth_maximum_delta;
    long stream_maximum_bandwidth_skip_max;
    long packet_loss_deviation_adjustment;
    long packet_rate_deviation_adjustment;
    long consecutive_rate_failures_before_badness;
    long consecutive_latency_failures_before_badness;
    long consecutive_packet_loss_failures_before_badness;
    long consecutive_packet_loss_spike_failures_before_badness;
    long badness_minimum_host_to_client_bandwidth;
    long badness_minimum_allocated_host_to_client_bandwidth;
    long badness_minimum_client_to_host_bandwidth;
    long badness_minimum_allocated_client_to_host_bandwidth;
    long badness_maximum_latency_msec;
    long badness_maximum_packet_loss_rate;
    long badness_maximum_packet_loss_spike_count;
    long stream_congestion_rtt_multiplier;
    long remote_client_downstream_usage_multiplier;
    long remote_host_downstream_usage_multiplier;
    long throttle_congested_stream_bandwidth_multiplier;
    long throttle_noncongested_stream_bandwidth_multiplier;
    long bandwidth_estimate_multiplier_reliable;
    long bandwidth_estimate_multiplier_unreliable;
    long bandwidth_estimate_multiplier_qos;
    long qos_to_live_interval_msec;
    long synchronous_joining_maximum_stream_growth_shift;
    long maximum_aggressive_total_growth_bandwidth_bps;
    long maximum_cautious_total_growth_bandwidth_bps;
    long client_probe_base_delay_msec;
    long client_probe_additional_client_delay_msec;
    long client_probe_variability;
    long stream_stability_deviation_multiplier;
    long stream_growth_base_upstream_shift;
    long stream_growth_base_upstream_shift_max;
    long stream_fail_all_failed_related_probes;
    long maximum_consecutive_probe_successes;
    long minimum_packet_rate_for_automatic_congestion;
    long maximum_rtt_for_automatic_congestion;
    bool do_collateral_last_resort_throttle;
    bool release_throttle_lock_on_first_congest;
    bool round_robin_probes;
    bool fail_all_member_probes_together;
    bool mark_throttled_stream_with_one_failure;
    bool check_single_stream_overprobe;
    bool use_deviation_only_for_related_rtt_timeout;
    bool fast_probe_failed_streams;
    long packet_loss_spike_threshold;
    long packet_loss_spike_minimum_packet_count;
    long packet_loss_spike_skip_averaging_any_spike;
    s_network_observer_stream_parameters stream_parameters[4];
};

typedef char observer_configuration_size[(sizeof(s_observer_configuration) == 0x418) ? 1 : -1];
typedef char observer_anticheating_offset[
    (offsetof(s_observer_configuration, disable_bad_client_anticheating) == 0x26c) ? 1 : -1];
typedef char observer_initial_packet_timeout_offset[
    (offsetof(s_observer_configuration, initial_timeout) == 0x270) ? 1 : -1];
typedef char observer_monitor_interval_offset[(offsetof(s_observer_configuration, bandwidth_monitor_period_count) == 0x254) ? 1 : -1];
typedef char observer_monitor_threshold_offset[(offsetof(s_observer_configuration, bandwidth_monitor_limitation_bps) == 0x258) ? 1 : -1];
typedef char observer_monitor_ratio_offset[(offsetof(s_observer_configuration, bandwidth_monitor_constriction_fraction) == 0x25c) ? 1 : -1];
#endif
