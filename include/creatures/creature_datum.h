#ifndef CREATURES_CREATURE_DATUM_H
#define CREATURES_CREATURE_DATUM_H

#include <stddef.h>

#include "objects/object_datum.h"
#include "cseries/cseries_wrapped.h"
#include "physics/character_physics_component.h"

// bits of s_creature_control_data::control_flags
enum
{
    _creature_control_action_initiate_bit = 0,
    _creature_control_action_initiate_looping_bit,
    _creature_control_action_override_bit,
    _creature_control_impact_bipeds_bit,
    _creature_control_action_jump_bit,
    _creature_control_shooting_bit
};

// values of s_creature_control_data::turning_speed
enum
{
    _creature_turning_speed_alert = 0,
    _creature_turning_speed_casual,
    k_creature_turning_speeds_count
};

// March creature_control_verify: control_flags, turning_speed, throttle, forward and up.
struct s_creature_control_data {
    long animation_mode;
    long animation_state;
    unsigned short control_flags;
    signed char turning_speed;
    char pad0b;
    real_vector3d throttle;
    real_vector3d forward;
    real_vector3d up;
};

enum e_creature_flags
{
    _creature_actively_controlled_bit = 0,  // creature_set_actively_controlled
    _creature_action_playing_bit,
    _creature_action_looping_bit,
    _creature_ignore_translation_bit,
    _creature_moving_bit,
    _creature_airborne_bit,  // creature ground motor program: not on the ground
    _creature_effected_by_phantom_this_tick_bit,
    _creature_no_contact_with_ground_bit,
    _creature_slipping_bit,
    _creature_from_spawner_bit,
    _creature_contact_with_ground_bit
};

// values of _creature_datum::ai_state_type, object_placement_data::ai_state_type
enum
{
    _ai_creature_state_swarm = 0,
    _ai_creature_state_flock,
    k_ai_creature_state_type_count
};

struct _creature_datum {
    object_header_block_reference motor_tasks;                   // (March mover_new: c_motor_task array)
    object_header_block_reference motor_state;                 // (creature_new: c_motor_program_state)
    object_header_block_reference action;                        // (March mover_new)
    union {
        unsigned short flags;
        c_flags_no_init<e_creature_flags, unsigned short, 10> m_flags;
    };
    short team_index;
    long ai_state_type;                                         // (0 swarm, 1 flock)
    object_header_block_reference ai_state_storage;
    s_creature_control_data control_data;
    real_vector3d turning_velocity;                         // creature_update_turning: angular velocity of the facing
    float bank;
    c_character_physics_component physics;
    char damage_timers_padding[0x238 - 0x234]; // filler between physics and the damage timer cluster; no creature reader uses these bytes
    signed char attached_damage_timer;
    signed char attached_cooldown_timer;
    short destroy_after_death_timer;
    short lifetime_ticks;                                    // (swarm_spawner_set_creature_lifetime)
};

// Creatures have the object prefix, but no _unit_datum.
struct creature_datum {
    object_datum object;
    _creature_datum creature;
};

typedef char creature_datum_control_size[(sizeof(s_creature_control_data) == 0x30) ? 1 : -1];
typedef char creature_datum_size[(sizeof(creature_datum) == 0x240) ? 1 : -1];
typedef char creature_datum_offset_creature[(offsetof(creature_datum, creature) == 0x160) ? 1 : -1];
typedef char creature_datum_offset_flags[(offsetof(creature_datum, creature.flags) == 0x16c) ? 1 : -1];
typedef char creature_datum_offset_control_data[(offsetof(creature_datum, creature.control_data) == 0x178) ? 1 : -1];
typedef char creature_datum_offset_physics[(offsetof(creature_datum, creature.physics) == 0x1b8) ? 1 : -1];
typedef char creature_datum_offset_lifetime[(offsetof(creature_datum, creature.lifetime_ticks) == 0x23c) ? 1 : -1];
typedef char creature_datum_offset_attached_damage_delay[(offsetof(creature_datum, creature.attached_damage_timer) == 0x238) ? 1 : -1];
typedef char creature_datum_offset_death_delay[(offsetof(creature_datum, creature.destroy_after_death_timer) == 0x23a) ? 1 : -1];

typedef char creature_datum_creature_attached_cooldown_timer_offset[(offsetof(creature_datum, creature.attached_cooldown_timer) == 0x239) ? 1 : -1];

#endif // CREATURES_CREATURE_DATUM_H
