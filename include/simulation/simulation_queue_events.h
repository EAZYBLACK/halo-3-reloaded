#ifndef SIMULATION_SIMULATION_QUEUE_EVENTS_H
#define SIMULATION_SIMULATION_QUEUE_EVENTS_H

// Functions defined in tu/networkinglibxbox/simulation_queue_events.cpp.

#include "simulation/simulation_queue_event_types.h"

bool decode_event_from_buffer(unsigned char *buffer, long buffer_size, s_simulation_queue_decoded_event_data *decoded_event_data);
extern "C" void simulation_queue_event_insert(long event_type, long reference_count, const long *entity_reference_indices, long payload_size, void *payload);
extern "C" bool encode_event_to_buffer(unsigned char *buffer, long buffer_size, long *encoded_size_bytes_out,
    e_simulation_event_type event_type, long reference_count, long *gamestate_indices, void *event_payload, long payload_size);

#endif // SIMULATION_SIMULATION_QUEUE_EVENTS_H
