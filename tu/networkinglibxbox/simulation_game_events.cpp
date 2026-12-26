// networkinglibxbox/simulation_game_events.obj: from the records 0x40a4d8 0x40a638 0x40a6c8 0x40a800 0x40a970
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "simulation/simulation_distributed_world_types.h"
#include "memory/data_types.h"
#include "memory/tls_globals.h"
#include "simulation/simulation_globals.h"
#include "game/player_types.h"
#include "game/player_access.h"
#include "simulation/game_interface/simulation_game_objects.h"
#include "simulation/simulation_queue_events.h"
#include "simulation/game_interface/simulation_game_events.h"
#include "simulation/simulation_event_handler_types.h"
// @address 0x420fc8 ?simulation_event_generate@@YAXW4e_simulation_event_type@@JPBJJJPBXJ@Z
// @address 0x4211b8 ?simulation_event_generate_exclusive@@YAXW4e_simulation_event_type@@JPBJJJPBXJ@Z
// @address 0x4212f0 ?simulation_event_generate_exclusive_list@@YAXW4e_simulation_event_type@@JPBJPAJJJPBXJ@Z
// @address 0x421128 ?simulation_event_generate_for_simulation_queue@@YAXW4e_simulation_event_type@@JPBJJPAX@Z

class c_simulation_watcher;
class c_simulation_distributed_world;
#include "simulation/simulation_world_types.h"

#include "simulation/simulation_watcher_types.h"
#include "game/players_globals.h"

// @address 0x8295e0 g_simulation_globals
// @address 0x1201e7c players_globals

static __forceinline c_simulation_world *simulation_game_events_get_world()
{
    return g_simulation_globals.world;
}







static __forceinline const s_machine_identifier *simulation_game_events_machine_identifier(long machine_index)
{
    return &players_globals->machine_identifiers[machine_index];
}

// 0x40a4d8: queue a simulation event with its entity reference indices and, when the
// player's machine is a simulation participant, a machine mask excluding the sender.
void simulation_event_generate(e_simulation_event_type event_type, long object_reference_count, const long *object_reference_indices, long exclude_player_index,
    long event_payload_size, const void *event_payload, long cancel_timer_milliseconds)
{
    c_simulation_world *world = simulation_game_events_get_world();
    long world_type = world->m_world_type;
    bool distributed = world_type == _simulation_world_type_distributed_authority || world_type == _simulation_world_type_distributed_client;
    if (distributed)
    {
        c_simulation_event_handler *handler = &world->m_distributed_world->m_event_handler;
        long indices[2];
        simulation_event_build_entity_reference_indices(object_reference_count, object_reference_indices, indices, 2);
        if (object_reference_count > 0 && indices[0] == -1)
            return;
        unsigned long machine_mask = 0xffffffff;
        bool authority = world_type != _simulation_world_type_synchronous_game_client && world_type != _simulation_world_type_synchronous_playback_client && world_type != _simulation_world_type_distributed_client;
        if (authority && exclude_player_index != -1)
        {
            short machine_index = player_get(exclude_player_index)->machine_index;
            if (machine_index != -1)
            {
                long sender_index = world->m_watcher->get_machine_index_by_identifier(simulation_game_events_machine_identifier(machine_index));
                if (sender_index != -1)
                    machine_mask = ~(1 << sender_index);
            }
        }
        long *references = object_reference_count > 0 ? indices : 0;
        handler->send_event(event_type, object_reference_count, references, machine_mask, event_payload_size, event_payload, cancel_timer_milliseconds);
    }
}

void simulation_event_generate_for_simulation_queue(e_simulation_event_type event_type, long object_reference_count, const long *object_reference_indices, long event_payload_size, void *event_payload)
{
    c_simulation_world *world = simulation_game_events_get_world();
    if (world->is_distributed())
    {
        long indices[2];
        simulation_event_build_entity_reference_indices(object_reference_count, object_reference_indices, indices, 2);
        if (indices[0] != -1)
            simulation_queue_event_insert(event_type, object_reference_count, indices, event_payload_size, event_payload);
    }
}

