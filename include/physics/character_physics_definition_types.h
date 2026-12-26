#ifndef PHYSICS_CHARACTER_PHYSICS_DEFINITION_TYPES_H
#define PHYSICS_CHARACTER_PHYSICS_DEFINITION_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"

struct s_character_physics_ground_definition
{
    float maximum_slope_angle;
    float downhill_falloff_angle;
    float downhill_cutoff_angle;
    float uphill_falloff_angle;
    float uphill_cutoff_angle;
    float downhill_velocity_scale;
    float uphill_velocity_scale;
    float runtime_minimum_normal_k;
    float runtime_downhill_k0;
    float runtime_downhill_k1;
    float runtime_uphill_k0;
    float runtime_uphill_k1;
    float climb_inflection_angle;
    float airborne_reaction_time_scale;
    float ground_adhesion_velocity_scale;
    float gravity_scale;
};

// Flying parameters: bank angle and timing, pitch ratio, and angular limits.
struct s_character_physics_flying_definition
{
    float flying_bank_amount;
    float flying_bank_apply_time;
    float flying_bank_decay_time;
    float flying_pitch_amount;
    float flying_velocity;
    float flying_sidestep_velocity;
    float flying_acceleration;
    float flying_deceleration;
    float flying_angular_velocity;
    float flying_angular_acceleration;
    float flying_crouch_velocity_modifier;
    long flying_flags;
};

struct s_character_physics_definition
{
    enum e_flag
    {
        _centered_at_origin_bit = 0,
        _shape_spherical_bit,
        _use_player_physics_bit,
        _climb_any_surface_bit,
        _flying_bit,
        _not_physical_bit,
        _always_dead_character_collision_group_bit,
        _suppress_ground_planes_on_bipeds_bit,
        k_flag_count
    };
    enum e_shape_type { _shape_type_standing, _shape_type_crouching };

    unsigned long flags;
    float collision_height_standing;
    float collision_height_crouching;
    float collision_radius;
    float collision_mass;
    long collision_global_material_name;
    long dead_collision_global_material_name;
    short collision_global_material_type;
    short dead_collision_global_material_type;
    s_tag_block dead_spheres;
    s_tag_block pills;
    s_tag_block spheres;
    s_character_physics_ground_definition ground;
    s_character_physics_flying_definition flying;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char character_physics_ground_definition_size[(sizeof(s_character_physics_ground_definition) == 0x40) ? 1 : -1];
typedef char character_physics_flying_definition_size[(sizeof(s_character_physics_flying_definition) == 0x30) ? 1 : -1];
typedef char character_physics_definition_size[(sizeof(s_character_physics_definition) == 0xb4) ? 1 : -1];
typedef char character_physics_collision_radius_offset[(offsetof(s_character_physics_definition, collision_radius) == 0xc) ? 1 : -1];
typedef char character_physics_ground_offset[(offsetof(s_character_physics_definition, ground) == 0x44) ? 1 : -1];
typedef char character_physics_downhill_scale_offset[(offsetof(s_character_physics_definition, ground.downhill_velocity_scale) == 0x58) ? 1 : -1];
typedef char character_physics_minimum_normal_offset[(offsetof(s_character_physics_definition, ground.runtime_minimum_normal_k) == 0x60) ? 1 : -1];
typedef char character_physics_climb_inflection_offset[(offsetof(s_character_physics_definition, ground.climb_inflection_angle) == 0x74) ? 1 : -1];
typedef char character_physics_flying_offset[(offsetof(s_character_physics_definition, flying) == 0x84) ? 1 : -1];
#endif

#endif // PHYSICS_CHARACTER_PHYSICS_DEFINITION_TYPES_H
