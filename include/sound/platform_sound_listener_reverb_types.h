#ifndef SOUND_PLATFORM_SOUND_LISTENER_REVERB_TYPES_H
#define SOUND_PLATFORM_SOUND_LISTENER_REVERB_TYPES_H

#include <stddef.h>
#include "sound/sound_manager_types.h"

// March update_reverb compares and copies exactly 72 bytes per sound_environment.
struct sound_environment {
    unsigned int : 32;
    short priority;
    unsigned short : 16;
    float room_intensity_db, room_intensity_hf_db, room_rolloff_factor, decay_time, decay_hf_ratio;
    float reflections_intensity_db, reflections_delay, reverb_intensity_db, reverb_delay, diffusion, density, hf_reference;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
};

typedef char sound_environment_size_check[(sizeof(sound_environment) == 0x48) ? 1 : -1];
typedef char sound_environment_priority_offset[(offsetof(sound_environment, priority) == 0x4) ? 1 : -1];
typedef char sound_environment_room_intensity_db_offset[(offsetof(sound_environment, room_intensity_db) == 0x8) ? 1 : -1];

struct s_platform_sound_listener_reverb
{
    const sound_environment *reverb_settings;
    s_sound_azimuth_image azimuth_image;
    float gain;
};
#endif
