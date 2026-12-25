#ifndef AI_TEAM_DIALOGUE_STATE_H
#define AI_TEAM_DIALOGUE_STATE_H
#include <stddef.h>
// ai_dialogue.cpp indexes the prefix by vocalization and stores cooldown expiry
// ticks. ai.cpp initializes and updates obsess_unit_index at +0x7d8.
struct team_dialogue_state
{
    long dialogue_vocalization_suppression_timer[500];
    long first_record_index;
    short queued_records;
    long obsess_unit_index;
};
typedef char team_dialogue_state_size[(sizeof(team_dialogue_state) == 2012) ? 1 : -1];
typedef char team_dialogue_state_queue_offset[(offsetof(team_dialogue_state, first_record_index) == 0x7d0) ? 1 : -1];
typedef char team_dialogue_state_queued_records_offset[(offsetof(team_dialogue_state, queued_records) == 0x7d4) ? 1 : -1];
typedef char team_dialogue_state_obsess_unit_index_offset[(offsetof(team_dialogue_state, obsess_unit_index) == 0x7d8) ? 1 : -1];
#endif
