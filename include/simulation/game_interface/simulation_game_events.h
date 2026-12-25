#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_EVENTS_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_EVENTS_H

#include "simulation/simulation_queue_event_types.h"

// Functions defined in tu/networkinglibxbox/simulation_game_events.cpp.

void simulation_event_build_entity_reference_indices(long object_reference_count, const long *object_reference_indices, long *reference_entity_indices_out, long reference_entity_indices_count);
void simulation_event_generate(e_simulation_event_type event_type, long object_reference_count, const long *object_reference_indices, long exclude_player_index,
	long event_payload_size, const void *event_payload, long cancel_timer_milliseconds);
void simulation_event_generate_for_simulation_queue(e_simulation_event_type event_type, long object_reference_count, const long *object_reference_indices, long event_payload_size, void *event_payload);
void simulation_event_generate_exclusive(e_simulation_event_type event_type, long object_reference_count, const long *object_reference_indices, long exclusive_player_index,
	long event_payload_size, const void *event_payload, long cancel_timer_milliseconds);
void simulation_event_generate_exclusive_list(e_simulation_event_type event_type, long object_reference_count, const long *object_reference_indices, long *exclusive_player_index_list,
	long exclusive_player_count, long event_payload_size, const void *event_payload, long cancel_timer_milliseconds);

#endif // SIMULATION_GAME_INTERFACE_SIMULATION_GAME_EVENTS_H
