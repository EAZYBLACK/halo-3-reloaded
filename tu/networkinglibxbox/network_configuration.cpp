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
    s_simulation_event_relevance_entry *events = g_network_configuration.event_relevance;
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
        g_network_configuration.records[entity_index].creation.constant_priority = base_priority;
    }
    g_network_configuration.records[11].creation.constant_priority = base_priority;
    g_network_configuration.records[10].creation.minimum_priority = 0.5f;
    g_network_configuration.records[10].creation.maximum_priority = 0.8f;
    g_network_configuration.records[10].creation.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.records[14].creation.minimum_priority = 0.5f;
    g_network_configuration.records[14].creation.maximum_priority = 0.8f;
    g_network_configuration.records[14].creation.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.records[19].creation.minimum_priority = 0.4f;
    g_network_configuration.records[19].creation.maximum_priority = 0.8f;
    g_network_configuration.records[19].creation.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.records[18].creation.minimum_priority = 0.35f;
    g_network_configuration.records[18].creation.maximum_priority = 0.8f;
    g_network_configuration.records[18].creation.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.records[20].creation.minimum_priority = 0.1f;
    g_network_configuration.records[20].creation.maximum_priority = 0.8f;
    g_network_configuration.records[20].creation.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.records[15].creation.minimum_priority = 0.1f;
    g_network_configuration.records[15].creation.maximum_priority = base_priority;
    g_network_configuration.records[15].creation.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.records[16].creation.minimum_priority = 0.1f;
    g_network_configuration.records[16].creation.maximum_priority = base_priority;
    g_network_configuration.records[16].creation.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.records[21].creation.minimum_priority = 0.1f;
    g_network_configuration.records[21].creation.maximum_priority = 0.65f;
    g_network_configuration.records[21].creation.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.records[12].creation.minimum_priority = 0.1f;
    g_network_configuration.records[12].creation.maximum_priority = 0.65f;
    g_network_configuration.records[12].creation.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.records[13].creation.minimum_priority = 0.1f;
    g_network_configuration.records[13].creation.maximum_priority = 0.65f;
    g_network_configuration.records[13].creation.creation_zero_relevance_distance = 100.0f;
    g_network_configuration.records[17].creation.minimum_priority = 0.1f;
    g_network_configuration.records[17].creation.maximum_priority = 0.6f;
    g_network_configuration.records[17].creation.creation_zero_relevance_distance = 100.0f;
    return;
}

