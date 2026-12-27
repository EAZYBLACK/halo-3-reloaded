// networkinglibxbox/simulation_game_engine_player.obj: from the records 0x429c18 0x429c20 0x429c30 0x429c40 0x429c48 0x429c58 0x429ca8 0x429cb8 0x429cc0 0x429d30 0x429d80 0x429df0 0x429f90 0x42a010 0x42a048 0x42a060 0x42a0c0 0x42a0e8 0x42a168 0x42a1e8 0x42a290 0x42a360 0x42a858 0x42abe0 0x42ac60 0x42acc0 0x42ad20 0x42ad88 0x42ae68 0x42ae70 0x42aef8 0x42af58 0x42b3c0 0x42b768 0x709ee8 0x70c790
// @flags /TP /O2 /Oc
#include "simulation/simulation_queue_event_types.h"
#include "networking/simulation/simulation_entity_definition.h"
#include "memory/tls_globals.h"
#include <string.h>
#include "networking/simulation/simulation_entity_database.h"
#include "math/real_math_types.h"
#include "cseries/cseries_wrapped.h"
#include "memory/data_types.h"
#include "game/players.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "game/game_engine_simulation.h"
#include "game/game_engine_util.h"
#include "simulation/simulation_encoding.h"
#include "game/game_engine_player_traits.h"
#include "render/render_lens_flares.h"
#include "memory/bitstream.h"
#include "game/map_variant.h"
#include "simulation/game_interface/simulation_game_engine_player.h"
#include "simulation/simulation_priority.h"
#include "game/player_types.h"
#include "math/real_math_constants.h"
#include "simulation/simulation_entity_types.h"
#include "simulation/simulation_game_entity_definitions.h"
#include "simulation/game_interface/simulation_game_internal.h"
// @address 0x222ec k_real_constant_pool
// @address 0x441950 simulation_game_engine_player_entity_definition_game_engine_get_player_index_by_gamestate_index

#include "game/game_engine_default.h"
#include "game/game_engine_event_data.h"
#include "game/game_engine_scoring_globals.h"
#include "networking/replication/replication_event.h"
#include "game/player_traits.h"
#include "game/game_engine_list.h"
#include "simulation/game_interface/simulation_game_engine_player_types.h"

// match: 0x441cc8, 0x442130: named bounds preserve the shared 1.0f constant-pool base.
// @rdata 0x82022578 pooled
static const float k_player_editor_minimum_distance = 0.0f;
// @rdata 0x82022c00 pooled
static const float k_player_editor_maximum_boundary = 100.0f;

static __forceinline c_game_engine *current_engine(void)
{
    c_game_engine *result;
    if (tls_game_engine_globals()->game_engine_index >= _game_engine_type_ctf && tls_game_engine_globals()->game_engine_index <= _game_engine_type_infection)
        result = game_engines[tls_game_engine_globals()->game_engine_index];
    else
        result = 0;
    return result;
}
static __forceinline int engine_slot(short index)
{
    int result = -1;
    if (current_engine() != 0)
        result = tls_game_engine_globals()->player_gamestate_indices[index];
    return result;
}






static __forceinline void game_engine_globals_build_player_baseline(short player_absolute_index, long state_data_size, void *state_data)
{
    c_game_engine *engine = current_engine();
    engine->build_player_baseline(player_absolute_index, state_data_size, state_data);
}
static __forceinline void game_engine_globals_build_player_update(short player_absolute_index, unsigned long *update_mask, long state_data_size, void *state_data)
{
    c_game_engine *engine = current_engine();
    engine->build_player_update(player_absolute_index, update_mask, state_data_size, state_data);
}
static __forceinline bool game_engine_globals_apply_player_update(short player_absolute_index, unsigned long update_mask, long state_data_size, const void *state_data)
{
    c_game_engine *engine = current_engine();
    bool result = engine->apply_player_update(player_absolute_index, update_mask, state_data_size, state_data);
    return result;
}
static __forceinline player_datum *editor_player_try_and_get_absolute(long player_index)
{
    player_datum *result = 0;
    s_data_array *players = tls_player_data();
    if (player_index != -1) {
        if (player_index >= 0 && player_index < players->count) {
            player_datum *player = (player_datum *)(players->data + player_index * players->size);
            if (player->identifier != 0)
                result = player;
        }
    }
    return result;
}

namespace {
static __forceinline player_datum *simulation_game_engine_player_respawn_request_player_try_and_get_absolute(
    const s_data_array *array, long absolute_index)
{
    player_datum *result = 0;
    if (absolute_index != -1)
    {
        if (absolute_index >= 0 && absolute_index < array->count)
        {
            player_datum *player = (player_datum *)(array->data + absolute_index * array->size);
            if (player->identifier != 0)
                result = player;
        }
    }
    return result;
}
static __forceinline long simulation_game_engine_player_respawn_request_datum_absolute_index_to_index(const s_data_array *array, long absolute_index)
{
    long result = -1;
    if (absolute_index != -1)
    {
        const player_datum *player = (const player_datum *)(array->data + array->size * absolute_index);
        result = (player->identifier << 16) | absolute_index;
    }
    return result;
}
static __forceinline long simulation_game_engine_player_respawn_request_player_index_from_absolute_player_index(long absolute_player_index)
{
    return simulation_game_engine_player_respawn_request_datum_absolute_index_to_index(tls_player_data(), absolute_player_index);
}
}

static __forceinline void game_engine_globals_set_player_gamestate_index(short absolute_player_index, long gamestate_index)
{
    tls_game_engine_globals()->player_gamestate_indices[absolute_player_index] = gamestate_index;
}

// @address 0x440988 ?event_type@c_simulation_player_respawn_request_event_definition@@UAA?AW4e_simulation_event_type@@XZ
// @address 0x440990 ?event_type_name@c_simulation_player_respawn_request_event_definition@@UAAPBDXZ
// @address 0x4409b8 ?event_type_name@c_simulation_player_editor_request_event_definition@@UAAPBDXZ
// @address 0x231d70 ?write_bits_internal@c_bitstream@@AAAXPBEJ@Z
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
// @address 0x277018 ?encode@c_player_trait_shield_vitality@@QBAXPAVc_bitstream@@@Z
// @address 0x277560 ?encode@c_player_trait_weapons@@QBAXPAVc_bitstream@@@Z
// @address 0x45da60 ?make_room_for_update@c_entity_update_encode_helper@@QAA_NPAVc_bitstream@@JJJK@Z
// @address 0x45dad0 ?write_component_header@c_entity_update_encode_helper@@QAA_NJPBD@Z
// @address 0x45db58 ?finish_component@c_entity_update_encode_helper@@QAAXXZ
// @address 0x45d3d8 ?simulation_calculate_entity_update_priority@@YAMPBUs_simulation_entity@@PBUs_entity_update_data@@PAMPAJ@Z
// @address 0x195930 ?csnzprintf@@YAPADPADIPBDZZ
// @address 0xb07f0 ?current_game_engine@@YAPBVc_game_engine@@XZ
// @address 0x2b1000 ?game_engine_globals_get_player_gamestate_index@@YAJF@Z
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x441a90 ?event_payload_decode@c_simulation_player_respawn_request_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
// @address 0x441bd8 ?payload_size@c_simulation_player_editor_request_event_definition@@UAAJXZ

