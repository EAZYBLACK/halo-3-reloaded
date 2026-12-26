#ifndef GAME_PLAYER_TYPES_H
#define GAME_PLAYER_TYPES_H

#include <stddef.h>

#include "objects/object_reference_types.h"
#include "math/real_math_types.h"
#include "game/player_traits.h"
#include <string.h>

#include "game/player_configuration.h"
#include "game/player_flags.h"

struct game_player_options {
    bool valid;
    bool player_left_game;
    short user_index;
    long controller_index;
    s_machine_identifier machine_identifier;
    s_player_identifier player_identifier;
    s_player_configuration configuration_data;
};

// Eight recent shots are retained for each player.
struct s_player_shot_info {
    short shot_id;
    unsigned char damage_reporting_info;
    long game_time;
};

struct s_player_input_pair { long a; long b; };

struct player_datum {
    short identifier;
    unsigned long flags;
    s_player_identifier player_identifier;
    long left_game_time;
    union {
        s_machine_identifier machine;
        s_machine_identifier machine_identifier;
    };
    short machine_index;
    short machine_user_index;
    long machine_controller_index;
    s_cluster_reference cluster_reference;
    long unit_index;
    long dead_unit_index;
    long failed_teleport_unit_index;
    unsigned long latched_control_flags;
    unsigned short latched_action_flags;
    unsigned char next_spawn_control_context;
    unsigned char illegal_position_timer;
    signed char sword_exploit_timer;
    signed char melee_suppression_timer;
    signed char grenade_suppression_timer;
    real_point3d last_soft_ceiling_update_position;
    s_player_configuration configuration;
    s_player_configuration desired_configuration;
    long single_player_respawn_timer;
    bool respawn_in_progress;
    bool respawn_forced;
    long respawn_timer;
    long respawn_penalty;
    long telefrag_timer;
    long respawn_timer_seconds;
    long dead_timer;
    long grenade_recharge_timer;
    long aim_assist_object_index;
    long aim_assist_timestamp;
    short sprint_timer;
    short sprint_decay_timer;
    short vehicle_ban_timer;
    long cached_target_object_index;
    short cached_target_model_target_index;
    unsigned char tracked_target_timer;
    unsigned char locked_target_timer;
    long cached_target_untargeted_ticks;
    short recently_spawned_timer;
    unsigned char recently_spawned_timer_is_initial_spawn;
    signed char campaign_player_slot;
    long active_camo_activation_time;
    float active_camo_duration_seconds;
    // multiplayer:
    long player_display_index;
    short teleporter_index;
    signed char in_vehicle_timer;
    signed char without_unit_timer;
    signed char with_unit_timer;
    bool was_crouched;
    bool is_crouched;
    short player_display_count;
    short remaining_lives;
    long last_betrayer_player_index;
    long time_of_death;
    c_player_traits player_traits;
    long powerup_pickup_time[3];
    long dead_camera_target_player_index;
    // multiplayer, map editor data:
    bool player_locked_for_manipulation;
    union {
        struct { s_player_input_pair roll_distance_amount; s_player_input_pair yaw_pitch_angles; };
        struct { float editor_distance; float editor_rotation_z; float editor_rotation_x; float editor_rotation_y; };
    };
    // multiplayer, king player info:
    short ticks_on_hill;
    short ticks_outside_hill;
    unsigned short ticks_on_hill_contested;
    unsigned short : 16;
    unsigned char needler_kill_count;
    unsigned char headshot_kill_count;
    // achievement tracking data:
    unsigned char streak_damage_reporting_info[5];
    long last_evicted_vehicle_index;
    long last_evicted_vehicle_game_time;
    s_player_shot_info shot_info[8];
    unsigned short spawn_count;
};

