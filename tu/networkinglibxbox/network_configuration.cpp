// networkinglibxbox/network_configuration.obj: from the records 0x8f698 0x2114b0 0x3a5518 0x3a6238 0x3a6498 0x3a6578 0x3a68f8 0x3a6ac8 0x3a7200 0x4f32b8 0x4f3360 0x4f33a0
// @flags /TP /O2 /Oc
#include "cseries/cseries_unicode.h"
// @address 0xa47f8 ?append_print@?$c_static_string@$0BAA@@@QAAPADPBDZZ
// @tu0-address 0x2114b0 network_configuration_get_player_class
// @address 0x3bcec8 ?network_configuration_initialize_observer_constants@@YAXXZ
// @address 0x3bd600 network_configuration_try_and_get_data
// @address 0x50d180 parse_xml_lobby_film_max_players
// @address 0x50d228 parse_xml_lobby_forge_max_players
// @address 0x50d268 parse_xml_lobby_coop_max_players
// @address 0x3bc630 ?network_configuration_initialize_simulation_event_constants@@YAXXZ
// @tu0-address 0x3a6498 ?network_configuration_initialize_simulation_entity_creation_constants@@YAXXZ
// @address 0x3bccf8 ?network_configuration_initialize_simulation_constants@@YAXXZ
#include "cseries/crt_xdk.h"
#include "math/real_math_types.h"
#include "memory/static_arrays.h"
#include "networking/network_configuration.h"
#include "main/player_profile_summary_types.h"


#include "networking/network_configuration_types.h"
#include "networking/tools/network_blf.h"



#include "networking/network_configuration_globals.h"
// @address 0x7be270 g_network_configuration_state
// Other compilers only: the Xbox link takes this object's constant-initialized .data words and its initializer from the image.
#if !defined(_XBOX) || defined(__clang__)
s_network_configuration_state g_network_configuration_state;
#endif
#include "networking/network_configuration_dependencies.h"
// @address 0x11fd830 g_network_configuration_update_version
long g_network_configuration_update_version;




#include "networking/tools/blf_authentication_types.h"

// @address 0x3c3e70 ?network_blf_buffer_reader_find_chunk@@YAPAXPBDKJFW4e_blf_file_authentication_type@@PAK@Z

#include "networking/logic/storage/network_http_buffer_downloader.h"


#include "networking/simulation/simulation_event_configuration.h"
#include "simulation/simulation_queue_event_types.h"
#include <string.h>
#include "networking/online/online_url.h"
#include "networking/logic/storage/network_http_buffer_url_api.h"
#include "networking/logic/storage/network_http_buffer_url.h"

// @address 0x59534 k_projectile_attached_minimum_relevance
const float k_projectile_attached_minimum_relevance = 0.27f;

// @address 0x5953c k_player_respawn_request_relevance
const float k_player_respawn_request_relevance = 0.61f;

// @address 0x8298b0 ?g_network_configuration@@3Us_network_configuration@@A
#if !defined(_XBOX) || defined(__clang__)
// Other compilers only: the Xbox link takes this object from the image (absolute 0x8087a8).
s_network_configuration g_network_configuration;
#endif



// 0x3a6238
void network_configuration_initialize_simulation_event_constants(void)
{
    s_simulation_event_relevance_entry *events = g_network_configuration.simulation_events;
    events[_simulation_event_type_game_engine_request_boot_player].constant_priority = 0.9f;
    events[_simulation_event_type_game_engine_request_boot_player].cancel_timer_milliseconds = 10000;
    events[_simulation_event_type_weapon_pickup].constant_priority = 0.75f;
    events[_simulation_event_type_weapon_pickup].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_unit_equipment_use].constant_priority = 0.75f;
    events[_simulation_event_type_unit_equipment_use].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_unit_equipment_pickup].constant_priority = 0.75f;
    events[_simulation_event_type_unit_equipment_pickup].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_unit_enter_vehicle].constant_priority = 0.75f;
    events[_simulation_event_type_unit_enter_vehicle].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_device_touch].constant_priority = 0.75f;
    events[_simulation_event_type_device_touch].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_player_editor_request].constant_priority = 0.7f;
    events[_simulation_event_type_player_editor_request].cancel_timer_milliseconds = -1;
    events[_simulation_event_type_weapon_put_away].constant_priority = 0.7f;
    events[_simulation_event_type_weapon_put_away].cancel_timer_milliseconds = -1;
    events[_simulation_event_type_weapon_drop].constant_priority = 0.7f;
    events[_simulation_event_type_weapon_drop].cancel_timer_milliseconds = -1;
    events[_simulation_event_type_unit_throw_release].constant_priority = 0.68f;
    events[_simulation_event_type_unit_throw_release].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_projectile_supercombine_request].constant_priority = 0.65f;
    events[_simulation_event_type_projectile_supercombine_request].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_player_respawn_request].constant_priority = k_player_respawn_request_relevance;
    events[_simulation_event_type_player_respawn_request].cancel_timer_milliseconds = 10000;
    events[_simulation_event_type_unit_melee_damage].constant_priority = 0.6f;
    events[_simulation_event_type_unit_melee_damage].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_unit_melee_clang].constant_priority = 0.6f;
    events[_simulation_event_type_unit_melee_clang].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_vehicle_flip].constant_priority = 0.6f;
    events[_simulation_event_type_vehicle_flip].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_vehicle_trick].constant_priority = 0.35f;
    events[_simulation_event_type_vehicle_trick].cancel_timer_milliseconds = 5000;
    events[32].constant_priority = 0.3f;
    events[32].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_weapon_fire].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_weapon_fire].cancel_timer_milliseconds = 1500;
    events[_simulation_event_type_weapon_fire].minimum_priority = 0.51f;
    events[_simulation_event_type_unit_melee_initiate].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_weapon_fire].maximum_priority = 0.75f;
    events[_simulation_event_type_unit_exit_vehicle].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_unit_melee_initiate].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_unit_throw_initiate].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_unit_melee_initiate].minimum_priority = 0.5f;
    events[_simulation_event_type_weapon_reload].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_unit_melee_initiate].maximum_priority = 0.75f;
    events[_simulation_event_type_projectile_attached].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_unit_exit_vehicle].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_damage_aftermath].cancel_timer_milliseconds = 3000;
    events[_simulation_event_type_unit_exit_vehicle].minimum_priority = 0.5f;
    events[_simulation_event_type_weapon_effect].cancel_timer_milliseconds = 1000;
    events[_simulation_event_type_unit_exit_vehicle].maximum_priority = 0.75f;
    events[_simulation_event_type_unit_board_vehicle].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_unit_throw_initiate].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_game_engine].cancel_timer_milliseconds = 3000;
    events[_simulation_event_type_unit_throw_initiate].minimum_priority = 0.5f;
    events[_simulation_event_type_weapon_empty_click].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_unit_throw_initiate].maximum_priority = 0.75f;
    events[_simulation_event_type_weapon_reload].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_weapon_reload].minimum_priority = 0.3f;
    events[_simulation_event_type_weapon_reload].maximum_priority = 0.7f;
    events[_simulation_event_type_projectile_attached].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_projectile_attached].minimum_priority = k_projectile_attached_minimum_relevance;
    events[_simulation_event_type_projectile_attached].maximum_priority = 0.73f;
    events[_simulation_event_type_damage_aftermath].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_damage_aftermath].minimum_priority = 0.25f;
    events[_simulation_event_type_damage_aftermath].maximum_priority = 0.73f;
    events[_simulation_event_type_weapon_effect].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_weapon_effect].minimum_priority = 0.2f;
    events[_simulation_event_type_weapon_effect].maximum_priority = 0.7f;
    events[_simulation_event_type_unit_board_vehicle].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_unit_board_vehicle].minimum_priority = 0.2f;
    events[_simulation_event_type_unit_board_vehicle].maximum_priority = 0.73f;
    events[_simulation_event_type_game_engine].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_game_engine].minimum_priority = 0.16f;
    events[_simulation_event_type_game_engine].maximum_priority = 0.73f;
    events[_simulation_event_type_weapon_empty_click].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_weapon_empty_click].minimum_priority = 0.15f;
    events[_simulation_event_type_weapon_empty_click].maximum_priority = 0.73f;
    events[_simulation_event_type_unit_pickup].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_unit_pickup].minimum_priority = 0.15f;
    events[_simulation_event_type_unit_pickup].maximum_priority = 0.73f;
    events[_simulation_event_type_unit_pickup].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_damage_section_response].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_damage_section_response].minimum_priority = 0.1f;
    events[_simulation_event_type_damage_section_response].cancel_timer_milliseconds = 3000;
    events[_simulation_event_type_damage_section_response].maximum_priority = 0.73f;
    events[_simulation_event_type_breakable_surface_damage].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_breakable_surface_damage].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_projectile_effect].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_breakable_surface_damage].minimum_priority = 0.1f;
    events[_simulation_event_type_projectile_impact_effect].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_breakable_surface_damage].maximum_priority = 0.73f;
    events[_simulation_event_type_projectile_object_impact_effect].cancel_timer_milliseconds = 5000;
    events[_simulation_event_type_projectile_effect].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_projectile_effect].minimum_priority = 0.1f;
    events[_simulation_event_type_projectile_effect].maximum_priority = 0.73f;
    events[_simulation_event_type_projectile_impact_effect].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_projectile_impact_effect].minimum_priority = 0.1f;
    events[_simulation_event_type_projectile_impact_effect].maximum_priority = 0.73f;
    events[_simulation_event_type_projectile_object_impact_effect].zero_relevance_distance = 100.0f;
    events[_simulation_event_type_projectile_object_impact_effect].minimum_priority = 0.1f;
    events[_simulation_event_type_projectile_object_impact_effect].maximum_priority = 0.73f;
}

// 0x3a6498
void network_configuration_initialize_simulation_entity_creation_constants(void)
{
    float base_priority = 0.7f;
    for (long entity_index = 0; entity_index <= 9; ++entity_index)
    {
        g_network_configuration.simulation_entities[entity_index].creation_configuration.constant_priority = base_priority;
    }
    g_network_configuration.simulation_entities[11].creation_configuration.constant_priority = base_priority;
    g_network_configuration.simulation_entities[10].creation_configuration.creation_minimum_priority = 0.5f;
    g_network_configuration.simulation_entities[10].creation_configuration.creation_maximum_priority = 0.8f;
    g_network_configuration.simulation_entities[10].creation_configuration.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.simulation_entities[14].creation_configuration.creation_minimum_priority = 0.5f;
    g_network_configuration.simulation_entities[14].creation_configuration.creation_maximum_priority = 0.8f;
    g_network_configuration.simulation_entities[14].creation_configuration.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.simulation_entities[19].creation_configuration.creation_minimum_priority = 0.4f;
    g_network_configuration.simulation_entities[19].creation_configuration.creation_maximum_priority = 0.8f;
    g_network_configuration.simulation_entities[19].creation_configuration.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.simulation_entities[18].creation_configuration.creation_minimum_priority = 0.35f;
    g_network_configuration.simulation_entities[18].creation_configuration.creation_maximum_priority = 0.8f;
    g_network_configuration.simulation_entities[18].creation_configuration.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.simulation_entities[20].creation_configuration.creation_minimum_priority = 0.1f;
    g_network_configuration.simulation_entities[20].creation_configuration.creation_maximum_priority = 0.8f;
    g_network_configuration.simulation_entities[20].creation_configuration.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.simulation_entities[15].creation_configuration.creation_minimum_priority = 0.1f;
    g_network_configuration.simulation_entities[15].creation_configuration.creation_maximum_priority = base_priority;
    g_network_configuration.simulation_entities[15].creation_configuration.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.simulation_entities[16].creation_configuration.creation_minimum_priority = 0.1f;
    g_network_configuration.simulation_entities[16].creation_configuration.creation_maximum_priority = base_priority;
    g_network_configuration.simulation_entities[16].creation_configuration.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.simulation_entities[21].creation_configuration.creation_minimum_priority = 0.1f;
    g_network_configuration.simulation_entities[21].creation_configuration.creation_maximum_priority = 0.65f;
    g_network_configuration.simulation_entities[21].creation_configuration.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.simulation_entities[12].creation_configuration.creation_minimum_priority = 0.1f;
    g_network_configuration.simulation_entities[12].creation_configuration.creation_maximum_priority = 0.65f;
    g_network_configuration.simulation_entities[12].creation_configuration.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.simulation_entities[13].creation_configuration.creation_minimum_priority = 0.1f;
    g_network_configuration.simulation_entities[13].creation_configuration.creation_maximum_priority = 0.65f;
    g_network_configuration.simulation_entities[13].creation_configuration.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.simulation_entities[17].creation_configuration.creation_minimum_priority = 0.1f;
    g_network_configuration.simulation_entities[17].creation_configuration.creation_maximum_priority = 0.6f;
    g_network_configuration.simulation_entities[17].creation_configuration.creation_zero_relevance_distance = 100.0f;
    return;
}

