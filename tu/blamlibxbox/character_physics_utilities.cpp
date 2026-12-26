// blamlibxbox/character_physics_utilities.obj: from the records 0xe0ed0
// @flags /TP /O2 /Oc
#include "cseries/cseries.h"
#include "memory/tls_globals.h"
#include "math/real_math.h"
#include "math/matrix_math.h"
#include "objects/object_header.h"
#include <ppcintrinsics.h>
#include "physics/character_physics_utilities.h"
// @address 0x7e676c k_flying_stationary_angular_velocity
float k_flying_stationary_angular_velocity = 0.034906585f;
#include "units/units.h"

#include "physics/character_physics_definition_types.h"


// @rdata 0x8202496c
static const float character_physics_utilities_final_axis_epsilon = 0.0001f;



static __forceinline float character_physics_game_seconds_to_ticks_real(float seconds)
{
    return seconds * (float)tls_game_time_globals()->tick_rate;
}

static __forceinline float character_physics_game_tick_length()
{
    return tls_game_time_globals()->tick_length;
}

// @address 0xf0d28 ?character_physics_flying_update_turning@@YA_NJPBUs_character_physics_flying_definition@@PBTreal_vector3d@@1MPAM@Z
bool character_physics_flying_update_turning(long object_index, const s_character_physics_flying_definition *flying,
    const real_vector3d *desired_facing_vector, const real_vector3d *throttle, float turning_threshold, float *bank)
{
    object_datum *object = (object_datum *)object_get_and_verify_type(object_index, _object_mask_all);
    float axis_epsilon = 0.0001f;
    real_rectangle2d limits;
    real_vector3d axis;
    bool turning = false;
    if (magnitude_squared3d(&object->translational_velocity) < 0.25f)
    {
        if (magnitude_squared3d(&object->angular_velocity) < k_flying_stationary_angular_velocity * k_flying_stationary_angular_velocity)
        {
            if (magnitude_squared3d(throttle) < axis_epsilon)
                turning = dot_product3d(&object->forward, desired_facing_vector) > turning_threshold;
        }
    }
    if (turning)
    {
        axis = object->forward;
    }
    else
    {
        axis = *desired_facing_vector;
        float push = flying->flying_pitch_amount * throttle->k;
        if (push != 0.0f)
        {
            axis.k += push;
            if (normalize3d(&axis) == 0.0f)
                axis = *desired_facing_vector;
        }
    }
    real_vector3d cross;
    cross_product3d(&object->forward, &object->up, &cross);
    float dot = dot_product3d(&cross, desired_facing_vector);
    float turn = dot * 3.3333333f;
    turn = turn * throttle->i - throttle->j;
    if (turn > 1.5f)
        turn = 1.5f;
    float target = flying->flying_bank_amount * turn;
    float current = *bank;
    float slowdown;
    if (target * current <= 0.0f)
    {
        slowdown = 1.0f;
    }
    else
    {
        float abs_target = target < 0.0f ? -target : target;
        if (abs_target > 0.001f)
        {
            float ratio = current / target;
            if (ratio > 1.0f)
                ratio = 1.0f;
            slowdown = 1.0f - ratio;
        }
        else
        {
            slowdown = 0.0f;
        }
    }
    float blend = slowdown * flying->flying_bank_apply_time + (1.0f - slowdown) * flying->flying_bank_decay_time;
    float ticks = character_physics_game_seconds_to_ticks_real(blend);
    if (ticks > 0.0f)
        *bank = (target - current) / ticks + current;
    else
        *bank = target;
    limits.x0 = -3.1415927f;
    limits.x1 = 3.1415927f;
    limits.y0 = -1.5707964f;
    limits.y1 = 1.5707964f;
    if (flying->flying_angular_acceleration == 0.0f)
    {
        object->forward = axis;
    }
    else
    {
        unit_euler_aiming_update(0, 0.0f, &object->forward, &axis, character_physics_game_tick_length(), &object->angular_velocity, &limits,
            flying->flying_angular_velocity, flying->flying_angular_acceleration, 0);
        axis_epsilon = character_physics_utilities_final_axis_epsilon;
    }
    float separation = dot_product3d(&object->forward, &object->up);
    if (fabs(separation) >= axis_epsilon)
    {
        real_vector3d scaled;
        scale_vector3d(&object->forward, separation, &scaled);
        subtract_vectors3d(&object->up, &scaled, &object->up);
        normalize3d(&object->up);
    }
    return true;
}
