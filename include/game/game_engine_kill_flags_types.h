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

    k_number_of_game_engine_kill_flags = 24
};

#endif // GAME_GAME_ENGINE_KILL_FLAGS_TYPES_H