static __forceinline void simulation_entity_update_initialize_defaults(s_network_configuration *updates)
{
    for (long i = 0; i <= 9; i++) {
        updates->simulation_entities[i].update_configuration.relevance.upper = 1.0f;
        updates->simulation_entities[i].update_configuration.relevance.lower = 0.6f;
        updates->simulation_entities[i].update_configuration.minimum_period = 0;
        updates->simulation_entities[i].update_configuration.maximum_period = 1000;
        updates->simulation_entities[i].update_configuration.normal_maximum_priority = 0.2f;
        updates->simulation_entities[i].update_configuration.delayed_time_threshold = 1000;
        updates->simulation_entities[i].update_configuration.normal_minimum_priority = 0.05f;
        updates->simulation_entities[i].update_configuration.delayed_maximum_priority = 0.67f;
        updates->simulation_entities[i].update_configuration.delayed_minimum_priority = 0.2f;
        updates->simulation_entities[i].update_configuration.maximum_priority = 0.8f;
        updates->simulation_entities[i].update_configuration.zero_relevance_distance = 100.0f;
    }
}
// @address 0x3bc978 ?network_configuration_initialize_simulation_entity_update_constants@@YAXXZ
void network_configuration_initialize_simulation_entity_update_constants()
{
    s_network_configuration *updates = &g_network_configuration;
    simulation_entity_update_initialize_defaults(updates);
    updates->simulation_entities[11].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[11].update_configuration.relevance.lower = 0.6f;
    updates->simulation_entities[11].update_configuration.minimum_period = 0;
    updates->simulation_entities[11].update_configuration.maximum_period = 1000;
    updates->simulation_entities[11].update_configuration.normal_maximum_priority = 0.2f;
    updates->simulation_entities[11].update_configuration.normal_minimum_priority = 0.1f;
    updates->simulation_entities[11].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[11].update_configuration.delayed_maximum_priority = 0.67f;
    updates->simulation_entities[10].update_configuration.minimum_period = 0;
    updates->simulation_entities[11].update_configuration.delayed_minimum_priority = 0.35f;
    updates->simulation_entities[10].update_configuration.maximum_period = 1000;
    updates->simulation_entities[11].update_configuration.maximum_priority = 0.8f;
    updates->simulation_entities[10].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[11].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[14].update_configuration.minimum_period = 0;
    updates->simulation_entities[10].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[14].update_configuration.maximum_period = 800;
    updates->simulation_entities[10].update_configuration.relevance.lower = 0.6f;
    updates->simulation_entities[14].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[10].update_configuration.normal_maximum_priority = 0.2f;
    updates->simulation_entities[18].update_configuration.minimum_period = 0;
    updates->simulation_entities[10].update_configuration.normal_minimum_priority = 0.1f;
    updates->simulation_entities[18].update_configuration.maximum_period = 800;
    updates->simulation_entities[10].update_configuration.delayed_maximum_priority = 0.67f;
    updates->simulation_entities[18].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[10].update_configuration.delayed_minimum_priority = 0.35f;
    updates->simulation_entities[19].update_configuration.minimum_period = 0;
    updates->simulation_entities[10].update_configuration.maximum_priority = 0.8f;
    updates->simulation_entities[19].update_configuration.maximum_period = 500;
    updates->simulation_entities[10].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[19].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[14].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[21].update_configuration.minimum_period = 200;
    updates->simulation_entities[14].update_configuration.relevance.lower = 0.6f;
    updates->simulation_entities[21].update_configuration.maximum_period = 1000;
    updates->simulation_entities[14].update_configuration.normal_maximum_priority = 0.55f;
    updates->simulation_entities[21].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[14].update_configuration.normal_minimum_priority = 0.32f;
    updates->simulation_entities[20].update_configuration.minimum_period = 200;
    updates->simulation_entities[14].update_configuration.delayed_maximum_priority = 0.7f;
    updates->simulation_entities[20].update_configuration.maximum_period = 1000;
    updates->simulation_entities[14].update_configuration.delayed_minimum_priority = 0.55f;
    updates->simulation_entities[20].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[14].update_configuration.maximum_priority = 0.83f;
    updates->simulation_entities[14].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[14].update_configuration.player_priority = 0.9f;
    updates->simulation_entities[14].update_configuration.dead_priority = 0.9f;
    updates->simulation_entities[18].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[18].update_configuration.relevance.lower = 0.6f;
    updates->simulation_entities[18].update_configuration.normal_maximum_priority = 0.55f;
    updates->simulation_entities[18].update_configuration.normal_minimum_priority = 0.25f;
    updates->simulation_entities[18].update_configuration.delayed_maximum_priority = 0.7f;
    updates->simulation_entities[18].update_configuration.delayed_minimum_priority = 0.55f;
    updates->simulation_entities[18].update_configuration.maximum_priority = 0.83f;
    updates->simulation_entities[18].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[18].update_configuration.in_motion_by_unit = 0.1f;
    updates->simulation_entities[19].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[19].update_configuration.relevance.lower = 0.6f;
    updates->simulation_entities[19].update_configuration.normal_maximum_priority = 0.6f;
    updates->simulation_entities[19].update_configuration.normal_minimum_priority = 0.3f;
    updates->simulation_entities[19].update_configuration.delayed_maximum_priority = 0.73f;
    updates->simulation_entities[19].update_configuration.delayed_minimum_priority = 0.6f;
    updates->simulation_entities[19].update_configuration.maximum_priority = 0.82f;
    updates->simulation_entities[19].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[21].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[21].update_configuration.relevance.lower = 0.8f;
    updates->simulation_entities[21].update_configuration.normal_maximum_priority = 0.23f;
    updates->simulation_entities[21].update_configuration.normal_minimum_priority = 0.13f;
    updates->simulation_entities[21].update_configuration.delayed_maximum_priority = 0.67f;
    updates->simulation_entities[21].update_configuration.delayed_minimum_priority = 0.23f;
    updates->simulation_entities[21].update_configuration.maximum_priority = 0.8f;
    updates->simulation_entities[21].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[20].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[20].update_configuration.relevance.lower = 0.8f;
    updates->simulation_entities[20].update_configuration.normal_maximum_priority = 0.23f;
    updates->simulation_entities[20].update_configuration.normal_minimum_priority = 0.1f;
    updates->simulation_entities[20].update_configuration.delayed_maximum_priority = 0.72f;
    updates->simulation_entities[20].update_configuration.delayed_minimum_priority = 0.2f;
    updates->simulation_entities[20].update_configuration.maximum_priority = 0.82f;
    updates->simulation_entities[20].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[15].update_configuration.minimum_period = 200;
    updates->simulation_entities[15].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[15].update_configuration.maximum_period = 1000;
    updates->simulation_entities[15].update_configuration.relevance.lower = 0.8f;
    updates->simulation_entities[15].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[15].update_configuration.normal_maximum_priority = 0.23f;
    updates->simulation_entities[16].update_configuration.minimum_period = 200;
    updates->simulation_entities[15].update_configuration.normal_minimum_priority = 0.1f;
    updates->simulation_entities[16].update_configuration.maximum_period = 1000;
    updates->simulation_entities[15].update_configuration.delayed_maximum_priority = 0.67f;
    updates->simulation_entities[16].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[15].update_configuration.delayed_minimum_priority = 0.3f;
    updates->simulation_entities[12].update_configuration.minimum_period = 0;
    updates->simulation_entities[15].update_configuration.maximum_priority = 0.82f;
    updates->simulation_entities[12].update_configuration.maximum_period = 1000;
    updates->simulation_entities[15].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[12].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[16].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[13].update_configuration.minimum_period = 200;
    updates->simulation_entities[16].update_configuration.relevance.lower = 0.8f;
    updates->simulation_entities[13].update_configuration.maximum_period = 1000;
    updates->simulation_entities[16].update_configuration.normal_maximum_priority = 0.23f;
    updates->simulation_entities[13].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[16].update_configuration.normal_minimum_priority = 0.1f;
    updates->simulation_entities[17].update_configuration.minimum_period = 200;
    updates->simulation_entities[16].update_configuration.delayed_maximum_priority = 0.67f;
    updates->simulation_entities[17].update_configuration.maximum_period = 1000;
    updates->simulation_entities[16].update_configuration.delayed_minimum_priority = 0.3f;
    updates->simulation_entities[17].update_configuration.delayed_time_threshold = 1000;
    updates->simulation_entities[16].update_configuration.maximum_priority = 0.82f;
    updates->simulation_entities[16].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[12].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[12].update_configuration.relevance.lower = 0.6f;
    updates->simulation_entities[12].update_configuration.normal_maximum_priority = 0.2f;
    updates->simulation_entities[12].update_configuration.normal_minimum_priority = 0.05f;
    updates->simulation_entities[12].update_configuration.delayed_maximum_priority = 0.63f;
    updates->simulation_entities[12].update_configuration.delayed_minimum_priority = 0.2f;
    updates->simulation_entities[12].update_configuration.maximum_priority = 0.8f;
    updates->simulation_entities[12].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[13].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[13].update_configuration.relevance.lower = 0.8f;
    updates->simulation_entities[13].update_configuration.normal_maximum_priority = 0.24f;
    updates->simulation_entities[13].update_configuration.normal_minimum_priority = 0.1f;
    updates->simulation_entities[13].update_configuration.delayed_maximum_priority = 0.67f;
    updates->simulation_entities[13].update_configuration.delayed_minimum_priority = 0.3f;
    updates->simulation_entities[13].update_configuration.maximum_priority = 0.83f;
    updates->simulation_entities[13].update_configuration.zero_relevance_distance = 100.0f;
    updates->simulation_entities[17].update_configuration.relevance.upper = 1.0f;
    updates->simulation_entities[17].update_configuration.relevance.lower = 0.6f;
    updates->simulation_entities[17].update_configuration.normal_maximum_priority = 0.19f;
    updates->simulation_entities[17].update_configuration.normal_minimum_priority = 0.04f;
    updates->simulation_entities[17].update_configuration.delayed_maximum_priority = 0.6f;
    updates->simulation_entities[17].update_configuration.delayed_minimum_priority = 0.19f;
    updates->simulation_entities[17].update_configuration.maximum_priority = 0.79f;
    updates->simulation_entities[17].update_configuration.zero_relevance_distance = 100.0f;
}

// @address 0x3bccf8 ?network_configuration_initialize_simulation_constants@@YAXXZ
void network_configuration_initialize_simulation_constants(void)
{
    s_network_configuration *block = &g_network_configuration;
    block->zoom_relevance.zoom_tolerance[0] = 0.994f;
    block->control_min_period = 0;
    block->zoom_relevance.zoom_relevance_bonus[0] = 0.95f;
    block->control_max_period = 1000;
    block->zoom_relevance.zoom_tolerance[1] = 0.999f;
    block->netdebug_bar_maximum_count = 6;
    block->zoom_relevance.zoom_relevance_bonus[1] = 1.0f;
    block->netdebug_axis_bounds[0].first = 60;
    block->control_zero_relevance_distance = 100.0f;
    block->netdebug_axis_bounds[0].second = 800;
    block->control_max_relevance = 1.0f;
    block->netdebug_axis_bounds[1].first = 20;
    block->control_min_relevance = 0.6f;
    block->netdebug_axis_bounds[1].second = 2;
    block->position_relevance.distance_to_player_threshold = 1.0f;
    block->netdebug_axis_bounds[2].first = 30;
    block->position_relevance.aiming_vector_high_tolerance = 0.99f;
    block->netdebug_axis_bounds[2].second = 6;
    block->position_relevance.aiming_vector_medium_tolerance = 0.5f;
    block->netdebug_axis_bounds[3].first = 0;
    block->position_relevance.distance_to_player_medium_tolerance = 5.0f;
    block->netdebug_axis_bounds[3].second = 20;
    block->game_results_update_interval_msec = 10000;
    block->simulation_action_persist_time = 2.0f;
    block->synchronous_client_block_duration_msec = 5000;
    block->simulation_event_projectile_supercombine_request_fraction = 0.5f;
    block->maximum_catchup_views = 8;
    block->simulation_pause_game_required_machines_fraction = 0.25f;
    block->simulation_join_timeout = 45000;
    block->simulation_join_activation_blocking_machines_fraction = 0.5f;
    block->simulation_host_join_minimum_wait_time = 30000;
    block->game_simulation_queue_danger_allocation_size_percentage = 0.9f;
    block->simulation_host_join_timeout = 0x20f58;
    block->game_simulation_queue_danger_allocation_count_percentage = 0.9f;
    block->simulation_join_total_wait_timeout = 0x249f0;
    block->simulation_maximum_catchup_attempts = 3;
    block->simulation_catchup_failure_timeout = 2000;
    block->simulation_client_join_failure_count = 5;
    block->simulation_client_activation_failure_timeout = 0x2bf20;
    network_configuration_initialize_simulation_event_constants();
    network_configuration_initialize_simulation_entity_creation_constants();
    network_configuration_initialize_simulation_entity_update_constants();
    s_network_configuration *tail = &g_network_configuration;
    tail->simulation_position_update_object_corrective_accept_tolerance = 3.0f;
    tail->simulation_position_update_object_predicted_accept_tolerance = 2.5f;
    tail->simulation_position_update_vehicle_corrective_accept_tolerance = 9.0f;
    tail->simulation_position_update_vehicle_predicted_accept_tolerance = 7.5f;
    tail->position_update_recent_seconds = 5.0f;
    tail->position_update_minimum_distance = 0.25f;
    tail->weapon_trigger_recent_spew_time = 0.1f;
    tail->weapon_prediction_delay_timer = 1.0f;
    tail->weapon_predicted_fire_allow_ratio = 0.66f;
    tail->weapon_predicted_fire_always_allow_threshold = 0.1f;
}


