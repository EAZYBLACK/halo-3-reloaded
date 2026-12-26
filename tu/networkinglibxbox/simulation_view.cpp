// networkinglibxbox/simulation_view.obj: from the records 0x3d6c68 0x3d7040 0x3d71e8 0x3d72c0 0x3d7330 0x3d7410 0x3d7510 0x3d75e0 0x3d7868 0x3d7938 0x3d79c8 0x3d7b48 0x3d7d60 0x3d7e70 0x3d7f60 0x3d81f0 0x3d8278 0x3d8488 0x3d86f8 0x3d8820 0x3d88f8 0x3d8aa8 0x4c0540 0x4c08d0
// @flags /TP /O2 /J /Oc
#include "simulation/simulation_watcher_types.h"
#include "game/game_results_storage_types.h"
#include "networking/simulation/simulation_entity_definition_types.h"
#include "simulation/simulation_distributed_world_types.h"
#include "networking/simulation/simulation_entity_database.h"
#include "networking/replication/replication_entity_view_state_types.h"
#include "networking/network_observer_owner_types.h"
#include "memory/tls_globals.h"
#include "game/game_time_types.h"
#include "interface/gui_widget_types.h"
#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include <string.h>
#include "game/player_types.h"
#include "game/game_globals_storage.h"
#include "game/game.h"
#include "networking/logic/network_session_interface.h"
#include "simulation/simulation.h"
#include "game/game_results.h"
#include "networking/network_time.h"
#include "cache/cache_files.h"
#include "saved_games/saved_film.h"
#include "memory/crc.h"
#include "simulation/simulation_view.h"
#include "networking/transport/transport_security.h"
#include "networking/messages/network_message_type_collection.h"
#include "networking/messages/network_message_handler_types.h"
#include "simulation/simulation_players_types.h"
#include "simulation/simulation_world.h"
#include "networking/simulation/simulation_view_telemetry.h"
#include "simulation/simulation_world_types.h"
#include "saved_games/text_stream_types.h"
#include "networking/network_channel_client_info_types.h"
#include "saved_games/game_state.h"
#include "simulation/simulation_view_reason_types.h"
#include "networking/tools/network_blf.h"
#include "game/game_results_team_data_types.h"
#include "simulation/simulation_view_establishment_mode_types.h"
#include "networking/online/online_url.h"
#include "networking/online/online_file_game_api_parser.h"
#include "game/game_results_replicator.h"
#include "networking/network_configuration_types.h"
#include "networking/network_configuration.h"
#include "networking/network_time_types.h"
#include "simulation/simulation_globals.h"
#include "main/main_runtime_globals.h"
#include "simulation/simulation_view_api.h"
#include "memory/game_state_globals.h"
#include "networking/delivery/network_channel.h"
#include "networking/session/network_session_parameter_observer.h"
#include "networking/replication/replication_scheduler.h"
#include "networking/replication/replication_entity_manager_view.h"
#include "networking/replication/replication_entity_manager.h"
#include "networking/replication/replication_event_manager.h"
#include "simulation/simulation_distributed_view.h"
#include "main/main_flag_state.h"
#include "interface/gui_widget.h"
#include "interface/gui_custom_bitmap_widget.h"
#include "networking/tools/blf_header_types.h"
#include "interface/user_interface_error_manager.h"
#if !defined(_XBOX) || defined(__clang__)
#include "networking/simulation_campaign_state.h"
#endif
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "interface/c_gui_screen_widget.h"
#include "interface/gui_screens/campaign/gui_screen_download_widget.h"
#include "networking/tools/blf_authentication_types.h"
#include "networking/online/online_files_globals.h"
#include "game/game_results_incremental_update.h"
#include "game/game_results_incremental_storage.h"
#include "networking/network_time_since_access.h"
#include "networking/online/online_url_name_globals.h"
#include "tag_files/string_ids.h"
#include "networking/session/network_session_parameter_payload_types.h"
#include "networking/logic/storage/network_http_request_queue.h"
#include "networking/online/online_lsp_service_type.h"
#include "networking/online/online_service_record.h"
#include "saved_games/game_state_compression_types.h"
extern template char *c_static_string<1024>::append_print(const char *format, ...);
#if !defined(_XBOX) || defined(__clang__)
extern "C" void __cdecl port_write_error(const char *text);
#endif

struct s_simulation_view_bitmap_header
{
    s_blf_header header;
    long data_size;
    unsigned char data[0];
};

struct s_simulation_view_game_results_message
{
    long establishment_identifier;
    long update_number;
    s_game_results_incremental_update incremental_update;
};

#pragma pack(push, 1)
struct s_download_compressed_chunk : s_blf_header
{
    unsigned char compression_type;
    unsigned long decoded_size;
};
#pragma pack(pop)

// @address 0x3f13b8 simulation_view_distributed_join_in_progress
// @address 0x3eff80 simulation_view_failed_to_join
// @address 0x3f10d8 ?synchronous_catchup_complete@c_simulation_view@@QAAXXZ
// @address 0x3f0eb0 ?kill_view@c_simulation_view@@AAAXW4e_simulation_view_reason@@@Z
// @address 0x3f14e0 ?handle_view_establishment@c_game_results_replicator@@QAAX_N@Z
// @address 0x3efff0 ?update@c_simulation_view@@QAAXXZ
// @address 0x3f00d0 ?set_view_establishment@c_simulation_view@@QAAXW4e_simulation_view_establishment_mode@@J@Z
// @address 0x3f02a0 ?handle_remote_establishment@c_simulation_view@@QAA_NW4e_simulation_view_establishment_mode@@JJPBX@Z
// @address 0x3f0528 simulation_view_establishment_verify_cache_file_signature
// @address 0x3f0688 ?handle_player_acknowledge@c_simulation_view@@QAA_NKKPBUs_player_identifier@@@Z
// @address 0x3f0a20 ?handle_synchronous_actions@c_simulation_view@@QAA_NJJKPBUplayer_action@@K@Z
// @address 0x3f0b30 ?dispatch_synchronous_actions@c_simulation_view@@QAAXKPBUplayer_action@@K@Z
// @address 0x3d3ce0 ?get_player_active_mask@c_simulation_world@@QBAKXZ
// @address 0x3ee6f0 ?get_player_is_in_game@c_simulation_watcher@@QBA_NJPBUs_player_identifier@@@Z
// @address 0x3f15b8 ?update@c_game_results_replicator@@QAAXXZ
// @address 0x8e609c ?g_game_results_globals@@3U0@A
// @address 0x3efd00 ?detach_observer_channel@c_simulation_view@@QAAXXZ
// @address 0x3efea8 ?send_message@c_simulation_view@@QBAXW4e_network_message_type@@JPBX_N@Z
// @address 0x3f01d0 simulation_view_send_establishment_message
// @address 0x430870 ?reset@c_replication_event_manager_view@@QAAXXZ
// @address 0x431198 ?reset@c_replication_entity_manager_view@@QAAXXZ
// @address 0x3f2a38 ?observer_channel_backlogged@c_network_observer@@QBA_NW4e_network_observer_owner@@JW4e_network_message_type@@@Z
// @address 0x3f22d0 ?observer_channel_send_message@c_network_observer@@QAAXW4e_network_observer_owner@@J_NW4e_network_message_type@@JPBX@Z
// @address 0x90608 GetTickCount
// @address 0x3b5110 ?is_out_of_sync@c_simulation_world@@QBA_NXZ
// @address 0xa56040 ?g_current_game_results@@3Vc_game_results@@A
// @address 0x8298b0 ?g_network_configuration@@3Us_network_configuration@@A
// @address 0x3f0c20 ?update_view_activation_state@c_simulation_view@@AAAXXZ
// @address 0x3f1148 simulation_view_synchronous_catchup_send_data
typedef c_replication_scheduler s_simulation_replication_scheduler;


