#ifndef GAME_GAME_ENGINE_KILL_HANDLER_H
#define GAME_GAME_ENGINE_KILL_HANDLER_H

#include "cseries/cseries.h"
#include "game/game_engine_kill_flags_types.h"

extern "C" void game_engine_player_killed_player(void *engine, long killing_player_index, long killing_object_index,
    long dead_player_index, bool friendly_fire, c_flags<e_game_engine_kill_flags, long, 24> special_kill_flags, long consecutive_kill_count);

#endif
