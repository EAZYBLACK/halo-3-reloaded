#ifndef PHYSICS_PHYSICS_MODEL_DEFINITION_TYPES_H
#define PHYSICS_PHYSICS_MODEL_DEFINITION_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "game/materials.h"
#include "physics/physics_model_constraint_definition.h"
#include "physics/physics_model_constraint_reference.h"

class phys_shape;
struct s_physics_model_material;

struct s_physics_model_powered_chain
{
    s_tag_block nodes_block;
    s_tag_block constraints_block;
};

struct s_physics_model_motor_reference { short motor_type; short motor_type_index; };

struct s_physics_model_powered_chain_constraint
{
    s_physics_model_constraint_reference constraint_reference;
    s_physics_model_motor_reference motors[3];
};

struct s_physics_model_ragdoll_motors
{
    s_physics_model_motor_reference twist_motor;
    s_physics_model_motor_reference cone_motor;
    s_physics_model_motor_reference plane_motor;
};

struct s_physics_model_node_constraint_edge
{
    c_global_material_type runtime_material_type_a;
    c_global_material_type runtime_material_type_b;
    short node_index_a;
    short node_index_b;
    s_tag_block constraint_references;
    long material_name_a;
    long material_name_b;
};
typedef char physics_node_edge_material_b_offset[(offsetof(s_physics_model_node_constraint_edge, runtime_material_type_b) == 2) ? 1 : -1];
typedef char physics_node_edge_size[(sizeof(s_physics_model_node_constraint_edge) == 28) ? 1 : -1];

// bits of s_physics_model_node_constraint_edge_constraint::flags
enum e_physics_model_rigid_body_constraint_edge_constraint_flag
{
    _physics_model_rigid_body_constraint_edge_constraint_is_rigid_bit = 0,
    _physics_model_rigid_body_constraint_edge_constraint_does_not_generate_impacts_bit,
    _physics_model_rigid_body_constraint_edge_constraint_not_created_automatically_bit
};

struct s_physics_model_node_constraint_edge_constraint {  /* 36 bytes: an edge's constraint reference plus its friction override */
    short constraint_type;
    short constraint_type_index;
    long flags;                                             /* bit 2: not created with the component */
    float friction;                              /* 0 = use the constraint definition's */
    s_tag_block ragdoll_motors;                             /* s_physics_model_ragdoll_motors */
    s_tag_block limited_hinge_motors;                       /* s_physics_model_motor_reference */
};

struct s_physics_model_limited_hinge_constraint
{
    s_physics_model_constraint_bodies bodies;
    // Reserved bytes in the serialized constraint record.
    char pad74[4];
    float limit_friction;
    float limit_min_angle;
    float limit_max_angle;
};

struct s_physics_model_ragdoll_constraint
{
    s_physics_model_constraint_bodies bodies;
    // Reserved bytes in the serialized constraint record.
    char flags[4];
    float min_twist;
    float max_twist;
    float min_cone;
    float max_cone;
    float min_plane;
    float max_plane;
    float max_friction_torque;
};

struct s_physics_model_stiff_spring_constraint
{
    s_physics_model_constraint_bodies bodies;
    // Reserved bytes in the serialized constraint record.
    char pad74[4];
    float spring_length;
};

struct s_physics_model_prismatic_constraint
{
    s_physics_model_constraint_bodies bodies;
    // Reserved bytes in the serialized constraint record.
    char pad74[4];
    float min_limit;
    float max_limit;
    float max_friction_force;
};

struct s_physics_model_rigid_body;

struct s_physics_model_node
{
    // bits of s_physics_model_node::flags
    enum e_physics_model_node_flags
    {
        _does_not_animate_bit = 0,
        k_physics_model_node_flag_count
    };

    long name;
    unsigned short flags;
    short parent_node_index;
    short next_sibling_node_index;
    short first_child_node_index;
};

struct s_physics_model_material
{
    long local_name;
    long global_name;
    short phantom_type_block_index;
    unsigned char proxy_collision_group;
    unsigned char runtime_proxy_collision_group;
};

