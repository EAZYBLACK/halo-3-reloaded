#ifndef ITEMS_EQUIPMENT_H
#define ITEMS_EQUIPMENT_H

#include "math/real_math_types.h"

// Functions defined in tu/objectslibxbox/equipment.cpp.

struct object_placement_data;
struct s_scenario_equipment;

bool equipment_new(long equipment_index, object_placement_data *placement_data, bool *out_of_memory);
void equipment_place(long equipment_index, s_scenario_equipment *scenario_equipment);
long equipment_remaining_charges(long equipment_index);
float equipment_active_fraction(long equipment_index);
void equipment_update(long equipment_index, long owner_unit_index);
extern "C" unsigned char equipment_activate(long equipment_index, long owner_unit_index, long network_predicted);
extern "C" void terminal_start(long terminal_index);

#endif // ITEMS_EQUIPMENT_H
