// blamlibxbox/physics_variables.obj: from the records 0xf1138 0xf11c8 0x577f38
// @flags /TP /O2 /Oc
// @address 0x101090 ?physics_variable_speed_update@@YAXPAMPBUphysics_variable_speed@@MM@Z
// @address 0x591d00 ?physics_variable_position_update_seek@@YA_NPAMPBUphysics_variable_position@@_NMMM@Z
#include <math.h>
#include "physics/physics_variables.h"

#include "physics/physics_variable_types.h"

static __forceinline float float_sign(float value, float zero, float one, float minus_one)
{
    if (value != zero)
        value = (value > zero) ? one : minus_one;
    return value;
}

void physics_variable_speed_update(float *speed, const physics_variable_speed *definition, float magnitude, float dt)
{
    float absolute_magnitude = fabsf(magnitude);
    float away_step = definition->acceleration * absolute_magnitude;
    away_step *= dt;
    float toward_step = definition->deceleration * absolute_magnitude;
    toward_step *= dt;
    if (magnitude > 0.0f) {
        if (*speed <= -toward_step)
            *speed += toward_step;
        else if (*speed >= 0.0f)
            *speed += away_step;
        else
            *speed = (*speed / toward_step + 1.0f) * away_step;
        *speed = (*speed > definition->maximum_forward_speed) ? definition->maximum_forward_speed : *speed;
    } else {
        if (*speed >= toward_step)
            *speed -= toward_step;
        else if (*speed <= 0.0f)
            *speed -= away_step;
        else
            *speed = (*speed / toward_step - 1.0f) * away_step;
        *speed = (*speed > -definition->maximum_reverse_speed) ? *speed : -definition->maximum_reverse_speed;
    }
}

bool physics_variable_position_update_seek(float *position, const physics_variable_position *definition, bool cyclical_position, float desired_position, float speed, float dt)
{
    bool reached_target = true;
    float zero = 0.0f;
    float delta = desired_position - *position;
    if (delta != zero) {
        float minus_one = -1.0f;
        float one = 1.0f;
        float direction = float_sign(delta, zero, one, minus_one);
        *position = direction * speed * dt + *position;
        if (*position < definition->minimum_position)
            *position = definition->minimum_position;
        else if (*position > definition->maximum_position)
            *position = definition->maximum_position;
        if (direction != float_sign(desired_position - *position, zero, one, minus_one))
            *position = desired_position;
        else
            reached_target = false;
    }
    return reached_target;
}


// @address 0x101000 physics_variable_speed_update_seek
int physics_variable_speed_update_seek(float *speed, const physics_variable_speed *definition, float desired_speed, float magnitude, float dt)
{
    int result = 1;
    float current = *speed;
    if (current > desired_speed) {
        physics_variable_speed_update(speed, definition, -1.0f, dt);
        if (*speed <= desired_speed) *speed = desired_speed;
        else result = 0;
    } else if (current < desired_speed) {
        physics_variable_speed_update(speed, definition, 1.0f, dt);
        if (*speed >= desired_speed) *speed = desired_speed;
        else result = 0;
    }
    return result;
}
