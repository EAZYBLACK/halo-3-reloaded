#ifndef SCENARIO_SCENARIO_ZONE_STATE_H
#define SCENARIO_SCENARIO_ZONE_STATE_H

#include <stddef.h>
#include "memory/data_types.h"

// Which parts of the level are in memory now, and which ones are still on their way.
struct s_scenario_zone_state
{
    bool using_designer_zones;
    unsigned long active_bsp_mask;
    unsigned long touched_bsp_mask;
    unsigned long active_designer_zone_mask;
    unsigned long active_cinematic_zone_mask;
    unsigned long pending_bsp_zone_mask;
    unsigned long pending_designer_zone_mask;
    unsigned long pending_cinematic_zone_mask;
};

typedef char scenario_zone_state_size[(sizeof(s_scenario_zone_state) == 0x20) ? 1 : -1];
typedef char scenario_zone_state_active_bsp_mask_offset[
    (offsetof(s_scenario_zone_state, active_bsp_mask) == 0x4) ? 1 : -1];
typedef char scenario_zone_state_touched_bsp_mask_offset[
    (offsetof(s_scenario_zone_state, touched_bsp_mask) == 0x8) ? 1 : -1];
typedef char scenario_zone_state_active_designer_zone_mask_offset[
    (offsetof(s_scenario_zone_state, active_designer_zone_mask) == 0xc) ? 1 : -1];
typedef char scenario_zone_state_active_cinematic_zone_mask_offset[
    (offsetof(s_scenario_zone_state, active_cinematic_zone_mask) == 0x10) ? 1 : -1];
typedef char scenario_zone_state_pending_bsp_zone_mask_offset[
    (offsetof(s_scenario_zone_state, pending_bsp_zone_mask) == 0x14) ? 1 : -1];
typedef char scenario_zone_state_pending_designer_zone_mask_offset[
    (offsetof(s_scenario_zone_state, pending_designer_zone_mask) == 0x18) ? 1 : -1];
typedef char scenario_zone_state_pending_cinematic_zone_mask_offset[
    (offsetof(s_scenario_zone_state, pending_cinematic_zone_mask) == 0x1c) ? 1 : -1];

#endif // SCENARIO_SCENARIO_ZONE_STATE_H
