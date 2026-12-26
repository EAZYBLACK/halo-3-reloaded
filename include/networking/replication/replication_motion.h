#ifndef NETWORKING_REPLICATION_REPLICATION_MOTION_H
#define NETWORKING_REPLICATION_REPLICATION_MOTION_H

#include <stddef.h>
#include "networking/replication/replication_prediction.h"

// bits of s_player_motion::motion_flags
enum
{
    _player_motion_crouch_bit = 0,
    _player_motion_jump_bit,
    _player_motion_boost_bit,
    _player_motion_e_brake_bit,
    _player_motion_lift_bit,
    _player_motion_drop_bit
};

struct s_player_motion
{
    long control_context;
    unsigned char control_context_identifier;
    real_euler_angles2d desired_facing_angles;
    real_vector2d throttle;
    unsigned short motion_flags;
    short weapon_set;
    signed char primary, secondary;
    short zoom_level;
    bool predicted_weapon_fire[4], predicted_aim_assist_valid;
    s_player_predicted_aim_assist predicted_aim_assist;
    bool player_velocity_exceeds_motion_sensor_threshold;
};

typedef char player_motion_size[(sizeof(s_player_motion) == 0x4c) ? 1 : -1];
typedef char player_motion_predicted_aim_assist_offset[(offsetof(s_player_motion, predicted_aim_assist) == 0x28) ? 1 : -1];
typedef char player_motion_player_velocity_exceeds_motion_sensor_threshold_offset[(offsetof(s_player_motion, player_velocity_exceeds_motion_sensor_threshold) == 0x48) ? 1 : -1];

#endif // NETWORKING_REPLICATION_REPLICATION_MOTION_H
