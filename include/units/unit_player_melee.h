#ifndef UNITS_UNIT_PLAYER_MELEE_H
#define UNITS_UNIT_PLAYER_MELEE_H

#include "math/real_math_types.h"
#include "game/materials.h"

struct s_unit_player_melee_damage_target {
    real_point3d impact_point;
    real_vector3d impact_normal;
    long structure_bsp_index;
    long object_index;
    short breakable_surface_set_index;
    short breakable_surface_index;
    long instanced_geometry_instance_index;
    long surface_index;
    long object_material_index;
    c_global_material_type global_material_type;
    float scale;
    unsigned char damage_reporting_info;
    bool disable_death;
};

extern "C" void simulation_request_unit_melee_damage(
    long unit_index, long damage_definition_index, long clang_damage_definition_index,
    const s_unit_player_melee_damage_target *damage_target, bool insert_in_simulation_queue);

#endif // UNITS_UNIT_PLAYER_MELEE_H
