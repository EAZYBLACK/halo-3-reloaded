#ifndef GAME_PLAYERS_GLOBALS_TYPES_H
#define GAME_PLAYERS_GLOBALS_TYPES_H

#include <stddef.h>
#include "game/player_configuration.h"
#include "math/real_math_types.h"

enum e_player_respawn_failure
{
    _player_respawn_failure_none = 0,
    _player_respawn_failure_in_editor,
    _player_respawn_failure_cinematic_playing,
    _player_respawn_failure_scripting_says_it_isnt_safe,
    _player_respawn_failure_waiting_on_respawn_timer,
    _player_respawn_failure_friend_in_combat,
    _player_respawn_failure_nearby_enemies_pursuing_friend,
    _player_respawn_failure_friend_airborne_or_moving,
    _player_respawn_failure_friend_in_vehicle,
    _player_respawn_failure_everybody_is_dead,
    _player_respawn_failure_waiting_for_checkpoint,
    _player_respawn_failure_can_not_find_valid_location,
};

struct players_global_data {
    long players_in_game_count;
    bool input_inhibited;
    bool input_mostly_inhibited;
    bool weapon_pickup_inhibited;
    unsigned char : 8;
    unsigned long machine_valid_mask;
    s_machine_identifier machine_identifiers[16];
    bool local_machine_exists;
    s_machine_identifier local_machine_identifier;
    unsigned char : 8;
    long local_machine_index;
    bool scripted_dont_allow_respawning;
    unsigned char : 8;
    unsigned short respawn_failure_reason;
    bool force_player_positions_initialize;
    union { real_vector3d switching_player_position_vector; real_point3d switching_player_position; };
    real_vector3d switching_player_facing_vector;
    signed char begin_zone_set_switch_trigger_volume_index;
    signed char commit_zone_set_switch_trigger_volume_index;
    short zone_set_switch_check_recursive_ticks;
    long zone_set_switch_player_index;
    long zone_set_switch_previous_zone_set_index;
    union { char disabled_zone_set_switch_trigger_volume_bytes[44]; unsigned long disabled_zone_set_switch_trigger_volume_flags[11]; };
    long pseudo_killed_unit_index;
    union { unsigned short transient_count; short terminals_read; };
    short terminals_accessed;
    bool reading_terminal;
    unsigned char : 8;
    unsigned char : 8;
    unsigned char : 8;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
    unsigned long : 32;
};
typedef char players_globals_size[(sizeof(players_global_data) == 0x11c) ? 1 : -1];
typedef char players_globals_switch_switching_player_position_offset[(offsetof(players_global_data, switching_player_position) == 0x80) ? 1 : -1];
typedef char players_globals_reading_terminal_offset[(offsetof(players_global_data, reading_terminal) == 0xd8) ? 1 : -1];

typedef char players_globals_terminals_accessed_offset[(offsetof(players_global_data, terminals_accessed) == 0xd6) ? 1 : -1];

#endif
