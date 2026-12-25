#ifndef ITEMS_WEAPON_DEFINITION_FLAGS_H
#define ITEMS_WEAPON_DEFINITION_FLAGS_H

enum e_weapon_definition_flags
{
    _weapon_definition_must_be_readied = 3,
    _weapon_doesnt_count_toward_maximum_bit = 4,
    _weapon_definition_prevents_grenade_throwing = 6,
    _weapon_definition_detonates_when_dropped = 10,
    _weapon_definition_cannot_fire_at_maximum_age = 11,
    _weapon_definition_support_weapon = 13,
    _weapon_definition_cannot_fire_while_boosting = 19,
    _weapon_definition_can_be_dual_wielded = 22,
    _weapon_definition_can_only_be_dual_wielded = 23,
    _weapon_definition_melee_only = 24,
    _weapon_cannot_fire_if_parent_dead_bit = 25,
    _weapon_ages_with_each_kill_bit = 26,
    _weapon_uses_old_dual_weapon_error_bit = 27
};

#endif // ITEMS_WEAPON_DEFINITION_FLAGS_H
