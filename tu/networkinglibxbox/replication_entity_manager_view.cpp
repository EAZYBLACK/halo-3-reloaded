#if !defined(_XBOX) || defined(__clang__)
#include "main/port_diagnostics.h"
#endif
// networkinglibxbox/replication_entity_manager_view.obj: from the records 0x41a690 0x41a780 0x41a808 0x41a858 0x41aab8 0x41abe0 0x41ad88 0x41aeb0 0x41b030 0x41b070 0x41b1d8 0x41b448 0x41b5f8 0x41b6e8 0x41b9c0 0x41bac8
// @flags /TP /O2 /Oc
#include "networking/network_time_access.h"
#include "networking/simulation/simulation_entity_definition_types.h"
#include "networking/delivery/network_delivery_types.h"
#include "networking/replication/replication_entity_view_state_types.h"
#include "networking/replication/replication_entity_manager.h"
#include "networking/replication/replication_entity_manager_view.h"
#include "networking/simulation/simulation_entity_database.h"
#include "simulation/simulation_globals.h"
#include <string.h>
#include <stddef.h>
#include "networking/simulation/simulation_view_telemetry.h"
#include "cseries/cseries.h"
#include "networking/network_memory.h"
#include "networking/replication/replication_encoding.h"
#include "simulation/simulation_priority.h"
#include "networking/replication/replication_types.h"
#include "memory/bitstream.h"
#include "cseries/crt_xdk.h"
#include "memory/tls_globals.h"
#include "game/allocator_types.h"
#include "simulation/simulation_queue_types.h"
#include "networking/network_time_types.h"
#include "networking/replication/replication_motion.h"
#include "simulation/simulation_world_types.h"
#include "networking/network_memory_types.h"
#include "networking/simulation/simulation_entity_database_operations.h"
#include "networking/simulation/simulation_accessors.h"
struct s_replication_entity_manager_view_outgoing_database;
// @address 0x420db8 ?notify_mark_entity_for_deletion@c_simulation_entity_database@@QAAXJ_N@Z
// @address 0x420f38 ?entity_delete_internal@c_simulation_entity_database@@AAAXJ@Z
// @address 0x42d2f8 ?acknowledge_entity_deletion@c_replication_entity_manager@@AAAXJJ@Z
// @address 0x431198 ?reset@c_replication_entity_manager_view@@QAAXXZ
// @address 0x4325d0 ?set_state@c_replication_entity_manager_view@@AAAXJW4e_replication_entity_view_state@@@Z
// @address 0x594bc8 ?allocate@c_rockall_heap@@QAAPAXJ@Z
// @address 0x5a4760 memset
// @address 0x90608 GetTickCount



class c_replication_entity_update_record {
public:
    long entity_index;
    unsigned long update_mask;
    c_replication_entity_update_record *entity_next;
    c_replication_entity_update_record *packet_next;
    __forceinline c_replication_entity_update_record() : entity_next(0), packet_next(0) {}
    __forceinline static void *operator new(size_t size) {
        return network_shared_memory_globals.heap->allocate(size);
    }
};
struct c_replication_entity_packet_record {
    long m_packet_sequence_number;
    void *m_status_list;
    c_replication_entity_update_record *m_update_list;
    c_replication_entity_packet_record *m_packet_next;
    __forceinline c_replication_entity_packet_record() : m_packet_sequence_number(-1), m_status_list(0), m_update_list(0), m_packet_next(0) {}
    __forceinline static void *operator new(size_t size) { return network_shared_memory_globals.heap->allocate(size); }
};
// values of c_replication_entity_status_record::type
enum e_replication_entity_status_type
{
    _replication_entity_status_type_unknown = 0,
    _replication_entity_status_type_creation,
    _replication_entity_status_type_deletion
};

struct c_replication_entity_status_record {
    long entity_index;
    long type;
    c_replication_entity_status_record *packet_next;
    __forceinline c_replication_entity_status_record() : type(_replication_entity_status_type_unknown), packet_next(0) {}
    __forceinline static void *operator new(size_t size) { return network_shared_memory_globals.heap->allocate(size); }
};
enum e_replication_entity_request_type
{
    _replication_entity_packet_code_done = 0,
    _replication_entity_packet_code_creation,
    _replication_entity_packet_code_deletion,
    _replication_entity_packet_code_update,
    k_replication_entity_packet_code_count
};
static __forceinline void unlink_entity_update(c_replication_entity_packet_record *packets,
    c_replication_entity_packet_record *packet, long entity_index, c_replication_entity_update_record *update)
{
    for (c_replication_entity_packet_record *p = packets; p && p != packet; ) {
        c_replication_entity_update_record *u = p->m_update_list;
        p = p->m_packet_next;
        for (; u; u = u->packet_next) {
            if (u->entity_index == entity_index && u->entity_next == update) {
                u->entity_next = update->entity_next;
                return;
            }
        }
    }
}

