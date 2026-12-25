#ifndef EFFECTS_MATERIAL_EFFECT_ENUMS_H
#define EFFECTS_MATERIAL_EFFECT_ENUMS_H

enum e_effect_type
{
    _material_effect_biped_walk = 0,
    _material_effect_biped_run = 1,
    _material_effect_biped_sliding = 2,
    _material_effect_biped_shuffle = 3,
    _material_effect_biped_jump = 4,
    _material_effect_biped_jump_land = 5,
    _material_effect_biped_sprint = 6,
    _material_effect_biped_bodyfall = 7,
    _material_effect_biped_jump_land_hard = 8,
    _material_effect_biped_unused_2 = 9,
    _material_effect_collision_small = 10,
    _material_effect_collision_medium = 11,
    _material_effect_collision_large = 12,
    _material_effect_grinding = 13,
    _material_effect_rolling,
    _material_effect_impact,
    _material_effect_fizzle,
    _material_effect_overpenetrate,
    _material_effect_attach,
    _material_effect_bounce,
    _material_effect_ricochet,
    _material_effect_collision_damage,
    _material_effect_melee_impact,

    k_material_effect_type_count
};

// Small/medium/large sound references in s_global_material_definition.
enum e_sweetener_size
{
    _no_sweetener = -1,
    _small_sweetener = 0,
    _medium_sweetener,
    _large_sweetener,

    k_sweetener_size_count
};

#endif // EFFECTS_MATERIAL_EFFECT_ENUMS_H
