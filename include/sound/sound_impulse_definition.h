#ifndef SOUND_SOUND_IMPULSE_DEFINITION_H
#define SOUND_SOUND_IMPULSE_DEFINITION_H

#include <stddef.h>
#include "sound/sound_source_types.h"
#include "sound/game_sound_types.h"

enum e_sound_impulse_valid_bit
{
    _sound_impulse_playback_flags_valid_bit = 0,
    _sound_impulse_internal_flags_valid_bit,
    _sound_impulse_source_valid_bit,
    _sound_impulse_identifier_valid_bit,
    _sound_impulse_controller_valid_bit,
    _sound_impulse_tracking_valid_bit,
    _sound_impulse_override_voice_index_valid_bit,
    _sound_impulse_additional_gain_valid_bit,
    _sound_impulse_playback_designator_valid_bit,
    _sound_impulse_override_speaker_index_valid_bit,
    _sound_impulse_pitch_range_and_permutation_valid_bit,
    _sound_impulse_valid_ignore_speed_of_sound_bit
};

struct s_sound_effect_track_data
{
    long sound_effect_index;
    const void *original_tracker;
};

struct s_sound_impulse_definition
{
    unsigned long valid_flags;
    unsigned long sound_playback_flags;
    unsigned long sound_internal_flags;
    s_sound_source source;
    long source_identifier;
    long controller_identifier;
    const void *sound_tracker;
    union
    {
#ifdef HALO3_64BIT
        char track_data[56];
#else
        char track_data[48];
#endif
        struct
        {
            s_sound_attachment_data tracking_data;
            s_sound_effect_track_data effect_track_data;
        };
    };
    short track_data_size;
    short override_voice_index;
    signed char override_speaker_index;
    real_decibel additional_gain_db;
    long playback_designator;
    short override_pitch_range_index;
    short override_permutation_index;
};

typedef char sound_impulse_definition_size[(sizeof(void *) != 4 || ((sizeof(s_sound_impulse_definition) == 0xa8))) ? 1 : -1];
typedef char sound_impulse_additional_gain_db_offset[(sizeof(void *) != 4 || ((offsetof(s_sound_impulse_definition, additional_gain_db) == 0x9c))) ? 1 : -1];
typedef char sound_impulse_track_data_offset[(sizeof(void *) != 4 || ((offsetof(s_sound_impulse_definition, effect_track_data) == 0x8c))) ? 1 : -1];

#endif
