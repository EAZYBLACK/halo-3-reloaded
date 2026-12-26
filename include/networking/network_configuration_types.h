#ifndef NETWORKING_NETWORK_CONFIGURATION_TYPES_H
#define NETWORKING_NETWORK_CONFIGURATION_TYPES_H

#include "interface/experience_grade_types.h"
#include "interface/experience_rank_types.h"
#include "math/real_math_types.h"
#include "networking/delivery/network_channel.h"
#include <stddef.h>
#include "networking/session/network_observer_configuration.h"
#include "networking/simulation/simulation_event_configuration.h"
#include "simulation/simulation_queue_event_types.h"

typedef s_simulation_event_configuration s_simulation_event_relevance_entry;

enum
{
    k_network_configuration_skill_level_count = 50
};

struct s_simulation_entity_update_configuration
{
    float constant_priority;
    float zero_relevance_distance;
    real_bounds relevance;
    long minimum_period;
    long maximum_period;
    float normal_minimum_priority;
    float normal_maximum_priority;
    long delayed_time_threshold;
    float delayed_minimum_priority;
    float delayed_maximum_priority;
    float maximum_priority;
    float player_priority;
    float dead_priority;
    float in_motion_by_unit;
};
struct s_simulation_entity_creation_configuration
{
    float constant_priority;
    float creation_zero_relevance_distance;
    float creation_minimum_priority;
    float creation_maximum_priority;
};
struct s_simulation_entity_configuration
{
    s_simulation_entity_creation_configuration creation_configuration;
    s_simulation_entity_update_configuration update_configuration;
};
struct s_logic_matchmaking_desirability
{
    long add_to_match_desirability_bonus;
    long combined_player_count_per_player_desirability_bonus;
    long fill_out_match_desirability_bonus;
    long needed_party_size_desirability_bonus;
    long gather_time_bonus_threshold_seconds;
    long gather_time_desirability_bonus;
    long search_time_bonus_threshold_seconds;
    long search_time_desirability_bonus;
    long average_skill_range_for_desirability_bonus;
    long average_skill_desirability_bonus_factor;
    float average_mu_range_for_desirability_bonus;
    long average_mu_desirability_bonus_factor;
    long average_experience_rank_range_for_desirability_bonus;
    long average_experience_rank_desirability_bonus_factor;
    long good_host_desirability_bonus;
    long language_match_desirability_bonus;
    long gamer_region_match_desirability_bonus;
    long gamer_zone_match_desirability_bonus;
    long quitter_match_desirability_bonus;
    long dlc_match_desirability_bonus;
    long maximum_ping_for_desirability_bonus;
    long ping_desirability_bonus_interval;
    long desirability_bonus_per_ping_interval;
};
struct s_simulation_range { long first; long second; };
struct s_simulation_zoom_relevance
{
    float zoom_tolerance[2];
    float zoom_relevance_bonus[2];
};
struct s_simulation_position_relevance
{
    float distance_to_player_threshold;
    float aiming_vector_high_tolerance;
    float aiming_vector_medium_tolerance;
    float distance_to_player_medium_tolerance;
};
struct s_bandwidth_configuration_host_preference_table
{
    unsigned long connectivity_multiplier;
    unsigned long host_bonus;
    unsigned long desired_hostable_peers_multiplier;
    unsigned long maximum_hostable_peers_multiplier;
    unsigned long unbounded_hostable_peers_multiplier;
    unsigned long latency_table_multiplier;
    unsigned long gamestate_bonus;
    unsigned long open_nat_bonus;
    unsigned long hard_drive_bonus;
    unsigned long local_user_table_multiplier;
    unsigned long host_rating_multiplier;
    unsigned long connectivity_rating_multiplier;
    unsigned long synchronous_hostable_peers_multiplier;
};
struct s_bandwidth_configuration
{
    float bandwidth_outlier_discard_fraction;
    long bandwidth_minimum_measurement_count;
    long bandwidth_safety_margin_bps;
    long bandwidth_minimum_known_good_bps;
    long bandwidth_tracking_minimum_duration_msec;
    float bandwidth_tracking_maximum_satiation;
    long bandwidth_dispute_minimum_count;
    long bandwidth_dispute_threshold_bps;
    long bandwidth_dispute_increase_bps;
    long host_speculative_migration_check_interval_msec;
    long host_speculative_migration_check_interval_custom_msec;
    long host_speculative_migration_check_interval_matchmaking_msec;
    long host_speculative_migration_remigrate_interval_msec;
    long host_speculative_migration_required_lobby_peer_connectivity_difference;
    long host_speculative_migration_required_match_host_rating_difference;
    long host_speculative_migration_required_match_host_bandwidth_difference;
    long host_speculative_migration_required_custom_host_rating_difference;
    long host_speculative_migration_required_custom_host_bandwidth_difference;
    unsigned char host_preference_latency_table[20];
    unsigned char host_preference_local_user_table[8];
    s_bandwidth_configuration_host_preference_table host_preferences[4];
    long host_preference_connectivity_rankings_spread;
    long host_preference_host_rankings_spread;
};

// values of s_map_information::dlc_pack
enum e_dlc_pack
{
    _dlc_pack_none = 0,
    _dlc_pack_heroic,
    _dlc_pack_legendary,
    _dlc_pack_mythic
};

// values of s_map_information::map_status
enum e_map_status
{
    _map_status_default = 0,
    _map_status_dlc,
    _map_status_replaced,
    _map_status_revoked
};

struct s_map_information
{
    long map_id;
    long map_status;
    // Title Update 2: which map pack the map comes in, an index into
    // s_network_configuration::dlc_paths (-1 for disc maps), and the pack's kind
    // (levels_get_multiplayer_map_ids tests it against 2).
    long dlc_path_index;
    long dlc_pack;
};

struct s_lsp_configuration
{
    long port_range_start;
    long port_range_count;
    long server_retry_count;
    long search_results_fresh_milliseconds;
    long recent_activity_milliseconds;
};

// values of s_network_configuration::alpha_ui_level
enum e_alpha_configuration_ui_level
{
    _alpha_ui_level_locked = 0,
    _alpha_ui_level_main,
    _alpha_ui_level_internal_beta,
    _alpha_ui_level_external_beta
};

// values of s_network_configuration::minidump_generation
enum e_minidump_generation
{
    _minidump_generation_none = 0,
    _minidump_generation_regular,
    _minidump_generation_minimini,
    k_minidump_generation_count
};

