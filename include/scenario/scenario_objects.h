#ifndef SCENARIO_SCENARIO_OBJECTS_H
#define SCENARIO_SCENARIO_OBJECTS_H

// The placed-object entries of the scenario tag's object blocks (scenery, crates, machines, giants, ...). Every
// entry starts with the common object part; object_type_definition::placement_tag_block_offset and
// placement_tag_block_element_size locate a type's block and its element size, and units reach the type-specific tail by the
// object's type.

#include <stddef.h>
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "objects/object_types.h"
#include "ai/scenario_object_reference_types.h"
#include "units/scenario_unit_datum_types.h"

// The common object part (object_placement.cpp names +0x00..+0x54; objects.cpp, swarms.cpp and
// sector_environment_objects.cpp read the identifier at +0x38).
struct s_scenario_object_node_orientations
{
    short node_count;
    c_typed_tag_block<unsigned char> bit_vector_block;
    c_typed_tag_block<short> compressed_orientations_block;
};

// bits of s_scenario_object_datum::placement_flags
enum e_scenario_object_placement_flags
{
    _scenario_object_placement_not_automatic_bit = 0,
    _scenario_object_placement_not_on_easy_bit,
    _scenario_object_placement_not_on_normal_bit,
    _scenario_object_placement_not_on_hard_bit,
    _scenario_object_placement_editor_lock_type_bit,
    _scenario_object_placement_editor_lock_position_and_rotation_bit,
    _scenario_object_placement_never_bit,
    _scenario_object_placement_editor_lock_name_bit,
    _scenario_object_placement_create_at_rest_bit,
    _scenario_object_placement_store_node_orientations_bit,
    _scenario_object_placement_pvs_bound_bit,
    _scenario_object_placement_startup_bit
};

struct s_scenario_object_datum
{
    short palette_index;
    short name_index;
    unsigned long placement_flags;
    real_point3d position;
    real_euler_angles3d rotation;
    float scale;
    c_typed_tag_block<s_scenario_object_node_orientations> node_orientations_block;
    unsigned short transform_flags;
    unsigned short manual_bsp_flags;
    long lit_airprobe_name;
    c_object_identifier object_identifier;
    signed char bsp_placement_policy;
    signed char editing_bound_to_bsp;
    short editor_folder_index;
    char spare_before_parent_name_index[2];
    short parent_object_name_index;
    long parent_marker_name;
    long child_marker_name;
    unsigned short can_connect_to_bsp_flags;
};

struct s_scenario_object_with_permutation
{
    s_scenario_object_datum object;
    long variant_id;
    unsigned long active_change_color_flags;
    unsigned long change_colors[4];
};

// pathfinding_object_get_object_ref_index reads pathfinding_object_indices of each type that pathfinding tracks.
struct s_scenario_scenery : s_scenario_object_datum
{
    long variant_id;
    unsigned long active_change_color_flags;
    unsigned long change_colors[4];
    short pathfinding_policy;
    short lightmap_policy;
    c_typed_tag_block<s_scenario_object_reference> pathfinding_object_indices;
    short havok_mopp_index;
    short ai_squad_index;
};

// values of s_scenario_crate::pathfinding_policy, s_scenario_giant::pathfinding_policy, s_scenario_scenery::pathfinding_policy
enum
{
    _scenario_scenery_pathfinding_default = 0,
    _scenario_scenery_pathfinding_dynamic,
    _scenario_scenery_cut_out,
    _scenario_scenery_pathfinding_static,
    _scenario_scenery_none,
    k_scenario_scenery_pathfinding_count
};

struct s_scenario_crate : s_scenario_object_datum
{
    long variant_id;
    unsigned long active_change_color_flags;
    unsigned long change_colors[4];
    short pathfinding_policy;
    short lightmapping_policy;
    c_typed_tag_block<s_scenario_object_reference> pathfinding_object_indices;
};

// bits of s_scenario_machine::flags
enum
{
    _scenario_machine_does_not_operate_automatically_bit = 0,
    _scenario_machine_one_sided_bit,
    _scenario_machine_never_appears_locked_bit,
    _scenario_machine_opened_by_melee_attack_bit,
    _scenario_machine_one_sided_for_player_bit,
    _scenario_machine_does_not_close_automatically_bit,
    _scenario_machine_ignores_player_bit
};

// values of s_scenario_machine::pathfinding_policy
enum e_scenario_machine_pathfinding_policy
{
    _scenario_machine_pathfinding_policy_default = 0,
    _scenario_machine_pathfinding_policy_discs,
    _scenario_machine_pathfinding_policy_sectors,
    _scenario_machine_pathfinding_policy_cut_out,
    _scenario_machine_pathfinding_policy_none,
    k_scenario_machine_pathfinding_policy_count
};

// device_machines.cpp reads the machine flags at +0x5c and the pathfinding policy at +0x6c.
struct s_scenario_machine : s_scenario_object_datum
{
    short power_group_index;
    short position_group_index;
    unsigned long device_flags;
    unsigned long flags;
    c_typed_tag_block<s_scenario_object_reference> machine;
    short pathfinding_policy;
};