// bits of s_physics_model_phantom_type::flags
enum e_physics_model_phantom_flags
{
    _physics_model_phantom_flag_generates_effects_bit = 0,
    _physics_model_phantom_flag_treat_accelerations_as_forces_bit,
    _physics_model_phantom_flag_negates_gravity_bit,
    _physics_model_phantom_flag_ignores_players_bit,
    _physics_model_phantom_flag_ignores_nonplayers_bit,
    _physics_model_phantom_flag_ignores_first_object_type_bit,
    _physics_model_phantom_flag_ignores_last_object_type_bit = 18,
    _physics_model_phantom_flag_pad1_bit,
    _physics_model_phantom_flag_pad2_bit,
    _physics_model_phantom_flag_pad3_bit,
    _physics_model_phantom_flag_pad4_bit,
    _physics_model_phantom_flag_pad5_bit,
    _physics_model_phantom_flag_localizes_physics_bit,
    _physics_model_phantom_flag_disable_linear_damping_bit,
    _physics_model_phantom_flag_disable_angular_damping_bit,
    _physics_model_phantom_flag_ignores_dead_bipeds_bit,
    _physics_model_phantom_flag_reciprocal_acceleration_bit,
    _physics_model_phantom_flag_reciprocal_acceleration_only_bit,
    _physics_model_phantom_flag_latching_disabled_bit,
    _physics_model_phantom_flag_mirrored_axis_bit
};

struct s_physics_model_phantom_type {
    unsigned long flags;
    signed char minimum_physics_size, maximum_physics_size;
    long marker_name, alignment_marker_name;
    // Reserved bytes in the serialized phantom type.
    char pad10[8];
    float hookes_law_e, linear_acceleration_dead_radius;
    float acceleration_towards_center, maximum_velocity_towards_center;
    float acceleration_towards_axis, maximum_velocity_towards_axis;
    float acceleration_towards_direction, maximum_velocity_towards_direction;
    // Reserved bytes in the serialized phantom type.
    char pad38[0x54 - 0x38];
    float angular_hookes_law_e, alignment_angular_acceleration, maximum_alignment_angular_velocity;
    // Reserved bytes in the serialized phantom type.
    char pad60[8];
};



#ifdef HALO3_64BIT
struct s_physics_model_sphere { char prefix[0x50]; char convex_translate_shape[0x50]; };
struct s_physics_model_multi_sphere { char prefix[0x20]; char multi_sphere_shape[0xB0]; };
struct s_physics_model_pill { char prefix[0x20]; char pill_shape[0x50]; };
struct s_physics_model_box { char prefix[0x60]; char convex_transform_shape[0x80]; };
struct s_physics_model_triangle { char prefix[0x20]; char triangle_shape[0x70]; };
struct physics_convex_record { char prefix[0x20]; char shape[0x80]; };
struct physics_list_record { char shape[0x60]; };
struct physics_mopp_record { char shape[0x40]; };
struct physics_phantom_record { char shape[0x58]; };
#else
struct s_physics_model_sphere { char prefix[64]; char convex_translate_shape[48]; };
struct s_physics_model_multi_sphere { char prefix[32]; char multi_sphere_shape[160]; };
struct s_physics_model_pill { char prefix[32]; char pill_shape[64]; };
struct s_physics_model_box { char prefix[80]; char convex_transform_shape[96]; };
struct s_physics_model_triangle { char prefix[32]; char triangle_shape[96]; };
struct physics_convex_record { char prefix[32]; char shape[96]; };
struct physics_list_record { char shape[80]; };
struct physics_mopp_record { char shape[32]; };
struct physics_phantom_record { char shape[44]; };
#endif

// bits of s_physics_model_definition::flags
enum e_physics_model_flag
{
    _physics_model_mopp_codes_dirty_bit = 0,
    _physics_model_is_expensive_plant_bit,
    _physics_model_mopp_codes_64bit_bit
};

