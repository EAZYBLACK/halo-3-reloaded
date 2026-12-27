#ifndef ITEMS_PROJECTILE_MATERIAL_RESPONSE_DEFINITIONS_H
#define ITEMS_PROJECTILE_MATERIAL_RESPONSE_DEFINITIONS_H

#include "tag_files/tag_types.h"
#include "game/materials.h"
#include "game/material_constants.h"

// bits of s_projectile_material_response_definition::possible_response_flags
enum e_projectile_possible_response_flags
{
    _projectile_possible_response_only_against_non_giant_units_bit = 0,
    _projectile_possible_response_never_against_non_giant_units_bit,
    _projectile_possible_response_never_against_wuss_players_bit
};

// values of s_projectile_material_response_definition::scale_effects_by
enum e_projectile_material_response_scale_modes
{
    _projectile_material_response_scale_effects_by_damage = 0,
    _projectile_material_response_scale_effects_by_angle,
    k_projectile_material_response_scale_modes_count
};

struct s_projectile_material_response_definition {
    __forceinline s_projectile_material_response_definition() : material_type(k_global_material_type_default) {}
    unsigned short flags;
    short default_response;
    char material_name[4];
    c_global_material_type material_type;
    char spare_before_potential_response[2];
    short possible_response;
    unsigned short possible_response_flags;
    float possible_response_chance_fraction;
    real_bounds possible_response_angle;
    real_bounds possible_response_velocity;
    short scale_effects_by;
    float angle_noise;
    float velocity_noise;
    float penetration_initial_friction;
    float penetration_maximum_distance;
    float reflection_parallel_friction;
    float reflection_perpendicular_friction;
};

typedef char projectile_material_response_size[(sizeof(s_projectile_material_response_definition) == 0x40) ? 1 : -1];

#endif
