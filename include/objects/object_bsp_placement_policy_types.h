#ifndef OBJECTS_OBJECT_BSP_PLACEMENT_POLICY_TYPES_H
#define OBJECTS_OBJECT_BSP_PLACEMENT_POLICY_TYPES_H

enum e_object_bsp_placement_policy
{
    _object_bsp_placement_policy_invalid = -1,
    _scenario_object_bsp_placement_default = 0,
    _scenario_object_bsp_placement_always,
    _scenario_object_bsp_placement_manual_flags,

    k_number_of_scenario_object_bsp_placement_policies
};

#endif // OBJECTS_OBJECT_BSP_PLACEMENT_POLICY_TYPES_H
