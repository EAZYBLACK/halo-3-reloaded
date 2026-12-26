#ifndef SOUND_SOUND_XAUDIO_XENON_3D_VOICE_TYPES_H
#define SOUND_SOUND_XAUDIO_XENON_3D_VOICE_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

// bits of s_platform_sound_voice_update_definition::flags
enum
{
    _platform_sound_voice_underwater_bit = 0,
    _platform_sound_voice_override_rolloff_bit,
    _platform_sound_voice_initializing_bit
};

struct s_platform_sound_voice_update_definition
{
    long listener_index;
    unsigned long flags;
    real_point3d position;
    real_vector3d velocity;
    real_vector3d forward;
    real_vector3d up;
    float occlusion;
    float obstruction;
    float reverb_gain_db;
    float occlusion_interpolation_speed;
    float obstruction_interpolation_speed;
};

struct s_sound_transmission_transform
{
    float silence_radius;
    float attack_distance;
    float minimum_distance;
    float maximum_distance;
};

// how much of a rear speaker's sound stays on its own side, and how much bleeds to the other one
struct s_xaudio_speaker_cross_mix
{
    float same_side_gain;
    float opposite_side_gain;
};

typedef char platform_sound_voice_update_size[(sizeof(s_platform_sound_voice_update_definition) == 0x4c) ? 1 : -1];
typedef char platform_sound_voice_update_flags_offset[(offsetof(s_platform_sound_voice_update_definition, flags) == 0x4) ? 1 : -1];
typedef char platform_sound_voice_update_position_offset[(offsetof(s_platform_sound_voice_update_definition, position) == 0x8) ? 1 : -1];
typedef char platform_sound_voice_update_occlusion_offset[(offsetof(s_platform_sound_voice_update_definition, occlusion) == 0x38) ? 1 : -1];
typedef char platform_sound_voice_update_reverb_gain_db_offset[(offsetof(s_platform_sound_voice_update_definition, reverb_gain_db) == 0x40) ? 1 : -1];
typedef char platform_sound_voice_update_occlusion_interpolation_speed_offset[(offsetof(s_platform_sound_voice_update_definition, occlusion_interpolation_speed) == 0x44) ? 1 : -1];
typedef char platform_sound_voice_update_obstruction_interpolation_speed_offset[(offsetof(s_platform_sound_voice_update_definition, obstruction_interpolation_speed) == 0x48) ? 1 : -1];
typedef char sound_transmission_transform_size[(sizeof(s_sound_transmission_transform) == 16) ? 1 : -1];
typedef char xaudio_speaker_cross_mix_size[(sizeof(s_xaudio_speaker_cross_mix) == 8) ? 1 : -1];

#endif // SOUND_SOUND_XAUDIO_XENON_3D_VOICE_TYPES_H
