#ifndef OBJECTS_OBJECT_DEFINITIONS_H
#define OBJECTS_OBJECT_DEFINITIONS_H

#include <stddef.h>
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "cseries/cseries_wrapped.h"
#include "objects/multiplayer_object_types.h"

struct object_attachment_definition { s_tag_reference type; long marker_name; short change_color_reference; short pad; long primary_scale_function_reference; long secondary_scale_function_reference; };

struct object_change_color_initial_permutation {
    float weight;                   // +0
    real_rgb_color color_lower_bound;         // +4
    real_rgb_color color_upper_bound;         // +16
    long variant_name;                 // +28
};

struct object_change_color_function {
    // TagTool ChangeColorFunction Unused: 4 pad bytes on Original (MCC drops them, size 0x24).
    char function_padding[4];
    unsigned long scale_flags;     // +4
    real_rgb_color color_lower_bound;     // +8
    real_rgb_color color_upper_bound;     // +20
    long darken_by;        // +32
    long scaled_by;         // +36
};

struct object_change_color_definition {
    s_tag_block initial_permutations;
    s_tag_block functions;
};
typedef char object_tag_layout_1[(sizeof(object_attachment_definition) == 0x20) ? 1 : -1];
typedef char object_tag_layout_2[(sizeof(object_change_color_initial_permutation) == 0x20) ? 1 : -1];
typedef char object_tag_layout_3[(sizeof(object_change_color_function) == 0x28) ? 1 : -1];
typedef char object_tag_layout_4[(sizeof(object_change_color_definition) == 0x18) ? 1 : -1];
typedef char object_tag_layout_5[(offsetof(object_change_color_definition, functions) == 0x0c) ? 1 : -1];

// bits of _object_definition::flags, _object_definition::object_flags
enum e_object_definition_flags
{
    _object_does_not_cast_shadow_bit = 0,
    _object_searches_lightmaps_on_failure_bit,
    _object_preserves_damage_owner_bit,
    _object_not_pathfinding_obstacle_bit,
    _object_is_extension_of_parent_bit,
    _object_cannot_cause_collision_damage_bit,
    _object_early_mover_bit,
    _object_early_mover_localized_physics_bit,
    _object_use_fake_lightprobe_bit,
    _object_scales_attachments_bit,
    _object_inherit_player_appearance_bit,
    _object_non_physical_in_map_editor,
    _object_attach_to_clusters_using_dynamic_light_sphere_bit,
    _object_effects_do_not_spawn_objects_in_multiplayer_bit,
    _object_does_not_collide_with_camera_bit,
    _object_damage_not_blocked_by_obstructions_bit
};

// bits of _object_definition::secondary_flags
enum e_object_definition_secondary_flags
{
    _object_does_not_affect_projectile_aiming_bit = 0,
    k_object_definition_secondary_flags_count
};

// values of _object_definition::lightmap_shadow_mode
enum
{
    _object_lightmap_shadow_default = 0,
    _object_lightmap_shadow_never,
    _object_lightmap_shadow_always,
    _object_lightmap_shadow_blur,
    NUMBER_OF_OBJECT_DEFINITION_LIGHTMAP_SHADOW_MODES
};

struct _object_definition
{
    short type;
    union
    {
        unsigned short flags;
        c_flags_no_init<long, unsigned short, 16> object_flags;
    };
    float bounding_radius;
    real_point3d bounding_offset;
    float acceleration_scale;
    short lightmap_shadow_mode;
    signed char sweetener_size;
    signed char water_density_type;
    unsigned long runtime_flags;
    float dynamic_light_bounding_sphere_radius;
    real_point3d dynamic_light_bounding_sphere_offset;
    long default_model_variant;
    s_tag_reference model;
    s_tag_reference crate_object_reference;
    s_tag_reference collision_damage_definition;
    s_tag_block early_mover_obb_definition_block;
    s_tag_reference creation_effect;
    s_tag_reference material_effects;
    s_tag_reference melee_sound_reference;
    s_tag_block ai_properties;
    s_tag_block functions;
    short icon_text_index;
    unsigned short secondary_flags;
    s_tag_block attachments;
    s_tag_block widgets;
    s_tag_block change_colors;
    s_tag_block predicted_resources;
    c_typed_tag_block<s_multiplayer_object_properties_definition> multiplayer_object;
};

typedef char object_definition_flags_offset[(offsetof(_object_definition, object_flags) == 2) ? 1 : -1];

typedef char object_definition_model_offset[(offsetof(_object_definition, model) == 0x34) ? 1 : -1];
typedef char object_definition_multiplayer_offset[(offsetof(_object_definition, multiplayer_object) == 0xec) ? 1 : -1];
typedef char object_definition_size[(sizeof(_object_definition) == 0xf8) ? 1 : -1];

#endif // OBJECTS_OBJECT_DEFINITIONS_H
