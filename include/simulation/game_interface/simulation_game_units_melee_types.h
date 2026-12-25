#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_UNITS_MELEE_TYPES_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_UNITS_MELEE_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "objects/damage_owner.h"
#include "units/unit_player_melee.h"

struct s_simulation_unit_melee_damage_event_data
{
    real_point3d impact_point;
    real_vector3d impact_normal;
    long damage_definition_index;
    long clang_damage_definition_index;
    short breakable_surface_set_index;
    short breakable_surface_index;
    long instanced_geometry_instance_index;
    long surface_index;
    long global_material_index;
    long object_material_index;
    float scale;
    unsigned char damage_reporting_info;
};

typedef char simulation_unit_melee_event_size[(sizeof(s_simulation_unit_melee_damage_event_data) == 0x3c) ? 1 : -1];

struct s_simulation_unit_melee_clang_event_data
{
    long clang_effect_index;
    real_point3d position;
    real_vector3d forward;
};

typedef char simulation_unit_melee_clang_event_size[(sizeof(s_simulation_unit_melee_clang_event_data) == 0x1c) ? 1 : -1];


// Melee simulation users share this fixed-size target.

extern "C" void unit_determine_melee_contest(long unit_index, long damage_definition_index, long clang_damage_definition_index, const s_damage_owner *damage_owner,
    const s_unit_player_melee_damage_target *damage_target, bool *out_contest, bool *out_clang_contest);
extern "C" void unit_resolve_melee_attack(long unit_index, long damage_definition_index, long clang_damage_definition_index,
    const s_damage_owner *damage_owner, const s_unit_player_melee_damage_target *input_damage_target, bool melee_contest, bool clang_contest);

#endif
