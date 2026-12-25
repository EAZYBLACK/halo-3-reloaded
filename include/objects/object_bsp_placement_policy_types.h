#ifndef OBJECTS_OBJECT_BSP_PLACEMENT_POLICY_TYPES_H
#define OBJECTS_OBJECT_BSP_PLACEMENT_POLICY_TYPES_H

enum e_object_bsp_placement_policy
{
    _object_bsp_placement_policy_never = -1,
    _object_bsp_placement_policy_always = 0,
    _object_bsp_placement_policy_only_on_origin_bsp,
    _object_bsp_placement_policy_manual_bsp_flags,

    k_number_of_object_bsp_placement_policies
};

// What the map says about a placed object; the game turns it into one of the above when the object is made.
enum e_scenario_object_bsp_placement_policy
{
    _scenario_object_bsp_placement_default = 0,
    _scenario_object_bsp_placement_always,
    _scenario_object_bsp_placement_manual_flags,

    k_number_of_scenario_object_bsp_placement_policies
};

#endif // OBJECTS_OBJECT_BSP_PLACEMENT_POLICY_TYPES_H
