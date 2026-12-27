#ifndef MODELS_MODEL_VARIANT_TYPES_H
#define MODELS_MODEL_VARIANT_TYPES_H

#include "tag_files/tag_types.h"
#include "math/matrix_math_types.h"
#include <stddef.h>

struct c_model_instance_group_member {
    long subgroup_block_index;
    long instance_name_reference;
    float probability;
    unsigned long instance_placement_mask[2];
};

// values of c_model_instance_group::choice
enum
{
    _choose_one_member = 0,
    _choose_all_members,
    k_number_of_choices
};

struct c_model_instance_group {
    long group_name;
    long choice;
    s_tag_block member_list;
    float total_probability;
};

struct s_model_node {
    long name;
    short parent_node_index;
    short first_child_node_index;
    short next_sibling_node_index;
    short import_node_index;
    real_point3d default_translation;
    real_quaternion default_rotation;
    real_matrix4x3 default_inverse_matrix;
};

typedef char model_node_parent_offset[(offsetof(s_model_node, parent_node_index) == 4) ? 1 : -1];
typedef char model_node_size[(sizeof(s_model_node) == 0x5c) ? 1 : -1];
typedef char model_node_rotation_offset[(offsetof(s_model_node, default_rotation) == 0x18) ? 1 : -1];

struct s_model_customization_region {
    long region;
    long permutation;
};

struct s_model_variant_object
{
    long parent_marker_name;
    long child_marker_name;
    long child_variant_name;
    s_tag_reference child_object;
};
typedef char model_variant_attachment_size[(sizeof(s_model_variant_object) == 0x1c) ? 1 : -1];
typedef char model_variant_attachment_object_index_offset[
    (offsetof(s_model_variant_object, child_object) + offsetof(s_tag_reference, index) == 0x18) ? 1 : -1];

struct s_model_variant {
    long name;
    signed char runtime_variant_region_indices[16];
    s_tag_block regions;
    s_tag_block objects;
    long instance_group_index;
    // The serialized Xbox 360 variant has eight trailing padding bytes.
    unsigned long : 32;
    unsigned long : 32;
};

typedef char model_variant_objects_offset[(offsetof(s_model_variant, objects) == 0x20) ? 1 : -1];
typedef char model_variant_size[(sizeof(s_model_variant) == 0x38) ? 1 : -1];

struct s_model_permutation_possibility {
    long region_permutation_index;
    long variant_permutation_index;
    long state;
    long state_property_flags;
    long looping_effect_definition_index;
    long looping_effect_marker_name;
    float probability;
};


struct s_model_variant_state {
    long permutation_name;
    signed char runtime_permutation_index;
    unsigned char state_property_flags;
    unsigned short state;
    s_tag_reference looping_effect;
    long looping_effect_marker_name;
    float initial_probability;
};

struct s_model_variant_permutation {
    long permutation_name;
    signed char runtime_permutation_index;
    unsigned char flags;
    float probability;
    s_tag_block states;
    signed char runtime_state_permutation_indices[12];
};

struct s_model_variant_region {
    long region_name;
    signed char runtime_region_index;
    signed char flags;
    short parent_variant_index;
    s_tag_block permutations;
    unsigned short sort_offset_enum;
};
typedef char model_variant_region_sort_offset_enum_offset[(offsetof(s_model_variant_region, sort_offset_enum) == 20) ? 1 : -1];
typedef char model_variant_region_size[(sizeof(s_model_variant_region) == 24) ? 1 : -1];


typedef char model_node_translation_offset[(offsetof(s_model_node, default_translation) == 0xc) ? 1 : -1];
typedef char model_node_inverse_offset[(offsetof(s_model_node, default_inverse_matrix) == 0x28) ? 1 : -1];
typedef char model_permutation_state_size[(sizeof(s_model_variant_state) == 0x20) ? 1 : -1];
typedef char model_permutation_state_effect_offset[(offsetof(s_model_variant_state, looping_effect) == 8) ? 1 : -1];
typedef char model_permutation_size[(sizeof(s_model_variant_permutation) == 0x24) ? 1 : -1];
typedef char model_permutation_runtime_indices_offset[
    (offsetof(s_model_variant_permutation, runtime_state_permutation_indices) == 0x18) ? 1 : -1];

#endif
