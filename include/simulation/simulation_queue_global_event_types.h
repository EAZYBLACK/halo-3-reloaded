#ifndef SIMULATION_SIMULATION_QUEUE_GLOBAL_EVENT_TYPES_H
#define SIMULATION_SIMULATION_QUEUE_GLOBAL_EVENT_TYPES_H

enum e_simulation_queue_game_global_event_type
{
    k_simulation_queue_game_global_event_type_none = -1,

    _simulation_queue_game_global_event_type_claim_authority_gameworld = 0,
    _simulation_queue_game_global_event_type_game_simulation_server,
    _simulation_queue_game_global_event_type_game_finish,
    _simulation_queue_game_global_event_type_revert_map,
    _simulation_queue_game_global_event_type_reset_map,
    _simulation_queue_game_global_event_type_save_and_quit,
    _simulation_queue_game_global_event_type_simulation_reset_complete,
    _simulation_queue_game_global_event_type_simulation_reset_initiate,
    _simulation_queue_game_global_event_type_simulation_going_active,

    k_simulation_queue_game_global_event_type_count
};

#endif // SIMULATION_SIMULATION_QUEUE_GLOBAL_EVENT_TYPES_H