static __forceinline void simulation_entity_update_initialize_defaults(s_network_configuration *updates)
{
    for (long i = 0; i <= 9; i++) {
        updates->records[i].update.relevance.upper = 1.0f;
        updates->records[i].update.relevance.lower = 0.6f;
        updates->records[i].update.minimum_period = 0;
        updates->records[i].update.maximum_period = 1000;
        updates->records[i].update.normal_maximum_priority = 0.2f;
        updates->records[i].update.delayed_time_threshold = 1000;
        updates->records[i].update.normal_minimum_priority = 0.05f;
        updates->records[i].update.delayed_maximum_priority = 0.67f;
        updates->records[i].update.delayed_minimum_priority = 0.2f;
        updates->records[i].update.maximum_priority = 0.8f;
        updates->records[i].update.zero_relevance_distance = 100.0f;
    }
}
// @address 0x3bc978 ?network_configuration_initialize_simulation_entity_update_constants@@YAXXZ
void network_configuration_initialize_simulation_entity_update_constants()
{
    s_network_configuration *updates = &g_network_configuration;
    simulation_entity_update_initialize_defaults(updates);
    updates->records[11].update.relevance.upper = 1.0f;
    updates->records[11].update.relevance.lower = 0.6f;
    updates->records[11].update.minimum_period = 0;
    updates->records[11].update.maximum_period = 1000;
    updates->records[11].update.normal_maximum_priority = 0.2f;
    updates->records[11].update.normal_minimum_priority = 0.1f;
    updates->records[11].update.delayed_time_threshold = 1000;
    updates->records[11].update.delayed_maximum_priority = 0.67f;
    updates->records[10].update.minimum_period = 0;
    updates->records[11].update.delayed_minimum_priority = 0.35f;
    updates->records[10].update.maximum_period = 1000;
    updates->records[11].update.maximum_priority = 0.8f;
    updates->records[10].update.delayed_time_threshold = 1000;
    updates->records[11].update.zero_relevance_distance = 100.0f;
    updates->records[14].update.minimum_period = 0;
    updates->records[10].update.relevance.upper = 1.0f;
    updates->records[14].update.maximum_period = 800;
    updates->records[10].update.relevance.lower = 0.6f;
    updates->records[14].update.delayed_time_threshold = 1000;
    updates->records[10].update.normal_maximum_priority = 0.2f;
    updates->records[18].update.minimum_period = 0;
    updates->records[10].update.normal_minimum_priority = 0.1f;
    updates->records[18].update.maximum_period = 800;
    updates->records[10].update.delayed_maximum_priority = 0.67f;
    updates->records[18].update.delayed_time_threshold = 1000;
    updates->records[10].update.delayed_minimum_priority = 0.35f;
    updates->records[19].update.minimum_period = 0;
    updates->records[10].update.maximum_priority = 0.8f;
    updates->records[19].update.maximum_period = 500;
    updates->records[10].update.zero_relevance_distance = 100.0f;
    updates->records[19].update.delayed_time_threshold = 1000;
    updates->records[14].update.relevance.upper = 1.0f;
    updates->records[21].update.minimum_period = 200;
    updates->records[14].update.relevance.lower = 0.6f;
    updates->records[21].update.maximum_period = 1000;
    updates->records[14].update.normal_maximum_priority = 0.55f;
    updates->records[21].update.delayed_time_threshold = 1000;
    updates->records[14].update.normal_minimum_priority = 0.32f;
    updates->records[20].update.minimum_period = 200;
    updates->records[14].update.delayed_maximum_priority = 0.7f;
    updates->records[20].update.maximum_period = 1000;
    updates->records[14].update.delayed_minimum_priority = 0.55f;
    updates->records[20].update.delayed_time_threshold = 1000;
    updates->records[14].update.maximum_priority = 0.83f;
    updates->records[14].update.zero_relevance_distance = 100.0f;
    updates->records[14].update.player_priority = 0.9f;
    updates->records[14].update.dead_priority = 0.9f;
    updates->records[18].update.relevance.upper = 1.0f;
    updates->records[18].update.relevance.lower = 0.6f;
    updates->records[18].update.normal_maximum_priority = 0.55f;
    updates->records[18].update.normal_minimum_priority = 0.25f;
    updates->records[18].update.delayed_maximum_priority = 0.7f;
    updates->records[18].update.delayed_minimum_priority = 0.55f;
    updates->records[18].update.maximum_priority = 0.83f;
    updates->records[18].update.zero_relevance_distance = 100.0f;
    updates->records[18].update.in_motion_by_unit = 0.1f;
    updates->records[19].update.relevance.upper = 1.0f;
    updates->records[19].update.relevance.lower = 0.6f;
    updates->records[19].update.normal_maximum_priority = 0.6f;
    updates->records[19].update.normal_minimum_priority = 0.3f;
    updates->records[19].update.delayed_maximum_priority = 0.73f;
    updates->records[19].update.delayed_minimum_priority = 0.6f;
    updates->records[19].update.maximum_priority = 0.82f;
    updates->records[19].update.zero_relevance_distance = 100.0f;
    updates->records[21].update.relevance.upper = 1.0f;
    updates->records[21].update.relevance.lower = 0.8f;
    updates->records[21].update.normal_maximum_priority = 0.23f;
    updates->records[21].update.normal_minimum_priority = 0.13f;
    updates->records[21].update.delayed_maximum_priority = 0.67f;
    updates->records[21].update.delayed_minimum_priority = 0.23f;
    updates->records[21].update.maximum_priority = 0.8f;
    updates->records[21].update.zero_relevance_distance = 100.0f;
    updates->records[20].update.relevance.upper = 1.0f;
    updates->records[20].update.relevance.lower = 0.8f;
    updates->records[20].update.normal_maximum_priority = 0.23f;
    updates->records[20].update.normal_minimum_priority = 0.1f;
    updates->records[20].update.delayed_maximum_priority = 0.72f;
    updates->records[20].update.delayed_minimum_priority = 0.2f;
    updates->records[20].update.maximum_priority = 0.82f;
    updates->records[20].update.zero_relevance_distance = 100.0f;
    updates->records[15].update.minimum_period = 200;
    updates->records[15].update.relevance.upper = 1.0f;
    updates->records[15].update.maximum_period = 1000;
    updates->records[15].update.relevance.lower = 0.8f;
    updates->records[15].update.delayed_time_threshold = 1000;
    updates->records[15].update.normal_maximum_priority = 0.23f;
    updates->records[16].update.minimum_period = 200;
    updates->records[15].update.normal_minimum_priority = 0.1f;
    updates->records[16].update.maximum_period = 1000;
    updates->records[15].update.delayed_maximum_priority = 0.67f;
    updates->records[16].update.delayed_time_threshold = 1000;
    updates->records[15].update.delayed_minimum_priority = 0.3f;
    updates->records[12].update.minimum_period = 0;
    updates->records[15].update.maximum_priority = 0.82f;
    updates->records[12].update.maximum_period = 1000;
    updates->records[15].update.zero_relevance_distance = 100.0f;
    updates->records[12].update.delayed_time_threshold = 1000;
    updates->records[16].update.relevance.upper = 1.0f;
    updates->records[13].update.minimum_period = 200;
    updates->records[16].update.relevance.lower = 0.8f;
    updates->records[13].update.maximum_period = 1000;
    updates->records[16].update.normal_maximum_priority = 0.23f;
    updates->records[13].update.delayed_time_threshold = 1000;
    updates->records[16].update.normal_minimum_priority = 0.1f;
    updates->records[17].update.minimum_period = 200;
    updates->records[16].update.delayed_maximum_priority = 0.67f;
    updates->records[17].update.maximum_period = 1000;
    updates->records[16].update.delayed_minimum_priority = 0.3f;
    updates->records[17].update.delayed_time_threshold = 1000;
    updates->records[16].update.maximum_priority = 0.82f;
    updates->records[16].update.zero_relevance_distance = 100.0f;
    updates->records[12].update.relevance.upper = 1.0f;
    updates->records[12].update.relevance.lower = 0.6f;
    updates->records[12].update.normal_maximum_priority = 0.2f;
    updates->records[12].update.normal_minimum_priority = 0.05f;
    updates->records[12].update.delayed_maximum_priority = 0.63f;
    updates->records[12].update.delayed_minimum_priority = 0.2f;
    updates->records[12].update.maximum_priority = 0.8f;
    updates->records[12].update.zero_relevance_distance = 100.0f;
    updates->records[13].update.relevance.upper = 1.0f;
    updates->records[13].update.relevance.lower = 0.8f;
    updates->records[13].update.normal_maximum_priority = 0.24f;
    updates->records[13].update.normal_minimum_priority = 0.1f;
    updates->records[13].update.delayed_maximum_priority = 0.67f;
    updates->records[13].update.delayed_minimum_priority = 0.3f;
    updates->records[13].update.maximum_priority = 0.83f;
    updates->records[13].update.zero_relevance_distance = 100.0f;
    updates->records[17].update.relevance.upper = 1.0f;
    updates->records[17].update.relevance.lower = 0.6f;
    updates->records[17].update.normal_maximum_priority = 0.19f;
    updates->records[17].update.normal_minimum_priority = 0.04f;
    updates->records[17].update.delayed_maximum_priority = 0.6f;
    updates->records[17].update.delayed_minimum_priority = 0.19f;
    updates->records[17].update.maximum_priority = 0.79f;
    updates->records[17].update.zero_relevance_distance = 100.0f;
}