// @address 0x1e99c8 ?player_try_and_get_player_index_from_absolute_player_index@@YAJJ@Z
// @address 0x231e28 ?read_bits_internal@c_bitstream@@AAAXPAEJ@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x277080 ?decode@c_player_trait_shield_vitality@@QAAXPAVc_bitstream@@@Z
// @address 0x2775e8 player_trait_weapons_decode
// @address 0x277a60 ?decode@c_player_trait_movement@@QAAXPAVc_bitstream@@@Z
// @address 0x277bd0 ?decode@c_player_trait_appearance@@QAAXPAVc_bitstream@@@Z
// @address 0x277cf0 ?decode@c_player_trait_sensors@@QAAXPAVc_bitstream@@@Z
// @address 0x2c54f0 bitstream_read_unit_vector
// @address 0x4419d0 ?write_description_to_string@c_simulation_player_respawn_request_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
// @address 0x441a30 ?event_payload_encode@c_simulation_player_respawn_request_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
// @address 0x441c68 ?write_description_to_string@c_simulation_player_editor_request_event_definition@@UAAXPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@MJPAD@Z
// @address 0x4424d8 ?apply_game_event@c_simulation_player_editor_request_event_definition@@UAA_NJPBJJPBX@Z
e_simulation_event_type c_simulation_player_respawn_request_event_definition::event_type()
{
    return _simulation_event_type_player_respawn_request;
}
const char *c_simulation_player_respawn_request_event_definition::event_type_name()
{
    return "player_respawn_request";
}
const char *c_simulation_player_editor_request_event_definition::event_type_name()
{
    return "player_editor_request";
}
// @address 0x440a18 ?entity_type_name@c_simulation_game_engine_player_entity_definition@@UAAPBDXZ
const char *c_simulation_game_engine_player_entity_definition::entity_type_name()
{
    return "game-engine-player";
}
// @address 0x440a28 ?state_data_size@c_simulation_game_engine_player_entity_definition@@UAAJXZ
long c_simulation_game_engine_player_entity_definition::state_data_size()
{
    return 92;
}
// @address 0x440a30 ?promote_game_entity_to_authority@c_simulation_game_engine_player_entity_definition@@UAA_NJ@Z
bool c_simulation_game_engine_player_entity_definition::promote_game_entity_to_authority(long gamestate_index)
{
    bool result = false;
    long player_index = -1;
    player_index = simulation_game_engine_player_entity_definition_game_engine_get_player_index_by_gamestate_index(gamestate_index);
    if (player_index != -1) {
        if (gameworld_attachment_valid(gamestate_index)) {
            result = true;
        }
    }
    return result;
}
// @address 0x440aa0 ?gameworld_attachment_valid@c_simulation_game_engine_player_entity_definition@@UAA_NJ@Z
bool c_simulation_game_engine_player_entity_definition::gameworld_attachment_valid(long gamestate_index)
{
    bool result = false;
    long player_index = -1;
    player_index = simulation_game_engine_player_entity_definition_game_engine_get_player_index_by_gamestate_index(gamestate_index);
    if (player_index != -1) {
        long player_gamestate_index = game_engine_globals_get_player_gamestate_index((short)player_index);
        if (player_gamestate_index == gamestate_index)
            result = true;

    }
    return result;
}
// @address 0x440b60 ?update_minimum_required_bits@c_simulation_game_engine_player_entity_definition@@UAAJPBUs_simulation_entity@@PBUs_entity_update_data@@@Z
long c_simulation_game_engine_player_entity_definition::update_minimum_required_bits(const s_simulation_entity *entity,
    const s_entity_update_data *update_data)
{
    const unsigned long *flags = &update_data->update_mask;

    int result = 0x7fffffff;
    if (*flags & FLAG(_simulation_game_engine_player_update_respawn_timer_and_dead_location_bit))
        result = 45;
    if ((*flags & FLAG(_simulation_game_engine_player_update_shield_traits_bit)) && result >= 33)
        result = 33;
    if ((*flags & FLAG(_simulation_game_engine_player_update_weapon_traits_bit)) && result >= 45)
        result = 45;
    if ((*flags & FLAG(_simulation_game_engine_player_update_movement_traits_bit)) && result >= 26)
        result = 26;
    if ((*flags & FLAG(_simulation_game_engine_player_update_appearance_traits_bit)) && result >= 29)
        result = 29;
    if ((*flags & FLAG(_simulation_game_engine_player_update_sensor_traits_bit)) && result >= 23)
        result = 23;
    if ((*flags & FLAG(_simulation_game_engine_player_update_waypoint_action_bit)) && result >= 20)
        result = 20;
    if ((*flags & FLAG(_simulation_game_engine_player_update_blocking_teleporter_bit)) && result >= 18)
        result = 18;
    if ((*flags & FLAG(_simulation_game_engine_player_update_network_debug_bit)) && result >= 66)
        result = 66;
    if ((*flags & FLAG(_simulation_game_engine_player_update_lives_remaining_bit)) && result >= 24)
        result = 24;
    if ((*flags & FLAG(_simulation_game_engine_player_update_last_betrayer_bit)) && result >= 22)
        result = 22;
    if ((*flags & FLAG(_simulation_game_engine_player_update_respawn_timer_bit)) && result >= 27)
        result = 27;
    if ((*flags & FLAG(_simulation_game_engine_player_update_vehicle_entrance_ban_bit)) && result >= 18)
        result = 18;
    if ((*flags & FLAG(_simulation_game_engine_player_update_active_in_game_bit)) && result >= 18)
        result = 18;
    if ((*flags & FLAG(_simulation_game_engine_player_update_sitting_out_bit)) && result >= 18)
        result = 18;
    if ((*flags & FLAG(_simulation_game_engine_player_update_desired_respawn_bit)) && result >= 34)
        result = 34;
    if (((unsigned int)(*flags & FLAG(_simulation_game_engine_player_update_player_control_aiming_bit))) == 0)
        return result;
    if (result < 36)
        return result;
    return 36;
}
// @address 0x440d00 ?write_update_description_to_string@c_simulation_game_engine_player_entity_definition@@UAAXPBUs_simulation_entity@@PBUs_entity_update_data@@JPAD@Z
void c_simulation_game_engine_player_entity_definition::write_update_description_to_string(
    const s_simulation_entity *entity, const s_entity_update_data *update_data, long buffer_length, char *buffer)
{
    float relevance = 0.0f;
    long period = 0;
    simulation_calculate_entity_update_priority(entity, update_data, &relevance, &period);
    csnzprintf(buffer, buffer_length, "player update: relevance=%5.3f: period=%d", relevance, period);
}

