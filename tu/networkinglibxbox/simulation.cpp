// networkinglibxbox/simulation.obj: from the records 0x80618 0x90958 0x96d90 0x97fa8 0x98258 0x98308 0xa4098 0xa4320 0xa4a40 0xa5240 0xa5fd8 0xa6118 0xa6830 0x11aac8 0x198250 0x1ad340 0x1ad408 0x1ce428 0x281228 0x39f290 0x39f300 0x39f410 0x39f458 0x39f5b0 0x39f6c0 0x39f790 0x39f7a8 0x39faa0 0x39fb18 0x39fc68 0x39fce0 0x39fda0 0x39fdd8 0x39ff30 0x3a0038 0x3a0128 0x3a0350 0x3a03f8 0x3a0550 0x3a0680 0x3a07c8 0x3a0a50
// @flags /TP /O2
#include "multithreading/registered_thread_types.h"
#include "tag_files/files.h"
#include "simulation/simulation_watcher_types.h"
#include "saved_games/saved_film_work_types.h"
#include "cseries/crt_xdk.h"
#include "simulation/simulation_services.h"
#include "game/game_simulation_types.h"
#include "simulation/simulation_queue_global_event_types.h"
#include "memory/data_types.h"
#include <stdio.h>
#include "memory/static_arrays.h"
#include "game/game_time_types.h"
#include "game/player_types.h"
#include "shell/shell.h"
#include "objects/object_iterator.h"
#include "units/unit_control.h"
#include "game/game_globals_storage.h"
#include <stdarg.h>
#include <stdlib.h>
#include "game/game.h"
#include "game/game_engine.h"
#include "game/players.h"
#include "objects/objects.h"
#include "simulation/simulation.h"
#include "units/units.h"
#include "cache/cache_file_tag_resource_runtime.h"
#include "game/game_results.h"
#include "main/main_game.h"
#include "networking/logic/network_bandwidth.h"
#include "networking/logic/network_life_cycle.h"
#include "simulation/game_interface/simulation_game_interface.h"
#include "simulation/simulation_gamestate_entities.h"
#include "simulation/simulation_players.h"
#include "simulation/simulation_actors.h"
#include "simulation/simulation_queue_global_events.h"
#include "saved_games/game_state_procs.h"
#include "saved_games/saved_film_snippet.h"
#include "saved_games/saved_film_runtime.h"
#include "simulation/simulation_encoding.h"
#include "simulation/simulation_queue_types.h"
#include "networking/online/voice_observer_types.h"
#include "networking/delivery/network_channel.h"
#include "memory/tls_data_arrays.h"
#include "memory/tls_globals.h"
#include "game/players_globals.h"
#include "memory/data.h"
#include "memory/crc.h"
#include "networking/network_memory.h"
#include "simulation/game_interface/simulation_game_entities.h"
#include "interface/c_controller.h"
#include "simulation/simulation_world.h"
#include "memory/bitstream.h"
#include "simulation/watcher_machine_collection_types.h"
#include "simulation/simulation_machine_update_entry_types.h"
#include "simulation/simulation_view_reason_types.h"
#include "saved_games/saved_film_update_types.h"
#include "simulation/simulation_player_netdebug_data_types.h"
#include "networking/online/voice_xenon.h"
#include "networking/network_memory_types.h"
#include "networking/transport/transport_security.h"
#include "networking/transport/transport_platform_types.h"
#include "networking/session/network_session_parameter_observer.h"
#include "simulation/simulation_globals.h"
#include "simulation/simulation_world_types.h"
#include "networking/replication/replication_motion.h"
#include "simulation/simulation_machine_update_types.h"
#include "simulation/simulation_queue.h"
#include "saved_games/saved_film_globals.h"
#include "saved_games/saved_film_recording_state.h"
#include "saved_games/saved_film_tick.h"
#include "simulation/simulation_update_types.h"
#include "simulation/simulation_update_metadata_types.h"
#include "simulation/simulation_distributed_view.h"
#include "simulation/simulation_view.h"
#include "networking/replication/replication_encoding.h"
#include "simulation/simulation_players_types.h"
#include "networking/simulation/simulation_type_collection.h"
#include "networking/network_memory_base_types.h"
#include <string.h>
#include "networking/session/network_session.h"
#include "networking/session/network_session_parameters.h"
#include "networking/logic/life_cycle/life_cycle_globals_types.h"
#include "game/game_engine_scoring_globals.h"
#include "objects/object_datum.h"
#include "networking/logic/life_cycle/life_cycle_handler_in_match_internals.h"
#include "networking/network_time_types.h"
#include "saved_games/saved_film_recording_types.h"
#include "networking/network_configuration_types.h"
#include "networking/network_configuration.h"
#include "multithreading/compiler_barrier.h"
#include "memory/game_state_globals.h"
#include "cseries/async_helpers_internal.h"
#include "multithreading/threads.h"
#include "game/players_globals_types.h"
#include "networking/network_time_access.h"
#include "cseries/cseries.h"
#include "game/game_simulation_predicates.h"
#include "game/game_state_procs_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "networking/simulation_campaign_state.h"
#include "networking/simulation_netstats.h"
#include "main/port_diagnostics.h"
#include "main/port_world_diagnostics.h"
extern "C" void port_write_error(const char *text);
#endif
class c_async_double_buffer;
class c_simulation_watcher;
class c_simulation_type_collection;
class c_simulation_world;
class c_simulation_distributed_world;
class c_game_results;
struct c_simulation_distributed_view;
struct s_world_update_queue;

// @address 0x1201f80 g_simulation_gamestate_entity_data
// @address 0x1a81c0 ??_H@YAXPAXIHP6APAX0@Z@Z
// @address 0x90618 ?game_in_progress@@YA_NXZ
// @address 0x1bd3e8 ?print@?$c_static_string@$0BAE@@@QAAPBDPBDZZ
// @address 0x3b5610 ?simulation_prepare_to_load_saved_game@@YAXJ@Z

// @address 0x8295e0 g_simulation_globals

__declspec(thread) s_data_array *g_simulation_gamestate_entity_data;

bool game_in_progress(void)
{
  bool result = false;
  game_globals_storage *game_globals = tls_game_globals();
  if (game_globals && game_globals->game_in_progress && !game_globals->initializing &&
      game_globals->map_active)
    result = true;
  return result;
}

// @address 0xa0848 ?simulation_aborted@@YA_NXZ
bool simulation_aborted()
{
    return g_simulation_globals.initialized && g_simulation_globals.simulation_aborted;
}

// @address 0xa8008 simulation_starting_up
extern "C" bool simulation_starting_up(void)
{
  bool result = false;
  if (g_simulation_globals.initialized && !g_simulation_globals.simulation_aborted && g_simulation_globals.world->m_world_type != _simulation_world_type_none)
    result = g_simulation_globals.world->m_world_state != _simulation_world_state_active;
  return result;
}

// @address 0xa80b8 ?simulation_in_progress@@YA_NXZ
static __forceinline bool game_step_a(void)
{
  return game_in_progress() && tls_game_globals()->active_structure_bsp_mask != 0;
}
static __forceinline bool game_step_b(void)
{
  return game_step_a() && !g_simulation_globals.simulation_aborted;
}
static __forceinline bool game_step_c(void)
{
  return game_step_b() && !g_simulation_globals.simulation_deferred;
}
bool simulation_in_progress(void)
{
  bool result = false;
  if (g_simulation_globals.initialized)
    result = game_step_c() && g_simulation_globals.world->m_world_type != _simulation_world_type_none && g_simulation_globals.world->m_world_state == _simulation_world_state_active;
  return result;
}


// @address 0x970410 saved_film_manager_globals
// @address 0x97040c g_universal_saved_film_tick


#if !defined(_XBOX) || defined(__clang__)
extern "C" bool port_is_virtual_bot_player_id(const void *player_identifier);
extern "C" bool port_is_virtual_bot_machine_id(const void *machine_identifier);
extern "C" bool port_bot_ai_generate_action(long player_absolute_index, void *out_player_action);
extern "C" bool port_bot_sim_enabled(void);
extern "C" void port_bot_record_tick(const void *actions, unsigned long valid_mask, bool authority);
#endif