typedef char player_types_input_pair_size[(sizeof(s_player_input_pair) == 8) ? 1 : -1];
typedef char player_types_off_coop_respawn[(offsetof(player_datum, single_player_respawn_timer) == 0x270) ? 1 : -1];
typedef char player_types_off_tracking[(offsetof(player_datum, cached_target_object_index) == 0x2a0) ? 1 : -1];
typedef char player_types_editor_distance_offset[(offsetof(player_datum, editor_distance) == 0x300) ? 1 : -1];
typedef char player_types_editor_rotation_x_offset[(offsetof(player_datum, editor_rotation_x) == 0x308) ? 1 : -1];
typedef char player_types_editor_rotation_y_offset[(offsetof(player_datum, editor_rotation_y) == 0x30c) ? 1 : -1];
typedef char player_types_off_input[(offsetof(player_datum, roll_distance_amount) == 0x300) ? 1 : -1];
typedef char player_types_off_input_end[(offsetof(player_datum, needler_kill_count) == 0x318) ? 1 : -1];
typedef char player_types_off_achievement_kill_counters[(offsetof(player_datum, needler_kill_count) == 0x318) ? 1 : -1];
typedef char player_types_size_id[(sizeof(s_player_identifier) == 8) ? 1 : -1];
typedef char player_types_size_machine[(sizeof(s_machine_identifier) == 6) ? 1 : -1];
typedef char player_types_size_emblem[(sizeof(s_emblem_info) == 8) ? 1 : -1];
typedef char player_types_size_appearance[(sizeof(s_player_appearance) == 30) ? 1 : -1];
typedef char player_types_size_client[(sizeof(s_player_configuration_from_client) == 0xc8) ? 1 : -1];
typedef char player_types_size_host[(sizeof(s_player_configuration_from_host) == 0x48) ? 1 : -1];
typedef char player_types_host_player_name_offset[(offsetof(s_player_configuration_from_host, player_name) == 0) ? 1 : -1];
typedef char player_types_size_config[(sizeof(s_player_configuration) == 0x110) ? 1 : -1];
typedef char player_types_size_options[(sizeof(game_player_options) == 0x128) ? 1 : -1];
typedef char player_types_respawn_target_offset[(offsetof(player_datum, dead_camera_target_player_index) == 0x2f8) ? 1 : -1];
typedef char player_types_spawn_count_offset[(offsetof(player_datum, spawn_count) == 0x368) ? 1 : -1];
typedef char player_types_size_datum[(sizeof(player_datum) == 0x370) ? 1 : -1];
typedef char player_types_size_shot[(sizeof(s_player_shot_info) == 8) ? 1 : -1];
typedef char player_types_off_respawn_penalty[(offsetof(player_datum, respawn_penalty) == 0x27c) ? 1 : -1];
typedef char player_types_off_campaign_slot[(offsetof(player_datum, campaign_player_slot) == 0x2af) ? 1 : -1];
typedef char player_types_off_active_camo_activation_time[(offsetof(player_datum, active_camo_activation_time) == 0x2b0) ? 1 : -1];
typedef char player_types_off_active_camo_duration_seconds[(offsetof(player_datum, active_camo_duration_seconds) == 0x2b4) ? 1 : -1];
typedef char player_types_off_dead_timer[(offsetof(player_datum, dead_timer) == 0x288) ? 1 : -1];
typedef char player_types_off_time_of_death[(offsetof(player_datum, time_of_death) == 0x2cc) ? 1 : -1];
typedef char player_types_off_streak_damage_reporting_info[(offsetof(player_datum, streak_damage_reporting_info) == 0x31a) ? 1 : -1];
typedef char player_types_off_vehicle_exit[(offsetof(player_datum, last_evicted_vehicle_index) == 0x320) ? 1 : -1];
typedef char player_types_off_vehicle_exit_time[(offsetof(player_datum, last_evicted_vehicle_game_time) == 0x324) ? 1 : -1];
typedef char player_types_off_shot_info[(offsetof(player_datum, shot_info) == 0x328) ? 1 : -1];
typedef char player_types_off_unit[(offsetof(player_datum, unit_index) == 0x28) ? 1 : -1];
typedef char player_types_off_grenade_recovery[(offsetof(player_datum, grenade_suppression_timer) == 0x3e) ? 1 : -1];
typedef char player_types_off_last_soft_ceiling_update_position[(offsetof(player_datum, last_soft_ceiling_update_position) == 0x40) ? 1 : -1];
typedef char player_types_off_team[(offsetof(player_datum, configuration.host.team_index) == 0x138) ? 1 : -1];
typedef char player_types_off_desired[(offsetof(player_datum, desired_configuration) == 0x160) ? 1 : -1];
typedef char player_types_off_respawn[(offsetof(player_datum, respawn_timer) == 0x278) ? 1 : -1];
typedef char player_types_off_remaining_lives[(offsetof(player_datum, remaining_lives) == 0x2c6) ? 1 : -1];
typedef char player_types_off_player_traits[(offsetof(player_datum, player_traits) == 0x2d0) ? 1 : -1];
typedef char player_types_off_powerup[(offsetof(player_datum, powerup_pickup_time) == 0x2ec) ? 1 : -1];
typedef char player_types_off_client_global_statistics[(offsetof(s_player_configuration_from_client, global_statistics) == 0x70) ? 1 : -1];
typedef char player_types_off_client_bungienet_user[(offsetof(s_player_configuration_from_client, bungienet_user) == 0x54) ? 1 : -1];
typedef char player_types_off_client_experience_growth_banned[(offsetof(s_player_configuration_from_client, experience_growth_banned) == 0x6c) ? 1 : -1];
typedef char player_types_off_client_displayed_statistics[(offsetof(s_player_configuration_from_client, displayed_statistics) == 0x80) ? 1 : -1];
typedef char player_types_off_client_hopper_statistics[(offsetof(s_player_configuration_from_client, hopper_statistics) == 0xac) ? 1 : -1];
typedef char player_types_off_host_calculated_statistics[(offsetof(s_player_configuration_from_host, calculated_statistics) == 0x28) ? 1 : -1];

typedef char player_types_off_melee_remaining[(offsetof(player_datum, melee_suppression_timer) == 0x3d) ? 1 : -1];
typedef char player_types_off_tracking_warning[(offsetof(player_datum, tracked_target_timer) == 0x2a6) ? 1 : -1];
typedef char player_types_off_locking_warning[(offsetof(player_datum, locked_target_timer) == 0x2a7) ? 1 : -1];

typedef char player_types_previous_crouch_offset[(offsetof(player_datum, was_crouched) == 0x2c1) ? 1 : -1];
typedef char player_types_crouch_offset[(offsetof(player_datum, is_crouched) == 0x2c2) ? 1 : -1];

typedef char player_king_ticks_offset[(offsetof(player_datum, ticks_on_hill) == 0x310) ? 1 : -1];
typedef char player_king_outside_ticks_offset[(offsetof(player_datum, ticks_outside_hill) == 0x312) ? 1 : -1];
typedef char player_king_counter_offset[(offsetof(player_datum, ticks_on_hill_contested) == 0x314) ? 1 : -1];

#endif // GAME_PLAYER_TYPES_H
