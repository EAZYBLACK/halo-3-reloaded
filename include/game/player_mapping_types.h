#ifndef GAME_PLAYER_MAPPING_TYPES_H
#define GAME_PLAYER_MAPPING_TYPES_H

#include "game/player_masks_types.h"

// The thread-local player mapping globals (memory/tls_globals.h: slot player_mapping_globals, tls_player_mapping_globals()).
// 0xe8 bytes. Layout and names as players.cpp (which owns the allocator), units.cpp and render_objects.cpp all
// declare them; each player's controller is player_input_controller_mapping[absolute player index].
struct s_player_mapping_globals
{
    short active_input_user_count;
    short active_input_controller_count;
    long input_user_player_mapping[4];
    long input_user_unit_mapping[4];
    long input_controller_player_mapping[4];
    long player_input_controller_mapping[16];
    long player_input_user_mapping[16];
    short active_output_user_count;
    long output_user_player_mapping[4];
    long output_user_unit_mapping[4];
    s_player_masks player_output_user_mapping;
};

typedef char user_globals_size[(sizeof(s_player_mapping_globals) == 0xe8) ? 1 : -1];

#endif // GAME_PLAYER_MAPPING_TYPES_H
