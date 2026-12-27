#ifndef AI_EVENT_HANDLING_H
#define AI_EVENT_HANDLING_H

enum
{
    _recipients_clump = 0,
    _recipients_friends,
    _recipients_all,
    NUMBER_OF_COMM_RANGES
};

// Functions defined in tu/ailibxbox/event_handling.cpp.

struct ai_sound_data;

void handle_sound(long actor_source_index, long object_source_index, short recipients, bool test_audibility, ai_sound_data *sound);
void handle_intuition(long actor_index, long source_object_index, long source_prop_index, short recipients);
void actor_handle_bump(long actor_index, long source_unit_index);

struct ai_information_data;

bool actor_handle_speech(long actor_index, long source_actor_index, ai_information_data *comm);

#endif // AI_EVENT_HANDLING_H
