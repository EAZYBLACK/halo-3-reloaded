#ifndef ITEMS_WEAPON_PART_INDEX_TYPES_H
#define ITEMS_WEAPON_PART_INDEX_TYPES_H

// values of s_simulation_weapon_fire_event_data::barrel_index
enum
{
    _weapon_barrel_primary = 0,
    _weapon_barrel_secondary,
    k_weapon_barrel_count
};

// values of weapon_datum::primary_trigger_direction
enum
{
    _weapon_trigger_primary = 0,
    _weapon_trigger_secondary,
    k_weapon_trigger_count
};

enum
{
    _weapon_magazine_primary = 0,
    _weapon_magazine_secondary
};

#endif // ITEMS_WEAPON_PART_INDEX_TYPES_H
