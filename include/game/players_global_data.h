#ifndef GAME_PLAYERS_GLOBAL_DATA_H
#define GAME_PLAYERS_GLOBAL_DATA_H

struct players_global_data;

// Thread-local players globals, owned by players.cpp.
extern __declspec(thread) players_global_data *players_globals;

#endif // GAME_PLAYERS_GLOBAL_DATA_H
