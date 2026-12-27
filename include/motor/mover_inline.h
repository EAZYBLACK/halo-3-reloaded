#ifndef MOTOR_MOVER_INLINE_H
#define MOTOR_MOVER_INLINE_H

#include "units/unit_types.h"
#include "objects/object_header.h"
#include "memory/tls_globals.h"
#include "units/motor_enums.h"

static __forceinline long mover_get_motor_program(long mover_index)
{
    unit_datum *unit = (unit_datum *)((object_header_datum *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(mover_index)].datum;
    return *(long *)((char *)unit + unit->unit.motor_state_offset);
}

static __forceinline bool mover_has_variable_camera_up(long mover_index)
{
    bool result = false;
    long program = mover_get_motor_program(mover_index);
    if (program == _motor_program_biped_climb || program == _motor_program_biped_leap)
        result = true;
    return result;
}

#endif // MOTOR_MOVER_INLINE_H
