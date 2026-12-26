#ifndef OBJECTS_DAMAGE_DATA_H
#define OBJECTS_DAMAGE_DATA_H

#include "objects/damage_owner.h"
#include "objects/object_types.h"
#include "objects/object_reference_types.h"
#include "math/real_math_types.h"
#include "game/materials.h"
#include <stddef.h>

class c_aoe_damage_batchifier;
struct s_projectile_material_response_definition;

// bits of s_damage_data::flags
enum
{
    _damage_area_of_effect_bit = 0,
    _damage_create_localized_effect_bit,
    _damage_kill_instantly_bit,
    _damage_from_weapon_bit,
    _damage_silent_bit,
    _damage_bypasses_shields_bit,
    _damage_damaged_one_object_bit,
    _damage_no_statistics_bit,
    _damage_collision_bit,
    _damage_transferred_bit,
    _damage_last_driver_just_died_bit,
    _damage_bypass_cheats_bit,
    _damage_attached_damage_bit,
    _damage_outside_aoe_damage_range_bit,
    _damage_suppress_transfer_damage_bit,
    _damage_suppress_death_bit,
    _damage_area_effect_damage_targets_bit,
    _damage_is_player_melee_damage_bit
};

// Damage event data shared by damage, action and weapon code.
struct s_damage_data
{
    s_damage_data() {}

    long definition_index;
    unsigned long flags;
    s_damage_owner damage_owner;
    long collision_damage_object_index;
    long damage_creating_object_index;
    unsigned long melee_damage_unique_identifier;
    s_location location;
    real_point3d origin;
    real_point3d epicenter;
    real_vector3d direction;
    real_vector3d aoe_force_direction;
    union {
        float scales[3];
        struct { float scale; float shake_scale; float multiplier; };
    };
    float area_of_effect_distance;
    float area_of_effect_intensity;
    unsigned char area_of_effect_spike;
    unsigned char area_of_effect_emp;
    real_vector3d area_of_effect_forward;
    long area_of_effect_spike_object;
    float material_effect_scale;
    c_global_material_type global_material_type;
    short shot_id;
    const s_projectile_material_response_definition *material_response;
    unsigned char damage_reporting_info;
    c_aoe_damage_batchifier *optional_batchifier;
    long secret_melee_material_index;
};

typedef char damage_data_size[(sizeof(void *) != 4 || sizeof(s_damage_data) == 0x94) ? 1 : -1];
typedef char damage_data_material_offset[(offsetof(s_damage_data, global_material_type) == 0x80) ? 1 : -1];
typedef char damage_data_scale_offset[(offsetof(s_damage_data, scale) == 0x54) ? 1 : -1];
typedef char damage_data_shot_id_offset[(offsetof(s_damage_data, shot_id) == 0x82) ? 1 : -1];
typedef char damage_data_region_offset[(sizeof(void *) != 4 || offsetof(s_damage_data, secret_melee_material_index) == 0x90) ? 1 : -1];

#endif // OBJECTS_DAMAGE_DATA_H
