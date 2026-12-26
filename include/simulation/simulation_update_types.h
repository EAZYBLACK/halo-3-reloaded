#ifndef SIMULATION_SIMULATION_UPDATE_TYPES_H
#define SIMULATION_SIMULATION_UPDATE_TYPES_H

#include <stddef.h>
#include "simulation/player_action.h"
#include "units/unit_control.h"
#include "networking/replication/replication_prediction.h"
#include "simulation/simulation_machine_update_types.h"
#include "simulation/simulation_machine_update_entry_types.h"
#include "simulation/simulation_queue.h"
#include "saved_games/saved_film_globals.h"

// bits of simulation_update::flags
enum e_simulation_update_flags
{
    _simulation_update_simulation_in_progress_bit = 0,
    _simulation_update_flush_gamestate_bit,
    _simulation_update_gamestate_flushed_outside_game_tick_bit,
    _simulation_update_game_simulation_queue_requires_application_bit
};

// Complete update shared by world construction and wire encoding.
struct simulation_update
{
    long update_number;
    short flags;
    unsigned long valid_player_mask;
    unsigned long action_test_flags;
    player_action player_actions[16];
    unsigned long valid_actor_mask;
    long actor_unit_indices[16];
    unit_control_data actor_control[16];
    bool machine_update_valid;
    simulation_machine_update machine_update;
    unsigned long valid_player_prediction_mask;
    s_player_prediction player_prediction[16];
    long verify_game_time;
    long verify_random_seed;
    unsigned long valid_camera_update_mask;
    s_simulation_camera_update camera_updates;
    c_simulation_queue bookkeeping_simulation_queue;
    c_simulation_queue game_simulation_queue;

    // March 824a8240: the c_flags member constructor clears the update flags.
    simulation_update() { flags = 0; }
};

typedef char simulation_update_actions_offset[(offsetof(simulation_update, player_actions) == 0x10) ? 1 : -1];
typedef char simulation_update_actor_controls_offset[(offsetof(simulation_update, actor_control) == 0x794) ? 1 : -1];
typedef char simulation_update_machine_offset[(offsetof(simulation_update, machine_update) == 0xf58) ? 1 : -1];
typedef char simulation_update_time_offset[(offsetof(simulation_update, verify_game_time) == 0x1440) ? 1 : -1];
typedef char simulation_update_queues_offset[(offsetof(simulation_update, bookkeeping_simulation_queue) == 0x1470) ? 1 : -1];
typedef char simulation_update_size[(sizeof(void *) != 4 || ((sizeof(simulation_update) == 0x14a8))) ? 1 : -1];

#endif
