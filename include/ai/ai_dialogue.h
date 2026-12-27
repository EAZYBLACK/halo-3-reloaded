#ifndef AI_AI_DIALOGUE_H
#define AI_AI_DIALOGUE_H

// Functions defined in tu/ailibxbox/ai_dialogue.cpp.

struct ai_dialogue_definitions;
class c_dialogue_event;
class c_dialogue_option;
struct team_dialogue_state;
struct unit_speech_item;

ai_dialogue_definitions *ai_dialogue_globals_get();
short ai_dialogue_get_involuntary_vocalization_index(short involuntary_index);
void ai_dialogue_event_aggregate_options(c_dialogue_event *event, c_dialogue_option *options, short *num_options, short);
short ai_dialogue_event(c_dialogue_option *options, short num_options);
bool ai_dialogue_event(c_dialogue_event *event);
void dialogue_emotion(long actor_index, short emotion, short duration);
team_dialogue_state *team_dialogue_state_get(short team_index);
void ai_dialogue_started(long unit_index, unit_speech_item *speech);
float dialogue_player_weighting(long unit_index);
extern "C" bool actor_grunt(long actor_index, short grunt_type);
extern "C" bool ai_dialogue_test(c_dialogue_event *event);

struct vocalization_pattern;

void __tls_set_g_team_dialogue_state_allocator(void *new_address);
void __tls_set_g_vocalization_record_allocator(void *new_address);
bool pattern_match_ai_type_name(long object_index, long type_name, float * pattern_specificity);
bool ai_dialogue_event_internal(ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, c_dialogue_option *options,
    short max_num_options, short *num_options);
bool dialogue_speak(ai_dialogue_definitions *dialogue_globals, long vocalization_start_time, c_dialogue_option *option, long *record_index_out);
short dialogue_choose_option(c_dialogue_option *options, short num_options);
bool ai_dialogue_event_evaluate_pattern(ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, vocalization_pattern *pattern,
    c_dialogue_option *options, short max_num_options, short *num_options);
extern "C" bool pattern_match_spatial(long object_index1, long object_index2, short spatial_relation);
short dialogue_unit_can_vocalize(ai_dialogue_definitions *dialogue_globals, c_dialogue_event *event, vocalization_pattern *pattern,
    long unit_index, long *sound_definition_index_reference, float *vocalization_factor_reference);

#endif // AI_AI_DIALOGUE_H
