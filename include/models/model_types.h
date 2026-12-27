#ifndef MODELS_MODEL_TYPES_H
#define MODELS_MODEL_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"
#include "animations/animation_codec_flags.h"

// bits of s_model_permutation::flags
enum
{
    _model_permutation_cannot_be_chosen_randomly_bit = 0
};

struct s_model_permutation
{
    long name;
    unsigned char flags;
    signed char collision_permutation_index;
    signed char physics_permutation_index;
};

struct s_model_region
{
    long name;
    signed char collision_region_index;
    signed char physics_region_index;
    s_tag_block permutations;
};

struct s_model_level_of_detail
{
    float max_draw_distance;
    float begin_fade_distance;
    float animation_lod_distance;
    float cutoff_distance;
    float instance_max_draw_distance;
    unsigned long lod_render_model_group_tag;
    TAG_POINTER(const char) lod_render_model_name;
    long lod_render_model_name_length;
    long lod_render_model_index;
};

// Local-space bounds for each model object type.
struct s_model_object_data
{
    short type;
    real_point3d offset;
    float radius;
};
typedef char model_object_data_size[(sizeof(s_model_object_data) == 0x14) ? 1 : -1];
typedef char model_object_data_radius_offset[(offsetof(s_model_object_data, radius) == 0x10) ? 1 : -1];

// Shadow-capsule element of s_model_definition.model_occlusion_spheres: a marker-to-marker axis plus radius.
struct s_model_occlusion_sphere
{
    long marker_one_name, marker_one_index;
    long marker_two_name, marker_two_index;
    float radius;
};
typedef char model_shadow_capsule_size[(sizeof(s_model_occlusion_sphere) == 0x14) ? 1 : -1];

// bits of s_model_definition::flags
enum
{
    _model_active_camo_always_on_bit = 0,
    _model_active_camo_never_bit,
    _model_has_shield_impact_effect_bit,
    _model_use_sky_lighting_bit,
    _model_is_inconsequential_target_bit,
    _model_use_airprobe_lighting_bit
};

struct s_model_definition
{
    unsigned long render_model_group_tag;
    TAG_POINTER(const char) render_model_name;
    long render_model_name_length;
    long render_model_index;
    unsigned long collision_model_group_tag;
    TAG_POINTER(const char) collision_model_name;
    long collision_model_name_length;
    long collision_model_index;
    s_tag_reference animation_graph;
    unsigned long physics_model_group_tag;
    TAG_POINTER(const char) physics_model_name;
    long physics_model_name_length;
    long physics_model_index;
    union {
        s_model_level_of_detail level_of_detail;
        struct {
            float max_draw_distance;
            float begin_fade_distance;
            float animation_lod_distance;
            float cutoff_distance;
            float instance_max_draw_distance;
            unsigned long lod_model_group_tag;
            TAG_POINTER(const char) lod_model_name;
            long lod_model_name_length;
            long skinning_render_model_index;
        };
    };
    s_tag_block variants;
    s_tag_block instance_groups;
    s_tag_block materials;
    s_tag_block damage_info;
    s_tag_block targets;
    s_tag_block runtime_regions;
    s_tag_block runtime_nodes;
    long runtime_node_list_checksum;
    c_typed_tag_block<s_model_object_data> model_object_data;
    s_tag_reference default_dialogue;
    s_tag_reference default_dialogue_female;
    unsigned long flags;
    long default_dialogue_sound_effect_id;
    flags256 render_only_node_flags;
    flags256 sections_requiring_render_only_nodes;
    unsigned long private_flags;
    s_tag_block scenario_load_parameters;
    unsigned char prt_shadow_detail;
    unsigned char prt_shadow_bounces;
    s_tag_block prt_region_shadow_cast_overrides;
    s_tag_block prt_region_shadow_receive_overrides;
    s_tag_block model_occlusion_spheres;
    unsigned long shield_impact_parameter_override_group_tag;
    TAG_POINTER(const char) shield_impact_parameter_override_name;
    long shield_impact_parameter_override_name_length;
    long shield_impact_parameter_override_index;
    unsigned long shield_impact_parameter_override_first_person_group_tag;
    TAG_POINTER(const char) shield_impact_parameter_override_first_person_name;
    long shield_impact_parameter_override_first_person_name_length;
    long shield_impact_parameter_override_first_person_index;
};

