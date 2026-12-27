#ifndef SOUND_SOUND_SOURCE_TYPES_H
#define SOUND_SOUND_SOURCE_TYPES_H

#include "math/real_math_types.h"
#include "objects/object_reference_types.h"
#include "sound/game_sound_definitions.h"
#include "cseries/cseries_wrapped.h"

enum e_sound_source_bit
{
    _sound_source_dont_obstruct_bit = 0,
    _sound_source_invalid_bit,
    _sound_source_overrides_minimum_distance_bit,
    _sound_source_overrides_maximum_distance_bit,
    _sound_source_overrides_inner_cone_angle_bit,
    _sound_source_overrides_outer_cone_angle_bit,
    _sound_source_overrides_outer_cone_gain_bit,
    _sound_source_dont_obstruct_with_objects_bit,
    _sound_source_radioize_hack_bit,
    _sound_source_invert_rolloff_bit,
    _sound_source_override_sound_class_disabled_bit,
    _sound_source_always_use_speakers_bit,
    _sound_source_unspatialized_cluster_valid_bit,
    _sound_source_use_huge_object_transmission_bit,
    _sound_source_stop_bit,
    _sound_source_long_tail_bit
};

// values of s_sound_source::volume_type_value, s_sound_source::volume_type
enum e_sound_volume_type
{
    _sound_volume_sphere = 0,
    _sound_volume_cylinder,
    _sound_volume_pill,
    k_number_of_sound_volume_types
};

// values of s_sound_source::current_spatialization
enum e_sound_spatialization_mode
{
    _sound_spatialization_mode_none = 0,
    _sound_spatialization_mode_absolute,
    _sound_spatialization_mode_relative,
    NUMBER_OF_SOUND_SPATIALIZATION_MODES
};

// Complete sound source layout, also read by the sound manager's source
// attenuation and listener-relative position routines. Spatialization packs
// the two mode nibbles into one byte; an unspatialized source clears both.
struct s_sound_source
{
    union
    {
        unsigned short flags;
        c_flags_no_init<long, unsigned short, 14> source_flags;
    };
    union
    {
        unsigned char volume_type_value;
        c_enum_no_init<long, char, 0, 2> volume_type;
    };
    union
    {
        unsigned char spatialization;
        // The spatialization modes are signed four-bit values.
        // current_spatialization is the high nibble (spatialization & 0xf0); MSB-first on the console, LSB-first on x86.
        struct
        {
            // current_spatialization is the high nibble: MSB-first on the console, LSB-first on the PC.
#if defined(_XBOX) && !defined(__clang__)
            signed char current_spatialization : 4;
            signed char initial_spatialization : 4;
#else
            signed char initial_spatialization : 4;
            signed char current_spatialization : 4;
#endif
        };
    };
    float scale;
    // The impulse setup writes the integer name slot; attenuation reads the
    // same word as a gain. Preserve both attested interpretations.
    union
    {
        long gain_db;
        real_decibel gain;
    };
    real_point3d position;
    real_quaternion orientation;
    real_vector3d translational_velocity;
    s_location location;
    float cylinder_height;
    float override_minimum_distance;
    float override_maximum_distance;
    unsigned short quantized_override_inner_cone_angle;
    unsigned short quantized_override_outer_cone_angle;
    real_decibel override_outer_cone_gain_db;
};

typedef char sound_source_size[(sizeof(s_sound_source) == 0x4c) ? 1 : -1];

#endif
