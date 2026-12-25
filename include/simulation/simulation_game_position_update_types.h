#ifndef SIMULATION_SIMULATION_GAME_POSITION_UPDATE_TYPES_H
#define SIMULATION_SIMULATION_GAME_POSITION_UPDATE_TYPES_H

enum e_simulation_game_position_update_context
{
    _position_update_context_authoritative = 0,
    _position_update_context_correction,
    _position_update_context_predicted,

    k_position_update_context_count
};

enum e_simulation_game_position_update_result
{
    _position_update_result_ignore = 0,
    _position_update_result_warp,
    _position_update_result_warp_preserve_facing,
    _position_update_result_velocity_adjustment,

    k_position_update_result_count
};

#endif // SIMULATION_SIMULATION_GAME_POSITION_UPDATE_TYPES_H