// @address 0x440d80 ?build_creation_data@c_simulation_game_engine_player_entity_definition@@UAAXJJPAX@Z
void c_simulation_game_engine_player_entity_definition::build_creation_data(
    long gamestate_index, long creation_data_size, void *creation_data)
{
    s_simulation_game_engine_player_creation_data *data = (s_simulation_game_engine_player_creation_data *)creation_data;
    data->absolute_player_index = (short)simulation_game_engine_player_entity_definition_game_engine_get_player_index_by_gamestate_index(gamestate_index);
}
// @address 0x440db8 ?entity_creation_encode@c_simulation_game_engine_player_entity_definition@@UAAXJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@_N@Z
void c_simulation_game_engine_player_entity_definition::entity_creation_encode(
    long creation_data_size, const void *creation_data, const s_simulation_view_telemetry_data *telemetry_data,
    c_bitstream *packet, bool encode_for_network)
{
    const s_simulation_game_engine_player_creation_data *data = (const s_simulation_game_engine_player_creation_data *)creation_data;
    packet->write_integer("absolute-player-index", data->absolute_player_index, 5);
}
// @address 0x440dd0 ?entity_creation_decode@c_simulation_game_engine_player_entity_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_game_engine_player_entity_definition::entity_creation_decode(
    long creation_data_size, void *creation_data, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_game_engine_player_creation_data *data = (s_simulation_game_engine_player_creation_data *)creation_data;
    data->absolute_player_index = (short)packet->read_integer("absolute-player-index", 5);
    bool result = data->absolute_player_index >= 0 && data->absolute_player_index < 16;
    return result;
}
// @address 0x440e30 ?create_game_entity@c_simulation_game_engine_player_entity_definition@@UAA_NJJPBXKJ0@Z
bool c_simulation_game_engine_player_entity_definition::create_game_entity(
    long gamestate_index, long creation_data_size, const void *creation_data,
    unsigned long initial_update_mask, long initial_state_data_size, const void *initial_state_data)
{
    const s_simulation_game_engine_player_creation_data *data = (const s_simulation_game_engine_player_creation_data *)creation_data;
    short player_index = data->absolute_player_index;
    game_engine_globals_set_player_gamestate_index(player_index, gamestate_index);
    return true;
}