static __forceinline bool encode_entity_update(c_simulation_entity_database *database, long index, unsigned long mask, const
    s_simulation_view_telemetry_data *context, c_bitstream *packet, long leave, unsigned long *written) {
        c_simulation_entity_database *data = database;
        s_simulation_entity *entity = &data->m_entity_data[index & 1023];
        bool force = true;
        c_simulation_entity_definition *definition = data->get_entity_definition(entity->entity_type);
        *written = 0;
        return definition->entity_update_encode(false, mask, written, entity->state_data_size, entity->state_data, context, packet, leave, force);
    }

class c_replication_entity_manager;
class c_replication_entity_manager_view;
__forceinline void c_replication_entity_manager::notify_delete_remote_entity(
    long entity_index, bool deletion_from_entity_collision)
{
    s_replication_entity_data *entity = get_entity(entity_index);
    entity->flags |= FLAG(_replication_entity_marked_for_deletion_flag);
    entity->deletion_mask = 0;
    m_client->notify_mark_entity_for_deletion(entity_index, deletion_from_entity_collision);
    m_client->entity_delete_internal(entity_index);
    entity->flags &= ~FLAG(_replication_entity_allocated_flag);
}
__forceinline void c_replication_entity_manager::process_creation(long entity_index,
    long entity_type, unsigned long initial_update_mask, long block_count, s_replication_allocation_block *blocks)
{
    s_replication_entity_data *entity = get_entity(entity_index);
    entity->flags = FLAG(_replication_entity_allocated_flag);
    entity->seed = (unsigned char)((unsigned long)entity_index >> 28);
    entity->deletion_mask = 0;
    m_client->process_creation(entity_index, entity_type, initial_update_mask, block_count, blocks);
}

__forceinline s_replication_entity_view_data *c_replication_entity_manager_view::get_entity(long entity_index) { return &m_entity_data[entity_index & 0x3ff]; }
__forceinline void c_replication_entity_manager_view::set_pending_update(unsigned long index, bool enabled) {
    unsigned long word_index = index >> 6;
    unsigned long bit_index = index & 63;
    if (enabled) m_valid_entity_mask[word_index] |= (unsigned __int64)1 << bit_index;
    else m_valid_entity_mask[word_index] &= ~((unsigned __int64)1 << bit_index);
}
__forceinline void c_replication_entity_manager_view::push_status_record(long entity_index, long type) {
    c_replication_entity_status_record *record = new c_replication_entity_status_record;
    if (record) {
        record->packet_next = (c_replication_entity_status_record *)m_outgoing_packet->m_status_list;
        m_outgoing_packet->m_status_list = record;
        record->entity_index = entity_index;
        record->type = type;
    } else {
        m_fatal_error = true;
    }
}

// @address 0x431198 ?reset@c_replication_entity_manager_view@@QAAXXZ
void c_replication_entity_manager_view::reset()
{
    while (m_packet_list != 0) {
        notify_packet_retired(m_packet_list->m_packet_sequence_number, false);
    }
    for (long index = 0; index < 1024; index++) {
        if (m_entity_data[index].state != _replication_entity_view_state_none) {
            long entity_index = m_entity_data[index].entity_index;
            s_replication_entity_data *entity = m_entity_manager->get_entity(entity_index);
            if (entity->deletion_mask & (1 << m_view_index)) {
                entity->deletion_mask &= ~(1 << m_view_index);
                m_entity_manager->acknowledge_entity_deletion(m_view_index, entity_index);
            }
            m_entity_data[index].state = _replication_entity_view_state_none;
            m_entity_data[index].entity_index = -1;
            m_entity_data[index].flags.clear();
        }
    }
    memset(m_valid_entity_mask, 0, sizeof(m_valid_entity_mask));
    m_statistics.creations_pending = 0;
    m_statistics.creations_sent = 0;
    m_statistics.updates_pending = 0;
    m_statistics.updates_sent = 0;
}

// @address 0x431288 ?set_entity_dirty@c_replication_entity_manager_view@@QAAXJK@Z
void c_replication_entity_manager_view::set_entity_dirty(long entity_index, unsigned long update_mask)
{
    s_replication_entity_view_data *view_data = get_entity(entity_index);
    s_replication_entity_data *entity_data = m_entity_manager->get_entity(entity_index);
    if (view_data->state == _replication_entity_view_state_active && !(entity_data->deletion_mask & (1 << m_view_index)) && view_data->update_mask == 0) {
        ++m_statistics.updates_pending;
        unsigned long absolute_index = entity_index & 0x3ff;
        set_pending_update(absolute_index, true);
    }
    view_data->update_mask |= update_mask;
}

