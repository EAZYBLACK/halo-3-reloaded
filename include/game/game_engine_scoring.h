#ifndef GAME_GAME_ENGINE_SCORING_H
#define GAME_GAME_ENGINE_SCORING_H

#include "game/game_types.h"

enum e_game_engine_score_comparison_key
{
    _game_engine_score_key_player_playing = 0,
    _game_engine_score_key_player_active = 1,
    _game_engine_score_key_player_alive = 2,
    _game_engine_score_key_player_reserved = 3,
    _game_engine_score_key_player_round_score = 4,
    _game_engine_score_key_player_score = 5,
    _game_engine_score_key_player_stat_1 = 6,
    _game_engine_score_key_player_kills = 7,
    _game_engine_score_key_player_deaths = 8,
    _game_engine_score_key_player_assists = 9,
    _game_engine_score_key_team_active = 10,
    _game_engine_score_key_team_alive = 11,
    _game_engine_score_key_team_round_score = 12,
    _game_engine_score_key_team_score = 13,
    _game_engine_score_key_team_stat_1 = 14,
    _game_engine_score_key_team_kills = 15,
    _game_engine_score_key_team_deaths = 16,
    _game_engine_score_key_team_assists = 17,
    _game_engine_score_key_team_index = 18,
    _game_engine_score_key_player_engine = 19,
    _game_engine_score_key_team_engine = 20,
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
