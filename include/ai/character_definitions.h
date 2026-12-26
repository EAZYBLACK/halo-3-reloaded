#ifndef AI_CHARACTER_DEFINITIONS_H
#define AI_CHARACTER_DEFINITIONS_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "tag_files/tag_types.h"

enum
{
    _style_attitude_normal = 0,
    _style_attitude_timid,
    _style_attitude_aggressive,
    k_style_attitude_count
};

// Functions defined in tu/ailibxbox/character_definitions.cpp that other units call.

struct character_charge_properties;
// The character tag's combatform properties block element (8 bytes; character_definition_combatform_multi_properties_get).
// combatform_berserk_control_get_impulse goes berserk inside berserk_distance of its target, or by berserk_chance.
struct character_combatform_properties
{
    float berserk_distance;
    float berserk_chance;
};
typedef char character_combatform_properties_size[(sizeof(character_combatform_properties) == 8) ? 1 : -1];
struct character_cover_properties;
struct character_engage_properties;
struct character_evasion_properties;
struct character_firing_pattern_properties;
struct character_general_properties;
struct character_grenade_properties;
struct character_idle_properties;
struct character_morph_properties;
struct character_movement_properties;
struct character_presearch_properties;
struct character_ready_properties;
struct character_retreat_properties;
struct character_search_properties;
// The character tag's swarm properties block element (0x38 bytes; character_definition_swarm_multi_properties_get).
// The first field is read as a signed short (lhz/extsh) against swarm_datum::death_count in
// behavior_swarm_scatter_get_desire.
struct character_swarm_properties
{
    short scatter_num_killed;
    float scatter_radius;
    float scatter_time;
    float hound_min_distance;
    float hound_max_distance;
    float infect_time_min;
    float infect_time_max;
    float perlin_offset_scale;
    float perlin_offset_period_min;
    float perlin_offset_period_max;
    float perlin_idle_movement_threshold;
    float perlin_combat_movement_threshold;
    float stuck_time;
    float stuck_distance;
};
typedef char character_swarm_scatter_distance_offset[
    (offsetof(character_swarm_properties, scatter_radius) == 0x4) ? 1 : -1];
typedef char character_swarm_properties_size[(sizeof(character_swarm_properties) == 0x38) ? 1 : -1];

// bits of character_vehicle_properties::flags
enum
{
    _character_vehicle_exiting_units_assume_prevehicle_squad = 0,
    _character_vehicle_snap_facing_to_forward,
    _character_vehicle_throttle_to_target,
    _character_vehicle_fight_stationary,
    _character_vehicle_keep_moving
};

// Vehicle steering, throttle, charging and cover settings.
struct character_vehicle_properties
{
    union
    {
        s_tag_reference unit;
        struct
        {
            unsigned long unit_group_tag;
            TAG_POINTER(const char) unit_name;
            long unit_name_length;
            long key;
        };
    };
    s_tag_reference style;
    unsigned long flags;
    float ai_pathfinding_radius;
    float ai_destination_radius;
    float ai_decel_distance;
    float ai_turning_radius;
    float ai_inner_turning_radius;
    float ai_ideal_turning_radius;
    float ai_steering_max_angle;
    float ai_max_steering_trigger_angle;
    float ai_max_angle_delta;
    float ai_oversteer_scale;
    real_bounds ai_oversteer_angle;
    float ai_sideslip_distance;
    float ai_avoidance_distance;
    float min_urgency;
    float ai_behind_angle;
    float ai_skid_scale;
    float ai_max_throttle;
    float ai_min_throttle_scale_goal;
    float ai_min_throttle_scale_turn;
    float ai_min_throttle_scale_direction;
    float ai_acceleration_scale;
    float throttle_blending;
    float theoretical_max_speed;
    float throttle_error_scale;
    float ai_aim_deviation_yaw;
    float ai_charge_tight_angle_distance;
    float ai_charge_tight_angle;
    float ai_charge_repeat_time;
    float ai_charge_look_ahead_time;
    float charge_distance;
    float charge_abort_distance;
    float ram_timeout;
    float ram_paralysis_time;
    float ai_cover_damage_threshold;
    float ai_cover_min_distance;
    float ai_cover_time;
    float ai_cover_min_boost_distance;
    float turtling_recent_damage_threshold;
    float turtling_min_time;
    float turtling_timeout;
    unsigned short object_ignore_size;
    unsigned short : 16; // Padding in the vehicle properties tag block.
    short max_vehicle_charge;
    short min_vehicle_charge;
};

typedef char character_vehicle_unit_offset[(offsetof(character_vehicle_properties, unit) == 0) ? 1 : -1];
typedef char character_vehicle_banshee_steering_offset[
    (offsetof(character_vehicle_properties, ai_steering_max_angle) == 0x3c) ? 1 : -1];
typedef char character_vehicle_oversteering_offset[
    (offsetof(character_vehicle_properties, ai_oversteer_angle) == 0x4c) ? 1 : -1];
