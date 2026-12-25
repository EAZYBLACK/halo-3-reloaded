#ifndef GAME_PLAYER_TRAINING_CONSTANTS_H
#define GAME_PLAYER_TRAINING_CONSTANTS_H

// Training indices identified by their trigger and completion conditions.
enum player_training_multi
{
    _player_training_flashlight = 0,
    _player_training_crouch = 1,
    _player_training_look_stick_long = 2,
    // Names below from the March 2007 debug map's player_training.obj string pool
    // (local/reference/h3-0308/halo3_cache_debug.map), cross-checked against each
    // training's trigger vehicle type and completion action flags.
    _player_training_activate_device_hold = 5,
    _player_training_enter_vehicle_hold = 6,
    _player_training_weapon_swap_hold = 7,
    _player_training_dual_wield_hold = 8,
    _player_training_fire_both_weapons = 9,
    _player_training_vehicle_look_stick = 10,
    _player_training_vehicle_move_stick = 11,
    _player_training_look_stick = 12,
    _player_training_move_stick = 13,
    _player_training_unzoom = 14,
    _player_training_primary_trigger = 15,
    _player_training_zoom = 16,
    _player_training_grenades = 17,
    _player_training_melee_attack = 18,
    _player_training_rear_melee = 19,
    _player_training_board_vehicle = 20,
    _player_training_shields_recharging_take_cover = 21,
    _player_training_low_shields_take_cover = 22,
    _player_training_reload_when_safe = 23,
    _player_training_warthog_slide = 24,
    _player_training_ghost_guns = 25,
    _player_training_banshee_boost = 26,
    _player_training_banshee_bomb = 27,
    _player_training_ghost_boost = 28,
    _player_training_banshee_trick = 29,
    _player_training_team_chat = 30,
    _player_training_stealth = 31,
    _player_training_equipment = 32,
    _player_training_jump = 33,
    _player_training_reload_left_when_safe = 34,
    k_player_training_count = 35
};

#endif // GAME_PLAYER_TRAINING_CONSTANTS_H