// @address 0x440e58 ?delete_game_entity@c_simulation_game_engine_player_entity_definition@@UAA_NJ@Z
bool c_simulation_game_engine_player_entity_definition::delete_game_entity(long gamestate_index)
{
    bool result = false;
    long player_index = -1;
    player_index = simulation_game_engine_player_entity_definition_game_engine_get_player_index_by_gamestate_index(gamestate_index);
    if (player_index != -1) {
        if (gameworld_attachment_valid(gamestate_index)) {
            game_engine_globals_set_player_gamestate_index((short)player_index, -1);
            result = true;
        }
    }
    return result;
}
// @address 0x440ed8 ?build_baseline_state_data@c_simulation_game_engine_player_entity_definition@@UAA_NJPBXJPAX@Z
bool c_simulation_game_engine_player_entity_definition::build_baseline_state_data(
    long creation_data_size, const void *creation_data, long baseline_state_data_size, void *baseline_state_data)
{
    const s_simulation_game_engine_player_creation_data *data = (const s_simulation_game_engine_player_creation_data *)creation_data;
    bool result = true;
    game_engine_globals_build_player_baseline(data->absolute_player_index, baseline_state_data_size, baseline_state_data);
    return result;
}
// @address 0x440f58 ?build_updated_state_data@c_simulation_game_engine_player_entity_definition@@UAA_NPBUs_simulation_entity@@PAKJPAX@Z
bool c_simulation_game_engine_player_entity_definition::build_updated_state_data(
    const s_simulation_entity *entity, unsigned long *update_mask, long update_state_data_size, void *update_state_data)
{
    bool result = false;
    long player_index = simulation_game_engine_player_entity_definition_game_engine_get_player_index_by_gamestate_index(entity->gamestate_index);
    if (player_index != -1) {
        game_engine_globals_build_player_update((short)player_index, update_mask, update_state_data_size, update_state_data);
        result = true;
    }
    return result;
}
// @address 0x441000 ?update_game_entity@c_simulation_game_engine_player_entity_definition@@UAA_NJKJPBX@Z
bool c_simulation_game_engine_player_entity_definition::update_game_entity(
    long gamestate_index, unsigned long update_mask, long update_state_data_size, const void *update_state_data)
{
    bool result = false;
    long player_index = simulation_game_engine_player_entity_definition_game_engine_get_player_index_by_gamestate_index(gamestate_index);
    if (player_index != -1) {
        if (gameworld_attachment_valid(gamestate_index) &&
            game_engine_globals_apply_player_update((short)player_index, update_mask, update_state_data_size, update_state_data)) {
            result = true;
        }
    }
    return result;
}
namespace {
static __forceinline void simulation_game_engine_player_encode_movement(const c_player_trait_movement *traits, c_bitstream *packet)
{
    packet->write_integer("player-traits-movement-speed", traits->m_speed_setting, 4);
    packet->write_integer("player-traits-movement-gravity", traits->m_gravity_setting, 3);
    packet->write_integer("player-traits-movement-vehicle-usage", traits->m_vehicle_usage_setting, 2);
}
static __forceinline void simulation_game_engine_player_encode_appearance(const c_player_trait_appearance *traits, c_bitstream *packet)
{
    packet->write_integer("player-traits-appearance-active-camo", traits->m_active_camo_setting, 3);
    packet->write_integer("player-traits-appearance-waypoint", traits->m_waypoint_setting, 2);
    packet->write_integer("player-traits-appearance-aura", traits->m_aura_setting, 3);
    packet->write_integer("player-traits-appearance-forced-change-color", traits->m_forced_change_color_setting, 4);
}
static __forceinline void simulation_game_engine_player_encode_sensors(const c_player_trait_sensors *traits, c_bitstream *packet)
{
    packet->write_integer("player-traits-sensors-motion-tracker", traits->m_motion_tracker_setting, 3);
    packet->write_integer("player-traits-sensors-motion-tracker-range", traits->m_motion_tracker_range_setting, 3);
}
}
// 0x42a360
// @address 0x4410d0 ?entity_update_encode@c_simulation_game_engine_player_entity_definition@@UAA_N_NKPAKJPBXPBUs_simulation_view_telemetry_data@@PAVc_bitstream@@J0@Z
bool c_simulation_game_engine_player_entity_definition::entity_update_encode(bool initial_update, unsigned long update_mask,
    unsigned long *update_mask_written, long state_data_size, const void *state_data,
    const s_simulation_view_telemetry_data *telemetry_data, c_bitstream *packet, long must_leave_space_bits, bool encode_for_network)
{
    const s_simulation_game_engine_player_state_data *data = (const s_simulation_game_engine_player_state_data *)state_data;
    bool result = false;
    c_entity_update_encode_helper helper;
    if (helper.make_room_for_update(packet, must_leave_space_bits, 0, 17, update_mask))
    {
        if (helper.write_component_header(0, "respawn-timer-exists"))
        {
            packet->write_integer("respawn-timer", data->respawn_timer, 16);
            packet->write_raw_data("dead-location", &data->last_living_location, 96);
        }
        helper.finish_component();
        if (helper.write_component_header(1, "shield-traits-exist"))
            data->player_traits.m_shield_vitality.encode(packet);
        helper.finish_component();
        if (helper.write_component_header(2, "weapon-traits-exist"))
            data->player_traits.m_weapons.encode(packet);
        helper.finish_component();
        if (helper.write_component_header(3, "movement-traits-exist"))
            simulation_game_engine_player_encode_movement(&data->player_traits.m_movement, packet);
        helper.finish_component();
        if (helper.write_component_header(4, "appearance-traits-exist"))
            simulation_game_engine_player_encode_appearance(&data->player_traits.m_appearance, packet);
        helper.finish_component();
        if (helper.write_component_header(5, "sensor-traits-exist"))
            simulation_game_engine_player_encode_sensors(&data->player_traits.m_sensors, packet);
        helper.finish_component();
        if (helper.write_component_header(6, "waypoint-action-exists"))
            packet->write_integer("waypoint-action", data->waypoint_action, 3);
        helper.finish_component();
        if (helper.write_component_header(7, "blocking-teleporter-exists"))
            packet->write_bool("blocking-teleporter", data->blocking_teleporter);
        helper.finish_component();
        if (helper.write_component_header(8, "netdebug-exists"))
        {
            packet->write_bool("is-host", data->netdebug_data.is_host);
            if (data->netdebug_data.is_host)
            {
                packet->write_integer("host-estimated-bps", data->netdebug_data.host_estimated_bps, 16);
                packet->write_integer("host-transmission-rate", data->netdebug_data.host_transmission_rate, 16);
                packet->write_integer("host-transmission-bps", data->netdebug_data.host_transmission_bps, 16);
            }
            packet->write_integer("client-rtt-msec", data->netdebug_data.client_rtt_msec, 16);
            packet->write_integer("client-packet-rate", data->netdebug_data.client_packet_rate, 16);
            packet->write_integer("client-bandwidth-bps", data->netdebug_data.client_bandwidth_bps, 16);
            packet->write_integer("client-packet-loss", data->netdebug_data.client_packet_loss, 7);
        }
        helper.finish_component();
        if (helper.write_component_header(9, "lives-remaining-exists"))
            packet->write_integer("lives-remaining", data->lives_remaining + 1, 7);
        helper.finish_component();
        if (helper.write_component_header(10, "last-betrayer-exists"))
            packet->write_integer("last-betrayer", data->last_betrayer_absolute_index + 1, 5);
        helper.finish_component();
        if (helper.write_component_header(11, "respawn-timer-exists"))
            packet->write_integer("respawn-timer", data->respawn_timer_seconds, 10);
        helper.finish_component();
        if (helper.write_component_header(12, "vehicle-entrance-ban-exists"))
            packet->write_bool("vehicle-entrance-ban", data->vehicle_entrance_ban);
        helper.finish_component();
        if (helper.write_component_header(13, "active-in-game-exists"))
            packet->write_bool("active-in-game", data->active_in_game);
        helper.finish_component();
        if (helper.write_component_header(14, "sitting-out-exists"))
            packet->write_bool("sitting-out", data->sitting_out);
        helper.finish_component();
        if (helper.write_component_header(15, "desired-respawn-player-exists"))
            packet->write_integer("desired-respawn-player",
                (data->dead_camera_target_player_absolute_index == -1 ? -1 : (unsigned short)data->dead_camera_target_player_absolute_index) + 1, 16);
        helper.finish_component();
        if (helper.write_component_header(16, "player-control-aiming-exists"))
            packet->write_unit_vector("player-control-aiming", &data->desired_aiming_vector);
        helper.finish_component();
        helper.finish_update(update_mask_written);
        result = true;
    }
    return result;
}
// 0x42a858
// @address 0x4415c8 ?entity_update_decode@c_simulation_game_engine_player_entity_definition@@UAA_N_NPAKJPAXPAVc_bitstream@@0@Z
bool c_simulation_game_engine_player_entity_definition::entity_update_decode(bool initial_update, unsigned long *update_mask,
    long state_data_size, void *state_data, c_bitstream *packet, bool decode_for_network)
{
    s_simulation_game_engine_player_state_data *data = (s_simulation_game_engine_player_state_data *)state_data;
    unsigned long mask = 0;
    if (packet->read_bool("respawn-timer-exists"))
    {
        data->respawn_timer = packet->read_integer("respawn-timer", 16);
        packet->read_raw_data("dead-location", &data->last_living_location, 96);
        mask |= FLAG(_simulation_game_engine_player_update_respawn_timer_and_dead_location_bit);
    }
    if (packet->read_bool("shield-traits-exist"))
    {
        data->player_traits.m_shield_vitality.decode(packet);
        mask |= FLAG(_simulation_game_engine_player_update_shield_traits_bit);
    }
    if (packet->read_bool("weapon-traits-exist"))
    {
        player_trait_weapons_decode(&data->player_traits.m_weapons, packet);
        mask |= FLAG(_simulation_game_engine_player_update_weapon_traits_bit);
    }
    if (packet->read_bool("movement-traits-exist"))
    {
        data->player_traits.m_movement.decode(packet);
        mask |= FLAG(_simulation_game_engine_player_update_movement_traits_bit);
    }
    if (packet->read_bool("appearance-traits-exist"))
    {
        data->player_traits.m_appearance.decode(packet);
        mask |= FLAG(_simulation_game_engine_player_update_appearance_traits_bit);
    }
    if (packet->read_bool("sensor-traits-exist"))
    {
        data->player_traits.m_sensors.decode(packet);
        mask |= FLAG(_simulation_game_engine_player_update_sensor_traits_bit);
    }
    if (packet->read_bool("waypoint-action-exists"))
    {
        data->waypoint_action = (signed char)packet->read_integer("waypoint-action", 3);
        mask |= FLAG(_simulation_game_engine_player_update_waypoint_action_bit);
    }
    if (packet->read_bool("blocking-teleporter-exists"))
    {
        data->blocking_teleporter = packet->read_bool("blocking-teleporter");
        mask |= FLAG(_simulation_game_engine_player_update_blocking_teleporter_bit);
    }
    if (packet->read_bool("netdebug-exists"))
    {
        long *netdebug_words = (long *)&data->netdebug_data.is_host;
        for (long netdebug_index = 0; netdebug_index < 4; netdebug_index++)
            netdebug_words[netdebug_index] = 0;
        data->netdebug_data.is_host = packet->read_bool("is-host");
        if (data->netdebug_data.is_host)
        {
            data->netdebug_data.host_estimated_bps = (unsigned short)packet->read_integer("host-estimated-bps", 16);
            data->netdebug_data.host_transmission_rate = (unsigned short)packet->read_integer("host-transmission-rate", 16);
            data->netdebug_data.host_transmission_bps = (unsigned short)packet->read_integer("host-transmission-bps", 16);
        }
        data->netdebug_data.client_rtt_msec = (unsigned short)packet->read_integer("client-rtt-msec", 16);
        data->netdebug_data.client_packet_rate = (unsigned short)packet->read_integer("client-packet-rate", 16);
        data->netdebug_data.client_bandwidth_bps = (unsigned short)packet->read_integer("client-bandwidth-bps", 16);
        data->netdebug_data.client_packet_loss = (unsigned short)packet->read_integer("client-packet-loss", 7);
        mask |= FLAG(_simulation_game_engine_player_update_network_debug_bit);
    }
    if (packet->read_bool("lives-remaining-exists"))
    {
        data->lives_remaining = (short)(packet->read_integer("lives-remaining", 7) - 1);
        mask |= FLAG(_simulation_game_engine_player_update_lives_remaining_bit);
    }
    if (packet->read_bool("last-betrayer-exists"))
    {
        data->last_betrayer_absolute_index = packet->read_integer("last-betrayer", 5) - 1;
        mask |= FLAG(_simulation_game_engine_player_update_last_betrayer_bit);
    }
    if (packet->read_bool("respawn-timer-exists"))
    {
        data->respawn_timer_seconds = (unsigned short)packet->read_integer("respawn-timer", 10);
        mask |= FLAG(_simulation_game_engine_player_update_respawn_timer_bit);
    }
    if (packet->read_bool("vehicle-entrance-ban-exists"))
    {
        data->vehicle_entrance_ban = packet->read_bool("vehicle-entrance-ban");
        mask |= FLAG(_simulation_game_engine_player_update_vehicle_entrance_ban_bit);
    }
    if (packet->read_bool("active-in-game-exists"))
    {
        data->active_in_game = packet->read_bool("active-in-game");
        mask |= FLAG(_simulation_game_engine_player_update_active_in_game_bit);
    }
    if (packet->read_bool("sitting-out-exists"))
    {
        data->sitting_out = packet->read_bool("sitting-out");
        mask |= FLAG(_simulation_game_engine_player_update_sitting_out_bit);
    }
    if (packet->read_bool("desired-respawn-player-exists"))
    {
        data->dead_camera_target_player_absolute_index = (short)(packet->read_integer("desired-respawn-player", 16) - 1);
        if (data->dead_camera_target_player_absolute_index != -1)
            data->dead_camera_target_player_absolute_index = (short)player_try_and_get_player_index_from_absolute_player_index(data->dead_camera_target_player_absolute_index);
        mask |= FLAG(_simulation_game_engine_player_update_desired_respawn_bit);
    }
    if (packet->read_bool("player-control-aiming-exists"))
    {
        packet->read_unit_vector("player-control-aiming", &data->desired_aiming_vector);
        mask |= FLAG(_simulation_game_engine_player_update_player_control_aiming_bit);
    }
    bool result = true;
    result = result && mask != 0;
    *update_mask = mask;
    return result;
}
// 0x429d80: the "player creation" debug line with the object's relevance

