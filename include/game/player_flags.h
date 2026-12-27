#ifndef GAME_PLAYER_FLAGS_H
#define GAME_PLAYER_FLAGS_H

// bits of player_datum::flags
enum e_player_flags
{
    _player_active_in_game_bit = 0,
    _player_left_game_bit,
    _player_blocking_teleporter_bit,
    _player_initial_spawn_bit,
    _player_action_suppress_primary_bit,
    _player_action_suppress_secondary_bit,
    _player_action_suppress_tertiary_bit,
    _player_action_dual_wield_grenade_latch_bit,
    _player_standing_in_teleporter_bit,
    _player_standing_in_teleporter_teleported_bit,
    _player_vehicle_entrance_ban_bit,
    _player_play_coop_spawn_effect_bit,
    _player_sitting_out_bit,
    _player_joined_in_progress_bit,
    _player_is_tracked_target_bit,
    _player_is_locked_target_bit
};

#endif