struct s_network_configuration
{
    // config download:
    long master_catalog_file_download_interval_msec;
    long required_file_invalidation_check_interval_msec;
    long required_file_download_retry_interval_msec;
    s_bandwidth_configuration bandwidth;
    // bandwidth, continued:
    long upstream_bandwidth_absolute_minimum_bps[17];
    long upstream_bandwidth_requirement_bps[17];
    long upstream_bandwidth_desired_bps[17];
    long minimum_player_restricted_count;
    long minimum_host_upstream_bandwidth_bps;
    long minimum_host_downstream_bandwidth_bps;
    long minimum_host_delegation_advantage_bps;
    long good_host_upstream_bandwidth_bps;
    long good_host_downstream_bandwidth_bps;
    long minimum_voice_repeater_upstream_bandwidth_bps;
    long minimum_voice_repeater_downstream_bandwidth_bps;
    long voice_channel_bandwidth_bps;
    // life cycle, joining:
    long network_session_migration_wait_timeout_msec;                           // network_join.cpp
    long network_session_migration_disband_timeout_msec;
    unsigned long join_remote_squad_player_reservation_timeout_msec;
    long request_migration_start_rety_interval_msec;
    long request_migration_abort_rety_interval_msec;
    long joining_search_qos_bps;
    unsigned long join_timeout_msec;
    long desperation_wait_time_seconds;
    // life cycle, matchmaking:
    bool perform_nat_check;
    float matchmaking_strict_nat_host_percentage;
    long matchmaking_start_failure_wait_time_ms;
    long matchmaking_find_match_joinable_session_threshold;
    long matchmaking_find_match_join_wait_time_ms;
    long matchmaking_find_match_search_results_stale_ms;
    long matchmaking_gather_join_wait_time_ms;
    long matchmaking_search_give_up_time_seconds;
    long join_request_wait_time_ms;
    char prepare_map_display_map_during_loading;
    long prepare_map_veto_timer_seconds;
    long prepare_map_minimum_load_time_seconds;
    long prepare_map_countdown_timer_seconds;
    long prepare_map_vetoed_countdown_timer_seconds;
    long prepare_map_veto_failed_countdown_timer_seconds;
    long end_match_write_stats_boot_threshold_seconds;
    long arbitration_wait_for_establishment_and_connectivity_threshold_seconds;
    long arbitration_wait_for_completion_threshold_seconds;
    bool post_match_return_to_pre_game_lobby;
    long post_match_stats_refresh_time;
    long warning_toast_minimum_time_seconds;
    // life cycle, in game:
    long simulation_aborted_host_delay_ms;
    long simulation_aborted_peer_delay_ms;
    // logic, session tracker:
    long unsuitable_session_cache_count;
    long qos_bps;
    long default_qos_refresh_interval_msec;
    long full_qos_timeout_msec;
    long maximum_target_sessions_per_default_qos_task;
    long maximum_qos_tasks;
    // logic:
    s_logic_matchmaking_desirability matchmaking_desirability;
    // logic, seeker:
    long session_search_wait_time_ms;
    long failed_session_search_wait_time_ms;
    long final_session_search_query_minimum_time_ms;
    long search_stage_strict_skill_round_limit;
    float search_stage_strict_skill_initial_mu_range;
    float search_stage_strict_skill_final_mu_range;
    long search_stage_strict_skill_initial_desired_skill_range;
    long search_stage_strict_skill_final_desired_skill_range;
    long search_stage_strict_skill_initial_average_skill_range;
    long search_stage_strict_skill_final_average_skill_range;
    long search_stage_strict_skill_initial_average_experience_rank_range;
    long search_stage_strict_skill_connection_threshold_ms;
    long search_stage_skill_round_limit;
    long search_stage_skill_connection_threshold_ms;
    long search_stage_any_round_limit;
    long search_stage_any_final_connection_threshold_ms;
    float search_stage_any_final_mu_range;
    long search_stage_any_final_average_skill_range;
    long search_stage_any_final_desired_skill_range;
    // logic, leaderboard:
    long leaderboard_consecutive_failed_download_threshold;
    long leaderboard_milliseconds_between_failed_downloads;
    long leaderboard_milliseconds_between_consecutive_failed_downloads;
    long leaderboard_refresh_request_wait_time_ms;
    // logic, session interface:
    long peer_properties_interval_msec;
    long user_addition_interval_msec;
    long user_removal_interval_msec;
    long user_properties_interval_msec;
    long local_specific_parameter_propagation_msec;
    long ready_for_next_match_wait_time_milliseconds;
    long stat_replication_wait_threshold_milliseconds;
    // logic, base qos reply block:
    long qos_listener_update_interval;
    long disabled_qos_reply_bandwidth_bps;
    // logic, squad qos reply block:
    long squad_out_of_game_qos_reply_bandwidth_bps;
    long squad_in_game_qos_reply_bandwidth_bps;
    // logic, group qos reply block:
    long group_out_of_game_qos_reply_bandwidth_bps;
    long group_in_game_qos_reply_bandwidth_bps;
    // logic:
    long maximum_players_in_coop;
    long maximum_players_in_forge;
    // banhammer:
    long machine_file_refresh_seconds;
    long machine_file_refresh_threshold_seconds;
    long user_file_refresh_seconds;                      // network_banhammer.cpp
    long user_file_refresh_threshold_seconds;
    unsigned long host_chance_reduction_percentage;
    long idle_controller_timeout_seconds;             // network_banhammer_controller_idle_for_too_long (seconds)
    // simulation:
    s_simulation_zoom_relevance zoom_relevance;
    // simulation, control relevance:
    float control_zero_relevance_distance;
    float control_max_relevance;
    float control_min_relevance;
    long control_min_period;
    long control_max_period;
    // simulation:
    s_simulation_position_relevance position_relevance;
    // simulation, netdebug:
    long netdebug_bar_maximum_count;                               // connection rating
    s_simulation_range netdebug_axis_bounds[4];
    // simulation, view:
    long game_results_update_interval_msec;
    long synchronous_client_block_duration_msec;
    // simulation, shared:
    float simulation_action_persist_time;
    float simulation_event_projectile_supercombine_request_fraction;
    // simulation, world:
    long maximum_catchup_views;
    long simulation_join_timeout;
    long simulation_host_join_minimum_wait_time;
    long simulation_host_join_timeout;
    long simulation_join_total_wait_timeout;
    float simulation_pause_game_required_machines_fraction;
    float simulation_join_activation_blocking_machines_fraction;
    long simulation_maximum_catchup_attempts;
    long simulation_catchup_failure_timeout;
    long simulation_client_join_failure_count;
    long simulation_client_activation_failure_timeout;
    float game_simulation_queue_danger_allocation_size_percentage;
    float game_simulation_queue_danger_allocation_count_percentage;
    // simulation:
    s_simulation_event_configuration simulation_events[k_simulation_event_type_count];
    s_simulation_entity_configuration simulation_entities[22];
    // simulation, warping:
    float simulation_position_update_object_corrective_accept_tolerance;
    float simulation_position_update_object_predicted_accept_tolerance;
    float simulation_position_update_vehicle_corrective_accept_tolerance;
    float simulation_position_update_vehicle_predicted_accept_tolerance;
    float position_update_recent_seconds;
    float position_update_minimum_distance;
    // simulation, weapon:
    float weapon_trigger_recent_spew_time;
    float weapon_prediction_delay_timer;
    float weapon_predicted_fire_allow_ratio;
    float weapon_predicted_fire_always_allow_threshold;
    // replication:
    long replication_event_maximum_blocked_time;
    // replication, replication control view:
    float replication_base_non_player_motion_priority;
    long replication_max_priority_threshold;                               // replication control
    float replication_max_priority;
    float replication_medium_priority_base;
    float replication_medium_priority_relevance_scale;
    float replication_min_priority_base;
    float replication_min_priority_relevance_scale;
    // replication:
    long replication_maximum_requests_to_send_in_one_frame;
    // session:
    long session_recreate_timeout_msec;              // network_managed_session.cpp
    long join_request_interval_msec;
    long join_secure_connection_timeout_msec;
    long join_initial_update_timeout_msec;
    long join_time_to_hold_in_join_queue_msec;                          // network_join.cpp
    long join_notify_client_join_in_queue_interval_msec;
    long join_abort_interval_msec;
    long join_abort_timeout_msec;
    long host_rejoin_accept_timeout_msec;
    long leave_timeout_msec;
    long leave_request_interval_msec;
    long host_handoff_initiate_timeout_msec;
    long host_handoff_selection_delay_msec;
    long host_handoff_selection_timeout_msec;
    long host_transition_timeout_msec;
    long host_reestablish_timeout_msec;
    long host_reestablish_maximum_send_to_original_host_delay_msec;             // network_session::check_to_send_host_reestablish
    long election_failsafe_timeout_msec;
    long election_peer_timeout_msec;
    long election_ignore_dissension_msec;
    long guaranteed_election_send_interval_msec;
    long time_synchronization_interval_msec;
    long time_synchronization_retry_msec;
    long minimum_election_send_interval_msec;
    long allow_third_party_host_elections;
    s_observer_configuration observer;
    // delivery, channel:
    s_channel_configuration delivery;
    long packet_statistics_interval;
    // delivery, connection:
    long sequence_advance_rate;
    long discard_ancient_reply_sequence_threshold;
    long packet_skipped_outoforder_threshold;
    long retain_lost_packets_msec;
    long latency_average_gain_bits;
    long latency_deviation_gain_bits;
    long timeout_deviations;
    long timeout_minimum_tolerance_msec;
    long timeout_minimum_msec;
    long inactive_timeout_deviations;
    long inactive_timeout_minimum_tolerance_msec;
    long inactive_timeout_minimum_msec;
    long initial_latency_minimum_msec;
    long initial_latency_average_msec;
    long initial_latency_deviation_msec;
    long initial_timeout_msec;
    long backoff_increment_msec;
    long backoff_max_msec;
    long backoff_decrement_msec;
    float bandwidth_warning_latency_multiplier;
    long bandwidth_warning_latency_minimum_increase;
    // transport:
    long address_resolution_timeout_msec;
    long transport_qos_probe_count[2];
    long qos_probe_bps[2];
    bool qos_upstream_cap_enabled;
    long qos_upstream_cap_upstream_modifier_percentage;
    long qos_upstream_cap_correction_modifier;
    // voice:
    float push_to_talk_inactivity_threshold_seconds;
    float maximum_push_to_talk_time_seconds;
    bool clients_can_be_preferred_consumers_of_voice_repeater;
    long open_channel_player_count;
    // data mine:
    long ui_upload_record_threshold;
    long ui_upload_time_threshold;
    char record_uploads_prevent_game_from_starting;
    // griefer config:
    unsigned long betrayal_decrement_time;
    unsigned long eject_decrement_time;
    float betrayal_cutoff;
    long ejection_cutoff;
    float friendly_assist_amount;
    // memory:
    long network_heap_large_size;
    long network_heap_small_size;
    // user interface:
    long allow_matchmaking_abort_interval_msec;
    long networked_playback_maximum_player_count;
    long basic_training_completion_minimum_games_completed;
    long basic_training_completion_minimum_experience;
    // skill level configuration:
    long bonus_skill_level_wins_required[k_network_configuration_skill_level_count];
    // experience configuration:
    long experience_for_rank[k_experience_rank_count * k_experience_grade_count];
    long skill_for_rank[k_experience_rank_count];
    // hopper experience configuration:
    // Title Update 2: a second pair of rank tables laid out like the two above. TU2's player class
    // check and the NEW 0x2b8cb8 rank code read hopper_skill_for_rank instead of the old table.
    long hopper_experience_for_rank[k_experience_rank_count * k_experience_grade_count];
    long hopper_skill_for_rank[k_experience_rank_count];
    // alpha configuration:
    char disable_game;
    char disable_custom_games;
    long alpha_ui_level;
    long maximum_multiplayer_split_screen;
    // crash handling configuration:
    bool display_crash_handling_ui;
    long minidump_generation;
    s_lsp_configuration lsp_configuration;
    s_map_information map_list[32];
    // Title Update 2: 42-character content package names of the map packs, picked by
    // s_map_information::dlc_path_index.
    char dlc_paths[16][128];
    bool allow_no_hdd_network_coop;
    bool allow_matched_hdd_network_coop;
    char disallow_cross_language_coop;
    // Title Update 2. Set: either party's latency preference applies the latency limit (TU0 behaviour);
    // clear: a searcher asking for low latency is turned away by a gatherer that did not.
    bool disable_prefer_good_connection_changes;
    // Set: the campaign four-player achievement can be granted (campaign_metagame_award_primary_skull).
    bool allow_vidmaster_alpha_achievement;
    // Determinism version (TU0 hard-coded 1): game options start at determinism_version, saved films must be
    // inside [determinism_compatible_version, determinism_version], and each peer reports both in its peer properties.
    long determinism_version;
    long determinism_compatible_version;
};