// @address 0x440af0 ?write_creation_description_to_string@c_simulation_game_engine_player_entity_definition@@UAAXPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@JPAD@Z
void c_simulation_game_engine_player_entity_definition::write_creation_description_to_string(
    const s_simulation_entity *entity, const s_simulation_view_telemetry_data *telemetry_data, long buffer_length, char *buffer)
{
    float relevance = 0.0f;
    simulation_calculate_entity_creation_priority(entity, telemetry_data, &relevance);
    csnzprintf(buffer, buffer_length, "player creation: relevance=%5.3f", relevance);
}
int simulation_game_engine_player_entity_definition_game_engine_get_player_index_by_gamestate_index(int gamestate_index)
{
    int result = -1;
    for (int player_index = 0; player_index < 16; player_index++) {
        if (engine_slot((short)player_index) == gamestate_index) {
            result = player_index;
            break;
        }
    }
    return result;
}

void c_simulation_player_respawn_request_event_definition::write_description_to_string(
    const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data,
    float zero_relevance_distance, long buffer_length, char *buffer)
{
    csnzprintf(buffer, buffer_length, "player respawn request: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}
void c_simulation_player_respawn_request_event_definition::event_payload_encode(
    long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_player_respawn_target_request_event_data *data = (const s_player_respawn_target_request_event_data *)payload;
    packet->write_integer("request-player-index", data->requesting_player_absolute_index, 5);
    packet->write_integer("desired-respawn-player", (data->dead_camera_target_player_absolute_index == -1 ? -1 : (unsigned short)data->dead_camera_target_player_absolute_index) + 1, 16);
}
bool c_simulation_player_respawn_request_event_definition::event_payload_decode(
    long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_player_respawn_target_request_event_data *data = (s_player_respawn_target_request_event_data *)payload;
    data->requesting_player_absolute_index = (short)packet->read_integer("request-player-index", 5);
    data->dead_camera_target_player_absolute_index = (short)(packet->read_integer("desired-respawn-player", 16) - 1);
    return true;
}
// @address 0x441af8 ?apply_game_event@c_simulation_player_respawn_request_event_definition@@UAA_NJPBJJPBX@Z
bool c_simulation_player_respawn_request_event_definition::apply_game_event(long reference_gamestate_count,
    const long *gamestate_indices, long payload_size, const void *payload)
{
    const s_player_respawn_target_request_event_data *request = (const s_player_respawn_target_request_event_data *)payload;
    bool success = false;
    if (request->requesting_player_absolute_index >= 0 && request->requesting_player_absolute_index < 16 &&
        (request->dead_camera_target_player_absolute_index == -1 ||
            (request->dead_camera_target_player_absolute_index >= 0 && request->dead_camera_target_player_absolute_index < 16)) &&
        request->dead_camera_target_player_absolute_index != request->requesting_player_absolute_index)
    {
        player_datum *player = simulation_game_engine_player_respawn_request_player_try_and_get_absolute(
            tls_player_data(), request->requesting_player_absolute_index);
        if (player && player->unit_index == -1)
        {
            player->dead_camera_target_player_index = simulation_game_engine_player_respawn_request_player_index_from_absolute_player_index(
                request->dead_camera_target_player_absolute_index);
            ::simulation_action_game_engine_player_update(request->requesting_player_absolute_index, FLAG(_simulation_game_engine_player_update_desired_respawn_bit));
            success = true;
        }
    }
    return success;
}

long c_simulation_player_editor_request_event_definition::payload_size()
{
    return sizeof(s_player_editor_request_event_data);
}

// @address 0x441be0 ?minimum_required_bits@c_simulation_player_editor_request_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_player_editor_request_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    const s_player_editor_request_event_data *payload = (const s_player_editor_request_event_data *)event->get_payload_data();
    unsigned int event_type = payload->type;
    int result = 11;

    switch (event_type)
    {
    case _player_editor_request_change_mode:
        result = 12;
        if (payload->player_in_edit_mode == 0)
            result = 184;
        break;
    case _player_editor_place_object:
        result = 105;
        break;
    case _player_editor_request_edit_object:
    case _player_editor_delete_object_at_variant_index:
        result = 43;
        break;
    case _player_editor_edit_object_properties:
        result = 219;
        break;
    case _player_editor_edit_budget:
        result = 59;
        break;
    }
    return result;
}

void c_simulation_player_editor_request_event_definition::write_description_to_string(
    const c_replication_outgoing_event *event, const s_simulation_view_telemetry_data *telemetry_data,
    float zero_relevance_distance, long buffer_length, char *buffer)
{
    csnzprintf(buffer, buffer_length, "player editor request: relevance=%5.3f", calculate_relevance(event, telemetry_data, zero_relevance_distance));
}
bool c_simulation_player_editor_request_event_definition::apply_game_event(
    long reference_gamestate_count, const long *reference_gamestate_indices, long payload_size, const void *payload)
{
    const s_player_editor_request_event_data *data = (const s_player_editor_request_event_data *)payload;
    bool result = false;
    if (data->requesting_player_absolute_index >= 0 && data->requesting_player_absolute_index < 16) {
        player_datum *player = editor_player_try_and_get_absolute(data->requesting_player_absolute_index);
        if (player && player->unit_index != -1) {
            const c_game_engine *engine = current_game_engine();
            result = engine->handle_incoming_simulation_event(event_type(), payload);
        }
    }
    return result;
}


static __forceinline c_map_variant *simulation_game_engine_player_runtime_map_variant()
{
    return &tls_game_engine_globals()->runtime_map_variant;
}
static __forceinline void simulation_game_engine_player_write_optional_axes(c_bitstream *packet, const real_vector3d *forward, const real_vector3d *up)
{
    if (valid_real_vector3d_axes2(forward, up)) {
        packet->write_bool("axes-exist", true);
        packet->write_axes("placement-axes", forward, up);
    } else {
        packet->write_bool("axes-exist", false);
    }
}
// @address 0x441cc8 ?event_payload_encode@c_simulation_player_editor_request_event_definition@@UAAXJPBXPAVc_bitstream@@_N@Z
void c_simulation_player_editor_request_event_definition::event_payload_encode(
    long payload_size, const void *payload, c_bitstream *packet, bool encode_for_network)
{
    const s_player_editor_request_event_data *data = (const s_player_editor_request_event_data *)payload;
    packet->write_integer("editor-player-index", data->requesting_player_absolute_index, 5);
    packet->write_integer("editor-request-type", data->type, 5);
    switch (data->type) {
    case _player_editor_request_change_mode:
        packet->write_bool("editor-desired-mode", data->player_in_edit_mode);
        if (!data->player_in_edit_mode) {
            simulation_write_quantized_position(packet, &data->player_location, 16, true, 0);
            packet->write_axes("player-placement-axes", &data->player_forward, &data->player_up);
            simulation_write_quantized_position(packet, &data->placement_location, 16, true, 0);
            simulation_game_engine_player_write_optional_axes(packet, &data->placement_forward, &data->placement_up);
        }
        break;
    case _player_editor_place_object:
        simulation_write_quantized_position(packet, &data->placement_location, 16, true, 0);
        packet->write_axes("placement-axes", &data->placement_forward, &data->placement_up);
        packet->write_quantized_real("throw-force", data->throw_force, k_player_editor_minimum_distance, 1.0f, 8, false, false);
        break;
    case _player_editor_reset_map:
        packet->write_integer("selected-gametype", data->selected_gametype, 32);
        break;
    case _player_editor_create_object:
        simulation_write_quantized_position(packet, &data->placement_location, 16, true, 0);
    case _player_editor_request_edit_object:
    case _player_editor_delete_object_at_variant_index:
        packet->write_integer("edited-object-id", data->edit_object_id, 32);
        break;
    case _player_editor_edit_object_properties:
        {
            packet->write_integer("variant-index", data->edit_object_id, 32);
            s_variant_object_datum object;
            simulation_game_engine_player_runtime_map_variant()->get_variant_object_datum(data->edit_object_id, &object);
            if (memcmp(&data->object_properties.boundary_width_or_radius, &object.multiplayer_game_object_properties.boundary_width_or_radius,
                    sizeof(data->object_properties.boundary_width_or_radius) + sizeof(data->object_properties.boundary_positive_height) +
                    sizeof(data->object_properties.boundary_negative_height) + sizeof(data->object_properties.boundary_box_length)) != 0 ||
                data->object_properties.shape != object.multiplayer_game_object_properties.shape) {
                packet->write_bool("shape-data-exists", true);
                packet->write_integer("shape-type", data->object_properties.shape, 4);
                const float maximum = k_player_editor_maximum_boundary;
                const float minimum = k_player_editor_minimum_distance;
                packet->write_quantized_real("shape-boundary-width-radius", data->object_properties.boundary_width_or_radius, minimum, maximum, 16, true, false);
                packet->write_quantized_real("shape-boundary-positive-height", data->object_properties.boundary_positive_height, minimum, maximum, 16, true, false);
                packet->write_quantized_real("shape-boundary-negative-height", data->object_properties.boundary_negative_height, minimum, maximum, 16, true, false);
                packet->write_quantized_real("shape-boundary-box-length", data->object_properties.boundary_box_length, minimum, maximum, 16, true, false);
            } else {
                packet->write_bool("shape-data-exists", false);
            }
            if (data->object_properties.spawn_time_in_seconds != object.multiplayer_game_object_properties.spawn_time_in_seconds) {
                packet->write_bool("spawn-time-exists", true);
                packet->write_integer("spawn_time", data->object_properties.spawn_time_in_seconds, 8);
            } else packet->write_bool("spawn-time-exists", false);
            if (data->object_properties.shared_storage != object.multiplayer_game_object_properties.shared_storage) {
                packet->write_bool("shared-storage-exists", true);
                packet->write_integer("shared-storage", data->object_properties.shared_storage, 8);
            } else packet->write_bool("shared-storage-exists", false);
            if (data->object_properties.flags != object.multiplayer_game_object_properties.flags) {
                packet->write_bool("flags-exist", true);
                packet->write_integer("flags", data->object_properties.flags, 8);
            } else packet->write_bool("flags-exist", false);
            if (data->object_properties.team_affiliation != object.multiplayer_game_object_properties.team_affiliation) {
                packet->write_bool("team-affiliation-exists", true);
                packet->write_integer("team-affiliation", data->object_properties.team_affiliation, 8);
            } else packet->write_bool("team-affiliation-exists", false);
        }
        break;
    case _player_editor_edit_budget:
        packet->write_integer("variant-index", data->edit_object_id, 32);
        packet->write_integer("minimum-count", data->minimum, 8);
        packet->write_integer("maximum-count", data->maximum, 8);
        break;
    }
}


// @address 0x442130 ?event_payload_decode@c_simulation_player_editor_request_event_definition@@UAA_NJPAXPAVc_bitstream@@_N@Z
bool c_simulation_player_editor_request_event_definition::event_payload_decode(
    long payload_size, void *payload, c_bitstream *packet, bool decode_for_network)
{
    s_player_editor_request_event_data *data = (s_player_editor_request_event_data *)payload;
    data->requesting_player_absolute_index = (short)packet->read_integer("editor-player-index", 5);
    data->type = packet->read_integer("editor-request-type", 5);
    switch (data->type) {
    case _player_editor_request_change_mode:
        data->player_in_edit_mode = packet->read_bool("editor-desired-mode");
        if (!data->player_in_edit_mode) {
            ::simulation_read_quantized_position(packet, &data->player_location, 16, 0);
            packet->read_axes("player-placement-axes", &data->player_forward, &data->player_up);
            ::simulation_read_quantized_position(packet, &data->placement_location, 16, 0);
            if (packet->read_bool("axes-exist"))
                packet->read_axes("placement-axes", &data->placement_forward, &data->placement_up);
            else {
                memset(&data->placement_forward, 0, sizeof(data->placement_forward));
                memset(&data->placement_up, 0, sizeof(data->placement_up));
            }
        }
        break;
    case _player_editor_place_object:
        ::simulation_read_quantized_position(packet, &data->placement_location, 16, 0);
        packet->read_axes("placement-axes", &data->placement_forward, &data->placement_up);
        data->throw_force = packet->read_quantized_real(
            "throw-force", k_player_editor_minimum_distance, 1.0f, 8, false);
        break;
    case _player_editor_reset_map:
        data->selected_gametype = packet->read_integer("selected-gametype", 32);
        break;
    case _player_editor_create_object:
        ::simulation_read_quantized_position(packet, &data->placement_location, 16, 0);
    case _player_editor_request_edit_object:
    case _player_editor_delete_object_at_variant_index:
        data->edit_object_id = packet->read_integer("edited-object-id", 32);
        break;
    case _player_editor_edit_object_properties:
        {
            data->edit_object_id = packet->read_integer("variant-index", 32);
            s_variant_object_datum object;
            simulation_game_engine_player_runtime_map_variant()->get_variant_object_datum(data->edit_object_id, &object);
            data->object_properties = object.multiplayer_game_object_properties;
            if (packet->read_bool("shape-data-exists")) {
                long shape = packet->read_integer("shape-type", 4);
                // match: 0x442130: pointer __restrict qualifier prevents alias reload
                char * __restrict shape_out = &data->object_properties.shape.m_storage;
                const float minimum = k_player_editor_minimum_distance;
                const float maximum = k_player_editor_maximum_boundary;
                *shape_out = (char)shape;
                data->object_properties.boundary_width_or_radius = dequantize_real(packet->read_integer("shape-boundary-width-radius", 16),
                    minimum, maximum, 16, true);
                data->object_properties.boundary_positive_height = dequantize_real(packet->read_integer("shape-boundary-positive-height", 16),
                    minimum, maximum, 16, true);
                data->object_properties.boundary_negative_height = dequantize_real(packet->read_integer("shape-boundary-negative-height", 16),
                    minimum, maximum, 16, true);
                data->object_properties.boundary_box_length = dequantize_real(packet->read_integer("shape-boundary-box-length", 16),
                    minimum, maximum, 16, true);
            }
            if (packet->read_bool("spawn-time-exists"))
                data->object_properties.spawn_time_in_seconds = (unsigned char)packet->read_integer("spawn_time", 8);
            if (packet->read_bool("shared-storage-exists"))
                data->object_properties.shared_storage = (unsigned char)packet->read_integer("shared-storage", 8);
            if (packet->read_bool("flags-exist"))
                data->object_properties.flags = (unsigned char)packet->read_integer("flags", 8);
            if (packet->read_bool("team-affiliation-exists"))
                data->object_properties.team_affiliation = (e_variant_team_designator)packet->read_integer("team-affiliation", 8);
        }
        break;
    case _player_editor_edit_budget:
        data->edit_object_id = packet->read_integer("variant-index", 32);
        data->minimum = (unsigned char)packet->read_integer("minimum-count", 8);
        data->maximum = (unsigned char)packet->read_integer("maximum-count", 8);
        break;
    }
    return true;
}

// @address 0x488f0 ??_7c_simulation_game_engine_player_entity_definition@@6B@
// @address 0x7200e8 ??__Eg_simulation_game_engine_player_entity_definition@@YAXXZ
// @address 0x722a00 ??__Fg_simulation_game_engine_player_entity_definition@@YAXXZ
// @address 0x7dbea8 g_simulation_game_engine_player_entity_definition
c_simulation_game_engine_player_entity_definition g_simulation_game_engine_player_entity_definition;

extern "C" {
// @address 0x48968 ??_7c_simulation_player_respawn_request_event_definition@@6B@
// @address 0x7dbeac g_simulation_player_respawn_request_event_definition
c_simulation_player_respawn_request_event_definition g_simulation_player_respawn_request_event_definition;
// @address 0x489a0 ??_7c_simulation_player_editor_request_event_definition@@6B@
// @address 0x7dbeb0 g_simulation_player_editor_request_event_definition
c_simulation_player_editor_request_event_definition g_simulation_player_editor_request_event_definition;
}

// @address 0x43eec8 ?entity_type@c_simulation_game_engine_player_entity_definition@@UAA?AW4e_simulation_entity_type@@XZ
e_simulation_entity_type c_simulation_game_engine_player_entity_definition::entity_type()
{
    return _simulation_entity_type_game_engine_player;
}

// @address 0x415268 ?creation_data_size@c_simulation_game_engine_player_entity_definition@@UAAJXZ
long c_simulation_game_engine_player_entity_definition::creation_data_size()
{
    return sizeof(s_simulation_game_engine_player_creation_data);
}

// @address 0x43f840 ?update_flag_count@c_simulation_game_engine_player_entity_definition@@UAAJXZ
long c_simulation_game_engine_player_entity_definition::update_flag_count()
{
    return 17;
}

// @address 0x1c3400 ?initial_update_mask@c_simulation_game_engine_player_entity_definition@@UAAKXZ
unsigned long c_simulation_game_engine_player_entity_definition::initial_update_mask()
{
    return 0;
}

// @address 0x55a910 ?entity_replication_required_for_view_activation@c_simulation_game_engine_player_entity_definition@@UAA_NPBUs_simulation_entity@@@Z
bool c_simulation_game_engine_player_entity_definition::entity_replication_required_for_view_activation(const s_simulation_entity *entity)
{
    return true;
}

// @address 0x1c3400 ?entity_type_is_gameworld_object@c_simulation_game_engine_player_entity_definition@@UAA_NXZ
bool c_simulation_game_engine_player_entity_definition::entity_type_is_gameworld_object()
{
    return false;
}

// @address 0x55a910 ?entity_can_be_created@c_simulation_game_engine_player_entity_definition@@UAA_NPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_game_engine_player_entity_definition::entity_can_be_created(const s_simulation_entity *entity,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x43f820 ?creation_minimum_required_bits@c_simulation_game_engine_player_entity_definition@@UAAJPBUs_simulation_entity@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_game_engine_player_entity_definition::creation_minimum_required_bits(const s_simulation_entity *entity,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 5;
}


