#ifndef SOUND_GAME_SOUND_TYPES_H
#define SOUND_GAME_SOUND_TYPES_H

#include "cseries/cseries_wrapped.h"
#include "math/real_math_types.h"
#include "objects/cluster_reference.h"
#include "sound/real_decibel.h"
#include <stddef.h>

// Position, orientation, and velocity of a sound in the world.
struct s_sound_location { real_point3d position; real_quaternion orientation; real_vector3d translational_velocity; };

// bits of s_sound_attachment_data::extra_data_flags
enum e_sound_attachment_extra_data_bit
{
    _sound_attachment_use_location_override_bit = 0,
    _sound_attachment_use_stereo_mix_bit,
    _sound_attachment_use_first_person_weapon_stereo_mix_bit
};

struct s_sound_attachment_data {
    unsigned char node_index, extra_data_flags;
    real_point3d local_position;
    real_vector3d local_forward;
    union
    {
        long identifier[2];
        real_bounds stereo_mix;
    };
    long original_weapon_owner_object_index;
};

typedef char sound_location_size[(sizeof(s_sound_location) == 0x28) ? 1 : -1];
typedef char sound_attachment_data_size[(sizeof(s_sound_attachment_data) == 0x28) ? 1 : -1];
typedef char sound_attachment_object_offset[(offsetof(s_sound_attachment_data, original_weapon_owner_object_index) == 0x24) ? 1 : -1];
typedef char sound_attachment_gain_offset[(offsetof(s_sound_attachment_data, stereo_mix) == 0x1c) ? 1 : -1];

enum e_game_looping_sound_state
{
    _game_looping_sound_starting,
    _game_looping_sound_active,
    _game_looping_sound_deactivating,
    _game_looping_sound_inactive,
    k_number_of_game_looping_sound_states
};

enum e_game_looping_sound_type
{
    _game_looping_sound_unattached,
    _game_looping_sound_on_object,
    _game_looping_sound_impact,
    _game_looping_sound_effect,
    _game_looping_sound_music,
    k_number_of_game_looping_sound_types
};

enum e_game_looping_sound_flag
{
    _game_looping_sound_not_attachment_bit,
    _game_looping_sound_unattached_stop_bit,
    _game_looping_sound_unattached_stop_fixed_fadeout_bit,
    _game_looping_sound_unattached_stop_immediate_fadeout_bit,
    _game_looping_sound_alternate_bit,
    _game_looping_sound_scripted_bit,
    _game_looping_sound_started_scripted_bit,
    _game_looping_sound_cinematic_music_bit,
    _game_looping_sound_dont_play_details_bit,
    _game_looping_sound_audible_last_frame_bit,
    _game_looping_sound_background_tracked_bit,
    _game_looping_sound_not_active_bit,
    _game_looping_sound_propagation_loop_bit,
    NUMBER_OF_GAME_LOOPING_SOUND_FLAGS
};

// One sound that plays until it is told to stop; what it hangs on depends on its type.
struct game_looping_sound_datum
{
    unsigned short identifier;
    c_enum<e_game_looping_sound_state, char, 0, k_number_of_game_looping_sound_states> state;
    c_enum<e_game_looping_sound_type, char, 0, k_number_of_game_looping_sound_types> type;
    c_flags_no_init<e_game_looping_sound_flag, unsigned short, NUMBER_OF_GAME_LOOPING_SOUND_FLAGS> flags;
    short object_attachment_index;
    float scale;
    long definition_index;
    long playback_designator;
    union
    {
        struct
        {
            long object_index;
            long object_function_reference;
        } object;
        struct
        {
            real_decibel additional_gain_db;
            s_cluster_reference cluster_reference;
            c_enum_no_init<long, char, -1, 64> background_sound_palette_index;
        } unattached;
        struct
        {
            long stop_tick;
            long music_identifier;
        } music;
        struct
        {
            long impact_index;
        } impact;
        struct
        {
            long effect_index;
        } effect;
    };
};

typedef char game_looping_sound_size[(sizeof(game_looping_sound_datum) == 28) ? 1 : -1];
typedef char game_looping_sound_scale_offset[(offsetof(game_looping_sound_datum, scale) == 8) ? 1 : -1];

struct s_data_array;


#endif
