#ifndef SOUND_SOUND_MANAGER_RUNTIME_TYPES_H
#define SOUND_SOUND_MANAGER_RUNTIME_TYPES_H
#include <stddef.h>
#include "sound/sound_source_types.h"
#include "objects/object_header_data.h"
#include "sound/sound_xaudio_xenon_3d_voice_types.h"
#include "sound/sound_event_callbacks.h"
struct s_cache_file_sound_permutation;
struct s_platform_sound_mixbin;
struct s_platform_sound_source_filter;
struct s_platform_sound_source_pitch_lfo;
struct s_platform_sound_source_filter_lfo;

struct s_platform_sound_playback_submit_parameters {
    long playback_random_seed;
    float playback_scale;
    const s_platform_sound_mixbin *override_mixbins;
    long mixbin_count;
    const s_platform_sound_source_filter *filter;
    const s_platform_sound_source_pitch_lfo *pitch_lfo;
    const s_platform_sound_source_filter_lfo *filter_lfo;
    unsigned long dsp_effect_data[256];
    long dsp_effect_size;
    long headset_output_index;
    long radio_channel_index;
    bool use_3d_radio;
};

struct s_platform_sound_low_frequency_output_definition { float n[4]; };

#include "sound/sound_impulse_definition.h"

struct s_sound_output_parameters
{
    unsigned long output_flags;
    union { real_decibel positional_gain_db; long gain_bits; };
    union { real_decibel first_person_gain_db; long distance_bits; };
    union
    {
        struct { real_decibel lower; real_decibel upper; };
        real_bounds stereo_mix;
    };
    float doppler_factor;
    float rolloff_factor;
    float cone_rolloff_factor;
    real_point3d local_position;
    real_decibel_volumes speaker_output_db;
};

struct s_platform_sound_effect_input_parameters
{
    float inputs[4];
    real_point3d local_position;
};

typedef char sound_output_parameters_size[(sizeof(s_sound_output_parameters) == 0x3c) ? 1 : -1];
typedef char sound_output_local_position_offset[(offsetof(s_sound_output_parameters, local_position) == 0x20) ? 1 : -1];
typedef char sound_impulse_source_offset[(offsetof(s_sound_impulse_definition, source) == 0xc) ? 1 : -1];
enum e_sound_playback_bit
{
    _sound_playback_first_person_bit = 0,
    _sound_playback_3d_bit,
    _sound_playback_override_rolloff_bit,
    _sound_playback_bypass_global_effects_bit,
    _sound_playback_override_speaker_output_bit,
    _sound_playback_naked_bit,
    _sound_playback_first_person_weapon_bit,
    k_number_of_sound_playback_flags
};
struct sound_channel_datum {    /* 36 bytes */
    long sound_index;
    long managed_voice_index;
    unsigned char type_index;
    bool paused;
    c_flags_no_init<e_sound_playback_bit, unsigned char, k_number_of_sound_playback_flags> output_flags;
    c_flags_no_init<e_sound_playback_bit, unsigned char, k_number_of_sound_playback_flags> last_update_output_flags;
    short hardware_source_index;
    short hardware_voice_index;
    float estimated_elapsed_seconds;
    long transition_start_tick;
    short playing_chunk_index;
    short queued_chunk_index;
    s_cache_file_sound_permutation *playing_permutation;
    s_cache_file_sound_permutation *queued_permutation;
};

#include "sound/sound_datum.h"

enum e_platform_sound_source_bit
{
    _platform_sound_source_suppress_default_output_bit = 0,
    _platform_sound_source_use_center_channel_bit,
    _platform_sound_source_suppress_global_effects_bit,
    _platform_sound_source_bypass_global_effects_bit,
    _platform_sound_source_ambient_mix_bit,
    _platform_sound_source_override_speaker_output_bit,
    _platform_sound_source_ignore_stereo_headroom_bit,
    _platform_sound_source_not_spatialized_yet_bit,
    _platform_sound_source_show_in_debug_bit,
    _platform_sound_source_play_naked_bit,
    _platform_sound_source_use_first_person_weapon_stereo_mix_bit,
    _platform_sound_source_use_3d_radio_bit,
    _platform_sound_source_is_music_bit,
    _platform_sound_source_fake_spatialization_if_no_object_bit
};
// how loud a sound is through something in the way, and how much of its low end is left
struct s_platform_sound_reverb_filter { float gain; float low_frequency_ratio; };
// values of s_platform_sound_source_properties::effect_type
enum e_sound_speaker_encoding
{
    _sound_effect_none = 0,
    _sound_output_front_speakers,
    _sound_output_rear_speakers,
    _sound_output_center_speakers,
    k_number_of_platform_sound_effects
};

struct s_platform_sound_source_properties {
    long listener_index;
    long samples_per_second;
    float pitch_in_cents;
    real_decibel gain_db;
    short sound_class_index;
    short override_speaker_index;
    real_decibel direct_path_gain_db;
    real_decibel reverb_gain_db;
    real_decibel first_person_gain_db;
    real_decibel left_stereo_mix_db;
    real_decibel right_stereo_mix_db;
    s_platform_sound_reverb_filter obstruction;
    s_platform_sound_reverb_filter occlusion;
    s_platform_sound_reverb_filter exclusion;
    float cone_rolloff_factor;
    s_sound_transmission_transform transmission;
    short output_3d_channel_index;
    real_decibel output_3d_gain_db;
    long hardware_synch_id;
    c_flags<e_platform_sound_source_bit, unsigned long, 10> flags;
    long effect_type;
    real_decibel_volumes override_speaker_gain_db;
};

typedef char sound_source_properties_size[(sizeof(s_platform_sound_source_properties) == 0x78) ? 1 : -1];

struct s_sound_channel_properties {
    s_platform_sound_source_properties source;
    s_platform_sound_playback_submit_parameters playback;
    s_platform_sound_low_frequency_output_definition low_frequency_output;
};
typedef char sound_channel_submit_offset[(offsetof(s_sound_channel_properties, playback) == 0x78) ? 1 : -1];

typedef char sound_submit_seed_offset[
    (offsetof(s_platform_sound_playback_submit_parameters, playback_random_seed) == 0) ? 1 : -1];
typedef char sound_output_cone_offset[
    (offsetof(s_sound_output_parameters, cone_rolloff_factor) == 0x1c) ? 1 : -1];
typedef char sound_output_gains_offset[
    (offsetof(s_sound_output_parameters, speaker_output_db) == 0x2c) ? 1 : -1];
typedef char sound_channel_hardware_voice_offset[
    (offsetof(sound_channel_datum, hardware_voice_index) == 0xe) ? 1 : -1];
typedef char sound_channel_reverb_gain_offset[
    (offsetof(s_platform_sound_source_properties, direct_path_gain_db) == 0x14) ? 1 : -1];
typedef char sound_channel_cone_offset[
    (offsetof(s_platform_sound_source_properties, cone_rolloff_factor) == 0x40) ? 1 : -1];
typedef char sound_channel_properties_hardware_voice_offset[
    (offsetof(s_platform_sound_source_properties, output_3d_channel_index) == 0x54) ? 1 : -1];
typedef char sound_channel_effect_offset[
    (offsetof(s_platform_sound_source_properties, effect_type) == 0x64) ? 1 : -1];
typedef char sound_channel_output_gains_offset[
    (offsetof(s_platform_sound_source_properties, override_speaker_gain_db) == 0x68) ? 1 : -1];

struct sound_idle_geometry_globals;
struct s_observer_globals;
struct s_data_array;
#endif
