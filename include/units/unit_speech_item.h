#ifndef UNITS_UNIT_SPEECH_ITEM_H
#define UNITS_UNIT_SPEECH_ITEM_H

#include <stddef.h>

// Speech request carrying
// the dialogue/sound indices, delay and information packet at these offsets.
struct unit_speech_item
{
    short vocalization_index;
    signed char priority;
    bool permutation_valid;
    union
    {
        unsigned short deterministic_permutation;
        // Permutation split into separate pitch-range and index bytes.
        struct
        {
            unsigned char pitch_range;
            unsigned char permutation_index;
        };
    };
    short pad6;
    long vocalization_record_index;
    long sound_definition_index;
    short ai_notification_delay;
    short pause_time;
    // The same memory as ai_information_packet (ai/ai_information_packet.h), seen the way the code here uses it.
    struct s_information
    {
        short dialogue_index;
        short flags;
        long listener_object_index;
        long information_type;
        long prop_ref_index;
        long extra0;
        long extra1;
        long jindex;
        long expiration_time;
    } ai;
};

typedef char unit_speech_item_size[(sizeof(unit_speech_item) == 0x34) ? 1 : -1];
typedef char unit_speech_item_ai_offset[(offsetof(unit_speech_item, ai) == 0x14) ? 1 : -1];

typedef char unit_speech_item_deterministic_permutation_offset[(offsetof(unit_speech_item, deterministic_permutation) == 4) ? 1 : -1];

#endif // UNITS_UNIT_SPEECH_ITEM_H