// @address 0x431310 ?has_data_to_transmit@c_replication_entity_manager_view@@UAA_NXZ
bool c_replication_entity_manager_view::has_data_to_transmit()
{
    bool has_data = false;
    if (m_replicating) {
        has_data |= m_statistics.updates_pending != 0;
        has_data |= m_statistics.creations_pending != 0;
        has_data |= m_statistics.deletions_pending != 0;
    }
    return has_data;
}

// @address 0x431b38 ?write_terminator_to_packet@c_replication_entity_manager_view@@UAAXJPAVc_bitstream@@@Z
void c_replication_entity_manager_view::write_terminator_to_packet(long packet_sequence_number, c_bitstream *packet)
{
    packet->write_integer("code", 0, 3);
    packet_entity_count = 0;
}

// @address 0x4315c0 ?write_to_packet@c_replication_entity_manager_view@@UAAXJJPBXJPAVc_bitstream@@J@Z
void c_replication_entity_manager_view::write_to_packet(
    LONG_PTR request_identifier, long request_type, const void *telemetry_data, long packet_sequence_number, c_bitstream *packet, long must_leave_space_bits)
{
    if (!m_outgoing_packet) {
        c_replication_entity_packet_record *new_packet = new c_replication_entity_packet_record;
        m_outgoing_packet = new_packet;
        if (new_packet) {
            m_outgoing_packet->m_packet_sequence_number = packet_sequence_number;
            m_outgoing_packet->m_status_list = 0;
            m_outgoing_packet->m_update_list = 0;
            m_outgoing_packet->m_packet_next = 0;
            c_replication_entity_packet_record **tail = &m_packet_list;
            if (*tail) {
                do {
                    tail = &(*tail)->m_packet_next;
                } while (*tail);
            }
            *tail = m_outgoing_packet;
        } else {
            m_fatal_error = true;
        }
    }
    if (!m_fatal_error) {
        if (request_type != _replication_entity_packet_code_creation) {
            if (request_type != _replication_entity_packet_code_deletion) {
                write_update_to_packet((long)request_identifier, telemetry_data, packet, must_leave_space_bits);
                return;
            }
            write_deletion_to_packet((long)request_identifier, telemetry_data, packet, must_leave_space_bits);
            return;
        }
        write_creation_to_packet((long)request_identifier, telemetry_data, packet, must_leave_space_bits);
    }
}


// @address 0x4316e8 ?write_creation_to_packet@c_replication_entity_manager_view@@AAA_NJPBXPAVc_bitstream@@J@Z
bool c_replication_entity_manager_view::write_creation_to_packet(
    // match: 0x4316e8: pointer __restrict qualifier prevents alias reload
    long request_identifier, const void * telemetry_data, c_bitstream *__restrict packet, long must_leave_space_bits)
{
    bool success = false;
    unsigned long written_mask = 0;
    long entity_index = m_entity_data[request_identifier].entity_index;
    packet->push_position();
    packet->write_integer("code", 1, 3);
    packet->write_integer("entity-index", entity_index & 0x3ff, 10);
    packet->write_value_internal((unsigned long)entity_index >> 28, 4);
    if (m_entity_manager->get_client()->write_creation_to_packet(entity_index, m_entity_data[request_identifier].update_mask, (const s_simulation_view_telemetry_data
        *)telemetry_data, packet, must_leave_space_bits, &written_mask)
        && packet->get_space_left_in_bits() >= must_leave_space_bits) {
        packet->pop_position(false);
        c_replication_entity_status_record *record = new c_replication_entity_status_record;
        unsigned long entity_slot = entity_index & 0x3ff;
        if (record) {
            record->packet_next = (c_replication_entity_status_record *)m_outgoing_packet->m_status_list;
            m_outgoing_packet->m_status_list = record;
            record->entity_index = entity_index;
            record->type = _replication_entity_status_type_creation;
        } else {
            m_fatal_error = true;
        }
        m_entity_data[entity_slot].flags.set(_replication_entity_view_data_entity_creation_sent_flag, true);
        set_state(entity_index, _replication_entity_view_state_replicating);
        if (written_mask)
            record_entity_update(entity_index, written_mask);
        success = true;
    } else {
        packet->pop_position(true);
    }
    return success;
}

