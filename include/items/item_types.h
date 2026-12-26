#ifndef ITEMS_ITEM_TYPES_H
#define ITEMS_ITEM_TYPES_H

#include <stddef.h>

#include "objects/object_datum.h"
#include "items/multiplayer_weapon_tracker.h"

// bits of item_datum::inventory_flags
enum e_item_datum_flags
{
    _item_ever_in_unit_inventory_bit = 0,
    _item_belongs_to_player_bit,
    _item_does_not_accelerate_bit,
    _item_needs_placement_position_fixup_bit,
    _item_infinite_supply_bit
};

// values of item_datum::inventory_state
enum
{
    _item_inventory_state_free = 0,
    _item_inventory_state_readied,
    _item_inventory_state_hidden,
    _item_inventory_state_stowed,
    k_item_inventory_state_count
};

struct item_datum {
    object_datum object;
    unsigned char inventory_flags;
    unsigned char inventory_state;
    short detonation_ticks;
    long ignore_object_index;
    long last_relevant_time;
    long inventory_unit_index;
    long last_inventory_unit_index;              // (item_in_unit_inventory keeps the last carrier on removal)
};
typedef item_datum s_item_datum;

struct equipment_datum {
    item_datum item;
    long game_time_at_creation;
    long last_use_time;
    unsigned char charges_used;
    unsigned char proximity_triggered_counter;
    s_damage_owner creator_damage_owner;
    long looping_effect_index;
};
typedef equipment_datum s_equipment_datum;

typedef char equipment_proximity_triggered_counter_offset[(offsetof(equipment_datum, proximity_triggered_counter) == 0x17d) ? 1 : -1];
typedef char equipment_creator_damage_owner_offset[(offsetof(equipment_datum, creator_damage_owner) == 0x180) ? 1 : -1];
typedef char equipment_looping_effect_offset[(offsetof(equipment_datum, looping_effect_index) == 0x18c) ? 1 : -1];

typedef char item_detonation_timer_offset[(offsetof(item_datum, detonation_ticks) == 0x162) ? 1 : -1];

typedef char item_types_size_item[(sizeof(item_datum) == 0x174) ? 1 : -1];
typedef char item_types_size_equipment[(sizeof(equipment_datum) == 0x190) ? 1 : -1];
typedef char item_types_offset_map_variant_index[(offsetof(item_datum, object.map_variant_index) == 0x18) ? 1 : -1];
typedef char item_types_offset_last_unit[(offsetof(item_datum, last_inventory_unit_index) == 0x170) ? 1 : -1];

#endif // ITEMS_ITEM_TYPES_H
