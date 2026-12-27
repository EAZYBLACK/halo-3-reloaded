#ifndef UNITS_MOTOR_PROGRAM_STATE_H
#define UNITS_MOTOR_PROGRAM_STATE_H

#include <stddef.h>

#include "units/motor_enums.h"

class c_motor_program_definition;

// bits of c_motor_program_state::generic_flags
enum e_motor_flags
{
    _motor_generic_crouch_velocity_active_bit = 0,
    _motor_generic_temporary_sprinting_bit,
    _motor_generic_very_heavy_bit
};

class c_motor_program_state {
public:
    e_motor_program m_program_type;
    short generic_flags;

    void initialize() { m_program_type = _motor_program_none; generic_flags = 0; }
    bool set_program(long object_index, e_motor_program new_program);
    c_motor_program_definition *definition_get();
};

typedef char motor_prog_state_size[(sizeof(c_motor_program_state) == 8) ? 1 : -1];
typedef char motor_prog_generic_flags_generic_flags_offset[(offsetof(c_motor_program_state, generic_flags) == 4) ? 1 : -1];

#endif // UNITS_MOTOR_PROGRAM_STATE_H
