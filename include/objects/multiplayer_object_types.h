#ifndef OBJECTS_MULTIPLAYER_OBJECT_TYPES_H
#define OBJECTS_MULTIPLAYER_OBJECT_TYPES_H

#include <stddef.h>
#include "game/map_variant.h"
#include "math/matrix_math_types.h"
#include "tag_files/tag_types.h"

// Multiplayer object data uses twelve flag bits.
enum e_multiplayer_object_data_flags
{
    _only_visible_in_editor_bit = 0,
    _valid_initial_player_spawn_bit,
    _fixed_boundary_orientation_bit,
    _candy_monitor_should_ignore_bit,
    _use_opaque_boundary_shader_bit,
    _boundary_stops_projectiles_bit,
    _unique_spawn_bit,
    _not_initially_placed_bit,
    _active_goal_area_bit,
    _object_standing_in_teleporter_bit,
    _object_standing_in_teleporter_teleported_bit,
    _object_tracked_in_sandbox,
    k_multiplayer_object_data_flags_count
};

enum e_multiplayer_object_remapping_policy
{
    _object_remapping_default = 0,
    _object_remapping_do_not_replace,
    _object_remapping_only_replace,
    k_number_of_multiplayer_object_remapping_policies
};
enum e_teleporter_channel
{
    _channel_alpha = 0,
    _channel_bravo,
    _channel_charlie,
    _channel_delta,
    _channel_echo,
    _channel_foxtrot,
    _channel_golf,
    _channel_hotel,
    _channel_india,
    _channel_juliet,
    _channel_kilo,
    _channel_lima,
    _channel_mike,
    _channel_november,
    _channel_oscar,
    _channel_papa,
    _channel_quebec,
    _channel_romeo,
    _channel_sierra,
    _channel_tango,
    _channel_uniform,
    _channel_victor,
    _channel_whiskey,
    _channel_xray,
    _channel_yankee,
    _channel_zulu,
    k_teleporter_channel_count
};
enum e_game_engine_symmetric_placement
{
    _game_engine_disregard_symmetry_for_placement = 0,
    _game_engine_symmetric_placement,
    _game_engine_asymmetric_placement,
    k_number_of_game_engine_symmetric_placement_settings
};
enum e_teleporter_passability {
    _teleporter_disallow_players_bit = 0,
    _teleporter_allow_light_land_vehicles_bit = 1,
    _teleporter_allow_heavy_land_vehicles_bit = 2,
    _teleporter_allow_flying_vehicles_bit = 3,
    _teleporter_allow_projectiles_bit = 4,
    k_teleporter_passability_count = 5
};
enum e_multiplayer_object_spawn_timer_type
{
    _timer_starts_on_death = 0,
    _timer_starts_on_disturbance,
    k_number_of_multiplayer_object_spawn_timer_types
};
enum e_multiplayer_object_placement_spawn_flags
{
    _placement_unique_spawn_bit = 0,
    _placement_not_initially_placed_bit = 1
};

struct s_multiplayer_object_properties_definition;
struct s_scenario_multiplayer_object_properties;

struct s_multiplayer_object_properties
{
    c_flags_no_init<e_multiplayer_object_data_flags, short, 12> flags;
    c_enum<e_multiplayer_object_type, char, 0, 24> type;
    c_enum<e_multiplayer_object_boundary_shape, char, 0, 4> shape;
    c_enum<e_multiplayer_object_remapping_policy, char, 0, 3> remapping;
    c_enum<e_teleporter_channel, unsigned char, 0, 26> teleporter_channel;
    c_flags_no_init<e_teleporter_passability, unsigned char, 5> teleporter_passability;
    c_enum<e_game_engine_symmetric_placement, unsigned char, 0, 3> game_engine_symmetric_placement;
    c_flags_no_init<e_scenario_game_engine, unsigned short, 10> game_engine_placement_flags;
    c_enum<e_multiplayer_team_designator, unsigned short, 0, 9> team_designator;
    signed char spawn_order;
    unsigned char quota_minimum;
    signed char quota_maximum;
    c_enum<e_multiplayer_object_spawn_timer_type, char, 0, 2> spawn_timer_type;
    short spawn_time_seconds;
    unsigned short abandoned_time_seconds;
    float boundary_width_or_radius;
    float boundary_box_length;
    float boundary_positive_height;
    float boundary_negative_height;
    float respawn_weight;
    float respawn_weight_randomness;
    float flag_away_respawn_influencer_weight;
    float flag_at_home_respawn_influencer_weight;
    long boundary_center_marker_name;
    long spawned_object_marker_name;
    long spawned_object_definition_index;
    long boundary_material_name;
    long boundary_standard_shader_index;
    long boundary_opaque_shader_index;