class c_simulation_entity_database;
struct s_entity_definition;

// s_network_message_view_establishment (networking/messages/network_messages_simulation.h) with room for the map signature.
struct s_view_message
{
    long establishment_mode;
    long establishment_identifier;
    bool signature_exists;
    long signature_size_bytes;
    char signature_data[60];
};


struct s_simulation_view_catchup_message {
    s_network_message_synchronous_gamestate header;
    unsigned char data[65528];
};
typedef char simulation_view_catchup_data_offset[(offsetof(s_simulation_view_catchup_message, data) == 16) ? 1 : -1];


class c_simulation_world;




static __forceinline bool simulation_view_entity_has_fatal_error(const c_replication_entity_manager_view *view)
{
    return view->m_fatal_error;
}
static __forceinline bool simulation_view_event_has_fatal_error(const c_replication_event_manager_view *view)
{
    return view->m_fatal_error;
}
static __forceinline bool simulation_view_results_has_fatal_error(const c_game_results_replicator *replicator)
{
    return replicator->m_fatal_error;
}
static __forceinline bool simulation_view_active(const c_simulation_view *view)
{
    return view->m_simulation_active;
}
static __forceinline long simulation_view_get_next_update_number(const c_simulation_world *world)
{
    return world->m_next_update_number;
}
static __forceinline long simulation_view_get_establishment_identifier(const c_simulation_view *view)
{
    return view->m_view_establishment_identifier;
}
static __forceinline bool simulation_view_game_results_recording()
{
    return g_game_results_globals.recording;
}
static __forceinline c_replication_event_manager *simulation_view_get_event_manager(c_simulation_world *world)
{
    return &world->m_distributed_world->m_event_manager;
}
static __forceinline c_replication_entity_manager *simulation_view_get_entity_manager(c_simulation_world *world)
{
    return &world->m_distributed_world->m_entity_manager;
}
static __forceinline void simulation_view_deregister_telemetry_provider(s_simulation_replication_scheduler *scheduler)
{
    scheduler->m_telemetry_provider = 0;
}
static __forceinline void simulation_view_destroy_scheduler(s_simulation_replication_scheduler *scheduler)
{
    scheduler->m_initialized = false;
}
static __forceinline bool simulation_view_player_exists(const c_simulation_player *player)
{
    return player->m_player_index != -1;
}
static __forceinline void simulation_view_synchronous_catchup_terminate(c_simulation_view *view)
{
    if (view->m_synchronous_catchup_buffer_offset != -1)
    {
        view->m_synchronous_catchup_buffer_offset = -1;
        view->m_synchronous_catchup_stage = _synchronous_catchup_not_in_progress;
        view->m_synchronous_catchup_start_update = -1;
        view->m_synchronous_catchup_time_of_last_activity = -1;
    }
}

static __forceinline bool simulation_view_player_is_in_game(const c_simulation_world *world, long player_index, const s_player_identifier *identifier)
{
    long absolute_index = (unsigned short)player_index;
    bool result = false;
    if (absolute_index >= 0 && (unsigned long)absolute_index < 16)
    {
        const c_simulation_player *player = &world->m_players[absolute_index];
        if (simulation_view_player_exists(player))
        {
            s_player_identifier player_identifier;
            player_identifier = player->m_player_identifier;
            if (memcmp(identifier, &player_identifier, sizeof(player_identifier)) == 0 &&
                world->m_watcher->get_player_is_in_game(absolute_index, identifier))
                result = true;
        }
    }
    return result;
}

static __forceinline bool simulation_view_game_results_finalized()
{
    return g_current_game_results.initialized && g_current_game_results.finalized;
}
static __forceinline void simulation_view_deregister_client(s_simulation_replication_scheduler *scheduler, long index)
{
    scheduler->m_total_terminator_bits -= scheduler->m_client_terminator_bits[index];
    scheduler->m_clients[index] = 0;
}
static __forceinline void simulation_view_deregister_entity_view(c_replication_entity_manager *manager, long index)
{
    manager->m_views[index]->reset();
    manager->m_views[index] = 0;
    manager->m_view_mask &= ~(1 << index);
}
static __forceinline void simulation_view_deregister_event_view(c_replication_event_manager *manager, long index)
{
    manager->m_views[index]->reset();
    manager->m_view_mask &= ~(1 << index);
    manager->m_views[index] = 0;
}
static __forceinline void simulation_view_destroy_event_view(c_replication_event_manager_view *view)
{
    view->reset();
    view->m_initialized = false;
}
static __forceinline void simulation_view_destroy_entity_view(c_replication_entity_manager_view *view)
{
    view->m_initialized = false;
}
static __forceinline void simulation_view_observer_channel_release(c_network_observer *observer, long index)
{
    c_network_observer::s_channel_observer *channel_observer = &observer->m_channel_observers[index];
    channel_observer->owner_flags &= ~(1 << c_network_observer::_observer_qos_complete_bit);
}

void c_simulation_view::detach_observer_channel()
{
    if (m_view_establishment_mode != _simulation_view_establishment_mode_none)
        set_view_establishment(_simulation_view_establishment_mode_none, -1);
    if (!this->is_distributed() && m_synchronous_catchup_buffer_offset != -1)
        simulation_view_synchronous_catchup_terminate(this);
    m_channel->m_simulation_interface = 0;
    m_channel_interface.dispose();
    if (this->is_distributed())
    {
        c_replication_event_manager *event_manager = simulation_view_get_event_manager(m_world);
        c_replication_entity_manager *entity_manager = simulation_view_get_entity_manager(m_world);
        simulation_view_deregister_client(&m_distributed_view->m_replication_scheduler, 1);
        simulation_view_deregister_client(&m_distributed_view->m_replication_scheduler, 0);
        simulation_view_deregister_telemetry_provider(&m_distributed_view->m_replication_scheduler);
        simulation_view_deregister_entity_view(entity_manager, m_world_view_index);
        simulation_view_deregister_event_view(event_manager, m_world_view_index);
        ((c_replication_control_view *)&m_distributed_view->m_control_view)->destroy();
        simulation_view_destroy_event_view(&m_distributed_view->m_event_view);
        simulation_view_destroy_entity_view(&m_distributed_view->m_entity_view);
        simulation_view_destroy_scheduler(&m_distributed_view->m_replication_scheduler);
    }
    simulation_view_observer_channel_release(m_observer, m_observer_channel_index);
    m_channel_connection_identifier = -1;
    m_channel = 0;
    m_observer_channel_index = -1;
    m_observer = 0;
}

void c_simulation_view::send_message(e_network_message_type message_type, long message_size, const void *message_payload, bool check_for_backlog) const
{
    if (m_world->is_out_of_sync())
        return;
    if (m_observer_channel_index != -1)
    {
        if (check_for_backlog && m_observer->observer_channel_backlogged(_network_observer_owner_simulation, m_observer_channel_index, message_type))
        {
            c_network_observer::s_channel_observer *channel_observer = &m_observer->m_channel_observers[m_observer_channel_index];
            c_network_channel *channel = &channel_observer->channel;
            if (channel->m_channel_state == _network_channel_state_connected)
            {
                if (!(channel_observer->message_backlog_mask & (1i64 << message_type)))
                    channel_observer->message_backlog_mask |= 1i64 << message_type;
            }
        }
        else
            m_observer->observer_channel_send_message(_network_observer_owner_simulation, m_observer_channel_index, false,
                message_type, message_size, message_payload);
    }
}