typedef char model_model_object_data_offset[(offsetof(s_model_definition, model_object_data) == 0xbc) ? 1 : -1];
typedef char model_definition_size[(sizeof(s_model_definition) == 0x188) ? 1 : -1];
typedef char model_section_flags_offset[(offsetof(s_model_definition, sections_requiring_render_only_nodes) == 0x110) ? 1 : -1];
typedef char model_private_flags_offset[(offsetof(s_model_definition, private_flags) == 0x130) ? 1 : -1];
typedef char model_scenario_load_parameters_offset[(offsetof(s_model_definition, scenario_load_parameters) == 0x134) ? 1 : -1];
typedef char model_prt_shadow_detail_offset[(offsetof(s_model_definition, prt_shadow_detail) == 0x140) ? 1 : -1];
typedef char model_prt_region_shadow_cast_overrides_offset[(offsetof(s_model_definition, prt_region_shadow_cast_overrides) == 0x144) ? 1 : -1];
typedef char model_prt_region_shadow_receive_overrides_offset[(offsetof(s_model_definition, prt_region_shadow_receive_overrides) == 0x150) ? 1 : -1];

typedef char model_render_override_offset[(offsetof(s_model_definition, shield_impact_parameter_override_index) == 0x174) ? 1 : -1];
typedef char model_render_override_alternate_offset[(offsetof(s_model_definition, shield_impact_parameter_override_first_person_index) == 0x184) ? 1 : -1];

typedef char model_fade_parameters_size[(sizeof(s_model_level_of_detail) == 0x24) ? 1 : -1];
typedef char model_fade_render_model_offset[(offsetof(s_model_level_of_detail, lod_render_model_index) == 0x20) ? 1 : -1];
typedef char model_level_of_detail_offset[(offsetof(s_model_definition, level_of_detail) == 0x40) ? 1 : -1];
typedef char model_level_of_detail_shadow_offset[(offsetof(s_model_definition, level_of_detail.cutoff_distance) == 0x4c) ? 1 : -1];
typedef char model_level_of_detail_lod_offset[(offsetof(s_model_definition, level_of_detail.instance_max_draw_distance) == 0x50) ? 1 : -1];
typedef char model_collision_offset[(offsetof(s_model_definition, collision_model_index) == 0x1c) ? 1 : -1];
typedef char model_collision_permutation_offset[(offsetof(s_model_permutation, collision_permutation_index) == 5) ? 1 : -1];
typedef char model_permutation_size[(sizeof(s_model_permutation) == 8) ? 1 : -1];
typedef char model_region_size[(sizeof(void *) != 4 || sizeof(s_model_region) == 0x14) ? 1 : -1];
typedef char model_physics_offset[(offsetof(s_model_definition, physics_model_index) == 0x3c) ? 1 : -1];
typedef char model_render_offset[(offsetof(s_model_definition, render_model_index) == 0x0c) ? 1 : -1];
typedef char model_skinning_render_offset[(offsetof(s_model_definition, skinning_render_model_index) == 0x60) ? 1 : -1];
typedef char model_materials_offset[(offsetof(s_model_definition, materials) == 0x7c) ? 1 : -1];

typedef char model_damage_info_offset[(offsetof(s_model_definition, damage_info) == 0x88) ? 1 : -1];
typedef char model_targets_offset[(offsetof(s_model_definition, targets) == 0x94) ? 1 : -1];
typedef char model_runtime_regions_offset[(offsetof(s_model_definition, runtime_regions) == 0xa0) ? 1 : -1];
typedef char model_flags_offset[(offsetof(s_model_definition, flags) == 0xe8) ? 1 : -1];

typedef char model_model_occlusion_spheres_offset[(offsetof(s_model_definition, model_occlusion_spheres) == 0x15c) ? 1 : -1];

typedef char model_animation_distance_offset[(offsetof(s_model_definition, animation_lod_distance) == 0x48) ? 1 : -1];
typedef char model_render_only_node_flags_offset[(offsetof(s_model_definition, render_only_node_flags) == 0xf0) ? 1 : -1];

typedef char model_default_dialogue_offset[(offsetof(s_model_definition, default_dialogue.index) == 0xd4) ? 1 : -1];
typedef char model_default_dialogue_female_offset[(offsetof(s_model_definition, default_dialogue_female.index) == 0xe4) ? 1 : -1];
typedef char model_default_dialogue_sound_effect_id_offset[(offsetof(s_model_definition, default_dialogue_sound_effect_id) == 0xec) ? 1 : -1];

#endif // MODELS_MODEL_TYPES_H