// @address 0x55a910 ?entity_state_lossy_compare@c_simulation_game_engine_player_entity_definition@@UAA_NPAX0J@Z
bool c_simulation_game_engine_player_entity_definition::entity_state_lossy_compare(void *state_data_a, void *state_data_b, long state_data_size)
{
    return true;
}

// @address 0x55a910 ?entity_creation_lossy_compare@c_simulation_game_engine_player_entity_definition@@UAA_NPAX0J@Z
bool c_simulation_game_engine_player_entity_definition::entity_creation_lossy_compare(void *creation_data_a, void *creation_data_b, long creation_data_size)
{
    return true;
}

// @address 0x233de8 ?rotate_entity_indices@c_simulation_game_engine_player_entity_definition@@UAAXPBUs_simulation_entity@@@Z
void c_simulation_game_engine_player_entity_definition::rotate_entity_indices(const s_simulation_entity *entity)
{
}

// @address 0x233de8 ?prepare_creation_data_for_gameworld@c_simulation_game_engine_player_entity_definition@@UAAXJPAX@Z
void c_simulation_game_engine_player_entity_definition::prepare_creation_data_for_gameworld(long creation_data_size, void *creation_data)
{
}

// @address 0x233de8 ?prepare_state_data_for_gameworld@c_simulation_game_engine_player_entity_definition@@UAAXKJPAX@Z
void c_simulation_game_engine_player_entity_definition::prepare_state_data_for_gameworld(unsigned long update_mask, long state_data_size, void *state_data)
{
}

