#ifndef GAME_MULTIPLAYER_EVENT_RESPONSE_DEFINITION_H
#define GAME_MULTIPLAYER_EVENT_RESPONSE_DEFINITION_H

#include "tag_files/tag_types.h"
#include "cseries/language_types.h"

struct s_multiplayer_event_sound_response_definition {
    unsigned short flags;
    s_tag_reference sounds[k_language_count];
    float probability;
};
// values of s_multiplayer_event_response_definition::excluded_input, s_multiplayer_event_response_definition::required_input
enum
{
    _game_engine_event_input_none = 0,
    _game_engine_event_input_cause_player,
    _game_engine_event_input_cause_team,
    _game_engine_event_input_effect_player,
    _game_engine_event_input_effect_team,
    k_number_of_game_engine_event_inputs
};

// values of s_multiplayer_event_response_definition::splitscreen_suppression
enum
{
    _game_engine_event_splitscreen_suppression_none = 0,
    _game_engine_event_splitscreen_suppression_audio,
    _game_engine_event_splitscreen_suppression_audio_if_overlapping,
    _game_engine_event_splitscreen_suppression_text,
    _game_engine_event_splitscreen_suppression_text_and_audio,
    k_number_of_game_engine_event_splitscreen_suppressions
};

struct s_multiplayer_event_response_definition {
    unsigned short flags;
    short event_type;
    short event;
    short audience;
    short display_priority;
    short sub_priority;
    short display_context;
    short pad_e;
    long display_string;
    long medal_name;
    short required_input;
    short excluded_input;
    short splitscreen_suppression;
    short pad1e;
    long primary_string;
    long primary_string_duration_in_seconds;
    unsigned char display_string_plural_string[4];
    float announcer_sound_delay_in_seconds;
    unsigned short sound_flags;
    s_tag_reference sounds[k_language_count];
    unsigned char probability[4];
    long sound_permutation_count;
    TAG_POINTER(s_multiplayer_event_sound_response_definition) sound_permutations;
    TAG_POINTER(void) sound_permutation_definition;
};

#endif
