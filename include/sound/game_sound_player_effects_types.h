#ifndef SOUND_GAME_SOUND_PLAYER_EFFECTS_TYPES_H
#define SOUND_GAME_SOUND_PLAYER_EFFECTS_TYPES_H

struct s_game_sound_effect_datum
{
    unsigned char valid;
    long sound_effect_index;
    float time_elapsed;
    union
    {
        struct { long damage_effect_definition_index; long response_index; } impulse;
        struct { long effect_id; float scale; } scripted;
    };
};

struct s_game_sound_player_effects_globals
{
    s_game_sound_effect_datum sound_effects[2];
};

typedef char player_effects_globals_size[(sizeof(s_game_sound_player_effects_globals) == 40) ? 1 : -1];
extern "C" { extern __declspec(thread) s_game_sound_player_effects_globals *g_game_sound_player_effects_globals; }

#endif // SOUND_GAME_SOUND_PLAYER_EFFECTS_TYPES_H
