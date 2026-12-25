#ifndef UNITS_UNIT_PHASE_MOTOR_STATE_H
#define UNITS_UNIT_PHASE_MOTOR_STATE_H

#include <stddef.h>

#include "math/real_math_types.h"
#include "units/motor_program_state.h"

// A unit or vehicle sliding to a fixed point with its physics off (the "phase" motor program).
struct c_unit_phase_state : public c_motor_program_state
{
    bool initialized;
    short phase_ticks;
    real_point3d phase_destination;
};

typedef char unit_phase_motor_initialized_offset[(offsetof(c_unit_phase_state, initialized) == 8) ? 1 : -1];
typedef char unit_phase_motor_phase_ticks_offset[(offsetof(c_unit_phase_state, phase_ticks) == 0xa) ? 1 : -1];
typedef char unit_phase_motor_phase_destination_offset[(offsetof(c_unit_phase_state, phase_destination) == 0xc) ? 1 : -1];

#endif // UNITS_UNIT_PHASE_MOTOR_STATE_H
