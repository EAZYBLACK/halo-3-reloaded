#ifndef SOUND_GAME_SOUND_PLAYER_EFFECTS_DEFINITIONS_H
#define SOUND_GAME_SOUND_PLAYER_EFFECTS_DEFINITIONS_H

#include "cseries/cseries_types.h"
#include "objects/damage_response_definition.h"

struct s_damage_effect_sound_effect_definition
{
    string_id effect_id;
    float effect_time;
    c_function_definition scale_function;
};

struct s_damage_effect_player_response_definition
{
    short type;
    unsigned short : 16;
    s_damage_response_screen_flash_definition screen_flash;
    s_damage_response_rumble_frequency_definition rumble[2];
    s_damage_effect_sound_effect_definition sound_effect;
};

typedef char damage_effect_player_response_size[(sizeof(s_damage_effect_player_response_definition) == 0x70) ? 1 : -1];
typedef char damage_effect_player_response_sound_offset[(offsetof(s_damage_effect_player_response_definition, sound_effect) == 0x54) ? 1 : -1];

#endif
