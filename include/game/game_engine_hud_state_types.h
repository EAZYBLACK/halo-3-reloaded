#ifndef GAME_GAME_ENGINE_HUD_STATE_TYPES_H
#define GAME_GAME_ENGINE_HUD_STATE_TYPES_H
#include "tag_files/tag_types.h"
#include <stddef.h>
// Original-platform MultiplayerGlobals.StateResponse (TagTool), 0x24 bytes.
struct s_game_engine_status_response {
    unsigned short flags;
    unsigned short alignment2;
    short state;
    unsigned short alignment6;
    long ffa_message;
    long team_message;
    s_tag_reference sound;
    long sound_repeat_time;
};
typedef char hud_state_size[(sizeof(s_game_engine_status_response) == 36) ? 1 : -1];
typedef char hud_state_message_offset[(offsetof(s_game_engine_status_response, ffa_message) == 8) ? 1 : -1];
#endif
