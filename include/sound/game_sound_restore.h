#ifndef SOUND_GAME_SOUND_RESTORE_H
#define SOUND_GAME_SOUND_RESTORE_H

struct game_sound_restore_iterator
{
    long index;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
};
struct s_looping_sound_music_state
{
    long definition_index;
    unsigned long refresh_state;
    float scale;
    long music_identifier;
    bool alternate;
};

extern "C" bool looping_sound_music_iterator_next(game_sound_restore_iterator *, s_looping_sound_music_state *);

#endif
