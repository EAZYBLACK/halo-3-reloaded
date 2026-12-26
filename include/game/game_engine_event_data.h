#ifndef GAME_GAME_ENGINE_EVENT_DATA_H
#define GAME_GAME_ENGINE_EVENT_DATA_H

#include <stddef.h>

enum
{
    _game_engine_assault_event_game_start = 0,
    _game_engine_assault_event_bomb_taken,
    _game_engine_assault_event_bomb_dropped,
    _game_engine_assault_event_bomb_returned_by_player,
    _game_engine_assault_event_bomb_returned_by_timeout,
    _game_engine_assault_event_bomb_captured,
    _game_engine_assault_event_bomb_new_defensive_team,
    _game_engine_assault_event_bomb_cannot_be_returned,
    _game_engine_assault_event_side_switch_tick,
    _game_engine_assault_event_side_switch_final_tick,
    _game_engine_assault_event_side_switch_30_seconds,
    _game_engine_assault_event_side_switch_10_seconds,
    _game_engine_assault_event_bomb_disarmed,
    _game_engine_assault_event_bomb_placed_on_enemy_post,
    _game_engine_assault_event_bomb_arming_started,
    _game_engine_assault_event_bomb_arming_completed,
    _game_engine_assault_event_bomb_contested,
    _game_engine_assault_event_neutral_bomb_returned,
    k_number_of_game_engine_assault_events
};

// values of s_game_engine_event_data::event
enum
{
    _game_engine_territories_event_game_start = 0,
    _game_engine_territories_event_territory_captured,
    _game_engine_territories_event_territory_lost,
    _game_engine_territories_event_territory_locked,
    _game_engine_territories_event_side_switch,
    k_number_of_game_engine_territories_events
};

// values of s_game_engine_event_data::event
enum
{
    _game_engine_slayer_event_game_start = 0,
    _game_engine_slayer_event_new_target,
    k_number_of_game_engine_slayer_events
};

// values of s_game_engine_event_data::event
enum
{
    _game_engine_oddball_event_game_start = 0,
    _game_engine_oddball_event_ball_spawned,
    _game_engine_oddball_event_ball_picked_up,
    _game_engine_oddball_event_ball_dropped,
    _game_engine_oddball_event_ball_reset,
    _game_engine_oddball_event_ball_tick,
    _game_engine_oddball_event_10_points_remaining,
    _game_engine_oddball_event_25_points_remaining,
    _game_engine_oddball_event_50_points_remaining,
    k_number_of_game_engine_oddball_events
};

// values of s_game_engine_event_data::event
enum
{
    _game_engine_king_event_game_start = 0,
    _game_engine_king_event_hill_controlled,
    _game_engine_king_event_hill_contested,
    _game_engine_king_event_hill_tick,
    _game_engine_king_event_hill_move,
    _game_engine_king_event_hill_controlled_team,
    _game_engine_king_event_hill_contested_team,
    k_number_of_game_engine_king_events
};

// values of s_game_engine_event_data::event
enum
{
    _game_engine_juggernaut_event_game_start = 0,
    _game_engine_juggernaut_event_new_juggernaut,
    _game_engine_juggernaut_event_zone_moved,
    _game_engine_juggernaut_event_player_kill_juggernaut,
    k_number_of_game_engine_juggernaut_events
};

// values of s_game_engine_event_data::event
enum
{
    _game_engine_infection_event_game_start = 0,
    _game_engine_infection_event_new_infection,
    _game_engine_infection_event_zombie_spawn,
    _game_engine_infection_event_alpha_zombie_spawn,
    _game_engine_infection_event_survive,
    k_number_of_game_engine_infection_events
};

// values of s_game_engine_event_data::event
enum
{
    _game_engine_vip_event_game_start = 0,
    _game_engine_vip_event_new_vip,
    _game_engine_vip_event_vip_killed,
    _game_engine_vip_event_vip_died,
    _game_engine_vip_event_side_switch,
    _game_engine_vip_event_reached_destination_area,
    _game_engine_vip_event_destination_area_moved,
    k_number_of_game_engine_vip_events
};

