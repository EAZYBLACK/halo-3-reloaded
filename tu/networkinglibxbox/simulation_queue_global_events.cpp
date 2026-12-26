// networkinglibxbox/simulation_queue_global_events.obj: from the records 0x3af2c0 0x3af420 0x3af6a8 0x3af800 0x3af9a8 0x3afb60 0x3afcc0 0x3afe30 0x3b01d0 0x3b0658 0x3b07d0
#if !defined(_XBOX) || defined(__clang__)
#include "networking/network_trace.h"
#include "networking/simulation_campaign_state.h"
#endif
#include "simulation/simulation_queue_global_events_services.h"
#include "simulation/simulation_queue_player_event_data_types.h"
#include "memory/tls_globals.h"
#include "game/game_engine_scoring_globals.h"
#include "main/main_runtime_globals.h"
#include "memory/data_types.h"
#include "game/game_simulation_types.h"
#include "simulation/simulation_globals.h"
#include "simulation/simulation.h"
#include "math/real_math.h"
#include <string.h>
#include "game/game.h"
#include "game/players.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "game/game_engine_sandbox.h"
#include "game/game_engine_sandbox_engine.h"
#include "simulation/game_interface/simulation_game_internal.h"
#include "simulation/simulation_encoding.h"
#include "simulation/simulation_players.h"
#include "simulation/simulation_queue_global_events.h"
#include "game/game_engine_notifications.h"
#include "memory/bitstream.h"
#include "game/map_variant.h"
#include "game/player_types.h"
#include "simulation/simulation_queue_player_event_types.h"
#include "memory/data.h"
#include "simulation/simulation_queue_types.h"
#include "simulation/simulation_queue_global_event_types.h"
#include "simulation/simulation_world_types.h"
#include "game/game_globals_storage.h"
#include "simulation/simulation_gamestate_entities.h"
#include "math/real_math_types.h"
#include "networking/simulation/simulation_accessors.h"
#include "main/main_flag_state.h"
#include "game/game_engine_sandbox_dependencies.h"
#include "memory/data_absolute_index.h"
#include "simulation/game_interface/simulation_game_engine_player_types.h"
// @compiler xdk6130
// @flags /TP /O2 /Oc
static __forceinline bool simulation_queue_global_events_is_distributed(const game_globals_storage *options)
{
    bool result = false;
    if ((unsigned int)(options->options.game_simulation - 2) <= 1)
        result = true;
    return result;
}
static __forceinline bool simulation_queue_global_events_is_authority(const game_globals_storage *options)
{
    bool result = true;
    if (options->options.game_simulation == _game_simulation_synchronous_client || options->options.game_simulation == _game_simulation_distributed_client)
        result = false;
    return result;
}
void simulation_queue_game_global_event_insert(e_simulation_queue_game_global_event_type game_global_event_type)
{
    if (!game_is_playback())
    {
        const game_globals_storage *options = tls_game_globals();
        if (simulation_queue_global_events_is_distributed(options) && !simulation_queue_global_events_is_authority(options))
            return;

        unsigned char buffer[128];
        c_bitstream packet;
        bitstream_initialize(&packet, buffer, sizeof(buffer));
        packet.begin_writing(1, 0, false);
        packet.write_integer("game-global-event-type", game_global_event_type, 4);
        packet.finish_writing(0);
        long bit_position = packet.m_bitstream_data.current_memory_bit_position;
        long window_bits_used = packet.m_bitstream_data.accumulator_bit_count;
        long data_size = (bit_position + window_bits_used + 7) / 8;
        if (!packet.error_occurred())
        {
            c_simulation_world *world = simulation_get_world();
            s_simulation_queue_element *element = 0;
            world->simulation_queue_allocate(_simulation_queue_element_type_game_global_event, data_size, &element);
            if (element)
            {
                memcpy(element->data, buffer, data_size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}
static __forceinline bool simulation_queue_global_events_world_is_local(const c_simulation_world *world)
{
    return world->m_world_type != _simulation_world_type_synchronous_game_client && world->m_world_type != _simulation_world_type_synchronous_playback_client && world->m_world_type != _simulation_world_type_distributed_client;
}
extern "C" void simulation_queue_game_global_event_apply(const s_simulation_queue_element *element)
{
    c_bitstream packet;
    bitstream_construct(&packet, (unsigned char *)element->data, element->data_size);
    packet.begin_reading();
    unsigned long event_type = packet.read_integer("game-global-event-type", 4);
#if !defined(_XBOX) || defined(__clang__)
    if (!packet.error_occurred() && event_type == _simulation_queue_game_global_event_type_save_and_quit)
        simulation_campaign_state_record_global_event((long)event_type);
#endif
    if (!packet.error_occurred())
    {
        switch (event_type)
        {
        case _simulation_queue_game_global_event_type_claim_authority_gameworld:
            c_simulation_world::claim_authority_gameworld();
            break;
        case _simulation_queue_game_global_event_type_game_simulation_server:
            game_simulation_set(_game_simulation_distributed_server);
            break;
        case _simulation_queue_game_global_event_type_game_finish:
            game_won();
            break;
        case _simulation_queue_game_global_event_type_revert_map:
            main_globals.revert_map = true;
            break;
        case _simulation_queue_game_global_event_type_reset_map:
            main_globals.reset_map = true;
            main_globals.reset_map_random_seed = false;
            break;
        case _simulation_queue_game_global_event_type_save_and_quit:
            if (!simulation_globals_get()->performed_main_save_and_exit_campaign_immediately_this_map)
            {
                simulation_globals_get()->performed_main_save_and_exit_campaign_immediately_this_map = true;
                main_globals.save_map_and_exit = true;
            }
            break;
        case _simulation_queue_game_global_event_type_simulation_reset_complete:
            if (!game_is_playback())
            {
                c_simulation_world *world = simulation_get_world();
                if (!simulation_queue_global_events_world_is_local(world))
                    world->send_player_acknowledgements(true);
            }
            simulation_globals_get()->simulation_reset_in_progress = false;
            break;
        case _simulation_queue_game_global_event_type_simulation_reset_initiate:
            simulation_globals_get()->simulation_reset_in_progress = true;
            break;
        case _simulation_queue_game_global_event_type_simulation_going_active:
            if (tls_game_globals()->options.game_mode == _game_mode_campaign && game_is_cooperative())
                players_update_for_checkpoint();
            break;
        }
    }
}
#if !defined(_XBOX) || defined(__clang__)
// A predicted campaign client (simulation_campaign_state.cpp): the host's events that end the game, which its
// simulation queue applies only on the host, as apply above has them.
void simulation_queue_game_global_event_apply_from_host(long event_type)
{
    NETWORK_TRACE("G host event=%ld", event_type);
    switch (event_type)
    {
    case _simulation_queue_game_global_event_type_game_finish:
        game_won();
        break;
    case _simulation_queue_game_global_event_type_save_and_quit:
        if (!simulation_globals_get()->performed_main_save_and_exit_campaign_immediately_this_map)
        {
            simulation_globals_get()->performed_main_save_and_exit_campaign_immediately_this_map = true;
            main_globals.save_map_and_exit = true;
        }
        break;
    }
}
#endif
// @address 0x3c5ab8 simulation_queue_game_global_bookkeeping_event_insert
void simulation_queue_game_global_bookkeeping_event_insert(void)
{
    if (!game_is_playback())
    {
        const game_globals_storage *options = tls_game_globals();
        if (simulation_queue_global_events_is_distributed(options) && !simulation_queue_global_events_is_authority(options))
            return;

        unsigned char buffer[128];
        c_bitstream packet;
        bitstream_initialize(&packet, buffer, sizeof(buffer));
        packet.begin_writing(1, 0, false);
        packet.write_integer("game-global-event-type", 0, 1);
        packet.finish_writing(0);
        long bit_position = packet.m_bitstream_data.current_memory_bit_position;
        long window_bits_used = packet.m_bitstream_data.accumulator_bit_count;
        long data_size = (bit_position + window_bits_used + 7) / 8;
        if (!packet.error_occurred())
        {
            c_simulation_world *world = simulation_get_world();
            s_simulation_queue_element *element = 0;
            world->simulation_queue_allocate(_simulation_queue_element_type_game_global_bookkeeping_event, data_size, &element);
            if (element)
            {
                memcpy(element->data, buffer, data_size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}
void simulation_queue_player_event_insert(e_simulation_queue_player_event_type player_event_type, long player_index, const s_simulation_queue_player_event_data *event_data)
{
    if (!game_is_playback())
    {
        if (simulation_queue_global_events_is_distributed(tls_game_globals()) && !simulation_queue_global_events_is_authority(tls_game_globals()))
            return;

        unsigned char buffer[128];
        c_bitstream packet;
        bitstream_initialize(&packet, buffer, sizeof(buffer));
        packet.begin_writing(1, 0, false);
        packet.write_integer("player-event-type", player_event_type, 2);
        packet.write_integer("player-index", (unsigned short)player_index, 4);
        switch (player_event_type)
        {
        case _simulation_queue_player_event_activation_status:
            packet.write_bool("active", event_data->active_in_game);
            break;
        case _simulation_queue_player_event_respawn_target:
            packet.write_integer("respawn_target_absolute_player_index", event_data->respawn_target_absolute_player_index + 1, 5);
            break;
        default:
            // match: 0x3c5c10: type is 0..1; without the hint the switch keeps a bounds branch and repeats the packet setup
            __assume(0);
        }
        packet.finish_writing(0);
        long window_bits_used = packet.m_bitstream_data.accumulator_bit_count;
        long bit_position = packet.m_bitstream_data.current_memory_bit_position;
        long data_size = (bit_position + window_bits_used + 7) / 8;
        if (!packet.error_occurred())
        {
            c_simulation_world *world = simulation_get_world();
            s_simulation_queue_element *element = 0;
            world->simulation_queue_allocate(_simulation_queue_element_type_player_event, data_size, &element);
            if (element)
            {
                memcpy(element->data, buffer, data_size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}
static __forceinline player_datum *simulation_queue_player_get(const s_data_array *array, long player_index)
{
    return const_cast<player_datum *>(datum_get<player_datum>(array, player_index));
}
void simulation_queue_player_event_apply(const s_simulation_queue_element *element)
{
    c_bitstream packet;
    bitstream_construct(&packet, (unsigned char *)element->data, element->data_size);
    packet.begin_reading();
    unsigned long event_type = packet.read_integer("player-event-type", 2);
    long absolute_player_index = packet.read_integer("player-index", 4);
    const s_data_array *players = tls_player_data();
    long player_index = datum_absolute_index_to_index(players, absolute_player_index);
    if (!packet.error_occurred())
    {
        if (event_type >= 1)
        {
            long absolute_target_index = packet.read_integer("respawn_target_absolute_player_index", 5) - 1;
            player_datum *player = simulation_queue_player_get(players, player_index);
            if (absolute_target_index != -1)
                player->dead_camera_target_player_index =
                    datum_absolute_index_to_index(tls_player_data(), absolute_target_index);
            else
                player->dead_camera_target_player_index = -1;
            simulation_action_game_engine_player_update((short)player_index, FLAG(_simulation_game_engine_player_update_desired_respawn_bit));
        }
        else
        {
            bool active = packet.read_bool("active");
            player_datum *player = simulation_queue_player_get(players, player_index);
            if ((long)(player->flags & FLAG(_player_active_in_game_bit)) != active)
            {
                if (active)
                    player->flags |= FLAG(_player_active_in_game_bit);
                else
                    player->flags &= ~FLAG(_player_active_in_game_bit);
                if (active)
                    game_engine_player_activated(player_index);
                simulation_action_game_engine_player_update((short)player_index, FLAG(_simulation_game_engine_player_update_active_in_game_bit));
            }
        }
    }
}
void simulation_queue_player_update_insert(const simulation_player_update *player_update)
{
    if (!game_is_playback())
    {
        const game_globals_storage *options = tls_game_globals();
        if (simulation_queue_global_events_is_distributed(options) && !simulation_queue_global_events_is_authority(options))
            return;

        unsigned char buffer[1024];
        c_bitstream packet;
        bitstream_initialize(&packet, buffer, sizeof(buffer));
        packet.begin_writing(1, 0, false);
        simulation_player_update_encode(&packet, player_update);
        packet.finish_writing(0);
        long *stream_bit_position = &packet.m_bitstream_data.current_memory_bit_position;
        long bit_position = *stream_bit_position;
        long data_size = (bit_position + packet.m_bitstream_data.accumulator_bit_count + 7) / 8;
        if (!packet.error_occurred())
        {
            c_simulation_world *world = simulation_get_world();
            s_simulation_queue_element *element = 0;
            world->simulation_queue_allocate(_simulation_queue_element_type_player_update, data_size, &element);
            if (element)
            {
                memcpy(element->data, buffer, data_size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}

void simulation_queue_player_update_apply(const s_simulation_queue_element *element)
{
    simulation_player_update player_update = { 0 };
    c_bitstream packet;
    bitstream_construct(&packet, (unsigned char *)element->data, element->data_size);
    packet.begin_reading();
    simulation_player_update_decode(&packet, &player_update);
    if (!packet.error_occurred())
    {
        switch (player_update.update_type)
        {
        case _simulation_player_update_type_left_game:
            simulation_player_update_apply_left_game(&player_update);
            break;
        case _simulation_player_update_type_swap:
            simulation_player_update_apply_swap(&player_update);
            break;
        case _simulation_player_update_type_remove:
            simulation_player_update_apply_remove(&player_update);
            break;
        case _simulation_player_update_type_added:
            simulation_player_update_apply_added(&player_update);
            break;
        case _simulation_player_update_type_configuration:
            simulation_player_update_apply_configuration(&player_update);
            break;
        }
    }
    packet.finish_reading();
}
void simulation_queue_gamestates_delete_insert(const s_simulation_queue_gamestate_clear_data *gamestate_clear_data)
{
    if (!game_is_playback())
    {
        const game_globals_storage *options = tls_game_globals();
        if (simulation_queue_global_events_is_distributed(options) && !simulation_queue_global_events_is_authority(options))
            return;

        unsigned char buffer[1024];
        c_bitstream packet;
        bitstream_initialize(&packet, buffer, sizeof(buffer));
        packet.begin_writing(1, 0, false);
        for (long word_index = 0; word_index < 64; word_index++)
            packet.write_integer("clear-data", gamestate_clear_data->simulation_gamestate_entities_to_clear[word_index], 32);
        packet.finish_writing(0);
        long *stream_bit_position = &packet.m_bitstream_data.current_memory_bit_position;
        long bit_position = *stream_bit_position;
        long data_size = (bit_position + packet.m_bitstream_data.accumulator_bit_count + 7) / 8;
        if (!packet.error_occurred())
        {
            c_simulation_world *world = simulation_get_world();
            s_simulation_queue_element *element = 0;
            world->simulation_queue_allocate(_simulation_queue_element_type_gamestates_delete, data_size, &element);
            if (element)
            {
                memcpy(element->data, buffer, data_size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}
static __forceinline void simulation_gamestate_entities_clear_by_flags(const s_simulation_queue_gamestate_clear_data *gamestate_clear_data)
{
    for (long absolute_index = 0; absolute_index < 2048; absolute_index++)
    {
        if ((gamestate_clear_data->simulation_gamestate_entities_to_clear[absolute_index >> 5] & (1UL << (absolute_index & 31))) != 0)
        {
            s_simulation_gamestate_entity *datum = &((s_simulation_gamestate_entity *)tls_simulation_gamestate_entity_data()->data)[absolute_index];
            long gamestate_index = absolute_index | (datum->identifier << 16);
            ::datum_delete(tls_simulation_gamestate_entity_data(), gamestate_index);
        }
    }
}
void simulation_queue_gamestates_delete_apply(const s_simulation_queue_element *element)
{
    c_bitstream packet;
    bitstream_construct(&packet, (unsigned char *)element->data, element->data_size);
    s_simulation_queue_gamestate_clear_data clear_data;
    memset(&clear_data, 0, sizeof(clear_data));
    packet.begin_reading();
    unsigned long *bits = clear_data.simulation_gamestate_entities_to_clear;
    for (long word_index = 0; word_index < 64; word_index++)
        bits[word_index] = packet.read_integer("clear-data", 32);
    if (!packet.error_occurred())
        simulation_gamestate_entities_clear_by_flags(&clear_data);
    packet.finish_reading();
}


extern "C" void simulation_queue_sandbox_event_insert(s_simulation_queue_sandbox_event_data *event_data)
{
    if (!game_is_playback())
    {
        const game_globals_storage *options = tls_game_globals();
        if (simulation_queue_global_events_is_distributed(options) && !simulation_queue_global_events_is_authority(options))
            return;
        unsigned char buffer[128];
        c_bitstream packet;
        bitstream_initialize(&packet, buffer, sizeof(buffer));
        packet.begin_writing(1, 0, false);
        packet.write_integer("event-type", event_data->type, 4);
        switch (event_data->type)
        {
        case _sandbox_event_create_object:
            packet.write_integer("player-index", event_data->player_absolute_index + 1, 5);
            simulation_write_definition_index("object-definition-index", &packet, event_data->object_definition_index);
            simulation_write_quantized_position(&packet, &event_data->position, 16, false, 0);
            break;
        case _sandbox_event_edit_budget:
            packet.write_integer("player-index", event_data->player_absolute_index + 1, 5);
            simulation_write_definition_index("object-definition-index", &packet, event_data->object_definition_index);
            packet.write_integer("maximum-count", event_data->quota_max, 8);
            packet.write_integer("minimum-count", event_data->quota_min, 8);
            break;
        case _sandbox_event_delete_object:
        case _sandbox_event_grab_object:
            packet.write_integer("player-index", event_data->player_absolute_index + 1, 5);
            packet.write_integer("map-variant-index", event_data->map_variant_index, 32);
            break;
        case _sandbox_event_drop_object:
        {
            packet.write_integer("map-variant-index", event_data->map_variant_index, 32);
            packet.write_quantized_real("throw-force", event_data->throw_force, 0.0f, 1.0f, 8, false, false);
            break;
        }
        case _sandbox_event_switch_mode:
            packet.write_integer("player-index", event_data->player_absolute_index + 1, 5);
            break;
        case _sandbox_event_change_gametype:
            packet.write_integer("player-index", event_data->player_absolute_index + 1, 5);
            packet.write_integer("selected-gametype", event_data->selected_gametype, 32);
            break;
        case _sandbox_event_edit_properties:
            packet.write_integer("player-index", event_data->player_absolute_index + 1, 5);
            packet.write_integer("map-variant-index", event_data->map_variant_index, 16);
            packet.write_integer("game-engine-flags", event_data->properties.game_engine_flags, 16);
            packet.write_integer("respawn-rate", event_data->properties.spawn_time_in_seconds, 8);
            packet.write_integer("shared-storage", event_data->properties.shared_storage, 8);
            packet.write_integer("team-affiliation", event_data->properties.team_affiliation, 8);
            packet.write_integer("flags", event_data->properties.flags, 8);
            packet.write_integer("cached-object-type", event_data->properties.cached_object_type, 8);
            packet.write_integer("shape-type", event_data->properties.shape, 8);
            packet.write_raw_data("shape-boundary", &event_data->properties.boundary_width_or_radius, 128);
            break;
        }
        packet.finish_writing(0);
        long window_bits_used = packet.m_bitstream_data.accumulator_bit_count;
        long bit_position = packet.m_bitstream_data.current_memory_bit_position;
        long data_size = (bit_position + window_bits_used + 7) / 8;
        if (!packet.error_occurred())
        {
            c_simulation_world *world = simulation_get_world();
            s_simulation_queue_element *element = 0;
            world->simulation_queue_allocate(_simulation_queue_element_type_sandbox_event, data_size, &element);
            if (element)
            {
                memcpy(element->data, buffer, data_size);
                world->simulation_queue_enqueue(element);
            }
        }
    }
}
static __forceinline float simulation_queue_global_events_read_quantized_real(
    c_bitstream *packet, const char *debug_string, float min_value, float max_value, long size_in_bits, bool exact_midpoint)
{
    long quantized = packet->read_integer(debug_string, size_in_bits);
    return dequantize_real(quantized, min_value, max_value, size_in_bits, exact_midpoint);
}
static __forceinline void simulation_queue_sandbox_event_decode(c_bitstream *packet, s_simulation_queue_sandbox_event_data *action)
{
    memset(action, 0, sizeof(*action));
    action->player_absolute_index = -1;
    long encoded_player_index;
    action->type = packet->read_integer("event-type", 4);
    switch (action->type)
    {
    case _sandbox_event_create_object:
        encoded_player_index = packet->read_integer("player-index", 5);
        action->player_absolute_index = encoded_player_index - 1;
        action->object_definition_index = simulation_read_definition_index("object-definition-index", packet);
        simulation_read_quantized_position(packet, &action->position, 16, 0);
        break;
    case _sandbox_event_edit_budget:
        encoded_player_index = packet->read_integer("player-index", 5);
        action->player_absolute_index = encoded_player_index - 1;
        action->object_definition_index = simulation_read_definition_index("object-definition-index", packet);
        action->quota_max = (unsigned char)packet->read_integer("maximum-count", 8);
        action->quota_min = (unsigned char)packet->read_integer("minimum-count", 8);
        break;
    case _sandbox_event_delete_object:
    case _sandbox_event_grab_object:
        encoded_player_index = packet->read_integer("player-index", 5);
        action->player_absolute_index = encoded_player_index - 1;
        action->map_variant_index = packet->read_integer("map-variant-index", 32);
        break;
    case _sandbox_event_drop_object:
        action->map_variant_index = packet->read_integer("map-variant-index", 32);
        action->throw_force = simulation_queue_global_events_read_quantized_real(packet, "throw-force", 0.0f, 1.0f, 8, false);
        break;
    case _sandbox_event_switch_mode:
        encoded_player_index = packet->read_integer("player-index", 5);
        action->player_absolute_index = encoded_player_index - 1;
        break;
    case _sandbox_event_change_gametype:
        encoded_player_index = packet->read_integer("player-index", 5);
        action->player_absolute_index = encoded_player_index - 1;
        action->selected_gametype = packet->read_integer("selected-gametype", 32);
        break;
    case _sandbox_event_edit_properties:
        encoded_player_index = packet->read_integer("player-index", 5);
        action->player_absolute_index = encoded_player_index - 1;
        action->map_variant_index = packet->read_integer("map-variant-index", 16);
        action->properties.game_engine_flags = (unsigned short)packet->read_integer("game-engine-flags", 16);
        action->properties.spawn_time_in_seconds = (unsigned char)packet->read_integer("respawn-rate", 8);
        action->properties.shared_storage = (unsigned char)packet->read_integer("shared-storage", 8);
        action->properties.team_affiliation = (e_variant_team_designator)packet->read_integer("team-affiliation", 8);
        action->properties.flags = (unsigned char)packet->read_integer("flags", 8);
        action->properties.cached_object_type = (signed char)packet->read_integer("cached-object-type", 8);
        action->properties.shape = (e_multiplayer_object_boundary_shape)packet->read_integer("shape-type", 8);
        packet->read_raw_data("shape-boundary", &action->properties.boundary_width_or_radius, 128);
        break;
    }
}
static __forceinline void simulation_queue_sandbox_event_execute(const s_simulation_queue_sandbox_event_data *action)
{
    if (action->player_absolute_index != -1)
    {
        long player_index = player_try_and_get_player_index_from_absolute_player_index(action->player_absolute_index);
        if (player_index != -1)
        {
            if (((player_datum *)player_data->data)[datum_index_to_absolute_index(player_index)].unit_index != -1)
            {
                switch (action->type)
                {
                case _sandbox_event_create_object:
                    game_engine_sandbox_set_object_definition_index(action->object_definition_index, player_index, &action->position);
                    break;
                case _sandbox_event_delete_object:
                    if (game_engine_is_sandbox())
                    {
                        tls_game_engine_globals()->sandbox.object_under_cursor[datum_index_to_absolute_index(player_index)] = -1;
                        c_sandbox_engine::player_delete_object(player_index, action->map_variant_index);
                    }
                    break;
                case _sandbox_event_grab_object:
                    game_engine_sandbox_start_editing_object(player_index, action->map_variant_index);
                    break;
                case _sandbox_event_switch_mode:
                    game_engine_sandbox_toggle_player_mode(player_index);
                    break;
                case _sandbox_event_edit_properties:
                    game_engine_sandbox_update_variant_object_properties(player_index, action->map_variant_index, &action->properties);
                    break;
                case _sandbox_event_edit_budget:
                    game_engine_sandbox_update_budget_quotas(player_index, action->object_definition_index, action->quota_max, action->quota_min);
                    break;
                case _sandbox_event_change_gametype:
                    break;
                case _sandbox_event_drop_object:
                    break;
                default:
                    // match: 0x3c65e0: action is 0..7; without the hint the switch gains a range check and the 7/4 tail drops below a branch
                    __assume(0);
                }
            }
            if (action->type == _sandbox_event_change_gametype)
                game_engine_sandbox_change_gametype(player_index, action->selected_gametype);
        }
    }
    if (action->type == _sandbox_event_drop_object)
        game_engine_sandbox_stop_editing_object(action->map_variant_index, action->throw_force, 0);
}
void simulation_queue_sandbox_event_apply(const s_simulation_queue_element *element)
{
    s_simulation_queue_sandbox_event_data action;
    c_bitstream packet;
    bitstream_construct(&packet, (unsigned char *)element->data, element->data_size);
    packet.begin_reading();
    simulation_queue_sandbox_event_decode(&packet, &action);
    if (!packet.error_occurred())
        simulation_queue_sandbox_event_execute(&action);
    packet.finish_reading();
}
// @address 0x3c6240 simulation_queue_sandbox_event_insert
// @address 0x3c56d0 ?simulation_queue_game_global_event_insert@@YAXW4e_simulation_queue_game_global_event_type@@@Z
// @address 0x3c5db8 ?simulation_queue_player_event_apply@@YAXPBUs_simulation_queue_element@@@Z
// @address 0x3c5f70 ?simulation_queue_player_update_insert@@YAXPBUsimulation_player_update@@@Z
// @address 0x3c60d0 ?simulation_queue_player_update_apply@@YAXPBUs_simulation_queue_element@@@Z
// @address 0x3c65e0 ?simulation_queue_sandbox_event_apply@@YAXPBUs_simulation_queue_element@@@Z
// @address 0x3c6a68 ?simulation_queue_gamestates_delete_insert@@YAXPBUs_simulation_queue_gamestate_clear_data@@@Z
// @address 0x3c6be0 ?simulation_queue_gamestates_delete_apply@@YAXPBUs_simulation_queue_element@@@Z
// @address 0xb2568 ?begin_writing@c_bitstream@@QAAXJJ_N@Z
// @address 0xb2ba0 ?finish_writing@c_bitstream@@QAAXPAJ@Z
// @address 0x907a0 ?game_is_playback@@YA_NXZ
// @address 0xb2960 ?quantize_real@@YAJMMMJ_N0@Z
// @address 0x231c30 ?reset@c_bitstream@@QAAXJ@Z
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x3c4730 ?simulation_player_update_encode@@YAXPAVc_bitstream@@PBUsimulation_player_update@@@Z
// @address 0x3d6378 ?simulation_queue_allocate@c_simulation_world@@QAAXW4e_simulation_queue_element_type@@JPAPAUs_simulation_queue_element@@@Z
// @address 0x3d6550 ?simulation_queue_enqueue@c_simulation_world@@QAAXPAUs_simulation_queue_element@@@Z
// @address 0x425660 ?simulation_write_definition_index@@YAXPBDPAVc_bitstream@@J@Z
// @address 0x3c3fe8 ?simulation_write_quantized_position@@YAXPAVc_bitstream@@PBTreal_point3d@@J_NPBTreal_rectangle3d@@@Z
// @address 0x231d70 ?write_bits_internal@c_bitstream@@AAAXPBEJ@Z
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
// @address 0x3c5830 simulation_queue_game_global_event_apply
// @address 0x3d5340 ?send_player_acknowledgements@c_simulation_world@@QAAX_N@Z
// @address 0x1c8c00 ?game_simulation_set@@YAXW4e_game_simulation_type@@@Z
// @address 0x1c8f70 ?game_won@@YAXXZ
// @address 0xa85c8 ?game_is_cooperative@@YA_NXZ
// @address 0xb8490 ?players_update_for_checkpoint@@YAXXZ
// @address 0x3c5c10 ?simulation_queue_player_event_insert@@YAXW4e_simulation_queue_player_event_type@@JPBUs_simulation_queue_player_event_data@@@Z
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
