#ifndef GAME_GAME_ENGINE_END_CONDITION_H
#define GAME_GAME_ENGINE_END_CONDITION_H

// Values used by game_engine, hs_function, and the sandbox engine.
// Names below 19 are March k_game_engine_end_conditions strings verbatim.
enum e_game_engine_end_condition
{
    _game_engine_end_default = 0,
    _game_engine_game_end_scripting,
    _game_engine_should_end_not_enough_living,
    _game_engine_should_end_all_dead,
    _game_engine_should_end_current_engine_override,
    _game_engine_round_end_team_scoring,
    _game_engine_round_end_scoring,
    _game_engine_game_end_rounds,
    _game_engine_game_end_rounds_team_early_victory,
    _game_engine_game_end_rounds_early_victory,
    _game_engine_game_end_rounds_exceeded,
    _game_engine_round_end_time_ran_out,
    _game_engine_game_end_external,
    _game_engine_game_end_invalid_team_mapping,
    _game_engine_game_end_due_to_automation,
    _game_engine_game_end_exceeded_maximum_rounds,
    _game_engine_round_end_juggernaut_left,
    game_engine_end_condition_juggernaut_out_of_lives,
    game_engine_end_condition_lone_juggernaut,
    // March k_game_engine_end_conditions[20] "round_end_infection" (Sept drops March [19], shifting 19+ down one).
    _game_engine_round_end_infection,
    // Side-switch CTF ends the round when the defending team is eliminated (c_ctf_engine::update).
    _game_engine_round_end_ctf_sides,
    _game_engine_round_end_editor_reset,
    _game_engine_round_end_editor_change_mode,
    _game_engine_round_end_vip_killed,
    k_game_engine_game_end_condition_count
};

#endif