extern "C" void simulation_view_send_establishment_message(c_simulation_view *view)
{
    s_view_message message;
    memset(&message, 0, sizeof(message));
    long type = view->m_view_establishment_mode;
    message.establishment_mode = type;
    message.establishment_identifier = view->m_view_establishment_identifier;
    if (type == _simulation_view_establishment_mode_established)
    {
        long size = 0;
        const void *data = 0;
        if (cache_file_get_content_signature((unsigned long *)&size, &data))
        {
            message.signature_size_bytes = size;
            if (size > 0)
                memcpy(message.signature_data, data, size);
        }
        else
        {
            message.signature_size_bytes = 0;
        }
        message.signature_exists = true;
    }
    view->send_message(_network_message_view_establishment, sizeof(message), &message, false);
}

extern "C" void simulation_view_failed_to_join(c_simulation_view *view)
{
    bool quiet = view->m_view_type == _simulation_view_type_distributed_to_remote_authority || view->m_view_type == _simulation_view_type_distributed_to_remote_client;
    if (!quiet && view->m_synchronous_catchup_buffer_offset != -1)
        view->synchronous_catchup_complete();
    view->kill_view(_simulation_view_reason_failed_to_join);
}

void c_simulation_view::update()
{
    if (!is_dead() && this->is_distributed())
    {
        if (simulation_view_entity_has_fatal_error(&m_distributed_view->m_entity_view))
            kill_view(_simulation_view_reason_replication_entity_error);
        else if (simulation_view_event_has_fatal_error(&m_distributed_view->m_event_view))
            kill_view(_simulation_view_reason_replication_event_error);
        else if (simulation_view_results_has_fatal_error(&m_distributed_view->m_game_results_replicator))
            kill_view(_simulation_view_reason_replication_game_results_error);
    }
    if (!is_dead() && this->is_distributed())
        m_distributed_view->m_game_results_replicator.update();
}

void c_simulation_view::set_view_establishment(e_simulation_view_establishment_mode establishment_mode, long establishment_identifier)
{
    bool valid_transition;
    if (establishment_mode < _simulation_view_establishment_mode_established)
        valid_transition = establishment_identifier == -1;
    else if (establishment_mode == _simulation_view_establishment_mode_established)
        valid_transition = establishment_identifier >= 0;
    else if (m_view_establishment_mode == _simulation_view_establishment_mode_active && establishment_mode == _simulation_view_establishment_mode_joining)
        valid_transition = establishment_identifier >= 0;
    else
        valid_transition = establishment_identifier == m_view_establishment_identifier && establishment_mode == m_view_establishment_mode + 1;
    if (!valid_transition)
        kill_view(_simulation_view_reason_mode_error);
    else if (m_view_establishment_mode != establishment_mode || m_view_establishment_identifier != establishment_identifier)
    {
        m_view_establishment_mode = establishment_mode;
        m_view_establishment_identifier = establishment_identifier;
        simulation_view_send_establishment_message(this);
        this->update_view_activation_state();
    }
}

#if !defined(_XBOX) || defined(__clang__)
void c_simulation_view::reopen()
{
    if (is_dead() || m_view_establishment_mode < _simulation_view_establishment_mode_established)
        return;
    m_view_establishment_mode = _simulation_view_establishment_mode_connected;
    m_view_establishment_identifier = -1;
    simulation_view_send_establishment_message(this);
    update_view_activation_state();
}
#endif

bool c_simulation_view::handle_remote_establishment(e_simulation_view_establishment_mode establishment_mode, long establishment_identifier,
    long signature_size_bytes, const void *signature_data)
{
    bool result = false;
    if (m_world && m_channel)
    {
        bool send_establishment = false;
        long old_mode = m_view_establishment_mode;
        long old_identifier = m_view_establishment_identifier;
        long old_remote_mode = m_remote_establishment_mode;
        long old_remote_identifier = m_remote_establishment_identifier;
        m_remote_establishment_mode = establishment_mode;
        m_remote_establishment_identifier = establishment_identifier;
        if (!is_dead())
        {
            if (this->is_client_view())
            {
                if (m_view_establishment_mode < _simulation_view_establishment_mode_established)
                {
                    if (m_remote_establishment_mode >= _simulation_view_establishment_mode_established || m_remote_establishment_identifier != -1)
                        send_establishment = true;
                }
                else if (m_view_establishment_mode == _simulation_view_establishment_mode_established)
                {
                    if (m_remote_establishment_mode != _simulation_view_establishment_mode_established || m_remote_establishment_identifier != m_view_establishment_identifier)
                    {
                        if (old_remote_mode == _simulation_view_establishment_mode_established && old_remote_identifier == m_view_establishment_identifier)
                            kill_view(_simulation_view_reason_mode_error);
                        else if (m_remote_establishment_mode < _simulation_view_establishment_mode_connected)
                        {
                            if (!this->is_distributed() && m_synchronous_catchup_buffer_offset != -1)
                                simulation_view_synchronous_catchup_terminate(this);
                            m_view_establishment_mode = _simulation_view_establishment_mode_connected;
                            m_view_establishment_identifier = -1;
                            simulation_view_send_establishment_message(this);
                            this->update_view_activation_state();
                        }
                        else
                            send_establishment = true;
                    }
                }
                else
                {
                    if (m_remote_establishment_mode == _simulation_view_establishment_mode_none)
                        kill_view(_simulation_view_reason_remote_ended);
                    else if (!(m_remote_establishment_identifier == m_view_establishment_identifier &&
                        m_remote_establishment_mode == _simulation_view_establishment_mode_joining && old_remote_mode == _simulation_view_establishment_mode_active) &&
                        !(m_remote_establishment_identifier == m_view_establishment_identifier && m_remote_establishment_mode > _simulation_view_establishment_mode_established &&
                        m_remote_establishment_mode <= m_view_establishment_mode && m_remote_establishment_mode == old_remote_mode + 1))
                        kill_view(_simulation_view_reason_mode_error);
                }
            }
            else
            {
                if (establishment_mode == _simulation_view_establishment_mode_established && m_view_establishment_identifier == -1)
                    set_view_establishment(establishment_mode, establishment_identifier);
                else if (establishment_mode >= _simulation_view_establishment_mode_established && m_view_establishment_identifier == establishment_identifier)
                    set_view_establishment(establishment_mode, establishment_identifier);
#if !defined(_XBOX) || defined(__clang__)
                else if (m_view_establishment_mode >= _simulation_view_establishment_mode_established && establishment_mode == _simulation_view_establishment_mode_connected &&
                    simulation_campaign_state_follow_host_reload(this))
                    ;
#endif
                else if (m_view_establishment_mode >= _simulation_view_establishment_mode_established)
                    kill_view(_simulation_view_reason_remote_ended);
                else if (old_remote_mode == _simulation_view_establishment_mode_none && establishment_mode > _simulation_view_establishment_mode_none)
                    send_establishment = true;
            }
        }
        if (!is_dead())
        {
            if (signature_size_bytes != -1)
            {
                if (!simulation_view_establishment_verify_cache_file_signature(this, signature_size_bytes, signature_data))
                    kill_view(_simulation_view_reason_signature_invalid);
            }
            else if (establishment_mode == _simulation_view_establishment_mode_established)
                kill_view(_simulation_view_reason_mode_error);
        }
        if (send_establishment)
            simulation_view_send_establishment_message(this);
        this->update_view_activation_state();
        result = true;
    }
    return result;
}