typedef char network_configuration_betrayal_decay_offset[(offsetof(s_network_configuration, betrayal_decrement_time) == 0x1310) ? 1 : -1];
typedef char network_configuration_quit_decay_offset[(offsetof(s_network_configuration, eject_decrement_time) == 0x1314) ? 1 : -1];
typedef char network_configuration_betrayal_cutoff_offset[(offsetof(s_network_configuration, betrayal_cutoff) == 0x1318) ? 1 : -1];
typedef char network_configuration_user_addition_interval_msec_offset[(offsetof(s_network_configuration, user_addition_interval_msec) == 0x388) ? 1 : -1];
typedef char network_configuration_host_reestablish_interval_offset[(offsetof(s_network_configuration, host_reestablish_maximum_send_to_original_host_delay_msec) == 0xe30) ? 1 : -1];
typedef char network_configuration_peer_properties_interval_offset[(offsetof(s_network_configuration, peer_properties_interval_msec) == 0x384) ? 1 : -1];
typedef char network_configuration_user_removal_interval_msec_offset[(offsetof(s_network_configuration, user_removal_interval_msec) == 0x38c) ? 1 : -1];
typedef char network_configuration_user_properties_interval_offset[(offsetof(s_network_configuration, user_properties_interval_msec) == 0x390) ? 1 : -1];
typedef char network_configuration_local_specific_parameter_propagation_msec_offset[(offsetof(s_network_configuration, local_specific_parameter_propagation_msec) == 0x394) ? 1 : -1];
typedef char network_configuration_qos_reply_interval_offset[(offsetof(s_network_configuration, qos_listener_update_interval) == 0x3a0) ? 1 : -1];
typedef char network_configuration_squad_qos_reply_offset[(offsetof(s_network_configuration, squad_out_of_game_qos_reply_bandwidth_bps) == 0x3a8) ? 1 : -1];
typedef char network_configuration_group_qos_reply_offset[(offsetof(s_network_configuration, group_out_of_game_qos_reply_bandwidth_bps) == 0x3b0) ? 1 : -1];
typedef char network_configuration_zoom_relevance_offset[(offsetof(s_network_configuration, zoom_relevance) == 0x3d8) ? 1 : -1];
typedef char network_configuration_machine_bandwidth_offset[(offsetof(s_network_configuration, upstream_bandwidth_requirement_bps) == 0x18c) ? 1 : -1];
typedef char network_configuration_connection_sequence_offset[(offsetof(s_network_configuration, sequence_advance_rate) == 0x1280) ? 1 : -1];
typedef char network_configuration_connection_retire_offset[(offsetof(s_network_configuration, retain_lost_packets_msec) == 0x128c) ? 1 : -1];
typedef char network_configuration_qos_probes_offset[(offsetof(s_network_configuration, transport_qos_probe_count) == 0x12d8) ? 1 : -1];
typedef char network_configuration_qos_bandwidth_offset[(offsetof(s_network_configuration, qos_probe_bps) == 0x12e0) ? 1 : -1];
typedef char network_configuration_upstream_cap_offset[(offsetof(s_network_configuration, qos_upstream_cap_enabled) == 0x12e8) ? 1 : -1];
typedef char network_configuration_upstream_multiplier_offset[(offsetof(s_network_configuration, qos_upstream_cap_upstream_modifier_percentage) == 0x12ec) ? 1 : -1];
typedef char network_configuration_upstream_divisor_offset[(offsetof(s_network_configuration, qos_upstream_cap_correction_modifier) == 0x12f0) ? 1 : -1];
typedef char network_configuration_simulation_join_offset[(offsetof(s_network_configuration, simulation_join_timeout) == 0x444) ? 1 : -1];
typedef char network_configuration_simulation_queue_offset[(offsetof(s_network_configuration, game_simulation_queue_danger_allocation_size_percentage) == 0x46c) ? 1 : -1];
typedef char network_configuration_friendly_assist_amount_offset[
    (offsetof(s_network_configuration, friendly_assist_amount) == 0x1320) ? 1 : -1];