// @address 0xb5020 simulation_world_build_player_actions
extern "C" void simulation_world_build_player_actions(c_simulation_world *world, simulation_update *update)
{
    update->valid_player_mask = 0;
    update->action_test_flags = 0;
    update->valid_actor_mask = 0;
    update->valid_player_prediction_mask = 0;
    for (long player_index = 0; player_index < 16; player_index++)
    {
        if (world->m_players[player_index].exists())
        {
            unsigned long action_flags = 0;
#if !defined(_XBOX) || defined(__clang__)
            // In a bot simulation run (HALO3_BOT_SIM, port/tools/botsim) the bot AI plays for the host too, so a
            // match runs with nobody at the controls.
            bool bot_driven = world->is_authority() &&
                port_is_virtual_bot_player_id(&world->m_players[player_index].m_player_identifier);
            bool sim_driven = !bot_driven && world->is_authority() && port_bot_sim_enabled();
            if (bot_driven || sim_driven)
            {
                if (port_bot_ai_generate_action(player_index, &update->player_actions[player_index]))
                    update->valid_player_mask |= 1 << player_index;
                else if (sim_driven && world->m_players[player_index].generate_action(&update->player_actions[player_index], &action_flags))
                {
                    update->valid_player_mask |= 1 << player_index;
                    update->action_test_flags |= action_flags;
                }
            }
            else
#endif
            if (world->m_players[player_index].generate_action(&update->player_actions[player_index], &action_flags))
            {
                update->valid_player_mask |= 1 << player_index;
                update->action_test_flags |= action_flags;
            }
        }
    }
#if !defined(_XBOX) || defined(__clang__)
    // The trainer's play recorder (port/sdk/online/mp_bots.cpp) reads the inputs of this tick.
    port_bot_record_tick(update->player_actions, update->valid_player_mask, world->is_authority());
#endif
    for (long player_index = 0; player_index < 16; player_index++)
    {
        c_simulation_player *player = &world->m_players[player_index];
        if (player->exists() && player->is_predictive())
        {
            s_player_prediction *prediction = &update->player_prediction[player_index];
            if (player->generate_prediction(prediction))
            {
                prediction->predicted_gamestate_index = simulation_entity_get_gamestate_index(prediction->predicted_entity_index);
                update->valid_player_prediction_mask |= 1 << player_index;
            }
        }
    }
    for (long actor_index = 0; actor_index < 16; actor_index++)
    {
        if (world->m_actors[actor_index].exists() &&
            world->m_actors[actor_index].generate_control(&update->actor_unit_indices[actor_index], &update->actor_control[actor_index]))
            update->valid_actor_mask |= 1 << actor_index;
    }
}
// @address 0x12a990 ?simulation_destroy_update@@YAXPAUsimulation_update@@@Z
void simulation_destroy_update(simulation_update *update)
{
  c_simulation_queue *queue = &update->bookkeeping_simulation_queue;
  if (queue->initialized) {
    queue->clear();
    queue->initialized = false;
  }
  queue = &update->game_simulation_queue;
  if (queue->initialized) {
    queue->clear();
    queue->initialized = false;
  }
}

/* Appends a string to a 260-character static string. */


// @address 0x1bd320 static_string_append_bounded
extern "C" char *static_string_append_bounded(char *string, const char *source)
{
  unsigned long length = csstrnlen(string, 260);
  strncpy(string + length, source, 260 - length);
  string[259] = '\0';
  return string;
}

template<long k_maximum_count>
const char *c_static_string<k_maximum_count>::print(const char *format, ...)
{
  va_list args;
  va_start(args, format);
  _vsnprintf(m_string, k_maximum_count - 1, format, args);
  va_end(args);
  m_string[k_maximum_count - 1] = 0;
  return m_string;
}
template const char *c_static_string<260>::print(const char *format, ...);
extern template const char *c_static_string<128>::print(const char *format, ...);


// @address 0x1de258 bitstream_initialize
extern "C" c_bitstream *bitstream_initialize(c_bitstream *bitstream, const unsigned char *data, long data_size)
{
    bitstream->m_data = (unsigned char *)data;
    bitstream->m_data_size_alignment = 1;
    bitstream->m_data_max = (unsigned char *)data + data_size;
    bitstream->m_data_size_bytes = data_size;
    bitstream->reset(0);
    return bitstream;
}

namespace {
static __forceinline void simulation_gamestate_entities_dispose()
{
    if (g_simulation_gamestate_entity_data)
        g_simulation_gamestate_entity_data = 0;
}
}
static __forceinline bool simulation_world_type_is_client(long type)
{
    return type != _simulation_world_type_synchronous_game_client && type != _simulation_world_type_synchronous_playback_client && type != _simulation_world_type_distributed_client;
}
static __forceinline bool simulation_world_type_is_networked(long type)
{
    return type == _simulation_world_type_local_playback || type == _simulation_world_type_synchronous_playback_authority || type == _simulation_world_type_synchronous_playback_client;
}
// @address 0x3b5110 ?is_out_of_sync@c_simulation_world@@QBA_NXZ


// @address 0x3b5180 ?simulation_initialize@@YAXXZ
void simulation_initialize(void)
{
  s_data_array *data_new_result;
  c_simulation_type_collection *type_collection;
  long stored_event_count;
  long stored_entity_count;
  struct { long entity_count; long event_count; } out;
  data_new_result = (s_data_array *)data_new("sim. gamestate entities", 2048, 16, 0, (c_allocation_base *)&g_simulation_gamestate_entity_data_allocator);
  g_simulation_gamestate_entity_data = data_new_result;
  g_simulation_globals.world = &network_base_memory_globals.simulation_world;
  g_simulation_globals.watcher = &network_base_memory_globals.simulation_watcher;
  g_simulation_globals.type_collection = &network_base_memory_globals.simulation_type_collection;
  g_simulation_globals.type_collection->clear_types();
  simulation_game_register_types((c_simulation_type_collection *)g_simulation_globals.type_collection, &out.entity_count, &out.event_count);
  type_collection = g_simulation_globals.type_collection;
  stored_entity_count = out.entity_count;
  stored_event_count = out.event_count;
  type_collection->finish_types(stored_entity_count, stored_event_count);
  g_simulation_globals.simulation_reset_in_progress = false;
  g_simulation_globals.recording_film = false;
  g_simulation_globals.initialized = true;
}

// @address 0x3b5290 ?simulation_dispose@@YAXXZ
void simulation_dispose()
{
    simulation_gamestate_entities_dispose();
    if (g_simulation_globals.initialized) {
        g_simulation_globals.world = 0;
        g_simulation_globals.watcher = 0;
        g_simulation_globals.type_collection = 0;
        g_simulation_globals.initialized = false;
    }
}

namespace {
static __forceinline bool simulation_world_exists(const c_simulation_world *world)
{
    return world->m_world_type != _simulation_world_type_none;
}
static __forceinline void simulation_world_iterator_begin(s_simulation_world_view_iterator *iterator, unsigned int view_type_mask)
{
    iterator->view_type_mask = view_type_mask;
    iterator->next_world_view_index = 0;
}
static __forceinline c_simulation_view *simulation_world_get_view_by_channel(c_simulation_world *world, c_network_channel *channel)
{
    c_simulation_view *view = 0;
    s_simulation_world_view_iterator iterator;
    simulation_world_iterator_begin(&iterator, -1);
    c_simulation_view *test_view;
    while (world->iterator_next(&iterator, &test_view)) {
        if (test_view->get_channel() == channel) {
            view = test_view;
            break;
        }
    }
    return view;
}
}

static __forceinline bool simulation_dispose_main_game_reset_in_progress()
{
    return main_game_globals.map_reset_in_progress;
}
// @address 0x3b5430 ?simulation_dispose_from_old_map@@YAXXZ
void simulation_dispose_from_old_map()
{
#if !defined(_XBOX) || defined(__clang__)
    simulation_netstats_game_over();
    if (!simulation_dispose_main_game_reset_in_progress())
        simulation_campaign_state_dispose_from_old_map();
#endif
    c_voice_observer *voice = &g_voice_observer;
    for (long i = 0; i < 16; ++i)
        voice->m_player_push_to_talk_sound_index[i] = -1;
    if (!simulation_dispose_main_game_reset_in_progress()) {
        c_simulation_watcher *watcher = g_simulation_globals.watcher;
        c_network_observer *observer = watcher->m_observer;
        if (observer) {
            observer->m_owners[3].owner = 0;
            observer->m_owners[3].managed_session_index = -1;
            watcher->m_observer = 0;
        }
        watcher->m_session = 0;
        watcher->m_world = 0;
        watcher->m_game_revert_occurred = false;
        ((c_simulation_world *)g_simulation_globals.world)->destroy_world();
        if (game_engine_running()) {
            if (g_game_results_globals.recording != 0)
                g_game_results_globals.recording = 0;
            char *results = ((char *)&g_current_game_results);
            if (results[1] == 0) {
                results[2] = 1;
                results[1] = 1;
                game_results_award_achievements_from_finalized_results(results);
            }
        }
        if (!simulation_dispose_main_game_reset_in_progress())
            g_simulation_gamestate_entity_data->valid = false;
        if (g_simulation_globals.recording_film != 0) {
            saved_film_manager_close();
            g_simulation_globals.recording_film = 0;
        }
        g_simulation_globals.simulation_reset_in_progress = false;
    }
}
namespace {
static __forceinline bool simulation_world_player_exists(const c_simulation_world *world, long player_index)
{
    long index = (unsigned short)player_index;
    bool result = false;
    if (index >= 0 && index < 16u) {
        if (world->m_players[index].exists())
            result = true;
    }
    return result;
}
static __forceinline void simulation_delete_player(c_simulation_world *world, long player_index)
{
    unsigned long index = (unsigned short)player_index;
    c_simulation_player *player = &world->m_players[index];
    player->m_player_index = -1;
    player->m_player_datum_index = -1;
    player->m_player_type = -1;
    player->m_world = 0;
    s_simulation_world_view_iterator iterator;
    simulation_world_iterator_begin(&iterator, FLAG(_simulation_view_type_synchronous_to_remote_client) | FLAG(_simulation_view_type_distributed_to_remote_client));
    c_simulation_view *view;
    while (((const c_simulation_world *)world)->iterator_next(&iterator, &view)) {
        if (view->established())
            view->force_unacknowledge_player(index);
    }
}
}
namespace {
static __forceinline long simulation_game_simulation_type_get(void)
{
    return (signed char)tls_game_globals()->options.game_simulation;
}
}

