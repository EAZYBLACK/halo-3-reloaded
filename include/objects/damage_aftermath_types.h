#ifndef OBJECTS_DAMAGE_AFTERMATH_TYPES_H
#define OBJECTS_DAMAGE_AFTERMATH_TYPES_H

#include "objects/damage_owner.h"
#include "objects/object_types.h"
#include "math/real_math_types.h"

// bits of s_damage_aftermath_result_data::flags, s_simulation_damage_aftermath_event_data::result_flags
enum
{
    _object_damage_aftermath_body_depleted_bit = 0,
    _object_damage_aftermath_shield_depleted_bit,
    _object_damage_aftermath_area_of_effect_bit,
    _object_damage_aftermath_any_damage_dealt_bit,
    _object_damage_aftermath_damaged_by_friendly_bit,
    _object_damage_aftermath_silent_bit,
    _object_damage_aftermath_killed_instantly_bit,
    _object_damage_aftermath_primary_recipient_bit,
    _object_damage_aftermath_outside_aoe_damage_range_bit,
    _object_damage_aftermath_object_destroyed_bit,
    _object_damage_aftermath_emp_bit,
    _object_damage_aftermath_no_statistics_bit,
    _object_damage_aftermath_feign_death_bit
};

// Damage aftermath result shared by creatures and units.
struct s_damage_aftermath_result_data
{
    unsigned char damage_reporting_info;
    char spare_before_flags[3];
    unsigned long flags;
    long damage_definition_index;
    union {
        s_damage_owner damage_owner;
        struct {
            long owner_player_index;
            long damage_owner_object_index;
            signed char owner_team;
            char spare_after_owner_team[3];
        };
    };
    real_vector3d direction;
    real_point3d epicenter;
    float scale;
    float shake_scale;
    long body_part;
    unsigned short node_index;
    char spare_before_body_damage[2];
    float body_damage;
    float shield_damage;
    float area_of_effect_distance;
    long ping_type;
    long special_death_type;
};

#endif // OBJECTS_DAMAGE_AFTERMATH_TYPES_H