typedef char network_configuration_size[(sizeof(s_network_configuration) == 0x206c) ? 1 : -1];
typedef char network_configuration_bandwidth_size[(sizeof(s_bandwidth_configuration) == 0x13c) ? 1 : -1];
typedef char network_configuration_bandwidth_offset[(offsetof(s_network_configuration, bandwidth) == 0x0c) ? 1 : -1];
typedef char network_configuration_flip_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_vehicle_flip * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x608) ? 1 : -1];
typedef char network_configuration_device_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_device_touch * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x630) ? 1 : -1];
typedef char network_configuration_enter_vehicle_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_unit_enter_vehicle * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x680) ? 1 : -1];
typedef char network_configuration_pickup_equipment_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_unit_equipment_pickup * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x6d0) ? 1 : -1];
typedef char network_configuration_capacity_offset[(offsetof(s_network_configuration, upstream_bandwidth_desired_bps) == 0x1d0) ? 1 : -1];
typedef char network_configuration_join_offset[(offsetof(s_network_configuration, join_remote_squad_player_reservation_timeout_msec) == 0x240) ? 1 : -1];
typedef char network_configuration_qos_scale_offset[(offsetof(s_network_configuration, host_chance_reduction_percentage) == 0x3d0) ? 1 : -1];
typedef char network_configuration_controller_idle_timeout_offset[(offsetof(s_network_configuration, idle_controller_timeout_seconds) == 0x3d4) ? 1 : -1];
typedef char network_configuration_peer_abort_offset[(offsetof(s_network_configuration, join_abort_interval_msec) == 0xe08) ? 1 : -1];
typedef char network_configuration_timesync_offset[(offsetof(s_network_configuration, time_synchronization_interval_msec) == 0xe44) ? 1 : -1];
typedef char network_configuration_anticheating_offset[(offsetof(s_network_configuration, observer.disable_bad_client_anticheating) == 0x10c0) ? 1 : -1];
typedef char network_configuration_player_bandwidth_offset[(offsetof(s_network_configuration, observer.stream_synchronous_host_minimum_upstream_bandwidth_bps) == 0x1018) ? 1 : -1];
typedef char network_configuration_entity_size[(sizeof(s_simulation_entity_configuration) == 0x4c) ? 1 : -1];
typedef char network_configuration_leaderboard_retry_offset[(offsetof(s_network_configuration, leaderboard_consecutive_failed_download_threshold) == 0x374) ? 1 : -1];
typedef char network_configuration_leaderboard_refresh_offset[(offsetof(s_network_configuration, leaderboard_refresh_request_wait_time_ms) == 0x380) ? 1 : -1];
typedef char network_configuration_voice_offset[(offsetof(s_network_configuration, minimum_voice_repeater_upstream_bandwidth_bps) == 0x22c) ? 1 : -1];
typedef char network_configuration_desirability_offset[(offsetof(s_network_configuration, matchmaking_desirability) == 0x2cc) ? 1 : -1];
typedef char network_configuration_latency_offset[(offsetof(s_network_configuration, search_stage_strict_skill_connection_threshold_ms) == 0x354) ? 1 : -1];
typedef char network_configuration_player_count_offset[(offsetof(s_network_configuration, maximum_players_in_coop) == 0x3b8) ? 1 : -1];
typedef char network_configuration_netdebug_axis_bounds_offset[(offsetof(s_network_configuration, netdebug_axis_bounds) == 0x410) ? 1 : -1];
typedef char network_configuration_actor_timeout_offset[(offsetof(s_network_configuration, simulation_action_persist_time) == 0x438) ? 1 : -1];
typedef char network_configuration_simulation_entities_offset[(offsetof(s_network_configuration, simulation_entities) == 0x71c) ? 1 : -1];
typedef char network_configuration_object_refresh_offset[(offsetof(s_network_configuration, position_update_recent_seconds) == 0xdb4) ? 1 : -1];
typedef char network_configuration_replication_limit_offset[(offsetof(s_network_configuration, replication_maximum_requests_to_send_in_one_frame) == 0xdec) ? 1 : -1];
typedef char network_configuration_theater_offset[(offsetof(s_network_configuration, networked_playback_maximum_player_count) == 0x1330) ? 1 : -1];
typedef char network_configuration_alpha_offset[(offsetof(s_network_configuration, alpha_ui_level) == 0x1638) ? 1 : -1];
typedef char network_configuration_join_host_offset[(offsetof(s_network_configuration, network_session_migration_wait_timeout_msec) == 0x238) ? 1 : -1];
typedef char network_configuration_user_file_offset[(offsetof(s_network_configuration, user_file_refresh_seconds) == 0x3c8) ? 1 : -1];
typedef char network_configuration_position_relevance_offset[(offsetof(s_network_configuration, position_relevance) == 0x3fc) ? 1 : -1];
typedef char network_configuration_managed_session_retry_offset[(offsetof(s_network_configuration, session_recreate_timeout_msec) == 0xdf0) ? 1 : -1];
typedef char network_configuration_join_queue_offset[(offsetof(s_network_configuration, join_time_to_hold_in_join_queue_msec) == 0xe00) ? 1 : -1];
typedef char network_configuration_veto_countdown_offset[(offsetof(s_network_configuration, prepare_map_veto_timer_seconds) == 0x280) ? 1 : -1];
typedef char network_configuration_loading_countdown_offset[(offsetof(s_network_configuration, prepare_map_veto_failed_countdown_timer_seconds) == 0x290) ? 1 : -1];

typedef char network_configuration_weapon_fire_delay_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_weapon_fire * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x57c) ? 1 : -1];
typedef char network_configuration_pickup_weapon_delay_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_weapon_pickup * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x5cc) ? 1 : -1];
typedef char network_configuration_drop_weapon_delay_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_weapon_drop * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x5f4) ? 1 : -1];
typedef char network_configuration_grenade_release_delay_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_unit_throw_release * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x644) ? 1 : -1];
typedef char network_configuration_melee_damage_delay_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_unit_melee_damage * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x658) ? 1 : -1];
typedef char network_configuration_melee_clang_delay_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_unit_melee_clang * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x66c) ? 1 : -1];
typedef char network_configuration_player_respawn_delay_offset[(offsetof(s_network_configuration, simulation_events)
    + _simulation_event_type_player_respawn_request * sizeof(s_simulation_event_configuration)
    + offsetof(s_simulation_event_configuration, cancel_timer_milliseconds) == 0x6a8) ? 1 : -1];

typedef char network_configuration_skill_thresholds_offset[(offsetof(s_network_configuration, bonus_skill_level_wins_required) == 0x133c) ? 1 : -1];
typedef char network_configuration_rank_grades_offset[(offsetof(s_network_configuration, experience_for_rank) == 0x1404) ? 1 : -1];
typedef char network_configuration_rank_thresholds_offset[(offsetof(s_network_configuration, skill_for_rank) == 0x14e4) ? 1 : -1];
typedef char network_configuration_map_list_offset[(offsetof(s_network_configuration, map_list) == 0x165c) ? 1 : -1];

typedef char network_configuration_control_growth_offset[(offsetof(s_network_configuration, control_zero_relevance_distance) == 0x3e8) ? 1 : -1];
typedef char network_configuration_control_recover_offset[(offsetof(s_network_configuration, control_max_period) == 0x3f8) ? 1 : -1];

typedef char network_configuration_host_minimum_offset[(offsetof(s_network_configuration, minimum_player_restricted_count) == 0x214) ? 1 : -1];
typedef char network_configuration_host_good_upstream_offset[(offsetof(s_network_configuration, good_host_downstream_bandwidth_bps) == 0x228) ? 1 : -1];
typedef char network_configuration_host_nat_offset[(offsetof(s_network_configuration, perform_nat_check) == 0x258) ? 1 : -1];

