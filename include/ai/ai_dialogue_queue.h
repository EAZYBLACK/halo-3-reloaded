#ifndef AI_AI_DIALOGUE_QUEUE_H
#define AI_AI_DIALOGUE_QUEUE_H

// Functions defined in tu/ailibxbox/ai_dialogue_queue.cpp that other units call.

struct ai_information_packet;
class c_dialogue_event;
struct team_dialogue_state;

void multi_deletion_remove_marked(team_dialogue_state *dialogue_state);
float ai_dialogue_queue_unit_vocalization_weight(long unit_index, short vocalization_index);
bool queue_remove_record(struct team_dialogue_state * dialogue_state, long record_index);
void record_delete(long record_index);
void ai_dialogue_queue_update(void);
void ai_dialogue_queue_vocalization_interrupted(long unit_index, long record_index);
void ai_dialogue_queue_handle_object_deleted(long object_deleted_index);
long ai_queue_dialogue(c_dialogue_event *event, long unit_index, short vocalization_index, long sound_definition_index, long desired_start_time,
    long responding_to_record_index, ai_information_packet *ai_packet);

#endif // AI_AI_DIALOGUE_QUEUE_H