// @address 0x3b5540 ?simulation_reset@@YAXXZ
void simulation_reset(void)
{
    if (g_simulation_globals.simulation_in_initial_state) {
        g_simulation_globals.simulation_in_initial_state = false;
        return;
    }
    c_simulation_world *world = (c_simulation_world *)g_simulation_globals.world;
    g_simulation_globals.simulation_reset_in_progress = true;
    world->reset_world();
    long world_type = ((c_simulation_world *)g_simulation_globals.world)->m_world_type;
    bool proceed = true;
    if (world_type == _simulation_world_type_local_playback || (unsigned long)(world_type - 4) <= 2)
        proceed = false;
    if (proceed) {
        s_simulation_queue_gamestate_clear_data clear_data;
        simulation_queue_game_global_event_insert(_simulation_queue_game_global_event_type_reset_map);
        simulation_gamestate_entities_build_clear_flags(&clear_data);
        simulation_queue_gamestates_delete_insert(&clear_data);
        simulation_queue_game_global_event_insert(_simulation_queue_game_global_event_type_simulation_reset_complete);
        return;
    }
    g_simulation_globals.simulation_reset_in_progress = false;
}

void simulation_prepare_to_load_saved_game(long)
{
    g_simulation_globals.gamestate_load_in_progress = true;
}

// @address 0x3b5920 ?simulation_player_joined_game@@YAXJ@Z
void simulation_player_joined_game(long player_index)
{
    if (g_simulation_globals.initialized && !g_simulation_globals.gamestate_load_in_progress) {
        c_simulation_world *world = (c_simulation_world *)g_simulation_globals.world;
        if (!world->is_playback())
            ((c_simulation_world *)world)->create_player(player_index, (e_game_simulation_type)simulation_game_simulation_type_get());
    }
}
// @address 0x3b5998 simulation_player_left_game
extern "C" void simulation_player_left_game(long player_index)
{
    if (g_simulation_globals.initialized && !g_simulation_globals.gamestate_load_in_progress) {
        c_simulation_world *world = (c_simulation_world *)g_simulation_globals.world;
        if (!world->is_playback()) {
            if (simulation_world_player_exists(world, player_index))
                simulation_delete_player(world, player_index);
        }
    }
}

// @address 0x3b5ae8 ?simulation_stop@@YAXXZ
void simulation_stop(void)
{
    if (g_simulation_globals.initialized) {
        c_simulation_world *world = (c_simulation_world *)g_simulation_globals.world;
        if (world->m_attached_to_map && !g_simulation_globals.simulation_reset_in_progress && !main_game_globals.map_reset_in_progress) {
            world->remove_all_views();
            world->m_attached_to_map = false;
        }
    }
}

// @address 0x3b5b60 ?simulation_get_remote_view_by_channel@@YAPAVc_simulation_view@@PAVc_network_channel@@@Z
c_simulation_view *simulation_get_remote_view_by_channel(c_network_channel *channel)
{
    c_simulation_view *view = 0;
    if (g_simulation_globals.initialized && simulation_world_exists(g_simulation_globals.world))
        view = simulation_world_get_view_by_channel((c_simulation_world *)g_simulation_globals.world, channel);
    return view;
}

#if !defined(_XBOX) || defined(__clang__)
bool simulation_campaign_starting_on_channel(c_network_channel *channel)
{
    const game_globals_storage *game = tls_game_globals();
    if (!game || game->options.game_mode != _game_mode_campaign || simulation_aborted())
        return false;

    const c_simulation_view *view = simulation_get_remote_view_by_channel(channel);
    if (!view || view->is_dead())
        return false;

    const c_simulation_world *world = view->get_world();
    const e_simulation_world_type type = world->get_world_type();
    if (type != _simulation_world_type_synchronous_game_authority && type != _simulation_world_type_synchronous_game_client)
        return false;

    // Initial updates can arrive before the other peer finishes loading the first scene.
    return world->is_joining() ||
        (world->is_active() && world->get_next_update_number() <= game->options.game_tick_rate);
}
#endif

// The distributed-view storage network_memory owns (the vtable members its constructors set).


// @address 0xb4820 ?simulation_build_player_updates@@YAXXZ
void simulation_build_player_updates(void)
{
    long update_count = 0;
    simulation_player_update updates[64];
    ((c_simulation_watcher *)g_simulation_globals.watcher)->generate_player_updates(
        (long *)(&update_count), 64, updates);
    long remaining = update_count;
    if (remaining > 0) {
        simulation_player_update *update = updates;
        do {
            ::simulation_queue_player_update_insert(update);
            update++;
            remaining--;
        } while ((unsigned long)remaining != 0);
    }
}
namespace {
static __forceinline void simulation_gamestate_entities_initialize_for_new_map()
{
    s_data_array *entities = (s_data_array *)g_simulation_gamestate_entity_data;
    entities->valid = true;
    data_delete_all(entities);
    data_delete_all((s_data_array *)g_simulation_gamestate_entity_data);
}
}

// @address 0x3b52d8 ?simulation_initialize_for_new_map@@YAXXZ
void simulation_initialize_for_new_map(void)
{
#if !defined(_XBOX) || defined(__clang__)
    simulation_campaign_state_initialize_for_new_map(simulation_dispose_main_game_reset_in_progress());
#endif
    if (!simulation_dispose_main_game_reset_in_progress()) {
        c_simulation_distributed_world *distributed_world = 0;
        simulation_gamestate_entities_initialize_for_new_map();
        g_simulation_globals.simulation_fatal_error = false;
        g_simulation_globals.simulation_aborted = false;
        g_simulation_globals.simulation_deferred = false;
        g_simulation_globals.performed_main_save_and_exit_campaign_immediately_this_map = false;
        simulation_film_start_recording();
        if (game_simulation::game_is_distributed() && !game_is_playback())
            distributed_world = (c_simulation_distributed_world *)network_shared_memory_globals.simulation_distributed_world;
        c_simulation_world *world = (c_simulation_world *)g_simulation_globals.world;
        c_simulation_watcher *watcher = (c_simulation_watcher *)g_simulation_globals.watcher;
        world->initialize_world((e_game_simulation_type)simulation_game_simulation_type_get(), tls_game_globals()->options.game_playback, true,
            (c_simulation_type_collection *)g_simulation_globals.type_collection, watcher, distributed_world);
        ((c_simulation_watcher *)g_simulation_globals.watcher)->initialize_watcher((c_simulation_world *)g_simulation_globals.world);
        ((c_simulation_watcher *)g_simulation_globals.watcher)->setup_connection();
        game_results_initialize_for_new_map();
        g_simulation_globals.simulation_in_initial_state = true;
    }
}
namespace {
static __forceinline bool simulation_remove_view_exists(const c_simulation_view *view)
{
    return view->m_view_type != _simulation_view_type_none;
}
static __forceinline c_simulation_world *simulation_remove_view_get_world(const c_simulation_view *view)
{
    return view->m_world;
}
static __forceinline void simulation_remove_view_terminate_catchup(c_simulation_view *view)
{
    if (view->m_synchronous_catchup_buffer_offset != -1) {
        view->m_synchronous_catchup_buffer_offset = -1;
        view->m_synchronous_catchup_stage = _synchronous_catchup_not_in_progress;
        view->m_synchronous_catchup_start_update = -1;
        view->m_synchronous_catchup_time_of_last_activity = -1;
    }
}
static __forceinline void simulation_remove_view_detach_from_world(c_simulation_view *view)
{
    if (view->m_view_type == _simulation_view_type_synchronous_to_remote_client || view->m_view_type == _simulation_view_type_synchronous_to_remote_authority)
        simulation_remove_view_terminate_catchup(view);
    c_simulation_world *world = view->m_world;
    world->m_views[view->m_world_view_index] = 0;
    world->m_view_count--;
    view->m_world_view_index = -1;
    view->m_world = 0;
}
static __forceinline void simulation_remove_view_destroy_view(c_simulation_view *view)
{
    view->m_view_type = _simulation_view_type_none;
}
static __forceinline void simulation_remove_view_memory_delete(c_simulation_view *view)
{
    c_simulation_distributed_view *distributed_view = (c_simulation_distributed_view *)view->m_distributed_view;
    long datum_index = view->m_view_datum_index;
    ::datum_delete(network_shared_memory_globals.simulation_view_data_array, datum_index);
    if (distributed_view != 0) {
        s_data_array *distributed_views = network_shared_memory_globals.simulation_distributed_view_data_array;
        distributed_view->~c_simulation_distributed_view();
        ::datum_delete(distributed_views, datum_index);
    }
}
}

// @address 0x3b5c20 ?simulation_notify_channel_closure@@YAXPAX@Z
void simulation_notify_channel_closure(void *simulation_context)
{
    c_simulation_view *view = (c_simulation_view *)simulation_context;
    view->notify_closed();
}

// @address 0x3b5db0 ?simulation_remove_view_from_world@@YAXPAVc_simulation_view@@@Z
void simulation_remove_view_from_world(c_simulation_view *view)
{
    if (view != 0) {
        if (simulation_remove_view_exists(view)) {
            if (view->get_observer_channel() != -1)
                view->detach_observer_channel();
            if (simulation_remove_view_get_world(view) != 0)
                simulation_remove_view_detach_from_world(view);
            simulation_remove_view_destroy_view(view);
        }
        simulation_remove_view_memory_delete(view);
    }
}