// 0x3a6ac8
void network_configuration_initialize_observer_constants(void)
{
    s_network_configuration *block = &g_network_configuration;
    block->observer.initiation_retry[0].retry_count = 1;
    block->observer.safety_window_threshold = 0.5f;
    block->observer.initiation_retry[0].retry_timeouts[0] = 0;
    block->observer.safety_packet_interval = 1.0f;
    block->observer.initiation_retry[1].retry_count = 3;
    block->observer.safety_packet_maximum_interval = 30.0f;
    block->observer.initiation_retry[1].retry_timeouts[0] = 0;
    block->observer.packet_rate_multipliers[0] = 1.0f;
    block->observer.initiation_retry[1].retry_timeouts[1] = 500;
    block->observer.packet_rate_multipliers[1] = 0.6666667f;
    block->observer.initiation_retry[1].retry_timeouts[2] = 500;
    block->observer.packet_rate_multipliers[2] = 0.5f;
    block->observer.initiation_retry[2].retry_count = 3;
    block->observer.packet_rate_multipliers[3] = 1.0f / 3.0f;
    block->observer.initiation_retry[2].retry_timeouts[0] = 500;
    block->observer.packet_rate_multipliers[4] = 0.25f;
    block->observer.initiation_retry[2].retry_timeouts[1] = 500;
    block->observer.packet_rate_multipliers[5] = 0.2f;
    block->observer.initiation_retry[2].retry_timeouts[2] = 1000;
    block->observer.packet_rate_multipliers[6] = 0.1f;
    block->observer.initiation_retry[3].retry_count = 4;
    block->observer.voice_fraction_authority = 0.25f;
    block->observer.initiation_retry[3].retry_timeouts[0] = 500;
    block->observer.voice_fraction_client = 0.5f;
    block->observer.initiation_retry[3].retry_timeouts[1] = 500;
    block->observer.voice_fraction_non_simulation = 0.75f;
    block->observer.initiation_retry[3].retry_timeouts[2] = 1000;
    block->observer.voice_maximum_packet_rate = 12.0f;
    block->observer.initiation_retry[3].retry_timeouts[3] = 2000;
    block->observer.flood_packet_fraction = 0.5f;
    block->observer.death_recovery_time = 15000;
    block->observer.desired_minimum_packet_rate_multiplier = 1.0f / 3.0f;
    block->observer.heartbeat_send_timeout = 1000;
    block->observer.bandwidth_flood_channel_fraction = 0.5f;
    block->observer.connection_active_send_timeout = 2000;
    block->observer.connection_alive_send_timeout = 500;
    block->observer.connection_alive_receive_timeout = 2000;
    block->observer.minimum_undesired_connection_timeout_msec = 1000;
    block->observer.maximum_undesired_connection_timeout_msec = 5000;
    block->observer.connection_drop_minimum_active_time = 4000;
    block->observer.connection_drop_receive_timeout = 4000;
    block->observer.synchronous_connection_drop_minimum_active_time = 4000;
    block->observer.synchronous_connection_drop_receive_timeout = 10000;
    block->observer.packet_rate_multiplier_count = 7;
    block->observer.packet_window_minimum_bytes = 200;
    block->observer.voice_receive_fast_acknowledge_time = 2000;
    block->observer.bandwidth_interval = 2000;
    block->observer.loss_detection_window_size = 0x1e;
    block->observer.flood_max_aperture_msec = 4000;
    block->observer.desired_payload_bytes_out_of_game = 0x40;
    block->observer.desired_payload_bytes_simulation = 0x60;
    block->observer.minimum_bandwidth_bps = 0x2800;
    block->observer.bandwidth_adjust_interval = 1000;
    block->observer.bandwidth_flood_check_threshold = 3;
    block->observer.bandwidth_flood_backoff_kbps = 0x28;
    block->observer.bandwidth_flood_backoff_repeat_interval = 5000;
    block->observer.bandwidth_clear_check_threshold = 0xf;
    block->observer.bandwidth_check_threshold_maximum = 100;
    block->observer.bandwidth_initial_backoff_kbps = 0x32;
    block->observer.bandwidth_known_good_minimum_kbps = 0x32;
    block->observer.bandwidth_increment_known_bad_threshold_kbps = 0xf;
    block->observer.bandwidth_increment_kbps = 8;
    block->observer.generate_stream_events = 1;
    block->observer.observer_stream_expansion_interval_msec = 2000;
    block->observer.stream_minimum_bps = 0x400;
    block->observer.stream_maximum_bps = 0x80000;
    block->observer.stream_initial_startup_msec = 1000;
    block->observer.stream_initial_bps = 0x8430;
    block->observer.stream_initial_total_bps_unreliable = 0x56400;
    block->observer.stream_initial_total_bps_reliable = 0x7f000;
    block->observer.stream_initial_minimum_bps_per_stream = 0x2000;
    block->observer.stream_minimum_great_bandwidth_bps = 0x11800;
    block->observer.stream_out_of_game_upstream_bandwidth_bps = 0x5c00;
    block->observer.stream_distributed_client_upstream_bandwidth_bps = 0x8c00;
    block->observer.stream_distributed_host_upstream_bandwidth_bps = 0x11800;
    block->observer.stream_synchronous_client_initial_upstream_bandwidth_bps = 0x7800;
    block->observer.stream_synchronous_host_initial_upstream_bandwidth_bps = 0xa000;
    block->observer.stream_synchronous_joining_host_initial_upstream_bandwidth_bps = 0xa000;
    block->observer.stream_synchronous_client_upstream_bandwidth_bps = 0x7800;
    block->observer.stream_synchronous_host_upstream_bandwidth_bps = 0xb400;
    block->observer.stream_synchronous_joining_host_upstream_bandwidth_bps = 0x80000;
    block->observer.stream_synchronous_non_joining_host_upstream_bandwidth_bps = 0x3000;
    block->observer.stream_loss_throttle_fraction = 0.1f;
    block->observer.stream_synchronous_client_minimum_upstream_bandwidth_bps = 0x7800;
    block->observer.stream_throttle_reduce_multiplier = 0.8f;
    block->observer.stream_synchronous_host_minimum_upstream_bandwidth_bps = 0xa000;
    block->observer.stream_bandwidth_step_max_fraction = 0.2f;
    block->observer.stream_rtt_noise_msec = 0x28;
    block->observer.stream_bandwidth_backoff_max_fraction = 0.3f;
    block->observer.stream_minimum_rtt_msec = 0x140;
    block->observer.stream_throughput_satiated_stream_fraction = 0.75f;
    block->observer.stream_rtt_average_gain_bits = 3;
    block->observer.stream_growth_maximum_fraction = 0.5f;
    block->observer.stream_loss_window_size = 0x20;
    block->observer.stream_growth_desire_maximum = 20.0f;
    block->observer.stream_throttle_rtt_multiplier = 4;
    block->observer.stream_growth_desire_penalty_bandwidth_multiplier = 0.000390625f;
    block->observer.stream_throttle_cookie_event_count = 10;
    block->observer.bandwidth_monitor_constriction_fraction = 1.0f / 3.0f;
    block->observer.stream_throttle_cookie_backoff_threshold = 0x15;
    block->observer.stream_bandwidth_step_bps = 0xc00;
    block->observer.stream_bandwidth_backoff_bps = 0x1400;
    block->observer.stream_period_maximum_msec = 5000;
    block->observer.stream_growth_period_minimum_msec = 0x5dc;
    block->observer.stream_throughput_recording_period_minimum_msec = 0x5dc;
    block->observer.stream_congestion_bandwidth_average_gain_bits = 2;
    block->observer.stream_congestion_offender_bandwidth_increment_bps = 0x1800;
    block->observer.stream_congestion_offender_timeout_msec = 20000;
    block->observer.stream_throughput_satiated_bandwidth_bps = 0x7800;
    block->observer.stream_satiation_timeout_msec = 60000;
    block->observer.stream_growth_maximum_count = 6;
    block->observer.stream_growth_desire_delay_multiplier = 0;
    block->observer.stream_growth_out_of_game_maximum_rtt_increase_msec = 0xa0;
    block->observer.stream_growth_simulation_maximum_rtt_increase_msec = 0x14;
    block->observer.stream_non_growth_simulation_maximum_rtt_increase_msec = 0x78;
    block->observer.stream_growth_backoff_rtt_event_threshold = 3;
    block->observer.stream_growth_incremental_rtt_event_threshold = 10;
    block->observer.stream_growth_incremental_rtt_increase_msec = 10;
    block->observer.stream_cautious_expansion_limited_periods_count = 3;
    block->observer.stream_cautious_expansion_instability_timeout_msec = 8000;
    block->observer.bandwidth_monitor_period_count = 6;
    block->observer.bandwidth_monitor_limitation_bps = 0x2000;
    block->observer.bandwidth_monitor_constriction_threshold_bps = 0x1000;
    block->observer.client_badness_rating_threshold = 0x19;
    block->observer.bad_bandwidth_throughput_threshold = 0x32;
    block->observer.disable_bad_client_anticheating = 0;
    block->observer.disable_bad_connectivity_anticheating = 0;
    block->observer.disable_bad_bandwidth_anticheating = 0;
    block->observer.initial_timeout = 9999;
    block->observer.mini_period_minimum_duration = 1000;
    block->observer.mini_period_minimum_rtt_deviation = 5;
    block->observer.stream_wants_more_bandwidth_fudge_factor = 0x1000;
    block->observer.stream_wants_more_bandwidth_fudge_factor_small = 0x80;
    block->observer.stream_wants_more_allocation_fudge_factor = 0x1000;
    block->observer.stream_wants_more_allocation_fudge_factor_small = 0x80;
    block->observer.stream_maximum_instability_value = 5;
    block->observer.stream_probe_failure_limit = 2;
    block->observer.stream_rebalance_interval_msec = 60000;
    block->observer.packet_loss_rate_gain_bits = 3;
    block->observer.packet_loss_rate_deviation_gain_bits = 2;
    block->observer.maximum_rtt_increase_msec = 0;
    block->observer.maximum_lost_packet_rate_increase = 2;
    block->observer.minimum_packet_loss_deviation = 4;
    block->observer.minimum_probe_packet_loss_deviation = 2;
    block->observer.stream_maximum_bandwidth_maximum_delta = 0x1000;
    block->observer.stream_maximum_bandwidth_skip_max = 4;
    block->observer.packet_loss_deviation_adjustment = 0x19;
    block->observer.packet_rate_deviation_adjustment = 200;
    block->observer.consecutive_rate_failures_before_badness = 2;
    block->observer.consecutive_latency_failures_before_badness = 3;
    block->observer.consecutive_packet_loss_failures_before_badness = 2;
    block->observer.consecutive_packet_loss_spike_failures_before_badness = 2;
    block->observer.badness_minimum_host_to_client_bandwidth = 0x2000;
    block->observer.badness_minimum_allocated_host_to_client_bandwidth = 0x4000;
    block->observer.badness_minimum_client_to_host_bandwidth = 0x1000;
    block->observer.badness_minimum_allocated_client_to_host_bandwidth = 0x2000;
    block->observer.badness_maximum_latency_msec = 400;
    block->observer.badness_maximum_packet_loss_rate = 0xf;
    block->observer.badness_maximum_packet_loss_spike_count = 4;
    block->observer.stream_congestion_rtt_multiplier = 0x7d;
    block->observer.remote_client_downstream_usage_multiplier = 0x32;
    block->observer.remote_host_downstream_usage_multiplier = 0x32;
    block->observer.throttle_congested_stream_bandwidth_multiplier = 0x32;
    block->observer.stream_parameters[0].settle_scale = 0.8f;
    block->observer.throttle_noncongested_stream_bandwidth_multiplier = 100;
    block->observer.stream_parameters[1].settle_scale = 0.8f;
    block->observer.bandwidth_estimate_multiplier_reliable = 0x4b;
    block->observer.stream_parameters[2].settle_scale = 0.8f;
    block->observer.bandwidth_estimate_multiplier_unreliable = 0x32;
    block->observer.stream_parameters[3].settle_scale = 0.8f;
    block->observer.bandwidth_estimate_multiplier_qos = 0x32;
    block->observer.qos_to_live_interval_msec = 600000;
    block->observer.synchronous_joining_maximum_stream_growth_shift = 6;
    block->observer.maximum_aggressive_total_growth_bandwidth_bps = 0x4000;
    block->observer.maximum_cautious_total_growth_bandwidth_bps = 0x2000;
    block->observer.client_probe_base_delay_msec = 0xfa;
    block->observer.client_probe_additional_client_delay_msec = 100;
    block->observer.client_probe_variability = 0x14;
    block->observer.stream_stability_deviation_multiplier = 0x78;
    block->observer.stream_growth_base_upstream_shift = 0x10;
    block->observer.stream_growth_base_upstream_shift_max = 2;
    block->observer.stream_fail_all_failed_related_probes = 1;
    block->observer.maximum_consecutive_probe_successes = 4;
    block->observer.minimum_packet_rate_for_automatic_congestion = 5;
    block->observer.maximum_rtt_for_automatic_congestion = 0x400;
    block->observer.do_collateral_last_resort_throttle = 0;
    block->observer.release_throttle_lock_on_first_congest = 0;
    block->observer.round_robin_probes = 1;
    block->observer.fail_all_member_probes_together = 0;
    block->observer.mark_throttled_stream_with_one_failure = 0;
    block->observer.check_single_stream_overprobe = 1;
    block->observer.use_deviation_only_for_related_rtt_timeout = 1;
    block->observer.fast_probe_failed_streams = 1;
    block->observer.packet_loss_spike_threshold = 0x3c;
    block->observer.packet_loss_spike_minimum_packet_count = 4;
    block->observer.packet_loss_spike_skip_averaging_any_spike = 1;
    block->observer.stream_parameters[0].growth_base_bps = 0x400;
    block->observer.stream_parameters[0].growth_shift = 0;
    block->observer.stream_parameters[0].maximum_growth_shift = 2;
    block->observer.stream_parameters[0].probe_time = 5000;
    block->observer.stream_parameters[0].recover_time = 2000;
    block->observer.stream_parameters[0].settle_time = 6000;
    block->observer.stream_parameters[0].backoff_bps = 0x400;
    block->observer.stream_parameters[0].stable_time = 5000;
    block->observer.stream_parameters[0].overprobe_minimum_bps = 0x80;
    block->observer.stream_parameters[0].overprobe_maximum_bps = 0x2000;
    block->observer.stream_parameters[0].overprobe_percentage = 2;
    block->observer.stream_parameters[1].growth_base_bps = 0x400;
    block->observer.stream_parameters[1].growth_shift = 0;
    block->observer.stream_parameters[1].maximum_growth_shift = 2;
    block->observer.stream_parameters[1].probe_time = 2000;
    block->observer.stream_parameters[1].recover_time = 2000;
    block->observer.stream_parameters[1].settle_time = 6000;
    block->observer.stream_parameters[1].backoff_bps = 0x400;
    block->observer.stream_parameters[1].stable_time = 5000;
    block->observer.stream_parameters[1].overprobe_minimum_bps = 0;
    block->observer.stream_parameters[1].overprobe_maximum_bps = 0;
    block->observer.stream_parameters[1].overprobe_percentage = 0;
    block->observer.stream_parameters[2].growth_base_bps = 0x400;
    block->observer.stream_parameters[2].growth_shift = 0;
    block->observer.stream_parameters[2].maximum_growth_shift = 2;
    block->observer.stream_parameters[2].probe_time = 5000;
    block->observer.stream_parameters[2].recover_time = 2000;
    block->observer.stream_parameters[2].settle_time = 6000;
    block->observer.stream_parameters[2].backoff_bps = 0x400;
    block->observer.stream_parameters[2].stable_time = 5000;
    block->observer.stream_parameters[2].overprobe_minimum_bps = 0x80;
    block->observer.stream_parameters[2].overprobe_maximum_bps = 0x2000;
    block->observer.stream_parameters[2].overprobe_percentage = 2;
    block->observer.stream_parameters[3].growth_base_bps = 0x400;
    block->observer.stream_parameters[3].growth_shift = 0;
    block->observer.stream_parameters[3].maximum_growth_shift = 2;
    block->observer.stream_parameters[3].probe_time = 5000;
    block->observer.stream_parameters[3].recover_time = 2000;
    block->observer.stream_parameters[3].settle_time = 6000;
    block->observer.stream_parameters[3].backoff_bps = 0x400;
    block->observer.stream_parameters[3].stable_time = 5000;
    block->observer.stream_parameters[3].overprobe_minimum_bps = 0x80;
    block->observer.stream_parameters[3].overprobe_maximum_bps = 0x2000;
    block->observer.stream_parameters[3].overprobe_percentage = 2;
}

// 0x3a7200
extern "C" long network_configuration_try_and_get_data(s_network_configuration_downloader *downloader, void **out_data, unsigned long *out_data_size)
{
    long size;
    const char *data;
    long result;
    size = 0;
    data = 0;
    result = downloader->m_downloader.get_data(&data, &size);
    if (result == 2 && data != 0)
    {
        if (downloader->m_last_retry_count != downloader->m_downloader.m_attempt_index)
        {
            // TU2: the 'netc' chunk is version 135 (TU0 125), the grown 0x206c-byte layout.
            downloader->m_data = network_blf_buffer_reader_find_chunk(data, size, 0x6e657463, 135, _blf_file_authentication_none, &downloader->m_data_size);
        }
    }
    else
    {
        downloader->m_data = 0;
        downloader->m_data_size = 0;
    }
    if (out_data != 0)
    {
        *out_data = downloader->m_data;
    }
    if (out_data_size != 0)
    {
        *out_data_size = downloader->m_data != 0 ? downloader->m_data_size : 0;
    }
    return result;
}

// 0x4f32b8
extern "C" bool parse_xml_lobby_film_max_players(void *, wchar_t *buffer, int size)
{
    usnzprintf(buffer, size, network_configuration_player_count_format(), g_network_configuration.networked_playback_maximum_player_count);
    return true;
}

// 0x4f3360
extern "C" bool parse_xml_lobby_forge_max_players(void *, wchar_t *buffer, int size)
{
    usnzprintf(buffer, size, network_configuration_player_count_format(), g_network_configuration.maximum_players_in_forge);
    return true;
}

// 0x4f33a0
extern "C" bool parse_xml_lobby_coop_max_players(void *, wchar_t *buffer, int size)
{
    usnzprintf(buffer, size, network_configuration_player_count_format(), g_network_configuration.maximum_players_in_coop);
    return true;
}

int network_configuration_get_player_class(s_player_profile_summary *profile)
{
    int result = 0;
    if (profile->highest_skill != -1 && !g_network_configuration_state.download_failed && g_network_configuration_state.downloaded_data_valid) {
        // TU2 (inlined in the NEW 0x221d38) checks the second rank table.
        if (profile->global_rank >= 7 && profile->highest_skill >= g_network_configuration.hopper_skill_for_rank[7])
            result = 4;
        else if (profile->global_rank >= 5)
            result = 3;
        else if (profile->experience_base >= g_network_configuration.basic_training_completion_minimum_experience
            || profile->games_completed >= g_network_configuration.basic_training_completion_minimum_games_completed)
            result = 2;
        else if (profile->global_rank >= 1 || profile->games_completed > 0)
            result = 1;
    }
    return result;
}


#if !defined(_XBOX) || defined(__clang__)
// The title server delivers the Xbox configuration layout in big-endian byte order.
static_assert(sizeof(unsigned long) == 4, "Network configuration words must be four bytes");
static_assert(sizeof(s_bandwidth_configuration_host_preference_table) == 0x34, "Network configuration layout");
static_assert(sizeof(s_logic_matchmaking_desirability) == 0x5c, "Network configuration layout");
static_assert(sizeof(s_entity_relevance_configuration) == 0x10, "Network configuration layout");
static_assert(sizeof(s_simulation_position_relevance) == 0x10, "Network configuration layout");
static_assert(sizeof(s_simulation_range) == 0x8, "Network configuration layout");
static_assert(sizeof(s_simulation_entity_creation_configuration) == 0x10, "Network configuration layout");
static_assert(sizeof(real_bounds) == 0x8, "Network configuration layout");
static_assert(sizeof(s_simulation_entity_update_configuration) == 0x3c, "Network configuration layout");
static_assert(sizeof(s_observer_connection_initiation_retry_parameters) == 0x24, "Network configuration layout");
static_assert(sizeof(s_network_observer_stream_parameters) == 0x30, "Network configuration layout");
static_assert(sizeof(s_channel_configuration) == 0x10, "Network configuration layout");
static_assert(sizeof(s_lsp_configuration) == 0x14, "Network configuration layout");
static_assert(sizeof(s_map_information) == 0x10, "Network configuration layout");