extern "C" bool simulation_view_establishment_verify_cache_file_signature(c_simulation_view *view, unsigned long foreign_signature_size, const void *foreign_signature_bytes)
{
    unsigned long session_size = 0;
    const void *session_data = 0;
    bool matched = false;
    if (cache_file_get_content_signature(&session_size, &session_data) != 0)
    {
        game_globals_storage *globals = tls_game_globals();
        unsigned int full;
        if (globals != 0 && (globals->initializing || globals->map_active))
            full = 1;
        else
            full = 0;
        if ((unsigned char)full == 0 || globals->options.game_mode != _game_mode_campaign)
            full = 1;
        else
            full = 0;
        int compared;
        if (foreign_signature_size == 60)
            compared = cache_file_compare_digests(
                (const unsigned char *)foreign_signature_bytes, session_size, (const unsigned char *)session_data, (unsigned char)full);
        else
            compared = 0;
        matched = true;
        if ((compared & 0xffU) == 0)
            matched = false;
    }
    return matched;
}

// @address 0x3f05f8 ?client_join_is_finished@c_simulation_view@@QBA_NXZ
bool c_simulation_view::client_join_is_finished(void) const
{
    bool result = false;
    if (this->is_distributed())
    {
        if (!simulation_view_distributed_join_in_progress(const_cast<c_simulation_view *>(this)))
            result = true;
    }
    else
    {
        if (!this->synchronous_catchup_in_progress())
            result = true;
    }
    return result;
}

bool c_simulation_view::handle_player_acknowledge(unsigned long player_valid_mask, unsigned long player_in_game_mask,
    const s_player_identifier *player_identifiers)
{
    bool result = false;
    if (this->established())
    {
        unsigned long acknowledged_players = 0;
        for (long player_index = 0; player_index < 16; ++player_index)
        {
            if ((player_valid_mask & (1 << player_index)) && (player_in_game_mask & (1 << player_index)) &&
                simulation_view_player_is_in_game(m_world, player_index, &player_identifiers[player_index]))
                acknowledged_players |= 1 << player_index;
        }
        if (this->client_in_game())
        {
            if (m_world->get_player_active_mask() & ~acknowledged_players)
                kill_view(_simulation_view_reason_player_activation_error);
        }
        m_simulation_player_acknowledged_mask = acknowledged_players;
        result = true;
    }
    return result;
}

bool c_simulation_view::handle_synchronous_actions(
    long action_number, long client_update_number, unsigned long valid_user_mask, const player_action *user_actions, unsigned long action_test_flags)
{
    bool result = false;
    c_simulation_world *world = m_world;
    long world_type = world->m_world_type;
    bool unusable = world_type == _simulation_world_type_local_playback || world_type == _simulation_world_type_synchronous_playback_authority || world_type == _simulation_world_type_synchronous_playback_client;
    if (!unusable && action_number >= m_synchronous_received_action_number && client_update_number >= m_synchronous_acknowledged_update_number &&
        client_update_number < world->m_next_update_number)
    {
        if (world->m_world_state == _simulation_world_state_active)
        {
            m_synchronous_received_action_number = action_number;
            m_synchronous_acknowledged_update_number = client_update_number;
            for (long player_index = 0; player_index < 4; ++player_index)
            {
                if (valid_user_mask & (1 << player_index))
                {
                    c_simulation_player *player = simulation_world_find_player_by_machine(world, &m_remote_machine_identifier, player_index);
                    if (player && player->m_player_type == _simulation_player_type_remote_synchronous)
                    {
                        player->m_current_action = user_actions[player_index];
                        player->m_action_test_flags = action_test_flags;
                        player->m_current_action_time = tls_game_time_globals()->time;
                    }
                }
            }
        }
        result = true;
    }
    return result;
}

void c_simulation_view::dispatch_synchronous_actions(unsigned long valid_user_mask, const player_action *user_actions, unsigned long action_test_flags)
{
    if (simulation_view_active(this))
    {
        const long update_number = simulation_view_get_next_update_number(m_world) - 1;
#if !defined(_XBOX) || defined(__clang__)
        static const c_simulation_view *s_last_view = 0;
        static long s_last_update_number = -1;
        static unsigned long s_last_dispatch_ms = 0;
        const unsigned long now_ms = network_time_get();
        const long elapsed_ms = (long)(now_ms - s_last_dispatch_ms);
        // one actions message per update and 33 ms (from Summer's halo-3 port, v0.10.2): no duplicates at high FPS
        const long min_dispatch_ms = 33;
        if (s_last_view == this && m_synchronous_next_action_number > 0 && update_number == s_last_update_number &&
            elapsed_ms >= 0 && elapsed_ms < min_dispatch_ms)
        {
            return;
        }
        s_last_view = this;
        s_last_update_number = update_number;
        s_last_dispatch_ms = now_ms;
#endif
        s_network_message_synchronous_actions message;
        memset(&message, 0, sizeof(message));
        message.action_number = m_synchronous_next_action_number;
        m_synchronous_next_action_number++;
        message.current_update_number = update_number;
        message.valid_user_mask = valid_user_mask;
        for (long player_index = 0; player_index < 4; ++player_index)
        {
            if (valid_user_mask & (1 << player_index))
                memcpy(&message.user_actions[player_index], &user_actions[player_index], sizeof(player_action));
        }
        message.action_test_flags = action_test_flags;
        send_message(_network_message_synchronous_actions, sizeof(message), &message, true);
    }
}

void c_simulation_view::update_view_activation_state(void)
{
    bool simulation_established = false;
    bool simulation_active = false;
    if (this->m_world && this->m_channel &&
        this->m_view_establishment_identifier == this->m_remote_establishment_identifier)
    {
        simulation_established = this->m_view_establishment_mode >= _simulation_view_establishment_mode_established && this->m_remote_establishment_mode >= _simulation_view_establishment_mode_established;
        simulation_active = this->m_view_establishment_mode >= _simulation_view_establishment_mode_active && this->m_remote_establishment_mode >= _simulation_view_establishment_mode_active;
    }
    if (simulation_established != this->established())
    {
        this->m_channel_interface.set_established(simulation_established);
        if (!simulation_established)
        {
            if (this->is_client_view())
            {
                this->m_simulation_player_acknowledged_mask = 0;
                if (this->m_view_type == _simulation_view_type_synchronous_to_remote_client)
                {
                    this->m_synchronous_received_action_number = -1;
                    this->m_synchronous_acknowledged_update_number = -1;
                    if (this->m_synchronous_catchup_buffer_offset != -1)
                    {
                        this->m_synchronous_catchup_buffer_offset = -1;
                        this->m_synchronous_catchup_stage = _synchronous_catchup_not_in_progress;
                        this->m_synchronous_catchup_start_update = -1;
                        this->m_synchronous_catchup_time_of_last_activity = -1;
                    }
                }
                else if (this->m_view_type == _simulation_view_type_distributed_to_remote_client)
                {
                    if (this->m_distributed_view->m_entity_view.m_replicating)
                        this->m_distributed_view->m_entity_view.m_replicating = false;
                }
            }
            else if (this->m_view_type == _simulation_view_type_synchronous_to_remote_authority)
            {
                this->m_synchronous_next_action_number = 0;
                if (this->m_synchronous_catchup_buffer_offset != -1)
                {
                    this->m_synchronous_catchup_buffer_offset = -1;
                    this->m_synchronous_catchup_stage = _synchronous_catchup_not_in_progress;
                    this->m_synchronous_catchup_start_update = -1;
                    this->m_synchronous_catchup_time_of_last_activity = -1;
                }
            }
        }
        if (this->is_distributed())
            this->m_distributed_view->m_game_results_replicator.handle_view_establishment(simulation_established);
        c_simulation_world *world = this->m_world;
        if (simulation_established)
        {
            c_simulation_view *authority = 0;
            s_simulation_world_view_iterator iterator;
            iterator.view_type_mask = 10;
            iterator.next_world_view_index = 0;
            world->iterator_next(&iterator, &authority);
            if (this == authority)
            {
                simulation_reset();
                if (!simulation_globals_get()->simulation_reset_in_progress)
                    world->send_player_acknowledgements(true);
            }
        }
    }
    if (this->m_simulation_active != simulation_active)
    {
        this->m_simulation_active = simulation_active;
        c_simulation_world *world = this->m_world;
        if (simulation_active)
        {
            c_simulation_view *authority = 0;
            s_simulation_world_view_iterator iterator;
            iterator.view_type_mask = 10;
            iterator.next_world_view_index = 0;
            world->iterator_next(&iterator, &authority);
            if (this == authority && world->m_world_state == _simulation_world_state_joining)
                world->update_client_join_progress();
        }
        {
            c_simulation_view *authority = 0;
            s_simulation_world_view_iterator iterator;
            iterator.view_type_mask = 10;
            iterator.next_world_view_index = 0;
            world->iterator_next(&iterator, &authority);
            if (this == authority && world->m_world_state == _simulation_world_state_active && !simulation_active && this->m_view_establishment_mode == _simulation_view_establishment_mode_joining)
                world->change_state_joining(0);
        }
    }
}

