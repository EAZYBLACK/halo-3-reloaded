#ifndef UNITS_SCENARIO_UNIT_DATUM_TYPES_H
#define UNITS_SCENARIO_UNIT_DATUM_TYPES_H

#include "memory/data_types.h"

// bits of s_scenario_unit_datum::flags
enum
{
    _scenario_unit_dead_bit = 0,
    _scenario_unit_closed_bit,
    _scenario_unit_not_enterable_by_player_bit
};

struct s_scenario_unit_datum {
    float body_vitality;
    unsigned long flags;
};

#endif // UNITS_SCENARIO_UNIT_DATUM_TYPES_H
