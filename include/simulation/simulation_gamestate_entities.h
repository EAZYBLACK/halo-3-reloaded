#ifndef SIMULATION_SIMULATION_GAMESTATE_ENTITIES_H
#define SIMULATION_SIMULATION_GAMESTATE_ENTITIES_H

// Functions defined in tu/networkinglibxbox/simulation_gamestate_entities.cpp.

#include "cache/restricted_memory_region_types.h"
#include <stddef.h>

// Each entity slot holds an entity index and an object index. The entity manager rotates entity_index;
// object creation stores object_index; build_clear_flags queues each slot once.
struct s_simulation_gamestate_entity
{
    short identifier;
    short pad2;
    long simulation_entity_index;
    long object_index;
    unsigned char marked_for_deletion;
};

struct s_simulation_queue_gamestate_clear_data
{
    unsigned long simulation_gamestate_entities_to_clear[64];
};

typedef char simulation_gamestate_entity_size[(sizeof(s_simulation_gamestate_entity) == 0x10) ? 1 : -1];
typedef char simulation_gamestate_simulation_entity_index_offset[(offsetof(s_simulation_gamestate_entity, simulation_entity_index) == 4) ? 1 : -1];
typedef char simulation_gamestate_entity_object_offset[(offsetof(s_simulation_gamestate_entity, object_index) == 8) ? 1 : -1];
typedef char simulation_gamestate_entity_deletion_offset[(offsetof(s_simulation_gamestate_entity, marked_for_deletion) == 0xc) ? 1 : -1];


void simulation_gamestate_entities_build_clear_flags(s_simulation_queue_gamestate_clear_data *gamestate_clear_data_out);
void simulation_gamestate_entities_notify_simulation_world_reset(void);
long simulation_gamestate_entity_create(void);
long simulation_gamestate_entity_get_object_index(long gamestate_index);
long simulation_gamestate_entity_get_object_index_type_safe(long gamestate_index, unsigned long object_type_mask);
void __tls_set_g_simulation_gamestate_entity_data_allocator(void *new_address);

template<long, void (*)(void *), void (*)(void *), void (*)(void *)> class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_simulation_gamestate_entity_data_allocator> g_simulation_gamestate_entity_data_allocator;

#endif // SIMULATION_SIMULATION_GAMESTATE_ENTITIES_H