// @address 0x431890 ?write_deletion_to_packet@c_replication_entity_manager_view@@AAA_NJPBXPAVc_bitstream@@J@Z
// match: 0x431890: pointer __restrict qualifier prevents alias reload
bool c_replication_entity_manager_view::write_deletion_to_packet(long request_identifier, const void *telemetry_data, c_bitstream * __restrict packet, long must_leave_space_bits)
{
    bool success = false;
    long entity_index = m_entity_data[request_identifier].entity_index;
    packet->push_position();
    packet->write_integer("code", 2, 3);
    packet->write_integer("entity-index", entity_index & 0x3ff, 10);
    packet->write_value_internal((unsigned long)entity_index >> 28, 4);
    if (packet->get_space_left_in_bits() >= must_leave_space_bits) {
        packet->pop_position(false);
        push_status_record(entity_index, _replication_entity_status_type_deletion);
        set_state(entity_index, _replication_entity_view_state_deleting);
        success = true;
    } else packet->pop_position(true);
    return success;
}

// @address 0x4319b8 ?write_update_to_packet@c_replication_entity_manager_view@@AAA_NJPBXPAVc_bitstream@@J@Z
bool c_replication_entity_manager_view::write_update_to_packet(long request_identifier, const void *telemetry_data, c_bitstream *packet, long must_leave_space_bits)
{
    bool success = false;
    bool wrote = false;
    unsigned long written_mask = 0;
    long entity_index = m_entity_data[request_identifier].entity_index;
    packet->push_position();
    packet->write_integer("code", 3, 3);
    packet->write_integer("entity-index", entity_index & 0x3ff, 10);
    packet->write_value_internal((unsigned long)entity_index >> 28, 4);
    bool update = encode_entity_update(m_entity_manager->get_client(), 
                          entity_index, m_entity_data[request_identifier].update_mask, (const s_simulation_view_telemetry_data *)telemetry_data, packet, must_leave_space_bits,
                              &written_mask);
    wrote = update && written_mask != 0;
    if (wrote && packet->get_space_left_in_bits() >= must_leave_space_bits) {
        packet->pop_position(false);
        record_entity_update(entity_index, written_mask);
        success = true;
    } else packet->pop_position(true);
    return success;
}


// @address 0x431b78 ?record_entity_update@c_replication_entity_manager_view@@AAAXJK@Z
void c_replication_entity_manager_view::record_entity_update(long entity_index, unsigned long update_mask_written)
{
    c_replication_entity_update_record *record = new c_replication_entity_update_record;
    unsigned long absolute_index = entity_index & 0x3ff;
    if (record) {
        record->packet_next = m_outgoing_packet->m_update_list;
        m_outgoing_packet->m_update_list = record;
        c_replication_entity_update_record *previous_record = 0;
        c_replication_entity_packet_record *packet = m_packet_list;
        while (packet) {
            c_replication_entity_update_record *update = packet->m_update_list;
            while (update) {
                if (update->entity_index == entity_index) {
                    previous_record = update;
                    break;
                } else {
                    update = update->packet_next;
                }
            }
            packet = packet->m_packet_next;
        }
        if (previous_record)
            previous_record->entity_next = record;
        record->entity_index = entity_index;
        record->update_mask = update_mask_written;
        record->entity_next = 0;
    } else {
        m_fatal_error = true;
    }
    m_entity_data[absolute_index].update_mask &= ~update_mask_written;
#if !defined(_XBOX) || defined(__clang__)
    if (port_diag_enabled()) {
        const unsigned prior = m_entity_data[absolute_index].update_timestamp;
        const unsigned interval = prior ? (unsigned)network_time_get() - prior : 0;
        if (prior && interval < 0x80000000u) PD_MAX(PM_REPLICATION_MAX_MS, interval);
        PD_EVENT(PD_ENTITY, absolute_index, update_mask_written, prior ? (int)interval : -1, m_fatal_error);
    }
#endif
    m_entity_data[absolute_index].update_timestamp = network_time_get();
    if (m_entity_data[absolute_index].state == _replication_entity_view_state_active && m_entity_data[absolute_index].update_mask == 0) {
        --m_statistics.updates_pending;
        set_pending_update(absolute_index, false);
    }
}

struct s_game_state;

