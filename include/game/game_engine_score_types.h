#ifndef GAME_GAME_ENGINE_SCORE_TYPES_H
#define GAME_GAME_ENGINE_SCORE_TYPES_H

#include <string.h>

struct s_game_engine_score_list
{
    long player_indices[16];
    long team_indices[8];
    char player_compound_ranks[16];
    char team_compound_ranks[8];
    short player_count;
    short team_count;
};

struct s_game_engine_score_cache
{
    __forceinline s_game_engine_score_cache()
    {
        last_ranking_calculation_tick = -1;
        memset(&score_list, 0, sizeof(score_list));
    }

    long last_ranking_calculation_tick;
    s_game_engine_score_list score_list;
};

extern "C" {
extern s_game_engine_score_cache g_game_engine_score_cache[2];
}

#endif // GAME_GAME_ENGINE_SCORE_TYPES_H