// @address 0x3bccf8 ?network_configuration_initialize_simulation_constants@@YAXXZ
void network_configuration_initialize_simulation_constants(void)
{
    s_network_configuration *block = &g_network_configuration;
    block->entity_relevance.zoom_cosine[0] = 0.994f;
    block->control_probe_time = 0;
    block->entity_relevance.zoom_relevance[0] = 0.95f;
    block->control_recover_time = 1000;
    block->entity_relevance.zoom_cosine[1] = 0.999f;
    block->maximum_value = 6;
    block->entity_relevance.zoom_relevance[1] = 1.0f;
    block->ranges[0].first = 60;
    block->control_growth_base = 100.0f;
    block->ranges[0].second = 800;
    block->control_growth_shift = 1.0f;
    block->ranges[1].first = 20;
    block->control_maximum_growth_shift = 0.6f;
    block->ranges[1].second = 2;
    block->position_relevance.distance_to_player_threshold = 1.0f;
    block->ranges[2].first = 30;
    block->position_relevance.aiming_vector_high_tolerance = 0.99f;
    block->ranges[2].second = 6;
    block->position_relevance.aiming_vector_medium_tolerance = 0.5f;
    block->ranges[3].first = 0;
    block->position_relevance.distance_to_player_medium_tolerance = 5.0f;
    block->ranges[3].second = 20;
    block->game_results_update_interval = 10000;
    block->simulation_actor_control_timeout = 2.0f;
    block->synchronous_client_block_duration_msec = 5000;
    block->projectile_supercombine_minimum_fraction = 0.5f;
    block->maximum_catchup_views = 8;
    block->simulation_join_active_fraction = 0.25f;
    block->simulation_join_timeout = 45000;
    block->simulation_join_completion_threshold = 0.5f;
    block->simulation_join_partial_timeout = 30000;
    block->simulation_queue_allocated_bytes_limit = 0.9f;
    block->simulation_join_complete_timeout = 0x20f58;
    block->simulation_queue_allocated_elements_limit = 0.9f;
    block->simulation_join_total_timeout = 0x249f0;
    block->simulation_maximum_catchup_attempts = 3;
    block->simulation_catchup_retry_delay = 2000;
    block->simulation_maximum_join_attempts = 5;
    block->simulation_join_failure_timeout = 0x2bf20;
    network_configuration_initialize_simulation_event_constants();
    network_configuration_initialize_simulation_entity_creation_constants();
    network_configuration_initialize_simulation_entity_update_constants();
    s_network_configuration *tail = &g_network_configuration;
    tail->position_update_distance = 3.0f;
    tail->position_update_distance_remote = 2.5f;
    tail->vehicle_position_update_distance = 9.0f;
    tail->vehicle_position_update_distance_remote = 7.5f;
    tail->object_refresh_minimum_time = 5.0f;
    tail->object_refresh_minimum_distance = 0.25f;
    tail->trigger_mispredict_time = 0.1f;
    tail->weapon_ticks_seconds = 1.0f;
    tail->weapon_ticks_threshold = 0.66f;
    tail->weapon_ticks_minimum = 0.1f;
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
    usnzprintf(buffer, size, network_configuration_player_count_format(), g_network_configuration.maximum_theater_player_count);
    return true;
}

// 0x4f3360
extern "C" bool parse_xml_lobby_forge_max_players(void *, wchar_t *buffer, int size)
{
    usnzprintf(buffer, size, network_configuration_player_count_format(), g_network_configuration.maximum_map_editor_player_count);
    return true;
}

// 0x4f33a0
extern "C" bool parse_xml_lobby_coop_max_players(void *, wchar_t *buffer, int size)
{
    usnzprintf(buffer, size, network_configuration_player_count_format(), g_network_configuration.maximum_player_count);
    return true;
}

