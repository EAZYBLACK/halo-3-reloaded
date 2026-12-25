#ifndef SOUND_DEFAULT_ACOUSTICS_DEFINITION_H
#define SOUND_DEFAULT_ACOUSTICS_DEFINITION_H
#include <stddef.h>
#include "tag_files/tag_types.h"
#include "sound/game_sound_definitions.h"

// Default reverb, background override and transition sounds for game_sound.
struct s_sound_propagation_definition
{
    s_tag_reference sound_environment;
    s_tag_reference background_sound;
    real_decibel background_sound_gain_db;
    real_decibel ambience_ducking_db;
    s_tag_reference entry_sound;
    s_tag_reference exit_sound;
};
typedef char default_acoustics_size[(sizeof(s_sound_propagation_definition) == 0x48) ? 1 : -1];
typedef char default_acoustics_background_offset[(offsetof(s_sound_propagation_definition, background_sound.index) == 0x1c) ? 1 : -1];
typedef char default_acoustics_enter_offset[(offsetof(s_sound_propagation_definition, entry_sound.index) == 0x34) ? 1 : -1];
typedef char default_acoustics_exit_offset[(offsetof(s_sound_propagation_definition, exit_sound.index) == 0x44) ? 1 : -1];
#endif
