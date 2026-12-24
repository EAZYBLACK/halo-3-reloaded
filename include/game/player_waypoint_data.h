#ifndef GAME_PLAYER_WAYPOINT_DATA_H
#define GAME_PLAYER_WAYPOINT_DATA_H

#include "math/real_math_types.h"

// What the marker over a team mate shows: where they died, when they return and what they are doing.
struct s_player_waypoint_data
{
    bool last_living_location_valid;
    real_point3d last_living_location;
    unsigned short total_time_to_respawn_in_ticks;
    unsigned short current_time_to_respawn_in_ticks;
    signed char current_navpoint_action;
    signed char current_navpoint_action_timer;
    signed char next_navpoint_action;
};

typedef char player_waypoint_data_size[(sizeof(s_player_waypoint_data) == 0x18) ? 1 : -1];

#endif // GAME_PLAYER_WAYPOINT_DATA_H
