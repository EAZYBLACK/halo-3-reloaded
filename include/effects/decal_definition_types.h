#ifndef EFFECTS_DECAL_DEFINITION_TYPES_H
#define EFFECTS_DECAL_DEFINITION_TYPES_H

#include "render_methods/render_method.h"
#include "cache/cache_files.h"
#include "tag_files/tag_types.h"

struct c_decal_definition
{
    // bits of c_decal_definition::flags
    enum
    {
        _specular_modulate_bit = 0,
        _bump_modulate_bit,
        _has_sprite_bit,
        _debug_border_color_white_bit
    };

    long name;
    unsigned long flags;
    c_render_method shader;
    long pad44;
    float radius_min;
    float radius_max;
    float decay_min;
    float decay_max;
    float lifespan_min;
    float lifespan_max;
    float clamp_angle;
    float cull_angle;
    union { long m_pass; long pass; };
    union { long specular_multiplier; float m_specular_multiplier; };
    float bitmap_aspect;
    enum e_pass
    {
        _pass_post_albedo = 0,
        _pass_post_static_lighting,
        k_max_pass
    };
    __forceinline bool get_has_sprite() const { return ((flags >> _has_sprite_bit) & 1) != 0; }
};

struct c_decal_system_definition {
    // bits of c_decal_system_definition::flags
    enum
    {
        _random_rotation_bit = 0,
        _random_u_mirror_bit,
        _random_v_mirror_bit,
        _force_quad_bit,
        _force_planar_bit,
        _first_material_only_bit,
        _first_collision_only_bit,
        _no_structure_collision_bit,
        _no_instance_collision_bit
    };

    unsigned long flags; unsigned long overlap_max_count; float overlap_amount;
    float distance_fade_start; float distance_fade_end;
    long decals_count; TAG_POINTER(c_decal_definition) decals; long decals_definition; float radius_max;
    __forceinline bool get_no_secondary_collisions() const { return ((flags >> _force_quad_bit) & 1) != 0; }
    __forceinline bool get_no_instance_secondary_collisions() const { return ((flags >> _force_planar_bit) & 1) != 0; }
    __forceinline bool get_same_material_only() const { return ((flags >> _first_material_only_bit) & 1) != 0; }
    __forceinline bool get_first_collision_only() const { return ((flags >> _first_collision_only_bit) & 1) != 0; }
    __forceinline bool get_no_structure_collision() const { return ((flags >> _no_structure_collision_bit) & 1) != 0; }
    __forceinline bool get_no_instance_collision() const { return ((flags >> _no_instance_collision_bit) & 1) != 0; }
    static __forceinline const c_decal_system_definition *get(long definition_index)
    {
        return (const c_decal_system_definition *)tag_get('decs', definition_index);
    }
};

#endif
