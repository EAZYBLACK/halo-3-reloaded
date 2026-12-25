#ifndef SIMULATION_SIMULATION_QUEUE_ENTITIES_H
#define SIMULATION_SIMULATION_QUEUE_ENTITIES_H

#include <stddef.h>

// Functions defined in tu/networkinglibxbox/simulation_queue_entities.cpp.

struct s_simulation_entity;
struct s_simulation_queue_element;
// Queue producers and decoders share these records with the world consumer.
struct s_simulation_queue_entity_data
{
    long entity_index;
    long entity_type;
    long creation_data_size;
    void *creation_data;
    long state_data_size;
    void *state_data;
};

struct s_simulation_queue_decoded_creation_data
{
    long entity_type;
    long gamestate_index;
    long initial_update_mask;
    unsigned char creation_data_payload[1024];
    long creation_data_payload_size;
    unsigned char update_data_payload[1024];
    long update_data_payload_size;
};

struct s_simulation_queue_decoded_update_data
{
    long entity_type;
    long gamestate_index;
    unsigned long update_mask;
    unsigned char update_data_payload[1024];
    long update_data_payload_size;
};

typedef char simulation_queue_entity_data_size[(sizeof(void *) != 4 || ((sizeof(s_simulation_queue_entity_data) == 0x18) )) ? 1 : -1];
typedef char simulation_queue_decoded_creation_data_size[(sizeof(s_simulation_queue_decoded_creation_data) == 0x814) ? 1 : -1];
typedef char simulation_queue_decoded_update_data_size[(sizeof(s_simulation_queue_decoded_update_data) == 0x410) ? 1 : -1];
typedef char simulation_queue_entity_creation_data_offset[(sizeof(void *) != 4
    || ((offsetof(s_simulation_queue_entity_data, creation_data) == 0xc) )) ? 1 : -1];
typedef char simulation_queue_entity_state_data_offset[(sizeof(void *) != 4 || ((offsetof(s_simulation_queue_entity_data, state_data) == 0x14) )) ? 1 : -1];
typedef char simulation_queue_decoded_creation_payload_offset[(offsetof(s_simulation_queue_decoded_creation_data, creation_data_payload) == 0xc) ? 1 : -1];
typedef char simulation_queue_decoded_creation_size_offset[(offsetof(s_simulation_queue_decoded_creation_data, creation_data_payload_size) == 0x40c) ? 1 : -1];
typedef char simulation_queue_decoded_creation_state_offset[(offsetof(s_simulation_queue_decoded_creation_data, update_data_payload) == 0x410) ? 1 : -1];
typedef char simulation_queue_decoded_creation_state_size_offset[(offsetof(s_simulation_queue_decoded_creation_data, update_data_payload_size) == 0x810) ? 1 : -1];
typedef char simulation_queue_decoded_update_state_offset[(offsetof(s_simulation_queue_decoded_update_data, update_data_payload) == 0xc) ? 1 : -1];
typedef char simulation_queue_decoded_update_state_size_offset[(offsetof(s_simulation_queue_decoded_update_data, update_data_payload_size) == 0x40c) ? 1 : -1];

bool simulation_queue_entity_creation_allocate(s_simulation_queue_entity_data *entity_data, unsigned long initial_update_mask,
    s_simulation_queue_element **simulation_queue_element_out, long *gamestate_index_out);
void simulation_queue_entity_creation_apply(const s_simulation_queue_element *element);
bool simulation_queue_entity_update_allocate(s_simulation_queue_entity_data *entity_data, long gamestate_index,
    unsigned long update_mask, s_simulation_queue_element **simulation_queue_element_out);
void simulation_queue_entity_deletion_insert(s_simulation_entity *entity, bool force_cleanup_after_deletion);
void simulation_queue_entity_deletion_apply(struct s_simulation_queue_element const * element);
void simulation_queue_entity_promotion_insert(s_simulation_entity *entity);
void simulation_queue_entity_promotion_apply(struct s_simulation_queue_element const * _sym_p0);

extern "C" unsigned char decode_simulation_queue_update_from_buffer(unsigned char *buffer, long buffer_size, s_simulation_queue_decoded_update_data *decoded_update_data);

class c_bitstream;
extern "C" bool simulation_queue_entity_decode_header(c_bitstream *bitstream, long *entity_type, long *gamestate_index);
bool encode_simulation_queue_creation_to_buffer(unsigned char *buffer, long buffer_size, long gamestate_index,
    s_simulation_queue_entity_data *entity_data, unsigned long initial_update_mask, long *encoded_size_out);
bool encode_simulation_queue_update_to_buffer(unsigned char *buffer, long buffer_size, s_simulation_queue_entity_data *entity_data,
    long gamestate_index, unsigned long update_mask, long *encoded_size_out);
extern "C" bool decode_simulation_queue_creation_from_buffer(unsigned char *buffer, long buffer_size, s_simulation_queue_decoded_creation_data *decoded_creation_data);

#endif // SIMULATION_SIMULATION_QUEUE_ENTITIES_H
