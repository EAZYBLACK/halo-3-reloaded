#ifndef SCENARIO_SCENARIO_BITS_CHANGE_TYPES_H
#define SCENARIO_SCENARIO_BITS_CHANGE_TYPES_H

struct s_scenario_zone_activation
{
    unsigned long deactivating_designer_zone_mask;
    unsigned long activating_designer_zone_mask;
    unsigned long deactivating_cinematic_zone_mask;
    unsigned long activating_cinematic_zone_mask;
};

#endif // SCENARIO_SCENARIO_BITS_CHANGE_TYPES_H
