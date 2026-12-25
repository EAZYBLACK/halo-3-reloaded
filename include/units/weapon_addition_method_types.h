#ifndef UNITS_WEAPON_ADDITION_METHOD_TYPES_H
#define UNITS_WEAPON_ADDITION_METHOD_TYPES_H

enum e_weapon_addition_method
{
    _unit_add_weapon_unknown_method = -1,
    _unit_add_weapon_normally = 0,
    _unit_add_weapon_silently = 1,
    _unit_add_weapon_as_only_weapon = 2,
    _unit_add_weapon_as_primary_weapon = 3,
    _unit_add_weapon_swap_for_primary_weapon = 4,
    _unit_add_weapon_as_secondary_weapon = 5,
    _unit_add_weapon_swap_for_secondary_weapon = 6,
    _unit_add_weapon_as_secondary_weapon_silently = 7,
    k_unit_add_weapon_modes_count
};

#endif // UNITS_WEAPON_ADDITION_METHOD_TYPES_H
