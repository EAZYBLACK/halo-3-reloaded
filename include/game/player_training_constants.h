#ifndef GAME_PLAYER_TRAINING_CONSTANTS_H
#define GAME_PLAYER_TRAINING_CONSTANTS_H

// Training indices identified by their trigger and completion conditions.
enum player_training_multi
{
    _player_training_flashlight = 0,
    _player_training_crouch,
    _player_training_look_stick_long,
    _player_training_vehicle_driving_long,
    _player_training_exit_stationary_vehicle_passenger,
    // Names below from the March 2007 debug map's player_training.obj string pool
    // (local/reference/h3-0308/halo3_cache_debug.map), cross-checked against each
    // training's trigger vehicle type and completion action flags.
    _player_training_activate_device_hold,
    _player_training_enter_vehicle_hold,
    _player_training_weapon_swap_hold,
    _player_training_dual_wield_hold,
    _player_training_fire_both_weapons,
    _player_training_vehicle_look_stick,
    _player_training_vehicle_move_stick,
    _player_training_look_stick,
    _player_training_move_stick,
    _player_training_unzoom,
    _player_training_primary_trigger,
    _player_training_zoom,
    _player_training_grenades,
    _player_training_melee_attack,
    _player_training_rear_melee,
    _player_training_board_vehicle,
    _player_training_shields_recharging_take_cover,
    _player_training_low_shields_take_cover,
    _player_training_reload_when_safe,
    _player_training_warthog_slide,
    _player_training_ghost_guns,
    _player_training_banshee_boost,
    _player_training_banshee_bomb,
    _player_training_ghost_boost,
    _player_training_banshee_trick,
    _player_training_team_chat,
    _player_training_stealth,
    _player_training_equipment,
    _player_training_jump,
    _player_training_reload_left_when_safe,
    k_player_training_count
};

#endif // GAME_PLAYER_TRAINING_CONSTANTS_H