// values of s_game_engine_event_data::event
enum
{
    _game_engine_general_event_kill = 0,
    _game_engine_general_event_suicide,
    _game_engine_general_event_kill_teammate,
    _game_engine_general_event_victory,
    _game_engine_general_event_team_victory,
    _game_engine_general_event_unused1,
    _game_engine_general_event_unused2,
    _game_engine_general_event_one_minute_to_win,
    _game_engine_general_event_team_one_minute_to_win,
    _game_engine_general_event_half_minute_to_win,
    _game_engine_general_event_team_half_minute_to_win,
    _game_engine_general_event_player_quit,
    _game_engine_general_event_player_joined,
    _game_engine_general_event_killed_by_unknown,
    _game_engine_general_event_30_minutes_left,
    _game_engine_general_event_15_minutes_left,
    _game_engine_general_event_5_minutes_left,
    _game_engine_general_event_1_minute_left,
    _game_engine_general_event_time_expired,
    _game_engine_general_event_game_over,
    _game_engine_general_event_respawn_tick,
    _game_engine_general_event_respawn_final_tick,
    _game_engine_general_event_teleporter_used,
    _game_engine_general_event_teleporter_blocked,
    _game_engine_general_event_player_switched_team,
    _game_engine_general_event_player_rejoined,
    _game_engine_general_event_gained_lead,
    _game_engine_general_event_gained_team_lead,
    _game_engine_general_event_lost_lead,
    _game_engine_general_event_lost_team_lead,
    _game_engine_general_event_tied_leader,
    _game_engine_general_event_tied_team_leader,
    _game_engine_general_event_round_over,
    _game_engine_general_event_30_seconds_left,
    _game_engine_general_event_10_seconds_left,
    _game_engine_general_event_killed_by_falling,
    _game_engine_general_event_kill_collision,
    _game_engine_general_event_kill_melee,
    _game_engine_general_event_sudden_death,
    _game_engine_general_event_player_booted_player,
    _game_engine_general_event_kill_flag_carrier,
    _game_engine_general_event_kill_bomb_carrier,
    _game_engine_general_event_kill_sticky_grenade,
    _game_engine_general_event_kill_sniper,
    _game_engine_general_event_kill_stealth_melee,
    _game_engine_general_event_boarded_vehicle,
    _game_engine_general_event_game_start_team_notification,
    _game_engine_general_event_teleporter_telefrag,
    _game_engine_general_event_ten_seconds_to_win,
    _game_engine_general_event_team_ten_seconds_to_win,
    _game_engine_general_event_shotgun_kill_sword,
    _game_engine_general_event_kill_deadplayer,
    _game_engine_general_event_vehicle_hijack,
    _game_engine_general_event_aircraft_hijack,
    _game_engine_general_event_kill_spartanlaser,
    _game_engine_general_event_kill_flame,
    _game_engine_general_event_driver_assist_gunner,
    k_number_of_game_engine_general_events
};

enum
{
    _game_engine_flavor_event_extermination = 0,
    _game_engine_flavor_event_perfection,
    _game_engine_flavor_event_multikill_2,
    _game_engine_flavor_event_multikill_3,
    _game_engine_flavor_event_multikill_4,
    _game_engine_flavor_event_multikill_5,
    _game_engine_flavor_event_multikill_6,
    _game_engine_flavor_event_multikill_7,
    _game_engine_flavor_event_multikill_8,
    _game_engine_flavor_event_multikill_9,
    _game_engine_flavor_event_multikill_10,
    _game_engine_flavor_event_5_kills_in_a_row,
    _game_engine_flavor_event_10_kills_in_a_row,
    _game_engine_flavor_event_15_kills_in_a_row,
    _game_engine_flavor_event_20_kills_in_a_row,
    _game_engine_flavor_event_25_kills_in_a_row,
    _game_engine_flavor_event_30_kills_in_a_row,
    _game_engine_flavor_event_sniper_5,
    _game_engine_flavor_event_sniper_10,
    _game_engine_flavor_event_shotgun_5,
    _game_engine_flavor_event_shotgun_10,
    _game_engine_flavor_event_vehicle_5,
    _game_engine_flavor_event_vehicle_10,
    _game_engine_flavor_event_sword_5,
    _game_engine_flavor_event_sword_10,
    _game_engine_flavor_event_juggernaut_5,
    _game_engine_flavor_event_juggernaut_10,
    _game_engine_flavor_event_zombie_5,
    _game_engine_flavor_event_zombie_10,
    _game_engine_flavor_event_human_5,
    _game_engine_flavor_event_human_10,
    _game_engine_flavor_event_human_15,
    _game_engine_flavor_event_koth_5,
    _game_engine_flavor_event_shotgun_kill_sword,
    _game_engine_flavor_event_vehicle_impact_kill,
    _game_engine_flavor_event_vehicle_hijack,
    _game_engine_flavor_event_aircraft_hijack,
    _game_engine_flavor_event_deadplayer_kill,
    _game_engine_flavor_event_player_kill_spreeplayer,
    _game_engine_flavor_event_spartanlaser_kill,
    _game_engine_flavor_event_stickygrenade_kill,
    _game_engine_flavor_event_sniper_kill,
    _game_engine_flavor_event_bashbehind_kill,
    _game_engine_flavor_event_bash_kill,
    _game_engine_flavor_event_flame_kill,
    _game_engine_flavor_event_driver_assist_gunner,
    _game_engine_flavor_event_assault_bomb_planted,
    _game_engine_flavor_event_assault_player_kill_carrier,
    _game_engine_flavor_event_vip_player_kill_vip,
    _game_engine_flavor_event_juggernaut_player_kill_juggernaut,
    _game_engine_flavor_event_oddball_carrier_kill_player,
    _game_engine_flavor_event_ctf_flag_captured,
    _game_engine_flavor_event_ctf_flag_player_kill_carrier,
    _game_engine_flavor_event_ctf_flag_carrier_kill_player,
    _game_engine_flavor_event_infection_survive,
    _game_engine_flavor_forge_cannot_place_object,
    _game_engine_flavor_forge_theoretical_object_limit_reached,
    k_number_of_game_engine_flavor_events
};