typedef char network_configuration_observer_integer_offset[(offsetof(s_network_configuration, observer.packet_window_minimum_bytes) == 0xf60) ? 1 : -1];
typedef char network_configuration_synchronous_client_block_duration_msec_offset[
    (offsetof(s_network_configuration, synchronous_client_block_duration_msec) == 0x434) ? 1 : -1];
typedef char network_configuration_projectile_supercombine_minimum_fraction_offset[
    (offsetof(s_network_configuration, simulation_event_projectile_supercombine_request_fraction) == 0x43c) ? 1 : -1];
typedef char network_configuration_maximum_catchup_views_offset[(offsetof(s_network_configuration, maximum_catchup_views) == 0x440) ? 1 : -1];
typedef char network_configuration_simulation_join_total_timeout_offset[
    (offsetof(s_network_configuration, simulation_join_total_wait_timeout) == 0x450) ? 1 : -1];
typedef char network_configuration_simulation_join_active_fraction_offset[
    (offsetof(s_network_configuration, simulation_pause_game_required_machines_fraction) == 0x454) ? 1 : -1];
typedef char network_configuration_observer_undesired_connection_drained_timeout_offset[
    (offsetof(s_network_configuration, observer.minimum_undesired_connection_timeout_msec) == 0xf08) ? 1 : -1];
typedef char network_configuration_observer_undesired_connection_timeout_offset[
    (offsetof(s_network_configuration, observer.maximum_undesired_connection_timeout_msec) == 0xf0c) ? 1 : -1];
typedef char network_configuration_observer_simulation_packet_rate_offset[
    (offsetof(s_network_configuration, observer.voice_maximum_packet_rate) == 0xf70) ? 1 : -1];
typedef char network_configuration_voice_receive_fast_acknowledge_time_offset[
    (offsetof(s_network_configuration, observer.voice_receive_fast_acknowledge_time) == 0xf74) ? 1 : -1];
typedef char network_configuration_flood_max_aperture_msec_offset[(offsetof(s_network_configuration, observer.flood_max_aperture_msec) == 0xf80) ? 1 : -1];
typedef char network_configuration_flood_packet_fraction_offset[(offsetof(s_network_configuration, observer.flood_packet_fraction) == 0xf84) ? 1 : -1];
typedef char network_configuration_bandwidth_adjust_interval_offset[(offsetof(s_network_configuration, observer.bandwidth_adjust_interval) == 0xf98) ? 1 : -1];
typedef char network_configuration_bandwidth_flood_channel_fraction_offset[
    (offsetof(s_network_configuration, observer.bandwidth_flood_channel_fraction) == 0xf9c) ? 1 : -1];
typedef char network_configuration_bandwidth_flood_check_threshold_offset[
    (offsetof(s_network_configuration, observer.bandwidth_flood_check_threshold) == 0xfa0) ? 1 : -1];
typedef char network_configuration_bandwidth_flood_backoff_kbps_offset[
    (offsetof(s_network_configuration, observer.bandwidth_flood_backoff_kbps) == 0xfa4) ? 1 : -1];
typedef char network_configuration_bandwidth_flood_backoff_repeat_interval_offset[
    (offsetof(s_network_configuration, observer.bandwidth_flood_backoff_repeat_interval) == 0xfa8) ? 1 : -1];
typedef char network_configuration_bandwidth_clear_check_threshold_offset[
    (offsetof(s_network_configuration, observer.bandwidth_clear_check_threshold) == 0xfac) ? 1 : -1];
typedef char network_configuration_bandwidth_check_threshold_maximum_offset[
    (offsetof(s_network_configuration, observer.bandwidth_check_threshold_maximum) == 0xfb0) ? 1 : -1];
typedef char network_configuration_bandwidth_increment_known_bad_threshold_kbps_offset[
    (offsetof(s_network_configuration, observer.bandwidth_increment_known_bad_threshold_kbps) == 0xfbc) ? 1 : -1];
typedef char network_configuration_bandwidth_increment_kbps_offset[(offsetof(s_network_configuration, observer.bandwidth_increment_kbps) == 0xfc0) ? 1 : -1];
typedef char network_configuration_observer_stream_expansion_interval_msec_offset[
    (offsetof(s_network_configuration, observer.observer_stream_expansion_interval_msec) == 0xfc8) ? 1 : -1];
typedef char network_configuration_stream_initial_startup_msec_offset[
    (offsetof(s_network_configuration, observer.stream_initial_startup_msec) == 0xfd4) ? 1 : -1];
typedef char network_configuration_stream_rtt_noise_msec_offset[(offsetof(s_network_configuration, observer.stream_rtt_noise_msec) == 0x101c) ? 1 : -1];
typedef char network_configuration_stream_minimum_rtt_msec_offset[(offsetof(s_network_configuration, observer.stream_minimum_rtt_msec) == 0x1020) ? 1 : -1];
typedef char network_configuration_stream_loss_window_size_offset[(offsetof(s_network_configuration, observer.stream_loss_window_size) == 0x1028) ? 1 : -1];
typedef char network_configuration_stream_loss_throttle_fraction_offset[
    (offsetof(s_network_configuration, observer.stream_loss_throttle_fraction) == 0x102c) ? 1 : -1];
typedef char network_configuration_stream_throttle_rtt_multiplier_offset[
    (offsetof(s_network_configuration, observer.stream_throttle_rtt_multiplier) == 0x1030) ? 1 : -1];
typedef char network_configuration_stream_throttle_reduce_multiplier_offset[
    (offsetof(s_network_configuration, observer.stream_throttle_reduce_multiplier) == 0x1034) ? 1 : -1];
typedef char network_configuration_stream_throttle_cookie_event_count_offset[
    (offsetof(s_network_configuration, observer.stream_throttle_cookie_event_count) == 0x1038) ? 1 : -1];
typedef char network_configuration_stream_throttle_cookie_backoff_threshold_offset[
    (offsetof(s_network_configuration, observer.stream_throttle_cookie_backoff_threshold) == 0x103c) ? 1 : -1];
typedef char network_configuration_stream_bandwidth_step_bps_offset[(offsetof(s_network_configuration, observer.stream_bandwidth_step_bps) == 0x1040) ? 1 : -1];
typedef char network_configuration_stream_bandwidth_step_max_fraction_offset[
    (offsetof(s_network_configuration, observer.stream_bandwidth_step_max_fraction) == 0x1044) ? 1 : -1];
typedef char network_configuration_stream_bandwidth_backoff_bps_offset[
    (offsetof(s_network_configuration, observer.stream_bandwidth_backoff_bps) == 0x1048) ? 1 : -1];
typedef char network_configuration_stream_bandwidth_backoff_max_fraction_offset[
    (offsetof(s_network_configuration, observer.stream_bandwidth_backoff_max_fraction) == 0x104c) ? 1 : -1];
typedef char network_configuration_stream_growth_period_minimum_msec_offset[
    (offsetof(s_network_configuration, observer.stream_growth_period_minimum_msec) == 0x1054) ? 1 : -1];
typedef char network_configuration_stream_throughput_recording_period_minimum_msec_offset[
    (offsetof(s_network_configuration, observer.stream_throughput_recording_period_minimum_msec) == 0x1058) ? 1 : -1];
typedef char network_configuration_stream_congestion_offender_bandwidth_increment_bps_offset[
    (offsetof(s_network_configuration, observer.stream_congestion_offender_bandwidth_increment_bps) == 0x106c) ? 1 : -1];
typedef char network_configuration_stream_congestion_offender_timeout_msec_offset[
    (offsetof(s_network_configuration, observer.stream_congestion_offender_timeout_msec) == 0x1070) ? 1 : -1];
