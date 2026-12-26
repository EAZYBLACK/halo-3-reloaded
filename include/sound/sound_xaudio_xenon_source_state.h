#ifndef SOUND_SOUND_XAUDIO_XENON_SOURCE_STATE_H
#define SOUND_SOUND_XAUDIO_XENON_SOURCE_STATE_H

#include "sound/game_sound_definitions.h"
#include "sound/sound_xaudio_xenon_3d_voice_types.h"

enum e_voice_speaker_channel {
    _voice_speaker_channel_front_left,
    _voice_speaker_channel_front_right,
    _voice_speaker_channel_front_center,
    _voice_speaker_channel_low_frequency,
    _voice_speaker_channel_back_left,
    _voice_speaker_channel_back_right
};

// bits of s_xaudio_source_state::status
enum e_sound_xaudio2_source_state_bit
{
    _sound_xaudio2_source_state_using_3d_bit = 0
};

struct s_xaudio_source_state {
    // bits of s_xaudio_source_state::xaudio2_flags
    enum e_platform_source_bit
    {
        _platform_source_in_use_bit = 0,
        _platform_source_is_paused_bit,
        _platform_source_is_playing_bit,
        _platform_source_no_more_packets_bit
    };

    unsigned short flags;
    unsigned short status;
    unsigned long xaudio2_flags;
    long speaker_encoding;
    long samples_per_second;
    float pitch;
    float cone_rolloff_factor;
    s_sound_transmission_transform transmission;
    union { long c; real_decibel gain_db; };
    union { long g; real_decibel first_person_gain_db; };
    union { long j; real_decibel spatial_gain_db; };
    union { long e; real_decibel direct_path_gain_db; };
    union { long f; real_decibel reverb_gain_db; };
    union { long h; real_decibel left_stereo_db; };
    union { long i; real_decibel right_stereo_db; };
    long channel;
    real_decibel_volumes override_speaker_gain_db;
};
typedef char xaudio_source_state_size[(sizeof(s_xaudio_source_state) == 0x58) ? 1 : -1];

#endif // SOUND_SOUND_XAUDIO_XENON_SOURCE_STATE_H