// @address 0x3b5c58 simulation_add_view_to_world
void simulation_add_view_to_world(int view_type, const unsigned char *remote_machine_identifier, long remote_machine_index, const char *remote_machine_name)
{
    struct { c_simulation_distributed_view *distributed; c_simulation_view *view; } allocation;
    int view_datum_index;
    view_datum_index = network_memory_allocate_simulation_view(&allocation.view, &allocation.distributed);
    if (view_datum_index != -1) {
        c_simulation_view *view = allocation.view;
        view->m_view_type = view_type;
        view->m_view_datum_index = view_datum_index;
        view->m_distributed_view = allocation.distributed;
        memcpy(&view->m_remote_machine_identifier, remote_machine_identifier, sizeof(view->m_remote_machine_identifier));
        view->m_remote_machine_index = remote_machine_index;
        view->m_world = 0;
        view->m_world_view_index = -1;
        view->m_observer = 0;
        view->m_observer_channel_index = -1;
        view->m_view_death_reason = _simulation_view_reason_none;
        view->m_view_establishment_mode = _simulation_view_establishment_mode_none;
        view->m_view_establishment_identifier = -1;
        view->m_remote_establishment_mode = _simulation_view_establishment_mode_none;
        view->m_remote_establishment_identifier = -1;
        view->m_synchronous_catchup_attempt_count = 0;
        view->m_synchronous_catchup_buffer_offset = -1;
        view->m_synchronous_catchup_start_update = -1;
        view->m_synchronous_catchup_time_of_last_activity = -1;
        view->m_synchronous_catchup_finish_time = -1;
        view->m_synchronous_catchup_stage = _synchronous_catchup_not_in_progress;
        view->m_channel = 0;
        view->m_channel_connection_identifier = -1;
        view->m_simulation_active = 0;
        if ((unsigned int)(1 << view_type & (FLAG(_simulation_view_type_synchronous_to_remote_client) | FLAG(_simulation_view_type_distributed_to_remote_client))) != 0) {
            view->m_simulation_player_acknowledged_mask = 0;
        }
        if (view_type == _simulation_view_type_synchronous_to_remote_client) {
            view->m_synchronous_received_action_number = -1;
            view->m_synchronous_acknowledged_update_number = -1;
        } else if (view_type == _simulation_view_type_synchronous_to_remote_authority) {
            view->m_synchronous_next_action_number = 0;
        }
        c_simulation_world *world = g_simulation_globals.world;
        c_simulation_view **view_slot = world->m_views;
        long view_index = 0;
        do {
            if (*view_slot == 0) {
                world->m_views[view_index] = view;
                ++world->m_view_count;
                break;
            }
            ++view_index;
            ++view_slot;
        } while (view_index < 15);
        view->m_world_view_index = view_index;
        view->m_world = world;
    }
}

// @address 0x3b5eb8 simulation_get_machine_active_in_game
extern "C" bool simulation_get_machine_active_in_game(const s_machine_identifier *machine_identifier)
{
    bool active = false;
    if (g_simulation_globals.initialized) {
        const c_simulation_world *world = (const c_simulation_world *)g_simulation_globals.world;
        if (world->exists()) {
            s_machine_identifier local_machine;
            world->get_machine_identifier(&local_machine);
            if (memcmp(machine_identifier, &local_machine, sizeof(local_machine)) == 0
#if !defined(_XBOX) || defined(__clang__)
                || (world->is_authority() && port_is_virtual_bot_machine_id(machine_identifier))
#endif
                )
                active = true;
            else {
                c_simulation_view *client = ((c_simulation_world *)g_simulation_globals.world)->get_client_view_by_machine_identifier(machine_identifier);
                if (client) active = client->active();
            }
        }
    } else active = true;
    return active;
}
// @address 0xa7d58 simulation_world_get_acknowledged_player_mask
extern "C" unsigned long simulation_world_get_acknowledged_player_mask(const c_simulation_world *w)
{
    unsigned long mask = 0;
    const c_simulation_world *world = (const c_simulation_world *)w;
    for (long i = 0; i < 16; i++) { if (world->m_players[i].exists()) mask |= 1 << i; }
    s_simulation_world_view_iterator it;
    simulation_world_iterator_begin(&it, FLAG(_simulation_view_type_synchronous_to_remote_client) | FLAG(_simulation_view_type_distributed_to_remote_client));
    c_simulation_view *v;
    while (w->iterator_next(&it, &v)) {
        if (v->client_in_game()) mask &= v->get_acknowledged_player_mask();
        
    }
    return mask;
}


namespace {
static __forceinline void simulation_game_engine_detach_from_simulation()
{
  s_game_engine_globals *engine_globals = game_engine_globals;
  engine_globals->game_engine_gamestate_index = -1;
  engine_globals->statborg_gamestate_index = -1;
  for (long i = 0; i < 16; ++i)
    engine_globals->player_gamestate_indices[i] = -1;
}
static __forceinline void simulation_objects_detach_from_simulation()
{
  c_object_iterator<object_datum> iterator;
  iterator.begin(0, 0);
  while (iterator.next()) {
    object_datum *object = iterator.get_datum();
    if (object->gamestate_index != -1)
      object_detach_gamestate_entity(iterator.get_index(), object->gamestate_index);
  }
}
static __forceinline void simulation_clear_errors()
{
  g_simulation_globals.simulation_aborted = false;
  g_simulation_globals.simulation_fatal_error = false;
}
}

// @address 0x3b5628 ?simulation_initialize_for_saved_game@@YAXJ@Z
void simulation_initialize_for_saved_game(long game_state_proc_flags)
{
  if (game_state_proc_flags & FLAG(_flush_networking_bit)) {
    if (network_life_cycle_globals_get()->manager.get_current_state() == _life_cycle_state_in_game)
      network_life_cycle_globals_get()->life_cycle_state_handler_in_game.get_flags().bits |= FLAG(_life_cycle_state_handler_in_game_core_load_pending);
    network_life_cycle_end();
    if (simulation_game_simulation_type_get() == _game_simulation_local && ((c_simulation_world *)g_simulation_globals.world)->is_local()) {
      ((c_simulation_world *)g_simulation_globals.world)->disconnect();
      simulation_clear_errors();
    } else {
      simulation_dispose_from_old_map();
      if (game_simulation::game_is_distributed() && !game_is_playback()) {
        simulation_game_engine_detach_from_simulation();
        simulation_objects_detach_from_simulation();
      }
      game_simulation_set(_game_simulation_local);
      simulation_initialize_for_new_map();
    }
  }
  switch (((c_simulation_world *)g_simulation_globals.world)->m_world_type) {
  case _simulation_world_type_synchronous_game_authority:
    game_simulation_set(_game_simulation_synchronous_server);
    break;
  case _simulation_world_type_synchronous_game_client:
    game_simulation_set(_game_simulation_synchronous_client);
    break;
  case _simulation_world_type_distributed_authority:
    game_simulation_set(_game_simulation_distributed_server);
    break;
  case _simulation_world_type_distributed_client:
    game_simulation_set(_game_simulation_distributed_client);
    break;
  case _simulation_world_type_local:
    game_simulation_set(_game_simulation_local);
    break;
  case _simulation_world_type_none:
    game_simulation_set(_game_simulation_none);
    break;
  case _simulation_world_type_local_playback:
  case _simulation_world_type_synchronous_playback_authority:
  case _simulation_world_type_synchronous_playback_client:
    break;
  default:
    // match: 0x3b5628: unreachable hint omits dead branch check
    __assume(0);
  }
  switch (((c_simulation_world *)g_simulation_globals.world)->m_world_type) {
  case _simulation_world_type_none:
  case _simulation_world_type_local:
  case _simulation_world_type_synchronous_game_authority:
  case _simulation_world_type_synchronous_game_client:
  case _simulation_world_type_distributed_authority:
  case _simulation_world_type_distributed_client:
    tls_game_globals()->options.game_playback = _game_playback_none;
    break;
  case _simulation_world_type_local_playback:
    tls_game_globals()->options.game_playback = _game_playback_film;
    break;
  case _simulation_world_type_synchronous_playback_authority:
    tls_game_globals()->options.game_playback = _game_playback_network_server;
    break;
  case _simulation_world_type_synchronous_playback_client:
    tls_game_globals()->options.game_playback = _game_playback_network_client;
    break;
  default:
    // match: 0x3b5628: unreachable hint omits dead branch check
    __assume(0);
  }
#if !defined(_XBOX) || defined(__clang__)
  simulation_campaign_state_host_reload_loaded();
#endif
  ((c_simulation_world *)g_simulation_globals.world)->delete_all_players();
  ((c_simulation_watcher *)g_simulation_globals.watcher)->handle_new_gamestate(game_state_proc_flags);
  ((c_simulation_world *)g_simulation_globals.world)->recreate_players((e_game_simulation_type)simulation_game_simulation_type_get());
  if (game_is_playback())
    players_rebuild_user_mapping(1);
  g_simulation_globals.gamestate_load_in_progress = false;
}