// Physics model tag blocks.
struct s_physics_model_definition
{
    unsigned long flags;
    float mass;
    float high_frequency_deactivator_scale;
    float low_frequency_deactivator_scale;
    float custom_shape_radius;
    float maximum_penetration_depth_scale;
    signed char import_version; // serialized version, read by physics_model_fixup
    s_tag_block damped_spring_motors_block;
    s_tag_block position_motors_block;
    s_tag_block phantom_types;
    s_tag_block powered_chains_block;
    s_tag_block node_constraint_edges;
    c_typed_tag_block<s_physics_model_rigid_body> rigid_bodies;
    c_typed_tag_block<s_physics_model_material> materials;
    c_typed_tag_block<s_physics_model_sphere> spheres;
    c_typed_tag_block<s_physics_model_multi_sphere> multi_spheres;
    c_typed_tag_block<s_physics_model_pill> pills;
    c_typed_tag_block<s_physics_model_box> boxes;
    c_typed_tag_block<s_physics_model_triangle> triangles;
    c_typed_tag_block<physics_convex_record> polyhedra;
    s_tag_block polyhedron_vertices;
    s_tag_block polyhedron_planes;
    s_tag_block mass_distributions;
    c_typed_tag_block<physics_list_record> lists;
    s_tag_block list_shapes;
    c_typed_tag_block<physics_mopp_record> mopps;
    s_tag_data mopp_codes;
    s_tag_block hinge_constraints;
    s_tag_block ragdoll_constraints;
    s_tag_block regions;
    s_tag_block nodes;
    s_tag_block errors;
    s_tag_block point_to_path_curves;
    s_tag_block limited_hinge_constraints;
    s_tag_block ball_and_socket_constraints;
    s_tag_block stiff_spring_constraints;
    s_tag_block prismatic_constraints;
    c_typed_tag_block<physics_phantom_record> phantom_shapes;
};

typedef char physics_model_import_version_offset[(offsetof(s_physics_model_definition, import_version) == 0x18) ? 1 : -1];
typedef char physics_model_materials_offset[(offsetof(s_physics_model_definition, materials) == 0x64) ? 1 : -1];
typedef char physics_model_polyhedron_vertices_offset[(offsetof(s_physics_model_definition, polyhedron_vertices) == 0xb8) ? 1 : -1];
typedef char physics_model_polyhedron_planes_offset[(offsetof(s_physics_model_definition, polyhedron_planes) == 0xc4) ? 1 : -1];
typedef char physics_model_list_shapes_offset[(offsetof(s_physics_model_definition, list_shapes) == 0xe8) ? 1 : -1];
typedef char physics_model_mopp_codes_offset[(offsetof(s_physics_model_definition, mopp_codes) == 0x100) ? 1 : -1];

typedef char physics_model_rigid_bodies_offset[(offsetof(s_physics_model_definition, rigid_bodies) == 0x58) ? 1 : -1];
typedef char physics_model_nodes_offset[(offsetof(s_physics_model_definition, nodes) == 0x138) ? 1 : -1];
typedef char physics_model_definition_size[(sizeof(void *) != 4 || sizeof(s_physics_model_definition) == 0x198) ? 1 : -1];


// Physics model record sizes.
typedef char s_physics_model_limited_hinge_constraint_size[(sizeof(s_physics_model_limited_hinge_constraint) == 132) ? 1 : -1];
typedef char s_physics_model_motor_reference_size[(sizeof(s_physics_model_motor_reference) == 4) ? 1 : -1];
typedef char s_physics_model_powered_chain_link_size[(sizeof(s_physics_model_powered_chain_constraint) == 16) ? 1 : -1];
typedef char s_physics_model_node_size[(sizeof(s_physics_model_node) == 12) ? 1 : -1];
typedef char s_physics_model_node_constraint_edge_size[(sizeof(s_physics_model_node_constraint_edge) == 28) ? 1 : -1];
typedef char s_physics_model_node_constraint_edge_constraint_size[(sizeof(s_physics_model_node_constraint_edge_constraint) == 36) ? 1 : -1];
typedef char s_physics_model_phantom_size[(sizeof(s_physics_model_material) == 12) ? 1 : -1];
typedef char physics_phantom_type_marker_offset[(offsetof(s_physics_model_phantom_type, marker_name) == 8) ? 1 : -1];
typedef char physics_phantom_type_hookes_law_e_offset[(offsetof(s_physics_model_phantom_type, hookes_law_e) == 24) ? 1 : -1];
typedef char s_physics_model_phantom_type_size[(sizeof(s_physics_model_phantom_type) == 104) ? 1 : -1];
typedef char s_physics_model_powered_chain_size[(sizeof(s_physics_model_powered_chain) == 24) ? 1 : -1];
typedef char s_physics_model_prismatic_constraint_size[(sizeof(s_physics_model_prismatic_constraint) == 132) ? 1 : -1];
typedef char s_physics_model_ragdoll_constraint_size[(sizeof(s_physics_model_ragdoll_constraint) == 148) ? 1 : -1];
typedef char s_physics_model_ragdoll_motors_size[(sizeof(s_physics_model_ragdoll_motors) == 12) ? 1 : -1];
typedef char s_physics_model_stiff_spring_constraint_size[(sizeof(s_physics_model_stiff_spring_constraint) == 124) ? 1 : -1];