void c_simulation_view::kill_view(e_simulation_view_reason death_reason)
{
    if (!is_dead())
    {
#if !defined(_XBOX) || defined(__clang__)
        const game_globals_storage *game = tls_game_globals();
        if (game && game->options.game_mode == _game_mode_campaign &&
            (m_world->m_world_type == _simulation_world_type_synchronous_game_authority ||
                m_world->m_world_type == _simulation_world_type_synchronous_game_client ||
                m_world->m_world_type == _simulation_world_type_distributed_authority ||
                m_world->m_world_type == _simulation_world_type_distributed_client))
        {
            char text[256];
            csnzprintf(text, sizeof(text),
                "port: campaign: simulation view lost reason=%d world=%ld channel=%ld establishment=%d map=%d update=%ld network_ms=%lu\n",
                (int)death_reason, m_world->m_world_type, m_observer_channel_index, (int)m_view_establishment_mode,
                (int)game->options.map_id, m_world->m_next_update_number, network_time_get());
            port_write_error(text);
        }
#endif
        set_view_establishment(_simulation_view_establishment_mode_none, -1);
        m_view_death_reason = death_reason;
        if (m_world->m_world_type == _simulation_world_type_synchronous_game_authority && tls_game_globals()->options.game_mode == _game_mode_campaign)
        {
            ::network_squad_session_request_campaign_quit(_campaign_quit_reason_player_left, m_observer_channel_index);
        }
    }
}

static __forceinline unsigned long simulation_view_crc_new()
{
    return 0xFFFFFFFF;
}

static __forceinline bool simulation_view_get_compressed_game_state(c_simulation_view *view)
{
    if (game_state_globals.game_state_compressor.m_status == _game_state_compressor_contains_compressed_gamestate)
        return true;
    if (game_is_playback())
        return saved_film_manager_load_pending_gamestate_to_compressor();
    void *buffer = 0;
    unsigned long buffer_size;
    c_simulation_world *world = view->m_world;
    long world_type = world->m_world_type;
    bool is_dedicated = world_type != _simulation_world_type_synchronous_game_client && world_type != _simulation_world_type_synchronous_playback_client && world_type != _simulation_world_type_distributed_client;
    if (is_dedicated)
        world->m_gamestate_flushed = true;
    return game_state_compressor_game_state_get_compressed(&game_state_globals.game_state_compressor, _game_state_proc_state_loading, _game_state_compression_level_fast,
        &buffer, &buffer_size);
}


// @address 0x3f0808 ?handle_synchronous_gamestate@c_simulation_view@@QAA_NPBUs_network_message_synchronous_gamestate@@PBX@Z
bool c_simulation_view::handle_synchronous_gamestate(const s_network_message_synchronous_gamestate *message, const void *gamestate_data)
{
    bool success = false;
    if (game_state_globals.game_state_compressor.m_locked)
    {
        switch (message->message_type)
        {
        case _synchronous_gamestate_message_initiate_join:
            if (m_world->m_world_state == _simulation_world_state_joining && m_synchronous_catchup_buffer_offset == -1)
            {
                m_synchronous_catchup_buffer_offset = 0;
                m_synchronous_catchup_time_of_last_activity = network_time_get();
                m_synchronous_catchup_finish_time = -1;
                m_world->time_start(message->next_update_number, true);
                m_synchronous_catchup_stage = _synchronous_catchup_preparing_for_gamestate;
                c_simulation_world *world = m_world;
                long world_type = world->m_world_type;
                bool immediate = world_type == _simulation_world_type_local_playback || world_type == _simulation_world_type_synchronous_playback_authority || world_type == _simulation_world_type_synchronous_playback_client;
                if (!immediate)
                    world->time_set_immediate_update(true);
                success = true;
            }
            break;
        case _synchronous_gamestate_message_gamestate_chunk:
            if (m_synchronous_catchup_buffer_offset != -1 && m_synchronous_catchup_buffer_offset == message->chunk_offset)
            {
                long size = message->chunk_size;
                long offset = message->chunk_offset;
                if ((unsigned long)offset <= 0x3fffff)
                {
                    if (offset + size >= 0x400000)
                        size = 0x400000 - offset;
                    memcpy((char *)game_state_globals.game_state_compressor.m_compressed_game_state_buffer + offset, gamestate_data, size);
                }
                game_state_globals.game_state_compressor.m_status = _game_state_compressor_pending_gamestate_decompress;
                success = true;
                m_synchronous_catchup_buffer_offset = message->chunk_size + message->chunk_offset;
            }
            break;
        case _synchronous_gamestate_message_checksums:
            {
                if (m_synchronous_catchup_buffer_offset != -1)
                {
                    game_state_globals.game_state_compressor.m_compressed_game_state_size = m_synchronous_catchup_buffer_offset;
                    if (crc_checksum_buffer(0xFFFFFFFF, game_state_globals.game_state_compressor.m_compressed_game_state_buffer,
                        game_state_globals.game_state_compressor.m_compressed_game_state_size) == message->compressed_checksum)
                    {
                        if (!main_globals.gamestate_decompression_pending)
                            main_globals.gamestate_decompression_pending = true;
                        m_world->m_gamestate_flush_client_skip = true;
                        m_synchronous_catchup_stage = _synchronous_catchup_client_decompressing_gamestate;
                        success = true;
                        break;
                    }
                }
                kill_view(_simulation_view_reason_synchronous_catchup_fail);
            }
            break;
        }
    }
    return success;
}

// @address 0x3f0f38 ?synchronous_catchup_initiate@c_simulation_view@@QAA_NXZ
bool c_simulation_view::synchronous_catchup_initiate(void)
{
    bool success = true;
    bool result = false;
    m_synchronous_catchup_attempt_count++;
    if (game_state_globals.game_state_compressor.m_locked)
        success = simulation_view_get_compressed_game_state(this);
    if (success) {
        c_simulation_world *world = m_world;
        long time;
        m_synchronous_catchup_buffer_offset = 0;
        m_synchronous_catchup_stage = _synchronous_catchup_intiate;
        m_synchronous_catchup_start_update = world->m_next_update_number;
        if (network_time_globals.time_locked)
            time = network_time_globals.time_locked_timestamp;
        else
            time = GetTickCount();
        m_synchronous_catchup_time_of_last_activity = time;
        m_synchronous_catchup_finish_time = -1;
        memset(&m_checksum_message, 0, sizeof(m_checksum_message));
        m_checksum_message.message_type = _synchronous_gamestate_message_checksums;
        m_checksum_message.compressed_checksum = crc_checksum_buffer(simulation_view_crc_new(), game_state_globals.game_state_compressor.m_compressed_game_state_buffer,
            game_state_globals.game_state_compressor.m_compressed_game_state_size);
        const void *game_state_buffer = game_state_globals.base_address;
        m_checksum_message.decompressed_checksum = simulation_view_crc_new();
        m_checksum_message.decompressed_checksum = crc_checksum_buffer(m_checksum_message.decompressed_checksum, game_state_buffer, 0x7e0000);
        result = true;
    }
    return result;
}


