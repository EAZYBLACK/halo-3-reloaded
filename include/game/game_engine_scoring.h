#ifndef GAME_GAME_ENGINE_SCORING_H
#define GAME_GAME_ENGINE_SCORING_H

#include "game/game_types.h"

enum
{
    _team_scoring_sum = 0,
    _team_scoring_minimum,
    _team_scoring_maximum,
    k_number_of_team_scoring_settings
};

enum e_game_engine_score_comparison_key
{
    _game_engine_rank_compare_key_left_game = 0,
    _game_engine_rank_compare_key_connecting_to_game = 1,
    _game_engine_rank_compare_key_out_of_lives = 2,
    _game_engine_rank_compare_key_observer = 3,
    _game_engine_rank_compare_key_rounds_won = 4,
    _game_engine_rank_compare_key_round_score = 5,
    _game_engine_rank_compare_key_total_score = 6,
    _game_engine_rank_compare_key_kills = 7,
    _game_engine_rank_compare_key_deaths = 8,
    _game_engine_rank_compare_key_assists = 9,
    _game_engine_rank_compare_key_team_active = 10,
    _game_engine_rank_compare_key_team_out_of_lives = 11,
    _game_engine_rank_compare_key_team_rounds_won = 12,
    _game_engine_rank_compare_key_team_round_score = 13,
    _game_engine_rank_compare_key_team_total_score = 14,
    _game_engine_rank_compare_key_team_kills = 15,
    _game_engine_rank_compare_key_team_deaths = 16,
    _game_engine_rank_compare_key_team_assists = 17,
    _game_engine_rank_compare_key_team_index = 18,
    _game_engine_rank_compare_key_game_type_custom_player = 19,
    _game_engine_rank_compare_key_game_type_custom_team = 20,
};

// Functions defined in tu/blamlibxbox/game_engine_scoring.cpp.

struct s_game_engine_score_list;

long game_engine_scoring_get_player_compound_rank(long player_index, long scoring_type);
void game_engine_scoring_build_score_list(s_game_engine_score_list *out_list, long scoring_type, bool used_for_display);
long game_engine_get_best_player_score(void);
void game_engine_scoring_update_leaders_internal(s_game_engine_score_list *old_list, s_game_engine_score_list *new_list);
extern "C" long game_engine_scoring_get_team_compound_rank(long team_index, long scoring_type);
bool game_engine_scoring_sort_players_compare_function(long player_index_a, long player_index_b, const void *compare_data);
extern "C" long game_engine_scoring_build_player_compound_rank_from_score_list(long player_index, const s_game_engine_score_list *score_list, unsigned long scoring_type);

struct s_team_comparison;

long game_engine_scoring_compare_teams_by_key(e_game_team team_index_a, e_game_team team_index_b, char key, bool building_list_for_display);
extern "C" bool game_engine_scoring_sort_teams_compare_function(e_game_team team_index_a, e_game_team team_index_b, const s_team_comparison *compare_data);
extern "C" long game_engine_scoring_build_team_compound_rank_from_score_list(e_game_team team_index, const s_game_engine_score_list *teams, unsigned long scoring_type);

// The score-sort key strings game_engine_scoring.cpp reads from .rdata, one per sort mode.
extern "C" {
extern const char k_game_engine_scoring_keys_default[];
extern const char k_game_engine_scoring_keys_mode0[];
extern const char k_game_engine_scoring_keys_mode1[];
}

#endif // GAME_GAME_ENGINE_SCORING_H