// @address 0x3b5fa8 simulation_film_retrieve_updates
extern "C" unsigned char simulation_film_retrieve_updates(long maximum_updates_to_read, long *updates_read_out)
{
  bool success = true;
  long update_count = 0;
  long update_limit = (long)((float)game_time_globals->tick_rate * game_time_globals->speed * 0.25f + 0.5f);
  {
    long queued_updates;
    simulation_world_time_get_available((c_simulation_world *)g_simulation_globals.world, 0, &queued_updates);
    if (queued_updates == 0 && update_limit < 1)
      update_limit = 1;
  }
  if (update_limit > maximum_updates_to_read)
    update_limit = maximum_updates_to_read;
  do {
    long queued_updates;
    simulation_world_time_get_available((c_simulation_world *)g_simulation_globals.world, 0, &queued_updates);
    if (queued_updates >= update_limit)
      break;
    long size = saved_film_manager_globals.saved_film.get_async_double_buffer()->get_position();
    s_saved_film_update film_update;
    if (saved_film_manager_read_update(&film_update.update_type) && film_update.update_type == _saved_film_update_type_simulation_update) {
      simulation_update update;
      s_simulation_update_metadata metadata;
      memset(&update, 0, sizeof(update));
      memset(&metadata, 0, sizeof(metadata));
      metadata.saved_film_position = size;
      metadata.flags |= FLAG(_simulation_update_from_saved_film_bit);
      metadata.saved_film_tick = saved_film_manager_globals.saved_film.get_current_tick();
      c_saved_film *film = &saved_film_manager_globals.saved_film;
      if (film->read_simulation_update(&film_update, &update)) {
        c_simulation_world *world = (c_simulation_world *)g_simulation_globals.world;
        bool handled = false;
        long expected_update_number;
        if (world->m_update_queue_latest_entry_received_type == _update_queue_node_playback_event)
          expected_update_number = world->m_update_queue_latest_entry_received_update_number;
        else if (world->m_update_queue_latest_entry_received_type == _update_queue_node_update)
          expected_update_number = world->m_update_queue_latest_entry_received_update_number + 1;
        else
          expected_update_number = world->m_update_queue_next_update_number_to_dequeue;
        if (expected_update_number != -1 && update.update_number != expected_update_number)
          simulation_world_go_out_of_sync(world, false);
        else if (world->update_queue_handle_server_update(&update, &metadata))
          handled = true;
        else
          g_simulation_globals.simulation_fatal_error = true;
        if (!handled) {
          simulation_destroy_update(&update);
          success = 0;
        }
      } else {
        success = 0;
      }
      update_count++;
    } else {
      success = 0;
    }
  } while (success && update_count < 30);
  *updates_read_out = update_count;
  return success;
}

// @address 0x3b61d0 ?simulation_abort_immediate@@YAXW4e_simulation_abort_reason@@@Z
void simulation_abort_immediate(e_simulation_abort_reason abort_reason)
{
    if (simulation_world_exists(g_simulation_globals.world) && !g_simulation_globals.simulation_aborted) {
        g_simulation_globals.simulation_aborted = true;
        g_simulation_globals.simulation_aborted_reason = abort_reason;
        g_simulation_globals.simulation_aborted_timestamp = network_time_get();
        c_simulation_world *world = (c_simulation_world *)g_simulation_globals.world;
#if !defined(_XBOX) || defined(__clang__)
        const game_globals_storage *game = tls_game_globals();
        PD_EVENT(PD_FAILURE, 1, abort_reason, world->m_world_type, world->m_world_state);
        if (game && game->options.game_mode == _game_mode_campaign &&
            (world->m_world_type == _simulation_world_type_synchronous_game_authority ||
                world->m_world_type == _simulation_world_type_synchronous_game_client ||
                world->m_world_type == _simulation_world_type_distributed_authority ||
                world->m_world_type == _simulation_world_type_distributed_client)) {
            char text[256];
            csnzprintf(text, sizeof(text),
                "port: campaign: simulation abort reason=%d world=%ld state=%d map=%d update=%ld network_ms=%lu\n",
                (int)abort_reason, world->m_world_type, (int)world->m_world_state, (int)game->options.map_id,
                world->m_next_update_number, g_simulation_globals.simulation_aborted_timestamp);
            port_write_error(text);
        }
#endif
        if (world->m_world_state != _simulation_world_state_dead) {
            world->disconnect();
            world->change_state_internal(_simulation_world_state_dead);
        }
    }
}

static __forceinline void simulation_get_game_description(c_static_string<260> *game_description)
{
    const game_options *options = &tls_game_globals()->options;
    const char *scenario_path = options->scenario_path;
    const char *scenario_name = strrchr(scenario_path, '\\');
    scenario_name = scenario_name ? scenario_name + 1 : scenario_path;
    char short_name[8];
    strncpy(short_name, scenario_name, sizeof(short_name));
    short_name[sizeof(short_name) - 1] = 0;
    game_description->print("%s_%08X", short_name, options->game_instance >> 32);
}
static __forceinline bool simulation_saved_film_write_open(const char *description, const game_options *options)
{
    bool success = false;
    if (saved_film_manager_globals.saved_film.get_film_state() == -1)
    {
        c_static_string<128> file_path;
        file_path.print("%s\\%s_%s.temp", k_saved_game_autosave_directory, "asq", description);
        success = saved_film_open_for_write(
            &saved_film_manager_globals.saved_film, file_path.get_string(), options, controller_get_first_non_guest_signed_in_controller());
        if (success)
        {
            strncpy(saved_film_manager_globals.saved_film_name, description, sizeof(saved_film_manager_globals.saved_film_name));
            saved_film_manager_globals.saved_film_name[sizeof(saved_film_manager_globals.saved_film_name) - 1] = 0;
        }
        else
        {
            saved_film_manager_globals.saved_film_name[0] = 0;
        }
    }
    return success;
}
// @address 0x3b6278 ?simulation_film_start_recording@@YA_NXZ
bool simulation_film_start_recording()
{
    const game_options *options = &tls_game_globals()->options;
    bool success = false;
    if (g_simulation_globals.recording_film)
    {
        saved_film_manager_close();
        g_simulation_globals.recording_film = false;
    }
    if (options->record_saved_film)
    {
        c_static_string<260> description;
        simulation_get_game_description(&description);
        bool recording = simulation_saved_film_write_open(description.get_string(), options);
        g_simulation_globals.recording_film = recording;
        if (recording)
            success = true;
        else
            saved_film_manager_close();
    }
    return success;
}

static __forceinline bool simulation_update_abort_check_squad_session(c_network_session **session)
{
  bool result = false;
  if (network_life_cycle_globals_get()->initialized) {
    c_network_session *current = (c_network_session *)network_life_cycle_globals_get()->manager.m_active_squad_session;
    if (current->m_local_state != _network_session_state_none) {
      if (session)
        *session = current;
      result = true;
    }
  }
  return result;
}

static __forceinline bool simulation_update_abort_check_game_state_allows_update(const c_simulation_world *state)
{
  return state->m_world_type != _simulation_world_type_synchronous_game_client && state->m_world_type != _simulation_world_type_synchronous_playback_client && state->m_world_type != _simulation_world_type_distributed_client;
}

// @address 0x3b63d0 ?simulation_update_out_of_sync@@YAXXZ
void simulation_update_out_of_sync(void)
{
  bool update = false;
  c_simulation_world *state = g_simulation_globals.world;
  if (state->is_out_of_sync() && simulation_update_abort_check_game_state_allows_update(state))
    update = true;
  c_network_session *session = 0;
  if (simulation_update_abort_check_squad_session(&session)) {
    const c_network_session_parameters *parameters = (const c_network_session_parameters *)session->m_session_parameters;
    if (parameters->m_parameters.synchronous_out_of_sync.get_allowed() && parameters->m_parameters.synchronous_out_of_sync.get()->out_of_sync)
      update = true;
  }
  if (update) {
    saved_film_manager_close();
    simulation_abort_immediate(_simulation_abort_reason_out_of_sync);
  }
}

// @address 0x3b6500 ?simulation_get_view_netdebug_data@@YA_NPAVc_simulation_view@@PAJ111@Z
bool simulation_get_view_netdebug_data(c_simulation_view *view, long *rtt_msec, long *packet_rate, long *bandwidth_bps, long *packet_loss)
{
    bool result = false;
    c_network_observer *observer = g_simulation_globals.watcher->m_observer;
    if (view != 0 && observer != 0) {
        long rtt;
        float rate;
        long bandwidth;
        long loss;
        if (observer->get_simple_status(view->get_observer_channel(), &rtt, &rate, &bandwidth, &loss)) {
            *rtt_msec = rtt;
            *packet_rate = (long)(rate * 10.0f + 0.5f);
            *bandwidth_bps = bandwidth * 10 / 1024;
            *packet_loss = (long)((float)loss + 0.5f);
            result = true;
        }
    }
    return result;
}

// 0x3a0a50

static __forceinline float simulation_range_fraction(float value, const s_simulation_range *range)
{
    long first = range->first;
    long second = range->second;
    float fraction;
    if (first > second) {
        if (value >= (float)first) {
            fraction = 1.0f;
        } else if (value <= (float)second) {
            fraction = 0.0f;
        } else {
            fraction = (value - (float)second) / (float)(first - second);
        }
    } else {
        if (value <= (float)first) {
            fraction = 1.0f;
        } else if (value >= (float)second) {
            fraction = 0.0f;
        } else {
            fraction = ((float)second - value) / (float)(second - first);
        }
    }
    return fraction;
}

