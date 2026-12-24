#ifndef NETWORKING_LOGIC_LIFE_CYCLE_HANDLER_END_GAME_WRITE_STATS_H
#define NETWORKING_LOGIC_LIFE_CYCLE_HANDLER_END_GAME_WRITE_STATS_H
#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/logic/write_stats_flags.h"
enum e_end_game_stats_write_desire {
    _end_game_stats_write_not_desired_no_reason, _end_game_stats_write_not_desired_game_is_not_live, _end_game_stats_write_not_desired_game_options_not_valid,
    _end_game_stats_write_not_desired_game_is_campaign, _end_game_stats_write_not_desired_game_is_film, _end_game_stats_write_not_desired_stats_not_finalized,
    _end_game_stats_write_not_desired_cant_get_final_stats, _end_game_stats_write_not_desired_stats_uninitialized, _end_game_stats_write_not_desired_stats_unreliable,
    _end_game_stats_write_not_desired_simulation_aborted, _end_game_stats_write_not_desired_insufficient_machines, _end_game_stats_write_desired
};
class c_life_cycle_state_handler_end_game_write_stats : public c_life_cycle_state_handler {
public:
    virtual const char *get_state_string();
    virtual void update();
    virtual void exit(c_life_cycle_state_handler *to_handler);
    virtual e_life_cycle_state_transition_type update_for_state_transition();
    virtual void enter(c_life_cycle_state_handler *from_handler, long entry_data_size, void *entry_data);
private:
    unsigned long m_end_game_write_stats_start_time;
    c_write_stats_flags m_flags;
    e_end_game_stats_write_desire game_get_stats_write_desire();
    void update_write_stats();
};
#endif
