#ifndef SOUND_SOUND_CACHE_FILE_GESTALT_H
#define SOUND_SOUND_CACHE_FILE_GESTALT_H

// Shared blocks indexed by cached sound definitions.

#include "sound/sound_permutation_chunk.h"
#include "tag_files/tag_types.h"
#include "sound/sound_effect_collection.h"
#include "sound/game_sound_definitions.h"
#include <stddef.h>

struct s_sound_permutation_dialogue_info
{
    long mouth_data_offset;
    long mouth_data_size;
    long lipsync_data_offset;
    long lipsync_data_size;
};
struct s_lipsync_keyframe {
    short time;
    signed char phoneme_index[3];
    signed char phoneme_value[3];
};

struct s_facial_animation {
    float start_time;
    float end_time;
    float blend_in;
    float blend_out;
    // Reserved by the serialized facial-animation block; not read by this runtime path.
    unsigned long reserved_10;
    unsigned long reserved_14;
    unsigned long reserved_18;
    long runtime_keys_count;
    TAG_POINTER(s_lipsync_keyframe) runtime_keys;
    TAG_POINTER(void) runtime_keys_definition;
};

struct s_sound_extra_info {
    long facial_animation_count;
    TAG_POINTER(s_facial_animation) lipsync;
    TAG_POINTER(void) facial_animation_definition;
};

struct s_sound_encoded_dialogue_section
{
    s_tag_data encoded_data;
    c_typed_tag_block<s_sound_permutation_dialogue_info> permutation_dialogue_info;
    c_typed_tag_block<s_sound_extra_info> new_permutation_dialogue_info;
};
struct s_cache_file_sound_definition_extra_info
{
    c_typed_tag_block<s_sound_encoded_dialogue_section> encoded_dialogue_section;
};
struct s_sound_pitch_range_language_info
{
    short first_permutation_language_index;
    short permutation_count;
};
struct s_sound_language_info
{
    long language;
    c_typed_tag_block<unsigned short> permutations_info;
    c_typed_tag_block<s_sound_pitch_range_language_info> pitch_ranges_info;
};

typedef char sound_language_block_size[
    (sizeof(s_sound_language_info) == 28) ? 1 : -1];
typedef char sound_language_counts_offset[
    (offsetof(s_sound_language_info, permutations_info) + offsetof(s_tag_block, address) == 8) ? 1 : -1];
typedef char sound_dialogue_info_offset[
    (offsetof(s_sound_encoded_dialogue_section, permutation_dialogue_info) == 20) ? 1 : -1];

struct s_cache_file_sound_definition;

struct s_sound_promotion_rule
{
    short pitch_range_index;
    short maximum_playing_count;
    float playback_suppression_time;
    long promotion_rollover_time;
    long impulse_promotion_time;
};
struct s_sound_promotion_parameters
{
    c_typed_tag_block<s_sound_promotion_rule> rules;
    c_typed_tag_block<long> runtime_timers;
    long runtime_active_promotion_index;
    long runtime_last_promotion_time;
    long runtime_suppression_timeout;
};
// values of s_cache_file_sound_codec::encoding
enum e_sound_encoding
{
    _sound_encoding_mono = 0,
    _sound_encoding_stereo,
    _sound_encoding_quad,
    _sound_encoding_5_dot_1,
    _sound_encoding_codec
};

struct s_cache_file_sound_codec
{
    signed char sample_rate;
    unsigned char encoding;
    unsigned char compression;
};

// bits of s_sound_override_playback_location::override_flags
enum e_sound_override_location_bit
{
    _sound_override_location_azimuth_bit = 0,
    _sound_override_location_positional_gain_bit,
    _sound_override_location_speaker_gain_bit
};

struct s_sound_override_playback_location
{
    unsigned long override_flags;
    float azimuth;
    union { real_decibel positional_gain_db; long positional_gain_db_bits; };
    union { float first_person_gain_db; long first_person_gain_db_bits; };
};

