#ifndef SCENARIO_SOFT_CEILING_STATE_H
#define SCENARIO_SOFT_CEILING_STATE_H

// One bit per soft ceiling: set while it is switched on.
extern __declspec(thread) unsigned long *g_scenario_soft_ceilings_globals;

#endif
