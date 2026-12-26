#ifndef CREATURES_CREATURE_DEFINITIONS_H
#define CREATURES_CREATURE_DEFINITIONS_H

#include "tag_files/tag_types.h"
#include "objects/object_definitions.h"
#include "physics/character_physics_definition_types.h"

// bits of _creature_definition::flags
enum e_creature_definition_flags
{
    _creature_definition_unused1_bit = 0,
    _creature_definition_headcrab_bit,
    _creature_definition_immune_to_falling_damage_bit,
    _creature_definition_rotate_while_airborne_bit,
    _creature_definition_zapped_by_shields_bit,
    _creature_definition_attach_upon_impact_bit,
    _creature_definition_does_not_show_in_motion_sensor_bit
};

// The creature tag ('crea'). Only the fields after the shared object definition that cleaned units read are named.
// The character physics definition at 0x110 is what motor_system_creature passes to character_physics_*_initialize.
struct _creature_definition : _object_definition
{
    unsigned long flags;                            // damage.cpp tests bit 1 in area_effect_infection_form_damage
    short default_team;                             // creatures.cpp creatures_creature_definition
    short blip_type;
    float turning_velocity_maximum;                 // creature_ground_motor_program.cpp creature_update_turning
    float turning_acceleration_maximum;
    float casual_turning_modifier;                  // scales both while the control asks for casual turning
    float autoaim_width;
    s_character_physics_definition physics;
    s_tag_reference impact_damage;
    s_tag_reference impact_shield_damage;
    s_tag_block campaign_metagame_bucket_block;
    float destroy_after_death_timer_min;
    float destroy_after_death_timer_max;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char creature_definition_metagame_offset[(offsetof(_creature_definition, campaign_metagame_bucket_block) == 0x1e4) ? 1 : -1];
typedef char creature_definition_blip_size_offset[(offsetof(_creature_definition, blip_type) == 0xfe) ? 1 : -1];
typedef char creature_definition_offset_flags[(offsetof(_creature_definition, flags) == 0xf8) ? 1 : -1];
typedef char creature_definition_offset_default_team[(offsetof(_creature_definition, default_team) == 0xfc) ? 1 : -1];
typedef char creature_definition_offset_turning_velocity_maximum[(offsetof(_creature_definition, turning_velocity_maximum) == 0x100) ? 1 : -1];
typedef char creature_definition_offset_physics[(offsetof(_creature_definition, physics) == 0x110) ? 1 : -1];
typedef char creature_definition_offset_impact_damage[(offsetof(_creature_definition, impact_damage) == 0x1c4) ? 1 : -1];
typedef char creature_definition_offset_impact_shield_damage[(offsetof(_creature_definition, impact_shield_damage) == 0x1d4) ? 1 : -1];
typedef char creature_definition_offset_destroy_after_death_time[(offsetof(_creature_definition, destroy_after_death_timer_min) == 0x1f0) ? 1 : -1];
#endif

#endif // CREATURES_CREATURE_DEFINITIONS_H
