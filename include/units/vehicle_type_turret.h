#ifndef UNITS_VEHICLE_TYPE_TURRET_H
#define UNITS_VEHICLE_TYPE_TURRET_H

#include "units/vehicle_auto_control.h"
#include <stddef.h>

class c_vehicle_type_turret
{
public:
    c_vehicle_auto_turret m_auto_turret;

    __forceinline void update_control(long vehicle_index) {}
    __forceinline bool compute_function_value(long vehicle_index, long function, float *magnitude, bool *force_active) { return false; }
    __forceinline bool kills_riders_at_terminal_velocity(long vehicle_index) { return true; }
    __forceinline bool should_override_deactivation(long vehicle_index) { return false; }
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char vehicle_type_turret_size[(sizeof(c_vehicle_type_turret) == 0x30) ? 1 : -1];
#endif

// Five-degree tracking threshold for auto-turret target tracking.
extern "C" const double k_turret_track_angle;

#endif // UNITS_VEHICLE_TYPE_TURRET_H
