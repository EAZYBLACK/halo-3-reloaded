#ifndef GAME_GAME_ENGINE_EVENTS_H
#define GAME_GAME_ENGINE_EVENTS_H

enum e_game_results_medal
{
    _game_results_medal_extermination = 0,
    _game_results_medal_perfection,
    _game_results_medal_multiple_kill_2,
    _game_results_medal_multiple_kill_3,
    _game_results_medal_multiple_kill_4,
    _game_results_medal_multiple_kill_5,
    _game_results_medal_multiple_kill_6,
    _game_results_medal_multiple_kill_7,
    _game_results_medal_multiple_kill_8,
    _game_results_medal_multiple_kill_9,
    _game_results_medal_multiple_kill_10,
    _game_results_medal_5_kills_in_a_row,
    _game_results_medal_10_kills_in_a_row,
    _game_results_medal_15_kills_in_a_row,
    _game_results_medal_20_kills_in_a_row,
    _game_results_medal_25_kills_in_a_row,
    _game_results_medal_30_kills_in_a_row,
    _game_results_medal_sniper_kill_5,
    _game_results_medal_sniper_kill_10,
    _game_results_medal_shotgun_kill_5,
    _game_results_medal_shotgun_kill_10,
    _game_results_medal_collision_kill_5,
    _game_results_medal_collision_kill_10,
    _game_results_medal_sword_kill_5,
    _game_results_medal_sword_kill_10,
    _game_results_medal_juggernaut_kill_5,
    _game_results_medal_juggernaut_kill_10,
    _game_results_medal_zombie_kill_human_5,
    _game_results_medal_zombie_kill_human_10,
    _game_results_medal_human_kill_zombie_5,
    _game_results_medal_human_kill_zombie_10,
    _game_results_medal_human_kill_zombie_15,
    _game_results_medal_koth_kill_defence_5,
    _game_results_medal_shotgun_kill_sword,
    _game_results_medal_vehicle_impact_kill,
    _game_results_medal_vehicle_hijack,
    _game_results_medal_aircraft_hijack,
    _game_results_medal_deadplayer_kill,
    _game_results_medal_player_kill_spreeplayer,
    _game_results_medal_spartanlaser_kill,
    _game_results_medal_stickygrenade_kill,
    _game_results_medal_sniper_kill,
    _game_results_medal_bashbehind_kill,
    _game_results_medal_bash_kill,
    _game_results_medal_flame_kill,
    _game_results_medal_driver_assist_gunner,
    _game_results_medal_assault_bomb_planted,
    _game_results_medal_assault_player_kill_carrier,
    _game_results_medal_vip_player_kill_vip,
    _game_results_medal_juggernaut_player_kill_juggernaut,
    _game_results_medal_oddball_carrier_kill_player,
    _game_results_medal_ctf_flag_captured,
    _game_results_medal_ctf_flag_player_kill_carrier,
    _game_results_medal_ctf_flag_carrier_kill_player,
    _game_results_medal_infection_survive,
    _game_results_medal_unused1,
    _game_results_medal_unused2,
    _game_results_medal_unused3,
    k_game_results_medal_count
};

struct s_game_engine_event_data;

void game_engine_send_event(s_game_engine_event_data *event_data);
void game_engine_award_medal(
    int medal, int player_absolute_index, long cause_player_index, long effect_player_index, int *kill_flags);

#endif // GAME_GAME_ENGINE_EVENTS_H