// @address 0x415240 ?payload_size@c_simulation_player_respawn_request_event_definition@@UAAJXZ
long c_simulation_player_respawn_request_event_definition::payload_size()
{
    return sizeof(s_player_respawn_target_request_event_data);
}

// @address 0x1c3400 ?number_of_entity_references@c_simulation_player_respawn_request_event_definition@@UAAJXZ
long c_simulation_player_respawn_request_event_definition::number_of_entity_references()
{
    return 0;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_player_respawn_request_event_definition@@UAA_NXZ
bool c_simulation_player_respawn_request_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_player_respawn_request_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_player_respawn_request_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x43dbd0 ?minimum_required_bits@c_simulation_player_respawn_request_event_definition@@UAAJPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
long c_simulation_player_respawn_request_event_definition::minimum_required_bits(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return 11;
}

// @address 0x450698 ?calculate_relevance@c_simulation_player_respawn_request_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_player_respawn_request_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x4409a0 ?gather_requirements_data@c_simulation_player_respawn_request_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_player_respawn_request_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 0;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = 11;
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_player_respawn_request_event_definition@@UAAXJPAX@Z
void c_simulation_player_respawn_request_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}

// @address 0x4409b0 ?event_type@c_simulation_player_editor_request_event_definition@@UAA?AW4e_simulation_event_type@@XZ
e_simulation_event_type c_simulation_player_editor_request_event_definition::event_type()
{
    return _simulation_event_type_player_edit_request;
}