typedef char network_configuration_stream_growth_maximum_count_offset[
    (offsetof(s_network_configuration, observer.stream_growth_maximum_count) == 0x1074) ? 1 : -1];
typedef char network_configuration_stream_growth_maximum_fraction_offset[
    (offsetof(s_network_configuration, observer.stream_growth_maximum_fraction) == 0x1078) ? 1 : -1];
typedef char network_configuration_stream_growth_desire_maximum_offset[
    (offsetof(s_network_configuration, observer.stream_growth_desire_maximum) == 0x107c) ? 1 : -1];
typedef char network_configuration_stream_growth_desire_delay_multiplier_offset[
    (offsetof(s_network_configuration, observer.stream_growth_desire_delay_multiplier) == 0x1080) ? 1 : -1];
typedef char network_configuration_stream_growth_desire_penalty_bandwidth_multiplier_offset[
    (offsetof(s_network_configuration, observer.stream_growth_desire_penalty_bandwidth_multiplier) == 0x1084) ? 1 : -1];
typedef char network_configuration_stream_growth_backoff_rtt_event_threshold_offset[
    (offsetof(s_network_configuration, observer.stream_growth_backoff_rtt_event_threshold) == 0x1094) ? 1 : -1];
typedef char network_configuration_stream_growth_incremental_rtt_event_threshold_offset[
    (offsetof(s_network_configuration, observer.stream_growth_incremental_rtt_event_threshold) == 0x1098) ? 1 : -1];
typedef char network_configuration_stream_growth_incremental_rtt_increase_msec_offset[
    (offsetof(s_network_configuration, observer.stream_growth_incremental_rtt_increase_msec) == 0x109c) ? 1 : -1];
typedef char network_configuration_stream_cautious_expansion_limited_periods_count_offset[
    (offsetof(s_network_configuration, observer.stream_cautious_expansion_limited_periods_count) == 0x10a0) ? 1 : -1];
typedef char network_configuration_stream_cautious_expansion_instability_timeout_msec_offset[
    (offsetof(s_network_configuration, observer.stream_cautious_expansion_instability_timeout_msec) == 0x10a4) ? 1 : -1];
typedef char network_configuration_bandwidth_monitor_constriction_threshold_bps_offset[
    (offsetof(s_network_configuration, observer.bandwidth_monitor_constriction_threshold_bps) == 0x10b4) ? 1 : -1];
typedef char network_configuration_observer_client_badness_rating_threshold_offset[(offsetof(s_network_configuration, observer.client_badness_rating_threshold) == 0x10b8) ? 1 : -1];
typedef char network_configuration_bad_bandwidth_throughput_threshold_offset[
    (offsetof(s_network_configuration, observer.bad_bandwidth_throughput_threshold) == 0x10bc) ? 1 : -1];
typedef char network_configuration_observer_disable_disconnection_badness_offset[
    (offsetof(s_network_configuration, observer.disable_bad_connectivity_anticheating) == 0x10c1) ? 1 : -1];
typedef char network_configuration_observer_disable_bad_bandwidth_anticheating_offset[(offsetof(s_network_configuration, observer.disable_bad_bandwidth_anticheating) == 0x10c2) ? 1 : -1];
typedef char network_configuration_stream_wants_more_allocation_fudge_factor_offset[
    (offsetof(s_network_configuration, observer.stream_wants_more_allocation_fudge_factor) == 0x10d8) ? 1 : -1];
typedef char network_configuration_stream_wants_more_allocation_fudge_factor_small_offset[
    (offsetof(s_network_configuration, observer.stream_wants_more_allocation_fudge_factor_small) == 0x10dc) ? 1 : -1];
typedef char network_configuration_stream_maximum_instability_value_offset[
    (offsetof(s_network_configuration, observer.stream_maximum_instability_value) == 0x10e0) ? 1 : -1];
typedef char network_configuration_qos_to_live_interval_msec_offset[(offsetof(s_network_configuration, observer.qos_to_live_interval_msec) == 0x1160) ? 1 : -1];
typedef char network_configuration_master_catalog_file_download_interval_msec_offset[(offsetof(s_network_configuration, master_catalog_file_download_interval_msec) == 0x0) ? 1 : -1];
typedef char network_configuration_required_file_invalidation_check_interval_msec_offset[
    (offsetof(s_network_configuration, required_file_invalidation_check_interval_msec) == 0x4) ? 1 : -1];
typedef char network_configuration_required_file_download_retry_interval_msec_offset[
    (offsetof(s_network_configuration, required_file_download_retry_interval_msec) == 0x8) ? 1 : -1];
typedef char network_configuration_bandwidth_outlier_discard_fraction_offset[(offsetof(s_network_configuration, bandwidth.bandwidth_outlier_discard_fraction) == 0xc) ? 1 : -1];
typedef char network_configuration_bandwidth_minimum_measurement_count_offset[(offsetof(s_network_configuration, bandwidth.bandwidth_minimum_measurement_count) == 0x10) ? 1 : -1];
typedef char network_configuration_bandwidth_safety_margin_bps_offset[(offsetof(s_network_configuration, bandwidth.bandwidth_safety_margin_bps) == 0x14) ? 1 : -1];
typedef char network_configuration_bandwidth_minimum_known_good_bps_offset[(offsetof(s_network_configuration, bandwidth.bandwidth_minimum_known_good_bps) == 0x18) ? 1 : -1];
typedef char network_configuration_bandwidth_tracking_minimum_duration_msec_offset[(offsetof(s_network_configuration, bandwidth.bandwidth_tracking_minimum_duration_msec) == 0x1c) ? 1 : -1];
typedef char network_configuration_bandwidth_tracking_maximum_satiation_offset[(offsetof(s_network_configuration, bandwidth.bandwidth_tracking_maximum_satiation) == 0x20) ? 1 : -1];
typedef char network_configuration_bandwidth_dispute_minimum_count_offset[(offsetof(s_network_configuration, bandwidth.bandwidth_dispute_minimum_count) == 0x24) ? 1 : -1];
typedef char network_configuration_bandwidth_dispute_threshold_bps_offset[(offsetof(s_network_configuration, bandwidth.bandwidth_dispute_threshold_bps) == 0x28) ? 1 : -1];
typedef char network_configuration_bandwidth_dispute_increase_bps_offset[(offsetof(s_network_configuration, bandwidth.bandwidth_dispute_increase_bps) == 0x2c) ? 1 : -1];
typedef char network_configuration_host_speculative_migration_required_lobby_peer_connectivity_difference_offset[
    (offsetof(s_network_configuration, bandwidth.host_speculative_migration_required_lobby_peer_connectivity_difference) == 0x40) ? 1 : -1];
typedef char network_configuration_host_preference_connectivity_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, connectivity_multiplier) == 0x10c) ? 1 : -1];
typedef char network_configuration_host_preference_local_host_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, host_bonus) == 0x110) ? 1 : -1];
typedef char network_configuration_host_preference_peer_capacity_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, desired_hostable_peers_multiplier) == 0x114) ? 1 : -1];
typedef char network_configuration_host_preference_machine_capacity_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, maximum_hostable_peers_multiplier) == 0x118) ? 1 : -1];
typedef char network_configuration_host_preference_player_capacity_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, unbounded_hostable_peers_multiplier) == 0x11c) ? 1 : -1];
typedef char network_configuration_host_preference_latency_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, latency_table_multiplier) == 0x120) ? 1 : -1];
typedef char network_configuration_host_preference_gamestate_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, gamestate_bonus) == 0x124) ? 1 : -1];
typedef char network_configuration_host_preference_open_nat_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, open_nat_bonus) == 0x128) ? 1 : -1];
typedef char network_configuration_host_preference_flagged_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, hard_drive_bonus) == 0x12c) ? 1 : -1];
typedef char network_configuration_host_preference_player_count_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, local_user_table_multiplier) == 0x130) ? 1 : -1];
typedef char network_configuration_host_preference_quality_tier_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, host_rating_multiplier) == 0x134) ? 1 : -1];
typedef char network_configuration_host_preference_latency_tier_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, connectivity_rating_multiplier) == 0x138) ? 1 : -1];
typedef char network_configuration_host_preference_bandwidth_capacity_offset[(offsetof(s_network_configuration, bandwidth)
    + offsetof(s_bandwidth_configuration, host_preferences)
    + 3 * sizeof(s_bandwidth_configuration_host_preference_table)
    + offsetof(s_bandwidth_configuration_host_preference_table, synchronous_hostable_peers_multiplier) == 0x13c) ? 1 : -1];
