#ifndef AI_ACTOR_TYPES_H
#define AI_ACTOR_TYPES_H

// every kind of AI character : actor_datum::type
enum
{
    _actor_elite = 0,
    _actor_jackal,
    _actor_grunt,
    _actor_hunter,
    _actor_engineer,
    _actor_assassin,
    _actor_player,
    _actor_marine,
    _actor_crew,
    _actor_combat_form,
    _actor_infection_form,
    _actor_carrier_form,
    _actor_monitor,
    _actor_sentinel,
    _actor_none,
    _actor_mounted_weapon,
    _actor_brute,
    _actor_prophet,
    _actor_bugger,
    _actor_juggernaut,
    _actor_pureform_stealth,
    _actor_pureform_tank,
    _actor_pureform_ranged,
    _actor_scarab,
    _actor_guardian
};

// Functions defined in tu/ailibxbox/actor_types.cpp that other units call.

bool actor_is_leader(long follower_actor_index, long leader_actor_index);

// Data defined in tu/ailibxbox/actor_types.cpp that other units use.

extern const short g_actor_type_default_team[];
extern const short g_actor_type_leader_type[];

#endif // AI_ACTOR_TYPES_H