typedef char character_vehicle_charge_angle_offset[
    (offsetof(character_vehicle_properties, ai_charge_tight_angle) == 0x90) ? 1 : -1];
typedef char character_vehicle_charge_limit_offset[
    (offsetof(character_vehicle_properties, max_vehicle_charge) == 0xcc) ? 1 : -1];
typedef char character_vehicle_charge_minimum_offset[
    (offsetof(character_vehicle_properties, min_vehicle_charge) == 0xce) ? 1 : -1];

typedef char character_vehicle_obstacle_ignore_offset[(offsetof(character_vehicle_properties, object_ignore_size) == 0xc8) ? 1 : -1];
typedef char character_vehicle_properties_size[(sizeof(character_vehicle_properties) == 0xd0) ? 1 : -1];
typedef char character_vehicle_key_offset[(offsetof(character_vehicle_properties, key) == 0xc) ? 1 : -1];
typedef char character_vehicle_flags_offset[(offsetof(character_vehicle_properties, flags) == 0x20) ? 1 : -1];
typedef char character_vehicle_ai_pathfinding_radius_offset[(offsetof(character_vehicle_properties, ai_pathfinding_radius) == 0x24) ? 1 : -1];
typedef char character_vehicle_ai_destination_radius_offset[(offsetof(character_vehicle_properties, ai_destination_radius) == 0x28) ? 1 : -1];
typedef char character_vehicle_ai_decel_distance_offset[(offsetof(character_vehicle_properties, ai_decel_distance) == 0x2c) ? 1 : -1];
typedef char character_vehicle_ai_sideslip_distance_offset[(offsetof(character_vehicle_properties, ai_sideslip_distance) == 0x54) ? 1 : -1];
typedef char character_vehicle_ai_max_throttle_offset[(offsetof(character_vehicle_properties, ai_max_throttle) == 0x68) ? 1 : -1];
typedef char character_vehicle_aiming_deviation_offset[(offsetof(character_vehicle_properties, ai_aim_deviation_yaw) == 0x88) ? 1 : -1];
typedef char character_vehicle_max_vehicle_charge_offset[(offsetof(character_vehicle_properties, max_vehicle_charge) == 0xcc) ? 1 : -1];
struct character_vitality_properties;
struct character_weapon_properties;

// The character tag's guardian properties block element (0x18 bytes; character_definition + 0x150). Read by
// actor_type_guardian.cpp: the surge behaviour submits surge_time as its action duration, the surge timer test
// waits surge_delay_time, the proximity impulse fires inside proximity_surge_distance, and the surge firing
// position search keeps current_pos_dist from the actor and target_pos_dist from its target.
struct character_guardian_properties
{
    float surge_time;
    float surge_delay_time;
    float proximity_surge_distance;
    float phase_time;
    float current_pos_dist;
    float target_pos_dist;
};
typedef char character_guardian_properties_size[(sizeof(character_guardian_properties) == 0x18) ? 1 : -1];

// values of character_equipment_usage::use_when
enum
{
    _character_equipment_usage_when_combat = 0,
    _character_equipment_usage_when_cover,
    _character_equipment_usage_when_shield,
    _character_equipment_usage_when_health,
    _character_equipment_usage_when_uncover,
    _character_equipment_usage_when_berserk,
    _character_equipment_usage_when_investigate,
    _character_equipment_usage_when_anti_vehicle,
    k_character_equipment_usage_when_count
};

// Equipment selection weights and usage conditions.
struct character_equipment_usage
{
    short use_when;
    short use_how;
    float normal_skip_fraction;
    float legendary_skip_fraction;
};

struct character_equipment_definition
{
    s_tag_reference equipment_reference;
    unsigned long flags;
    float drop_chance;
    long equipment_use_count;
    TAG_POINTER(character_equipment_usage) equipment_use;
    long equipment_use_definition;
};

typedef char character_equipment_flags_offset[(offsetof(character_equipment_definition, flags) == 0x10) ? 1 : -1];

typedef char character_equipment_condition_size[(sizeof(character_equipment_usage) == 0xc) ? 1 : -1];
typedef char character_equipment_use_how_offset[(offsetof(character_equipment_usage, use_how) == 2) ? 1 : -1];
typedef char character_equipment_properties_size[(sizeof(character_equipment_definition) == 0x24) ? 1 : -1];
typedef char character_equipment_conditions_offset[(offsetof(character_equipment_definition, equipment_use_count) == 0x18) ? 1 : -1];

