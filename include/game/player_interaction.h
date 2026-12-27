#ifndef GAME_PLAYER_INTERACTION_H
#define GAME_PLAYER_INTERACTION_H

#include <stddef.h>

// values of s_player_interaction::type
enum e_player_interaction
{
    _player_interaction_none = 0,
    _player_interaction_pick_up_weapon,
    _player_interaction_pick_up_equipment,
    _player_interaction_touch_device,
    _player_interaction_evict_from_vehicle,
    _player_interaction_enter_vehicle,
    _player_interaction_banned_vehicle_entrance,
    _player_interaction_trade_weapon,
    _player_interaction_board_vehicle,
    _player_interaction_pick_up_multiplayer_weapon,
    _player_interaction_flip_vehicle,
    k_player_interaction_count
};

// bits of player_interaction::pick_up_flags
enum
{
    _player_pick_up_weapon_primary_add_bit = 0,
    _player_pick_up_weapon_primary_swap_bit,
    _player_pick_up_weapon_secondary_add_bit,
    _player_pick_up_weapon_secondary_swap_bit
};

struct s_player_interaction
{
    unsigned short type;
    union
    {
        short seat_index;
        unsigned char pick_up_flags;
    };
    long object_index;
};

struct s_player_action_context
{
    s_player_interaction interaction;
    long melee_target_unit_index;
};

typedef char player_interaction_size[(sizeof(s_player_interaction) == 8) ? 1 : -1];
typedef char player_interaction_object_offset[(offsetof(s_player_interaction, object_index) == 4) ? 1 : -1];
typedef char player_action_context_size[(sizeof(s_player_action_context) == 12) ? 1 : -1];
typedef char player_action_context_melee_offset[(offsetof(s_player_action_context, melee_target_unit_index) == 8) ? 1 : -1];

#endif // GAME_PLAYER_INTERACTION_H
