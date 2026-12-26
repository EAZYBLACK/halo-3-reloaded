#ifndef OBJECTS_OBJECT_DATUM_H
#define OBJECTS_OBJECT_DATUM_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "cseries/cseries_wrapped.h"
#include "memory/static_arrays_flags.h"
#include "objects/object_reference_types.h"
#include "objects/object_types.h"
#include "objects/object_flags.h"
#include "objects/object_damage_flags.h"
#include "tag_files/tag_types.h"

enum e_object_recycling_flags;

// bits of object_datum::ai_flags
enum e_object_ai_flags
{
    _object_ai_investigated_bit = 0,
    _object_ai_perceived_bit,
    _object_ai_non_flight_blocking_bit
};

// bits of object_datum::inhibited_flags
enum e_object_inhibited_flags
{
    _object_melee_attack_inhibited_bit = 0,
    _object_ranged_attack_inhibited_bit,
    _object_walking_inhibited_bit,
    _object_hold_weapon_inhibited_bit
};

// bits of object_datum::simulation_flags
enum e_object_simulation_flags
{
    _object_simulation_requires_interpolation_bit = 0,
    _object_simulation_multiplayer_cinematic_object_bit,
    _object_simulation_is_respawned_object,
    _object_simulation_has_used_death_grenade_bit
};

// bits of object_datum::recycling_flags
enum e_object_recycling_flags
{
    _object_recycling_ignore = 0,
    _object_recycling_candidate,
    _object_recycling_active_candidate,
    _object_recycling_filtered,
    _object_recycling_filter_waiting,
    _object_recycling_filter_visible
};

