#ifndef AI_AI_DIALOGUE_DEFINITIONS_H
#define AI_AI_DIALOGUE_DEFINITIONS_H

#include <stddef.h>
#include "tag_files/tag_types.h"

// AI dialogue (adlg) tag layouts.
struct s_involuntary_vocalization { short vocalization_index; short pad; };
// bits of vocalization_pattern::flags
enum
{
    _pattern_subject_visible_bit = 0,
    _pattern_cause_visible_bit,
    _pattern_friends_present_bit,
    _pattern_subject_is_target_bit,
    _pattern_cause_is_target_bit,
    _pattern_cause_is_player_or_speaker_is_player_ally_bit,
    _pattern_cause_is_primary_player_ally_bit,
    _pattern_cause_is_infantry_bit,
    _pattern_subject_is_infantry_bit,
    _pattern_speaker_is_infantry_bit
};

// values of vocalization_pattern::danger_level
enum
{
    _danger_none = 0,
    _danger_broadly_facing,
    _danger_shooting_near,
    _danger_shooting_at,
    _danger_extremely_close,
    _danger_shield_damage,
    _danger_shield_extended_damage,
    _danger_body_damage,
    _danger_body_extended_damage,
    k_danger_level_count
};

struct vocalization_pattern {
    short dialogue_type;
    short vocalization_index;
    union {
        struct { short next_index; short pad6; };
        long vocalization_name;
    };
    short speaker_type;
    short listener_type;
    short hostility;
    short flags;
    unsigned short cause_actor_type;
    short cause_type;
    long cause_ai_type_name;
    short speaker_object_type;
    short padding1a;
    short speaker_behavior;
    short danger_level;
    short attitude;
    unsigned char speaker_subject_spatial_relation;
    unsigned char speaker_cause_spatial_relation;
    long condition_flags;
    unsigned short spatial_relation;
    short damage_type;
    unsigned short subject_actor_type;
    short subject_type;
    long subject_ai_type_name;
};
typedef char vocalization_pattern_size[(sizeof(vocalization_pattern) == 0x34) ? 1 : -1];
struct vocalization_pattern_range { short start, count; };
// bits of s_dialogue_reply_option::flags
enum
{
    _response_nonexclusive_bit = 0,
    _response_trigger_bit
};

// values of s_dialogue_reply_option::response_type
enum
{
    _response_type_friend = 0,
    _response_type_enemy,
    _response_type_listener,
    _response_type_joint,
    _response_type_peer,
    _response_type_leader,
    _response_type_friend_infantry,
    k_response_type_count
};

struct s_dialogue_reply_option {
    long vocalization_name;
    short flags;
    unsigned short vocalization_index;
    short response_type;
    unsigned short dialogue_index;
};
// values of s_dialogue_vocalization::perception_type
enum
{
    _dialogue_perception_type_none = 0,
    _dialogue_perception_type_speaker,
    _dialogue_perception_type_listener,
    k_dialogue_perception_type_count
};

struct s_dialogue_vocalization {
    long vocalization_name;
    short parent_index;
    short priority;
    unsigned long flags;
    short glance_type;
    short listener_glance_type;
    short perception_type;
    short max_combat_status;
    short animation_impulse;
    short proxy_dialogue_index;
    float sound_disallowed_delay;
    float allowable_queue_delay;
    float pre_delay;
    float notification_delay;
    float post_delay;
    float repeat_delay;
    float weight;
    float speaker_freeze_time;
    float listener_freeze_time;
    short speaker_emotion;
    short listener_emotion;
    float player_skip_fraction;
    float flood_skip_fraction;
    float skip_fraction;
    long sample_line;
    long responses_count;
    TAG_POINTER(s_dialogue_reply_option) responses;
    long responses_definition;
};
typedef char dialogue_vocalization_size[(sizeof(s_dialogue_vocalization) == 0x5c) ? 1 : -1];
typedef char dialogue_vocalization_repeat_delay_offset[(offsetof(s_dialogue_vocalization, repeat_delay) == 0x2c) ? 1 : -1];
typedef char dialogue_vocalization_replies_offset[(offsetof(s_dialogue_vocalization, responses_count) == 0x50) ? 1 : -1];
struct ai_dialogue_definitions {
    float strike_delay_min;
    float strike_delay_max;
    float remind_delay;
    float cover_curse_chance;
    c_typed_tag_block<s_dialogue_vocalization> vocalizations;
    c_typed_tag_block<vocalization_pattern> patterns;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    c_typed_tag_block<vocalization_pattern_range> dialogue_data;
    c_typed_tag_block<s_involuntary_vocalization> involuntary_data;
};
typedef char ai_dialogue_definitions_size[(sizeof(ai_dialogue_definitions) == 0x4c) ? 1 : -1];
typedef char ai_dialogue_definitions_involuntary_offset[(offsetof(ai_dialogue_definitions, involuntary_data) == 0x40) ? 1 : -1];

typedef char dialogue_pattern_vocalization_offset[(offsetof(vocalization_pattern, vocalization_index) == 0x2) ? 1 : -1];
typedef char dialogue_pattern_condition_offset[(offsetof(vocalization_pattern, condition_flags) == 0x24) ? 1 : -1];
typedef char dialogue_definitions_vocalizations_offset[(offsetof(ai_dialogue_definitions, vocalizations) == 0x10) ? 1 : -1];
typedef char dialogue_definitions_patterns_offset[(offsetof(ai_dialogue_definitions, patterns) == 0x1c) ? 1 : -1];
typedef char dialogue_definitions_dialogue_data_offset[(offsetof(ai_dialogue_definitions, dialogue_data) == 0x34) ? 1 : -1];

#endif // AI_AI_DIALOGUE_DEFINITIONS_H
