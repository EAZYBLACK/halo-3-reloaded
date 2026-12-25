#ifndef AI_AI_DIALOGUE_QUEUE_DATA_H
#define AI_AI_DIALOGUE_QUEUE_DATA_H

// One row of global_dialogue_priorities (ai_dialogue.obj), 24 bytes.
struct s_priority_definition
{
    short priority;
    short overlap_priority;
    float allowable_queue_delay;
    float pre_delay;
    float notification_delay;
    float post_delay;
    short max_combat_status;
    short perception_type;
};
typedef char dialogue_priority_definition_size[(sizeof(s_priority_definition) == 24) ? 1 : -1];
extern const s_priority_definition global_dialogue_priorities[16];
extern "C" void ai_dialogue_notify(long unit_index, short vocalization_index, long record_index, struct ai_information_packet *information);

#endif // AI_AI_DIALOGUE_QUEUE_DATA_H
