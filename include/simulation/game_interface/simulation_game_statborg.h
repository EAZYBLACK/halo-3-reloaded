#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_STATBORG_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_STATBORG_H

enum e_simulation_game_statborg_update
{
    _simulation_game_statborg_update_first_player_bit = 0,
    _simulation_game_statborg_update_last_player_bit = 15,
    _simulation_game_statborg_update_first_team_bit,
    _simulation_game_statborg_update_last_team_bit = 23,
    _simulation_game_statborg_update_finalized_bit
};

#endif