template<typename t_scalar>
static void network_configuration_byte_swap(t_scalar &value)
{
    unsigned long bits;
    static_assert(sizeof(value) == sizeof(bits), "Network configuration scalar width");
    memcpy(&bits, &value, sizeof(bits));
    bits = network_blf_payload_unsigned_long(bits);
    memcpy(&value, &bits, sizeof(bits));
}

static void network_configuration_byte_swap(s_bandwidth_configuration_host_preference_table &configuration)
{
    network_configuration_byte_swap(configuration.connectivity_multiplier);
    network_configuration_byte_swap(configuration.host_bonus);
    network_configuration_byte_swap(configuration.desired_hostable_peers_multiplier);
    network_configuration_byte_swap(configuration.maximum_hostable_peers_multiplier);
    network_configuration_byte_swap(configuration.unbounded_hostable_peers_multiplier);
    network_configuration_byte_swap(configuration.latency_table_multiplier);
    network_configuration_byte_swap(configuration.gamestate_bonus);
    network_configuration_byte_swap(configuration.open_nat_bonus);
    network_configuration_byte_swap(configuration.hard_drive_bonus);
    network_configuration_byte_swap(configuration.local_user_table_multiplier);
    network_configuration_byte_swap(configuration.host_rating_multiplier);
    network_configuration_byte_swap(configuration.connectivity_rating_multiplier);
    network_configuration_byte_swap(configuration.synchronous_hostable_peers_multiplier);
}

static void network_configuration_byte_swap(s_bandwidth_configuration &configuration)
{
    network_configuration_byte_swap(configuration.bandwidth_outlier_discard_fraction);
    network_configuration_byte_swap(configuration.bandwidth_minimum_measurement_count);
    network_configuration_byte_swap(configuration.bandwidth_safety_margin_bps);
    network_configuration_byte_swap(configuration.bandwidth_minimum_known_good_bps);
    network_configuration_byte_swap(configuration.bandwidth_tracking_minimum_duration_msec);
    network_configuration_byte_swap(configuration.bandwidth_tracking_maximum_satiation);
    network_configuration_byte_swap(configuration.bandwidth_dispute_minimum_count);
    network_configuration_byte_swap(configuration.bandwidth_dispute_threshold_bps);
    network_configuration_byte_swap(configuration.bandwidth_dispute_increase_bps);
    network_configuration_byte_swap(configuration.host_speculative_migration_check_interval_msec);
    network_configuration_byte_swap(configuration.host_speculative_migration_check_interval_custom_msec);
    network_configuration_byte_swap(configuration.host_speculative_migration_check_interval_matchmaking_msec);
    network_configuration_byte_swap(configuration.host_speculative_migration_remigrate_interval_msec);
    network_configuration_byte_swap(configuration.host_speculative_migration_required_lobby_peer_connectivity_difference);
    network_configuration_byte_swap(configuration.host_speculative_migration_required_match_host_rating_difference);
    network_configuration_byte_swap(configuration.host_speculative_migration_required_match_host_bandwidth_difference);
    network_configuration_byte_swap(configuration.host_speculative_migration_required_custom_host_rating_difference);
    network_configuration_byte_swap(configuration.host_speculative_migration_required_custom_host_bandwidth_difference);
    for (s_bandwidth_configuration_host_preference_table &entry : configuration.host_preferences)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.host_preference_connectivity_rankings_spread);
    network_configuration_byte_swap(configuration.host_preference_host_rankings_spread);
}

static void network_configuration_byte_swap(s_logic_matchmaking_desirability &configuration)
{
    network_configuration_byte_swap(configuration.add_to_match_desirability_bonus);
    network_configuration_byte_swap(configuration.combined_player_count_per_player_desirability_bonus);
    network_configuration_byte_swap(configuration.fill_out_match_desirability_bonus);
    network_configuration_byte_swap(configuration.needed_party_size_desirability_bonus);
    network_configuration_byte_swap(configuration.gather_time_bonus_threshold_seconds);
    network_configuration_byte_swap(configuration.gather_time_desirability_bonus);
    network_configuration_byte_swap(configuration.search_time_bonus_threshold_seconds);
    network_configuration_byte_swap(configuration.search_time_desirability_bonus);
    network_configuration_byte_swap(configuration.average_skill_range_for_desirability_bonus);
    network_configuration_byte_swap(configuration.average_skill_desirability_bonus_factor);
    network_configuration_byte_swap(configuration.average_mu_range_for_desirability_bonus);
    network_configuration_byte_swap(configuration.average_mu_desirability_bonus_factor);
    network_configuration_byte_swap(configuration.average_experience_rank_range_for_desirability_bonus);
    network_configuration_byte_swap(configuration.average_experience_rank_desirability_bonus_factor);
    network_configuration_byte_swap(configuration.good_host_desirability_bonus);
    network_configuration_byte_swap(configuration.language_match_desirability_bonus);
    network_configuration_byte_swap(configuration.gamer_region_match_desirability_bonus);
    network_configuration_byte_swap(configuration.gamer_zone_match_desirability_bonus);
    network_configuration_byte_swap(configuration.quitter_match_desirability_bonus);
    network_configuration_byte_swap(configuration.dlc_match_desirability_bonus);
    network_configuration_byte_swap(configuration.maximum_ping_for_desirability_bonus);
    network_configuration_byte_swap(configuration.ping_desirability_bonus_interval);
    network_configuration_byte_swap(configuration.desirability_bonus_per_ping_interval);
}

static void network_configuration_byte_swap(s_entity_relevance_configuration &configuration)
{
    for (float &entry : configuration.zoom_tolerance)
        network_configuration_byte_swap(entry);
    for (float &entry : configuration.zoom_relevance_bonus)
        network_configuration_byte_swap(entry);
}

static void network_configuration_byte_swap(s_simulation_position_relevance &configuration)
{
    network_configuration_byte_swap(configuration.distance_to_player_threshold);
    network_configuration_byte_swap(configuration.aiming_vector_high_tolerance);
    network_configuration_byte_swap(configuration.aiming_vector_medium_tolerance);
    network_configuration_byte_swap(configuration.distance_to_player_medium_tolerance);
}

static void network_configuration_byte_swap(s_simulation_range &configuration)
{
    network_configuration_byte_swap(configuration.first);
    network_configuration_byte_swap(configuration.second);
}

static void network_configuration_byte_swap(s_simulation_event_configuration &configuration)
{
    network_configuration_byte_swap(configuration.constant_priority);
    network_configuration_byte_swap(configuration.cancel_timer_milliseconds);
    network_configuration_byte_swap(configuration.zero_relevance_distance);
    network_configuration_byte_swap(configuration.minimum_priority);
    network_configuration_byte_swap(configuration.maximum_priority);
}

static void network_configuration_byte_swap(s_simulation_entity_creation_configuration &configuration)
{
    network_configuration_byte_swap(configuration.constant_priority);
    network_configuration_byte_swap(configuration.creation_zero_relevance_distance);
    network_configuration_byte_swap(configuration.creation_minimum_priority);
    network_configuration_byte_swap(configuration.creation_maximum_priority);
}

static void network_configuration_byte_swap(real_bounds &configuration)
{
    network_configuration_byte_swap(configuration.lower);
    network_configuration_byte_swap(configuration.upper);
}

static void network_configuration_byte_swap(s_simulation_entity_update_configuration &configuration)
{
    network_configuration_byte_swap(configuration.constant_priority);
    network_configuration_byte_swap(configuration.zero_relevance_distance);
    network_configuration_byte_swap(configuration.relevance);
    network_configuration_byte_swap(configuration.minimum_period);
    network_configuration_byte_swap(configuration.maximum_period);
    network_configuration_byte_swap(configuration.normal_minimum_priority);
    network_configuration_byte_swap(configuration.normal_maximum_priority);
    network_configuration_byte_swap(configuration.delayed_time_threshold);
    network_configuration_byte_swap(configuration.delayed_minimum_priority);
    network_configuration_byte_swap(configuration.delayed_maximum_priority);
    network_configuration_byte_swap(configuration.maximum_priority);
    network_configuration_byte_swap(configuration.player_priority);
    network_configuration_byte_swap(configuration.dead_priority);
    network_configuration_byte_swap(configuration.in_motion_by_unit);
}

static void network_configuration_byte_swap(s_simulation_entity_configuration &configuration)
{
    network_configuration_byte_swap(configuration.creation_configuration);
    network_configuration_byte_swap(configuration.update_configuration);
}

static void network_configuration_byte_swap(s_observer_connection_initiation_retry_parameters &configuration)
{
    network_configuration_byte_swap(configuration.retry_count);
    for (long &entry : configuration.retry_timeouts)
        network_configuration_byte_swap(entry);
}

static void network_configuration_byte_swap(s_network_observer_stream_parameters &configuration)
{
    network_configuration_byte_swap(configuration.growth_base_bps);
    network_configuration_byte_swap(configuration.growth_shift);
    network_configuration_byte_swap(configuration.maximum_growth_shift);
    network_configuration_byte_swap(configuration.probe_time);
    network_configuration_byte_swap(configuration.recover_time);
    network_configuration_byte_swap(configuration.settle_time);
    network_configuration_byte_swap(configuration.settle_scale);
    network_configuration_byte_swap(configuration.backoff_bps);
    network_configuration_byte_swap(configuration.stable_time);
    network_configuration_byte_swap(configuration.overprobe_minimum_bps);
    network_configuration_byte_swap(configuration.overprobe_maximum_bps);
    network_configuration_byte_swap(configuration.overprobe_percentage);
}