static __forceinline void replication_entity_manager_view_process_update(c_replication_entity_manager *manager, long entity_index,
    unsigned long update_mask, long block_count, s_replication_allocation_block *blocks)
{
    s_simulation_entity *entity = &manager->get_client()->m_entity_data[entity_index & 1023];
    memcpy(entity->state_data, blocks[0].block_data, entity->state_data_size);
    simulation_get_world()->simulation_queue_enqueue((s_simulation_queue_element *)*(void **)blocks[1].block_data);
    ::network_heap_free_block(blocks[1].block_data);
    memset(&blocks[1], 0, sizeof(s_replication_allocation_block));
}
// @address 0x431ce0 ?read_from_packet@c_replication_entity_manager_view@@UAA?AW4e_network_read_result@@JPAVc_bitstream@@JPAUs_replication_incoming_request@@PAJ@Z
e_network_read_result c_replication_entity_manager_view::read_from_packet(
    long packet_sequence_number, c_bitstream *packet, long maximum_number_of_requests, s_replication_incoming_request *requests, long *out_number_of_requests)
{
    e_network_read_result result = _network_read_result_ok;
    long count = 0;
    if (m_fatal_error) result = _network_read_result_discard;
    while (result == _network_read_result_ok) {
        unsigned long code = packet->read_integer("code", 3);
        long entity_count;
        if (code < k_replication_entity_packet_code_count) entity_count = code != _replication_entity_packet_code_done;
        else result = _network_read_result_corrupt;
        if (result == _network_read_result_ok && count >= maximum_number_of_requests && entity_count > 0)
            result = _network_read_result_corrupt;
        if (result != _network_read_result_ok || !entity_count) break;
        s_replication_entity_request_data data;
        memset(&data, 0, sizeof(data));
        long block_count = 0;
        s_replication_allocation_block blocks[8];
        data.entity_count = entity_count;
        unsigned long low = packet->read_integer("absolute-index", 10);
        unsigned long high = packet->read_integer("seed", 4);
        long entity_index = (high << 28) | low;
        data.entity_index = entity_index;
        long absolute_index = entity_index & 1023;
        switch (code) {
        case _replication_entity_packet_code_creation:
            result = m_entity_manager->get_client()->c_simulation_entity_database::read_creation_from_packet(
                entity_index, &data.entity_creation_type, &data.entity_update_mask, 8, &block_count, blocks, packet);
            break;
        case _replication_entity_packet_code_deletion:
            break;
        case _replication_entity_packet_code_update: {
            if (m_entity_data[absolute_index].entity_index == entity_index && (unsigned short)m_entity_data[absolute_index].state == _replication_entity_view_state_active) {
                result = m_entity_manager->get_client()->c_simulation_entity_database::read_update_from_packet(
                    entity_index, &data.entity_update_mask, 8, &block_count, blocks, packet);
            } else result = _network_read_result_discard;
            break;
        }
        default:
            result = _network_read_result_corrupt;
            break;
        }
        if (result == _network_read_result_ok) {
            s_replication_incoming_request *request = &requests[count++];
            request->request_type = code;
            request->entity_index = data.entity_index;
            memcpy(&request->request_data, &data, sizeof(data));
            request->block_count = block_count;
            memcpy(request->blocks, blocks, sizeof(blocks));

        } else {
            for (long i = 0; i < block_count; ++i) {
                s_replication_allocation_block *block = &blocks[i];
                if (block->block_data) {
                    if (!packet->read_only_for_consistency()) {
                        switch (block->block_type) {
                        case _network_memory_block_forward_simulation_queue_element:
                            simulation_get_world()->simulation_queue_free(*(s_simulation_queue_element **)block->block_data);
                            break;
                        case _network_memory_block_forward_gamestate_element:
                            datum_delete(tls_simulation_gamestate_entity_data(), *(long *)block->block_data);
                            break;
                        }
                    }
                    ::network_heap_free_block(block->block_data);
                    block->block_data = 0;
                }
            }
        }
    }
    *out_number_of_requests = count;
    return result;
}

// @address 0x431f50 ?process_incoming_request@c_replication_entity_manager_view@@UAAXPAUs_replication_incoming_request@@@Z
void c_replication_entity_manager_view::process_incoming_request(s_replication_incoming_request *replication_incoming_request)
{
    s_replication_incoming_request *r = replication_incoming_request;
    s_replication_entity_request_data *data = &r->request_data;
    long index = r->entity_index;
    long absolute = index & 1023;
    switch (r->request_type) {
    case _replication_entity_packet_code_creation: {
        bool success = true;
        if (!handle_incoming_creation(data->entity_index, data->entity_creation_type, r->blocks)) {
            success = false;
        }
        if (success) {
            m_entity_manager->process_creation(
                index, data->entity_creation_type, data->entity_update_mask, r->block_count, r->blocks);
            set_state(data->entity_index, _replication_entity_view_state_active);
        }
        break;
    }
    case _replication_entity_packet_code_deletion:
        if (m_entity_data[absolute].state != _replication_entity_view_state_none
            && m_entity_data[absolute].entity_index == index
            && m_entity_data[absolute].state == _replication_entity_view_state_active) {
            set_state(index, _replication_entity_view_state_none);
            m_entity_manager->notify_delete_remote_entity(index, false);
        }
        break;
    case _replication_entity_packet_code_update: {
        replication_entity_manager_view_process_update(m_entity_manager, index, data->entity_update_mask, r->block_count, r->blocks);
        break;
    }
    // match: 0x431f50: unreachable hint omits dead branch check
    default: __assume(0);
    }
}

