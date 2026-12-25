#ifndef SOUND_LOOPING_SOUND_DEFINITIONS_H
#define SOUND_LOOPING_SOUND_DEFINITIONS_H
#include <stddef.h>
#include "tag_files/tag_types.h"
#include "sound/game_sound_definitions.h"
struct looping_sound_definition
{
    unsigned long flags;
    float music_play_time;
    float music_time_upper_bound;
    float runtime_minimum_distance;
    float runtime_maximum_distance;
    s_tag_reference continuous_damage_effect;
    short runtime_sound_class;
    s_tag_block tracks;
    s_tag_block details;
};
struct looping_sound_track_definition
{
    long name;
    unsigned long flags;
    union { real_decibel gain; long gain_bits; };
    float fade_in_seconds, fade_out_seconds;
    s_tag_reference start_sound, loop, stop_sound, alternate_loop, alternate_stop_sound;
    unsigned short effect;
    s_tag_reference alternate_transition_in_sound, alternate_transition;
    float alternate_crossfade_duration, alternate_fade_out_seconds;
};
typedef char looping_sound_definition_tracks_offset[(offsetof(looping_sound_definition, tracks) == 0x28) ? 1 : -1];
typedef char looping_sound_definition_details_offset[(offsetof(looping_sound_definition, details) == 0x34) ? 1 : -1];
typedef char looping_sound_definition_maximum_offset[(offsetof(looping_sound_definition, runtime_maximum_distance) == 0x10) ? 1 : -1];
typedef char looping_sound_definition_class_offset[(offsetof(looping_sound_definition, runtime_sound_class) == 0x24) ? 1 : -1];
typedef char looping_sound_track_loop_offset[(offsetof(looping_sound_track_definition, loop) == 0x24) ? 1 : -1];
typedef char looping_sound_track_definition_size[(sizeof(looping_sound_track_definition) == 0x90) ? 1 : -1];
typedef char looping_sound_definition_size[(sizeof(looping_sound_definition) == 0x40) ? 1 : -1];
typedef char looping_sound_minimum_offset[(offsetof(looping_sound_definition, runtime_minimum_distance) == 0xc) ? 1 : -1];
typedef char looping_sound_continuous_damage_effect_offset[(offsetof(looping_sound_definition, continuous_damage_effect) == 0x14) ? 1 : -1];
typedef char looping_sound_track_alternate_transition_in_sound_offset[(offsetof(looping_sound_track_definition, alternate_transition_in_sound) == 0x68) ? 1 : -1];
#endif
