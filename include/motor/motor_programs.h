#ifndef MOTOR_MOTOR_PROGRAMS_H
#define MOTOR_MOTOR_PROGRAMS_H

#include <stddef.h>

#include "motor/motor_event_types.h"
#include "units/motor_enums.h"

class c_motor_request;
class c_motor_task;

// Shared task table describing each motor task's callbacks.
// No task fills predicted_resource_usage, and nothing reads it.
struct s_motor_task_definition {
    e_motor_task type;
    const char *name;
    e_motor_result (*submit)(long object_index, const c_motor_request *request);
    bool (*predicted_resource_usage)(long object_index, const c_motor_request *request);
    bool (*update)(long object_index, c_motor_task *task);
    bool (*motor_event)(long object_index, c_motor_task *task, e_motor_event event);
    bool (*interrupted)(long object_index, c_motor_task *task);
    bool (*finished)(long object_index, c_motor_task *task);
};

typedef char motor_task_definition_size[(sizeof(void *) != 4 || ((sizeof(s_motor_task_definition) == 0x20) )) ? 1 : -1];
typedef char motor_task_definition_finished_offset[(sizeof(void *) != 4 || ((offsetof(s_motor_task_definition, finished) == 0x1c) )) ? 1 : -1];

// Data defined in tu/objectslibxbox/motor_programs.cpp that other units use.

class c_motor_program_definition;

extern c_motor_program_definition *g_program_definition[];

// Functions defined in tu/objectslibxbox/motor_programs.cpp that other units call.

e_motor_program mover_default_program(long object_index);

#endif // MOTOR_MOTOR_PROGRAMS_H