static void network_configuration_byte_swap(s_observer_configuration &configuration)
{
    for (s_observer_connection_initiation_retry_parameters &entry : configuration.initiation_retry)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.death_recovery_time);
    network_configuration_byte_swap(configuration.heartbeat_send_timeout);
    network_configuration_byte_swap(configuration.connection_active_send_timeout);
    network_configuration_byte_swap(configuration.connection_alive_send_timeout);
    network_configuration_byte_swap(configuration.connection_alive_receive_timeout);
    network_configuration_byte_swap(configuration.connection_drop_minimum_active_time);
    network_configuration_byte_swap(configuration.connection_drop_receive_timeout);
    network_configuration_byte_swap(configuration.synchronous_connection_drop_minimum_active_time);
    network_configuration_byte_swap(configuration.synchronous_connection_drop_receive_timeout);
    network_configuration_byte_swap(configuration.minimum_undesired_connection_timeout_msec);
    network_configuration_byte_swap(configuration.maximum_undesired_connection_timeout_msec);
    network_configuration_byte_swap(configuration.safety_window_threshold);
    network_configuration_byte_swap(configuration.safety_packet_interval);
    network_configuration_byte_swap(configuration.safety_packet_maximum_interval);
    network_configuration_byte_swap(configuration.packet_rate_multiplier_count);
    for (float &entry : configuration.packet_rate_multipliers)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.packet_window_minimum_bytes);
    network_configuration_byte_swap(configuration.voice_fraction_authority);
    network_configuration_byte_swap(configuration.voice_fraction_client);
    network_configuration_byte_swap(configuration.voice_fraction_non_simulation);
    network_configuration_byte_swap(configuration.voice_maximum_packet_rate);
    network_configuration_byte_swap(configuration.voice_receive_fast_acknowledge_time);
    network_configuration_byte_swap(configuration.bandwidth_interval);
    network_configuration_byte_swap(configuration.loss_detection_window_size);
    network_configuration_byte_swap(configuration.flood_max_aperture_msec);
    network_configuration_byte_swap(configuration.flood_packet_fraction);
    network_configuration_byte_swap(configuration.desired_payload_bytes_out_of_game);
    network_configuration_byte_swap(configuration.desired_payload_bytes_simulation);
    network_configuration_byte_swap(configuration.desired_minimum_packet_rate_multiplier);
    network_configuration_byte_swap(configuration.minimum_bandwidth_bps);
    network_configuration_byte_swap(configuration.bandwidth_adjust_interval);
    network_configuration_byte_swap(configuration.bandwidth_flood_channel_fraction);
    network_configuration_byte_swap(configuration.bandwidth_flood_check_threshold);
    network_configuration_byte_swap(configuration.bandwidth_flood_backoff_kbps);
    network_configuration_byte_swap(configuration.bandwidth_flood_backoff_repeat_interval);
    network_configuration_byte_swap(configuration.bandwidth_clear_check_threshold);
    network_configuration_byte_swap(configuration.bandwidth_check_threshold_maximum);
    network_configuration_byte_swap(configuration.bandwidth_initial_backoff_kbps);
    network_configuration_byte_swap(configuration.bandwidth_known_good_minimum_kbps);
    network_configuration_byte_swap(configuration.bandwidth_increment_known_bad_threshold_kbps);
    network_configuration_byte_swap(configuration.bandwidth_increment_kbps);
    network_configuration_byte_swap(configuration.observer_stream_expansion_interval_msec);
    network_configuration_byte_swap(configuration.stream_minimum_bps);
    network_configuration_byte_swap(configuration.stream_maximum_bps);
    network_configuration_byte_swap(configuration.stream_initial_startup_msec);
    network_configuration_byte_swap(configuration.stream_initial_bps);
    network_configuration_byte_swap(configuration.stream_initial_total_bps_unreliable);
    network_configuration_byte_swap(configuration.stream_initial_total_bps_reliable);
    network_configuration_byte_swap(configuration.stream_initial_minimum_bps_per_stream);
    network_configuration_byte_swap(configuration.stream_minimum_great_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_out_of_game_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_distributed_client_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_distributed_host_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_synchronous_client_initial_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_synchronous_host_initial_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_synchronous_joining_host_initial_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_synchronous_client_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_synchronous_host_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_synchronous_joining_host_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_synchronous_non_joining_host_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_synchronous_client_minimum_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_synchronous_host_minimum_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_rtt_noise_msec);
    network_configuration_byte_swap(configuration.stream_minimum_rtt_msec);
    network_configuration_byte_swap(configuration.stream_rtt_average_gain_bits);
    network_configuration_byte_swap(configuration.stream_loss_window_size);
    network_configuration_byte_swap(configuration.stream_loss_throttle_fraction);
    network_configuration_byte_swap(configuration.stream_throttle_rtt_multiplier);
    network_configuration_byte_swap(configuration.stream_throttle_reduce_multiplier);
    network_configuration_byte_swap(configuration.stream_throttle_cookie_event_count);
    network_configuration_byte_swap(configuration.stream_throttle_cookie_backoff_threshold);
    network_configuration_byte_swap(configuration.stream_bandwidth_step_bps);
    network_configuration_byte_swap(configuration.stream_bandwidth_step_max_fraction);
    network_configuration_byte_swap(configuration.stream_bandwidth_backoff_bps);
    network_configuration_byte_swap(configuration.stream_bandwidth_backoff_max_fraction);
    network_configuration_byte_swap(configuration.stream_period_maximum_msec);
    network_configuration_byte_swap(configuration.stream_growth_period_minimum_msec);
    network_configuration_byte_swap(configuration.stream_throughput_recording_period_minimum_msec);
    network_configuration_byte_swap(configuration.stream_throughput_satiated_bandwidth_bps);
    network_configuration_byte_swap(configuration.stream_throughput_satiated_stream_fraction);
    network_configuration_byte_swap(configuration.stream_satiation_timeout_msec);
    network_configuration_byte_swap(configuration.stream_congestion_bandwidth_average_gain_bits);
    network_configuration_byte_swap(configuration.stream_congestion_offender_bandwidth_increment_bps);
    network_configuration_byte_swap(configuration.stream_congestion_offender_timeout_msec);
    network_configuration_byte_swap(configuration.stream_growth_maximum_count);
    network_configuration_byte_swap(configuration.stream_growth_maximum_fraction);
    network_configuration_byte_swap(configuration.stream_growth_desire_maximum);
    network_configuration_byte_swap(configuration.stream_growth_desire_delay_multiplier);
    network_configuration_byte_swap(configuration.stream_growth_desire_penalty_bandwidth_multiplier);
    network_configuration_byte_swap(configuration.stream_growth_out_of_game_maximum_rtt_increase_msec);
    network_configuration_byte_swap(configuration.stream_growth_simulation_maximum_rtt_increase_msec);
    network_configuration_byte_swap(configuration.stream_non_growth_simulation_maximum_rtt_increase_msec);
    network_configuration_byte_swap(configuration.stream_growth_backoff_rtt_event_threshold);
    network_configuration_byte_swap(configuration.stream_growth_incremental_rtt_event_threshold);
    network_configuration_byte_swap(configuration.stream_growth_incremental_rtt_increase_msec);
    network_configuration_byte_swap(configuration.stream_cautious_expansion_limited_periods_count);
    network_configuration_byte_swap(configuration.stream_cautious_expansion_instability_timeout_msec);
    network_configuration_byte_swap(configuration.bandwidth_monitor_period_count);
    network_configuration_byte_swap(configuration.bandwidth_monitor_limitation_bps);
    network_configuration_byte_swap(configuration.bandwidth_monitor_constriction_fraction);
    network_configuration_byte_swap(configuration.bandwidth_monitor_constriction_threshold_bps);
    network_configuration_byte_swap(configuration.client_badness_rating_threshold);
    network_configuration_byte_swap(configuration.bad_bandwidth_throughput_threshold);
    network_configuration_byte_swap(configuration.initial_timeout);
    network_configuration_byte_swap(configuration.mini_period_minimum_duration);
    network_configuration_byte_swap(configuration.mini_period_minimum_rtt_deviation);
    network_configuration_byte_swap(configuration.stream_wants_more_bandwidth_fudge_factor);
    network_configuration_byte_swap(configuration.stream_wants_more_bandwidth_fudge_factor_small);
    network_configuration_byte_swap(configuration.stream_wants_more_allocation_fudge_factor);
    network_configuration_byte_swap(configuration.stream_wants_more_allocation_fudge_factor_small);
    network_configuration_byte_swap(configuration.stream_maximum_instability_value);
    network_configuration_byte_swap(configuration.stream_probe_failure_limit);
    network_configuration_byte_swap(configuration.stream_rebalance_interval_msec);
    network_configuration_byte_swap(configuration.packet_loss_rate_gain_bits);
    network_configuration_byte_swap(configuration.packet_loss_rate_deviation_gain_bits);
    network_configuration_byte_swap(configuration.maximum_rtt_increase_msec);
    network_configuration_byte_swap(configuration.maximum_lost_packet_rate_increase);
    network_configuration_byte_swap(configuration.minimum_packet_loss_deviation);
    network_configuration_byte_swap(configuration.minimum_probe_packet_loss_deviation);
    network_configuration_byte_swap(configuration.stream_maximum_bandwidth_maximum_delta);
    network_configuration_byte_swap(configuration.stream_maximum_bandwidth_skip_max);
    network_configuration_byte_swap(configuration.packet_loss_deviation_adjustment);
    network_configuration_byte_swap(configuration.packet_rate_deviation_adjustment);
    network_configuration_byte_swap(configuration.consecutive_rate_failures_before_badness);
    network_configuration_byte_swap(configuration.consecutive_latency_failures_before_badness);
    network_configuration_byte_swap(configuration.consecutive_packet_loss_failures_before_badness);
    network_configuration_byte_swap(configuration.consecutive_packet_loss_spike_failures_before_badness);
    network_configuration_byte_swap(configuration.badness_minimum_host_to_client_bandwidth);
    network_configuration_byte_swap(configuration.badness_minimum_allocated_host_to_client_bandwidth);
    network_configuration_byte_swap(configuration.badness_minimum_client_to_host_bandwidth);
    network_configuration_byte_swap(configuration.badness_minimum_allocated_client_to_host_bandwidth);
    network_configuration_byte_swap(configuration.badness_maximum_latency_msec);
    network_configuration_byte_swap(configuration.badness_maximum_packet_loss_rate);
    network_configuration_byte_swap(configuration.badness_maximum_packet_loss_spike_count);
    network_configuration_byte_swap(configuration.stream_congestion_rtt_multiplier);
    network_configuration_byte_swap(configuration.remote_client_downstream_usage_multiplier);
    network_configuration_byte_swap(configuration.remote_host_downstream_usage_multiplier);
    network_configuration_byte_swap(configuration.throttle_congested_stream_bandwidth_multiplier);
    network_configuration_byte_swap(configuration.throttle_noncongested_stream_bandwidth_multiplier);
    network_configuration_byte_swap(configuration.bandwidth_estimate_multiplier_reliable);
    network_configuration_byte_swap(configuration.bandwidth_estimate_multiplier_unreliable);
    network_configuration_byte_swap(configuration.bandwidth_estimate_multiplier_qos);
    network_configuration_byte_swap(configuration.qos_to_live_interval_msec);
    network_configuration_byte_swap(configuration.synchronous_joining_maximum_stream_growth_shift);
    network_configuration_byte_swap(configuration.maximum_aggressive_total_growth_bandwidth_bps);
    network_configuration_byte_swap(configuration.maximum_cautious_total_growth_bandwidth_bps);
    network_configuration_byte_swap(configuration.client_probe_base_delay_msec);
    network_configuration_byte_swap(configuration.client_probe_additional_client_delay_msec);
    network_configuration_byte_swap(configuration.client_probe_variability);
    network_configuration_byte_swap(configuration.stream_stability_deviation_multiplier);
    network_configuration_byte_swap(configuration.stream_growth_base_upstream_shift);
    network_configuration_byte_swap(configuration.stream_growth_base_upstream_shift_max);
    network_configuration_byte_swap(configuration.stream_fail_all_failed_related_probes);
    network_configuration_byte_swap(configuration.maximum_consecutive_probe_successes);
    network_configuration_byte_swap(configuration.minimum_packet_rate_for_automatic_congestion);
    network_configuration_byte_swap(configuration.maximum_rtt_for_automatic_congestion);
    network_configuration_byte_swap(configuration.packet_loss_spike_threshold);
    network_configuration_byte_swap(configuration.packet_loss_spike_minimum_packet_count);
    network_configuration_byte_swap(configuration.packet_loss_spike_skip_averaging_any_spike);
    for (s_network_observer_stream_parameters &entry : configuration.stream_parameters)
        network_configuration_byte_swap(entry);
}

static void network_configuration_byte_swap(s_channel_configuration &configuration)
{
    network_configuration_byte_swap(configuration.connect_request_interval_msec);
    network_configuration_byte_swap(configuration.connect_request_count);
    network_configuration_byte_swap(configuration.connect_request_timeout_msec);
    network_configuration_byte_swap(configuration.establish_timeout_msec);
}

static void network_configuration_byte_swap(s_lsp_configuration &configuration)
{
    network_configuration_byte_swap(configuration.port_range_start);
    network_configuration_byte_swap(configuration.port_range_count);
    network_configuration_byte_swap(configuration.server_retry_count);
    network_configuration_byte_swap(configuration.search_results_fresh_milliseconds);
    network_configuration_byte_swap(configuration.recent_activity_milliseconds);
}

static void network_configuration_byte_swap(s_map_information &configuration)
{
    network_configuration_byte_swap(configuration.map_id);
    network_configuration_byte_swap(configuration.map_status);
    network_configuration_byte_swap(configuration.dlc_path_index);
    network_configuration_byte_swap(configuration.dlc_pack);
}