// @address 0x1c3400 ?number_of_entity_references@c_simulation_player_editor_request_event_definition@@UAAJXZ
long c_simulation_player_editor_request_event_definition::number_of_entity_references()
{
    return 0;
}

// @address 0x1c3400 ?reference_delays_entity_deletion@c_simulation_player_editor_request_event_definition@@UAA_NXZ
bool c_simulation_player_editor_request_event_definition::reference_delays_entity_deletion()
{
    return false;
}

// @address 0x55a910 ?event_can_be_transmitted@c_simulation_player_editor_request_event_definition@@UAA_NPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
bool c_simulation_player_editor_request_event_definition::event_can_be_transmitted(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    return true;
}

// @address 0x450698 ?calculate_relevance@c_simulation_player_editor_request_event_definition@@UAAMPBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@M@Z
float c_simulation_player_editor_request_event_definition::calculate_relevance(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data, float zero_relevance_distance)
{
    return simulation_calculate_event_relevance(this, event, zero_relevance_distance, telemetry_data, 0);
}

// @address 0x4409c8 ?gather_requirements_data@c_simulation_player_editor_request_event_definition@@UAA?AUs_simulation_event_requirements@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
s_simulation_event_requirements c_simulation_player_editor_request_event_definition::gather_requirements_data(const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    s_simulation_event_requirements requirements;
    requirements.reference_count = 0;
    requirements.reference_delays_entity_deletion = false;
    requirements.can_be_transmitted = true;
    requirements.minimum_required_bits = c_simulation_player_editor_request_event_definition::minimum_required_bits(event, telemetry_data);
    return requirements;
}

// @address 0x233de8 ?prepare_event_data_for_gameworld@c_simulation_player_editor_request_event_definition@@UAAXJPAX@Z
void c_simulation_player_editor_request_event_definition::prepare_event_data_for_gameworld(long payload_size, void *payload)
{
}