struct s_scenario_biped : s_scenario_object_datum
{
    long variant_id;
    unsigned long active_change_color_flags;
    unsigned long change_colors[4];
    s_scenario_unit_datum unit;
};

struct s_scenario_giant : s_scenario_object_datum
{
    long variant_id;
    unsigned long active_change_color_flags;
    unsigned long change_colors[4];
    s_scenario_unit_datum unit;
    short pathfinding_policy;
    c_typed_tag_block<s_scenario_object_reference> pathfinding_object_indices;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char scenario_permutation_size[(sizeof(s_scenario_object_with_permutation) == 0x6c) ? 1 : -1];
typedef char scenario_crate_lightmapping_policy_layout[(offsetof(s_scenario_crate, lightmapping_policy) == 0x6e) ? 1 : -1];
typedef char scenario_crate_variant_id_layout[(offsetof(s_scenario_crate, variant_id) == 0x54) ? 1 : -1];
typedef char scenario_giant_variant_id_layout[(offsetof(s_scenario_giant, variant_id) == 0x54) ? 1 : -1];
typedef char scenario_machine_device_flags_layout[(offsetof(s_scenario_machine, device_flags) == 0x58) ? 1 : -1];
typedef char scenario_machine_position_group_index_layout[(offsetof(s_scenario_machine, position_group_index) == 0x56) ? 1 : -1];
typedef char scenario_machine_power_group_index_layout[(offsetof(s_scenario_machine, power_group_index) == 0x54) ? 1 : -1];
typedef char scenario_object_manual_bsp_flags_layout[(offsetof(s_scenario_object_datum, manual_bsp_flags) == 0x32) ? 1 : -1];
typedef char scenario_object_transform_flags_layout[(offsetof(s_scenario_object_datum, transform_flags) == 0x30) ? 1 : -1];
typedef char scenario_scenery_lightmap_policy_layout[(offsetof(s_scenario_scenery, lightmap_policy) == 0x6e) ? 1 : -1];
typedef char scenario_scenery_variant_id_layout[(offsetof(s_scenario_scenery, variant_id) == 0x54) ? 1 : -1];
typedef char scenario_scenery_pathfinding_policy_layout[(offsetof(s_scenario_scenery, pathfinding_policy) == 0x6c) ? 1 : -1];

typedef char scenario_object_identifier_offset[(offsetof(s_scenario_object_datum, object_identifier) == 0x38) ? 1 : -1];
typedef char scenario_object_editor_folder_index_offset[(offsetof(s_scenario_object_datum, editor_folder_index) == 0x42) ? 1 : -1];
typedef char scenario_object_node_orientations_block_offset[(offsetof(s_scenario_object_datum, node_orientations_block) == 0x24) ? 1 : -1];
typedef char scenario_object_lit_airprobe_name_offset[(offsetof(s_scenario_object_datum, lit_airprobe_name) == 0x34) ? 1 : -1];
typedef char scenario_object_can_connect_to_bsp_flags_offset[(offsetof(s_scenario_object_datum, can_connect_to_bsp_flags) == 0x50) ? 1 : -1];
typedef char scenario_scenery_pathfinding_object_indices_offset[(offsetof(s_scenario_scenery, pathfinding_object_indices) == 0x70) ? 1 : -1];
typedef char scenario_crate_pathfinding_object_indices_offset[(offsetof(s_scenario_crate, pathfinding_object_indices) == 0x70) ? 1 : -1];
typedef char scenario_machine_machine_offset[(offsetof(s_scenario_machine, machine) == 0x60) ? 1 : -1];
typedef char scenario_giant_pathfinding_object_indices_offset[(offsetof(s_scenario_giant, pathfinding_object_indices) == 0x78) ? 1 : -1];
typedef char scenario_crate_policy_offset[(offsetof(s_scenario_crate, pathfinding_policy) == 0x6c) ? 1 : -1];
typedef char scenario_machine_flags_offset[(offsetof(s_scenario_machine, flags) == 0x5c) ? 1 : -1];
typedef char scenario_machine_policy_offset[(offsetof(s_scenario_machine, pathfinding_policy) == 0x6c) ? 1 : -1];
typedef char scenario_giant_unit_offset[(offsetof(s_scenario_giant, unit) == 0x6c) ? 1 : -1];
typedef char scenario_biped_size[(sizeof(s_scenario_biped) == 0x74) ? 1 : -1];
typedef char scenario_giant_policy_offset[(offsetof(s_scenario_giant, pathfinding_policy) == 0x74) ? 1 : -1];
typedef char scenario_scenery_havok_mopp_offset[(offsetof(s_scenario_scenery, havok_mopp_index) == 0x7c) ? 1 : -1];
typedef char scenario_scenery_squad_offset[(offsetof(s_scenario_scenery, ai_squad_index) == 0x7e) ? 1 : -1];
#endif

#endif // SCENARIO_SCENARIO_OBJECTS_H