static void network_configuration_byte_swap(s_network_configuration &configuration)
{
    network_configuration_byte_swap(configuration.master_catalog_file_download_interval_msec);
    network_configuration_byte_swap(configuration.required_file_invalidation_check_interval_msec);
    network_configuration_byte_swap(configuration.required_file_download_retry_interval_msec);
    network_configuration_byte_swap(configuration.bandwidth);
    for (long &entry : configuration.upstream_bandwidth_absolute_minimum_bps)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.upstream_bandwidth_requirement_bps)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.upstream_bandwidth_desired_bps)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.minimum_player_restricted_count);
    network_configuration_byte_swap(configuration.minimum_host_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.minimum_host_downstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.minimum_host_delegation_advantage_bps);
    network_configuration_byte_swap(configuration.good_host_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.good_host_downstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.minimum_voice_repeater_upstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.minimum_voice_repeater_downstream_bandwidth_bps);
    network_configuration_byte_swap(configuration.voice_channel_bandwidth_bps);
    network_configuration_byte_swap(configuration.network_session_migration_wait_timeout_msec);
    network_configuration_byte_swap(configuration.network_session_migration_disband_timeout_msec);
    network_configuration_byte_swap(configuration.join_remote_squad_player_reservation_timeout_msec);
    network_configuration_byte_swap(configuration.request_migration_start_rety_interval_msec);
    network_configuration_byte_swap(configuration.request_migration_abort_rety_interval_msec);
    network_configuration_byte_swap(configuration.joining_search_qos_bps);
    network_configuration_byte_swap(configuration.join_timeout_msec);
    network_configuration_byte_swap(configuration.desperation_wait_time_seconds);
    network_configuration_byte_swap(configuration.matchmaking_strict_nat_host_percentage);
    network_configuration_byte_swap(configuration.matchmaking_start_failure_wait_time_ms);
    network_configuration_byte_swap(configuration.matchmaking_find_match_joinable_session_threshold);
    network_configuration_byte_swap(configuration.matchmaking_find_match_join_wait_time_ms);
    network_configuration_byte_swap(configuration.matchmaking_find_match_search_results_stale_ms);
    network_configuration_byte_swap(configuration.matchmaking_gather_join_wait_time_ms);
    network_configuration_byte_swap(configuration.matchmaking_search_give_up_time_seconds);
    network_configuration_byte_swap(configuration.join_request_wait_time_ms);
    network_configuration_byte_swap(configuration.prepare_map_veto_timer_seconds);
    network_configuration_byte_swap(configuration.prepare_map_minimum_load_time_seconds);
    network_configuration_byte_swap(configuration.prepare_map_countdown_timer_seconds);
    network_configuration_byte_swap(configuration.prepare_map_vetoed_countdown_timer_seconds);
    network_configuration_byte_swap(configuration.prepare_map_veto_failed_countdown_timer_seconds);
    network_configuration_byte_swap(configuration.end_match_write_stats_boot_threshold_seconds);
    network_configuration_byte_swap(configuration.arbitration_wait_for_establishment_and_connectivity_threshold_seconds);
    network_configuration_byte_swap(configuration.arbitration_wait_for_completion_threshold_seconds);
    network_configuration_byte_swap(configuration.post_match_stats_refresh_time);
    network_configuration_byte_swap(configuration.warning_toast_minimum_time_seconds);
    network_configuration_byte_swap(configuration.simulation_aborted_host_delay_ms);
    network_configuration_byte_swap(configuration.simulation_aborted_peer_delay_ms);
    network_configuration_byte_swap(configuration.unsuitable_session_cache_count);
    network_configuration_byte_swap(configuration.qos_bps);
    network_configuration_byte_swap(configuration.default_qos_refresh_interval_msec);
    network_configuration_byte_swap(configuration.full_qos_timeout_msec);
    network_configuration_byte_swap(configuration.maximum_target_sessions_per_default_qos_task);
    network_configuration_byte_swap(configuration.maximum_qos_tasks);
    network_configuration_byte_swap(configuration.matchmaking_desirability);
    network_configuration_byte_swap(configuration.session_search_wait_time_ms);
    network_configuration_byte_swap(configuration.failed_session_search_wait_time_ms);
    network_configuration_byte_swap(configuration.final_session_search_query_minimum_time_ms);
    network_configuration_byte_swap(configuration.search_stage_strict_skill_round_limit);
    network_configuration_byte_swap(configuration.search_stage_strict_skill_initial_mu_range);
    network_configuration_byte_swap(configuration.search_stage_strict_skill_final_mu_range);
    network_configuration_byte_swap(configuration.search_stage_strict_skill_initial_desired_skill_range);
    network_configuration_byte_swap(configuration.search_stage_strict_skill_final_desired_skill_range);
    network_configuration_byte_swap(configuration.search_stage_strict_skill_initial_average_skill_range);
    network_configuration_byte_swap(configuration.search_stage_strict_skill_final_average_skill_range);
    network_configuration_byte_swap(configuration.search_stage_strict_skill_initial_average_experience_rank_range);
    network_configuration_byte_swap(configuration.search_stage_strict_skill_connection_threshold_ms);
    network_configuration_byte_swap(configuration.search_stage_skill_round_limit);
    network_configuration_byte_swap(configuration.search_stage_skill_connection_threshold_ms);
    network_configuration_byte_swap(configuration.search_stage_any_round_limit);
    network_configuration_byte_swap(configuration.search_stage_any_final_connection_threshold_ms);
    network_configuration_byte_swap(configuration.search_stage_any_final_mu_range);
    network_configuration_byte_swap(configuration.search_stage_any_final_average_skill_range);
    network_configuration_byte_swap(configuration.search_stage_any_final_desired_skill_range);
    network_configuration_byte_swap(configuration.leaderboard_consecutive_failed_download_threshold);
    network_configuration_byte_swap(configuration.leaderboard_milliseconds_between_failed_downloads);
    network_configuration_byte_swap(configuration.leaderboard_milliseconds_between_consecutive_failed_downloads);
    network_configuration_byte_swap(configuration.leaderboard_refresh_request_wait_time_ms);
    network_configuration_byte_swap(configuration.peer_properties_interval_msec);
    network_configuration_byte_swap(configuration.user_addition_interval_msec);
    network_configuration_byte_swap(configuration.user_removal_interval_msec);
    network_configuration_byte_swap(configuration.user_properties_interval_msec);
    network_configuration_byte_swap(configuration.local_specific_parameter_propagation_msec);
    network_configuration_byte_swap(configuration.ready_for_next_match_wait_time_milliseconds);
    network_configuration_byte_swap(configuration.stat_replication_wait_threshold_milliseconds);
    network_configuration_byte_swap(configuration.qos_listener_update_interval);
    network_configuration_byte_swap(configuration.disabled_qos_reply_bandwidth_bps);
    network_configuration_byte_swap(configuration.squad_out_of_game_qos_reply_bandwidth_bps);
    network_configuration_byte_swap(configuration.squad_in_game_qos_reply_bandwidth_bps);
    network_configuration_byte_swap(configuration.group_out_of_game_qos_reply_bandwidth_bps);
    network_configuration_byte_swap(configuration.group_in_game_qos_reply_bandwidth_bps);
    network_configuration_byte_swap(configuration.maximum_players_in_coop);
    network_configuration_byte_swap(configuration.maximum_players_in_forge);
    network_configuration_byte_swap(configuration.machine_file_refresh_seconds);
    network_configuration_byte_swap(configuration.machine_file_refresh_threshold_seconds);
    network_configuration_byte_swap(configuration.user_file_refresh_seconds);
    network_configuration_byte_swap(configuration.user_file_refresh_threshold_seconds);
    network_configuration_byte_swap(configuration.host_chance_reduction_percentage);
    network_configuration_byte_swap(configuration.idle_controller_timeout_seconds);
    network_configuration_byte_swap(configuration.zoom_relevance);
    network_configuration_byte_swap(configuration.control_zero_relevance_distance);
    network_configuration_byte_swap(configuration.control_max_relevance);
    network_configuration_byte_swap(configuration.control_min_relevance);
    network_configuration_byte_swap(configuration.control_min_period);
    network_configuration_byte_swap(configuration.control_max_period);
    network_configuration_byte_swap(configuration.position_relevance);
    network_configuration_byte_swap(configuration.netdebug_bar_maximum_count);
    for (s_simulation_range &entry : configuration.netdebug_axis_bounds)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.game_results_update_interval_msec);
    network_configuration_byte_swap(configuration.synchronous_client_block_duration_msec);
    network_configuration_byte_swap(configuration.simulation_action_persist_time);
    network_configuration_byte_swap(configuration.simulation_event_projectile_supercombine_request_fraction);
    network_configuration_byte_swap(configuration.maximum_catchup_views);
    network_configuration_byte_swap(configuration.simulation_join_timeout);
    network_configuration_byte_swap(configuration.simulation_host_join_minimum_wait_time);
    network_configuration_byte_swap(configuration.simulation_host_join_timeout);
    network_configuration_byte_swap(configuration.simulation_join_total_wait_timeout);
    network_configuration_byte_swap(configuration.simulation_pause_game_required_machines_fraction);
    network_configuration_byte_swap(configuration.simulation_join_activation_blocking_machines_fraction);
    network_configuration_byte_swap(configuration.simulation_maximum_catchup_attempts);
    network_configuration_byte_swap(configuration.simulation_catchup_failure_timeout);
    network_configuration_byte_swap(configuration.simulation_client_join_failure_count);
    network_configuration_byte_swap(configuration.simulation_client_activation_failure_timeout);
    network_configuration_byte_swap(configuration.game_simulation_queue_danger_allocation_size_percentage);
    network_configuration_byte_swap(configuration.game_simulation_queue_danger_allocation_count_percentage);
    for (s_simulation_event_configuration &entry : configuration.simulation_events)
        network_configuration_byte_swap(entry);
    for (s_simulation_entity_configuration &entry : configuration.simulation_entities)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.simulation_position_update_object_corrective_accept_tolerance);
    network_configuration_byte_swap(configuration.simulation_position_update_object_predicted_accept_tolerance);
    network_configuration_byte_swap(configuration.simulation_position_update_vehicle_corrective_accept_tolerance);
    network_configuration_byte_swap(configuration.simulation_position_update_vehicle_predicted_accept_tolerance);
    network_configuration_byte_swap(configuration.position_update_recent_seconds);
    network_configuration_byte_swap(configuration.position_update_minimum_distance);
    network_configuration_byte_swap(configuration.weapon_trigger_recent_spew_time);
    network_configuration_byte_swap(configuration.weapon_prediction_delay_timer);
    network_configuration_byte_swap(configuration.weapon_predicted_fire_allow_ratio);
    network_configuration_byte_swap(configuration.weapon_predicted_fire_always_allow_threshold);
    network_configuration_byte_swap(configuration.replication_event_maximum_blocked_time);
    network_configuration_byte_swap(configuration.replication_base_non_player_motion_priority);
    network_configuration_byte_swap(configuration.replication_max_priority_threshold);
    network_configuration_byte_swap(configuration.replication_max_priority);
    network_configuration_byte_swap(configuration.replication_medium_priority_base);
    network_configuration_byte_swap(configuration.replication_medium_priority_relevance_scale);
    network_configuration_byte_swap(configuration.replication_min_priority_base);
    network_configuration_byte_swap(configuration.replication_min_priority_relevance_scale);
    network_configuration_byte_swap(configuration.replication_maximum_requests_to_send_in_one_frame);
    network_configuration_byte_swap(configuration.session_recreate_timeout_msec);
    network_configuration_byte_swap(configuration.join_request_interval_msec);
    network_configuration_byte_swap(configuration.join_secure_connection_timeout_msec);
    network_configuration_byte_swap(configuration.join_initial_update_timeout_msec);
    network_configuration_byte_swap(configuration.join_time_to_hold_in_join_queue_msec);
    network_configuration_byte_swap(configuration.join_notify_client_join_in_queue_interval_msec);
    network_configuration_byte_swap(configuration.join_abort_interval_msec);
    network_configuration_byte_swap(configuration.join_abort_timeout_msec);
    network_configuration_byte_swap(configuration.host_rejoin_accept_timeout_msec);
    network_configuration_byte_swap(configuration.leave_timeout_msec);
    network_configuration_byte_swap(configuration.leave_request_interval_msec);
    network_configuration_byte_swap(configuration.host_handoff_initiate_timeout_msec);
    network_configuration_byte_swap(configuration.host_handoff_selection_delay_msec);
    network_configuration_byte_swap(configuration.host_handoff_selection_timeout_msec);
    network_configuration_byte_swap(configuration.host_transition_timeout_msec);
    network_configuration_byte_swap(configuration.host_reestablish_timeout_msec);
    network_configuration_byte_swap(configuration.host_reestablish_maximum_send_to_original_host_delay_msec);
    network_configuration_byte_swap(configuration.election_failsafe_timeout_msec);
    network_configuration_byte_swap(configuration.election_peer_timeout_msec);
    network_configuration_byte_swap(configuration.election_ignore_dissension_msec);
    network_configuration_byte_swap(configuration.guaranteed_election_send_interval_msec);
    network_configuration_byte_swap(configuration.time_synchronization_interval_msec);
    network_configuration_byte_swap(configuration.time_synchronization_retry_msec);
    network_configuration_byte_swap(configuration.minimum_election_send_interval_msec);
    network_configuration_byte_swap(configuration.allow_third_party_host_elections);
    network_configuration_byte_swap(configuration.observer);
    network_configuration_byte_swap(configuration.delivery);
    network_configuration_byte_swap(configuration.packet_statistics_interval);
    network_configuration_byte_swap(configuration.sequence_advance_rate);
    network_configuration_byte_swap(configuration.discard_ancient_reply_sequence_threshold);
    network_configuration_byte_swap(configuration.packet_skipped_outoforder_threshold);
    network_configuration_byte_swap(configuration.retain_lost_packets_msec);
    network_configuration_byte_swap(configuration.latency_average_gain_bits);
    network_configuration_byte_swap(configuration.latency_deviation_gain_bits);
    network_configuration_byte_swap(configuration.timeout_deviations);
    network_configuration_byte_swap(configuration.timeout_minimum_tolerance_msec);
    network_configuration_byte_swap(configuration.timeout_minimum_msec);
    network_configuration_byte_swap(configuration.inactive_timeout_deviations);
    network_configuration_byte_swap(configuration.inactive_timeout_minimum_tolerance_msec);
    network_configuration_byte_swap(configuration.inactive_timeout_minimum_msec);
    network_configuration_byte_swap(configuration.initial_latency_minimum_msec);
    network_configuration_byte_swap(configuration.initial_latency_average_msec);
    network_configuration_byte_swap(configuration.initial_latency_deviation_msec);
    network_configuration_byte_swap(configuration.initial_timeout_msec);
    network_configuration_byte_swap(configuration.backoff_increment_msec);
    network_configuration_byte_swap(configuration.backoff_max_msec);
    network_configuration_byte_swap(configuration.backoff_decrement_msec);
    network_configuration_byte_swap(configuration.bandwidth_warning_latency_multiplier);
    network_configuration_byte_swap(configuration.bandwidth_warning_latency_minimum_increase);
    network_configuration_byte_swap(configuration.address_resolution_timeout_msec);
    for (long &entry : configuration.transport_qos_probe_count)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.qos_probe_bps)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.qos_upstream_cap_upstream_modifier_percentage);
    network_configuration_byte_swap(configuration.qos_upstream_cap_correction_modifier);
    network_configuration_byte_swap(configuration.push_to_talk_inactivity_threshold_seconds);
    network_configuration_byte_swap(configuration.maximum_push_to_talk_time_seconds);
    network_configuration_byte_swap(configuration.open_channel_player_count);
    network_configuration_byte_swap(configuration.ui_upload_record_threshold);
    network_configuration_byte_swap(configuration.ui_upload_time_threshold);
    network_configuration_byte_swap(configuration.betrayal_decrement_time);
    network_configuration_byte_swap(configuration.eject_decrement_time);
    network_configuration_byte_swap(configuration.betrayal_cutoff);
    network_configuration_byte_swap(configuration.ejection_cutoff);
    network_configuration_byte_swap(configuration.friendly_assist_amount);
    network_configuration_byte_swap(configuration.network_heap_large_size);
    network_configuration_byte_swap(configuration.network_heap_small_size);
    network_configuration_byte_swap(configuration.allow_matchmaking_abort_interval_msec);
    network_configuration_byte_swap(configuration.networked_playback_maximum_player_count);
    network_configuration_byte_swap(configuration.basic_training_completion_minimum_games_completed);
    network_configuration_byte_swap(configuration.basic_training_completion_minimum_experience);
    for (long &entry : configuration.bonus_skill_level_wins_required)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.experience_for_rank)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.skill_for_rank)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.hopper_experience_for_rank)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.hopper_skill_for_rank)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.alpha_ui_level);
    network_configuration_byte_swap(configuration.maximum_multiplayer_split_screen);
    network_configuration_byte_swap(configuration.minidump_generation);
    network_configuration_byte_swap(configuration.lsp_configuration);
    for (s_map_information &entry : configuration.map_list)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.determinism_version);
    network_configuration_byte_swap(configuration.determinism_compatible_version);
}
#endif

// 0x8f698


// PC broadband observer, bandwidth, and entity-relevance overrides.
// Applied after default initialization and after Live network_configuration_135.bin (TU0: _125)
// downloads so Live hopper/skill/rank/banhammer tables are preserved without
// clobbering PC broadband limits with 2007 Xbox 360 constraints.
static void apply_pc_broadband_network_configuration(s_network_configuration *config)
{
#if !defined(_XBOX) || defined(__clang__)
    // Allow six seconds of silence plus time for a heartbeat and scheduler jitter.
    const long receive_grace_msec = 10000;
    if (config->observer.connection_drop_receive_timeout < receive_grace_msec)
        config->observer.connection_drop_receive_timeout = receive_grace_msec;
    if (config->observer.synchronous_connection_drop_receive_timeout < receive_grace_msec)
        config->observer.synchronous_connection_drop_receive_timeout = receive_grace_msec;
    if (config->election_peer_timeout_msec < receive_grace_msec)
        config->election_peer_timeout_msec = receive_grace_msec;
    if (config->full_qos_timeout_msec < receive_grace_msec)
        config->full_qos_timeout_msec = receive_grace_msec;
    if (config->join_secure_connection_timeout_msec < receive_grace_msec)
        config->join_secure_connection_timeout_msec = receive_grace_msec;
    if (config->delivery.establish_timeout_msec < receive_grace_msec)
        config->delivery.establish_timeout_msec = receive_grace_msec;

    // The map table says which maps Matchmaking knows about: each machine reports the maps it has as one bit per
    // table entry, and a playlist's game is only eligible when its map is in the table and every machine in the group
    // has it. The table built in here and the one the server sends list the disc maps only, so no game on a
    // downloadable map could ever be picked: playlists played only on those (Grifball, the Mythic and DLC lists)
    // gathered a full group, found no game to play, broke the group up and searched again, for ever.
    // The downloadable maps are added after whatever is there, always in this order, so every machine gives a map
    // the same bit. A table that already lists one keeps its own entry for it.
    static const long k_downloadable_map_ids[] = {
        410, 440, 470, 480, 490, 500, 520, 580, 590, 600, 720, 730, 740,
    };
    for (long i = 0; i < (long)(sizeof(k_downloadable_map_ids) / sizeof(k_downloadable_map_ids[0])); ++i) {
        long free_index = -1;
        bool listed = false;
        for (long index = 0; index < 32 && !listed; ++index) {
            if (config->map_list[index].map_id == k_downloadable_map_ids[i])
                listed = true;
            else if (config->map_list[index].map_id == -1 && free_index == -1)
                free_index = index;
        }
        if (!listed && free_index != -1) {
            config->map_list[free_index].map_id = k_downloadable_map_ids[i];
            config->map_list[free_index].map_status = 0;
        }
    }
#endif
    config->observer.voice_maximum_packet_rate = 30.0f;
    config->observer.stream_minimum_bps = 0x4000;
    config->observer.stream_initial_bps = 0x10000;
    config->observer.stream_out_of_game_upstream_bandwidth_bps = 0x40000;
    config->observer.stream_distributed_client_upstream_bandwidth_bps = 0x60000;
    config->observer.stream_distributed_host_upstream_bandwidth_bps = 0x60000;
    config->observer.stream_initial_total_bps_unreliable = 0x200000;
    config->observer.stream_initial_total_bps_reliable = 0x180000;
    config->observer.stream_maximum_bps = 0x1000000;
    config->observer.stream_minimum_great_bandwidth_bps = 0x60000;
    config->observer.stream_bandwidth_step_bps = 0x20000;
    config->observer.maximum_aggressive_total_growth_bandwidth_bps = 0x40000;
    config->observer.maximum_cautious_total_growth_bandwidth_bps = 0x40000;
    config->observer.stream_initial_startup_msec = 100;
    config->observer.stream_throughput_satiated_bandwidth_bps = 0x40000;

    config->simulation_entities[14].update_configuration.maximum_period = 200; // biped
    config->simulation_entities[18].update_configuration.maximum_period = 200; // vehicle
    config->simulation_entities[19].update_configuration.maximum_period = 100; // projectile
    static const long k_item_record_indices[] = { 13, 15, 16, 17, 20, 21 };
    for (long i = 0; i < (long)(sizeof(k_item_record_indices) / sizeof(k_item_record_indices[0])); ++i) {
        s_simulation_entity_update_configuration &update = config->simulation_entities[k_item_record_indices[i]].update_configuration;
        update.minimum_period = 33;
        update.maximum_period = 300;
    }
    config->simulation_position_update_object_corrective_accept_tolerance = 1.5f;
    config->simulation_position_update_object_predicted_accept_tolerance = 1.25f;
}

// @address 0x9f560 network_configuration_update
extern "C" void network_configuration_update(void)
{
    bool changed = false;
    if (g_network_configuration_update_version != network_session_interface_get_online_url_version()) {
        g_network_configuration_update_version = network_session_interface_get_online_url_version();
        changed = true;
    }
    if (changed) {
        s_network_http_buffer_url url;
        url.url_string[0] = 0;
        url.m_service_type = 0;
        url.cachable_type = 0;
        url.m_request_type = 0;
        url.m_untracked_cache_lifetime_seconds = 0x258;
        online_url_set_base_path((c_online_url_string *)&url);
        ((c_static_string<256> *)url.url_string)->append_print("network_configuration_%03u.bin", 135);
        url.m_request_type = 0;
        url.cachable_type = 1;
        http_buffer_downloader_set_url(&g_network_configuration_state.download.m_downloader, &url);
    }
    g_network_configuration_state.download.m_downloader.get_data();
    if (g_network_configuration_state.last_processed_retry_count == g_network_configuration_state.download.m_downloader.m_attempt_index)
        return;
    // TU2 polls the downloader once more before reading the result.
    g_network_configuration_state.download.m_downloader.get_data();
    void *out_data;
    unsigned long out_data_size;
    switch (network_configuration_try_and_get_data(&g_network_configuration_state.download, &out_data, &out_data_size)) {
    case 0:
    case 3:
    case 4:
        g_network_configuration_state.download_failed = true;
        break;
    case 2:
        if (out_data != 0
#if !defined(_XBOX) || defined(__clang__)
            && out_data_size == sizeof(g_network_configuration)
#endif
        ) {
            memcpy(&g_network_configuration, out_data, sizeof(g_network_configuration));
#if !defined(_XBOX) || defined(__clang__)
            network_configuration_byte_swap(g_network_configuration);
#endif
            apply_pc_broadband_network_configuration(&g_network_configuration);
            g_network_configuration_state.download_failed = false;
            g_network_configuration_state.downloaded_data_valid = true;
            break;
        }
        g_network_configuration_state.download_failed = true;
        break;
    case 1:
    default:
        return;
    }
    g_network_configuration_state.last_processed_retry_count = g_network_configuration_state.download.m_downloader.m_attempt_index;
}