// Base object state shared by all object types.
struct object_datum {
    union {
        datum_index definition_index;
        long definition;
    };
    union {
        unsigned long flags;
        unsigned long object_flags;
        unsigned char flags_bytes[4];
        c_flags_no_init<e_object_data_flags, volatile unsigned long, 32> m_object_flags;
        c_flags_no_init<e_object_data_flags, unsigned long, 32> flag_bits;
    };
    datum_index next_object_index;
    datum_index first_child_object_index;
    union {
        datum_index parent_object_index;
        long parent;
    };
    char parent_node_index;
    unsigned char inhibited_flags;
    short scenario_datum_index;
    short map_variant_index;
    short pad1a;
    s_location location;
    real_point3d bounding_sphere_center;
    float bounding_sphere_radius;
    real_point3d attached_bounds_center;
    float attached_bounds_radius;
    real_point3d dynamic_light_bounding_sphere_center;
    float dynamic_light_bounding_sphere_radius;
    long first_cluster_reference_index;
    real_point3d relative_position;
    real_vector3d forward;
    real_vector3d up;
    real_vector3d translational_velocity;
    real_vector3d angular_velocity;
    float scale;
    union {
        c_object_identifier object_identifier;
        c_object_identifier identifier;
        c_object_identifier parent_object_identifier;
        struct {
            long identifier_unique_id;
            short identifier_origin_bsp_index;
            union {
                signed char identifier_type;
                signed char object_type;
                signed char type;
            };
            signed char identifier_source;
        };
    };
    short name_index;
    char bsp_placement_policy;
    union {
        char keyframed_object_collision_damage_ticks_signed;
        unsigned char keyframed_object_collision_damage_ticks;
    };
    union {
        datum_index havok_component_index;
        long havok_component;
        long component_index;
        long component;
    };
    long local_physics_space_object_index;
    long last_motion_time;                                  // crate_update: last tick the object was not at rest
    union {
        unsigned long physics_flags;
        c_flags_no_init<e_object_physics_flags, unsigned long, 19> m_physics_flags;
    };
    unsigned char high_frequency_physics_deactivation_count;
    unsigned char low_frequency_physics_deactivation_count;
    unsigned char phantom_power_scale;
    unsigned char phantom_speed_scale;
    short in_water_ticks;
    unsigned char inertia_tensor_scale;
    union {
        unsigned char collision_damage_armor_scale;
        unsigned char collision_damage_scale;
    };
    short environment_interpenetration_ticks;
    signed char variant_index;
    unsigned char ai_flags;
    unsigned long melee_damage_unique_identifier;
    s_damage_owner damage_owner;
    short structure_bsp_fake_lightprobe_block_index;
    short padce;
    datum_index gamestate_index;
    short owner_team_index;
    unsigned char simulation_flags;
    signed char child_variant_index;
    long simulation_last_position_time;
    real_point3d simulation_last_position;
    datum_index first_widget_index;
    unsigned short destroyed_constraints;
    unsigned short loosened_constraints;
    float maximum_body_vitality;
    float maximum_shield_vitality;
    float body_vitality;
    float shield_vitality;
    float current_shield_damage;
    float current_body_damage;
    float recent_shield_damage;
    float recent_body_damage;
    union {
        short shield_stun_ticks;
        unsigned short shield_stun_ticks_unsigned;
    };
    short body_stun_ticks;
    union {
        unsigned long damage_flags;
        unsigned short damage_flags_words[2];
        c_flags_no_init<e_object_damage_flags, unsigned long, 32> m_damage_flags;
    };
    union {
        char shield_damage_decay_timer_signed;
        unsigned char shield_damage_decay_timer;
        signed char shield_decay_timer;
    };
    union {
        char body_damage_decay_timer_signed;
        unsigned char body_damage_decay_timer;
    };
    union {
        unsigned char recycling_flags;
        c_flags_no_init<e_object_recycling_flags, unsigned char, 6> m_recycling_flags;
    };
    char pad11b;
    datum_index next_recycling_object_index;
    long recycling_time;
    long parent_recycling_group;
    long next_recycling_group_member;
    // Tracks the object type parts whose datum_new has run and delete_proc has not.
    c_static_flags_no_init<16> types_created;
    short pad130;
    object_header_block_reference original_node_orientations;
    object_header_block_reference node_orientations;
    union {
        object_header_block_reference node_matrices;
        object_header_block_reference nodes;
        struct {
            short node_matrices_size;
            short node_matrices_offset;
        };
    };
    union {
        object_header_block_reference region_information;
        object_header_block_reference regions;
        struct {
            short region_information_size;
            short region_information_offset;
        };
    };
    object_header_block_reference attachments;
    union {
        object_header_block_reference damage_sections;
        struct {
            short damage_section_bytes;
            short damage_section_offset;
        };
    };
    object_header_block_reference change_colors;
    object_header_block_reference animation;
    union {
        object_header_block_reference multiplayer;
        struct {
            short multiplayer_properties_size;
            short multiplayer_data_offset;
        };
    };
    long air_probe_index;
    long stock_probe_index;
};

typedef char object_keyframed_contact_offset[(offsetof(object_datum, keyframed_object_collision_damage_ticks) == 0x9f) ? 1 : -1];
typedef char object_collision_damage_scale_offset[(offsetof(object_datum, collision_damage_scale) == 0xb7) ? 1 : -1];
typedef char object_environment_contact_offset[(offsetof(object_datum, environment_interpenetration_ticks) == 0xb8) ? 1 : -1];
typedef char object_cinematic_object_offset[(offsetof(object_datum, air_probe_index) == 0x158) ? 1 : -1];
typedef object_datum _object_datum;
typedef object_datum s_object_datum;

// bits of s_object_header::flags
enum e_object_header_flags
{
    _object_header_active_bit = 0,
    _object_header_awake_bit,
    _object_header_requires_motion_bit,
    _object_header_post_update_bit,
    _object_header_being_deleted_bit,
    _object_header_do_not_update_bit,
    _object_header_connected_to_map_bit,
    _object_header_child_bit
};

