#ifndef MAIN_MAIN_RENDER_RESOURCES_H
#define MAIN_MAIN_RENDER_RESOURCES_H

#include <string.h>
#include "objects/objects_hierarchy_list.h"

enum e_predicted_resource_demand_priority
{
    _resource_demand_important_cinematic = 0,
    _resource_demand_first_person,
    _resource_demand_immediate_area_structure,
    _resource_demand_immediate_area_objects,
    _resource_demand_immediate_area_structure_effects,
    _resource_demand_immediate_area_objects_effects,
    _resource_demand_predicted_cinematic,
    _resource_demand_pvs_structure,
    _resource_demand_pvs_objects,
    _resource_demand_pvs_effects,
    k_number_of_resource_demand_priorities
};

class c_tag_resource_demand_collector;

class c_tag_resource_demand_callback
{
public:
    virtual unsigned long get_maximum_priority_count() = 0;
    virtual unsigned long get_cutoff_priority_count() = 0;
    virtual void demand_callback(long priority, c_tag_resource_demand_collector *collector) = 0;
};

class c_main_render_demand_callback : public c_tag_resource_demand_callback
{
public:
    __forceinline c_main_render_demand_callback(long scenario_index, long game_globals_index, long zone_set_index, bool print_this_frame)
        : m_scenario_index(scenario_index), m_game_globals_index(game_globals_index), m_zone_set_index(zone_set_index), m_print_this_frame(print_this_frame)
    {
        m_object_collector.m_object_visit_count = 0;
        m_object_collector.m_predicted_object_indices.count = 0;
        m_object_collector.m_predicted_object_definition_indices.count = 0;
        memset(m_object_collector.m_visited_objects.bits, 0, sizeof(m_object_collector.m_visited_objects.bits));
    }

    virtual unsigned long get_maximum_priority_count();
    virtual unsigned long get_cutoff_priority_count();
    virtual void demand_callback(long priority, c_tag_resource_demand_collector *demand_collector);

private:
    long m_scenario_index;
    long m_game_globals_index;
    long m_zone_set_index;
    bool m_print_this_frame;
    c_main_render_object_collector m_object_collector;
};

unsigned long _internal_halt_render_thread_and_lock_resources(const char *file, long line);
void unlock_resources_and_resume_render_thread(unsigned long token);

#endif
