#ifndef SOUND_SOUND_MIX_DEFINITION_H
#define SOUND_SOUND_MIX_DEFINITION_H

#include "tag_files/tag_types.h"
#include <stddef.h>
#include "sound/game_sound_definitions.h"

struct s_sound_surround_mix_definition {
    real_decibel front_surround_mix;
    real_decibel rear_surround_mix;
};

struct s_sound_center_mix_definition {
    real_decibel front_speaker_gain_db;
    real_decibel center_speaker_gain_db;
};

struct s_sound_global_mix_configuration {
    real_decibel mono_unspatialized_attenuation_db;
    real_decibel stereo_to_3d_attenuation_db;
    real_decibel surround_to_stereo_attenuation_db;
    s_sound_center_mix_definition center[2];
    real_decibel stereo_unspatialized_attenuation_db;
    float game_fade_delay;
    float game_fade_out_time;
    float game_fade_in_time;
    float game_music_fade_out_time;
    s_tag_reference play_on_bad_sound_sound;
    float left_right_bleed;
    float remote_voice_headset_boost;
};

struct s_sound_mix_configuration_definition {
    // Opaque leading mix settings, untouched by this unit.
    char spatialized_mix_storage[24];
    s_sound_surround_mix_definition first_person_mix;
    s_sound_surround_mix_definition ambient_mix;
    s_sound_global_mix_configuration global_mix;
};

typedef char sound_global_mix_configuration_size[(sizeof(s_sound_global_mix_configuration) == 0x48) ? 1 : -1];
typedef char sound_mix_default_looping_fade_offset[(offsetof(s_sound_mix_configuration_definition, global_mix.game_music_fade_out_time) == 0x54) ? 1 : -1];

#endif
