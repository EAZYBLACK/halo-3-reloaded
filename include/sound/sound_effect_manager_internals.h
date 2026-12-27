#ifndef SOUND_SOUND_EFFECT_MANAGER_INTERNALS_H
#define SOUND_SOUND_EFFECT_MANAGER_INTERNALS_H

#include <stddef.h>
#include "cseries/cseries_wrapped.h"
#include "memory/data_types.h"
#include "sound/sound_source_types.h"
#include "sound/sound_tracker.h"
#include "tag_files/tag_types.h"

struct s_cache_file_sound_permutation;
struct s_data_array;
struct s_data_iterator;
struct s_sound_output_parameters;
struct s_sound_effect_definition;

extern "C"
{
}

enum e_sound_effect_source_type
{
    _sound_effect_source_manual = 0,
    _sound_effect_source_impulse = 1,
    _sound_effect_source_looping = 2
};

enum e_sound_identifier_type
{
    _sound_identifier_object = 0,
    _sound_identifier_game_sound,
    _sound_identifier_output_effect,
    _sound_identifier_definition,
    _sound_identifier_background_sound,
    _sound_identifier_music,
    k_number_of_sound_identifier_types
};

static __forceinline unsigned short generate_sound_identifier_salt(e_sound_identifier_type identifier_type)
{
    return (unsigned short)((identifier_type << 13) & 0xe000);
}

static __forceinline long create_sound_identifier(long datum_index, e_sound_identifier_type type)
{
    return datum_index | generate_sound_identifier_salt(type);
}

// bits of s_sound_effect_datum::flags
enum
{
    _sound_effect_finished_bit = 0,
    _sound_effect_stop_abnormally_bit,
    _sound_effect_use_alternate_bit,
    _sound_effect_stop_tracking_bit,
    _sound_effect_source_stopped_bit
};

struct s_sound_effect_datum
{
    short identifier;
    char flip_flop;
    c_enum<e_sound_effect_source_type, char, 0, 3> source_type;
    unsigned short flags;
    short playback_flags;
    long playback_controller_index;
    union
    {
        long source_sound_identifier;
        float scale;
    };
    const s_sound_effect_definition *sound_effect_definition;

    long get_identifier(long sound_effect_index) const;
    __forceinline bool source_stopped() const { return (flags >> _sound_effect_source_stopped_bit) & 1; }
    __forceinline bool stopping_abnormally() const { return (flags >> _sound_effect_stop_abnormally_bit) & 1; }
};

inline long s_sound_effect_datum::get_identifier(long sound_effect_index) const
{
    if (source_type == _sound_effect_source_manual)
        return create_sound_identifier(sound_effect_index, _sound_identifier_output_effect);
    else
        return source_sound_identifier;
}

struct s_sound_tracker;
struct sound_effect_manager_origin
{
    char origin_context[40];
    long effect_index;
    const s_sound_tracker *handler;
};

template <typename t_type>
struct sound_effect_manager_block
{
    long count;
    TAG_POINTER(t_type) data;
    TAG_POINTER(void) definition;
};

// bits of s_sound_effect_component_definition::flags
enum e_sound_effect_component_flag_bits
{
    _sound_effect_component_dont_play_at_start_bit = 0,
    _sound_effect_component_play_on_stop_bit,
    _sound_effect_component_play_on_abnormal_stop_bit,
    _sound_effect_component_play_as_alternate_bit,
    _sound_effect_component_treat_abnormal_termination_as_alternate_bit,
    _sound_effect_component_transition_with_origin_looping_sound_bit
};

struct s_sound_effect_component_definition
{
    unsigned long sound_group_tag;
    char tag_reference_storage[8];
    long sound_index;
    real_decibel gain_db;
    unsigned long flags;
};

struct s_sound_effect_definition
{
    char effect_template[16];
    sound_effect_manager_block<s_sound_effect_component_definition> component_sounds;
    char parameter_storage[44];
};

struct sound_effect_manager_iterator
{
    void *datum;
    s_data_array *array;
    int index;
    int next_index;
};

struct sound_effect_manager_sound_datum
{
    short identifier;
    signed char channel_state;
    unsigned char synchronized_playback;
    unsigned short flags;
    unsigned short playback_flags;
    long playback_index;
    long definition_index;
    long object_index;
    const s_sound_tracker *callbacks;
    s_sound_source source;
    union
    {
#ifdef HALO3_64BIT
        char event_parameters[56];
#else
        char event_parameters[48];
#endif
        struct
        {
            char effect_parameters[40];
            long effect_index;
            const s_sound_tracker *tracker;
        };
    };
    long start_time;
    float pitch;
    real_decibel gain;
    unsigned long random_seed;
    signed char pitch_range_index;
    signed char permutation_index;
    short chunk_index;
    signed char priority;
    signed char listener_index;
    unsigned char hardware_voice_index;
    signed char voice_state;
    long playback_controller_index;
    short channel_index;
    signed char fade_type;
    char stop_reason;
    real_decibel fade_gain_db;
    long fade_start_time;
    long fade_end_time;
};

typedef char sound_effect_sound_datum_size[
    (sizeof(void *) != 4 || sizeof(sound_effect_manager_sound_datum) == 0xc0) ? 1 : -1];
typedef char sound_effect_sound_datum_effect_offset[
    (sizeof(void *) != 4 || offsetof(sound_effect_manager_sound_datum, effect_index) == 0x8c) ? 1 : -1];

#include "sound/sound_datum.h"
#include "sound/sound_impulse_definition.h"

struct s_game_looping_sound_parameters
{
    long loop_state;
    bool use_alternate;
};

struct sound_effect_manager_component_callbacks
{
    bool (*track)(long, long, const void *, s_sound_source *);
    long extra_callbacks[7];
};

#endif // SOUND_SOUND_EFFECT_MANAGER_INTERNALS_H
