// ailibxbox/actor_types.obj: from the records 0x505b80
// @flags /TP /O2 /Oc
#include "memory/tls_globals.h"
#include "ai/actor_datum.h"
#include "ai/squad_types.h"

#include <string.h>
#include "ai/objectives.h"
#include "ai/squads.h"
#include "ai/actor_types.h"
#include "ai/objective_runtime.h"
#include "ai/objective_definitions.h"
#include "ai/objective_access.h"
#include "memory/data.h"
#include "ai/behavior.h"
extern "C" {
// @address 0x22bfc k_behavior_follow_ranges
const float k_behavior_follow_ranges[2] = { 16.0f, 100.0f };
}
// @address 0x242c4 ?g_actor_type_default_team@@3QBFB
// @rdata 0x820242c4..0x8202432c
const short g_actor_type_default_team[] = {
    _campaign_team_covenant,  // _actor_elite
    _campaign_team_prophet,   // _actor_jackal
    _campaign_team_covenant,  // _actor_grunt
    _campaign_team_covenant,  // _actor_hunter
    _campaign_team_covenant,  // _actor_engineer
    _campaign_team_covenant,  // _actor_assassin
    _campaign_team_player,    // _actor_player
    _campaign_team_human,     // _actor_marine
    _campaign_team_human,     // _actor_crew
    _campaign_team_flood,     // _actor_combat_form
    _campaign_team_flood,     // _actor_infection_form
    _campaign_team_flood,     // _actor_carrier_form
    _campaign_team_sentinel,  // _actor_monitor
    _campaign_team_sentinel,  // _actor_sentinel
    NONE,                     // _actor_none
    _campaign_team_covenant,  // _actor_mounted_weapon
    _campaign_team_prophet,   // _actor_brute
    _campaign_team_prophet,   // _actor_prophet
    _campaign_team_prophet,   // _actor_bugger
    _campaign_team_flood,     // _actor_juggernaut
    _campaign_team_flood,     // _actor_pureform_stealth
    _campaign_team_flood,     // _actor_pureform_tank
    _campaign_team_flood,     // _actor_pureform_ranged
    _campaign_team_covenant,  // _actor_scarab
    _campaign_team_sentinel,  // _actor_guardian
    _campaign_team_default,   // one past the last
};
// @address 0x242f8 ?g_actor_type_leader_type@@3QBFB
const short g_actor_type_leader_type[] = {
    -1, -1, _actor_elite, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, _actor_prophet, -1, -1, -1, -1, -1, -1, -1, -1, 0
};
// @rdata-end
// @address 0x51f9c0 ?actor_is_leader@@YA_NJJ@Z
bool actor_is_leader(long follower_actor_index, long leader_actor_index)
{
    actor_datum *leader = datum_get<actor_datum>(tls_actor_data(), leader_actor_index);
    actor_datum *member = datum_get<actor_datum>(tls_actor_data(), follower_actor_index);
    bool result = false;
    if (leader->squad_index != -1 && member->squad_index != -1) {
        squad_datum *leader_squad = datum_get<squad_datum>(tls_squad_data(), leader->squad_index);
        squad_datum *member_squad = datum_get<squad_datum>(tls_squad_data(), leader->squad_index);
        if (::squad_valid_task(leader_squad) &&
            ::squad_get_task(leader_squad) == ::squad_get_task(member_squad) &&
            objective_get_task_record(leader_squad->objective_index, leader_squad->task_index)->leader == leader_actor_index)
            result = true;
    }
    return result;
}