// @address 0x3b68d0 simulation_format_player_netdebug_data
bool simulation_format_player_netdebug_data(long player_index, const s_simulation_player_netdebug_data *netdebug_data, long *filled_bar_count)
{
    bool valid = false;
    long maximum_value = g_network_configuration.netdebug_bar_maximum_count;
    long value = maximum_value;
    if (netdebug_data->client_rtt_msec != 0 && g_simulation_globals.simulation_in_online_networked_session != 0) {
        valid = true;
    }
    for (unsigned long metric = 0; metric < k_simulation_netdebug_axis_count; ++metric) {
        const s_simulation_range *range = &g_network_configuration.netdebug_axis_bounds[metric];
        float measured;
        switch (metric) {
        case _simulation_netdebug_axis_round_trip_time:
            measured = (float)netdebug_data->client_rtt_msec;
            break;
        case _simulation_netdebug_axis_packet_rate:
            measured = (float)netdebug_data->client_packet_rate * 0.1f;
            break;
        case _simulation_netdebug_axis_bandwidth_bps:
            measured = (float)netdebug_data->client_bandwidth_bps * 0.1f;
            measured *= 1024.0f;
            break;
        case _simulation_netdebug_axis_packet_loss:
            measured = (float)netdebug_data->client_packet_loss;
            break;
        default:
            // match: 0x3b68d0: unreachable hint omits dead branch check
            __assume(0);
        }
        float fraction = simulation_range_fraction(measured, range);
        long candidate = (long)((float)(maximum_value - 1) * fraction + 0.5f) + 1;
        if (value > candidate) {
            value = candidate;
        }
    }
    *filled_bar_count = value;
    return valid;
}

// @address 0xb5ef8 saved_film_history_update_after_simulation_update
extern "C" void saved_film_history_update_after_simulation_update(const simulation_update *update, const s_simulation_update_metadata *metadata)
{
  game_globals_storage *game_globals = tls_game_globals();
  bool valid = false;
  if (game_globals && game_globals->game_in_progress && !game_globals->initializing &&
      game_globals->map_active)
    valid = true;
  if (!valid)
    return;
  if (game_globals->options.game_mode != _game_mode_multiplayer)
    return;
  if (!game_is_playback())
    return;
  if (saved_film_history_record_manager_get_current_working_record_index(saved_film_history_globals.archive_records) != -1) {
    _ReadWriteBarrier();
    long index = saved_film_history_record_manager_get_current_working_record_index(saved_film_history_globals.archive_records);
    s_saved_film_history_archive_record *marker = &saved_film_history_globals.archive_records[index];
    marker->film_file_position = metadata->saved_film_position;
    marker->film_tick = metadata->saved_film_tick;
    marker->update_number = update->update_number;
    index = saved_film_history_record_manager_get_current_working_record_index(saved_film_history_globals.archive_records);
    saved_film_history_globals.archive_records[index].working = false;
    saved_film_history_globals.archive_records[index].valid = true;
  }
  saved_film_history_globals.reverted_last_tick = false;
}


static __forceinline bool simulation_async_usable()
{
    bool result;
    switch (g_crashed_thread_signal[k_thread_async_io].peek()) {
    case 1:
        result = false;
        break;
    default:
        result = true;
        break;
    }
    return result;
}

// @address 0xb4100 saved_film_history_update_before_simulation_update
extern "C" void saved_film_history_update_before_simulation_update(bool disable_adding_history_records)
{
  bool success = false;
  game_globals_storage *game_globals = tls_game_globals();
  bool valid = false;
  if (game_globals && game_globals->game_in_progress && !game_globals->initializing &&
      game_globals->map_active)
    valid = true;
  if (!valid || game_globals->options.game_mode != _game_mode_multiplayer)
    return;
  bool due = g_simulation_globals.world->m_next_update_number % 300 == 0 && !saved_film_history_globals.reverted_last_tick;
  if (!due)
    return;
  bool exists = false;
  long tick = g_universal_saved_film_tick.value;
  if (tick > 0)
    tick++;
  bool cooperative = game_is_playback();
  if (cooperative) {
    long found = -1;
    for (long index = 0; index < 16; index++) {
      if (saved_film_history_globals.archive_records[index].valid && saved_film_history_globals.archive_records[index].film_tick == tick)
        found = index;
    }
    if (found != -1)
      exists = true;
  }
  if (!exists && !disable_adding_history_records && cooperative) {
    if (!saved_film_history_globals.history_buffer)
      saved_film_history_globals.history_buffer = saved_film_history_buffer_acquire();
#if !defined(_XBOX) || defined(__clang__)
    if (!saved_film_history_globals.history_buffer || !game_state_globals.game_state_buffer)
      return;
#endif
    if (saved_film_history_globals.history_buffer->ready_to_write()) {
      bool seekable = false;
#if !defined(_XBOX) || defined(__clang__)
      long previous = saved_film_history_record_manager_get_closest_record_less_than_tick(saved_film_history_globals.archive_records, tick, true);
      seekable = (unsigned long)previous >= 16 ||
        tick - saved_film_history_globals.archive_records[previous].film_tick >= saved_film_history_globals.estimated_length_in_ticks / 9;
#else
      if (saved_film_history_record_manager_chapter_count(saved_film_history_globals.archive_records) == 0 ||
        tick - saved_film_history_globals.archive_records[saved_film_history_record_manager_get_closest_record_less_than_tick(saved_film_history_globals.archive_records, tick, true)].film_tick >=
          saved_film_history_globals.estimated_length_in_ticks / 9)
        seekable = true;
#endif
      s_saved_film_history_archive_record *entry = saved_film_history_record_manager_get_new_working_record(saved_film_history_globals.archive_records, seekable);
#if !defined(_XBOX) || defined(__clang__)
      if (!entry)
        return;
      if (!saved_film_history_globals.history_buffer->set_position(entry->history_file_position)) {
        entry->working = false;
        return;
      }
#else
      saved_film_history_globals.history_buffer->set_position(entry->history_file_position);
#endif
      game_state_call_before_save_procs(FLAG(_use_insecure_signature_bit));
      long bytes_written = 0;
      char *buffer = game_state_globals.game_state_buffer;
      entry->game_state_checksum = fast_checksum_buffer(
          fast_checksum_buffer(fast_checksum_buffer(fast_checksum_buffer(-1, buffer, 4), buffer + 0x1f8000, 4), buffer + 0x3f0000, 4),
          buffer + 0x7dfffc, 4);
      simulation_async_usable();
      saved_film_history_globals.history_buffer->write(buffer, 0x10000, &bytes_written);
      if (bytes_written == 0x10000) {
        saved_film_history_globals.history_buffer->write(buffer, 0x7e0000, &bytes_written);
        if (bytes_written == 0x7e0000 && saved_film_history_globals.history_buffer->flush())
          success = true;
      }
      game_state_call_after_save_procs(FLAG(_use_insecure_signature_bit));
#if !defined(_XBOX) || defined(__clang__)
      if (!success)
        entry->working = false;
#endif
    }
    if (!success && !saved_film_manager_globals.playback_aborted) {
      saved_film_manager_globals.playback_aborted = true;
      saved_film_manager_globals.playback_abort_reason = _saved_film_playback_history_failed_to_write;
    }
  } else {
    game_state_call_before_save_procs(FLAG(_use_insecure_signature_bit));
    game_state_call_after_save_procs(FLAG(_use_insecure_signature_bit));
  }
}


// The release c_simulation_watcher::describe_status keeps only the empty-string copy.
static __forceinline void simulation_watcher_describe_status(char *buffer, long length)
{
  csstrnzcpy(buffer, "", length);
}

// Describing an initialized simulation delegates to its watcher.
static __forceinline void simulation_describe_status(char *buffer, long buffer_length)
{
  if (g_simulation_globals.initialized)
    simulation_watcher_describe_status(buffer, buffer_length);
  else
    csstrnzcpy(buffer, "", buffer_length);
}

