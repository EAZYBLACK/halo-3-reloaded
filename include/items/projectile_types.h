#ifndef ITEMS_PROJECTILE_TYPES_H
#define ITEMS_PROJECTILE_TYPES_H

#include <stddef.h>
#include "objects/object_datum.h"

#include "game/materials.h"
#include "items/projectile_flags.h"
#include "simulation/game_interface/simulation_game_projectiles.h"

// values of _projectile_datum::action
enum e_projectile_actions
{
    _projectile_action_none = 0,
    _projectile_action_detonate,
    _projectile_action_disappear,
    _projectile_action_attempt_supercombine,
    k_projectile_actions_count
};

// Projectile-specific state stored with its object datum.
struct _projectile_datum {
c_flags_no_init<e_projectile_flags, unsigned long, 21> flags;
    signed char action;
    unsigned char consecutive_collision_counter;
    c_global_material_type hit_global_material;
    real_vector3d hit_normal;
    long ignore_object_index;
    long secondary_ignore_object_index;
    union {
        s_projectile_targeting_data targeting_data;
        struct {
            long object_index;
            short model_target_index;
        };
    };
    long weapon_index;
    long simulation_collision_object_index;
    long simulation_collision_object_node_index;
    real_point3d simulation_collision_object_position;
    float detonation_timer;
    float detonation_timer_delta;
    float super_detonation_check_timer;
    float super_detonation_check_timer_delta;
    float arming_time;
    float arming_time_delta;
    float odometer;
    float bounce_odometer;
    float velocity_scale;
    float maximum_damage_distance;
    real_vector3d rotation_axis;
    float rotation_sine;
    float rotation_cosine;
    float damage_scale;
    float guided_angular_velocity;
    float last_thrust_speed;
    float thrust_odometer;
    real_point3d start_point;
    short shot_id;
    short time_of_flight_ticks;
};

struct projectile_datum {
    object_datum object;
    _projectile_datum projectile;
};

typedef char projectile_datum_size[(sizeof(projectile_datum) == 0x1f8) ? 1 : -1];
typedef char projectile_datum_flags_offset[(offsetof(projectile_datum, projectile.flags) == 0x160) ? 1 : -1];
typedef char projectile_datum_ignore_object_index_offset[(offsetof(projectile_datum, projectile.ignore_object_index) == 0x174) ? 1 : -1];
typedef char projectile_datum_targeting_data_offset[(offsetof(projectile_datum, projectile.targeting_data) == 0x17c) ? 1 : -1];
typedef char projectile_datum_weapon_index_offset[(offsetof(projectile_datum, projectile.weapon_index) == 0x184) ? 1 : -1];
typedef char projectile_datum_damage_scale_offset[(offsetof(projectile_datum, projectile.damage_scale) == 0x1d8) ? 1 : -1];
typedef char projectile_datum_shot_id_offset[(offsetof(projectile_datum, projectile.shot_id) == 0x1f4) ? 1 : -1];

#endif // ITEMS_PROJECTILE_TYPES_H