enum
{
    _game_engine_ctf_event_game_start = 0,
    _game_engine_ctf_event_flag_taken,
    _game_engine_ctf_event_flag_grabbed_from_stand,
    _game_engine_ctf_event_flag_dropped,
    _game_engine_ctf_event_flag_returned_by_player,
    _game_engine_ctf_event_flag_returned_by_timeout,
    _game_engine_ctf_event_flag_captured,
    _game_engine_ctf_event_flag_new_defensive_team,
    _game_engine_ctf_event_flag_cannot_be_returned,
    _game_engine_ctf_event_side_switch_tick,
    _game_engine_ctf_event_side_switch_final_tick,
    _game_engine_ctf_event_side_switch_30_seconds,
    _game_engine_ctf_event_side_switch_10_seconds,
    _game_engine_ctf_event_flag_contested,
    _game_engine_ctf_event_flag_capture_faliure,
    k_number_of_game_engine_ctf_events
};

// values of s_game_engine_event_data::event_type
enum e_game_engine_event_response_category
{
    _game_engine_event_type_general = 0,
    _game_engine_event_type_flavor,
    _game_engine_event_type_slayer,
    _game_engine_event_type_ctf,
    _game_engine_event_type_oddball,
    _game_engine_event_type_unused1,
    _game_engine_event_type_king,
    _game_engine_event_type_vip,
    _game_engine_event_type_juggernaut,
    _game_engine_event_type_territories,
    _game_engine_event_type_assault,
    _game_engine_event_type_infection,
    k_number_of_game_engine_event_types
};

// Shared 40-byte event passed to game_engine_send_event and the
// simulation/event-response consumers. March's send-event assertion checks
// the identifier field. The event
// initializers store a word at +0x20 and a halfword at +0x24.
struct s_game_engine_event_data
{
    long event_type;
    long event;
    long event_identifier;
    long audience_player_index;
    long cause_player_index;
    long cause_team_index;
    long effect_player_index;
    long effect_team_index;
    long event_quantity;
    short territory_index;
};

typedef char game_engine_event_data_size[(sizeof(s_game_engine_event_data) == 40) ? 1 : -1];
typedef char game_engine_event_data_off_territory_index[(offsetof(s_game_engine_event_data, territory_index) == 0x24) ? 1 : -1];

static __forceinline void game_engine_initialize_event(long event_type, long event, s_game_engine_event_data *event_data)
{
    event_data->event_type = event_type;
    event_data->event = event;
    event_data->event_identifier = -1;
    event_data->audience_player_index = -1;
    event_data->cause_player_index = -1;
    event_data->cause_team_index = -1;
    event_data->effect_player_index = -1;
    event_data->effect_team_index = -1;
    event_data->event_quantity = 0;
    event_data->territory_index = -1;
}

#endif // GAME_GAME_ENGINE_EVENT_DATA_H