// @address 0x7ce554 k_synchronous_client_catchup_maximum_item_size
long k_synchronous_client_catchup_maximum_item_size = 2560;
long k_synchronous_client_catchup_gamestate_block_size = k_synchronous_client_catchup_maximum_item_size;
static __forceinline c_game_state_compressor *simulation_view_game_state_get_compressor()
{
    return &game_state_globals.game_state_compressor;
}
static __forceinline long simulation_view_channel_get_message_space_available(const c_network_channel *channel)
{
    long available = 0;
    if (channel->m_channel_state == _network_channel_state_connected)
        available = channel->m_message_queue.get_space_available();
    return available;
}
static __forceinline const char *simulation_view_game_state_get_buffer(
    const c_game_state_compressor *compressor, long offset, long requested_size, long *size)
{
    const char *buffer = NULL;
    *size = requested_size;
    if (offset >= 0 && offset < compressor->m_compressed_game_state_size) {
        if (offset + requested_size >= compressor->m_compressed_game_state_size)
            *size = compressor->m_compressed_game_state_size - offset;
        buffer = (const char *)compressor->m_compressed_game_state_buffer + offset;
    } else {
        *size = 0;
    }
    return buffer;
}
// @address 0x3f1148 simulation_view_synchronous_catchup_send_data
extern "C" void simulation_view_synchronous_catchup_send_data(c_simulation_view *view)
{
    c_game_state_compressor *compressor = simulation_view_game_state_get_compressor();
    if (view->established()) {
        if (!compressor->m_locked) {
            view->kill_view(_simulation_view_reason_synchronous_catchup_fail);
        } else {
            bool complete = false;
            long minimum_space = k_synchronous_client_catchup_maximum_item_size * 3 / 2;
            for (;;) {
                if (simulation_view_channel_get_message_space_available(view->m_channel) < minimum_space || complete) break;
                view->m_synchronous_catchup_time_of_last_activity = network_time_globals.time_locked ? network_time_globals.time_locked_timestamp : GetTickCount();
                switch (view->m_synchronous_catchup_stage) {
                case _synchronous_catchup_intiate: {
                    s_network_message_synchronous_gamestate message;
                    memset(&message, 0, sizeof(message));
                    message.message_type = _synchronous_gamestate_message_initiate_join;
                    message.next_update_number = view->m_synchronous_catchup_start_update;
                    view->send_message(_network_message_synchronous_gamestate, sizeof(message), &message, false);
                    view->m_synchronous_catchup_stage = _synchronous_catchup_in_progress;
                    break;
                }
                case _synchronous_catchup_in_progress: {
                    long *attempt = &view->m_synchronous_catchup_buffer_offset;
                    long offset = *attempt;
                    long count = k_synchronous_client_catchup_gamestate_block_size;
                    const char *source = simulation_view_game_state_get_buffer(compressor, offset, count, &count);
                    if (count > 0) {
                        s_simulation_view_catchup_message message;
                        memset(&message.header, 0, sizeof(message.header));
                        message.header.message_type = _synchronous_gamestate_message_gamestate_chunk;
                        message.header.chunk_offset = offset;
                        message.header.chunk_size = count;
                        memcpy(message.data, source, count);
                        view->send_message(_network_message_synchronous_gamestate, message.header.chunk_size + sizeof(message.header), &message, false);
                        view->m_synchronous_catchup_buffer_offset = count + view->m_synchronous_catchup_buffer_offset;
                    }
                    if (count != k_synchronous_client_catchup_gamestate_block_size) view->m_synchronous_catchup_stage = _synchronous_catchup_finish;
                    break;
                }
                case _synchronous_catchup_finish:
                    view->send_message(_network_message_synchronous_gamestate, sizeof(view->m_checksum_message), &view->m_checksum_message, false);
                    complete = true;
                    view->m_synchronous_catchup_stage = _synchronous_catchup_client_decompressing_gamestate;
                    break;
                case _synchronous_catchup_client_decompressing_gamestate:
                    complete = true;
                    break;
                default:
                    view->kill_view(_simulation_view_reason_synchronous_catchup_fail);
                    break;
                }
            }
        }
    }
}

static __forceinline long simulation_view_next_active_entity(const c_replication_entity_manager_view *view, long previous)
{
    long index;
    if (previous == -1)
        index = 0;
    else
        index = (previous & 0x3ff) + 1;
    long result = -1;
    for (; index < 1024; ++index)
    {
        short state = view->m_entity_data[index].state;
        if (state == _replication_entity_view_state_ready || state == _replication_entity_view_state_replicating)
        {
            result = view->m_entity_data[index].entity_index;
            break;
        }
    }
    return result;
}

extern "C" unsigned char simulation_view_distributed_join_in_progress(c_simulation_view *view)
{
    bool result = false;
    if (view->m_distributed_view->m_entity_view.m_replicating)
    {
        long entity_index = -1;
        c_replication_entity_manager *manager = &view->m_world->m_distributed_world->m_entity_manager;
        c_simulation_entity_database *database = &view->m_world->m_distributed_world->m_entity_database;
        while ((entity_index = simulation_view_next_active_entity(&view->m_distributed_view->m_entity_view, entity_index)) != -1)
        {
            long absolute_index = entity_index & 0x3ff;
            if (!(manager->m_entity_data[absolute_index].flags & FLAG(_replication_entity_marked_for_deletion_flag)))
            {
                s_simulation_entity *entity = &database->m_entity_data[absolute_index];
                c_simulation_entity_definition *definition = database->get_entity_definition(entity->entity_type);
                if (definition->entity_replication_required_for_view_activation(entity))
                    { result = 1; break; }
            }
        }
    }
    return result;
}

void c_game_results_replicator::handle_view_establishment(bool simulation_established)
{
    if (simulation_established) {
        if ((1 << m_view->m_view_type) & (FLAG(_simulation_view_type_synchronous_to_remote_client) | FLAG(_simulation_view_type_distributed_to_remote_client))) {
            memset(&m_game_results_incremental, 0, sizeof(m_game_results_incremental));
            m_sending_updates = 1;
            m_update_timestamp = -1;
            m_update_number = 0;
        } else {
            memset(&m_game_results_incremental, 0, sizeof(m_game_results_incremental));
            m_update_number = 0;
            g_game_results_globals.updating = true;
            m_receiving_updates = 1;
        }
    } else {
        if (m_sending_updates)
            m_sending_updates = 0;
        if (m_receiving_updates) {
            g_game_results_globals.updating = false;
            m_receiving_updates = 0;
        }
    }
}

void c_game_results_replicator::update()
{
    if (m_view->is_distributed() && m_view->established() && m_sending_updates && simulation_view_game_results_recording() &&
        (m_update_timestamp == -1 || !m_game_results_incremental.finalized && simulation_view_game_results_finalized() ||
            network_time_since(m_update_timestamp) > g_network_configuration.game_results_update_interval_msec))
    {
        if (!m_view->observer_channel_backlogged(_network_message_distributed_game_results))
            send_game_results_update();
        else
            m_view->observer_channel_set_waiting_on_backlog(_network_message_distributed_game_results);
    }
}

