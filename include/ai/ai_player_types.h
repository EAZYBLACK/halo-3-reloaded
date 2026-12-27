#ifndef AI_AI_PLAYER_TYPES_H
#define AI_AI_PLAYER_TYPES_H

#include <stddef.h>

#include "math/real_math_types.h"

// Four campaign-player records owned by ai_player.cpp (TLS g_ai_players).
struct ai_player_state
{
    long player_index;
    long recent_vehicle_index;
    short recent_seat_index;
    short recent_vehicle_ticks;
    unsigned short ticks_since_shooting;
    unsigned short ticks_since_player_threatening;
    long last_friendly_vehicle_shoot_time;
    long last_friendly_vehicle_shoot_index;
    signed char last_vehicle_airborne_ticks;
    bool crazy_vehicle_vocalized;
    bool needs_vehicle;
    char pad1b;
    long needs_vehicle_time;
    // ai_player_state_update low-pass filters the unit's forward vector into this member.
    real_vector3d battle_vector;
};

typedef char ai_player_state_size[(sizeof(ai_player_state) == 0x2c) ? 1 : -1];
typedef char ai_player_state_timer_offset[(offsetof(ai_player_state, ticks_since_shooting) == 0xc) ? 1 : -1];
typedef char ai_player_state_forward_offset[(offsetof(ai_player_state, battle_vector) == 0x20) ? 1 : -1];

typedef char ai_player_damage_time_offset[(offsetof(ai_player_state, last_friendly_vehicle_shoot_time) == 0x10) ? 1 : -1];
typedef char ai_player_damage_object_offset[(offsetof(ai_player_state, last_friendly_vehicle_shoot_index) == 0x14) ? 1 : -1];

#endif // AI_AI_PLAYER_TYPES_H
