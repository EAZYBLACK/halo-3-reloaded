#ifndef GAME_GAME_ENGINE_KILL_FLAGS_TYPES_H
#define GAME_GAME_ENGINE_KILL_FLAGS_TYPES_H

enum e_game_engine_kill_flags
{
    _game_engine_special_kill_melee_bit = 0,
    _game_engine_special_kill_assassination_bit,
    _game_engine_special_kill_collision_bit,
    _game_engine_special_kill_sticky_grenade_bit,
    _game_engine_special_kill_headshot_bit,
    _game_engine_special_kill_leader_killed_bit,
    _game_engine_special_kill_team_elimination_bit,
    _game_engine_special_kill_ffa_elimination_bit,
    _game_engine_special_kill_multikill_2_bit,
    _game_engine_special_kill_multikill_3_bit,
    _game_engine_special_kill_multikill_4_bit,
    _game_engine_special_kill_multikill_5_bit,
    _game_engine_special_kill_multikill_6_bit,
    _game_engine_special_kill_multikill_7_bit,
    _game_engine_special_kill_multikill_8_bit,
    _game_engine_special_kill_multikill_9_bit,
    _game_engine_special_kill_multikill_10_bit,
    _game_engine_special_kill_5_in_a_row_bit,
    _game_engine_special_kill_10_in_a_row_bit,
    _game_engine_special_kill_15_in_a_row_bit,
    _game_engine_special_kill_20_in_a_row_bit,
    _game_engine_special_kill_25_in_a_row_bit,
    _game_engine_special_kill_30_in_a_row_bit,
    _game_engine_special_extermination,
    _game_engine_special_perfection,
    k_number_of_game_engine_kill_flags = 24
};

#endif // GAME_GAME_ENGINE_KILL_FLAGS_TYPES_H
