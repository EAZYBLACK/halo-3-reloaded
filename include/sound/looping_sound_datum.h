#ifndef SOUND_LOOPING_SOUND_DATUM_H
#define SOUND_LOOPING_SOUND_DATUM_H

#include <stddef.h>
#include "cseries/cseries.h"
#include "sound/sound_source_types.h"
#include "objects/object_reference_types.h"

struct looping_sound_flags16
{
    unsigned short value;
    __forceinline unsigned char test(long bit) const { unsigned char result = (value >> bit) & 1; return result; }
    __forceinline bool test_bool(long bit) const { return (value & (1UL << bit)) != 0; }
    __forceinline void set(long bit, bool on) { if (on) value |= 1UL << bit; else value &= ~(1UL << bit); }
};

struct looping_sound_flags8
{
    unsigned char value;
    __forceinline unsigned char test(long bit) const { unsigned char result = (value >> bit) & 1; return result; }
};

enum e_looping_sound_playback_state
{
    _looping_sound_playback_start,
    _looping_sound_playback_loop,
    _looping_sound_playback_stop,
    _looping_sound_playback_alt_in,
    _looping_sound_playback_alt_loop,
    _looping_sound_playback_alt_out,
    _looping_sound_playback_alt_stop
};
struct looping_sound_track_datum
{
    long primary_sound_index;
    unsigned long deterministic_range_permutation_flags;
    unsigned long deterministic_random_seed;
    c_enum<e_looping_sound_playback_state, char, 0, 7> current_playback_state;
    c_enum<e_looping_sound_playback_state, char, 0, 7> queued_playback_state;
    unsigned char playing_sound_count;
    signed char applying_fixed_fade;
    float pitch_scale;
    float override_speaker_gains[4];
};
STATIC_ASSERT(sizeof(looping_sound_track_datum) == 0x24, looping_sound_track_datum_size);
STATIC_ASSERT(offsetof(looping_sound_track_datum, current_playback_state) == 0xc, looping_sound_track_current_offset);
STATIC_ASSERT(offsetof(looping_sound_track_datum, queued_playback_state) == 0xd, looping_sound_track_queued_offset);

// bits of looping_sound_datum::loop_flags
enum e_looping_sound_datum_flag_bit
{
    _looping_sound_datum_play_alternate_bit = 0,
    _looping_sound_datum_play_to_completion_bit,
    _looping_sound_datum_dont_play_details_bit,
    _looping_sound_datum_ordered_permutations_finished_bit,
    _looping_sound_datum_culled_by_prioritization_bit,
    _looping_sound_datum_is_music_bit
};

struct looping_sound_datum                    // 0x124 bytes
{
    short identifier;
    unsigned short playback_flags;
    long definition_index;
    long loop_identifier;
    long playback_designator;
    looping_sound_flags16 flags;
    unsigned char volume_type, spatialization_mode;
    float scale;
    real_decibel gain_db;
    real_point3d position;
    real_quaternion orientation;
    real_vector3d translational_velocity;
    s_location game_location;
    float cylinder_height;
    float override_minimum_distance, override_maximum_distance;
    short quantized_override_inner_cone_angle, quantized_override_outer_cone_angle;
    real_decibel override_outer_cone_gain_db;
    looping_sound_flags8 loop_flags;
    signed char component_sound_count;
    unsigned char last_refresh_state;
    unsigned char flip_flop;
    long playback_controller_index;
    long details[12];
    looping_sound_track_datum tracks[4];
public:
  __forceinline bool wait_until_components_finish() const { return loop_flags.test(_looping_sound_datum_play_to_completion_bit) != 0; }
public:
  __forceinline bool can_play_details() const { return loop_flags.test(_looping_sound_datum_dont_play_details_bit) == 0; }
public:
  __forceinline bool alternate() const { return loop_flags.test(_looping_sound_datum_play_alternate_bit) != 0; }
};




STATIC_ASSERT(offsetof(looping_sound_datum, playback_flags) == 2, looping_sound_update_flags_offset);
STATIC_ASSERT(offsetof(looping_sound_datum, cylinder_height) == 0x48, looping_sound_length_offset);
STATIC_ASSERT(sizeof(looping_sound_datum) == 0x124, looping_sound_runtime_datum_size);

#endif
