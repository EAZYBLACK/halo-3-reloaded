// ailibxbox/activities.obj: from the records 0x518b28 0x518b90 0x518ca8 0x518dd8
// @flags /TP /O2 /Oc
#include "memory/tls_globals.h"
#include "ai/behavior_posture.h"
#include "ai/behavior.h"
#include "ai/actor_stimulus.h"
#include "memory/data.h"
#include "tag_files/tag_types.h"
#include "ai/actor_datum.h"
#include "cseries/cseries.h"
// @address 0x532968 ?posture_info_get_by_name@@YAPAUs_posture_info@@H@Z
// @address 0x5329d0 activity_index_get_by_name
// @address 0x532ae8 ?actor_activity_set@@YA_NJFFF_N@Z
// @address 0x532c18 ?actor_get_patrol_block@@YAPAUs_tag_block@@JPAF@Z
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "ai/activities.h"
#include "ai/behavior_stimulus_types.h"
#include "ai/squad_definitions.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario.h"
#include "scenario/scenario_access.h"
#include "tag_files/tag_groups.h"
#include "game/game_time_inline.h"


extern "C" {
// @address 0x23200 k_behavior_posture_type_names

}
extern "C" {
// @address 0x23290 k_posture_variant_indices

}
// @address 0x23808 g_activity_info
// @rdata 0x82023808..0x82023a38
const s_activity_info g_activity_info[35] = {
    { _activity_type_none, _activity_default_stand, { 1, 2 } },
    { _activity_type_behavior, _activity_default_stand, { 1, 2 } },
    { _activity_type_behavior, _activity_default_stand, { 1, 2 } },
    { _activity_type_behavior, _activity_default_crouch, { 1, 2 } },
    { _activity_type_behavior, _activity_default_stand, { 1, 1 } },
    { _activity_type_behavior, _activity_default_crouch, { 1, 1 } },
    { _activity_type_posture, _activity_default_stand, { 1, 1 } },
    { _activity_type_posture, _activity_default_stand, { 1, 1 } },
    { _activity_type_posture, _activity_default_crouch, { 1, 1 } },
    { _activity_type_posture, _activity_default_stand, { 1, 1 } },
    { _activity_type_posture, _activity_default_stand, { 1, 1 } },
    { _activity_type_posture, _activity_default_stand, { 1, 1 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_crouch, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_crouch, { 1, 1 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_crouch, { 3, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_crouch, { 1, 0 } },
    { _activity_type_posture, _activity_default_crouch, { 1, 0 } },
    { _activity_type_posture, _activity_default_crouch, { 1, 0 } },
    { _activity_type_posture, _activity_default_crouch, { 1, 0 } },
    { _activity_type_posture, _activity_default_stand, { 1, 0 } },
    { _activity_type_posture, _activity_default_crouch, { 0, 0 } },
    { _activity_type_posture, _activity_default_crouch, { 3, 0 } }
};
// @rdata-end
// @address 0x74f784 ?g_activity_exit_combat_status@@3PAFA
short g_activity_exit_combat_status[4] = { 10, _actor_combat_status_alert, _actor_combat_status_certain, 10 };
extern "C" {
// @address 0x23a38 k_behavior_posture_info

}
extern "C" {
// @address 0x8b9e80 g_behavior_posture_variant_counts
short g_behavior_posture_variant_counts[35];
}

static __forceinline int activities_posture_out_of_range(short posture_index)
{
    if ((posture_index <= 0)) return 1;
    if ((posture_index >= 35)) return 1;
    return 0;
}


s_posture_info *posture_info_get_by_name(int key)
{
    s_posture_info *table = k_behavior_posture_info;
    s_posture_info *result = 0;
    int found = 0;
    short i = 0;
    do
    {
        if (table[i].posture_name == key)
            found = i;
        i = (short)(i + 1);
    } while (i < 60);
    if (found != 0)
        result = &table[found];
    return result;
}

unsigned char activity_index_get_by_name(int activity_name, short *activity_index_ref, short *variant_index_ref)
{
    short posture_scan_index;
    const long *posture_variant_table;
    short variant_count;
    short variant_scan_index;
    int variant_info_index;
    unsigned char matched;
    short posture_index;
    short variant_index;
    matched = 0;
    posture_index = 0;
    do
    {
        posture_scan_index = posture_index;
        if (posture_scan_index >= 35)
            break;
        if (activity_name == k_behavior_posture_type_names[posture_scan_index]) {
            if (activity_index_ref != NULL) {
                *activity_index_ref = posture_index;
            }
            if (variant_index_ref != NULL) {
                *variant_index_ref = -1;
            }
            matched = 1;
        } else {
            variant_index = 0;
            posture_variant_table = k_posture_variant_indices[posture_scan_index];
            if (!matched) {
                variant_count = g_behavior_posture_variant_counts[posture_scan_index];
                do {
                    variant_scan_index = variant_index;
                    if (variant_scan_index >= variant_count)
                        break;
                    variant_info_index = posture_variant_table[variant_scan_index];
                    if (k_behavior_posture_info[variant_info_index].posture_name == activity_name) {
                        if (activity_index_ref != NULL) {
                            *activity_index_ref = posture_index;
                        }
                        if (variant_index_ref != NULL) {
                            *variant_index_ref = variant_index;
                        }
                        matched = 1;
                    }
                    variant_index = (short)(variant_scan_index + 1);
                } while (!matched);
            }
        }
        posture_index = (short)(posture_scan_index + 1);
    } while (!matched);
    return matched;
}

bool actor_activity_set(long actor_datum_index, short new_activity_index, short variant_index, short point_set_index, bool starting_location_activity)
{
    short activity_index = new_activity_index;
    bool result = false;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_datum_index);
    if (!activities_posture_out_of_range(activity_index)) {
        if (g_activity_info[activity_index].type == _activity_type_posture) {
            if (g_behavior_posture_variant_counts[activity_index] > 0) {
                if (variant_index < 0 || variant_index >= g_behavior_posture_variant_counts[activity_index])
                    variant_index = 0;
                result = true;
            }
        } else {
            variant_index = -1;
            result = true;
        }
    }
    if (result) {
        actor->activity_index = new_activity_index;
        actor->activity_variant_index = variant_index;
        actor->activity_point_set_index = point_set_index;
        actor->starting_location_activity = starting_location_activity;
        stimulus_register(actor_datum_index, _stimulus_activity,
            (short)game_seconds_to_ticks_round(0.2f), _desire_important);
    }
    return result;
}

s_tag_block *actor_get_patrol_block(long actor_index, short *mode_ref)
{
    s_tag_block *patrol_block = 0;
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);

    if (mode_ref)
        *mode_ref = NONE;

    if (actor->activity_index > 0 && (unsigned short)actor->activity_point_set_index != 0xffff && actor->squad_index != NONE)
    {
        squad_definition *squad = (squad_definition *)tag_block_get_element_with_size(
            &global_scenario_get()->ai_squads, actor->squad_index & 0xffff, sizeof(squad_definition));
        if (actor->fire_team_index >= 0 && actor->fire_team_index < squad->fire_teams.count)
        {
            s_fire_team_definition *cell = (s_fire_team_definition *)tag_block_get_element_with_size(
                &squad->fire_teams, actor->fire_team_index, sizeof(s_fire_team_definition));
            if (actor->starting_location_activity)
            {
                if (actor->starting_location_index >= 0 && actor->starting_location_index < cell->starting_locations.count)
                {
                    actor_starting_location_definition *starting_location = (actor_starting_location_definition *)tag_block_get_element_with_size(
                        &cell->starting_locations, actor->starting_location_index, sizeof(actor_starting_location_definition));
                    patrol_block = &starting_location->patrol_points;
                    if (mode_ref)
                        *mode_ref = starting_location->patrol_mode;
                }
            }
            else
            {
                patrol_block = &cell->patrol_points;
                if (mode_ref)
                    *mode_ref = cell->patrol_mode;
            }
        }
    }
    return patrol_block;
}
