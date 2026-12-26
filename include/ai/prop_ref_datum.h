#ifndef AI_PROP_REF_DATUM_H
#define AI_PROP_REF_DATUM_H

#include <stddef.h>

#include "cseries/cseries_wrapped.h"

enum e_prop_ref_flags;

// values of prop_ref_datum::perception, prop_view::orphan_visibility, prop_view::ineffability
enum
{
    _actor_perception_none = 0,
    _actor_perception_partial,
    _actor_perception_full,
    _actor_perception_unmistakable,
    NUMBER_OF_ACTOR_PERCEPTION_TYPES
};

// values of prop_ref_datum::type, prop_datum::type, temp_prop::type
enum
{
    _prop_type_unused = 0,
    _prop_type_enemy,
    _prop_type_friend,
    _prop_type_danger_zone,
    _prop_type_vehicle,
    _prop_type_neutral_body,
    _prop_type_enemy_body,
    _prop_type_friend_body,
    _prop_type_interesting_object,
    k_prop_type_count
};

// values of prop_ref_datum::status, prop_datum::status
enum
{
    _prop_status_unacknowledged = 0,
    _prop_status_acknowledged,
    _prop_status_becoming_orphaned,
    _prop_status_orphan,
    _prop_status_becoming_acknowledged,
    NUMBER_OF_PROP_STATES
};

// values of prop_ref_datum::line_of_sight, firing_position::line_of_sight, prop_view::line_of_sight
enum
{
    _ai_line_of_sight_clear = 0,
    _ai_line_of_sight_occluded,
    _ai_line_of_sight_from_cover,
    _ai_line_of_sight_to_cover,
    _ai_line_of_sight_obstructed,
    NUMBER_OF_AI_LINE_OF_SIGHTS
};

struct prop_ref_datum {
    short identifier;                             // (datum salt)
    signed char type;
    signed char dialogue_event;
    unsigned char dialogue_index;
    unsigned char dialogue_ticks;
    // prop_get_visibility compares with NONE
    signed char stimulus;                // actor_perception stores the signed _prop_stimulus_none (-1)
    unsigned char stimulus_decay_ticks;
    long actor_index;
    long prop_index;
    long object_index;
    long tracking_index;
    float awareness;                 // (actor_props_update integrates get_awareness_delta)
    signed char status;
    signed char perception;                // (prop_perceive, actor_prop_refresh_status)
    union {
        signed char visibility_and_line_of_sight;
        // line_of_sight is the high nibble (actor_type_scarab.cpp, actor_type_flood.cpp: visibility_and_line_of_sight << 24 & 0xf0000000),
        // visibility the low one (ai_player.cpp: visibility_and_line_of_sight << 28); MSB-first on the console, LSB-first on x86.
        struct {
#if defined(_XBOX) && !defined(__clang__)
            signed char line_of_sight : 4;
            signed char visibility : 4;
#else
            signed char visibility : 4;
            signed char line_of_sight : 4;
#endif
        };
    };
    // March clump_dialogue_update 82f97588 calls this specialization's set/test.
    c_flags_no_init<e_prop_ref_flags, unsigned char, 3> flags;
    short status_refresh_timer;
    short state_refresh_timer;
    long actor_next_prop_ref_index;
    long actor_prev_prop_ref_index;                 // (actor's doubly linked list)
    long clump_next_prop_ref_index;
    long clump_prev_prop_ref_index;                 // (prop's doubly linked list)
    float distance;
    float salience;
};

typedef char prop_ref_datum_size[(sizeof(prop_ref_datum) == 0x3c) ? 1 : -1];
typedef char prop_ref_datum_off_dialogue_event[(offsetof(prop_ref_datum, dialogue_event) == 0x03) ? 1 : -1];
typedef char prop_ref_datum_off_dialogue_index[(offsetof(prop_ref_datum, dialogue_index) == 0x04) ? 1 : -1];
typedef char prop_ref_datum_off_dialogue_ticks[(offsetof(prop_ref_datum, dialogue_ticks) == 0x05) ? 1 : -1];
typedef char prop_ref_datum_off_previous_ref[(offsetof(prop_ref_datum, actor_prev_prop_ref_index) == 0x28) ? 1 : -1];
typedef char prop_ref_datum_off_prop_previous_ref[(offsetof(prop_ref_datum, clump_prev_prop_ref_index) == 0x30) ? 1 : -1];
typedef char prop_ref_datum_off_flags[(offsetof(prop_ref_datum, flags) == 0x1f) ? 1 : -1];
typedef char prop_ref_datum_off_stimulus_ticks[(offsetof(prop_ref_datum, stimulus_decay_ticks) == 0x07) ? 1 : -1];
typedef char prop_ref_datum_off_awareness[(offsetof(prop_ref_datum, awareness) == 0x18) ? 1 : -1];
typedef char prop_ref_datum_off_perception[(offsetof(prop_ref_datum, perception) == 0x1d) ? 1 : -1];
typedef char prop_ref_datum_off_status_refresh[(offsetof(prop_ref_datum, status_refresh_timer) == 0x20) ? 1 : -1];
typedef char prop_ref_datum_off_state_refresh[(offsetof(prop_ref_datum, state_refresh_timer) == 0x22) ? 1 : -1];

#endif // AI_PROP_REF_DATUM_H
