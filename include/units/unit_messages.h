#ifndef UNITS_UNIT_MESSAGES_H
#define UNITS_UNIT_MESSAGES_H

// NONE in action selection is -1. first_person_weapon_state_from_message maps idle (0) to the "idle" state.
// Each name follows the animation string id first_person_weapon_state_from_message maps it to.
// The overheat messages start the matching _action_*_weapon_overheat_* actions
// (unit_handle_message_from_weapon): weapon_update sends enter when the weapon
// overheats and exit once its heat reaches the recovery threshold.
enum e_unit_messages
{
    _unit_message_none = -1,
    _unit_message_weapon_idle = 0,
    _unit_message_weapon_primary_fire = 1,
    _unit_message_weapon_secondary_fire = 2,
    _unit_message_weapon_primary_misfire = 3,
    _unit_message_weapon_secondary_misfire = 4,
    _unit_message_weapon_light_on = 5,
    _unit_message_weapon_light_off = 6,
    _unit_message_weapon_reload_while_empty = 7,
    _unit_message_weapon_reload_while_full = 8,
    _unit_message_weapon_reload_continuous_enter = 9,
    _unit_message_weapon_reload_continuous_while_empty = 10,
    _unit_message_weapon_reload_continuous_while_full = 11,
    _unit_message_weapon_reload_continuous_exit = 12,
    _unit_message_weapon_charged = 13,
    _unit_message_weapon_overheating = 14,
    _unit_message_weapon_overheated_exit = 15,
    _unit_message_melee = 17,
    _unit_message_put_away_primary = 18,
    _unit_message_put_away_secondary = 19,
    _unit_message_ready_primary = 20,
    _unit_message_ready_secondary = 21,
    _unit_message_ready_primary_overheated = 22,
    _unit_message_ready_secondary_overheated = 23,
    _unit_message_unready_primary = 24,
    _unit_message_unready_secondary = 25,
    _unit_message_throw_grenade = 26,
    _unit_message_throw_grenade_overheated = 27,
    _unit_message_throw_equipment = 28,
    // First-person melee events, each paired with its melee animation name
    // (unit_action_melee_player_submit in tu/objectslibxbox/actions.cpp).
    _unit_message_melee_1sthit = 29,
    _unit_message_melee_1sthit2idle = 30,
    _unit_message_melee_2ndhit = 31,
    _unit_message_melee_2ndhit2idle = 32,
    _unit_message_melee_3rdhit = 33,
    _unit_message_melee_strike_1 = 34,
    _unit_message_melee_strike_2 = 35,
    _unit_message_melee_strike_3 = 36,
    _unit_message_melee_strike_4 = 37,
    _unit_message_melee_dash = 38,
    _unit_message_melee_lunge = 39,
    _unit_message_melee_dash_airborne = 40,
    _unit_message_melee_lunge_airborne = 41,
    _unit_message_melee_lunge_unaimed = 42,
    _unit_message_melee_lunge_unaimed_airborne = 43
};

#endif // UNITS_UNIT_MESSAGES_H
