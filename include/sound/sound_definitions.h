#ifndef SOUND_SOUND_DEFINITIONS_H
#define SOUND_SOUND_DEFINITIONS_H

#include "sound/game_sound_definitions.h"

enum e_sound_playback_flag
{
    _sound_playback_use_class_silence_distance_bit = 0,
    _sound_playback_use_class_attack_distance_bit,
    _sound_playback_use_class_minimum_distance_bit,
    _sound_playback_use_class_maximum_distance_bit,
    _sound_playback_no_directional_attenuation_bit
};

// Functions defined in tu/blamlibxbox/sound_definitions.cpp that other units call.

struct s_cache_file_sound_definition;

float sound_definition_get_maximum_distance(long sound_definition_index);
float sound_definition_get_silence_distance(long sound_definition_index);
float sound_definition_get_minimum_distance(long sound_definition_index);
short sound_definition_find_pitch_range_by_pitch(struct s_cache_file_sound_definition * sound, float pitch, short old_range_index);
short sound_definition_next_permutation(struct s_cache_file_sound_definition * sound, short pitch_range_index);
float sound_definition_get_permutation_play_time(long sound_index, long pitch_range_index, long permutation_index);
float sound_permutation_get_real_mouth_aperture(long sound_definition_index, short pitch_range_index, short permutation_index, short estimated_tick_index);
short sound_definition_next_permutation_deterministic(struct s_cache_file_sound_definition * definition, short pitch_range_index,
    short last_permutation_index, unsigned long * _sym_p3, unsigned long * seed, bool * exhausted, bool invert_skip);
extern "C" float sound_definition_get_permutation_play_time_for_language(long sound_index, long pitch_range_index, long permutation_index, long block_index);

// Data defined in tu/blamlibxbox/sound_definitions.cpp that other units use.

extern const long sound_sample_rate_samples_per_second[];

struct real_decibel;

real_decibel sound_definition_map_gain_db(const s_cache_file_sound_definition *definition, real_decibel gain, float scale);

#endif // SOUND_SOUND_DEFINITIONS_H
