#ifndef SAVED_GAMES_GAME_STATE_HEADER_TYPES_H
#define SAVED_GAMES_GAME_STATE_HEADER_TYPES_H

#include "game/game_options.h"
#include "networking/logic/storage/network_http_request_hash.h"
#include "scenario/scenario_game_state.h"

// Live game states and saved games start with this header.
struct game_state_header {
    long allocation_size_checksum;
    unsigned long base_address;     // game_state_globals.base_address when the state was written
    char map_name[256];
    char build_number[32];
    unsigned long cache_file_checksum;
    game_options options;
    s_scenario_game_state scenario_game_state;
    long unused2[4];
    unsigned char random_salt[20];
    s_network_http_request_hash gamestate_hash;
    __forceinline game_state_header() {}
};

typedef char saved_game_header_players_offset[(offsetof(game_state_header, options) + offsetof(game_options, players) == 0xe6c0) ? 1 : -1];

typedef char game_state_header_size_check[(sizeof(game_state_header) == 0xf998) ? 1 : -1];
typedef char game_state_header_options_offset[(offsetof(game_state_header, options) == 0x130) ? 1 : -1];
typedef char game_state_header_scenario_offset[(offsetof(game_state_header, scenario_game_state) == 0xf940) ? 1 : -1];
typedef char game_state_header_salt_offset[(offsetof(game_state_header, random_salt) == 0xf96c) ? 1 : -1];
typedef char game_state_header_hash_offset[(offsetof(game_state_header, gamestate_hash) == 0xf980) ? 1 : -1];

#endif