// @address 0x4d8778 screenshots_file_share_previewer_screen_widget_load_image
extern "C" unsigned char screenshots_file_share_previewer_screen_widget_load_image(c_gui_widget *widget, const s_simulation_view_bitmap_header *chunk, unsigned long chunk_length)
{
    unsigned char result = false;
    if (chunk && chunk_length >= 16)
    {
        c_gui_custom_bitmap_widget *bitmap = (c_gui_custom_bitmap_widget *)widget->get_child_widget(_gui_bitmap, _string_id_gui__screenshots_preview);
        const char *data = (const char *)chunk->data;
        if (bitmap && chunk->data_size <= (long)((const char *)chunk - data + chunk_length))
            result = gui_custom_bitmap_widget_load_from_buffer(bitmap, true, data, chunk->data_size, _custom_bitmap_desired_aspect_ratio_16x9);
    }
    return result;
}

// @address 0x4d8380 screenshots_file_share_previewer_screen_widget_update_download
extern "C" void screenshots_file_share_previewer_screen_widget_update_download(c_screenshots_file_share_previewer_screen_widget *screen)
{
    switch (screen->m_state)
    {
    case c_screenshots_file_share_previewer_screen_widget::_preview_state_downloading:
    {
        unsigned char success;
        const char *data;
        long size;
        long status;
        {
            const char *result = 0;
            long result_size = 0;
            status = screen->m_image_downloader.get_data(&result, &result_size);
            data = result;
            size = result_size;
        }
        if (status == _http_download_status_succeeded)
        {
            if (data && size > 0)
            {
                success = false;
                unsigned long chunk_size = 0;
                const s_simulation_view_bitmap_header *bitmap = (const s_simulation_view_bitmap_header *)network_blf_buffer_reader_find_chunk(
                    data, size, 'scnd', 1, _blf_file_authentication_type_none, &chunk_size);
                if (bitmap)
                    success = screenshots_file_share_previewer_screen_widget_load_image(screen, bitmap, chunk_size);
                else
                {
                    const void *payload = network_blf_buffer_reader_find_chunk(data, size, '_cmp', 1, _blf_file_authentication_type_none, &chunk_size);
                    if (payload && (long)chunk_size <= 0x4d800)
                    {
                        const s_blf_header *header = static_cast<const s_blf_header *>(payload) - 1;
                        const s_download_compressed_chunk *chunk = static_cast<const s_download_compressed_chunk *>(header);
                        if (!chunk->compression_type && chunk->decoded_size <= 0x4d800)
                        {
                            unsigned long compressed_size = chunk->chunk_size - sizeof(*chunk);
                            char scratch[0x10000];
                            const unsigned long *decoded_size = &chunk->decoded_size;
                            char *destination = screen->m_uncompress_buffer;
                            if (runtime_data_decompress(decoded_size, compressed_size, (void *)(destination),
                                        (unsigned long *)(&screen->m_uncompress_buffer_length), 0x4d800, sizeof(scratch), (void *)(scratch)))
                                success = screenshots_file_share_previewer_screen_widget_load_image(screen,
                                    (const s_simulation_view_bitmap_header *)destination, *decoded_size);
                        }
                    }
                }
                screen->m_state = c_screenshots_file_share_previewer_screen_widget::_preview_state_done;
                if (!success)
                    screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
                return;
            }
        }
        else if (status == _http_download_status_pending)
            return;

    
        break;
    
    }
    case c_screenshots_file_share_previewer_screen_widget::_preview_state_staging:
    {
        const char *data = 0;
        long size = 0;
        long status = screen->m_request_downloader.get_data(&data, &size);
        if (status == _http_download_status_succeeded)
        {
            if (data && size > 0)
            {
                c_static_string<256> name;
                c_url_string url;
                char value[256];
                c_online_file_game_api_parser parser((char *)data, size);
                if (parser.read_string("InitialUrl: ", (char *)(value), sizeof(value)))
                    name.set(value);
                url.set(&c_url_string(name.get_string(), c_url_string::_cachable_type_no));
                url.set_request_type(_network_http_request_queue_type_optional);
                url.set_service_type(_online_lsp_service_type_mass_storage);
                screen->m_image_downloader.set_url(&url);
                // TU2: the content request carries a "title" header
                c_static_string<1024> headers;
                headers.append_print("title: \"%s\"\r\n", online_url_get_title_string());
                screen->m_image_downloader.set_extra_headers(headers.get_string());
                screen->m_state = c_screenshots_file_share_previewer_screen_widget::_preview_state_downloading;
                return;
            }
        }
        else if (status == _http_download_status_pending)
            return;

    
        break;
    
    }
    case c_screenshots_file_share_previewer_screen_widget::_preview_state_none:
    {
        c_static_string<256> name;
        c_url_string url;
        name.print("/gameapi/FilesStageForDownload.ashx?title=%s&userId=%016I64x&shareId=%016I64x&slot=%d&serverId=%s"
            "&startPosition=%d&fromAutoQueue=%d&preview=%d", online_url_get_title_string(), // TU2: title
            screen->m_owner_xuid,screen->m_share_xuid, screen->m_slot_index, screen->m_server_identifier, 0, 0, 1);
        url.set(&c_url_string(name.get_string(), c_url_string::_cachable_type_no));
        url.set_request_type(_network_http_request_queue_type_optional);
        url.set_service_type(_online_lsp_service_type_mass_storage);
        screen->m_request_downloader.set_url(&url);
        screen->m_state = c_screenshots_file_share_previewer_screen_widget::_preview_state_staging;
    
        return;
    }
    default:
        return;
    }
        e_controller_index controller = screen->get_any_responding_controller();
        g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__online_files_failed_to_preview_screenshot, 0, 0, controller, false, true);
        screen->m_state = c_screenshots_file_share_previewer_screen_widget::_preview_state_done;
        screen->transition_out_with_transition_type(_transition_out_normal, _screen_transition_type_normal);
}


// @address 0xa56040 g_current_game_results
static __forceinline void simulation_view_game_results_get_incremental(s_game_results_incremental *incremental)
{
    const c_game_results *results = &g_current_game_results;
    static_assert(sizeof(results->players) == sizeof(incremental->players), "players size mismatch");
    static_assert(sizeof(results->statistics) == sizeof(incremental->statistics), "statistics size mismatch");
    static_assert(sizeof(results->teams) == sizeof(incremental->teams), "teams size mismatch");
    static_assert(sizeof(results->entries) == sizeof(incremental->machines), "machines size mismatch");
    incremental->started = results->started;
    incremental->start_time = results->start_time;
    incremental->finished = results->finished;
    incremental->finish_time = results->finish_time;
    incremental->finalized = results->finalized;
    memcpy(&incremental->players, &results->players, sizeof(incremental->players));
    memcpy(&incremental->statistics, &results->statistics, sizeof(incremental->statistics));
    memcpy(&incremental->teams, &results->teams, sizeof(incremental->teams));
    memcpy(&incremental->machines, &results->entries, sizeof(incremental->machines));
}
// @address 0x3f1768 ?send_game_results_update@c_game_results_replicator@@AAAXXZ
void c_game_results_replicator::send_game_results_update()
{
    s_simulation_view_game_results_message message;
    memset(&message, 0, sizeof(message));
    if (game_results_calculate_incremental_update(&m_game_results_incremental, &message.incremental_update))
    {
        if (!m_game_results_incremental.finalized)
        {
            message.establishment_identifier = m_view->m_view_establishment_identifier;
            message.update_number = m_update_number;
            m_view->send_message(_network_message_distributed_game_results, sizeof(message), &message, false);
            simulation_view_game_results_get_incremental(&m_game_results_incremental);
            m_update_number++;
        }
    }
    m_update_timestamp = network_time_get();
}