// 0x40a6c8: queue an exclusive event to the given player's machine only.
void simulation_event_generate_exclusive(e_simulation_event_type event_type, long object_reference_count, const long *object_reference_indices,
    long exclusive_player_index, long event_payload_size, const void *event_payload, long cancel_timer_milliseconds)
{
    c_simulation_world *world = simulation_game_events_get_world();
    long world_type = world->m_world_type;
    bool distributed = world_type == _simulation_world_type_distributed_authority || world_type == _simulation_world_type_distributed_client;
    if (distributed)
    {
        c_simulation_event_handler *handler = &world->m_distributed_world->m_event_handler;
        long indices[2];
        simulation_event_build_entity_reference_indices(1, object_reference_indices, indices, 2);
        if (indices[0] == -1)
            return;
        bool authority = world_type != _simulation_world_type_synchronous_game_client && world_type != _simulation_world_type_synchronous_playback_client && world_type != _simulation_world_type_distributed_client;
        if (authority && exclusive_player_index != -1)
        {
            short machine_index = player_get(exclusive_player_index)->machine_index;
            if (machine_index != -1)
            {
                long sender_index = world->m_watcher->get_machine_index_by_identifier(simulation_game_events_machine_identifier(machine_index));
                if (sender_index != -1)
                    handler->send_event(_simulation_event_type_unit_pickup, 1, indices, 1 << sender_index, 12, event_payload, cancel_timer_milliseconds);
            }
        }
    }
}

// 0x40a800: queue an exclusive event to every machine in a player list.
void simulation_event_generate_exclusive_list(e_simulation_event_type event_type, long object_reference_count, const long *object_reference_indices,
    long *exclusive_player_index_list, long exclusive_player_count, long event_payload_size, const void *event_payload, long cancel_timer_milliseconds)
{
    c_simulation_world *world = simulation_game_events_get_world();
    long world_type = world->m_world_type;
    bool distributed = world_type == _simulation_world_type_distributed_authority || world_type == _simulation_world_type_distributed_client;
    if (distributed)
    {
        c_simulation_event_handler *handler = &world->m_distributed_world->m_event_handler;
        long indices[2];
        simulation_event_build_entity_reference_indices(0, 0, indices, 2);
        bool authority = world_type != _simulation_world_type_synchronous_game_client && world_type != _simulation_world_type_synchronous_playback_client && world_type != _simulation_world_type_distributed_client;
        if (authority && exclusive_player_index_list != 0 && exclusive_player_count >= 1 && exclusive_player_count <= 16)
        {
            unsigned long machine_mask = 0;
            for (long player_entry_index = 0; player_entry_index < exclusive_player_count; player_entry_index++)
            {
                long player_index = exclusive_player_index_list[player_entry_index];
                if (player_index != -1)
                {
                    short machine_index = player_get(player_index)->machine_index;
                    if (machine_index != -1)
                    {
                        long sender_index = world->m_watcher->get_machine_index_by_identifier(simulation_game_events_machine_identifier(machine_index));
                        if (sender_index != -1)
                            machine_mask |= 1 << sender_index;
                    }
                }
            }
            if (machine_mask != 0)
                handler->send_event(_simulation_event_type_game_engine, 0, 0, machine_mask, 40, event_payload, cancel_timer_milliseconds);
        }
    }
}

// 0x40a970: resolve each reference to an entity index, the authoritative entity on the authority and the predictive one elsewhere.
// @address 0x421460 ?simulation_event_build_entity_reference_indices@@YAXJPBJPAJJ@Z
void simulation_event_build_entity_reference_indices(long object_reference_count, const long *object_reference_indices, long *reference_entity_indices_out, long reference_entity_indices_count)
{
    if (object_reference_count > 0)
    {
        long *index = reference_entity_indices_out;
#ifdef HALO3_64BIT
        ptrdiff_t reference_offset = (const char *)object_reference_indices - (const char *)reference_entity_indices_out;
#else
        long reference_offset = (char *)object_reference_indices - (char *)reference_entity_indices_out;
#endif
        c_simulation_world *world = simulation_game_events_get_world();
        unsigned long reference_count = object_reference_count;
        do
        {
            if (world->is_authority())
                *index = simulation_object_get_authoritative_entity_internal(*(long *)((char *)index + reference_offset), false);
            else
                *index = simulation_object_get_predictive_entity_internal(*(long *)((char *)index + reference_offset), false);
            index++;
            reference_count--;
        } while (reference_count != 0);
    }
}