// @address 0x432100 ?handle_incoming_creation@c_replication_entity_manager_view@@AAA_NJJPBUs_replication_allocation_block@@@Z
bool c_replication_entity_manager_view::handle_incoming_creation(long entity_index, long entity_type, const s_replication_allocation_block *blocks)
{
    bool result = false;
    unsigned long absolute_index = entity_index & 0x3ff;
    if (m_entity_data[absolute_index].state != _replication_entity_view_state_none) {
        long existing_entity_index = m_entity_data[absolute_index].entity_index;
        bool replace = true;
        unsigned char seed = (unsigned char)((unsigned long)entity_index >> 28);
        unsigned char existing_seed = (unsigned char)((unsigned long)existing_entity_index >> 28);
        long seed_delta = 16 + seed - existing_seed;
        if (seed_delta > 16 / 2)
            seed_delta -= 16;
        if (seed_delta < 0 || seed_delta >= 16 / 4) {
            if (seed_delta > -16 / 4)
                replace = false;
        }
        if (replace) {
            set_state(existing_entity_index, _replication_entity_view_state_none);
            m_entity_manager->notify_delete_remote_entity(existing_entity_index, true);
            result = true;
        }
    } else {
        result = true;
    }
    return result;
}

// @address 0x4324c8 ?mark_entity_for_deletion@c_replication_entity_manager_view@@QAAXJ@Z
void c_replication_entity_manager_view::mark_entity_for_deletion(long entity_index)
{
    s_replication_entity_data *entity_data = m_entity_manager->get_entity(entity_index);
    unsigned long absolute_index = entity_index & 0x3ff;
    s_replication_entity_view_data *view_data = &m_entity_data[absolute_index];
    if (view_data->state == _replication_entity_view_state_ready && !view_data->creation_sent()) {
        set_state(entity_index, _replication_entity_view_state_none);
        ++m_statistics.deletions_sent;
    } else {
        if (view_data->state == _replication_entity_view_state_ready)
            set_state(entity_index, _replication_entity_view_state_active);
        entity_data->deletion_mask |= 1 << m_view_index;
        if (view_data->state == _replication_entity_view_state_active) {
            if (view_data->update_mask != 0) {
                --m_statistics.updates_pending;
                set_pending_update(absolute_index, false);
            }
            ++m_statistics.deletions_pending;
            set_pending_update(absolute_index, true);
        }
    }
}

void c_replication_entity_manager_view::set_state(long entity_index, e_replication_entity_view_state state)
{
    c_replication_entity_manager_view *manager = this;
    unsigned long index = entity_index & 0x3ff;
    s_replication_entity_view_data *entry = &manager->m_entity_data[index];
    long old_state = manager->m_entity_data[index].state;
    if (state == old_state)
        return;
    s_replication_entity_data *element = &manager->m_entity_manager->m_entity_data[index];
    if (old_state == _replication_entity_view_state_ready) {
        manager->m_statistics.creations_pending--;
        { unsigned long word_index = index >> 6; unsigned long bit_index = index & 63; manager->m_valid_entity_mask[word_index] &= ~((unsigned __int64)1 <<
            bit_index); }
    } else if (old_state == _replication_entity_view_state_active) {
        if (element->deletion_mask & (1 << manager->m_view_index)) {
            manager->m_statistics.deletions_pending--;
            { unsigned long word_index = index >> 6; unsigned long bit_index = index & 63; manager->m_valid_entity_mask[word_index] &= ~((unsigned __int64)1
                << bit_index); }
        } else if (manager->m_entity_data[index].update_mask) {
            manager->m_statistics.updates_pending--;
            { unsigned long word_index = index >> 6; unsigned long bit_index = index & 63; manager->m_valid_entity_mask[word_index] &= ~((unsigned __int64)1
                << bit_index); }
        }
    }
    if (state == _replication_entity_view_state_ready) {
        manager->m_statistics.creations_pending++;
        { unsigned long word_index = index >> 6; unsigned long bit_index = index & 63; manager->m_valid_entity_mask[word_index] |= (unsigned __int64)1 <<
            bit_index; }
    } else if (state == _replication_entity_view_state_active) {
        if (element->deletion_mask & (1 << manager->m_view_index)) {
            manager->m_statistics.deletions_pending++;
            { unsigned long word_index = index >> 6; unsigned long bit_index = index & 63; manager->m_valid_entity_mask[word_index] |= (unsigned __int64)1 <<
                bit_index; }
        } else if (manager->m_entity_data[index].update_mask) {
            manager->m_statistics.updates_pending++;
            { unsigned long word_index = index >> 6; unsigned long bit_index = index & 63; manager->m_valid_entity_mask[word_index] |= (unsigned __int64)1 <<
                bit_index; }
        }
    }
    if (state == _replication_entity_view_state_none) {
        entry->entity_index = -1;
        entry->flags.clear();
    } else if (manager->m_entity_data[index].state.get() == _replication_entity_view_state_none) {
        manager->m_entity_data[index].entity_index = entity_index;
        manager->m_entity_data[index].update_mask = 0;
        manager->m_entity_data[index].update_timestamp = 0;
    }
    manager->m_entity_data[index].state = state;
}

