#ifndef MOTOR_BIPED_GROUND_PROGRAM_STATE_H
#define MOTOR_BIPED_GROUND_PROGRAM_STATE_H

#include <stddef.h>
#include "units/motor_program_state.h"
#include "math/real_math_types.h"

struct biped_ground_program_state
{
    c_motor_program_state motor;

    short flags;
    unsigned char state;
    unsigned char last_desired_biped_state;
    unsigned char idle_ticks;

    short facing_direction;
    real_vector3d movement_vector;
    bool snap_facing;
    signed char airborne_ticks;
    signed char jump_recovery_timer;

    short landing;
    signed char landing_recovery_counter;
    signed char landing_recovery_time;
    char falling_danger_counter;
    signed char slipping_ticks;
    unsigned char stop_ticks;

    real_vector3d sentinel_offset;
    float landing_velocity;
    float landing_offset;
};
typedef char ground_state_flags_offset[(offsetof(biped_ground_program_state, flags) == 8) ? 1 : -1];
typedef char ground_state_sentinel_offset_offset[(offsetof(biped_ground_program_state, sentinel_offset) == 40) ? 1 : -1];
typedef char ground_state_size[(sizeof(biped_ground_program_state) == 60) ? 1 : -1];

#endif
