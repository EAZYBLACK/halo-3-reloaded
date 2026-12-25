#ifndef GAME_GAME_ENGINE_END_CONDITION_H
#define GAME_GAME_ENGINE_END_CONDITION_H

// Values used by game_engine, hs_function, and the sandbox engine.
// Names below 19 are March k_game_engine_end_conditions strings verbatim.
enum e_game_engine_end_condition
{
    _game_engine_end_default = 0,
    _game_engine_game_end_scripting = 1,
    _game_engine_round_end_team_scoring = 5,
    _game_engine_round_end_scoring = 6,
    _game_engine_game_end_rounds = 7,
    _game_engine_game_end_rounds_team_early_victory = 8,
    _game_engine_game_end_rounds_early_victory = 9,
    _game_engine_game_end_rounds_exceeded = 10,
    _game_engine_round_end_time_ran_out = 11,
    _game_engine_game_end_external = 12,
    _game_engine_game_end_invalid_team_mapping = 13,
    _game_engine_game_end_exceeded_maximum_rounds = 15,
    game_engine_end_condition_juggernaut_out_of_lives = 17,
    game_engine_end_condition_lone_juggernaut = 18,
    // March k_game_engine_end_conditions[20] "round_end_infection" (Sept drops March [19], shifting 19+ down one).
    _game_engine_round_end_infection = 19,
    // Side-switch CTF ends the round when the defending team is eliminated (c_ctf_engine::update).
    _game_engine_round_end_ctf_sides = 20,
    _game_engine_round_end_editor_change_mode = 22,
    _game_engine_round_end_vip_killed = 23
};

#endif