// @address 0x3bb3e8 ?network_configuration_initialize_private@@YAX_N@Z
void network_configuration_initialize_private(bool unused)
{
    s_network_configuration *block = &g_network_configuration;
    memset(block, 0, sizeof(*block));
    block->master_catalog_file_download_interval_msec = 3600000;
    block->required_file_invalidation_check_interval_msec = 5000;
    block->bandwidth.bandwidth_outlier_discard_fraction = 0.25f;
    block->required_file_download_retry_interval_msec = 5000;
    block->bandwidth.bandwidth_tracking_maximum_satiation = 0.5f;
    block->bandwidth.bandwidth_minimum_measurement_count = 2;
    block->bandwidth.bandwidth_safety_margin_bps = 0x5000;
    block->bandwidth.bandwidth_minimum_known_good_bps = 0xc800;
    block->bandwidth.bandwidth_tracking_minimum_duration_msec = 300000;
    block->bandwidth.bandwidth_dispute_minimum_count = 5;
    block->bandwidth.bandwidth_dispute_threshold_bps = 0x10000;
    block->bandwidth.bandwidth_dispute_increase_bps = 0x8000;
    block->bandwidth.host_speculative_migration_check_interval_msec = 30000;
    block->bandwidth.host_speculative_migration_check_interval_custom_msec = 30000;
    block->bandwidth.host_speculative_migration_check_interval_matchmaking_msec = 30000;
    block->bandwidth.host_speculative_migration_remigrate_interval_msec = 60000;
    block->bandwidth.host_speculative_migration_required_lobby_peer_connectivity_difference = 1;
    block->bandwidth.host_speculative_migration_required_match_host_rating_difference = 0;
    block->bandwidth.host_speculative_migration_required_match_host_bandwidth_difference = 0;
    block->bandwidth.host_speculative_migration_required_custom_host_rating_difference = 0;
    block->bandwidth.host_speculative_migration_required_custom_host_bandwidth_difference = 1;
    block->bandwidth.host_preference_latency_table[0] = 0;
    block->bandwidth.host_preference_latency_table[1] = 15;
    block->bandwidth.host_preference_latency_table[2] = 15;
    block->bandwidth.host_preference_latency_table[3] = 14;
    block->bandwidth.host_preference_latency_table[4] = 13;
    block->bandwidth.host_preference_latency_table[5] = 12;
    block->bandwidth.host_preference_latency_table[6] = 11;
    block->bandwidth.host_preference_latency_table[7] = 10;
    block->bandwidth.host_preference_latency_table[8] = 9;
    block->bandwidth.host_preference_latency_table[9] = 8;
    block->bandwidth.host_preference_latency_table[10] = 7;
    block->bandwidth.host_preference_latency_table[11] = 6;
    block->bandwidth.host_preference_latency_table[12] = 5;
    block->bandwidth.host_preference_latency_table[13] = 4;
    block->bandwidth.host_preference_latency_table[14] = 3;
    block->bandwidth.host_preference_latency_table[15] = 2;
    block->bandwidth.host_preference_latency_table[16] = 1;
    block->bandwidth.host_preference_latency_table[17] = 0;
    block->bandwidth.host_preference_latency_table[18] = 0;
    block->bandwidth.host_preference_latency_table[19] = 0;
    block->bandwidth.host_preference_local_user_table[0] = 3;
    block->bandwidth.host_preference_local_user_table[1] = 2;
    block->bandwidth.host_preference_local_user_table[2] = 1;
    block->bandwidth.host_preference_local_user_table[3] = 0;
    block->bandwidth.host_preferences[0].connectivity_multiplier = 0x10000000;
    block->bandwidth.host_preferences[0].host_bonus = 1;
    block->bandwidth.host_preferences[0].desired_hostable_peers_multiplier = 0;
    block->bandwidth.host_preferences[0].maximum_hostable_peers_multiplier = 0;
    block->bandwidth.host_preferences[0].unbounded_hostable_peers_multiplier = 0;
    block->bandwidth.host_preferences[0].latency_table_multiplier = 0;
    block->bandwidth.host_preferences[0].gamestate_bonus = 0;
    block->bandwidth.host_preferences[0].open_nat_bonus = 0x100000;
    block->bandwidth.host_preferences[0].hard_drive_bonus = 0x10000;
    block->bandwidth.host_preferences[0].local_user_table_multiplier = 0;
    block->bandwidth.host_preferences[0].host_rating_multiplier = 0;
    block->bandwidth.host_preferences[0].connectivity_rating_multiplier = 0x1000000;
    block->bandwidth.host_preferences[0].synchronous_hostable_peers_multiplier = 0;
    block->bandwidth.host_preferences[1].connectivity_multiplier = 0x10000000;
    block->bandwidth.host_preferences[1].host_bonus = 1;
    block->bandwidth.host_preferences[1].desired_hostable_peers_multiplier = 0x1000000;
    block->bandwidth.host_preferences[1].maximum_hostable_peers_multiplier = 256;
    block->bandwidth.host_preferences[1].unbounded_hostable_peers_multiplier = 16;
    block->bandwidth.host_preferences[1].latency_table_multiplier = 0x1000;
    block->bandwidth.host_preferences[1].gamestate_bonus = 4;
    block->bandwidth.host_preferences[1].open_nat_bonus = 0;
    block->bandwidth.host_preferences[1].hard_drive_bonus = 2;
    block->bandwidth.host_preferences[1].local_user_table_multiplier = 0x10000;
    block->bandwidth.host_preferences[1].host_rating_multiplier = 0x100000;
    block->bandwidth.host_preferences[1].connectivity_rating_multiplier = 0;
    block->bandwidth.host_preferences[1].synchronous_hostable_peers_multiplier = 0;
    block->bandwidth.host_preferences[2].connectivity_multiplier = 0x10000000;
    block->bandwidth.host_preferences[2].host_bonus = 1;
    block->bandwidth.host_preferences[2].desired_hostable_peers_multiplier = 0x1000000;
    block->bandwidth.host_preferences[2].maximum_hostable_peers_multiplier = 2048;
    block->bandwidth.host_preferences[2].unbounded_hostable_peers_multiplier = 128;
    block->bandwidth.host_preferences[2].latency_table_multiplier = 0x8000;
    block->bandwidth.host_preferences[2].gamestate_bonus = 4;
    block->bandwidth.host_preferences[2].open_nat_bonus = 8;
    block->bandwidth.host_preferences[2].hard_drive_bonus = 2;
    block->bandwidth.host_preferences[2].local_user_table_multiplier = 0x80000;
    block->bandwidth.host_preferences[2].host_rating_multiplier = 0x200000;
    block->bandwidth.host_preferences[2].connectivity_rating_multiplier = 16;
    block->bandwidth.host_preferences[2].synchronous_hostable_peers_multiplier = 0;
    block->bandwidth.host_preferences[3].connectivity_multiplier = 0x10000000;
    block->bandwidth.host_preferences[3].host_bonus = 1;
    block->bandwidth.host_preferences[3].desired_hostable_peers_multiplier = 0;
    block->bandwidth.host_preferences[3].maximum_hostable_peers_multiplier = 0;
    block->bandwidth.host_preferences[3].unbounded_hostable_peers_multiplier = 16;
    block->bandwidth.host_preferences[3].latency_table_multiplier = 0x1000;
    block->bandwidth.host_preferences[3].gamestate_bonus = 4;
    block->bandwidth.host_preferences[3].open_nat_bonus = 0;
    block->bandwidth.host_preferences[3].hard_drive_bonus = 2;
    block->bandwidth.host_preferences[3].local_user_table_multiplier = 0x10000;
    block->bandwidth.host_preferences[3].host_rating_multiplier = 0x100000;
    block->bandwidth.host_preferences[3].connectivity_rating_multiplier = 0;
    block->bandwidth.host_preferences[3].synchronous_hostable_peers_multiplier = 0x1000000;
    block->bandwidth.host_preference_connectivity_rankings_spread = 5;
    block->bandwidth.host_preference_host_rankings_spread = 10;
    for (long i = 0; i <= 16; i++)
    {
        long a;
        long b;
        if (i <= 1)
        {
            a = 0;
            b = 0;
        }
        else
        {
            long x;
            long y;
            if (i < 4)
            {
                x = 0x2000;
                y = 0xa000;
            }
            else
            {
                float t = (float)(i - 4) * (1.0f / 12.0f);
                float fx = t * 9216.0f + 8192.0f;
                float fy = t * 30720.0f + 40960.0f;
                x = (long)(fx + 0.5f);
                y = (long)(fy + 0.5f);
            }
            a = (i - 1) * x + 0x3c00;
            b = (i - 1) * y + 0xf000;
        }
        if (i > 0)
            block->upstream_bandwidth_absolute_minimum_bps[i] = a;
        block->upstream_bandwidth_requirement_bps[i] = a;
        block->upstream_bandwidth_desired_bps[i] = b;
    }
    block->minimum_player_restricted_count = 8;
    block->minimum_host_upstream_bandwidth_bps = 0x20000;
    block->matchmaking_strict_nat_host_percentage = 0.25f;
    block->minimum_host_downstream_bandwidth_bps = 0x20000;
    block->matchmaking_desirability.average_mu_range_for_desirability_bonus = 0.5f;
    block->minimum_host_delegation_advantage_bps = 0x2800;
    block->search_stage_strict_skill_initial_mu_range = 0.05f;
    block->good_host_upstream_bandwidth_bps = 0x40000;
    block->search_stage_strict_skill_final_mu_range = 0.5f;
    block->good_host_downstream_bandwidth_bps = 0x40000;
    block->minimum_voice_repeater_upstream_bandwidth_bps = 0x20000;
    block->minimum_voice_repeater_downstream_bandwidth_bps = 0x20000;
    block->voice_channel_bandwidth_bps = 0x3000;
    block->network_session_migration_disband_timeout_msec = 10000;
    block->network_session_migration_wait_timeout_msec = 30000;
    block->join_remote_squad_player_reservation_timeout_msec = 30000;
    block->request_migration_start_rety_interval_msec = 100;
    block->request_migration_abort_rety_interval_msec = 100;
    block->joining_search_qos_bps = 0x10000;
    block->join_timeout_msec = 10000;
    block->desperation_wait_time_seconds = 180;
    block->perform_nat_check = 0;
    block->matchmaking_start_failure_wait_time_ms = 5000;
    block->matchmaking_find_match_joinable_session_threshold = 10;
    block->matchmaking_find_match_join_wait_time_ms = 4000;
    block->matchmaking_search_give_up_time_seconds = 600;
    block->matchmaking_find_match_search_results_stale_ms = 25000;
    block->matchmaking_gather_join_wait_time_ms = 15000;
    block->join_request_wait_time_ms = 3000;
    block->prepare_map_display_map_during_loading = 1;
    block->prepare_map_veto_timer_seconds = 10;
    block->prepare_map_minimum_load_time_seconds = 5;
    block->prepare_map_countdown_timer_seconds = 5;
    block->prepare_map_vetoed_countdown_timer_seconds = 5;
    block->prepare_map_veto_failed_countdown_timer_seconds = 5;
    block->end_match_write_stats_boot_threshold_seconds = 30;
    block->arbitration_wait_for_establishment_and_connectivity_threshold_seconds = 60;
    block->arbitration_wait_for_completion_threshold_seconds = 30;
    block->post_match_return_to_pre_game_lobby = 0;
    block->post_match_stats_refresh_time = 5;
    block->warning_toast_minimum_time_seconds = 14400;
    block->simulation_aborted_host_delay_ms = 4000;
    block->simulation_aborted_peer_delay_ms = 8000;
    block->unsuitable_session_cache_count = 250;
    block->qos_bps = 0x10000;
    block->default_qos_refresh_interval_msec = 20000;
    block->full_qos_timeout_msec = 5000;
    block->maximum_target_sessions_per_default_qos_task = 1;
    block->maximum_qos_tasks = 5;
    block->matchmaking_desirability.add_to_match_desirability_bonus = 10;
    block->matchmaking_desirability.combined_player_count_per_player_desirability_bonus = 15;
    block->matchmaking_desirability.fill_out_match_desirability_bonus = 75;
    block->matchmaking_desirability.needed_party_size_desirability_bonus = 50;
    block->matchmaking_desirability.gather_time_bonus_threshold_seconds = 30;
    block->matchmaking_desirability.gather_time_desirability_bonus = 25;
    block->matchmaking_desirability.search_time_bonus_threshold_seconds = 30;
    block->matchmaking_desirability.search_time_desirability_bonus = 25;
    block->matchmaking_desirability.average_skill_range_for_desirability_bonus = 2;
    block->matchmaking_desirability.average_skill_desirability_bonus_factor = 50;
    block->matchmaking_desirability.average_mu_desirability_bonus_factor = 50;
    block->matchmaking_desirability.average_experience_rank_range_for_desirability_bonus = 3;
    block->matchmaking_desirability.average_experience_rank_desirability_bonus_factor = 50;
    block->matchmaking_desirability.good_host_desirability_bonus = 10;
    block->matchmaking_desirability.language_match_desirability_bonus = 10;
    block->matchmaking_desirability.gamer_region_match_desirability_bonus = 10;
    block->matchmaking_desirability.gamer_zone_match_desirability_bonus = 10;
    block->matchmaking_desirability.quitter_match_desirability_bonus = 10;
    block->matchmaking_desirability.dlc_match_desirability_bonus = 10;
    block->matchmaking_desirability.maximum_ping_for_desirability_bonus = 400;
    block->matchmaking_desirability.ping_desirability_bonus_interval = 50;
    block->matchmaking_desirability.desirability_bonus_per_ping_interval = 50;
    block->session_search_wait_time_ms = 1000;
    block->failed_session_search_wait_time_ms = 5000;
    block->final_session_search_query_minimum_time_ms = 10000;
    block->search_stage_strict_skill_round_limit = 5;
    block->search_stage_strict_skill_initial_desired_skill_range = 0;
    block->search_stage_strict_skill_final_desired_skill_range = 3;
    block->search_stage_strict_skill_initial_average_skill_range = 0;
    block->search_stage_strict_skill_final_average_skill_range = 2;
    block->search_stage_strict_skill_initial_average_experience_rank_range = 0;
    block->search_stage_any_final_mu_range = 6.0f;
    block->search_stage_strict_skill_connection_threshold_ms = 150;
    block->search_stage_skill_round_limit = 3;
    block->search_stage_skill_connection_threshold_ms = 180;
    block->search_stage_any_round_limit = 4;
    block->search_stage_any_final_connection_threshold_ms = 1000;
    block->search_stage_any_final_average_skill_range = 10;
    block->search_stage_any_final_desired_skill_range = 50;
    block->leaderboard_consecutive_failed_download_threshold = 3;
    block->leaderboard_milliseconds_between_failed_downloads = 5000;
    block->leaderboard_milliseconds_between_consecutive_failed_downloads = 300000;
    block->leaderboard_refresh_request_wait_time_ms = 5000;
    block->peer_properties_interval_msec = 1000;
    block->user_addition_interval_msec = 1000;
    block->user_removal_interval_msec = 1000;
    block->user_properties_interval_msec = 1000;
    block->local_specific_parameter_propagation_msec = 5000;
    block->ready_for_next_match_wait_time_milliseconds = 2000;
    block->stat_replication_wait_threshold_milliseconds = 5000;
    block->qos_listener_update_interval = 100;
    block->disabled_qos_reply_bandwidth_bps = 0x4000;
    block->squad_out_of_game_qos_reply_bandwidth_bps = 0x8000;
    block->squad_in_game_qos_reply_bandwidth_bps = 0x4000;
    block->group_out_of_game_qos_reply_bandwidth_bps = 0x10000;
    block->group_in_game_qos_reply_bandwidth_bps = 0x4000;
    block->maximum_players_in_coop = 4;
    block->maximum_players_in_forge = 8;
    block->machine_file_refresh_seconds = 900;
    block->machine_file_refresh_threshold_seconds = 30;
    block->user_file_refresh_seconds = 900;
    block->user_file_refresh_threshold_seconds = 30;
    block->host_chance_reduction_percentage = 50;
    block->idle_controller_timeout_seconds = 120;
    network_configuration_initialize_simulation_constants();
    block->replication_event_maximum_blocked_time = 20000;
    block->replication_base_non_player_motion_priority = 0.5f;
    block->replication_max_priority_threshold = 1000;
    block->replication_max_priority = 0.84f;
    block->replication_medium_priority_base = 0.62f;
    block->replication_maximum_requests_to_send_in_one_frame = 0;
    block->replication_medium_priority_relevance_scale = 0.25f;
    block->replication_min_priority_base = 0.32f;
    block->replication_min_priority_relevance_scale = 0.3f;
    network_configuration_initialize_observer_constants();
    block->session_recreate_timeout_msec = 15000;
    block->join_request_interval_msec = 1000;
    block->join_secure_connection_timeout_msec = 8000;
    block->join_initial_update_timeout_msec = 16000;
    block->join_time_to_hold_in_join_queue_msec = 60000;
    block->join_notify_client_join_in_queue_interval_msec = 2000;
    block->join_abort_interval_msec = 200;
    block->join_abort_timeout_msec = 1000;
    block->host_rejoin_accept_timeout_msec = 6000;
    block->leave_timeout_msec = 1500;
    block->leave_request_interval_msec = 500;
    block->host_handoff_initiate_timeout_msec = 10000;
    block->host_handoff_selection_delay_msec = 30000;
    block->host_handoff_selection_timeout_msec = 60000;
    block->host_transition_timeout_msec = 10000;
    block->host_reestablish_timeout_msec = 15000;
    block->host_reestablish_maximum_send_to_original_host_delay_msec = 10000;
    block->election_failsafe_timeout_msec = 45000;
    block->election_peer_timeout_msec = 4000;
    block->election_ignore_dissension_msec = 6000;
    block->guaranteed_election_send_interval_msec = 1000;
    block->time_synchronization_interval_msec = 120000;
    block->time_synchronization_retry_msec = 5000;
    block->minimum_election_send_interval_msec = 500;
    block->allow_third_party_host_elections = 1;
    block->delivery.connect_request_interval_msec = 500;
    block->delivery.connect_request_count = 3;
    block->delivery.connect_request_timeout_msec = 2000;
    block->delivery.establish_timeout_msec = 6000;
    block->packet_statistics_interval = 5000;
    block->sequence_advance_rate = 20;
    block->discard_ancient_reply_sequence_threshold = 64;
    block->packet_skipped_outoforder_threshold = 3;
    block->retain_lost_packets_msec = 5000;
    block->latency_average_gain_bits = 3;
    block->latency_deviation_gain_bits = 2;
    block->bandwidth_warning_latency_multiplier = 3.0f;
    block->push_to_talk_inactivity_threshold_seconds = 1.0f;
    block->maximum_push_to_talk_time_seconds = 10.0f;
    block->betrayal_cutoff = 2.9999f;
    block->timeout_deviations = 4;
    block->timeout_minimum_tolerance_msec = 80;
    block->timeout_minimum_msec = 150;
    block->inactive_timeout_deviations = 2;
    block->inactive_timeout_minimum_tolerance_msec = 15;
    block->inactive_timeout_minimum_msec = 50;
    block->initial_latency_minimum_msec = 9999;
    block->initial_latency_average_msec = 150;
    block->initial_latency_deviation_msec = 1000;
    block->initial_timeout_msec = 200;
    block->backoff_increment_msec = 100;
    block->backoff_max_msec = 700;
    block->backoff_decrement_msec = 200;
    block->bandwidth_warning_latency_minimum_increase = 400;
    block->address_resolution_timeout_msec = 10000;
    block->transport_qos_probe_count[1] = 4;
    block->transport_qos_probe_count[0] = 0;
    block->qos_probe_bps[1] = 0x4000;
    block->qos_probe_bps[0] = 0x1000;
    block->qos_upstream_cap_enabled = 1;
    block->qos_upstream_cap_upstream_modifier_percentage = 75;
    block->qos_upstream_cap_correction_modifier = 4;
    block->clients_can_be_preferred_consumers_of_voice_repeater = false;
    block->open_channel_player_count = 4;
    block->ui_upload_record_threshold = 350;
    block->ui_upload_time_threshold = 600000;
    block->record_uploads_prevent_game_from_starting = 0;
    block->betrayal_decrement_time = 600000;
    block->eject_decrement_time = 3600000;
    block->ejection_cutoff = 2;
    block->network_heap_large_size = 0x180000;
    block->network_heap_small_size = 0x180000;
    block->allow_matchmaking_abort_interval_msec = 60000;
    block->networked_playback_maximum_player_count = 4;
    block->basic_training_completion_minimum_games_completed = 10;
    block->basic_training_completion_minimum_experience = 5;
    // The initial fill uses the skill level count as its byte count.
    memset(&block->bonus_skill_level_wins_required[0], -1, k_network_configuration_skill_level_count);
    block->bonus_skill_level_wins_required[0] = 0;
    block->bonus_skill_level_wins_required[1] = 1;
    block->bonus_skill_level_wins_required[2] = 2;
    block->bonus_skill_level_wins_required[3] = 5;
    block->bonus_skill_level_wins_required[4] = 9;
    block->experience_for_rank[4] = 1;
    block->experience_for_rank[8] = 2;
    block->experience_for_rank[9] = 3;
    block->experience_for_rank[12] = 5;
    block->experience_for_rank[13] = 7;
    block->experience_for_rank[16] = 10;
    block->experience_for_rank[17] = 15;
    block->experience_for_rank[20] = 20;
    block->experience_for_rank[21] = 30;
    block->experience_for_rank[22] = 40;
    block->experience_for_rank[24] = 50;
    block->experience_for_rank[25] = 60;
    block->experience_for_rank[26] = 150;
    block->experience_for_rank[27] = 300;
    block->experience_for_rank[28] = 70;
    block->experience_for_rank[29] = 85;
    block->experience_for_rank[30] = 200;
    block->experience_for_rank[31] = 400;
    block->experience_for_rank[32] = 100;
    block->experience_for_rank[33] = 150;
    block->experience_for_rank[34] = 300;
    block->experience_for_rank[35] = 600;
    block->experience_for_rank[36] = 200;
    block->experience_for_rank[37] = 300;
    block->experience_for_rank[38] = 600;
    block->experience_for_rank[39] = 1200;
    block->experience_for_rank[40] = 300;
    block->experience_for_rank[41] = 450;
    block->experience_for_rank[42] = 900;
    block->experience_for_rank[43] = 1800;
    block->experience_for_rank[44] = 400;
    block->experience_for_rank[45] = 600;
    block->experience_for_rank[46] = 1200;
    block->experience_for_rank[47] = 2400;
    block->experience_for_rank[48] = 500;
    block->experience_for_rank[49] = 1000;
    block->experience_for_rank[50] = 2000;
    block->experience_for_rank[51] = 4000;
    block->experience_for_rank[52] = 600;
    block->experience_for_rank[53] = 1200;
    block->experience_for_rank[54] = 2500;
    block->experience_for_rank[55] = 5000;
    block->skill_for_rank[0] = 0;
    block->skill_for_rank[1] = 0;
    block->skill_for_rank[2] = 0;
    block->skill_for_rank[3] = 0;
    block->skill_for_rank[4] = 0;
    block->skill_for_rank[5] = 0;
    block->skill_for_rank[6] = 0;
    block->skill_for_rank[7] = 10;
    block->skill_for_rank[8] = 20;
    block->skill_for_rank[9] = 30;
    block->skill_for_rank[10] = 35;
    block->skill_for_rank[11] = 40;
    block->skill_for_rank[12] = 45;
    block->skill_for_rank[13] = 50;
    block->hopper_experience_for_rank[4] = 1;
    block->hopper_experience_for_rank[8] = 2;
    block->hopper_experience_for_rank[9] = 3;
    block->hopper_experience_for_rank[12] = 4;
    block->hopper_experience_for_rank[13] = 5;
    block->hopper_experience_for_rank[16] = 7;
    block->hopper_experience_for_rank[17] = 10;
    block->hopper_experience_for_rank[20] = 12;
    block->hopper_experience_for_rank[21] = 15;
    block->hopper_experience_for_rank[22] = 20;
    block->hopper_experience_for_rank[24] = 25;
    block->hopper_experience_for_rank[25] = 30;
    block->hopper_experience_for_rank[26] = 35;
    block->hopper_experience_for_rank[27] = 40;
    block->hopper_experience_for_rank[28] = 50;
    block->hopper_experience_for_rank[29] = 60;
    block->hopper_experience_for_rank[30] = 70;
    block->hopper_experience_for_rank[31] = 85;
    block->hopper_experience_for_rank[32] = 100;
    block->hopper_experience_for_rank[33] = 110;
    block->hopper_experience_for_rank[34] = 120;
    block->hopper_experience_for_rank[35] = 135;
    block->hopper_experience_for_rank[36] = 150;
    block->hopper_experience_for_rank[37] = 160;
    block->hopper_experience_for_rank[38] = 170;
    block->hopper_experience_for_rank[39] = 185;
    block->hopper_experience_for_rank[40] = 200;
    block->hopper_experience_for_rank[41] = 225;
    block->hopper_experience_for_rank[42] = 250;
    block->hopper_experience_for_rank[43] = 275;
    block->hopper_experience_for_rank[44] = 300;
    block->hopper_experience_for_rank[45] = 325;
    block->hopper_experience_for_rank[46] = 350;
    block->hopper_experience_for_rank[47] = 375;
    block->hopper_experience_for_rank[48] = 400;
    block->hopper_experience_for_rank[49] = 425;
    block->hopper_experience_for_rank[50] = 450;
    block->hopper_experience_for_rank[51] = 475;
    block->hopper_experience_for_rank[52] = 500;
    block->hopper_experience_for_rank[53] = 1000;
    block->hopper_experience_for_rank[54] = 1500;
    block->hopper_experience_for_rank[55] = 2000;
    for (long i = 0; i < 14; i++)
        block->hopper_skill_for_rank[i] = 0;
    block->disable_game = 0;
    block->disable_custom_games = 0;
    block->maximum_multiplayer_split_screen = 4;
    block->alpha_ui_level = 1;
    block->display_crash_handling_ui = 0;
    block->minidump_generation = 2;
    block->lsp_configuration.port_range_start = 1001;
    block->lsp_configuration.port_range_count = 2;
    block->lsp_configuration.server_retry_count = 3;
    block->lsp_configuration.search_results_fresh_milliseconds = 300000;
    block->lsp_configuration.recent_activity_milliseconds = 60000;
    {
        s_map_information *entry = block->map_list;
        for (long i = 0; i < 32; i++, entry++)
        {
            entry->map_id = -1;
            entry->map_status = 0;
            entry->dlc_path_index = -1;
            entry->dlc_pack = 0;
        }
    }
    block->map_list[0].map_id = 380;
    block->map_list[1].map_id = 300;
    block->map_list[2].map_id = 390;
    block->map_list[3].map_id = 310;
    block->map_list[4].map_id = 320;
    block->map_list[5].map_id = 330;
    block->map_list[6].map_id = 340;
    block->map_list[7].map_id = 350;
    block->map_list[8].map_id = 400;
    block->map_list[9].map_id = 360;
    block->map_list[10].map_id = 30;
    block->map_list[11].map_id = 301;
    block->map_list[12].map_id = 302;
    block->map_list[13].map_id = 303;
    // TU2: 301-303 are marked available, and the downloadable maps are listed with their map pack.
    block->map_list[11].map_status = 1;
    block->map_list[12].map_status = 1;
    block->map_list[13].map_status = 1;
    {
        static const long k_tu2_map_table_defaults[18][3] =
        {
            // map_id, dlc_path_index, dlc_pack
            { 410, 0, 1 },
            { 420, -1, 0 },
            { 430, -1, 0 },
            { 440, 4, 3 },
            { 450, -1, 0 },
            { 460, -1, 0 },
            { 470, 1, 2 },
            { 480, 0, 1 },
            { 490, 3, 3 },
            { 500, 3, 3 },
            { 510, -1, 0 },
            { 520, 1, 2 },
            { 580, 0, 1 },
            { 590, 1, 2 },
            { 600, 2, 0 },
            { 720, 4, 3 },
            { 730, 3, 3 },
            { 740, 4, 3 },
        };
        for (long i = 0; i < 18; i++)
        {
            s_map_information *entry = &block->map_list[14 + i];
            entry->map_id = k_tu2_map_table_defaults[i][0];
            entry->map_status = 1;
            entry->dlc_path_index = k_tu2_map_table_defaults[i][1];
            entry->dlc_pack = k_tu2_map_table_defaults[i][2];
        }
    }
    {
        // The first byte of each name has its top bit set, exactly as stored in TU2's image.
        static const char *const k_map_pack_package_names[5] =
        {
            "\xC1" "625E0D7ED51ADDA217AD5F150C843988717E9BD4D",
            "\xB3" "6F0FA570C01BA9F0FED91C6FAEDF2035AAACC244D",
            "\xC5" "1AE0F002B64A4D0043DC696ADB2208752C8DFDC4D",
            "\xC6" "8D38D3EA9983BD6C9E364ADDFF7E380A998AE5C4D",
            "\xC6" "CFE205A564DD53376FC3EFD5C58E93A597D9E434D",
        };
        for (long i = 0; i < 16; i++)
        {
            strncpy(block->dlc_paths[i], i < 5 ? k_map_pack_package_names[i] : "\xB4" "FEEDFEEDFEEDFEED",
                sizeof(block->dlc_paths[i]));
            block->dlc_paths[i][sizeof(block->dlc_paths[i]) - 1] = 0;
        }
    }
    block->allow_no_hdd_network_coop = 0;
    block->allow_matched_hdd_network_coop = 0;
    block->disallow_cross_language_coop = 0;
    block->disable_prefer_good_connection_changes = 0;
    block->allow_vidmaster_alpha_achievement = 0;
    block->determinism_version = 4;
    block->determinism_compatible_version = 1;
    apply_pc_broadband_network_configuration(block);
}
