#ifndef SOUND_SOUND_CLASS_DEFINITIONS_H
#define SOUND_SOUND_CLASS_DEFINITIONS_H

#include <stddef.h>

#include "sound/game_sound_definitions.h"

struct s_sound_class_ducker
{
    real_decibel gain_db;
    float fade_in_time;
    float sustain_time;
    float fade_out_time;
};

// One sound class of the sound classes tag ('sncl', sound_classes::classes; 0x98 bytes).
// Gain, ducker and transmission fields are read by the sound manager.
// March: sound_class_definition::is_deterministic() const (828a1d28) is inline.

// bits of sound_class_definition::internal_flags
enum e_sound_class_internal_flag
{
    _sound_class_valid_bit = 0,
    _sound_class_speech_bit,
    _sound_class_scripted_bit,
    _sound_class_stops_with_object_bit,
    _sound_class_valid_xma_compression_level_bit,
    _sound_class_doppler_factor_valid_bit,
    _sound_class_transmission_multiplier_valid_bit,
    _sound_class_multilingual_bit,
    _sound_class_underwater_propagation_valid_bit
};

// bits of sound_class_definition::external_flags
enum e_sound_class_external_flag
{
    _sound_class_plays_during_pause_bit = 0,
    _sound_class_bypass_global_effects_bit,
    _sound_class_ignore_dynamic_object_obstruction_bit,
    _sound_class_use_center_speaker_unspatialized_bit,
    _sound_class_send_to_lfe_bit,
    _sound_class_deterministic_bit,
    _sound_class_use_huge_transmission_bit,
    _sound_class_always_have_speaker_output_bit,
    _sound_class_keep_in_main_menu_bit,
    _sound_class_ignore_stereo_headroom_bit,
    _sound_class_loop_fade_out_linear_bit,
    _sound_class_stops_with_object_death_bit,
    _sound_class_dont_fade_on_game_over_bit,
    _sound_class_dont_promote_priority_bit
};

// values of sound_class_definition::stereo_playback_type
enum e_sound_class_stereo_playback_type
{
    _sound_class_stereo_first_person = 0,
    _sound_class_stereo_ambient,
    k_number_of_sound_class_stereo_playback_types
};

struct sound_class_definition
{
    short maximum_number_per_definition;
    short maximum_number_per_object;
    long preemption_time;
    unsigned short internal_flags;
    unsigned short external_flags;                       // bit 5: deterministic
    short priority;
    short cache_miss_mode;
    union
    {
        struct { real_decibel gain_db; float air_direct_gain_db; float air_base_obstruction; float air_base_occlusion; };
        float air_propagation[4];
    };
    union
    {
        struct { real_decibel underwater_reverb_gain_db; float underwater_direct_gain_db; float underwater_base_obstruction; float underwater_base_occlusion; };
        float underwater_propagation[4];
    };
    real_decibel speaker_gain_db;
    float inner_silence_distance;
    float attack_distance;
    float minimum_distance;
    float maximum_distance;
    real_decibel gain_lower_bound_db;
    real_decibel gain_upper_bound_db;
    s_sound_class_ducker duckers[3];
    float cortana_gravemind_occlusion_factor;
    float doppler_factor;
    signed char stereo_playback_type;
    float transmission_multiplier;
    float obstruction_maximum_bend;
    float occlusion_maximum_bend;
    float xma_compression_level;

    __forceinline bool loop_fade_out_linear() const { return (external_flags & (1 << _sound_class_loop_fade_out_linear_bit)) != 0; }

    __forceinline bool is_deterministic() const
    {
        unsigned char result = (external_flags >> _sound_class_deterministic_bit) & 1;
        return result;
    }
};

typedef char sound_class_scale_gain_offset[(offsetof(sound_class_definition, gain_lower_bound_db) == 0x44) ? 1 : -1];
typedef char sound_class_cortana_gravemind_occlusion_factor_offset[(offsetof(sound_class_definition, cortana_gravemind_occlusion_factor) == 0x7c) ? 1 : -1];
typedef char sound_class_occlusion_maximum_bend_offset[(offsetof(sound_class_definition, occlusion_maximum_bend) == 0x90) ? 1 : -1];
typedef char sound_class_silence_offset[(offsetof(sound_class_definition, inner_silence_distance) == 0x34) ? 1 : -1];
typedef char sound_class_minimum_offset[(offsetof(sound_class_definition, minimum_distance) == 0x3c) ? 1 : -1];
typedef char sound_class_maximum_offset[(offsetof(sound_class_definition, maximum_distance) == 0x40) ? 1 : -1];
typedef char sound_class_definition_size[(sizeof(sound_class_definition) == 0x98) ? 1 : -1];
typedef char sound_class_ducker_size[(sizeof(s_sound_class_ducker) == 16) ? 1 : -1];
typedef char sound_class_duckers_offset[(offsetof(sound_class_definition, duckers) == 0x4c) ? 1 : -1];
typedef char sound_class_doppler_factor_offset[(offsetof(sound_class_definition, doppler_factor) == 0x80) ? 1 : -1];
typedef char sound_class_transmission_offset[(offsetof(sound_class_definition, transmission_multiplier) == 0x88) ? 1 : -1];

#endif // SOUND_SOUND_CLASS_DEFINITIONS_H
