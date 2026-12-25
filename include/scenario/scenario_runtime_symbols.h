#ifndef SCENARIO_SCENARIO_RUNTIME_SYMBOLS_H
#define SCENARIO_SCENARIO_RUNTIME_SYMBOLS_H

extern "C" void portal_activation_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);
extern "C" void scenario_resources_unload_active_zone_set();
extern "C" void cache_file_tag_resource_runtime_manager_set_zone_state(void *manager, long scenario_index, long zone_set_data, void *new_zone_state);

extern "C" unsigned long g_active_designer_zone_mask;
extern "C" unsigned int g_active_cinematic_zone_mask;

#endif // SCENARIO_SCENARIO_RUNTIME_SYMBOLS_H