void c_replication_entity_manager_view::notify_packet_acknowledged(long outgoing_packet_sequence_number)
{
}

// @address 0x4321f0 ?notify_packet_retired@c_replication_entity_manager_view@@UAAXJ_N@Z
void c_replication_entity_manager_view::notify_packet_retired(long outgoing_packet_sequence_number, bool delivered)
{
    c_replication_entity_packet_record **prev = &m_packet_list;
    c_replication_entity_packet_record *packet = *prev;
    while (packet) {
        if (packet->m_packet_sequence_number == outgoing_packet_sequence_number)
            break;
        prev = &packet->m_packet_next;
        packet = *prev;
    }
    if (!packet)
        return;
    for (c_replication_entity_update_record *update = packet->m_update_list; update; ) {
        c_replication_entity_update_record *next_update = update->packet_next;
        long entity_index = update->entity_index;
        unsigned long absolute_index = entity_index & 0x3ff;
        s_replication_entity_data *entity = m_entity_manager->get_entity(entity_index);
        if (!delivered) {
            unsigned long remaining_mask = update->update_mask;
            for (c_replication_entity_packet_record *later = packet->m_packet_next; later; later = later->m_packet_next) {
                for (c_replication_entity_update_record *u = later->m_update_list; u; u = u->packet_next) {
                    if (u->entity_index == entity_index)
                        remaining_mask &= ~u->update_mask;
                }
            }
            if (remaining_mask != 0
                && m_entity_data[absolute_index].update_mask == 0
                && m_entity_data[absolute_index].state == _replication_entity_view_state_active
                && ((1 << m_view_index) & entity->deletion_mask) == 0) {
                ++m_statistics.updates_pending;
                set_pending_update(absolute_index, true);
            }
            m_entity_data[absolute_index].update_mask = remaining_mask | m_entity_data[absolute_index].update_mask;
        } else {
            ++m_statistics.updates_sent;
        }
        unlink_entity_update(m_packet_list, packet, entity_index, update);
        ::network_heap_free_block(update);
        update = next_update;
    }
    for (c_replication_entity_status_record *status = (c_replication_entity_status_record *)packet->m_status_list; status; ) {
        c_replication_entity_status_record *next_status = status->packet_next;
        long status_type = status->type;
        long status_entity_index = status->entity_index;
        s_replication_entity_data *status_entity = m_entity_manager->get_entity(status_entity_index);
        if (status_type == _replication_entity_status_type_creation) {
            if (!delivered) {
                if (((1 << m_view_index) & status_entity->deletion_mask) != 0)
                    set_state(status_entity_index, _replication_entity_view_state_active);
                else
                    set_state(status_entity_index, _replication_entity_view_state_ready);
            } else {
                set_state(status_entity_index, _replication_entity_view_state_active);
                ++m_statistics.creations_sent;
            }
        } else if (!delivered) {
            set_state(status_entity_index, _replication_entity_view_state_active);
        } else {
            set_state(status_entity_index, _replication_entity_view_state_none);
            status_entity->deletion_mask &= ~(1 << m_view_index);
            m_entity_manager->acknowledge_entity_deletion(m_view_index, status_entity_index);
            ++m_statistics.deletions_sent;
        }
        ::network_heap_free_block(status);
        status = next_status;
    }
    *prev = packet->m_packet_next;
    ::network_heap_free_block(packet);
}

