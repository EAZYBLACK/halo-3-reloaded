#ifndef GAME_GAME_ENGINE_JUGGERNAUT_TYPES_H
#define GAME_GAME_ENGINE_JUGGERNAUT_TYPES_H

#include "game/game_engine_area_set_types.h"
#include "memory/static_arrays.h"
#include "networking/simulation/simulation_game_engine_globals.h"

struct s_juggernaut_spawn_state {
    int juggernaut_player_index;
    unsigned short juggernaut_delay_seconds;
    unsigned char juggernaut_visited_zone;
    char padding;
    int juggernaut_delay_ticks;
    c_area_set<c_area, 12> zones;
    c_static_array<long, 16> kills;
    // TU2: the juggernaut as of the last engine update (-1 while a new juggernaut's delay timer runs).
    // Local only (not in the simulation update); kills and team_is_enemy use it when the game's
    // determinism version is newer than 1.
    long juggernaut_player_index_at_game_update_start;
};


typedef char juggernaut_spawn_zones_offset[(offsetof(s_juggernaut_spawn_state, zones) == 0xc) ? 1 : -1];
typedef char juggernaut_spawn_active_player_offset[(offsetof(s_juggernaut_spawn_state, juggernaut_player_index_at_game_update_start) == 0x50c) ? 1 : -1];
typedef char juggernaut_spawn_size[(sizeof(s_juggernaut_spawn_state) == 0x510) ? 1 : -1];

#include "game/game_engine_scoring_globals.h"

__forceinline s_juggernaut_spawn_state &s_game_engine_globals::juggernaut()
{
    return *(s_juggernaut_spawn_state *)multiplayer_globals_storage;
}

struct s_juggernaut_simulation_state {
    s_game_engine_state_data global_state;
    short juggernaut_absolute_player_index;
    unsigned char juggernaut_delay_seconds;
    unsigned char juggernaut_has_visited_zone;
};

typedef char juggernaut_simulation_player_offset[(offsetof(s_juggernaut_simulation_state, juggernaut_absolute_player_index) == 0x2c) ? 1 : -1];

#endif // GAME_GAME_ENGINE_JUGGERNAUT_TYPES_H