// @address 0xa6b40 ?simulation_update@@YAXXZ
void simulation_update(void)
{
  if (g_simulation_globals.initialized && g_simulation_globals.simulation_aborted && game_in_progress()
      && tls_game_globals()->options.game_mode == _game_mode_ui_shell)
    main_menu_launch_force();
  if (g_simulation_globals.initialized && g_simulation_globals.simulation_deferred)
    g_simulation_globals.simulation_deferred = saved_film_manager_has_pending_global_state_change();
  if (g_simulation_globals.initialized && !g_simulation_globals.simulation_aborted && game_in_progress()) {
    if (g_simulation_globals.simulation_fatal_error)
      simulation_abort_immediate(_simulation_abort_reason_fatal_error);
    if (!g_simulation_globals.simulation_aborted && !((c_simulation_watcher *)g_simulation_globals.watcher)->maintain_connection())
      simulation_abort_immediate(_simulation_abort_reason_lost_connection);
    if (!g_simulation_globals.simulation_aborted) {
      long world_type = ((c_simulation_world *)g_simulation_globals.world)->m_world_type;
      if (simulation_world_type_is_networked(world_type) && saved_film_manager_globals.playback_aborted)
        simulation_abort_immediate(_simulation_abort_reason_film_playback_error);
    }
    if (!g_simulation_globals.simulation_aborted && !g_simulation_globals.simulation_deferred)
      ((c_simulation_world *)g_simulation_globals.world)->update();
    simulation_update_out_of_sync();
    if (!g_simulation_globals.simulation_aborted && !g_simulation_globals.simulation_deferred) {
      long world_type = ((c_simulation_world *)g_simulation_globals.world)->m_world_type;
      bool flush_queue = true;
      if (world_type == _simulation_world_type_local_playback || (world_type >= _simulation_world_type_synchronous_game_client && world_type <= _simulation_world_type_synchronous_playback_client))
        flush_queue = false;
      if (!flush_queue && ((c_simulation_world *)g_simulation_globals.world)->m_time_running
          && ((c_simulation_world *)g_simulation_globals.world)->m_world_state == _simulation_world_state_active
          && !g_simulation_globals.world->is_out_of_sync())
        simulation_world_process_playback_events((s_world_update_queue *)g_simulation_globals.world);
    }
    if (!g_simulation_globals.simulation_aborted && !g_simulation_globals.simulation_deferred) {
      long world_type = ((c_simulation_world *)g_simulation_globals.world)->m_world_type;
      if (simulation_world_type_is_networked(world_type)
          && simulation_world_type_is_client(world_type)
          && ((c_simulation_world *)g_simulation_globals.world)->m_time_running
          && ((c_simulation_world *)g_simulation_globals.world)->m_world_state == _simulation_world_state_active
          && !g_simulation_globals.world->is_out_of_sync()) {
        long playback_type = tls_game_globals()->options.game_playback;
        bool update_failed = false;
        if (playback_type == _game_playback_film || playback_type == _game_playback_network_server) {
          long film_ticks_remaining = 0;
          if (saved_film_manager_globals.saved_film.get_film_state() == _saved_film_open_for_read) {
            film_ticks_remaining = saved_film_manager_globals.saved_film.get_ticks_remaining();
            if (film_ticks_remaining > 0) {
              long updates_read = 0;
              if (!simulation_film_retrieve_updates(film_ticks_remaining, &updates_read) && updates_read != film_ticks_remaining)
                update_failed = true;
            }
          }
          long updates_required = (long)((float)game_time_globals->tick_rate * game_time_globals->speed * 0.25f + 0.5f);
          if (updates_required > 0) {
            long update_queue_length;
            simulation_world_time_get_available((c_simulation_world *)g_simulation_globals.world, 0, &update_queue_length);
            if (film_ticks_remaining != 0 && update_queue_length == 0)
              update_failed = true;
          }
        }
        else {
          update_failed = true;
        }
        if (update_failed) {
          if (!saved_film_manager_globals.playback_aborted) {
            saved_film_manager_globals.playback_aborted = true;
            saved_film_manager_globals.playback_abort_reason = _saved_film_playback_abort_simulation_failed_to_read;
          }
          if (!network_life_cycle_globals_get()->initialized || network_life_cycle_globals_get()->manager.get_current_state() == _life_cycle_state_none)
            main_menu_launch();
        }
      }
    }
    if (simulation_starting_up())
      simulation_describe_status(g_simulation_globals.status_buffer, 256);
  }
  if (g_simulation_globals.initialized && g_simulation_globals.simulation_aborted && g_simulation_globals.recording_film) {
    saved_film_manager_close();
    g_simulation_globals.recording_film = false;
  }
  if (g_simulation_globals.initialized && g_simulation_globals.simulation_aborted) {
    long world_type = ((c_simulation_world *)g_simulation_globals.world)->m_world_type;
    if (world_type != _simulation_world_type_none && simulation_world_type_is_networked(world_type) && saved_film_manager_globals.saved_film.get_film_state() == _saved_film_open_for_read)
      saved_film_manager_close();
  }
  if (g_simulation_globals.initialized && g_simulation_globals.must_close_saved_film) {
    saved_film_manager_close();
    g_simulation_globals.must_close_saved_film = false;
  }
  g_simulation_globals.simulation_in_online_networked_session = g_simulation_globals.initialized
      && ((c_simulation_watcher *)g_simulation_globals.watcher)->in_online_networked_session();
#if !defined(_XBOX) || defined(__clang__)
  simulation_campaign_state_update();
  simulation_netstats_update();
#endif
}

// @address 0xb6610 ?simulation_apply_before_game@@YAXPBUsimulation_update@@@Z
void simulation_apply_before_game(const struct simulation_update *update)
{
#if !defined(_XBOX) || defined(__clang__)
    if (port_diag_enabled() && ((update->update_number % 30) == 0 || update->machine_update_valid))
        PD_EVENT(PD_PREDICTION, update->update_number, update->valid_player_mask, update->valid_player_prediction_mask, update->game_simulation_queue.m_queued_count);
#endif
    const long *unit_indices = update->actor_unit_indices;
    long actor_index = 0;
    for (; actor_index < 16; actor_index++) {
        if (update->valid_actor_mask & (1 << actor_index)) {
            long unit_index = unit_indices[actor_index];
            if (object_try_and_get_and_verify_type(unit_index, _object_mask_unit))
                unit_control(unit_index, &update->actor_control[actor_index]);
        }
    }
    if (update->machine_update_valid)
        players_set_machines(update->machine_update.machine_valid_mask, update->machine_update.machine_identifiers);
    c_data_iterator<player_datum> player_iterator;
    player_iterator.begin(player_data);
    while (player_iterator.next()) {
        long player_index = player_iterator.get_index();
        if (update->valid_player_prediction_mask & (1 << (unsigned short)player_index))
            simulation_game_process_player_prediction(player_index, &update->player_prediction[(unsigned short)player_index]);
    }
    c_simulation_world::apply_simulation_queue(&update->bookkeeping_simulation_queue);
    const c_simulation_queue *simulation = &update->game_simulation_queue;
    long lock_token = 0;
    if (simulation->initialized && simulation->m_queued_count > 0) {
        if ((((unsigned short)update->flags) & FLAG(_simulation_update_simulation_in_progress_bit)) == 0) {
            if (!game_is_playback())
                lock_token = tag_resources_lock_game();
        }
        c_simulation_world::apply_simulation_queue(simulation);
        if ((((unsigned short)update->flags) & FLAG(_simulation_update_simulation_in_progress_bit)) == 0) {
            objects_purge_deleted_objects();
            if (!game_is_playback())
                tag_resources_unlock_game(lock_token);
        }
    }
    if ((_rotl(((unsigned short)update->flags), 32 - _simulation_update_flush_gamestate_bit) & 1) != 0) {
        c_simulation_world *world = (c_simulation_world *)g_simulation_globals.world;
        if (!simulation_world_type_is_client(world->m_world_type)) {
            if (!world->m_gamestate_flush_client_skip) {
                game_state_call_before_save_procs(FLAG(_use_insecure_signature_bit));
                game_state_call_after_save_procs(FLAG(_use_insecure_signature_bit));
            }
            world->m_gamestate_flush_client_skip = false;
        }
    }
}

static __forceinline bool simulation_apply_game_in_progress()
{
    bool valid = false;
    game_globals_storage *globals = tls_game_globals();
    if (globals && globals->game_in_progress && !globals->initializing && globals->map_active)
        valid = true;
    return valid;
}
// @address 0xb5db8 saved_film_manager_update_after_simulation_update
extern "C" void saved_film_manager_update_after_simulation_update(struct simulation_update *update, s_simulation_update_metadata *metadata)
{
    saved_film_history_update_after_simulation_update(update, metadata);
    if (simulation_apply_game_in_progress() && game_is_playback())
    {
        _InterlockedExchange(&g_universal_saved_film_tick.value, metadata->saved_film_tick);
        saved_film_manager_handle_camera_update(update->valid_camera_update_mask, &update->camera_updates);
        if (game_is_authoritative_playback())
            saved_film_manager_update_seeking(metadata->saved_film_tick);
        if (saved_film_manager_snippets_available() &&
            !saved_film_snippet_update_after_simulation_update(update, metadata) &&
            !saved_film_manager_globals.playback_aborted)
        {
            saved_film_manager_globals.playback_aborted = true;
            saved_film_manager_globals.playback_abort_reason = _saved_film_playback_abort_snippet_failed_to_update_after_simulation;
        }
    }
}


static __forceinline player_datum *simulation_netdebug_player_get(long player_index)
{
    long absolute_index = player_index & 0xffff;
    return &((player_datum *)player_data->data)[absolute_index];
}
// @address 0x3b6648 ?simulation_update_player_netdebug_data@@YA_NJPAUs_simulation_player_netdebug_data@@@Z
bool simulation_update_player_netdebug_data(long player_index, s_simulation_player_netdebug_data *netdebug_data)
{
    bool changed = false;
    if (g_simulation_globals.initialized) {
        player_datum *player = simulation_netdebug_player_get(player_index);
        s_simulation_player_netdebug_data previous = *netdebug_data;
        memset(netdebug_data, 0, sizeof(*netdebug_data));
        if ((player->flags & FLAG(_player_left_game_bit)) == 0) {
            const s_machine_identifier *identifier = &tls_players_globals()->machine_identifiers[player->machine_index];
            long machine_index = ((c_simulation_watcher *)g_simulation_globals.watcher)->get_machine_index_by_identifier(identifier);
            if (machine_index != -1) {
                c_simulation_world *world = (c_simulation_world *)g_simulation_globals.world;
                if (simulation_world_type_is_client(world->m_world_type)) {
                    if (machine_index == world->m_local_machine_index) {
                        s_simulation_world_view_iterator iterator;
                        simulation_world_iterator_begin(&iterator, -1);
                        c_simulation_view *view;
                        long client_count = 0;
                        long rtt[16];
                        long packet_rate[16];
                        long bandwidth[16];
                        long loss[16];
                        while (world->iterator_next(&iterator, &view)) {
                            if (simulation_get_view_netdebug_data(
                                    view, &rtt[client_count], &packet_rate[client_count], &bandwidth[client_count], &loss[client_count]))
                                ++client_count;
                        }
                        if (client_count > 0) {
                            netdebug_data->client_rtt_msec = (unsigned short)network_bandwidth_compute_average(client_count, rtt);
                            netdebug_data->client_packet_rate = (unsigned short)network_bandwidth_compute_average(client_count, packet_rate);
                            netdebug_data->client_bandwidth_bps = (unsigned short)network_bandwidth_compute_average(client_count, bandwidth);
                            netdebug_data->client_packet_loss = (unsigned short)network_bandwidth_compute_average(client_count, loss);
                        }
                    } else {
                        long rtt;
                        long packet_rate;
                        long bandwidth;
                        long loss;
                        if (simulation_get_view_netdebug_data(world->get_client_view_by_machine_index(machine_index), &rtt, &packet_rate, &bandwidth, &loss)) {
                            netdebug_data->client_rtt_msec = (unsigned short)rtt;
                            netdebug_data->client_packet_rate = (unsigned short)packet_rate;
                            netdebug_data->client_bandwidth_bps = (unsigned short)bandwidth;
                            netdebug_data->client_packet_loss = (unsigned short)loss;
                        }
                    }
                }
            }
        }
        changed = memcmp(&previous, netdebug_data, sizeof(previous)) != 0;
    }
    return changed;
}


