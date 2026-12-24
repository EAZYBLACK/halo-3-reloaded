#ifndef NETWORKING_REPLICATION_REPLICATION_MOTION_H
#define NETWORKING_REPLICATION_REPLICATION_MOTION_H

#include <stddef.h>
#include "networking/replication/replication_prediction.h"

struct s_player_motion
{
    long control_context;
    unsigned char identifier;
    real_euler_angles2d facing;
    real_vector2d throttle;
    unsigned short flags;
    short weapon_set;
    signed char primary, secondary;
    short zoom;
    bool fire[4], predicted_aim_assist_valid;
    s_player_predicted_aim_assist aim_assist;
    bool player_velocity_exceeds_motion_sensor_threshold;
};

typedef char player_motion_size[(sizeof(s_player_motion) == 0x4c) ? 1 : -1];
typedef char player_motion_aim_assist_offset[(offsetof(s_player_motion, aim_assist) == 0x28) ? 1 : -1];
typedef char player_motion_player_velocity_exceeds_motion_sensor_threshold_offset[(offsetof(s_player_motion, player_velocity_exceeds_motion_sensor_threshold) == 0x48) ? 1 : -1];

#endif // NETWORKING_REPLICATION_REPLICATION_MOTION_H