struct s_sound_definition_playback_parameters
{
    unsigned long flags;
    float inner_silence_distance;
    float attack_distance;
    float minimum_distance;
    float maximum_distance;
    float skip_fraction;
    float maximum_bend;
    real_decibel gain_base_db;
    real_decibel gain_attenuation_range_db;
    short pitch_lower;
    short pitch_upper;
    float inner_cone_angle;
    float outer_cone_angle;
    real_decibel outer_cone_gain_db;
    s_sound_override_playback_location override_location;

    __forceinline bool test(long bit) const { bool result = (flags & (1 << bit)) != 0; return result; }
};

typedef char sound_playback_override_offset[
    (offsetof(s_sound_definition_playback_parameters, override_location) == 0x34) ? 1 : -1];
typedef char sound_playback_parameters_size[
    (sizeof(s_sound_definition_playback_parameters) == 0x44) ? 1 : -1];

struct s_sound_parameter_range_shorts { short lower_bound, upper_bound; };
struct s_sound_definition_scale_modifiers
{
    real_decibel lower_bound_db;
    real_decibel upper_bound_db;
    s_sound_parameter_range_shorts pitch_bounds;
    real_decibel lower_bound;
    real_decibel upper_bound;
};

struct s_cache_file_sound_pitch_range_parameters
{
    short natural_pitch;
    s_sound_parameter_range_shorts bend;
    s_sound_parameter_range_shorts runtime_bend;
    s_sound_parameter_range_shorts playback_bend;
};


// Permutation counts occupy the high bits of permutation_info.
struct s_cache_file_sound_pitch_range
{
    short import_name_index;
    short pitch_range_parameter_index;
    signed char internal_runtime_last_permutation_index;
    signed char internal_runtime_discarded_permutation_index;
    unsigned short internal_first_flag_index;   // Bit index into encoded_pitch_range_permutation_flags.
    union
    {
        unsigned long permutation_info;
#if defined(_XBOX) && !defined(__clang__)
        struct
        {
            unsigned long uncompressed_permutation_count : 6;
            unsigned long permutation_count : 6;
            long first_permutation_index : 20;
        };
#else
        // Other compilers on little-endian hosts allocate bit-fields from the low bit: the fields are listed low to
        // high so each keeps its Xbox bit position in the swapped word (GAME-CHANGES F38).
        struct
        {
            long first_permutation_index : 20;
            unsigned long permutation_count : 6;
            unsigned long uncompressed_permutation_count : 6;
        };
#endif
    };

    void set_discarded_permutation_index(s_cache_file_sound_definition *owning_sound, short new_discarded_permutation_index);
    void set_last_permutation_index(s_cache_file_sound_definition *owning_sound, short new_last_permutation_index);
    short get_last_permutation_index(s_cache_file_sound_definition *owning_sound) const;
    short get_discarded_permutation_index(s_cache_file_sound_definition *owning_sound) const;
    long get_first_deterministic_flag_index(s_cache_file_sound_definition *owning_sound) const;
};

struct s_cache_file_sound_permutation
{
    unsigned short import_name_index;
    unsigned short encoded_skip_fraction;
    unsigned long uncompressed_sample_count;
    long first_chunk_index;
    unsigned short chunk_count;
    signed char encoded_gain_db;
    signed char permutation_info_index;
};

struct s_sound_cache_file_gestalt_definition
{
    c_typed_tag_block<s_cache_file_sound_codec> codecs;
    c_typed_tag_block<s_sound_definition_playback_parameters> playback_parameters;
    c_typed_tag_block<s_sound_definition_scale_modifiers> scale_parameters;
    s_tag_block import_names;
    c_typed_tag_block<s_cache_file_sound_pitch_range_parameters> pitch_range_parameters;
    c_typed_tag_block<s_cache_file_sound_pitch_range> pitch_ranges;
    c_typed_tag_block<s_cache_file_sound_permutation> permutations;
    c_typed_tag_block<s_platform_sound_playback_definition> custom_playbacks;
    c_typed_tag_block<s_sound_language_info> language_durations;
    s_tag_block encoded_pitch_range_permutation_flags;                      // one bit per permutation, bytes big-endian
    s_tag_data naive_sample_data;                                     // cache_file_sound_get_sample_pointer
    unsigned long starting_naive_sample_data_offset;                           // cache_file_sound_get_sample_offset base
    unsigned long : 32;
    c_typed_tag_block<s_sound_permutation_chunk> chunks;
    c_typed_tag_block<s_sound_promotion_parameters> promotions;
    c_typed_tag_block<s_cache_file_sound_definition_extra_info> extra_infos;
};