    void initialize_from_object_definition_and_scenario_placement(long definition_index,
        const s_multiplayer_object_properties_definition *object_definition,
        const s_scenario_multiplayer_object_properties *placement_data);
    void validate_and_report(long definition_index);
};

typedef char multiplayer_object_respawn_weight_offset[(offsetof(s_multiplayer_object_properties, respawn_weight) == 0x24) ? 1 : -1];
typedef char multiplayer_object_spawn_adjustment_offset[(offsetof(s_multiplayer_object_properties, respawn_weight_randomness) == 0x28) ? 1 : -1];

struct s_multiplayer_object_properties_definition
{
    c_flags_no_init<e_scenario_game_engine, unsigned short, 10> game_engine_placement_flags;
    c_enum<e_multiplayer_object_type, char, 0, 24> type;
    c_flags_no_init<e_teleporter_passability, unsigned char, 5> teleporter_passability;
    c_flags_no_init<e_multiplayer_object_data_flags, short, 12> flags;
    c_enum<e_multiplayer_object_boundary_shape, char, 0, 4> shape;
    c_enum<e_multiplayer_object_spawn_timer_type, char, 0, 2> default_spawn_timer_type;
    short default_spawn_time_seconds;
    unsigned short default_abandoned_time_seconds;
    float boundary_width_or_radius;
    float boundary_box_length;
    float boundary_positive_height;
    float boundary_negative_height;
    float respawn_weight;
    float flag_away_respawn_weight;
    float flag_at_home_respawn_weight;
    long boundary_center_marker_name;
    long spawned_object_marker_name;
    s_tag_reference spawned_object_reference;
    long boundary_material_name;
    s_tag_reference boundary_standard_shader_reference;
    s_tag_reference boundary_opaque_shader_reference;
    s_tag_reference sphere_boundary_standard_shader_reference;
    s_tag_reference sphere_boundary_opaque_shader_reference;
    s_tag_reference cylinder_boundary_standard_shader_reference;
    s_tag_reference cylinder_boundary_opaque_shader_reference;
    s_tag_reference box_boundary_standard_shader_reference;
    s_tag_reference box_boundary_opaque_shader_reference;
};

struct s_scenario_multiplayer_object_properties
{
    e_game_engine_symmetric_placement game_engine_symmetric_placement;
    c_flags<e_scenario_game_engine, unsigned short, 10> game_engine_placement_flags;
    c_enum<e_multiplayer_team_designator, unsigned short, 0, 9> team_designator;
    signed char spawn_order;
    unsigned char quota_minimum;
    signed char quota_maximum;
    c_flags<e_multiplayer_object_placement_spawn_flags, char, 2> spawn_flags;
    short spawn_time_seconds;
    unsigned short abandoned_time_seconds;
    c_enum<e_multiplayer_object_remapping_policy, char, 0, 3> remapping;
    c_enum<e_multiplayer_object_boundary_shape, char, 0, 4> override_shape;
    c_enum<e_teleporter_channel, unsigned char, 0, 26> teleporter_channel;
    char spare_before_parent_name_index[3];
    short parent_object_name_index;
    long parent_marker_name;
    long child_marker_name;
    float override_boundary_width_or_radius;
    float override_boundary_box_length;
    float override_boundary_positive_height;
    float override_boundary_negative_height;
    float respawn_weight;
};

struct s_multiplayer_object_boundary_geometry_data
{
    long shape;
    long shader_definition_index;
    float width_or_radius;
    float box_length;
    float positive_height;
    float negative_height;
    real_matrix4x3 boundary_transform;
    float bounding_sphere_radius;
};

typedef char multiplayer_object_properties_size[(sizeof(s_multiplayer_object_properties) == 0x4c) ? 1 : -1];
typedef char multiplayer_object_properties_definition_size[(sizeof(s_multiplayer_object_properties_definition) == 0xc4) ? 1 : -1];
typedef char scenario_multiplayer_object_properties_size[(sizeof(s_scenario_multiplayer_object_properties) == 0x34) ? 1 : -1];
typedef char scenario_multiplayer_parent_name_offset[(offsetof(s_scenario_multiplayer_object_properties, parent_object_name_index) == 0x16) ? 1 : -1];
typedef char multiplayer_object_spawn_order_offset[(offsetof(s_multiplayer_object_properties, spawn_order) == 0xc) ? 1 : -1];
typedef char multiplayer_object_boundary_size[(sizeof(s_multiplayer_object_boundary_geometry_data) == 0x50) ? 1 : -1];
typedef char multiplayer_object_boundary_boundary_transform_offset[(offsetof(s_multiplayer_object_boundary_geometry_data, boundary_transform) == 0x18) ? 1 : -1];

#endif // OBJECTS_MULTIPLAYER_OBJECT_TYPES_H