// Object header entries in object_header_data.
struct s_object_header {
    short identifier;
    unsigned char flags;
    unsigned char object_type;
    union {
        long pad4;
        struct {
            short cluster_index;
            short data_size;
        };
        s_cluster_reference cluster_reference;
    };
    union {
        long datum_offset;
        long pad8;
        int handle;
    };
    union {
        TAG_POINTER(object_datum) datum;
        TAG_POINTER(object_datum) object;
    };
};
typedef s_object_header object_header_datum;
typedef s_object_header s_object_header_datum;

typedef char object_dynamic_light_layout_1[(offsetof(object_datum, dynamic_light_bounding_sphere_center) == 0x40) ? 1 : -1];
typedef char object_dynamic_light_layout_2[(offsetof(object_datum, dynamic_light_bounding_sphere_radius) == 0x4c) ? 1 : -1];

typedef char obj_datum_size_datum[(sizeof(object_datum) == 0x160) ? 1 : -1];
typedef char obj_datum_offset_melee_damage_unique_identifier[(offsetof(object_datum, melee_damage_unique_identifier) == 0xbc) ? 1 : -1];
typedef char obj_datum_offset_damage_flags_words[(offsetof(object_datum, damage_flags_words) == 0x114) ? 1 : -1];
typedef char obj_datum_offset_shield_damage_decay_timer[(offsetof(object_datum, shield_damage_decay_timer) == 0x118) ? 1 : -1];
typedef char obj_datum_offset_body_damage_decay_timer[(offsetof(object_datum, body_damage_decay_timer) == 0x119) ? 1 : -1];
typedef char obj_datum_size_header[(sizeof(void *) != 4 || ((sizeof(s_object_header) == 16) )) ? 1 : -1];
typedef char obj_datum_offset_next_object_index[(offsetof(object_datum, next_object_index) == 0x08) ? 1 : -1];
typedef char obj_datum_offset_first_child_object_index[(offsetof(object_datum, first_child_object_index) == 0x0c) ? 1 : -1];
typedef char obj_datum_offset_parent_node_index[(offsetof(object_datum, parent_node_index) == 0x14) ? 1 : -1];
typedef char obj_datum_offset_scenario_datum_index[(offsetof(object_datum, scenario_datum_index) == 0x16) ? 1 : -1];
typedef char obj_datum_offset_map_variant_index[(offsetof(object_datum, map_variant_index) == 0x18) ? 1 : -1];
typedef char obj_datum_offset_location[(offsetof(object_datum, location) == 0x1c) ? 1 : -1];
typedef char obj_datum_offset_object_identifier[(offsetof(object_datum, object_identifier) == 0x94) ? 1 : -1];
typedef char obj_datum_offset_identifier_type[(offsetof(object_datum, identifier_type) == 0x9a) ? 1 : -1];
typedef char obj_datum_offset_physics_flags[(offsetof(object_datum, m_physics_flags) == 0xac) ? 1 : -1];
typedef char obj_datum_offset_types_created[(offsetof(object_datum, types_created) == 0x12c) ? 1 : -1];
typedef char obj_datum_offset_inertia_tensor_scale[(offsetof(object_datum, inertia_tensor_scale) == 0xb6) ? 1 : -1];
typedef char obj_header_offset_object_type[(offsetof(s_object_header, object_type) == 0x03) ? 1 : -1];
typedef char obj_header_offset_datum[(sizeof(void *) != 4 || ((offsetof(s_object_header, datum) == 0x0c) )) ? 1 : -1];

typedef char object_datum_offset_recent_shield_damage[(offsetof(object_datum, recent_shield_damage) == 0x108) ? 1 : -1];
typedef char object_datum_offset_recent_body_damage[(offsetof(object_datum, recent_body_damage) == 0x10c) ? 1 : -1];

typedef char object_datum_simulation_last_position_offset[(offsetof(object_datum, simulation_last_position) == 0xdc) ? 1 : -1];

#endif // OBJECTS_OBJECT_DATUM_H
