#ifndef ITEMS_EQUIPMENT_DEFINITIONS_H
#define ITEMS_EQUIPMENT_DEFINITIONS_H

#include <stddef.h>
#include "game/materials.h"
#include "items/item_definitions.h"
#include "tag_files/tag_types.h"

struct s_equipment_type_super_shield
{
    float shield_recharge_delay_multiplier;
    float shield_recharge_rate_multiplier;
    float shield_ceiling_multiplier;
    s_tag_reference shield_effect;
    s_tag_reference overcharge_effect;
    s_tag_reference overcharge_damage_effect;
};

struct s_equipment_type_spawner
{
    s_tag_reference spawned_object_definition;
    s_tag_reference spawned_effect_definition;
    float spawn_radius_offset;
    float spawn_z_offset;
    float spawn_area_radius;
    float spawn_velocity;
    short spawn_type;
};

struct s_equipment_type_motion_tracker_noise
{
    float arm_time;
    float noise_radius;
    long noise_count;
    float flash_radius;
};

typedef char equipment_shield_ceiling_offset[(offsetof(s_equipment_type_super_shield, shield_ceiling_multiplier) == 8) ? 1 : -1];
typedef char equipment_spawner_object_index_offset[
    (offsetof(s_equipment_type_spawner, spawned_object_definition) + offsetof(s_tag_reference, index) == 0xc) ? 1 : -1];

enum e_equipment_type
{
    _equipment_type_none = -1,
    _equipment_type_super_shield,
    _equipment_type_multiplayer_powerup,
    _equipment_type_spawner,
    _equipment_type_proximity_mine,
    _equipment_type_motion_tracker_noise,
    _equipment_type_showme,
    _equipment_type_invisibility_mode,
    _equipment_type_invincibility,
    _equipment_type_treeoflife,
    k_equipment_type_count
};

struct s_equipment_type_invincibility
{
    long invincibility_material_name;
    c_global_material_type invincibility_material_type;

    float shield_recharge_time;
    s_tag_reference activation_effect;
    s_tag_reference ongoing_effect;
    s_tag_reference ending_effect;
};

struct s_equipment_type_proximity_mine
{
    s_tag_reference explosion_effect;
    s_tag_reference explosion_damage_effect;
    float arm_time;
    float self_destruct_time;
    float trigger_time;
    float minimum_velocity_to_trigger;
};

typedef char equipment_invincibility_material_offset[(offsetof(s_equipment_type_invincibility, invincibility_material_type) == 4) ? 1 : -1];
typedef char equipment_invincibility_shield_recharge_time_offset[(offsetof(s_equipment_type_invincibility, shield_recharge_time) == 8) ? 1 : -1];
typedef char equipment_invincibility_size[(sizeof(s_equipment_type_invincibility) == 0x3c) ? 1 : -1];

typedef char equipment_layout_activation_effect[(offsetof(s_equipment_type_invincibility, activation_effect) == 0xc) ? 1 : -1];
typedef char equipment_layout_ongoing_effect[(offsetof(s_equipment_type_invincibility, ongoing_effect) == 0x1c) ? 1 : -1];
typedef char equipment_layout_ending_effect[(offsetof(s_equipment_type_invincibility, ending_effect) == 0x2c) ? 1 : -1];
typedef char equipment_layout_mine_size[(sizeof(s_equipment_type_proximity_mine) == 0x30) ? 1 : -1];

// bits of equipment_definition::flags
enum
{
    _equipment_is_pathfinding_obstacle_bit = 0,
    _equipment_gravity_lift_collision_group_bit,
    _equipment_dangerous_to_ai_bit,
    _equipment_protects_parent_object_from_aoe_damage_bit
};

struct equipment_definition
{
    _item_definition item;
    float duration;
    float phantom_volume_activation_time;
    short charges;
    union { short flags; short ai_flags; }; // obstacle avoidance bit 0; combat throw targeting bit 2
    float ai_danger_radius;
    float ai_min_deployment_distance;
    float ai_awareness_time;
    s_tag_block equipment_types[k_equipment_type_count];
    unsigned long chud_reference_group_tag;
    TAG_POINTER(const char) chud_reference_name;
    long chud_reference_name_length;
    long chud_reference_index;
    s_tag_reference pickup_sound;
    unsigned long activate_sound_group_tag;
    TAG_POINTER(const char) activate_sound_name;
    long activate_sound_name_length;
    long activate_sound_index;
    unsigned long activate_effect_group_tag;
    TAG_POINTER(const char) activate_effect_name;
    long activate_effect_name_length;
    long activate_effect_index;
    unsigned long deactivate_sound_group_tag;
    TAG_POINTER(const char) deactivate_sound_name;
    long deactivate_sound_name_length;
    long deactivate_sound_index;
};

typedef char equipment_ai_awareness_time_offset[(offsetof(equipment_definition, ai_awareness_time) == 0x1c0) ? 1 : -1];
typedef char equipment_definition_flags_offset[(offsetof(equipment_definition, flags) == 0x1b6) ? 1 : -1];

typedef char equipment_definition_types_offset[(offsetof(equipment_definition, equipment_types) == 0x1c4) ? 1 : -1];
typedef char equipment_pickup_sound_offset[(offsetof(equipment_definition, pickup_sound.index) == 0x24c) ? 1 : -1];

typedef char equipment_definition_sound_offset[(offsetof(equipment_definition, activate_sound_index) == 0x25c) ? 1 : -1];
typedef char equipment_definition_size[(sizeof(equipment_definition) == 0x280) ? 1 : -1];
typedef char equipment_definition_hud_offset[(offsetof(equipment_definition, chud_reference_index) == 0x23c) ? 1 : -1];

e_equipment_type equipment_definition_get_type(long equipment_definition_index, long type_index);

typedef char equipment_ai_min_deployment_distance_offset[(offsetof(equipment_definition, ai_min_deployment_distance) == 0x1bc) ? 1 : -1];

#endif // ITEMS_EQUIPMENT_DEFINITIONS_H
