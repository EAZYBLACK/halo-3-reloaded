#ifndef UNITS_UNIT_DIALOGUE_INTERNALS_H
#define UNITS_UNIT_DIALOGUE_INTERNALS_H

#include <stddef.h>
#include <string.h>
#include "cseries/cseries.h"
#include "tag_files/tag_types.h"
#include "ai/team_dialogue_state.h"
#include "sound/game_sound_deterministic_permutation.h"

extern "C" void ai_dialogue_notify(
    long unit_index, short vocalization_index, long record_index, char *information);

struct s_vocalization_entry
{
    char header_storage[0x14];
    long sound_index;
};

struct s_unit_dialogue_definition
{
    char header_storage[0x14];
    s_tag_block vocalizations;
};

// The same memory as ai_information_packet (ai/ai_information_packet.h), seen the way the code here uses it.
struct unit_dialogue_information_packet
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
};

struct unit_dialogue_speech_item
{
    short vocalization;
    c_enum_no_init<long, signed char, 0, 16> priority;
    bool permutation_valid;
    unsigned short permutation;
    short permutation_flags;
    long vocalization_record_index;
    long sound_index;
    short notify_delay;
    short pause_time;
    unit_dialogue_information_packet ai;

    __forceinline unit_dialogue_speech_item() { memset(this, 0, sizeof(*this)); }
    __forceinline unit_dialogue_speech_item(const unit_dialogue_speech_item &other)
    {
        vocalization_record_index = other.vocalization_record_index;
        vocalization = other.vocalization;
        priority = other.priority.get();
        permutation_valid = other.permutation_valid;
        permutation = other.permutation;
        permutation_flags = other.permutation_flags;
        sound_index = other.sound_index;
        notify_delay = other.notify_delay;
        pause_time = other.pause_time;
        ai.dialogue_index = other.ai.dialogue_index;
        ai.flags = other.ai.flags;
        ai.listener_object_index = other.ai.listener_object_index;
        ai.information_type = other.ai.information_type;
        ai.prop_ref_index = other.ai.prop_ref_index;
        ai.extra0 = other.ai.extra0;
        ai.extra1 = other.ai.extra1;
        ai.jindex = other.ai.jindex;
        ai.expiration_time = other.ai.expiration_time;
    }
};

struct s_vocalization_record
{
    short identifier;
    short vocalization_index;
    long speaker_unit_index;
    long sound_definition_index;
    short dialogue_team_index;
    signed char same_team_response;
    long creation_time;
    long start_time;
    short notification_delay;
    short post_delay;
    short duration;
    short allowable_queue_delay;
    s_game_sound_deterministic_permutation deterministic_permutation;
    short priority;
    long required_dialogue_state;
    unit_dialogue_information_packet ai_packet;
    signed char started;
    bool notified;
    long responding_to_record_index;
    bool remove;
    long variant_designator;
    long next_record_index;
};
typedef char dialogue_vocalization_record_size[(sizeof(s_vocalization_record) == 0x5c) ? 1 : -1];
typedef char dialogue_vocalization_record_deletion_offset[(offsetof(s_vocalization_record, remove) == 0x50) ? 1 : -1];

// The same memory as s_unit_speech (ai/unit_dialogue_types.h), seen the way the code here uses it.
struct unit_dialogue_update_state
{
    long dialogue_index;
    long designator;
    long dialogue_effect_id;
    unit_dialogue_speech_item current;
    short damage_minor_decay_timer;
    short damage_minor_sounds;
    short damage_minor_timer;
    short damage_major_timer;
    long last_speech_finished_time;
    bool played;
    bool notified_ai;
    bool finished;
    char status_alignment;
    short sound_timer;
    short ai_delay_timer;
    short post_delay_timer;
    short delay_alignment;
    long impulse_sound_index;
};

typedef char dialogue_item_size[(sizeof(unit_dialogue_speech_item) == 0x34) ? 1 : -1];
typedef char dialogue_state_size[(sizeof(unit_dialogue_update_state) == 0x5c) ? 1 : -1];
typedef char dialogue_current_offset[(offsetof(unit_dialogue_update_state, current) == 0xc) ? 1 : -1];
typedef char dialogue_played_offset[(offsetof(unit_dialogue_update_state, played) == 0x4c) ? 1 : -1];
typedef char dialogue_sound_timer_offset[(offsetof(unit_dialogue_update_state, sound_timer) == 0x50) ? 1 : -1];

#endif // UNITS_UNIT_DIALOGUE_INTERNALS_H
