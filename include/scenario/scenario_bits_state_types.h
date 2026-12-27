#ifndef SCENARIO_SCENARIO_BITS_STATE_TYPES_H
#define SCENARIO_SCENARIO_BITS_STATE_TYPES_H

struct s_scenario_zone_change
{
    unsigned long original_designer_zone_mask;
    unsigned long original_cinematic_zone_mask;
    unsigned long new_designer_zone_mask;
    unsigned long new_cinematic_zone_mask;
};

#endif // SCENARIO_SCENARIO_BITS_STATE_TYPES_H