typedef char network_configuration_voice_channel_bandwidth_bps_offset[(offsetof(s_network_configuration, voice_channel_bandwidth_bps) == 0x234) ? 1 : -1];
typedef char network_configuration_request_migration_start_rety_interval_msec_offset[
    (offsetof(s_network_configuration, request_migration_start_rety_interval_msec) == 0x244) ? 1 : -1];
typedef char network_configuration_request_migration_abort_rety_interval_msec_offset[
    (offsetof(s_network_configuration, request_migration_abort_rety_interval_msec) == 0x248) ? 1 : -1];
typedef char network_configuration_joining_search_qos_bps_offset[(offsetof(s_network_configuration, joining_search_qos_bps) == 0x24c) ? 1 : -1];
typedef char network_configuration_desperation_wait_time_seconds_offset[(offsetof(s_network_configuration, desperation_wait_time_seconds) == 0x254) ? 1 : -1];
typedef char network_configuration_matchmaking_strict_nat_host_percentage_offset[
    (offsetof(s_network_configuration, matchmaking_strict_nat_host_percentage) == 0x25c) ? 1 : -1];
typedef char network_configuration_squad_start_failure_give_up_time_msec_offset[
    (offsetof(s_network_configuration, matchmaking_start_failure_wait_time_ms) == 0x260) ? 1 : -1];
typedef char network_configuration_prepare_map_display_map_during_loading_offset[
    (offsetof(s_network_configuration, prepare_map_display_map_during_loading) == 0x27c) ? 1 : -1];
typedef char network_configuration_matchmaking_arbitration_registration_timeout_seconds_offset[
    (offsetof(s_network_configuration, arbitration_wait_for_establishment_and_connectivity_threshold_seconds) == 0x298) ? 1 : -1];
typedef char network_configuration_matchmaking_arbitration_completion_timeout_seconds_offset[
    (offsetof(s_network_configuration, arbitration_wait_for_completion_threshold_seconds) == 0x29c) ? 1 : -1];
typedef char network_configuration_post_match_return_to_pre_game_lobby_offset[(offsetof(s_network_configuration, post_match_return_to_pre_game_lobby) == 0x2a0) ? 1 : -1];
typedef char network_configuration_post_match_leaderboard_refresh_countdown_offset[
    (offsetof(s_network_configuration, post_match_stats_refresh_time) == 0x2a4) ? 1 : -1];
typedef char network_configuration_warning_toast_minimum_time_seconds_offset[(offsetof(s_network_configuration, warning_toast_minimum_time_seconds) == 0x2a8) ? 1 : -1];
typedef char network_configuration_simulation_aborted_host_delay_ms_offset[(offsetof(s_network_configuration, simulation_aborted_host_delay_ms) == 0x2ac) ? 1 : -1];
typedef char network_configuration_simulation_aborted_peer_delay_ms_offset[(offsetof(s_network_configuration, simulation_aborted_peer_delay_ms) == 0x2b0) ? 1 : -1];
typedef char network_configuration_session_search_wait_time_ms_offset[(offsetof(s_network_configuration, session_search_wait_time_ms) == 0x328) ? 1 : -1];
typedef char network_configuration_failed_session_search_wait_time_ms_offset[(offsetof(s_network_configuration, failed_session_search_wait_time_ms) == 0x32c) ? 1 : -1];
typedef char network_configuration_final_session_search_query_minimum_time_ms_offset[(offsetof(s_network_configuration, final_session_search_query_minimum_time_ms) == 0x330) ? 1 : -1];
typedef char network_configuration_search_stage_any_final_connection_threshold_ms_offset[(offsetof(s_network_configuration, search_stage_any_final_connection_threshold_ms) == 0x364) ? 1 : -1];
typedef char network_configuration_search_stage_any_final_mu_range_offset[(offsetof(s_network_configuration, search_stage_any_final_mu_range) == 0x368) ? 1 : -1];
typedef char network_configuration_search_stage_any_final_average_skill_range_offset[(offsetof(s_network_configuration, search_stage_any_final_average_skill_range) == 0x36c) ? 1 : -1];
typedef char network_configuration_search_stage_any_final_desired_skill_range_offset[
    (offsetof(s_network_configuration, search_stage_any_final_desired_skill_range) == 0x370) ? 1 : -1];
typedef char network_configuration_ready_for_next_match_wait_time_milliseconds_offset[(offsetof(s_network_configuration, ready_for_next_match_wait_time_milliseconds) == 0x398) ? 1 : -1];
typedef char network_configuration_stat_replication_wait_threshold_milliseconds_offset[(offsetof(s_network_configuration, stat_replication_wait_threshold_milliseconds) == 0x39c) ? 1 : -1];
typedef char network_configuration_group_in_game_qos_reply_bandwidth_bps_offset[
    (offsetof(s_network_configuration, group_in_game_qos_reply_bandwidth_bps) == 0x3b4) ? 1 : -1];
typedef char network_configuration_machine_file_refresh_seconds_offset[(offsetof(s_network_configuration, machine_file_refresh_seconds) == 0x3c0) ? 1 : -1];
typedef char network_configuration_machine_file_refresh_threshold_seconds_offset[(offsetof(s_network_configuration, machine_file_refresh_threshold_seconds) == 0x3c4) ? 1 : -1];
typedef char network_configuration_peer_join_secure_connection_timeout_offset[
    (offsetof(s_network_configuration, join_secure_connection_timeout_msec) == 0xdf8) ? 1 : -1];
typedef char network_configuration_peer_join_initial_update_timeout_offset[
    (offsetof(s_network_configuration, join_initial_update_timeout_msec) == 0xdfc) ? 1 : -1];
typedef char network_configuration_host_rejoin_accept_timeout_msec_offset[
    (offsetof(s_network_configuration, host_rejoin_accept_timeout_msec) == 0xe10) ? 1 : -1];
typedef char network_configuration_host_handoff_acknowledge_timeout_offset[
    (offsetof(s_network_configuration, host_handoff_initiate_timeout_msec) == 0xe1c) ? 1 : -1];
typedef char network_configuration_host_handoff_selection_delay_msec_offset[(offsetof(s_network_configuration, host_handoff_selection_delay_msec) == 0xe20) ? 1 : -1];
typedef char network_configuration_host_handoff_selection_timeout_msec_offset[(offsetof(s_network_configuration, host_handoff_selection_timeout_msec) == 0xe24) ? 1 : -1];
typedef char network_configuration_host_handoff_transition_timeout_offset[
    (offsetof(s_network_configuration, host_transition_timeout_msec) == 0xe28) ? 1 : -1];
typedef char network_configuration_host_reestablish_acknowledge_timeout_offset[
    (offsetof(s_network_configuration, host_reestablish_timeout_msec) == 0xe2c) ? 1 : -1];