typedef char sound_pitch_maximum_gain_offset[
    (offsetof(s_cache_file_sound_pitch_range_parameters, playback_bend) == 0xa) ? 1 : -1];

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char sound_promotion_size[(sizeof(s_sound_promotion_parameters) == 36) ? 1 : -1];
typedef char sound_promotion_runtime_timers_offset[
    (offsetof(s_sound_promotion_parameters, runtime_timers) == 12) ? 1 : -1];
typedef char sound_playback_parameters_size[
    (sizeof(s_sound_definition_playback_parameters) == 0x44) ? 1 : -1];
typedef char sound_playback_gain_offset[
    (offsetof(s_sound_definition_playback_parameters, gain_base_db) == 0x1c) ? 1 : -1];
typedef char sound_scale_modifiers_size[
    (sizeof(s_sound_definition_scale_modifiers) == 0x14) ? 1 : -1];
typedef char sound_pitch_bend_offset[
    (offsetof(s_cache_file_sound_pitch_range_parameters, bend) == 2) ? 1 : -1];
typedef char sound_pitch_runtime_bend_offset[
    (offsetof(s_cache_file_sound_pitch_range_parameters, runtime_bend) == 6) ? 1 : -1];
typedef char sound_pitch_parameters_size[
    (sizeof(s_cache_file_sound_pitch_range_parameters) == 0xe) ? 1 : -1];
typedef char sound_codec_size[
    (sizeof(s_cache_file_sound_codec) == 3) ? 1 : -1];
typedef char sound_gestalt_language_offset[
    (offsetof(s_sound_cache_file_gestalt_definition, language_durations) == 0x60) ? 1 : -1];
typedef char sound_gestalt_scale_offset[
    (offsetof(s_sound_cache_file_gestalt_definition, scale_parameters) == 0x18) ? 1 : -1];
typedef char sound_gestalt_pitch_parameters_offset[
    (offsetof(s_sound_cache_file_gestalt_definition, pitch_range_parameters) == 0x30) ? 1 : -1];
typedef char sound_gestalt_promotions_offset[
    (offsetof(s_sound_cache_file_gestalt_definition, promotions) == 0xa0) ? 1 : -1];
typedef char sound_cache_file_sound_pitch_range_size[
    (sizeof(s_cache_file_sound_pitch_range) == 12) ? 1 : -1];
typedef char sound_permutation_size[
    (sizeof(s_cache_file_sound_permutation) == 16) ? 1 : -1];
typedef char sound_gestalt_offset_permutations[
    (offsetof(s_sound_cache_file_gestalt_definition, permutations) == 0x48) ? 1 : -1];
typedef char sound_chunk_size[
    (sizeof(s_sound_permutation_chunk) == 20) ? 1 : -1];
typedef char sound_gestalt_offset_pitch_ranges[
    (offsetof(s_sound_cache_file_gestalt_definition, pitch_ranges) == 0x3c) ? 1 : -1];
typedef char sound_gestalt_offset_platform_playbacks[
    (offsetof(s_sound_cache_file_gestalt_definition, custom_playbacks) == 0x54) ? 1 : -1];
typedef char sound_gestalt_offset_runtime_permutation_flags[
    (offsetof(s_sound_cache_file_gestalt_definition, encoded_pitch_range_permutation_flags) == 0x6c) ? 1 : -1];
typedef char sound_gestalt_offset_sample_data[
    (offsetof(s_sound_cache_file_gestalt_definition, naive_sample_data) == 0x78) ? 1 : -1];
typedef char sound_gestalt_offset_chunks[
    (offsetof(s_sound_cache_file_gestalt_definition, chunks) == 0x94) ? 1 : -1];
typedef char sound_gestalt_offset_extra_infos[
    (offsetof(s_sound_cache_file_gestalt_definition, extra_infos) == 0xac) ? 1 : -1];
#endif

#endif // SOUND_SOUND_CACHE_FILE_GESTALT_H
