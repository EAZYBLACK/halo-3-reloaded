#ifndef GAME_PLAYER_TRAINING_TYPES_H
#define GAME_PLAYER_TRAINING_TYPES_H

#include "simulation/player_action.h"
#include "game/player_types.h"
#include "game/player_training_constants.h"
#include "interface/c_player_profile.h"

class c_hold_watcher
{
public:
    void check_action(long input_user_index, const player_action *action);
    unsigned short action_type() const { return m_current_interaction_type; }
    long object_index() const { return m_current_interaction_object_index; }
    unsigned short hold_ticks() const { return m_primary_hold_fails; }
    unsigned short secondary_hold_ticks() const { return m_secondary_hold_fails; }
    unsigned short action_count() const { return m_current_interaction_flags; }
private:
    unsigned short m_current_interaction_type;
    long m_current_interaction_object_index;
    unsigned short m_primary_hold_fails;
    unsigned short m_secondary_hold_fails;
    unsigned short m_current_interaction_flags;
};

struct s_recent_action                 // 8 bytes
{
    long time;
    unsigned short action;
    short result; // action_submit records the submission result in the final halfword.
};

class c_recent_actions
{
public:
    bool did_player_recently_perform_action(long action_index, long max_time_ago);
    __forceinline s_recent_action *entries() { return m_recent_actions; }
private:
    s_recent_action m_recent_actions[4];
};

struct s_training_profile
{
    union {
        unsigned long bits[8];
        s_player_training_profile_data completion;
    };
};

// values of s_player_training_state::state
enum
{
    _player_training_state_idle = 0,
    _player_training_state_triggered_predisplay,
    _player_training_state_triggered_display,
    _player_training_state_untriggered_display,
    _player_training_state_postdisplay,
    _player_training_state_complete,
    k_player_training_state_count
};

struct s_player_training_state               // 4 bytes
{
    unsigned short state;
    short timer;
};

#pragma pack(push, 4)
// Per-training progress state: each check latches its starting value on the first update.
struct s_player_training_look_state     // 16 bytes
{
    unsigned char initialized;
    float yaw;
    float pitch;
    unsigned char enough_left;
    unsigned char enough_right;
};

struct s_player_training_move_state     // 16 bytes
{
    unsigned char initialized;
    real_point3d initial_origin;
};

struct s_player_training_zoom_state     // 8 bytes
{
    unsigned char initialized;
    long zoom_ticks;
};

// bits of s_player_training_user::scripted_training
enum
{
    _scripted_training_flashlight_bit = 0,
    _scripted_training_crouch_bit,
    _scripted_training_stealth_bit,
    _scripted_training_equipment_bit,
    _scripted_training_jump_bit
};

struct s_player_training_user     // 532 bytes (March 460)
{
    unsigned __int64 training_player_identifier;
    s_player_training_state training_state[k_player_training_count];
    long current_active_training_index;
    long current_active_training_display_time;
    unsigned long current_triggerable_training[2];
    player_action current_action;
    player_action previous_action;
    c_hold_watcher hold_watcher;
    c_recent_actions recent_actions;
    s_training_profile user_profile_data;
    unsigned char scripted_training;
    unsigned char recently_touched_device_timer;
    unsigned char recently_switched_weapons_timer;
    unsigned char recently_switched_weapons_count;
    unsigned char recent_grenade_kill_timer;
    unsigned char recent_melee_kill_timer;
    unsigned char recent_stealth_melee_kill_timer;
    unsigned char recent_weapon_kill_timer;
    unsigned char recent_grenade_pickup_timer;
    unsigned char recent_equipment_pickup_timer;
    unsigned char : 8;
    unsigned char rear_melee_activation_count;
    unsigned char training_is_dirty_and_should_be_saved_to_disk_on_map_dispose;
    s_player_training_look_state look_stick;
    s_player_training_move_state move_stick;
    s_player_training_zoom_state zoom;
};
#pragma pack(pop)



typedef char player_training_entry_size[(sizeof(s_player_training_user) == 0x214) ? 1 : -1];
typedef char player_training_actions_offset[(offsetof(s_player_training_user, recent_actions) == 0x19c) ? 1 : -1];

typedef char player_training_grenade_pickup_offset[(offsetof(s_player_training_user, recent_grenade_pickup_timer) == 0x1e4) ? 1 : -1];
typedef char player_training_equipment_pickup_offset[(offsetof(s_player_training_user, recent_equipment_pickup_timer) == 0x1e5) ? 1 : -1];
typedef char player_training_look_stick_offset[(offsetof(s_player_training_user, look_stick) == 0x1ec) ? 1 : -1];
typedef char player_training_move_stick_offset[(offsetof(s_player_training_user, move_stick) == 0x1fc) ? 1 : -1];
typedef char player_training_zoom_offset[(offsetof(s_player_training_user, zoom) == 0x20c) ? 1 : -1];

#endif
