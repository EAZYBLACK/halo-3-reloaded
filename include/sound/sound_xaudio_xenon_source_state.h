#ifndef SOUND_SOUND_XAUDIO_XENON_SOURCE_STATE_H
#define SOUND_SOUND_XAUDIO_XENON_SOURCE_STATE_H

#include "sound/game_sound_definitions.h"
#include "sound/sound_xaudio_xenon_3d_voice_types.h"

enum e_xaudio_output_speaker {
    _xaudio_output_speaker_front_left,
    _xaudio_output_speaker_front_right,
    _xaudio_output_speaker_front_center,
    _xaudio_output_speaker_low_frequency,
    _xaudio_output_speaker_back_left,
    _xaudio_output_speaker_back_right
};

struct s_xaudio_source_state {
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
