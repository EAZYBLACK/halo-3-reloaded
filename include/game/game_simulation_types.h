#ifndef GAME_GAME_SIMULATION_TYPES_H
#define GAME_GAME_SIMULATION_TYPES_H

enum e_game_simulation_type
{
    _game_simulation_none = 0,
    _game_simulation_local,
    _game_simulation_synchronous_client,
    _game_simulation_synchronous_server,
    _game_simulation_distributed_client,
    _game_simulation_distributed_server,
    k_game_simulation_count
};

#endif // GAME_GAME_SIMULATION_TYPES_H
