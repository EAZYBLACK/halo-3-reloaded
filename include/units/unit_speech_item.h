#ifndef UNITS_UNIT_SPEECH_ITEM_H
#define UNITS_UNIT_SPEECH_ITEM_H

#include <stddef.h>
#include "ai/ai_information_packet.h"
#include "sound/game_sound_deterministic_permutation.h"

// Speech request carrying
// the dialogue/sound indices, delay and information packet at these offsets.
struct unit_speech_item
{
    short vocalization_index;
    signed char priority; // e_dialogue_priority
    bool permutation_valid;
    s_game_sound_deterministic_permutation deterministic_permutation;
    long vocalization_record_index;
    long sound_definition_index;
    short ai_notification_delay;
    short pause_time;
    ai_information_packet ai;
};

typedef char unit_speech_item_size[(sizeof(unit_speech_item) == 0x34) ? 1 : -1];
typedef char unit_speech_item_ai_offset[(offsetof(unit_speech_item, ai) == 0x14) ? 1 : -1];

typedef char unit_speech_item_deterministic_permutation_offset[(offsetof(unit_speech_item, deterministic_permutation) == 4) ? 1 : -1];

#endif // UNITS_UNIT_SPEECH_ITEM_H
