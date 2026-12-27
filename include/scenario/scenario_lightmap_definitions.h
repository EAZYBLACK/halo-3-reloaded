#ifndef SCENARIO_SCENARIO_LIGHTMAP_DEFINITIONS_H
#define SCENARIO_SCENARIO_LIGHTMAP_DEFINITIONS_H

// Functions defined in tu/blamlibxbox/scenario_lightmap_definitions.cpp that other units call.

struct s_scenario_lightmap_bsp_data;

s_scenario_lightmap_bsp_data *scenario_lightmap_find_bsp(long scenario_lightmap_index, long bsp_reference_index);

#endif // SCENARIO_SCENARIO_LIGHTMAP_DEFINITIONS_H
