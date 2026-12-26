// networkinglibxbox/simulation_event_handler.obj: from the records 0x41c1e8 0x41c300 0x41c468 0x41c560 0x446548
// @compiler xdk6130
// @flags /TP /O2
#include "networking/delivery/network_delivery_types.h"
#include "networking/simulation/simulation_view_telemetry.h"
#include <string.h>
#include <stddef.h>
// @address 0x45d9d8 ?entity_is_active@c_simulation_view_telemetry_provider@@QBA_NJ@Z
#include <stdlib.h>
#include "networking/network_memory.h"
#include "simulation/simulation_queue_events.h"
#include "simulation/simulation_event_handler.h"
#include "networking/simulation/simulation_entity_database_operations.h"
#include "simulation/entity_definition_types.h"
#include "networking/network_memory_types.h"
#include "networking/simulation/simulation_type_collection.h"
#include "networking/replication/replication_types.h"


#include "networking/replication/replication_event.h"
#include "networking/replication/replication_event_manager.h"
#include "game/game_engine_event_data.h"
#include "memory/bitstream.h"
#include "networking/network_configuration_types.h"
#include "networking/network_configuration.h"
#include "simulation/simulation_world_types.h"
#include "simulation/simulation_event_handler_types.h"
#include "simulation/simulation_event_handler_internals.h"
#include "simulation/simulation_view.h"
#include "simulation/simulation_distributed_view.h"
#include "networking/replication/replication_entity_manager.h"
// @address 0x42d498 ?delete_outgoing_event@c_replication_event_manager@@QAAXPAVc_replication_outgoing_event@@@Z
// @address 0x42d528 ?send_event@c_replication_event_manager@@QAAXKPAVc_replication_outgoing_event@@@Z
// @address 0x8298b0 ?g_network_configuration@@3Us_network_configuration@@A

__forceinline void *c_replication_outgoing_event::operator new(size_t size)
{
    return network_shared_memory_globals.heap->allocate((long)size);
}

__forceinline bool c_replication_outgoing_event::set_payload(const void *payload, long payload_data_size)
{
    void *payload_data = network_shared_memory_globals.heap->allocate(payload_data_size);
    bool result = false;
    if (payload_data) {
        m_payload_data_size = payload_data_size;
        m_payload_data = payload_data;
        memcpy(payload_data, payload, payload_data_size);
        result = true;
    }
    return result;
}

__forceinline void c_simulation_entity_database::event_reference_remove(long entity_index, const c_replication_outgoing_event *event) {
    long event_type = event->get_type();
    s_simulation_entity *entity = entity_try_and_get(entity_index);
    if (entity)
        --entity->event_reference_count;
}
__forceinline void c_simulation_entity_database::event_reference_add(long entity_index, const c_replication_outgoing_event *event) {
    s_simulation_entity *entity = entity_get(entity_index);
    ++entity->event_reference_count;
}

// @address 0x432cf0 ?read_incoming_event@c_simulation_event_handler@@QAA?AW4e_network_read_result@@JPBJJPAJPAUs_replication_allocation_block@@PAVc_bitstream@@@Z
e_network_read_result c_simulation_event_handler::read_incoming_event(
    long event_type,
    const long *entity_reference_indices,
    long maximum_block_count,
    long *block_count,
    s_replication_allocation_block *payload_blocks,
    c_bitstream *packet)
{
    void *payload = 0;
    long result = _network_read_result_ok;
    if (event_type >= 0 && event_type < m_type_collection->get_event_definition_count()) {
        c_simulation_event_definition *definition = m_type_collection->get_event_definition((e_simulation_event_type)event_type);
        long payload_size = definition->payload_size();
        if (payload_size > 0) {
            payload = network_shared_memory_globals.heap->allocate(payload_size);
            if (payload) {
                if (definition->event_payload_decode(payload_size, payload, packet, true)) {
                    s_replication_allocation_block *block = &payload_blocks[*block_count];
                    ++*block_count;
                    block->block_size = (short)payload_size;
                    block->block_type = _network_memory_block_simulation_event;
                    block->block_data = payload;
                    payload = 0;
                } else {
                    result = _network_read_result_corrupt;
                }
            } else {
                result = _network_read_result_discard;
            }
        }
    } else {
        result = _network_read_result_corrupt;
    }
    if (payload) {
        ::network_heap_free_block((void *)(payload));
        payload = 0;
    }
    return (e_network_read_result)result;
}