int network_configuration_get_player_class(s_player_profile_summary *profile)
{
    int result = 0;
    if (profile->highest_skill != -1 && !g_network_configuration_state.download_failed && g_network_configuration_state.downloaded_data_valid) {
        // TU2 (inlined in the NEW 0x221d38) checks the second rank table.
        if (profile->global_rank >= 7 && profile->highest_skill >= g_network_configuration.rank_experience_thresholds_v2[7])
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
static_assert(sizeof(s_network_configuration_map_entry) == 0x10, "Network configuration layout");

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
    for (float &entry : configuration.zoom_cosine)
        network_configuration_byte_swap(entry);
    for (float &entry : configuration.zoom_relevance)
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
    network_configuration_byte_swap(configuration.minimum_priority);
    network_configuration_byte_swap(configuration.maximum_priority);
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
    network_configuration_byte_swap(configuration.creation);
    network_configuration_byte_swap(configuration.update);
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
    network_configuration_byte_swap(configuration.connect_packet_interval);
    network_configuration_byte_swap(configuration.connect_packet_count);
    network_configuration_byte_swap(configuration.connect_timeout);
    network_configuration_byte_swap(configuration.establishment_timeout);
}

static void network_configuration_byte_swap(s_lsp_configuration &configuration)
{
    network_configuration_byte_swap(configuration.port_range_start);
    network_configuration_byte_swap(configuration.port_range_count);
    network_configuration_byte_swap(configuration.server_retry_count);
    network_configuration_byte_swap(configuration.search_results_fresh_milliseconds);
    network_configuration_byte_swap(configuration.recent_activity_milliseconds);
}

static void network_configuration_byte_swap(s_network_configuration_map_entry &configuration)
{
    network_configuration_byte_swap(configuration.map_id);
    network_configuration_byte_swap(configuration.map_status);
    network_configuration_byte_swap(configuration.map_pack_index);
    network_configuration_byte_swap(configuration.map_pack_type);
}

static void network_configuration_byte_swap(s_network_configuration &configuration)
{
    network_configuration_byte_swap(configuration.request_cache_clear_interval);
    network_configuration_byte_swap(configuration.required_file_invalidation_check_interval_msec);
    network_configuration_byte_swap(configuration.required_file_download_retry_interval_msec);
    network_configuration_byte_swap(configuration.bandwidth);
    for (long &entry : configuration.upstream_bandwidth_absolute_minimum_bps)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.machine_capacity_bandwidth_thresholds)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.player_capacity_bandwidth_thresholds)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.matchmaking_host_minimum_machine_capacity);
    network_configuration_byte_swap(configuration.matchmaking_host_minimum_upstream_bandwidth);
    network_configuration_byte_swap(configuration.matchmaking_host_minimum_downstream_bandwidth);
    network_configuration_byte_swap(configuration.matchmaking_host_upstream_bandwidth_improvement);
    network_configuration_byte_swap(configuration.matchmaking_good_host_upstream_bandwidth);
    network_configuration_byte_swap(configuration.matchmaking_good_host_downstream_bandwidth);
    network_configuration_byte_swap(configuration.minimum_voice_repeater_upstream_bandwidth);
    network_configuration_byte_swap(configuration.minimum_voice_repeater_downstream_bandwidth);
    network_configuration_byte_swap(configuration.minimum_bandwidth_bps);
    network_configuration_byte_swap(configuration.join_host_timeout);
    network_configuration_byte_swap(configuration.join_disband_timeout);
    network_configuration_byte_swap(configuration.squad_join_timeout);
    network_configuration_byte_swap(configuration.request_migration_start_rety_interval_msec);
    network_configuration_byte_swap(configuration.request_migration_abort_rety_interval_msec);
    network_configuration_byte_swap(configuration.joining_search_qos_bps);
    network_configuration_byte_swap(configuration.group_join_timeout);
    network_configuration_byte_swap(configuration.desperation_wait_time_seconds);
    network_configuration_byte_swap(configuration.matchmaking_strict_nat_host_percentage);
    network_configuration_byte_swap(configuration.squad_start_failure_give_up_time_msec);
    network_configuration_byte_swap(configuration.minimum_joinable_sessions);
    network_configuration_byte_swap(configuration.join_delay);
    network_configuration_byte_swap(configuration.search_stale_timeout);
    network_configuration_byte_swap(configuration.search_join_delay);
    network_configuration_byte_swap(configuration.stream_period);
    network_configuration_byte_swap(configuration.group_join_delay);
    network_configuration_byte_swap(configuration.matchmaking_veto_countdown);
    network_configuration_byte_swap(configuration.matchmaking_loading_timeout);
    network_configuration_byte_swap(configuration.matchmaking_verify_countdown);
    network_configuration_byte_swap(configuration.matchmaking_ready_countdown);
    network_configuration_byte_swap(configuration.matchmaking_loading_countdown);
    network_configuration_byte_swap(configuration.end_game_write_stats_timeout_seconds);
    network_configuration_byte_swap(configuration.matchmaking_arbitration_registration_timeout_seconds);
    network_configuration_byte_swap(configuration.matchmaking_arbitration_completion_timeout_seconds);
    network_configuration_byte_swap(configuration.post_match_leaderboard_refresh_countdown);
    network_configuration_byte_swap(configuration.nat_warning_interval_seconds);
    network_configuration_byte_swap(configuration.simulation_abort_host_timeout);
    network_configuration_byte_swap(configuration.simulation_abort_peer_timeout);
    network_configuration_byte_swap(configuration.unsuitable_count);
    network_configuration_byte_swap(configuration.qos_bandwidth);
    network_configuration_byte_swap(configuration.qos_refresh_interval);
    network_configuration_byte_swap(configuration.qos_timeout);
    network_configuration_byte_swap(configuration.maximum_qos_target_count);
    network_configuration_byte_swap(configuration.session_qos_target_limit);
    network_configuration_byte_swap(configuration.matchmaking_desirability);
    network_configuration_byte_swap(configuration.search_start_delay);
    network_configuration_byte_swap(configuration.search_stage_timeout);
    network_configuration_byte_swap(configuration.search_final_delay);
    network_configuration_byte_swap(configuration.strict_skill_steps);
    network_configuration_byte_swap(configuration.strict_mu_delta_start);
    network_configuration_byte_swap(configuration.strict_mu_delta_end);
    network_configuration_byte_swap(configuration.strict_skill_range_start);
    network_configuration_byte_swap(configuration.strict_skill_range_end);
    network_configuration_byte_swap(configuration.strict_skill_level_delta_start);
    network_configuration_byte_swap(configuration.strict_skill_level_delta_end);
    network_configuration_byte_swap(configuration.strict_experience_delta_start);
    network_configuration_byte_swap(configuration.maximum_latency);
    network_configuration_byte_swap(configuration.skill_steps);
    network_configuration_byte_swap(configuration.skill_limit);
    network_configuration_byte_swap(configuration.matchmaking_search_state_timeout);
    network_configuration_byte_swap(configuration.any_maximum_latency);
    network_configuration_byte_swap(configuration.any_mu_delta);
    network_configuration_byte_swap(configuration.any_skill_level_delta);
    network_configuration_byte_swap(configuration.search_stage_any_final_desired_skill_range);
    network_configuration_byte_swap(configuration.leaderboard_query_failure_count);
    network_configuration_byte_swap(configuration.leaderboard_query_retry_delay_msec);
    network_configuration_byte_swap(configuration.leaderboard_query_maximum_retry_delay_msec);
    network_configuration_byte_swap(configuration.leaderboard_refresh_msec);
    network_configuration_byte_swap(configuration.peer_properties_update_interval);
    network_configuration_byte_swap(configuration.player_add_interval);
    network_configuration_byte_swap(configuration.player_remove_interval);
    network_configuration_byte_swap(configuration.user_properties_update_interval);
    network_configuration_byte_swap(configuration.film_reset_interval);
    network_configuration_byte_swap(configuration.post_match_recover_time);
    network_configuration_byte_swap(configuration.post_match_settle_time);
    network_configuration_byte_swap(configuration.qos_reply_update_interval);
    network_configuration_byte_swap(configuration.qos_reply_bandwidth_limit);
    network_configuration_byte_swap(configuration.squad_qos_reply_bandwidth_limit);
    network_configuration_byte_swap(configuration.squad_pregame_qos_reply_bandwidth_limit);
    network_configuration_byte_swap(configuration.group_qos_reply_bandwidth_limit);
    network_configuration_byte_swap(configuration.group_in_game_qos_reply_bandwidth_bps);
    network_configuration_byte_swap(configuration.maximum_player_count);
    network_configuration_byte_swap(configuration.maximum_map_editor_player_count);
    network_configuration_byte_swap(configuration.machine_file_timeout_seconds);
    network_configuration_byte_swap(configuration.machine_file_refresh_seconds);
    network_configuration_byte_swap(configuration.user_file_timeout_msec);
    network_configuration_byte_swap(configuration.user_file_request_timeout_msec);
    network_configuration_byte_swap(configuration.qos_quality_scale);
    network_configuration_byte_swap(configuration.controller_idle_timeout_seconds);
    network_configuration_byte_swap(configuration.entity_relevance);
    network_configuration_byte_swap(configuration.control_growth_base);
    network_configuration_byte_swap(configuration.control_growth_shift);
    network_configuration_byte_swap(configuration.control_maximum_growth_shift);
    network_configuration_byte_swap(configuration.control_probe_time);
    network_configuration_byte_swap(configuration.control_recover_time);
    network_configuration_byte_swap(configuration.position_relevance);
    network_configuration_byte_swap(configuration.maximum_value);
    for (s_simulation_range &entry : configuration.ranges)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.game_results_update_interval);
    network_configuration_byte_swap(configuration.synchronous_client_block_duration_msec);
    network_configuration_byte_swap(configuration.simulation_actor_control_timeout);
    network_configuration_byte_swap(configuration.projectile_supercombine_minimum_fraction);
    network_configuration_byte_swap(configuration.maximum_catchup_views);
    network_configuration_byte_swap(configuration.simulation_join_timeout);
    network_configuration_byte_swap(configuration.simulation_join_partial_timeout);
    network_configuration_byte_swap(configuration.simulation_join_complete_timeout);
    network_configuration_byte_swap(configuration.simulation_join_total_timeout);
    network_configuration_byte_swap(configuration.simulation_join_active_fraction);
    network_configuration_byte_swap(configuration.simulation_join_completion_threshold);
    network_configuration_byte_swap(configuration.simulation_maximum_catchup_attempts);
    network_configuration_byte_swap(configuration.simulation_catchup_retry_delay);
    network_configuration_byte_swap(configuration.simulation_maximum_join_attempts);
    network_configuration_byte_swap(configuration.simulation_join_failure_timeout);
    network_configuration_byte_swap(configuration.simulation_queue_allocated_bytes_limit);
    network_configuration_byte_swap(configuration.simulation_queue_allocated_elements_limit);
    for (s_simulation_event_configuration &entry : configuration.event_relevance)
        network_configuration_byte_swap(entry);
    for (s_simulation_entity_configuration &entry : configuration.records)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.position_update_distance);
    network_configuration_byte_swap(configuration.position_update_distance_remote);
    network_configuration_byte_swap(configuration.vehicle_position_update_distance);
    network_configuration_byte_swap(configuration.vehicle_position_update_distance_remote);
    network_configuration_byte_swap(configuration.object_refresh_minimum_time);
    network_configuration_byte_swap(configuration.object_refresh_minimum_distance);
    network_configuration_byte_swap(configuration.trigger_mispredict_time);
    network_configuration_byte_swap(configuration.weapon_ticks_seconds);
    network_configuration_byte_swap(configuration.weapon_ticks_threshold);
    network_configuration_byte_swap(configuration.weapon_ticks_minimum);
    network_configuration_byte_swap(configuration.event_timeout);
    network_configuration_byte_swap(configuration.default_priority);
    network_configuration_byte_swap(configuration.stale_timeout);
    network_configuration_byte_swap(configuration.stale_priority);
    network_configuration_byte_swap(configuration.stale_offset);
    network_configuration_byte_swap(configuration.stale_scale);
    network_configuration_byte_swap(configuration.current_offset);
    network_configuration_byte_swap(configuration.current_scale);
    network_configuration_byte_swap(configuration.replication_request_limit);
    network_configuration_byte_swap(configuration.managed_session_retry_interval);
    network_configuration_byte_swap(configuration.peer_join_request_check_interval);
    network_configuration_byte_swap(configuration.peer_join_secure_connection_timeout);
    network_configuration_byte_swap(configuration.peer_join_initial_update_timeout);
    network_configuration_byte_swap(configuration.join_queue_timeout);
    network_configuration_byte_swap(configuration.join_queue_acknowledge_period);
    network_configuration_byte_swap(configuration.peer_join_abort_check_interval);
    network_configuration_byte_swap(configuration.peer_join_abort_timeout);
    network_configuration_byte_swap(configuration.host_rejoin_accept_timeout_msec);
    network_configuration_byte_swap(configuration.peer_leave_timeout);
    network_configuration_byte_swap(configuration.peer_leave_request_check_interval);
    network_configuration_byte_swap(configuration.host_handoff_acknowledge_timeout);
    network_configuration_byte_swap(configuration.host_handoff_stabilize_timeout);
    network_configuration_byte_swap(configuration.host_handoff_timeout);
    network_configuration_byte_swap(configuration.host_handoff_transition_timeout);
    network_configuration_byte_swap(configuration.host_reestablish_acknowledge_timeout);
    network_configuration_byte_swap(configuration.host_reestablish_message_interval);
    network_configuration_byte_swap(configuration.election_timeout);
    network_configuration_byte_swap(configuration.election_peer_timeout);
    network_configuration_byte_swap(configuration.election_ignore_dissension_msec);
    network_configuration_byte_swap(configuration.election_message_interval);
    network_configuration_byte_swap(configuration.time_synchronization_interval_a);
    network_configuration_byte_swap(configuration.time_synchronization_interval_b);
    network_configuration_byte_swap(configuration.minimum_election_send_interval_msec);
    network_configuration_byte_swap(configuration.host_migration_on_channel_death);
    network_configuration_byte_swap(configuration.observer);
    network_configuration_byte_swap(configuration.delivery);
    network_configuration_byte_swap(configuration.packet_statistics_interval);
    network_configuration_byte_swap(configuration.connection_sequence_rate);
    network_configuration_byte_swap(configuration.connection_ancient_packet_threshold);
    network_configuration_byte_swap(configuration.connection_drop_threshold);
    network_configuration_byte_swap(configuration.connection_packet_retire_time);
    network_configuration_byte_swap(configuration.latency_average_gain_bits);
    network_configuration_byte_swap(configuration.latency_deviation_shift);
    network_configuration_byte_swap(configuration.stream_timeout_deviation_scale);
    network_configuration_byte_swap(configuration.stream_timeout_minimum_margin);
    network_configuration_byte_swap(configuration.stream_timeout_minimum);
    network_configuration_byte_swap(configuration.timeout_deviation_scale);
    network_configuration_byte_swap(configuration.timeout_minimum_margin);
    network_configuration_byte_swap(configuration.timeout_minimum);
    network_configuration_byte_swap(configuration.initial_latency_minimum_msec);
    network_configuration_byte_swap(configuration.initial_latency_average_msec);
    network_configuration_byte_swap(configuration.initial_latency_deviation);
    network_configuration_byte_swap(configuration.initial_timeout_msec);
    network_configuration_byte_swap(configuration.backoff_increment_msec);
    network_configuration_byte_swap(configuration.backoff_max_msec);
    network_configuration_byte_swap(configuration.backoff_decrement_msec);
    network_configuration_byte_swap(configuration.bandwidth_warning_latency_multiplier);
    network_configuration_byte_swap(configuration.bandwidth_warning_latency_minimum_increase);
    network_configuration_byte_swap(configuration.address_resolution_timeout_msec);
    for (long &entry : configuration.transport_qos_probe_count)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.transport_qos_bandwidth)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.upstream_cap_multiplier);
    network_configuration_byte_swap(configuration.upstream_cap_divisor);
    network_configuration_byte_swap(configuration.push_to_talk_idle_timeout);
    network_configuration_byte_swap(configuration.push_to_talk_timeout);
    network_configuration_byte_swap(configuration.maximum_voice_repeater_players);
    network_configuration_byte_swap(configuration.ui_upload_record_threshold);
    network_configuration_byte_swap(configuration.ui_upload_time_threshold);
    network_configuration_byte_swap(configuration.betrayal_decay_interval);
    network_configuration_byte_swap(configuration.quit_decay_interval);
    network_configuration_byte_swap(configuration.betrayal_threshold);
    network_configuration_byte_swap(configuration.ejection_cutoff);
    network_configuration_byte_swap(configuration.friendly_assist_amount);
    network_configuration_byte_swap(configuration.network_heap_large_size);
    network_configuration_byte_swap(configuration.network_heap_small_size);
    network_configuration_byte_swap(configuration.allow_matchmaking_abort_interval_msec);
    network_configuration_byte_swap(configuration.maximum_theater_player_count);
    network_configuration_byte_swap(configuration.basic_training_completion_minimum_games_completed);
    network_configuration_byte_swap(configuration.basic_training_completion_minimum_experience);
    for (long &entry : configuration.skill_level_experience_thresholds)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.rank_grade_thresholds)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.rank_experience_thresholds)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.rank_grade_thresholds_v2)
        network_configuration_byte_swap(entry);
    for (long &entry : configuration.rank_experience_thresholds_v2)
        network_configuration_byte_swap(entry);
    network_configuration_byte_swap(configuration.alpha_locked_down);
    network_configuration_byte_swap(configuration.maximum_players_per_peer);
    network_configuration_byte_swap(configuration.crash_minidump_mode);
    network_configuration_byte_swap(configuration.online_lsp);
    for (s_network_configuration_map_entry &entry : configuration.map_table)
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
    if (config->election_peer_timeout < receive_grace_msec)
        config->election_peer_timeout = receive_grace_msec;
    if (config->qos_timeout < receive_grace_msec)
        config->qos_timeout = receive_grace_msec;
    if (config->peer_join_secure_connection_timeout < receive_grace_msec)
        config->peer_join_secure_connection_timeout = receive_grace_msec;
    if (config->delivery.establishment_timeout < receive_grace_msec)
        config->delivery.establishment_timeout = receive_grace_msec;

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
            if (config->map_table[index].map_id == k_downloadable_map_ids[i])
                listed = true;
            else if (config->map_table[index].map_id == -1 && free_index == -1)
                free_index = index;
        }
        if (!listed && free_index != -1) {
            config->map_table[free_index].map_id = k_downloadable_map_ids[i];
            config->map_table[free_index].map_status = 0;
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

    config->records[14].update.maximum_period = 200; // biped
    config->records[18].update.maximum_period = 200; // vehicle
    config->records[19].update.maximum_period = 100; // projectile
    static const long k_item_record_indices[] = { 13, 15, 16, 17, 20, 21 };
    for (long i = 0; i < (long)(sizeof(k_item_record_indices) / sizeof(k_item_record_indices[0])); ++i) {
        s_simulation_entity_update_configuration &update = config->records[k_item_record_indices[i]].update;
        update.minimum_period = 33;
        update.maximum_period = 300;
    }
    config->position_update_distance = 1.5f;
    config->position_update_distance_remote = 1.25f;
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
    block->request_cache_clear_interval = 3600000;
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
    block->bandwidth.player_count_scores[0] = 3;
    block->bandwidth.player_count_scores[1] = 2;
    block->bandwidth.player_count_scores[2] = 1;
    block->bandwidth.player_count_scores[3] = 0;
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
        block->machine_capacity_bandwidth_thresholds[i] = a;
        block->player_capacity_bandwidth_thresholds[i] = b;
    }
    block->matchmaking_host_minimum_machine_capacity = 8;
    block->matchmaking_host_minimum_upstream_bandwidth = 0x20000;
    block->matchmaking_strict_nat_host_percentage = 0.25f;
    block->matchmaking_host_minimum_downstream_bandwidth = 0x20000;
    block->matchmaking_desirability.average_mu_range_for_desirability_bonus = 0.5f;
    block->matchmaking_host_upstream_bandwidth_improvement = 0x2800;
    block->strict_mu_delta_start = 0.05f;
    block->matchmaking_good_host_upstream_bandwidth = 0x40000;
    block->strict_mu_delta_end = 0.5f;
    block->matchmaking_good_host_downstream_bandwidth = 0x40000;
    block->minimum_voice_repeater_upstream_bandwidth = 0x20000;
    block->minimum_voice_repeater_downstream_bandwidth = 0x20000;
    block->minimum_bandwidth_bps = 0x3000;
    block->join_disband_timeout = 10000;
    block->join_host_timeout = 30000;
    block->squad_join_timeout = 30000;
    block->request_migration_start_rety_interval_msec = 100;
    block->request_migration_abort_rety_interval_msec = 100;
    block->joining_search_qos_bps = 0x10000;
    block->group_join_timeout = 10000;
    block->desperation_wait_time_seconds = 180;
    block->matchmaking_disallow_restricted_nat_hosts = 0;
    block->squad_start_failure_give_up_time_msec = 5000;
    block->minimum_joinable_sessions = 10;
    block->join_delay = 4000;
    block->stream_period = 600;
    block->search_stale_timeout = 25000;
    block->search_join_delay = 15000;
    block->group_join_delay = 3000;
    block->prepare_map_display_map_during_loading = 1;
    block->matchmaking_veto_countdown = 10;
    block->matchmaking_loading_timeout = 5;
    block->matchmaking_verify_countdown = 5;
    block->matchmaking_ready_countdown = 5;
    block->matchmaking_loading_countdown = 5;
    block->end_game_write_stats_timeout_seconds = 30;
    block->matchmaking_arbitration_registration_timeout_seconds = 60;
    block->matchmaking_arbitration_completion_timeout_seconds = 30;
    block->return_to_pre_game = 0;
    block->post_match_leaderboard_refresh_countdown = 5;
    block->nat_warning_interval_seconds = 14400;
    block->simulation_abort_host_timeout = 4000;
    block->simulation_abort_peer_timeout = 8000;
    block->unsuitable_count = 250;
    block->qos_bandwidth = 0x10000;
    block->qos_refresh_interval = 20000;
    block->qos_timeout = 5000;
    block->maximum_qos_target_count = 1;
    block->session_qos_target_limit = 5;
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
    block->search_start_delay = 1000;
    block->search_stage_timeout = 5000;
    block->search_final_delay = 10000;
    block->strict_skill_steps = 5;
    block->strict_skill_range_start = 0;
    block->strict_skill_range_end = 3;
    block->strict_skill_level_delta_start = 0;
    block->strict_skill_level_delta_end = 2;
    block->strict_experience_delta_start = 0;
    block->any_mu_delta = 6.0f;
    block->maximum_latency = 150;
    block->skill_steps = 3;
    block->skill_limit = 180;
    block->matchmaking_search_state_timeout = 4;
    block->any_maximum_latency = 1000;
    block->any_skill_level_delta = 10;
    block->search_stage_any_final_desired_skill_range = 50;
    block->leaderboard_query_failure_count = 3;
    block->leaderboard_query_retry_delay_msec = 5000;
    block->leaderboard_query_maximum_retry_delay_msec = 300000;
    block->leaderboard_refresh_msec = 5000;
    block->peer_properties_update_interval = 1000;
    block->player_add_interval = 1000;
    block->player_remove_interval = 1000;
    block->user_properties_update_interval = 1000;
    block->film_reset_interval = 5000;
    block->post_match_recover_time = 2000;
    block->post_match_settle_time = 5000;
    block->qos_reply_update_interval = 100;
    block->qos_reply_bandwidth_limit = 0x4000;
    block->squad_qos_reply_bandwidth_limit = 0x8000;
    block->squad_pregame_qos_reply_bandwidth_limit = 0x4000;
    block->group_qos_reply_bandwidth_limit = 0x10000;
    block->group_in_game_qos_reply_bandwidth_bps = 0x4000;
    block->maximum_player_count = 4;
    block->maximum_map_editor_player_count = 8;
    block->machine_file_timeout_seconds = 900;
    block->machine_file_refresh_seconds = 30;
    block->user_file_timeout_msec = 900;
    block->user_file_request_timeout_msec = 30;
    block->qos_quality_scale = 50;
    block->controller_idle_timeout_seconds = 120;
    network_configuration_initialize_simulation_constants();
    block->event_timeout = 20000;
    block->default_priority = 0.5f;
    block->stale_timeout = 1000;
    block->stale_priority = 0.84f;
    block->stale_offset = 0.62f;
    block->replication_request_limit = 0;
    block->stale_scale = 0.25f;
    block->current_offset = 0.32f;
    block->current_scale = 0.3f;
    network_configuration_initialize_observer_constants();
    block->managed_session_retry_interval = 15000;
    block->peer_join_request_check_interval = 1000;
    block->peer_join_secure_connection_timeout = 8000;
    block->peer_join_initial_update_timeout = 16000;
    block->join_queue_timeout = 60000;
    block->join_queue_acknowledge_period = 2000;
    block->peer_join_abort_check_interval = 200;
    block->peer_join_abort_timeout = 1000;
    block->host_rejoin_accept_timeout_msec = 6000;
    block->peer_leave_timeout = 1500;
    block->peer_leave_request_check_interval = 500;
    block->host_handoff_acknowledge_timeout = 10000;
    block->host_handoff_stabilize_timeout = 30000;
    block->host_handoff_timeout = 60000;
    block->host_handoff_transition_timeout = 10000;
    block->host_reestablish_acknowledge_timeout = 15000;
    block->host_reestablish_message_interval = 10000;
    block->election_timeout = 45000;
    block->election_peer_timeout = 4000;
    block->election_ignore_dissension_msec = 6000;
    block->election_message_interval = 1000;
    block->time_synchronization_interval_a = 120000;
    block->time_synchronization_interval_b = 5000;
    block->minimum_election_send_interval_msec = 500;
    block->host_migration_on_channel_death = 1;
    block->delivery.connect_packet_interval = 500;
    block->delivery.connect_packet_count = 3;
    block->delivery.connect_timeout = 2000;
    block->delivery.establishment_timeout = 6000;
    block->packet_statistics_interval = 5000;
    block->connection_sequence_rate = 20;
    block->connection_ancient_packet_threshold = 64;
    block->connection_drop_threshold = 3;
    block->connection_packet_retire_time = 5000;
    block->latency_average_gain_bits = 3;
    block->latency_deviation_shift = 2;
    block->bandwidth_warning_latency_multiplier = 3.0f;
    block->push_to_talk_idle_timeout = 1.0f;
    block->push_to_talk_timeout = 10.0f;
    block->betrayal_threshold = 2.9999f;
    block->stream_timeout_deviation_scale = 4;
    block->stream_timeout_minimum_margin = 80;
    block->stream_timeout_minimum = 150;
    block->timeout_deviation_scale = 2;
    block->timeout_minimum_margin = 15;
    block->timeout_minimum = 50;
    block->initial_latency_minimum_msec = 9999;
    block->initial_latency_average_msec = 150;
    block->initial_latency_deviation = 1000;
    block->initial_timeout_msec = 200;
    block->backoff_increment_msec = 100;
    block->backoff_max_msec = 700;
    block->backoff_decrement_msec = 200;
    block->bandwidth_warning_latency_minimum_increase = 400;
    block->address_resolution_timeout_msec = 10000;
    block->transport_qos_probe_count[1] = 4;
    block->transport_qos_probe_count[0] = 0;
    block->transport_qos_bandwidth[1] = 0x4000;
    block->transport_qos_bandwidth[0] = 0x1000;
    block->cap_live_service_upstream = 1;
    block->upstream_cap_multiplier = 75;
    block->upstream_cap_divisor = 4;
    block->voice_repeater_enabled = false;
    block->maximum_voice_repeater_players = 4;
    block->ui_upload_record_threshold = 350;
    block->ui_upload_time_threshold = 600000;
    block->record_uploads_prevent_game_from_starting = 0;
    block->betrayal_decay_interval = 600000;
    block->quit_decay_interval = 3600000;
    block->ejection_cutoff = 2;
    block->network_heap_large_size = 0x180000;
    block->network_heap_small_size = 0x180000;
    block->allow_matchmaking_abort_interval_msec = 60000;
    block->maximum_theater_player_count = 4;
    block->basic_training_completion_minimum_games_completed = 10;
    block->basic_training_completion_minimum_experience = 5;
    // The initial fill uses the skill level count as its byte count.
    memset(&block->skill_level_experience_thresholds[0], -1, k_network_configuration_skill_level_count);
    block->skill_level_experience_thresholds[0] = 0;
    block->skill_level_experience_thresholds[1] = 1;
    block->skill_level_experience_thresholds[2] = 2;
    block->skill_level_experience_thresholds[3] = 5;
    block->skill_level_experience_thresholds[4] = 9;
    block->rank_grade_thresholds[4] = 1;
    block->rank_grade_thresholds[8] = 2;
    block->rank_grade_thresholds[9] = 3;
    block->rank_grade_thresholds[12] = 5;
    block->rank_grade_thresholds[13] = 7;
    block->rank_grade_thresholds[16] = 10;
    block->rank_grade_thresholds[17] = 15;
    block->rank_grade_thresholds[20] = 20;
    block->rank_grade_thresholds[21] = 30;
    block->rank_grade_thresholds[22] = 40;
    block->rank_grade_thresholds[24] = 50;
    block->rank_grade_thresholds[25] = 60;
    block->rank_grade_thresholds[26] = 150;
    block->rank_grade_thresholds[27] = 300;
    block->rank_grade_thresholds[28] = 70;
    block->rank_grade_thresholds[29] = 85;
    block->rank_grade_thresholds[30] = 200;
    block->rank_grade_thresholds[31] = 400;
    block->rank_grade_thresholds[32] = 100;
    block->rank_grade_thresholds[33] = 150;
    block->rank_grade_thresholds[34] = 300;
    block->rank_grade_thresholds[35] = 600;
    block->rank_grade_thresholds[36] = 200;
    block->rank_grade_thresholds[37] = 300;
    block->rank_grade_thresholds[38] = 600;
    block->rank_grade_thresholds[39] = 1200;
    block->rank_grade_thresholds[40] = 300;
    block->rank_grade_thresholds[41] = 450;
    block->rank_grade_thresholds[42] = 900;
    block->rank_grade_thresholds[43] = 1800;
    block->rank_grade_thresholds[44] = 400;
    block->rank_grade_thresholds[45] = 600;
    block->rank_grade_thresholds[46] = 1200;
    block->rank_grade_thresholds[47] = 2400;
    block->rank_grade_thresholds[48] = 500;
    block->rank_grade_thresholds[49] = 1000;
    block->rank_grade_thresholds[50] = 2000;
    block->rank_grade_thresholds[51] = 4000;
    block->rank_grade_thresholds[52] = 600;
    block->rank_grade_thresholds[53] = 1200;
    block->rank_grade_thresholds[54] = 2500;
    block->rank_grade_thresholds[55] = 5000;
    block->rank_experience_thresholds[0] = 0;
    block->rank_experience_thresholds[1] = 0;
    block->rank_experience_thresholds[2] = 0;
    block->rank_experience_thresholds[3] = 0;
    block->rank_experience_thresholds[4] = 0;
    block->rank_experience_thresholds[5] = 0;
    block->rank_experience_thresholds[6] = 0;
    block->rank_experience_thresholds[7] = 10;
    block->rank_experience_thresholds[8] = 20;
    block->rank_experience_thresholds[9] = 30;
    block->rank_experience_thresholds[10] = 35;
    block->rank_experience_thresholds[11] = 40;
    block->rank_experience_thresholds[12] = 45;
    block->rank_experience_thresholds[13] = 50;
    block->rank_grade_thresholds_v2[4] = 1;
    block->rank_grade_thresholds_v2[8] = 2;
    block->rank_grade_thresholds_v2[9] = 3;
    block->rank_grade_thresholds_v2[12] = 4;
    block->rank_grade_thresholds_v2[13] = 5;
    block->rank_grade_thresholds_v2[16] = 7;
    block->rank_grade_thresholds_v2[17] = 10;
    block->rank_grade_thresholds_v2[20] = 12;
    block->rank_grade_thresholds_v2[21] = 15;
    block->rank_grade_thresholds_v2[22] = 20;
    block->rank_grade_thresholds_v2[24] = 25;
    block->rank_grade_thresholds_v2[25] = 30;
    block->rank_grade_thresholds_v2[26] = 35;
    block->rank_grade_thresholds_v2[27] = 40;
    block->rank_grade_thresholds_v2[28] = 50;
    block->rank_grade_thresholds_v2[29] = 60;
    block->rank_grade_thresholds_v2[30] = 70;
    block->rank_grade_thresholds_v2[31] = 85;
    block->rank_grade_thresholds_v2[32] = 100;
    block->rank_grade_thresholds_v2[33] = 110;
    block->rank_grade_thresholds_v2[34] = 120;
    block->rank_grade_thresholds_v2[35] = 135;
    block->rank_grade_thresholds_v2[36] = 150;
    block->rank_grade_thresholds_v2[37] = 160;
    block->rank_grade_thresholds_v2[38] = 170;
    block->rank_grade_thresholds_v2[39] = 185;
    block->rank_grade_thresholds_v2[40] = 200;
    block->rank_grade_thresholds_v2[41] = 225;
    block->rank_grade_thresholds_v2[42] = 250;
    block->rank_grade_thresholds_v2[43] = 275;
    block->rank_grade_thresholds_v2[44] = 300;
    block->rank_grade_thresholds_v2[45] = 325;
    block->rank_grade_thresholds_v2[46] = 350;
    block->rank_grade_thresholds_v2[47] = 375;
    block->rank_grade_thresholds_v2[48] = 400;
    block->rank_grade_thresholds_v2[49] = 425;
    block->rank_grade_thresholds_v2[50] = 450;
    block->rank_grade_thresholds_v2[51] = 475;
    block->rank_grade_thresholds_v2[52] = 500;
    block->rank_grade_thresholds_v2[53] = 1000;
    block->rank_grade_thresholds_v2[54] = 1500;
    block->rank_grade_thresholds_v2[55] = 2000;
    for (long i = 0; i < 14; i++)
        block->rank_experience_thresholds_v2[i] = 0;
    block->disable_game = 0;
    block->custom_games_disabled = 0;
    block->maximum_players_per_peer = 4;
    block->alpha_locked_down = 1;
    block->crash_reporting_enabled = 0;
    block->crash_minidump_mode = 2;
    block->online_lsp.port_range_start = 1001;
    block->online_lsp.port_range_count = 2;
    block->online_lsp.server_retry_count = 3;
    block->online_lsp.search_results_fresh_milliseconds = 300000;
    block->online_lsp.recent_activity_milliseconds = 60000;
    {
        s_network_configuration_map_entry *entry = block->map_table;
        for (long i = 0; i < 32; i++, entry++)
        {
            entry->map_id = -1;
            entry->map_status = 0;
            entry->map_pack_index = -1;
            entry->map_pack_type = 0;
        }
    }
    block->map_table[0].map_id = 380;
    block->map_table[1].map_id = 300;
    block->map_table[2].map_id = 390;
    block->map_table[3].map_id = 310;
    block->map_table[4].map_id = 320;
    block->map_table[5].map_id = 330;
    block->map_table[6].map_id = 340;
    block->map_table[7].map_id = 350;
    block->map_table[8].map_id = 400;
    block->map_table[9].map_id = 360;
    block->map_table[10].map_id = 30;
    block->map_table[11].map_id = 301;
    block->map_table[12].map_id = 302;
    block->map_table[13].map_id = 303;
    // TU2: 301-303 are marked available, and the downloadable maps are listed with their map pack.
    block->map_table[11].map_status = 1;
    block->map_table[12].map_status = 1;
    block->map_table[13].map_status = 1;
    {
        static const long k_tu2_map_table_defaults[18][3] =
        {
            // map_id, map_pack_index, map_pack_type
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
            s_network_configuration_map_entry *entry = &block->map_table[14 + i];
            entry->map_id = k_tu2_map_table_defaults[i][0];
            entry->map_status = 1;
            entry->map_pack_index = k_tu2_map_table_defaults[i][1];
            entry->map_pack_type = k_tu2_map_table_defaults[i][2];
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
            strncpy(block->map_pack_package_names[i], i < 5 ? k_map_pack_package_names[i] : "\xB4" "FEEDFEEDFEEDFEED",
                sizeof(block->map_pack_package_names[i]));
            block->map_pack_package_names[i][sizeof(block->map_pack_package_names[i]) - 1] = 0;
        }
    }
    block->allow_mismatched_peer_properties = 0;
    block->require_matching_peer_properties = 0;
    block->disallow_cross_language_coop = 0;
    block->matchmaking_latency_preference_from_either_party = 0;
    block->campaign_four_player_achievement_enabled = 0;
    block->determinism_version = 4;
    block->determinism_compatible_version = 1;
    apply_pc_broadband_network_configuration(block);
}
