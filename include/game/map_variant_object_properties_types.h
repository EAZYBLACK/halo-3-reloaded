#ifndef GAME_MAP_VARIANT_OBJECT_PROPERTIES_TYPES_H
#define GAME_MAP_VARIANT_OBJECT_PROPERTIES_TYPES_H

#include <stddef.h>
#include "cseries/cseries_wrapped.h"

// values of s_variant_multiplayer_object_properties_definition::shared_storage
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

enum e_multiplayer_object_type
{
    _ordinary_object = 0,
    _weapon_object,
    _grenade_object,
    _projectile_object,
    _powerup_object,
    _equipment_object,
    _light_land_vehicle,
    _heavy_land_vehicle,
    _flying_vehicle,
    _teleporter_2way,
    _teleporter_sender,
    _teleporter_receiver,
    _player_spawn_location,
    _player_respawn_zone,
    _oddball_spawn_location,
    _ctf_flag_spawn_location,
    _target_spawn_location,
    _ctf_flag_return_area,
    _koth_hill_area,
    _infection_safe_area,
    _territory_area,
    _vip_influence_area,
    _vip_destination_zone,
    _juggernaut_destination_zone,
    k_multiplayer_object_type_count
};

enum e_scenario_game_engine
{
    _scenario_game_engine_type_ctf = 0,
    _scenario_game_engine_type_slayer,
    _scenario_game_engine_type_oddball,
    _scenario_game_engine_type_king,
    _scenario_game_engine_type_juggernaut,
    _scenario_game_engine_type_territories,
    _scenario_game_engine_type_assault,
    _scenario_game_engine_type_vip,
    _scenario_game_engine_type_infection,
    _scenario_game_engine_type_target_training,
    k_scenario_game_engine_type_count
};
const unsigned long k_all_scenario_game_engine_types = (1 << k_scenario_game_engine_type_count) - 1;

enum e_variant_placement_flags {
    _map_variant_unique_spawn_bit = 0,
    _map_variant_not_initially_placed_bit = 1,
    _map_variant_symmetric_placement = 2,
    _map_variant_asymmetric_placement = 3,
    k_number_of_map_variant_placement_flags = 6
};
enum e_variant_team_designator
{
    _map_variant_team_designator_defender = 0,
    _map_variant_team_designator_attacker,
    _map_variant_team_designator_third_party,
    _map_variant_team_designator_fourth_party,
    _map_variant_team_designator_fifth_party,
    _map_variant_team_designator_sixth_party,
    _map_variant_team_designator_seventh_party,
    _map_variant_team_designator_eigth_party,
    _map_variant_team_designator_neutral,
    _map_variant_team_designator_invalid,
    k_map_variant_team_designator_count
};

enum e_multiplayer_object_boundary_shape {
    _shape_unused = 0,
    _shape_sphere = 1,
    _shape_cylinder = 2,
    _shape_box = 3,
    k_multiplayer_object_boundary_count = 4
};
struct s_variant_multiplayer_object_properties_definition {
    s_variant_multiplayer_object_properties_definition() { initialize_to_default(); }
    void initialize_to_default() {
        game_engine_flags.clear();
        flags.clear();
        flags.set(_map_variant_asymmetric_placement, true);
        flags.set(_map_variant_symmetric_placement, true);
        shape = _shape_unused;
        spawn_time_in_seconds = 0;
        boundary_negative_height = 0.0f;
        boundary_positive_height = 0.0f;
        boundary_box_length = 0.0f;
        boundary_width_or_radius = 0.0f;
        shared_storage = _channel_alpha;
        team_affiliation = _map_variant_team_designator_invalid;
        cached_object_type = _ordinary_object;
    }

    c_flags<e_scenario_game_engine, unsigned short, k_scenario_game_engine_type_count> game_engine_flags;
    c_flags<e_variant_placement_flags, unsigned char, k_number_of_map_variant_placement_flags> flags;
    c_enum<e_variant_team_designator, unsigned char, 0, k_map_variant_team_designator_count> team_affiliation;
    unsigned char shared_storage;
    unsigned char spawn_time_in_seconds;
    char cached_object_type;                    // signed teleporter channel; known values include 14, 18, 19, 20, 23
    c_enum<e_multiplayer_object_boundary_shape, char, 0, k_multiplayer_object_boundary_count> shape;
    float boundary_width_or_radius;
    float boundary_box_length;
    float boundary_positive_height;
    float boundary_negative_height;
};

typedef char variant_multiplayer_properties_size[(sizeof(s_variant_multiplayer_object_properties_definition) == 0x18) ? 1 : -1];
typedef char variant_multiplayer_properties_channel_offset[(offsetof(s_variant_multiplayer_object_properties_definition, cached_object_type) == 6) ? 1 : -1];
typedef char variant_multiplayer_properties_boundary_offset[(offsetof(s_variant_multiplayer_object_properties_definition, boundary_width_or_radius) == 8) ? 1 : -1];

#endif // GAME_MAP_VARIANT_OBJECT_PROPERTIES_TYPES_H