// @address 0x292668 ?saved_film_snippet_update_after_simulation_update@@YA_NPBUsimulation_update@@PAUs_simulation_update_metadata@@@Z
bool saved_film_snippet_update_after_simulation_update(const struct simulation_update *update, s_simulation_update_metadata *)
{
    bool success = false;
    long tick = g_universal_saved_film_tick.value;
    switch (saved_film_snippet_globals.current_state) {
    case _saved_film_snippet_state_none:
        success = true;
        break;
    case _saved_film_snippet_state_recording_waiting_for_seek:
    case _saved_film_snippet_state_previewing_waiting_for_seek:
        break;
    case _saved_film_snippet_state_recorded_and_ready:
        if (saved_film_manager_globals.playback_game_speed == 0.0f)
            success = true;
        break;
    case _saved_film_snippet_state_recording_waiting_for_start:
        if (tick == saved_film_snippet_globals.recording_start_tick) {
            saved_film_manager_set_director_state(saved_film_snippet_globals.start_recording_director_state);
            saved_film_snippet_globals.current_state = _saved_film_snippet_state_recording;
        }
    case _saved_film_snippet_state_recording: {
        unsigned long bytes_written = 0;
        s_simulation_camera_update camera_update = {};
        saved_film_snippet_get_camera_for_simulation_update(&camera_update);
        unsigned char buffer[256];
        c_bitstream stream;
        bitstream_initialize(&stream, buffer, sizeof(buffer));
        stream.begin_writing(1, 0, false);
        simulation_camera_update_encode(&stream, &camera_update);
        stream.finish_writing(0);
        stream.reset(3);
        simulation_camera_update_decode(&stream, &camera_update);
        saved_film_snippet_globals.camera_file.write(&camera_update, sizeof(camera_update), reinterpret_cast<long *>(&bytes_written));
        if (bytes_written == sizeof(camera_update)) {
            struct simulation_update update_copy = *update;
            update_copy.valid_camera_update_mask |= 1;
            update_copy.camera_updates = camera_update;
            if (saved_film_write_simulation_update(&saved_film_snippet_globals.destination_film, &update_copy))
                success = true;
        }
        break;
    }
    case _saved_film_snippet_state_previewing:
        if (tick >= 0 && tick <= saved_film_snippet_globals.recording_stop_tick) {
            if (tick == saved_film_snippet_globals.recording_stop_tick) {
                saved_film_manager_playback_lock_set(0.0f, 1);
                saved_film_snippet_globals.current_state = _saved_film_snippet_state_recorded_and_ready;
                success = true;
            } else {
                unsigned long bytes_read = 0;
                s_simulation_camera_update camera_update = {};
                saved_film_snippet_globals.camera_file.read(&camera_update, sizeof(camera_update), reinterpret_cast<long *>(&bytes_read));
                if (bytes_read == sizeof(camera_update)) {
                    saved_film_manager_handle_camera_update(1, &camera_update);
                    success = true;
                }
            }
        }
        break;
    case _saved_film_snippet_state_resetting:
        if (tick == saved_film_snippet_globals.recording_start_tick) {
            saved_film_manager_set_director_state(saved_film_snippet_globals.start_recording_director_state);
            saved_film_snippet_initialize_state();
        }
        success = true;
        break;
    default:
        // match: 0x292668: unreachable hint omits dead branch check
        __assume(0);
        break;
    }
    return success;
}
static __forceinline c_simulation_world *simulation_build_update_get_world()
{
    return (c_simulation_world *)g_simulation_globals.world;
}
static __forceinline bool simulation_world_type_is_playback(long type)
{
    return type == _simulation_world_type_distributed_authority || type == _simulation_world_type_distributed_client;
}
__forceinline void c_simulation_world::gamestate_flush()
{
    if (!m_gamestate_flush_client_skip) {
        game_state_call_before_save_procs(FLAG(_use_insecure_signature_bit));
        game_state_call_after_save_procs(FLAG(_use_insecure_signature_bit));
    }
    m_gamestate_flush_client_skip = false;
}
static __forceinline bool simulation_update_flags_test(short flags, long bit)
{
    return (flags & (1 << bit)) != 0;
}
// @address 0xb3e78 simulation_build_update
extern "C" void simulation_build_update(bool build_for_simulation_in_progress, struct simulation_update *update, s_simulation_update_metadata *metadata)
{
    memset(update, 0, sizeof(struct simulation_update));
    memset(metadata, 0, sizeof(s_simulation_update_metadata));
    bool recording = false;
    if (saved_film_manager_snippets_available() && saved_film_manager_get_snippet_state() != _saved_film_snippet_state_none)
        recording = true;
    saved_film_history_update_before_simulation_update(recording);
    simulation_build_update_get_world()->build_update(build_for_simulation_in_progress, update, metadata);
    long world_type = simulation_build_update_get_world()->m_world_type;
    if ((!simulation_world_type_is_client(world_type) || simulation_world_type_is_networked(world_type))
        && (!simulation_world_type_is_playback(world_type) || simulation_world_type_is_networked(world_type))
        && !simulation_build_update_get_world()->is_out_of_sync())
    {
        bool determinism_failure = false;
        if (simulation_update_flags_test(((unsigned short)update->flags), _simulation_update_gamestate_flushed_outside_game_tick_bit)) {
            simulation_build_update_get_world()->gamestate_flush();
        }
        if (update->update_number != simulation_build_update_get_world()->m_next_update_number) {
            determinism_failure = true;
        } else {
            const game_time_globals_definition *const time_state = (const game_time_globals_definition *)game_time_globals;
            const unsigned long world_time = (unsigned long)time_state->time;
            if (update->verify_game_time != (long)world_time) {
                determinism_failure = true;
            } else {
                const unsigned long *const random_state = (const unsigned long *)tls_random_seed();
                const long world_seed = (long)*random_state;
                if (update->verify_random_seed != (unsigned long)world_seed)
                    determinism_failure = true;
            }
        }
#if !defined(_XBOX) || defined(__clang__)
        if (determinism_failure && tls_game_globals()->options.game_mode == _game_mode_campaign) {
            char text[256];
            csnzprintf(text, sizeof(text),
                "port: campaign: verification failed world=%ld received_update=%ld local_update=%ld received_time=%ld local_time=%ld received_seed=%08lx local_seed=%08lx\n",
                world_type, (long)update->update_number, simulation_build_update_get_world()->m_next_update_number,
                (long)update->verify_game_time, (long)((const game_time_globals_definition *)game_time_globals)->time,
                (unsigned long)update->verify_random_seed, *(const unsigned long *)tls_random_seed());
            port_write_error(text);
        }
        if (port_diag_enabled() && (determinism_failure || update->update_number % 60 == 0)) {
            const unsigned long verify[] = { (unsigned long)update->update_number,
                (unsigned long)update->verify_game_time, (unsigned long)update->verify_random_seed };
            const unsigned long local[] = { (unsigned long)simulation_build_update_get_world()->m_next_update_number,
                (unsigned long)((const game_time_globals_definition *)game_time_globals)->time,
                *(const unsigned long *)tls_random_seed() };
            const int mismatch = (verify[0] != local[0] ? 1 : 0) | (verify[1] != local[1] ? 2 : 0) |
                                 (verify[2] != local[2] ? 4 : 0);
            PD_ADD(PM_VERIFICATIONS, 1);
            PD_EVENT(PD_CHECKSUM, update->update_number, update->verify_game_time,
                     fast_checksum_buffer(-1, verify, sizeof(verify)), determinism_failure ? 1 : 0);
            const int role = simulation_build_update_get_world()->is_authority() ? 8 : 0;
            PD_EVENT(PD_VERIFY, update->update_number, local[1], fast_checksum_buffer(-1, local, sizeof(local)),
                     mismatch | role);
            // A distributed client sees only a subset. Compare the same pre-update phase on
            // synchronous peers only, and never consider this diagnostic a determinism failure.
            if (build_for_simulation_in_progress && (world_type == _simulation_world_type_synchronous_game_authority ||
                                world_type == _simulation_world_type_synchronous_game_client)) {
                s_port_diag_world state;
                c_object_iterator<object_datum> objects;
                objects.begin(_object_mask_unit | _object_mask_item | _object_mask_projectile |
                              _object_mask_crate | _object_mask_device, 0);
                while (objects.next()) {
                    const object_datum *obj = objects.get_datum();
                    if (obj) state.observe(*obj);
                }
                PD_EVENT(PD_VERIFY, update->update_number, state.count, state.motion, role | 16);
                PD_EVENT(PD_VERIFY, update->update_number, state.count, state.vitality, role | 32);
            }
        }
#endif
        if (determinism_failure)
            simulation_world_go_out_of_sync(simulation_build_update_get_world(), true);
    }
    saved_film_manager_update_after_simulation_update(update, metadata);
}
