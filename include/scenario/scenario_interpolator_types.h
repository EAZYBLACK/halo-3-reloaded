#ifndef SCENARIO_SCENARIO_INTERPOLATOR_TYPES_H
#define SCENARIO_SCENARIO_INTERPOLATOR_TYPES_H

#include <stddef.h>

// bits of s_scenario_interpolator_state::flags
enum
{
    _scenario_interpolator_state_active_bit = 0,
    _scenario_interpolator_state_smooth_bit,
    _scenario_interpolator_state_periodic_bit
};

struct s_scenario_interpolator_state
{
    float value_current;
    float start;
    float target;
    float time_current;
    float start_time;
    float end_time;
    float phase;
    unsigned char flags;
};

struct s_scenario_interpolator_globals
{
    long last_interpolator_name_id;
    s_scenario_interpolator_state states[16];
};

typedef char scenario_interpolator_state_size[(sizeof(s_scenario_interpolator_state) == 32) ? 1 : -1];
typedef char scenario_interpolator_flags_offset[(offsetof(s_scenario_interpolator_state, flags) == 28) ? 1 : -1];
typedef char scenario_interpolator_globals_size[(sizeof(s_scenario_interpolator_globals) == 516) ? 1 : -1];

#endif // SCENARIO_SCENARIO_INTERPOLATOR_TYPES_H
