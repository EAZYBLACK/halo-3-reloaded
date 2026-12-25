#ifndef ITEMS_WEAPON_DEFINITION_FLAGS_H
#define ITEMS_WEAPON_DEFINITION_FLAGS_H

enum e_weapon_definition_flags
{
    _weapon_must_be_readied_bit = 3,
    _weapon_doesnt_count_toward_maximum_bit = 4,
    _weapon_prevents_grenade_throwing_bit = 6,
    _weapon_detonates_when_dropped_bit = 10,
    _weapon_cannot_fire_at_maximum_age_bit = 11,
    _weapon_support_bit = 13,
    _weapon_cannot_fire_while_boosting_bit = 19,
    _weapon_can_be_dual_wielded_bit = 22,
    _weapon_can_only_be_dual_wielded_bit = 23,
    _weapon_melee_only_bit = 24,
    _weapon_cannot_fire_if_parent_dead_bit = 25,
    _weapon_ages_with_each_kill_bit = 26,
    _weapon_uses_old_dual_weapon_error_bit = 27
};

#endif // ITEMS_WEAPON_DEFINITION_FLAGS_H
