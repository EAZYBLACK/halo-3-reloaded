#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_INTERFACE_GLOBALS_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_INTERFACE_GLOBALS_H

struct object_header_datum;
struct s_data_array;

// Retain this shared legacy C++ TLS linkage until its other users migrate together.
#include "networking/simulation/simulation_game_engine_globals.h"
#include "objects/object_header_data.h"
#include "game/player_data.h"
extern "C" {
}

#endif // SIMULATION_GAME_INTERFACE_SIMULATION_GAME_INTERFACE_GLOBALS_H
