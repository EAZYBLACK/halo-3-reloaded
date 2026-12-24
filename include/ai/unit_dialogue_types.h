#ifndef AI_UNIT_DIALOGUE_TYPES_H
#define AI_UNIT_DIALOGUE_TYPES_H

#include <stddef.h>
#include "units/unit_speech_item.h"

struct s_unit_dialogue
{
    long dialogue_index;
    long designator;
    long dialogue_effect_id; // mission_dialogue_play_line: March 82f9bddc reads +8
    unit_speech_item current; // unit_dialogue.cpp: active request begins at +0xc
    short damage_minor_decay_timer;
    short damage_minor_sounds;
    short damage_minor_timer;
    short damage_major_timer;
    long last_speech_finished_time;
    bool played;
    bool notified;
    bool finished;
    short sound_timer;
    short ai_delay_timer;
    short post_delay_timer;
    short pad56;
    long impulse_sound_index;
};

typedef char unit_dialogue_playback_offset[(offsetof(s_unit_dialogue, dialogue_effect_id) == 8) ? 1 : -1];

typedef char unit_dialogue_current_type_offset[(offsetof(s_unit_dialogue, current) + offsetof(unit_speech_item, priority) == 0xe) ? 1 : -1];

typedef char unit_dialogue_sound_timer_offset[(offsetof(s_unit_dialogue, sound_timer) == 0x50) ? 1 : -1];
typedef char unit_dialogue_state_size[(sizeof(s_unit_dialogue) == 0x5c) ? 1 : -1];

#endif // AI_UNIT_DIALOGUE_TYPES_H
