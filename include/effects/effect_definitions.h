#ifndef EFFECTS_EFFECT_DEFINITIONS_H
#define EFFECTS_EFFECT_DEFINITIONS_H

#include <stddef.h>

#include "cseries/cseries_wrapped.h"
#include "tag_files/tag_types.h"
#include "effects/event_flags_types.h"

enum e_effect_definition_flags
{
    _effect_definition_force_use_own_lightprobe_bit = 7,
    _effect_definition_lightprobe_bit = 10,
    _effect_samples_diffuse_texture_bit = 11,
    _effect_can_penetrate_walls_bit = 5,
    _effect_definition_cannot_be_restarted_bit = 6,
    _effect_definition_force_looping_bit = 8,
    _effect_must_be_deterministic_bit = 9,
    _effect_deleted_when_inactive_bit = 0,
    _effect_definition_parallel_events_bit = 1,
    _effect_no_part_reuse_bit = 2,
    _effect_definition_ages_weapon_bit = 3,
    _effect_locations_hybrid_world_local_bit = 4,
    _effect_depends_on_environment_bit = 14,
    _effect_track_subframe_movements_bit = 15
};
struct effect_definition {
    c_flags_no_init<e_effect_definition_flags, unsigned long, 32> flags;
    unsigned long user_random;
    float overlap_threshold;
    float continue_threshold;
    float death_delay;
    unsigned char priority;
    char : 8;
    char : 8;
    char : 8;
    short loop_start_index;
    float runtime_danger_radius;
    s_tag_block locations;
    s_tag_block events;
    s_tag_reference looping_sound;
    signed char looping_sound_location_index;
    unsigned char looping_sound_event_index;
    float always_play_distance;
    float never_play_distance;
    float lightprobe_death_delay;
    float local_space_death_delay;
    s_tag_block conical_distribution;
};
struct s_effect_conical_distribution
{
    short yaw_count;
    short pitch_count;
    float distribution_exponent;
    float spread;
};
struct event_datum {            // 20 bytes
    short identifier;
    c_flags_no_init<e_event_flags, unsigned char, 4> flags;
    unsigned char event_block_index;
    unsigned short event_counter;
    int next_datum_index;
    float time;
    float duration;
};

typedef char event_datum_next_datum_index_offset[(offsetof(event_datum, next_datum_index) == 8) ? 1 : -1];
typedef char event_datum_size[(sizeof(event_datum) == 0x14) ? 1 : -1];

#if defined(_XBOX)
typedef char s_effect_definition_looping_sound_offset[(offsetof(effect_definition, looping_sound) == 0x38) ? 1 : -1];
typedef char s_effect_definition_always_play_distance_offset[(offsetof(effect_definition, always_play_distance) == 0x4c) ? 1 : -1];
typedef char s_effect_definition_runtime_danger_radius_offset[(offsetof(effect_definition, runtime_danger_radius) == 0x1c) ? 1 : -1];
typedef char s_effect_definition_size[(sizeof(effect_definition) == 0x68) ? 1 : -1];
#endif

#endif // EFFECTS_EFFECT_DEFINITIONS_H