static __forceinline bool replication_entity_manager_view_deletion_requirements(const s_simulation_entity *entity, long *priority)
{
    bool result = false;
    if (entity->event_reference_count > 0) *priority = 0;
    else { result = true; *priority = 0xd999; }
    return result;
}
static __forceinline long replication_entity_manager_view_update_requirements(const s_simulation_entity *entity,
    c_simulation_entity_definition *definition, unsigned long update_mask, unsigned long last_update_time,
    const s_simulation_view_telemetry_data *telemetry, long *priority)
{
    s_entity_update_data update;
    long size = -1;
    if (telemetry->joining) {
        *priority = 0;
    } else {
        update.update_mask = update_mask;
        update.update_timestamp = last_update_time;
        update.telemetry = telemetry;
        size = definition->update_minimum_required_bits(entity, &update);
        *priority = (long)(simulation_calculate_entity_update_priority(entity, &update, 0, 0) * 65536.0f);
    }
    return size;
}
static __forceinline void replication_entity_manager_view_initialize_request(
    s_replication_outgoing_request *request, long absolute_index, long request_type, long view_index)
{
    request->request_identifier = absolute_index;
    request->request_type = (e_replication_entity_request_type)request_type;
    request->client_index = (short)view_index;
}
static __forceinline unsigned __int64 replication_entity_manager_view_pending_bit(unsigned __int64 pending)
{
    return pending & 1;
}
// @address 0x431360 ?build_outgoing_requests@c_replication_entity_manager_view@@UAAJPBXJPAUs_replication_outgoing_request@@@Z
long c_replication_entity_manager_view::build_outgoing_requests(const void *telemetry_data, long maximum_number_of_requests, s_replication_outgoing_request *requests)
{
    long view_mask = 1 << m_view_index;
    long count = 0;
    if (m_replicating) {
        long absolute_index = 0;
        do {
            unsigned __int64 pending = m_valid_entity_mask[(unsigned long)absolute_index >> 6];
            if (pending == 0) absolute_index += 64;
            else {
                unsigned long bit = 0;
                s_replication_outgoing_request *request = &requests[count];
                do {
                    const unsigned __int64 &pending_bit = pending & 1;
                    if (pending_bit != 0) {
                        if (count >= maximum_number_of_requests) return count;
                        const long &state_word = m_entity_data[absolute_index].state;
                        // match: 0x431360: const reference binding preserves temporary lifetime
                        const unsigned long &state_value = (unsigned short)state_word;
                        if (state_value == _replication_entity_view_state_active) {
                            long entity_index = m_entity_data[absolute_index].entity_index;
                            long entity_slot = entity_index & 1023;
                            if (m_entity_manager->m_entity_data[entity_slot].deletion_mask & view_mask) {
                                replication_entity_manager_view_initialize_request(
                                    request, absolute_index, _replication_entity_packet_code_deletion, m_client_index);
                                c_simulation_entity_database *database =
                                    (c_simulation_entity_database *)m_entity_manager->get_client();
                                if (replication_entity_manager_view_deletion_requirements(
                                        &database->m_entity_data[entity_slot], &request->fixed_point_priority)) {
                                    request->minimum_bits_required = 17;
                                    ++count; ++request;
                                }
                            } else {
                                replication_entity_manager_view_initialize_request(
                                    request, absolute_index, _replication_entity_packet_code_update, m_client_index);
                                c_simulation_entity_database *update_database =
                                    (c_simulation_entity_database *)m_entity_manager->get_client();
                                const s_simulation_entity *update_entity = &update_database->m_entity_data[entity_slot];
                                c_simulation_entity_definition *const update_definition = update_database->get_entity_definition(update_entity->entity_type);
                                long size = replication_entity_manager_view_update_requirements(update_entity, update_definition,
                                    m_entity_data[absolute_index].update_mask, m_entity_data[absolute_index].update_timestamp,
                                    (const s_simulation_view_telemetry_data *)telemetry_data, &request->fixed_point_priority);
                                if (size != -1) {
                                    request->minimum_bits_required = size + 17;
                                    ++count; ++request;
                                }
                            }
                        } else {
                            long creation_entity_index = m_entity_data[absolute_index].entity_index;
                            replication_entity_manager_view_initialize_request(
                                request, absolute_index, _replication_entity_packet_code_creation, m_client_index);
                            long size = m_entity_manager->get_client()->c_simulation_entity_database::calculate_creation_requirements(
                                creation_entity_index, m_entity_data[absolute_index].update_mask, telemetry_data, &request->fixed_point_priority);
                            if (size != -1) {
                                request->minimum_bits_required = size + 17;
                                ++count; ++request;
                            }
                        }
                    }
                    ++bit; ++absolute_index;
                    pending >>= 1;
                } while (bit < 64);
            }
        } while (absolute_index < 1024);
    }
    return count;
}
