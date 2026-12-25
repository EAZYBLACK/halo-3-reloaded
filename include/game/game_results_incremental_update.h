#ifndef GAME_GAME_RESULTS_INCREMENTAL_UPDATE_H
#define GAME_GAME_RESULTS_INCREMENTAL_UPDATE_H

#include "game/game_results_packet.h"
#include <stddef.h>

struct s_game_results_incremental_update
{
    bool started;
    long start_time;
    bool finished;
    long finish_time;
    bool finalized;
    s_game_results_player_data_update players[16];
    s_game_results_team_data_update teams[16];
    s_game_results_player_statistics_update player_statistics[16];
    s_game_results_player_vs_player_statistics_update player_vs_player_statistics[16][16];
    s_game_results_team_statistics_update team_statistics[16];
    s_game_results_machine_data_update machines[16];
};

typedef char game_results_incremental_update_size[(sizeof(s_game_results_incremental_update) == 25560) ? 1 : -1];
typedef char game_results_incremental_update_players_offset[(offsetof(s_game_results_incremental_update, players) == 24) ? 1 : -1];
typedef char game_results_incremental_update_machines_offset[(offsetof(s_game_results_incremental_update, machines) == 0x6258) ? 1 : -1];

#endif
