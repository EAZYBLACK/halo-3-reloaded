#ifndef UNITS_WEAPON_ADDITION_METHOD_TYPES_H
#define UNITS_WEAPON_ADDITION_METHOD_TYPES_H

enum e_weapon_addition_method
{
    _weapon_addition_method_none = -1,
    _weapon_addition_method_normal = 0,
    _weapon_addition_method_silent = 1,
    _unit_add_weapon_as_only_weapon = 2,
    _unit_add_weapon_as_primary_weapon = 3,
    _weapon_addition_method_swap_for_primary_weapon = 4,
    _unit_add_weapon_as_secondary_weapon = 5,
    _unit_add_weapon_swap_for_secondary_weapon = 6,
    _unit_add_weapon_as_secondary_weapon_silently = 7,
    k_weapon_addition_method_count
};

#endif // UNITS_WEAPON_ADDITION_METHOD_TYPES_H
