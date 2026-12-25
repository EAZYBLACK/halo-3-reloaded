#ifndef MOTOR_MOTOR_SYSTEM_H
#define MOTOR_MOTOR_SYSTEM_H

#include "units/motor_enums.h"

// Functions defined in tu/objectslibxbox/motor_system.cpp.

class c_motor_task;

void motor_system_interrupted(long mover_index, c_motor_task *task, bool clear_animation_channel);
bool motor_system_in_airborne_state(long object_index);
short motor_system_relaxation_state(long object_index);
void motor_system_animation_event(long mover_index, c_motor_task *task, long event_flags);
bool motor_system_update(long mover_index);
class c_motor_request;

e_motor_result motor_system_submit(long object_index, const c_motor_request *request);

class c_animation_channel;

bool motor_system_finished(long mover_index, c_motor_task *task, c_animation_channel *channel);

#endif // MOTOR_MOTOR_SYSTEM_H
