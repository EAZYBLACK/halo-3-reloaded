#ifndef GAME_GAME_SIMULATION_INLINE_H
#define GAME_GAME_SIMULATION_INLINE_H
#include "game/game_globals_storage.h"
#include "game/game_simulation_types.h"
static __forceinline bool game_is_predicted()
{
    bool result = false;
    if (tls_game_globals()->options.game_simulation == _game_simulation_distributed_client) result = true;
    return result;
}
static __forceinline bool game_is_authoritative() { return !game_is_predicted(); }
#endif
