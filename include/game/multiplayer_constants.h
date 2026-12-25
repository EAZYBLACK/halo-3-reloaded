#ifndef GAME_MULTIPLAYER_CONSTANTS_H
#define GAME_MULTIPLAYER_CONSTANTS_H

#include <stddef.h>
#include "tag_files/tag_types.h"

struct s_player_spawn_influence
{
    float full_weight_radius, falloff_radius, upper_height, lower_height, weight;
};

struct s_netgame_goal_spawn_influence
{
    float full_weight_radius, falloff_radius, upper_height, lower_height, weight;
};


struct s_weapon_spawn_influence
{
    s_tag_reference weapon_tag;
    float full_weight_range, falloff_range, falloff_cone_radius, weight;
};
struct s_vehicle_spawn_influence
{
    s_tag_reference vehicle_tag;
    float pill_radius;
    float lead_time_seconds;
    float minimum_velocity;
    float weight;
};
struct s_equipment_spawn_influence
{
    s_tag_reference equipment_tag;
    float weight;
};
struct s_projectile_spawn_influence
{
    s_tag_reference projectile_tag;
    float lead_time_seconds;
    float collision_cylinder_radius;
    float weight;
};
struct s_multiplayer_constants
{
    s_player_spawn_influence ally_bias_influence;
    s_player_spawn_influence enemy_bias_influence;
    s_player_spawn_influence vehicle_spawn_influencers;
    s_player_spawn_influence projectile_spawn_influencers;
    s_player_spawn_influence dead_teammate_influence;
    float dead_teammate_influence_duration;
    c_typed_tag_block<s_weapon_spawn_influence> weapon_selections;
    c_typed_tag_block<s_vehicle_spawn_influence> vehicle_selections;
    c_typed_tag_block<s_projectile_spawn_influence> projectile_selections;
    c_typed_tag_block<s_equipment_spawn_influence> equipment_spawn_influencers;
    s_netgame_goal_spawn_influence netgame_goal_influences[8];
    float spawn_random_max;
    float teleporter_recharge_time;
    float grenade_danger_weight;
    float grenade_danger_inner_radius;
    float grenade_danger_outer_radius;
    float grenade_danger_lead_time;
    float moving_vehicle_danger_minimum_speed;
    float moving_vehicle_danger_weight;
    float moving_vehicle_danger_radius;
    float moving_vehicle_danger_lead_time;
    float vehicle_nearby_player_distance;
    s_tag_reference hill_bitmap;
    float flag_reset_stop_distance;
    float flag_contest_inner_radius;
    float flag_contest_outer_radius;
    float territories_waypoint_offset;
    s_tag_reference bomb_explode_effect;
    s_tag_reference bomb_secondary_explode_effect;
    s_tag_reference bomb_explode_damage_effect;
    s_tag_reference bomb_defuse_effect;
    s_tag_reference sandbox_effect;
};

typedef char multiplayer_constants_teleporter_recharge_offset[(offsetof(s_multiplayer_constants, teleporter_recharge_time) == 0x13c) ? 1 : -1];

typedef char multiplayer_constants_bomb_effect_offset[(offsetof(s_multiplayer_constants, bomb_explode_effect) == 0x184) ? 1 : -1];
typedef char multiplayer_constants_bomb_reset_offset[(offsetof(s_multiplayer_constants, bomb_defuse_effect) == 0x1b4) ? 1 : -1];

typedef char multiplayer_constants_sandbox_effect_index_offset[(offsetof(s_multiplayer_constants, sandbox_effect)
    + offsetof(s_tag_reference, index) == 0x1d0) ? 1 : -1];

#endif