typedef char network_configuration_election_failsafe_timeout_msec_offset[(offsetof(s_network_configuration, election_failsafe_timeout_msec) == 0xe34) ? 1 : -1];
typedef char network_configuration_election_peer_timeout_msec_offset[(offsetof(s_network_configuration, election_peer_timeout_msec) == 0xe38) ? 1 : -1];
typedef char network_configuration_election_ignore_dissension_msec_offset[
    (offsetof(s_network_configuration, election_ignore_dissension_msec) == 0xe3c) ? 1 : -1];
typedef char network_configuration_guaranteed_election_send_interval_msec_offset[(offsetof(s_network_configuration, guaranteed_election_send_interval_msec) == 0xe40) ? 1 : -1];
typedef char network_configuration_minimum_election_send_interval_msec_offset[
    (offsetof(s_network_configuration, minimum_election_send_interval_msec) == 0xe4c) ? 1 : -1];
typedef char network_configuration_channel_connect_packet_interval_offset[
    (offsetof(s_network_configuration, delivery.connect_request_interval_msec) == 0x126c) ? 1 : -1];
typedef char network_configuration_channel_connect_packet_count_offset[
    (offsetof(s_network_configuration, delivery.connect_request_count) == 0x1270) ? 1 : -1];
typedef char network_configuration_channel_connect_timeout_offset[
    (offsetof(s_network_configuration, delivery.connect_request_timeout_msec) == 0x1274) ? 1 : -1];
typedef char network_configuration_channel_establishment_timeout_offset[
    (offsetof(s_network_configuration, delivery.establish_timeout_msec) == 0x1278) ? 1 : -1];
typedef char network_configuration_packet_statistics_interval_offset[(offsetof(s_network_configuration, packet_statistics_interval) == 0x127c) ? 1 : -1];
typedef char network_configuration_latency_average_gain_bits_offset[(offsetof(s_network_configuration, latency_average_gain_bits) == 0x1290) ? 1 : -1];
typedef char network_configuration_latency_deviation_gain_bits_offset[(offsetof(s_network_configuration, latency_deviation_gain_bits) == 0x1294) ? 1 : -1];
typedef char network_configuration_stream_timeout_deviation_scale_offset[
    (offsetof(s_network_configuration, timeout_deviations) == 0x1298) ? 1 : -1];
typedef char network_configuration_timeout_minimum_tolerance_msec_offset[(offsetof(s_network_configuration, timeout_minimum_tolerance_msec) == 0x129c) ? 1 : -1];
typedef char network_configuration_timeout_minimum_msec_offset[(offsetof(s_network_configuration, timeout_minimum_msec) == 0x12a0) ? 1 : -1];
typedef char network_configuration_inactive_timeout_deviations_offset[(offsetof(s_network_configuration, inactive_timeout_deviations) == 0x12a4) ? 1 : -1];
typedef char network_configuration_inactive_timeout_minimum_tolerance_msec_offset[(offsetof(s_network_configuration, inactive_timeout_minimum_tolerance_msec) == 0x12a8) ? 1 : -1];
typedef char network_configuration_inactive_timeout_minimum_msec_offset[(offsetof(s_network_configuration, inactive_timeout_minimum_msec) == 0x12ac) ? 1 : -1];
typedef char network_configuration_initial_latency_minimum_msec_offset[(offsetof(s_network_configuration, initial_latency_minimum_msec) == 0x12b0) ? 1 : -1];
typedef char network_configuration_initial_latency_average_msec_offset[(offsetof(s_network_configuration, initial_latency_average_msec) == 0x12b4) ? 1 : -1];
typedef char network_configuration_initial_latency_deviation_msec_offset[(offsetof(s_network_configuration, initial_latency_deviation_msec) == 0x12b8) ? 1 : -1];
typedef char network_configuration_initial_timeout_msec_offset[(offsetof(s_network_configuration, initial_timeout_msec) == 0x12bc) ? 1 : -1];
typedef char network_configuration_backoff_increment_msec_offset[(offsetof(s_network_configuration, backoff_increment_msec) == 0x12c0) ? 1 : -1];
typedef char network_configuration_backoff_max_msec_offset[(offsetof(s_network_configuration, backoff_max_msec) == 0x12c4) ? 1 : -1];
typedef char network_configuration_backoff_decrement_msec_offset[(offsetof(s_network_configuration, backoff_decrement_msec) == 0x12c8) ? 1 : -1];
typedef char network_configuration_bandwidth_warning_latency_multiplier_offset[
    (offsetof(s_network_configuration, bandwidth_warning_latency_multiplier) == 0x12cc) ? 1 : -1];
typedef char network_configuration_bandwidth_warning_latency_minimum_increase_offset[
    (offsetof(s_network_configuration, bandwidth_warning_latency_minimum_increase) == 0x12d0) ? 1 : -1];
typedef char network_configuration_address_resolution_timeout_msec_offset[
    (offsetof(s_network_configuration, address_resolution_timeout_msec) == 0x12d4) ? 1 : -1];
typedef char network_configuration_ui_upload_record_threshold_offset[(offsetof(s_network_configuration, ui_upload_record_threshold) == 0x1304) ? 1 : -1];
typedef char network_configuration_ui_upload_time_threshold_offset[(offsetof(s_network_configuration, ui_upload_time_threshold) == 0x1308) ? 1 : -1];
typedef char network_configuration_record_uploads_prevent_game_from_starting_offset[
    (offsetof(s_network_configuration, record_uploads_prevent_game_from_starting) == 0x130c) ? 1 : -1];
typedef char network_configuration_ejection_cutoff_offset[(offsetof(s_network_configuration, ejection_cutoff) == 0x131c) ? 1 : -1];
typedef char network_configuration_network_heap_large_size_offset[(offsetof(s_network_configuration, network_heap_large_size) == 0x1324) ? 1 : -1];
typedef char network_configuration_network_heap_small_size_offset[(offsetof(s_network_configuration, network_heap_small_size) == 0x1328) ? 1 : -1];
typedef char network_configuration_allow_matchmaking_abort_interval_msec_offset[
    (offsetof(s_network_configuration, allow_matchmaking_abort_interval_msec) == 0x132c) ? 1 : -1];
typedef char network_configuration_disable_game_offset[(offsetof(s_network_configuration, disable_game) == 0x1634) ? 1 : -1];
typedef char network_configuration_disable_custom_games_offset[(offsetof(s_network_configuration, disable_custom_games) == 0x1635) ? 1 : -1];
typedef char network_configuration_disallow_cross_language_coop_offset[(offsetof(s_network_configuration, disallow_cross_language_coop) == 0x205e) ? 1 : -1];
typedef char network_configuration_map_entry_size[(sizeof(s_map_information) == 0x10) ? 1 : -1];
typedef char network_configuration_rank_grades_v2_offset[(offsetof(s_network_configuration, hopper_experience_for_rank) == 0x151c) ? 1 : -1];
typedef char network_configuration_rank_thresholds_v2_offset[(offsetof(s_network_configuration, hopper_skill_for_rank) == 0x15fc) ? 1 : -1];
typedef char network_configuration_map_pack_names_offset[(offsetof(s_network_configuration, dlc_paths) == 0x185c) ? 1 : -1];
typedef char network_configuration_allow_mismatched_offset[(offsetof(s_network_configuration, allow_no_hdd_network_coop) == 0x205c) ? 1 : -1];
typedef char network_configuration_latency_preference_offset[
    (offsetof(s_network_configuration, disable_prefer_good_connection_changes) == 0x205f) ? 1 : -1];
typedef char network_configuration_four_player_achievement_offset[
    (offsetof(s_network_configuration, allow_vidmaster_alpha_achievement) == 0x2060) ? 1 : -1];
typedef char network_configuration_determinism_version_offset[(offsetof(s_network_configuration, determinism_version) == 0x2064) ? 1 : -1];
typedef char network_configuration_determinism_compatible_version_offset[
    (offsetof(s_network_configuration, determinism_compatible_version) == 0x2068) ? 1 : -1];

#endif
