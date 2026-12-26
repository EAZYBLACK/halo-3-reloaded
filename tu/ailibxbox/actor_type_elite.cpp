// ailibxbox/actor_type_elite.obj: from the records data
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "ai/behavior_info.h"
#include "ai/actor_datum.h"

// @address 0x7e5fb8 ?charge_when_cornered_impulse@@3VBehavior_impulse@@A
Behavior_impulse charge_when_cornered_impulse = Behavior_impulse(_charge_when_cornered_impulse, BEHAVIOR_WHEN(BEHAVIOR_STATUS_FROM(_actor_combat_status_definite), k_behavior_on_foot), berserk_get_impulse);