// The character tag ('char'). Every unit that reads it walks the parent chain the same way: take the first
// non-empty properties block of the character or of its parent_reference, so parent_reference.index is the
// tag index of the parent (-1 for none). The block offsets are attested by the units that read them
// (character_definitions.cpp, cl_engine.cpp, squads.cpp, actor_type_scarab.cpp, actor_type_guardian.cpp,
// actor_moving.cpp); the tag continues past morph with blocks no unit reads.
struct character_definition
{
    unsigned long flags;
    s_tag_reference parent_reference;
    s_tag_reference unit_reference;
    s_tag_reference creature_reference;
    s_tag_reference style_reference;
    s_tag_reference major_character_reference;
    s_tag_block variants;
    s_tag_block voice;
    s_tag_block general;
    s_tag_block vitality;
    s_tag_block placement;
    s_tag_block perception;
    s_tag_block look;
    s_tag_block movement;
    s_tag_block flocking;
    s_tag_block swarm;
    s_tag_block ready;
    s_tag_block engage;
    s_tag_block charge;
    s_tag_block evasion;
    s_tag_block cover;
    s_tag_block retreat;
    s_tag_block search;
    s_tag_block presearch;
    s_tag_block idle;
    s_tag_block vocalization;
    s_tag_block boarding;
    s_tag_block guardian;
    s_tag_block combatform;
    s_tag_block scarab;
    s_tag_block weapon;
    s_tag_block firing_pattern;
    s_tag_block grenades;
    s_tag_block vehicles;
    s_tag_block morph;
    s_tag_block equipment;             // actor_place: first nonempty block in the parent chain
    s_tag_block campaign_metagame_bucket_block;
    s_tag_block activities_objects;                         // behavior_posture_find: count +0x1c8, address +0x1cc
};
typedef char character_definition_metagame_offset[(offsetof(character_definition, campaign_metagame_bucket_block) == 0x1bc) ? 1 : -1];
typedef char character_definition_activities_objects_offset[(offsetof(character_definition, activities_objects) == 0x1c8) ? 1 : -1];
typedef char character_definition_equipment_offset[(offsetof(character_definition, equipment) == 0x1b0) ? 1 : -1];
typedef char character_definition_parent_offset[(offsetof(character_definition, parent_reference.index) == 0x10) ? 1 : -1];
typedef char character_definition_voice_offset[(offsetof(character_definition, voice) == 0x60) ? 1 : -1];
typedef char character_definition_placement_offset[(offsetof(character_definition, placement) == 0x84) ? 1 : -1];
typedef char character_definition_movement_offset[(offsetof(character_definition, movement) == 0xa8) ? 1 : -1];
typedef char character_definition_cover_offset[(offsetof(character_definition, cover) == 0xfc) ? 1 : -1];
typedef char character_definition_guardian_offset[(offsetof(character_definition, guardian) == 0x150) ? 1 : -1];
typedef char character_definition_scarab_offset[(offsetof(character_definition, scarab) == 0x168) ? 1 : -1];
typedef char character_definition_morph_offset[(offsetof(character_definition, morph) == 0x1a4) ? 1 : -1];

character_general_properties *character_definition_general_properties_get(long character_definition_index);
character_movement_properties *character_definition_movement_properties_get(long character_definition_index);
character_charge_properties *character_definition_charge_multi_properties_get(long actor_index);
character_vehicle_properties *character_vehicle_properties_get(long actor_index, long unit_definition_index);
character_idle_properties *character_definition_idle_multi_properties_get(long actor_index);
character_grenade_properties *actor_grenade_properties_get(long actor_index);
character_grenade_properties *character_grenade_properties_get(long character_definition_index, short identifier);
character_engage_properties *character_definition_engage_multi_properties_get(long actor_index);
character_weapon_properties *character_weapon_properties_get(long actor_index, long weapon_definition_index);
character_firing_pattern_properties *actor_firing_pattern_properties_get(long actor_index);
character_evasion_properties *character_definition_evasion_multi_properties_get(long actor_index);
character_cover_properties *character_definition_cover_multi_properties_get(long actor_index);
character_retreat_properties *character_definition_retreat_multi_properties_get(long actor_index);
character_presearch_properties *character_definition_presearch_multi_properties_get(long actor_index);
character_search_properties *character_definition_search_multi_properties_get(long actor_index);
character_vitality_properties *character_definition_vitality_properties_get(long character_definition_index);
character_morph_properties *character_definition_morph_properties_get(long character_definition_index);
character_swarm_properties *character_definition_swarm_multi_properties_get(long actor_index);
character_ready_properties *character_definition_ready_multi_properties_get(long actor_index);
character_combatform_properties *character_definition_combatform_multi_properties_get(long actor_index);
character_weapon_properties *actor_weapon_properties_get(long actor_index);

struct character_charge_difficulty_limits;

extern "C" character_charge_difficulty_limits *actor_charge_difficulty_limits_get(long actor_index);

typedef char character_vehicle_style_offset[(offsetof(character_vehicle_properties, style) == 0x10) ? 1 : -1];

typedef char character_vehicle_approach_offset[(offsetof(character_vehicle_properties, ai_charge_look_ahead_time) == 0x98) ? 1 : -1];

#endif // AI_CHARACTER_DEFINITIONS_H
