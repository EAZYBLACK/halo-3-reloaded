#ifndef SOUND_LOOPING_SOUND_DEFINITIONS_H
#define SOUND_LOOPING_SOUND_DEFINITIONS_H
#include <stddef.h>
#include "tag_files/tag_types.h"
#include "sound/game_sound_definitions.h"
// bits of looping_sound_definition::flags
enum
{
    _looping_sound_deafening_bit = 0,
    _looping_sound_behave_like_impulse_sound_bit,
    _looping_sound_stops_music_bit,
    _looping_sound_always_spatialized_bit,
    _looping_sound_synchronize_bit,
    _looping_sound_synchronize_tracks_bit,
    _looping_sound_fake_spatialized_bit,
    _looping_sound_combine_all_3d_instances_bit
};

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
// bits of looping_sound_track::flags
enum
{
    _fade_in_at_start_bit = 0,
    _fade_out_at_stop_bit,
    _fade_in_alternate_bit,
    _track_use_as_surround_master_control_bit,
    _fade_out_at_alt_stop_bit
};

struct looping_sound_track
{
    long name;
    unsigned long flags;
    union { real_decibel gain_db; long gain_bits; };
    float fade_in_duration, fade_out_duration;
    s_tag_reference start_sound, loop_sound, stop_sound, alternate_loop_sound, alternate_stop_sound;
    unsigned short output_effect;
    s_tag_reference alternate_transition_in_sound, alternate_transition_out_sound;
    float alternate_crossfade_duration, alternate_fade_out_duration;
};
typedef char looping_sound_definition_tracks_offset[(offsetof(looping_sound_definition, tracks) == 0x28) ? 1 : -1];
typedef char looping_sound_definition_details_offset[(offsetof(looping_sound_definition, details) == 0x34) ? 1 : -1];
typedef char looping_sound_definition_maximum_offset[(offsetof(looping_sound_definition, runtime_maximum_distance) == 0x10) ? 1 : -1];
typedef char looping_sound_definition_class_offset[(offsetof(looping_sound_definition, runtime_sound_class) == 0x24) ? 1 : -1];
typedef char looping_sound_track_loop_sound_offset[(offsetof(looping_sound_track, loop_sound) == 0x24) ? 1 : -1];
typedef char looping_sound_track_definition_size[(sizeof(looping_sound_track) == 0x90) ? 1 : -1];
typedef char looping_sound_definition_size[(sizeof(looping_sound_definition) == 0x40) ? 1 : -1];
typedef char looping_sound_minimum_offset[(offsetof(looping_sound_definition, runtime_minimum_distance) == 0xc) ? 1 : -1];
typedef char looping_sound_continuous_damage_effect_offset[(offsetof(looping_sound_definition, continuous_damage_effect) == 0x14) ? 1 : -1];
typedef char looping_sound_track_alternate_transition_in_sound_offset[(offsetof(looping_sound_track, alternate_transition_in_sound) == 0x68) ? 1 : -1];
#endif
