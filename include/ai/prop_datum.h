#ifndef AI_PROP_DATUM_H
#define AI_PROP_DATUM_H

#include <stddef.h>

#include "ai/prop_state.h"
#include "ai/prop_view.h"
#include "ai/Zone.h"

// Remembered search areas: behavior pursuit_discard_area/pursuit_area_discarded
// read five packed zone/area pairs at +0x3a and the current area at +0x50.

// bits of prop_datum::dialogue_ability_flags, prop_datum::dialogue_completed_flags
enum
{
    _prop_anounce_bit = 0,
    _prop_remind_bit
};

// bits of prop_datum::flags
enum
{
    _prop_flag_greeted = 0,
    _prop_flag_vocalized_investigate,
    _prop_flag_vocalized_pursuit,
    _prop_flag_vocalized_pursuit_failure,
    _prop_flag_dialogue_calculated,
    _prop_flag_resurrecting,
    _prop_flag_ally_status_changed,
    _prop_flag_has_fired_upon_us
};

// A single AI prop: salience, ownership, dialogue, and search state.
struct prop_datum {
    short identifier;
    short type;
    short status;
    short pad06;
    long object_index;
    float importance;
    float salience;
    short prop_class;
    short pad16;
    long forced_retention_time;
    long next_prop_index;
    long first_prop_ref_index;
    long actor_index;
    short team_index;                                   // (clump_new_prop_init, actor_select_prop)
    bool swarm;
    bool enemy;
    bool ally;
    bool player;
    bool ignore;
    char pad2f;
    short flags;
    unsigned char dialogue_ability_flags;
    unsigned char dialogue_completed_flags;
    short magic_sight_ticks;                     // (prop_status_get_ineffability)
    short comment_timer;
    short remind_timer;
    zone_area_ref discarded_pursuit_areas[5];
    signed char current_pursuit_index;
    signed char num_discarded_areas;
    zone_area_ref pursuit_area;
    prop_state state;
};
typedef prop_datum s_prop_datum;

typedef char prop_datum_size[(sizeof(prop_datum) == 0xc4) ? 1 : -1];
typedef char prop_datum_off_type[(offsetof(prop_datum, type) == 2) ? 1 : -1];
typedef char prop_datum_off_team_index[(offsetof(prop_datum, team_index) == 0x28) ? 1 : -1];
typedef char prop_datum_off_magic_sight_ticks[(offsetof(prop_datum, magic_sight_ticks) == 0x34) ? 1 : -1];

typedef char prop_datum_discarded_pursuit_areas_offset[(offsetof(prop_datum, discarded_pursuit_areas) == 0x3a) ? 1 : -1];
typedef char prop_datum_pursuit_area_offset[(offsetof(prop_datum, pursuit_area) == 0x50) ? 1 : -1];

// March: c_game_state_consumer_datum_array<tracking_datum> over props.obj's tracking_data (TLS 0x831df768, 0x100-byte
// datums). prop_state_get returns &state when the prop ref has a view; prop_view_get returns the view bytes after it
// (the byte-array alias is retained for existing readers).
struct tracking_datum {
    short identifier;                             // datum salt
    short pad2;
    prop_state state;
    prop_view view;
};

typedef char tracking_datum_size[(sizeof(tracking_datum) == 0x100) ? 1 : -1];
typedef char tracking_datum_off_state[(offsetof(tracking_datum, state) == 4) ? 1 : -1];

typedef char tracking_datum_off_view[(offsetof(tracking_datum, view) == 0x74) ? 1 : -1];

#endif // AI_PROP_DATUM_H
