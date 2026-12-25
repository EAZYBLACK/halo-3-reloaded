#ifndef SIMULATION_SIMULATION_ABORT_H
#define SIMULATION_SIMULATION_ABORT_H

enum e_simulation_abort_reason
{
    _simulation_abort_reason_exiting_in_game = 0,
    _simulation_abort_reason_exiting_in_match = 1,
    _simulation_abort_reason_failed_to_find_next_level = 2,
    _simulation_abort_reason_fatal_error = 5,
    _simulation_abort_reason_lost_connection = 6,
    _simulation_abort_reason_out_of_sync = 7,
    _simulation_abort_reason_film_playback_error = 9
};

void simulation_abort_immediate(e_simulation_abort_reason abort_reason);

#endif // SIMULATION_SIMULATION_ABORT_H