typedef char physics_powered_chain_constraints_block_offset[(offsetof(s_physics_model_powered_chain, constraints_block) == 0xc) ? 1 : -1];
typedef char physics_node_edge_material_name_a_offset[(offsetof(s_physics_model_node_constraint_edge, material_name_a) == 0x14) ? 1 : -1];
typedef char physics_node_edge_material_name_b_offset[(offsetof(s_physics_model_node_constraint_edge, material_name_b) == 0x18) ? 1 : -1];
typedef char physics_limited_hinge_friction_offset[(offsetof(s_physics_model_limited_hinge_constraint, limit_friction) == 0x78) ? 1 : -1];
typedef char physics_ragdoll_twist_offset[(offsetof(s_physics_model_ragdoll_constraint, min_twist) == 0x78) ? 1 : -1];
typedef char physics_stiff_spring_length_offset[(offsetof(s_physics_model_stiff_spring_constraint, spring_length) == 0x78) ? 1 : -1];
typedef char physics_prismatic_limit_offset[(offsetof(s_physics_model_prismatic_constraint, min_limit) == 0x78) ? 1 : -1];
typedef char physics_model_mass_offset[(offsetof(s_physics_model_definition, mass) == 4) ? 1 : -1];
typedef char physics_model_mass_distributions_offset[(offsetof(s_physics_model_definition, mass_distributions) == 0xd0) ? 1 : -1];
typedef char physics_model_regions_offset[(offsetof(s_physics_model_definition, regions) == 0x12c) ? 1 : -1];

// Serialized gaps are part of the record layouts.
typedef char physics_limited_hinge_padding_offset[(offsetof(s_physics_model_limited_hinge_constraint, pad74) == 0x74) ? 1 : -1];
typedef char physics_ragdoll_padding_offset[(offsetof(s_physics_model_ragdoll_constraint, flags) == 0x74) ? 1 : -1];
typedef char physics_stiff_spring_padding_offset[(offsetof(s_physics_model_stiff_spring_constraint, pad74) == 0x74) ? 1 : -1];
typedef char physics_prismatic_padding_offset[(offsetof(s_physics_model_prismatic_constraint, pad74) == 0x74) ? 1 : -1];
typedef char physics_phantom_marker_padding_offset[(offsetof(s_physics_model_phantom_type, pad10) == 0x10) ? 1 : -1];
typedef char physics_phantom_linear_padding_offset[(offsetof(s_physics_model_phantom_type, pad38) == 0x38) ? 1 : -1];
typedef char physics_phantom_angular_padding_offset[(offsetof(s_physics_model_phantom_type, pad60) == 0x60) ? 1 : -1];
typedef char physics_model_errors_offset[(offsetof(s_physics_model_definition, errors) == 0x144) ? 1 : -1];
typedef char physics_model_point_to_path_curves_offset[(offsetof(s_physics_model_definition, point_to_path_curves) == 0x150) ? 1 : -1];

typedef char physics_phantom_type_block_index_offset[(offsetof(s_physics_model_material, phantom_type_block_index) == 8) ? 1 : -1];
typedef char physics_phantom_proxy_group_offset[(offsetof(s_physics_model_material, proxy_collision_group) == 10) ? 1 : -1];
typedef char physics_phantom_runtime_group_offset[(offsetof(s_physics_model_material, runtime_proxy_collision_group) == 11) ? 1 : -1];

#endif // PHYSICS_PHYSICS_MODEL_DEFINITION_TYPES_H
