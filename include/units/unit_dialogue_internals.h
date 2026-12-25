#ifndef UNITS_UNIT_DIALOGUE_INTERNALS_H
#define UNITS_UNIT_DIALOGUE_INTERNALS_H

#include <stddef.h>
#include <string.h>
#include "cseries/cseries.h"
#include "tag_files/tag_types.h"
#include "ai/team_dialogue_state.h"
#include "sound/game_sound_deterministic_permutation.h"
#include "ai/ai_information_packet.h"
#include "ai/unit_dialogue_types.h"
#include "units/dialogue_definitions.h"

extern "C" void ai_dialogue_notify(
    long unit_index, short vocalization_index, long record_index, ai_information_packet *information);

struct s_vocalization_sound
{
    long flags;
    long vocalization_name;
    s_tag_reference sound;
};

// One line a character is going to say, waiting in its team's queue.
struct s_vocalization_record
{
    short identifier;
    short vocalization_index;
    long speaker_unit_index;
    long sound_definition_index;
    short dialogue_team_index;
    bool same_team_response;
    long creation_time;
    long start_time;
    short notification_delay;
    short post_delay;
    short duration;
    short allowable_queue_delay;
    s_game_sound_deterministic_permutation deterministic_permutation;
    short priority;
    long required_dialogue_state;
    ai_information_packet ai_packet;
    bool started;
    bool notified;
    long responding_to_record_index;
    bool remove;
    long variant_designator;
    long next_record_index;
};
typedef char dialogue_vocalization_record_size[(sizeof(s_vocalization_record) == 0x5c) ? 1 : -1];
typedef char dialogue_vocalization_record_deletion_offset[(offsetof(s_vocalization_record, remove) == 0x50) ? 1 : -1];

#endif // UNITS_UNIT_DIALOGUE_INTERNALS_H
