#ifndef GAME_MATERIALS_DEFINITIONS_H
#define GAME_MATERIALS_DEFINITIONS_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "game/materials.h"
#include "game/game_globals.h"

struct s_material_physics_drag_properties
{
    float drag_k, drag_q, drag_e;
    float unused;
    float densities[5];
    float tail;
};

typedef char water_physics_material_properties_size[(sizeof(s_material_physics_drag_properties) == 0x28) ? 1 : -1];

struct s_global_material_underwater_proxy
{
    long underwater_material_name;
    long proxy_material_name;
    c_global_material_type underwater_material_type;
    c_global_material_type proxy_material_type;
};

typedef char underwater_material_proxy_size[
    (sizeof(s_global_material_underwater_proxy) == 0x0c) ? 1 : -1];

// bits of s_global_material_definition::flags
enum e_global_material_bit
{
    _global_material_flammable_bit = 0,
    _global_material_biomass_bit,
    _global_material_radiance_transfer_interior_bit
};

// Material properties and sound references for the globals tag.
struct s_global_material_definition
{
    long material_name;
    long parent_name;
    c_global_material_type parent_type;
    unsigned short flags;
    long general_armor;
    long specific_armor;
    unsigned long physics_flags;
    float friction;
    float restitution;
    float density;
    c_typed_tag_block<s_material_physics_drag_properties> drag_block;
    s_tag_reference breakable_surface;
    union
    {
        s_tag_reference sounds[17];
        struct
        {
            s_tag_reference effect_sounds[3];
            s_tag_reference rolling_sound;
            s_tag_reference sound_sweetener_grinding;
            s_tag_reference sound_sweetener_melee[3];
            s_tag_reference sweetener_effect[3];
            s_tag_reference rolling_effect;
            s_tag_reference grinding_effect;
            s_tag_reference effect_sweetener_melee;
            s_tag_reference water_ripple[3];
        };
    };
    unsigned long sweetener_inheritance_flags;
    s_tag_reference material_effects;
    s_tag_block underwater_proxies_block;
};

typedef char global_material_definition_parent_material_name_offset[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, parent_name) == 0x04) ? 1 : -1];
typedef char global_material_definition_physics_flags_offset[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, physics_flags) == 0x14) ? 1 : -1];
typedef char global_material_definition_density_offset[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, density) == 0x20) ? 1 : -1];
typedef char global_material_definition_sound_sweetener_grinding_offset[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, sound_sweetener_grinding) == 0x80) ? 1 : -1];
typedef char global_material_definition_sound_sweetener_melee_offset[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, sound_sweetener_melee) == 0x90) ? 1 : -1];
typedef char global_material_definition_effect_sweetener_melee_offset[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, effect_sweetener_melee) == 0x110) ? 1 : -1];
typedef char global_material_definition_sweetener_inheritance_flags_offset[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, sweetener_inheritance_flags) == 0x150) ? 1 : -1];

typedef char global_material_definition_flags_offset[
    (offsetof(s_global_material_definition, flags) == 0xa) ? 1 : -1];

typedef char global_material_definition_id_offset[
    (offsetof(s_global_material_definition, material_name) == 0) ? 1 : -1];

typedef char global_material_definition_size[
    (sizeof(void *) != 4 || sizeof(s_global_material_definition) == 0x170) ? 1 : -1];
typedef char global_material_definition_parent[
    (offsetof(s_global_material_definition, parent_type) == 0x08) ? 1 : -1];
typedef char global_material_definition_armor_type_a[
    (offsetof(s_global_material_definition, general_armor) == 0x0c) ? 1 : -1];
typedef char global_material_definition_armor_type_b[
    (offsetof(s_global_material_definition, specific_armor) == 0x10) ? 1 : -1];
typedef char global_material_definition_friction[
    (offsetof(s_global_material_definition, friction) == 0x18) ? 1 : -1];
typedef char global_material_definition_restitution[
    (offsetof(s_global_material_definition, restitution) == 0x1c) ? 1 : -1];
typedef char global_material_definition_breakable_surface[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, breakable_surface) == 0x30) ? 1 : -1];
typedef char global_material_definition_sounds[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, sounds) == 0x40) ? 1 : -1];
typedef char global_material_definition_effect_sounds[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, effect_sounds) == 0x40) ? 1 : -1];
typedef char global_material_definition_sweetener_sounds[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, sweetener_effect) == 0xc0) ? 1 : -1];
typedef char global_material_definition_default_sounds[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, water_ripple) == 0x120) ? 1 : -1];
typedef char global_material_definition_material_effects[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, material_effects) == 0x154) ? 1 : -1];
typedef char global_material_definition_underwater_proxies[
    (sizeof(void *) != 4 || offsetof(s_global_material_definition, underwater_proxies_block) == 0x164) ? 1 : -1];

__forceinline s_global_material_definition *c_global_material_type::get_material(const s_game_globals *game_globals) const
{
    s_global_material_definition *result = 0;
    if (m_index != -1)
    {
        if (m_index >= 0 && m_index < game_globals->global_materials.count())
            result = TAG_BLOCK_GET_ELEMENT(&game_globals->global_materials, m_index, s_global_material_definition);
    }
    return result;
}

#endif // GAME_MATERIALS_DEFINITIONS_H
