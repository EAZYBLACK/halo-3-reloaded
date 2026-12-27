#ifndef AI_DIALOGUE_EVENT_H
#define AI_DIALOGUE_EVENT_H

#include "ai/ai_information_data.h"

struct unit_datum;
struct actor_datum;

// values of c_dialogue_event::hostility, vocalization_pattern::hostility
enum
{
    _dialogue_hostility_none = 0,
    _dialogue_hostility_self,
    _dialogue_hostility_neutral,
    _dialogue_hostility_friend,
    _dialogue_hostility_enemy,
    _dialogue_hostility_traitor,
    k_dialogue_hostility_count
};

// March 82eb77a8 constructs the event; prop_dialogue.cpp consumes this layout.
class c_dialogue_event
{
public:
    c_dialogue_event() {}
    c_dialogue_event(short, long, long, long, short, ai_information_data *);
    short dialogue_index;
    long record_im_responding_to_index;
    short damage_type;
    long required_state;
    ai_information_data info;
    long subject_unit_index;
    unit_datum *subject_unit;
    actor_datum *subject_actor;
    short subject_team_index, subject_actor_type;
    long cause_object_index;
    unit_datum *cause_unit;
    actor_datum *cause_actor;
    long cause_unit_index;
    short cause_team_index, cause_actor_type, hostility;
};

typedef char c_dialogue_event_size_check[(sizeof(void *) != 4 || sizeof(c_dialogue_event) == 0x50) ? 1 : -1];

#endif
