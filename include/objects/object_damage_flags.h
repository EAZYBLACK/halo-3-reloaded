#ifndef OBJECTS_OBJECT_DAMAGE_FLAGS_H
#define OBJECTS_OBJECT_DAMAGE_FLAGS_H

enum e_object_damage_flags
{
    _object_passed_body_damage_threshold_bit = 0,
    _object_passed_shield_damage_threshold_bit,
    _object_dead_bit,
    _object_shield_depleted_bit,
    _object_shield_depleted_permanently_bit,
    _object_shield_over_charging_bit,
    _object_die_act_of_god_bit,
    _object_die_act_of_god_silent_bit,
    _object_cannot_take_damage_bit,
    _object_body_charging_bit,
    _object_shield_charging_bit,
    _object_shield_charging_networked_bit,
    _object_die_act_of_god_no_statistics_bit,
    _object_shield_damage_scripted_bit,
    _object_hanging_on_to_life_bit,
    _object_die_from_no_riders_bit,
    _object_cannot_die_from_damage_bit
};

#endif // OBJECTS_OBJECT_DAMAGE_FLAGS_H
