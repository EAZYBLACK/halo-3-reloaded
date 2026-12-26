#ifndef SIMULATION_GAME_ENGINE_PLAYER_TYPES_H
#define SIMULATION_GAME_ENGINE_PLAYER_TYPES_H

#include "game/map_variant.h"
#include "math/real_math_types.h"

enum
{
    _simulation_game_engine_player_update_respawn_timer_and_dead_location_bit = 0,
    _simulation_game_engine_player_update_shield_traits_bit,
    _simulation_game_engine_player_update_weapon_traits_bit,
    _simulation_game_engine_player_update_movement_traits_bit,
    _simulation_game_engine_player_update_appearance_traits_bit,
    _simulation_game_engine_player_update_sensor_traits_bit,
    _simulation_game_engine_player_update_waypoint_action_bit,
    _simulation_game_engine_player_update_blocking_teleporter_bit,
    _simulation_game_engine_player_update_network_debug_bit,
    _simulation_game_engine_player_update_lives_remaining_bit,
    _simulation_game_engine_player_update_last_betrayer_bit,
    _simulation_game_engine_player_update_respawn_timer_bit,
    _simulation_game_engine_player_update_vehicle_entrance_ban_bit,
    _simulation_game_engine_player_update_active_in_game_bit,
    _simulation_game_engine_player_update_sitting_out_bit,
    _simulation_game_engine_player_update_desired_respawn_bit,
    _simulation_game_engine_player_update_player_control_aiming_bit
};

struct s_player_editor_request_event_data {
    unsigned int type;
    short requesting_player_absolute_index;
    long edit_object_id;
    real_point3d player_location;
    real_vector3d player_forward, player_up;
    real_point3d placement_location;
    real_vector3d placement_forward, placement_up;
    float throw_force;
    long selected_gametype;
    unsigned char minimum, maximum;
    bool player_in_edit_mode;
    s_variant_multiplayer_object_properties_definition object_properties;
};

extern "C" int simulation_game_engine_player_entity_definition_game_engine_get_player_index_by_gamestate_index(int gamestate_index);

#endif
