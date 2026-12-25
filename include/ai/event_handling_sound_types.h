#ifndef AI_EVENT_HANDLING_SOUND_TYPES_H
#define AI_EVENT_HANDLING_SOUND_TYPES_H

#include <stddef.h>
#include "ai/ai_information_data.h"
#include "math/real_math_types.h"

// A noise in the world that characters can hear. Repeats close to each other are averaged into one.
struct ai_spatial_effect
{
    short count;
    real_point3d position;
    long last_tick;
};
typedef char ai_spatial_effect_size[(sizeof(ai_spatial_effect) == 20) ? 1 : -1];

// Something heard: either a noise in the world (spatial) or something another character said (comm).
struct ai_sound_data
{
    short type;
    short volume;
    union
    {
        ai_spatial_effect spatial;
        ai_information_data comm;
    };
};
typedef char ai_sound_data_size[(sizeof(ai_sound_data) == 0x1c) ? 1 : -1];
typedef char ai_sound_data_spatial_offset[(offsetof(ai_sound_data, spatial.position) == 8) ? 1 : -1];
typedef char ai_sound_data_last_tick_offset[(offsetof(ai_sound_data, spatial.last_tick) == 20) ? 1 : -1];

// actor_perception_initialize_audibility_table writes count then values for each BSP.
struct actor_audibility_bsp { long count; short *values; };
struct audibility_table { void *audibility; actor_audibility_bsp cluster_reference_to_room_index[16]; };
typedef char actor_audibility_bsp_size[(sizeof(void *) != 4 || sizeof(actor_audibility_bsp) == 8) ? 1 : -1];
typedef char audibility_table_size[(sizeof(void *) != 4 || sizeof(audibility_table) == 0x84) ? 1 : -1];
#endif