// @address 0x432e08 ?calculate_requirements@c_simulation_event_handler@@QAAJPAVc_replication_outgoing_event@@PBXPAM@Z
long c_simulation_event_handler::calculate_requirements(c_replication_outgoing_event *event, const void *in_telemetry_data, float *priority_out)
{
    int result;
    result = -1;
    c_simulation_event_definition *definition = m_type_collection->get_event_definition((e_simulation_event_type)event->m_type);
    const s_simulation_view_telemetry_data *telemetry = (const s_simulation_view_telemetry_data *)in_telemetry_data;
    s_simulation_event_requirements requirements;
    requirements = definition->gather_requirements_data(event, telemetry);
    bool has_requirements;
    has_requirements = requirements.can_be_transmitted;
    if (has_requirements != 0) {
        unsigned int reference_count;
        reference_count = requirements.reference_count;
        for (int reference_index = 0; reference_index < (int)reference_count; ++reference_index) {
            c_replication_entity_manager_view *table;
            int index;
            c_simulation_view_telemetry_provider *telemetry_provider;
            bool marked;
            unsigned char entry_flags;
            int entity_reference;
            entity_reference = event->m_entity_references[reference_index];
            if (entity_reference != -1) {
                telemetry_provider = telemetry->provider;
                if ((unsigned char)telemetry_provider->entity_is_active(entity_reference) == 0) {
                    if (requirements.reference_delays_entity_deletion) {
                        index = entity_reference & 1023;
                        marked = false;
                        table = &telemetry_provider->m_view->m_distributed_view->m_entity_view;
                        if (index >= 0 && (unsigned int)index < 1024 && table->m_entity_data[index].entity_index == entity_reference) {
                            entry_flags = table->m_entity_manager->m_entity_data[index].flags;
                            if ((entry_flags & 4) != 0) {
                                marked = _rotl(entry_flags, 32 - _replication_entity_marked_for_deletion_flag) & 1;
                            }
                        }
                        if ((unsigned int)marked != 0)
                            continue;
                    }
                    has_requirements = false;
                    break;
                }
            }
        }
    }
    if ((unsigned int)has_requirements != 0) {
        result = requirements.minimum_required_bits;
        *priority_out = simulation_calculate_event_priority(definition, event, telemetry);
    } else {
        *priority_out = 0.0f;
    }
    return result;
}

// @address 0x432f70 ?notify_outgoing_event_retired@c_simulation_event_handler@@QAAXPBVc_replication_outgoing_event@@@Z
void c_simulation_event_handler::notify_outgoing_event_retired(const c_replication_outgoing_event *event) {
    c_simulation_event_definition *event_definition = m_type_collection->get_event_definition((e_simulation_event_type)event->get_type());
    if (event_definition->reference_delays_entity_deletion()) {
        for (long reference_index = 0; reference_index < 2; ++reference_index) {
            long entity_index = event->get_entity_reference(reference_index);
            if (entity_index != -1)
                m_entity_database->event_reference_remove(entity_index, event);
        }
    }
}


void c_simulation_event_handler::send_event(e_simulation_event_type event_type, long entity_reference_count, long *entity_reference_indices,
    unsigned long send_machine_mask, long event_payload_size, const void *event_payload, long cancel_timer_milliseconds) const
{
    s_simulation_world_view_iterator iterator;
    c_simulation_view *view;
    unsigned long view_mask = 0;
    bool success = true;
    const c_simulation_world *world = m_world;
    world->iterator_begin(&iterator, 0xffffffff);
    while (world->iterator_next(&iterator, &view)) {
        if (view->established()) {
            unsigned long machine_index = view->get_machine_index();
            if (machine_index <= 15 && ((1 << machine_index) & send_machine_mask))
                view_mask |= 1 << view->get_world_view_index();
        }
    }
    if (view_mask != 0) {
        c_replication_outgoing_event *event = m_event_manager->new_outgoing_event();
        if (event) {
            c_simulation_event_definition *event_definition = m_type_collection->get_event_definition(event_type);
            event->set_type(event_type);
            event->set_cancel_timer(cancel_timer_milliseconds);
            if (entity_reference_count > 0 && entity_reference_indices[0] != -1)
                event->set_entity_reference(0, entity_reference_indices[0]);
            for (long reference_index = 1; reference_index < entity_reference_count; reference_index++) {
                if (entity_reference_indices[reference_index] != -1)
                    event->set_entity_reference(reference_index, entity_reference_indices[reference_index]);
            }
            if (event_payload_size > 0 && !event->set_payload(event_payload, event_payload_size))
                success = false;
            if (success) {
                if (event_definition->reference_delays_entity_deletion()) {
                    for (long reference_index = 0; reference_index < entity_reference_count; reference_index++) {
                        long entity_index = entity_reference_indices[reference_index];
                        if (entity_index != -1)
                            m_entity_database->event_reference_add(entity_index, event);
                    }
                }
                m_event_manager->send_event(view_mask, event);
            } else {
                m_event_manager->delete_outgoing_event(event);
            }
        }
    }
}

static __forceinline const s_simulation_event_relevance_entry *simulation_event_relevance_entry(long type)
{
    return &g_network_configuration.simulation_events[type];
}

// @address 0x45d120 ?simulation_calculate_event_priority@@YAMPAVc_simulation_event_definition@@PBVc_replication_outgoing_event@@PBUs_simulation_view_telemetry_data@@@Z
float simulation_calculate_event_priority(c_simulation_event_definition *event_definition, const c_replication_outgoing_event *event,
    const s_simulation_view_telemetry_data *telemetry_data)
{
    const s_simulation_event_relevance_entry *entry = simulation_event_relevance_entry(event->get_type());
    float relevance = entry->constant_priority;
    if (!(relevance > 0.0f)) {
        float range = entry->maximum_priority - entry->minimum_priority;
        float fraction = 0.0f;
        if (!(range <= 0.0f))
            fraction = event_definition->calculate_relevance(event, telemetry_data, entry->zero_relevance_distance);
        relevance = fraction * range + entry->minimum_priority;
    }
    if (event->get_type() == _simulation_event_type_weapon_reload && (unsigned int)*(const signed char *)event->get_payload_data() != 0) {
        relevance = relevance - 0.02f;
        if (!(relevance > 0.0f))
            relevance = 0.0f;
    }
    return relevance;
}
