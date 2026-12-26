#ifndef NETWORKING_REPLICATION_REPLICATION_TYPES_H
#define NETWORKING_REPLICATION_REPLICATION_TYPES_H

#include <basetsd.h>
#include <stddef.h>

class c_replication_outgoing_event;

// A client supplies either a control/entity identifier or an outgoing event.
// The scheduler forwards this payload together with the client's request type.
// Pointer-sized: the event view passes an event pointer through this slot.
struct s_replication_outgoing_request
{
    long fixed_point_priority;
    long minimum_bits_required;
    union
    {
        LONG_PTR request_identifier;
        c_replication_outgoing_event *event;
    };
    short client_index;
    short request_type;
};

typedef char replication_outgoing_request_size[(sizeof(void *) != 4 || ((sizeof(s_replication_outgoing_request) == 0x10) )) ? 1 : -1];
typedef char replication_outgoing_request_client_offset[(sizeof(void *) != 4 || ((offsetof(s_replication_outgoing_request, client_index) == 0xc) )) ? 1 : -1];
typedef char replication_outgoing_request_type_offset[(sizeof(void *) != 4 || ((offsetof(s_replication_outgoing_request, request_type) == 0xe) )) ? 1 : -1];

// Blocks passed between the replication scheduler and its clients.
struct s_replication_allocation_block
{
    short block_size;
    short block_type;
    void *block_data;
};

typedef char replication_allocation_block_size[(sizeof(void *) != 4 || ((sizeof(s_replication_allocation_block) == 8) )) ? 1 : -1];
typedef char replication_allocation_block_data_offset[(sizeof(void *) != 4 || ((offsetof(s_replication_allocation_block, block_data) == 4) )) ? 1 : -1];

// Known s_replication_allocation_block::block_type values.
enum e_network_game_memory_block_type
{
    _network_memory_block_message_outgoing_fragment = 0,
    _network_memory_block_message_incoming_fragment,
    _network_memory_block_replication_entity_status_record,
    _network_memory_block_replication_entity_update_record,
    _network_memory_block_replication_entity_packet_record,
    _network_memory_block_replication_event_header,
    _network_memory_block_replication_event_payload,
    _network_memory_block_replication_event_record,
    _network_memory_block_replication_event_packet_record,
    _network_memory_block_replication_control_motion,
    _network_memory_block_replication_control_prediction,
    _network_memory_block_forward_simulation_queue_element,
    _network_memory_block_forward_gamestate_element,
    _network_memory_block_simulation_synchronous_client_update,
    _network_memory_block_simulation_entity_creation,
    _network_memory_block_simulation_entity_state,
    _network_memory_block_simulation_event,
    _network_memory_block_simulation_queue_element,
    _network_memory_block_logic_session_array,
    _network_memory_block_logic_unsuitable_session_array,
    _network_memory_block_session_join_request,
    k_network_memory_block_count
};

// Entity creation/update metadata carried in the incoming request's 16-byte payload.
struct s_replication_entity_request_data
{
    long entity_count;
    long entity_index;
    long entity_creation_type;
    unsigned long entity_update_mask;
};

// The scheduler reserves eight allocation blocks per request. Control requests use
// the first two; event requests carry their entity references in the payload union.
struct s_replication_incoming_request
{
    long request_type;
    long entity_index;
    union
    {
        s_replication_entity_request_data request_data;
        long entity_references[2];
    };
    long block_count;
    s_replication_allocation_block blocks[8];
};

typedef char replication_request_data_size[(sizeof(s_replication_entity_request_data) == 0x10) ? 1 : -1];
typedef char replication_incoming_request_size[(sizeof(void *) != 4 || ((sizeof(s_replication_incoming_request) == 0x5c) )) ? 1 : -1];
typedef char replication_incoming_request_payload_offset[(offsetof(s_replication_incoming_request, request_data) == 8) ? 1 : -1];
typedef char replication_incoming_request_blocks_offset[(sizeof(void *) != 4 || ((offsetof(s_replication_incoming_request, blocks) == 0x1c) )) ? 1 : -1];

#endif // NETWORKING_REPLICATION_REPLICATION_TYPES_H
