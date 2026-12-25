#ifndef GAME_GAME_ENGINE_ASSAULT_GLOBALS_H
#define GAME_GAME_ENGINE_ASSAULT_GLOBALS_H

#include "game/game_engine_scoring_globals.h"

typedef char assault_goal_areas_by_team_designator_offset[(offsetof(s_game_engine_globals, assault.goal_areas_by_team_designator) == 0xe18c) ? 1 : -1];
typedef char assault_spawn_areas_by_team_designator_offset[(offsetof(s_game_engine_globals, assault.spawn_areas_by_team_designator) == 0xeca8) ? 1 : -1];
typedef char assault_suppress_reset_message_offset[(offsetof(s_game_engine_globals, assault.suppress_reset_message) == 0xf7c4) ? 1 : -1];
typedef char assault_defensive_team_index_offset[(offsetof(s_game_engine_globals, assault.defensive_team_index) == 0xf7c8) ? 1 : -1];
typedef char assault_helper_flags_offset[(offsetof(s_game_engine_globals, assault.helper_flags) == 0xf7d4) ? 1 : -1];
typedef char assault_arming_or_disarming_timer_offset[(offsetof(s_game_engine_globals, assault.arming_or_disarming_timer) == 0xf7d8) ? 1 : -1];
typedef char assault_bomb_reset_timer_offset[(offsetof(s_game_engine_globals, assault.bomb_reset_timer) == 0xf7fc) ? 1 : -1];
typedef char assault_bomb_flags_offset[(offsetof(s_game_engine_globals, assault.bomb_flags) == 0xf80e) ? 1 : -1];
typedef char assault_player_that_placed_bomb_offset[(offsetof(s_game_engine_globals, assault.player_that_placed_bomb) == 0xf818) ? 1 : -1];
typedef char assault_assault_timeout_return_second_counter_offset[(offsetof(s_game_engine_globals, assault.assault_timeout_return_second_counter) == 0xf83c) ? 1 : -1];

class c_game_engine_assault_variant;
extern "C" { extern c_game_engine_assault_variant *g_assault_variant; }

#endif