static __forceinline void simulation_view_initialize_scheduler(c_replication_scheduler *scheduler, long channel_index)
{
    scheduler->m_view_index = channel_index;
    scheduler->m_total_terminator_bits = 0;
    for (long client_index = 0; client_index < 3; ++client_index)
    {
        scheduler->m_clients[client_index] = 0;
        scheduler->m_client_terminator_bits[client_index] = 0;
    }
    scheduler->m_telemetry_provider = 0;
    scheduler->m_initialized = true;
}
static __forceinline void simulation_view_initialize_telemetry_provider(c_simulation_view_telemetry_provider *provider, c_simulation_view *view)
{
    provider->m_view = view;
}
static __forceinline void simulation_view_register_telemetry_provider(c_replication_scheduler *scheduler,
    c_simulation_view_telemetry_provider *telemetry_provider)
{
    scheduler->m_telemetry_provider = telemetry_provider;
}
static __forceinline void simulation_view_initialize_event_view(
    c_replication_event_manager_view *view, long view_index, c_replication_event_manager *event_manager)
{
    view->m_view_index = view_index;
    view->m_event_manager = event_manager;
    view->m_packet_list = 0;
    view->m_packet_list_length = 0;
    view->m_initialized = true;
    view->m_fatal_error = false;
    view->m_events_pending = 0;
    view->m_events_sent = 0;
    view->m_events_in_transit = 0;
}
static __forceinline void simulation_view_register_event_view(c_replication_event_manager *manager, long view_index,
    c_replication_event_manager_view *view)
{
    manager->m_view_mask |= 1 << view_index;
    manager->m_views[view_index] = view;
}
static __forceinline void simulation_view_initialize_entity_view(
    c_replication_entity_manager_view *view, long view_index, c_replication_entity_manager *entity_manager)
{
    view->m_view_index = view_index;
    view->m_entity_manager = entity_manager;
    view->m_packet_list = 0;
    view->packet_entity_count = 0;
    view->m_view_mask = 1 << view_index;
    for (long entity_index = 0; entity_index < 1024; ++entity_index)
    {
        s_replication_entity_view_data *entry = &view->m_entity_data[entity_index];
        entry->entity_index = -1;
        entry->state = _replication_entity_view_state_none;
        entry->update_mask = 0;
        entry->update_timestamp = 0;
        entry->flags = c_flags<e_replication_entity_view_data_entity_flags, short, 1>(0);
    }
    memset(view->m_valid_entity_mask, 0, sizeof(view->m_valid_entity_mask));
    view->m_statistics.creations_pending = 0;
    view->m_statistics.creations_sent = 0;
    view->m_statistics.deletions_pending = 0;
    view->m_statistics.deletions_sent = 0;
    view->m_statistics.updates_pending = 0;
    view->m_statistics.updates_sent = 0;
    view->m_replicating = false;
    view->m_fatal_error = false;
    view->m_initialized = true;
}
__forceinline void c_replication_entity_manager::register_view(long view_index, c_replication_entity_manager_view *view)
{
    m_views[view_index] = view;
    m_view_mask |= 1 << view_index;
    for (long absolute_index = 0; absolute_index < 1024; ++absolute_index)
    {
        s_replication_entity_data *entity = &m_entity_data[absolute_index];
        if ((entity->flags & FLAG(_replication_entity_allocated_flag)) && (entity->flags & FLAG(_replication_entity_local_flag)) &&
            !(entity->flags & FLAG(_replication_entity_marked_for_deletion_flag)))
        {
            long entity_index = (entity->seed << 28) | absolute_index;
            m_views[view_index]->create_entity(entity_index);
            unsigned long update_mask = m_client->c_simulation_entity_database::generate_current_entity_update_mask(entity_index);
            if (update_mask)
                m_views[view_index]->set_entity_dirty(entity_index, update_mask);
        }
    }
}
static __forceinline void simulation_view_initialize_results_replicator(c_game_results_replicator *replicator, c_simulation_view *view)
{
    replicator->m_view = view;
    replicator->m_receiving_updates = 0;
    replicator->m_sending_updates = 0;
    replicator->m_fatal_error = false;
}
static __forceinline bool simulation_view_world_is_authority(const c_simulation_world *world)
{
    bool result;
    long world_type = world->m_world_type;
    if (world_type == _simulation_world_type_synchronous_game_client || world_type == _simulation_world_type_synchronous_playback_client || world_type == _simulation_world_type_distributed_client)
        result = false;
    else
        result = true;
    return result;
}

// @address 0x3ef928 ?attach_observer_channel@c_simulation_view@@QAAXPAVc_network_observer@@JPBUs_transport_secure_address@@@Z
void c_simulation_view::attach_observer_channel(c_network_observer *observer, long observer_channel_index, const s_transport_secure_address *remote_address)
{
    observer->allocate_observer(_network_observer_owner_simulation, remote_address);
    m_observer = observer;
    m_observer_channel_index = observer_channel_index;
    c_network_channel *channel = observer->observer_channel_get_network_channel(_network_observer_owner_simulation, observer_channel_index);
    m_channel = channel;
    unsigned long identifier = channel->m_channel_identifier;
    m_view_death_reason = _simulation_view_reason_none;
    m_channel_connection_identifier = identifier;
    if (this->is_distributed())
    {
        c_replication_event_manager *event_manager = simulation_view_get_event_manager(m_world);
        c_replication_entity_manager *entity_manager = simulation_view_get_entity_manager(m_world);
        simulation_view_initialize_scheduler(&m_distributed_view->m_replication_scheduler, m_world_view_index);
        simulation_view_initialize_telemetry_provider(&m_distributed_view->m_telemetry_provider, this);
        simulation_view_register_telemetry_provider(&m_distributed_view->m_replication_scheduler, &m_distributed_view->m_telemetry_provider);
        simulation_view_initialize_event_view(&m_distributed_view->m_event_view, m_world_view_index, event_manager);
        m_distributed_view->m_replication_scheduler.register_client(_replication_scheduler_client_index_event_manager_view, &m_distributed_view->m_event_view);
        simulation_view_register_event_view(event_manager, m_world_view_index, &m_distributed_view->m_event_view);
        simulation_view_initialize_entity_view(&m_distributed_view->m_entity_view, m_world_view_index, entity_manager);
        m_distributed_view->m_replication_scheduler.register_client(_replication_scheduler_client_index_entity_manager_view, &m_distributed_view->m_entity_view);
        entity_manager->register_view(m_world_view_index, &m_distributed_view->m_entity_view);
        ((c_replication_control_view *)&m_distributed_view->m_control_view)->initialize(&m_distributed_view->m_telemetry_provider);
        m_distributed_view->m_replication_scheduler.register_client(_replication_scheduler_client_index_control_view, (c_replication_scheduler_client *)&m_distributed_view->m_control_view);
        simulation_view_initialize_results_replicator(&m_distributed_view->m_game_results_replicator, this);
    }
    long client_count = 0;
    unsigned long client_flags[4];
    c_network_channel_client *clients[4];
    if (this->is_distributed())
    {
        client_flags[client_count] = (FLAG(_network_channel_client_simulation_client_bit) | FLAG(_network_channel_client_wants_retired_events_bit) | FLAG(_network_channel_client_can_lose_connection_bit));
        clients[client_count] = &m_distributed_view->m_replication_scheduler;
        client_count++;
    }
    m_channel_interface.initialize(simulation_view_world_is_authority(m_world), this,
        simulation_notify_channel_closure, client_count, client_flags, clients);
    channel->m_simulation_interface = &m_channel_interface;
    m_simulation_active = false;
    set_view_establishment(m_view_establishment_mode, m_view_establishment_identifier);
}
