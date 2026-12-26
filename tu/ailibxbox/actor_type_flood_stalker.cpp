// ailibxbox/actor_type_flood_stalker.obj: from the records 0x571b68 0x571c08 0x571c98 0x571ef0 0x571fc0 0x572058 0x572190 0x5722d0 0x572350 0x572358 0x572418 0x572580 0x572978 0x572aa0 0x572b00 0x572b38 0x572c20 0x572dd0 0x572e00 0x572e60 0x572e68
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "ai/character_morph_properties.h"
#include "ai/actor_type_flood_stalker_types.h"
#include "ai/prop_datum.h"
#include "ai/pathfinding_sector_types.h"
#include "ai/actor_datum.h"
#include "memory/tls_globals.h"
#include "memory/data_types.h"
#include <string.h>
#include "math/real_math_types.h"
#include "ai/sector_ref.h"
#include "game/game_time_types.h"
#include "objects/object_header.h"
#include "ai/behavior.h"
#include "ai/prop_ref_datum.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "units/unit_types.h"
#include "ai/ai.h"
#include "ai/props.h"
#include "ai/sector.h"
#include "ai/character_definitions.h"
#include "ai/pathfinding_utilities.h"
#include "ai/actor_type_flood_stalker.h"
#include "ai/actor_type_pureform.h"
#include "ai/actor_moving_functions.h"
#include "ai/actor_type_pureform.h"
struct s_behavior_input;
struct s_behavior_arguments;


#include "ai/firing_position_ref.h"
// @address 0x12e998 ?clear@c_destination_orders@@QAAXXZ
#include "ai/actor_moving.h"
#include "ai/behavior_info.h"
#include "ai/pureform_types.h"
#include "ai/actor_prop_ref_iterator.h"

#include "ai/actor_firing_position.h"
#include "ai/actor_behavior_state.h"
#include "ai/prop_view_inline.h"
#include "ai/firing_position_ref_inline.h"
#include "ai/pathfinding_data.h"
#include "ai/path_state.h"
#include "ai/actor_types.h"
// The stalker behaviors' data after the layer header.

class c_stalker_stalk_group_data : public c_behavior_state {
public:
    short looking_ticks;
};
class c_stalker_charge_recovery_data : public c_behavior_state {
public:
    union {
        real_point3d hint_vector;
        real_vector3d target_forward;
    };
};
struct s_behavior_input;
struct s_behavior_arguments;

namespace {



}
#include "ai/style_vector.h"
#include "ai/pureform_types.h"
// @address 0x532d18 ?character_definition_morph_properties_get@@YAPAUcharacter_morph_properties@@J@Z
// @address 0x525270 ?actor_set_pending_form_impl@@YA_NJW4e_pureform@@_NW4e_morph_priority@@1@Z
// @address 0xe2878 ?behavior_decide_sequential_looping@@YAFJFPAVc_behavior_state@@@Z
// @address 0x525408 ?character_get_form@@YA?AW4e_pureform@@J@Z
namespace {
static __forceinline actor_datum *stalker_actor_get(long index)
{
    return datum_get<actor_datum>(tls_actor_data(), index);
}
static __forceinline void actor_set_active_camo(long actor_index)
{
    actor_datum *actor = stalker_actor_get(actor_index);
    unit_datum *unit = OBJECT_GET(actor->unit_index, unit_datum, _object_mask_unit);
    if (*(long *)((char *)unit + unit->unit.motor_offset) == 0)
        global_behavior_info[_evasion_impulse].pointer->disallowed = g_action_selection_nonce;
    actor = stalker_actor_get(actor_index);
    if (actor->isolation_count > 0 && actor->isolation_count < 10)
        actor->isolation_count += 10;
}
}
namespace {
static __forceinline void *stalker_pureform_datum_get(s_data_array *array, long index, long size)
{
    return array->data + (index & 0xffff) * size;
}
static __forceinline e_pureform stalker_pureform_current_form(long actor_index)
{
    e_pureform form = _pureform_none;
    actor_datum *actor = (actor_datum *)stalker_pureform_datum_get(tls_actor_data(), actor_index, sizeof(actor_datum));
    if (((FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) | FLAG(_actor_pureform_ranged)) & (1 << actor->type)) != 0)
        form = character_get_form(actor->character_index);
    return form;
}
}
namespace {
static __forceinline void actor_type_flood_stalker_cancel_morph(long actor_index)
{
    actor_datum *actor = stalker_actor_get(actor_index);
    if (actor->morph.pending_form_is_default)
        actor->morph.currently_in_default_form = true;
    actor = stalker_actor_get(actor_index);
    actor->morph.pending_form = -1;
    actor->morph.pending_form_priority = -1;
    actor->morph.pending_form_is_default = false;
    actor->morph.pending_form_propagate = false;
}
static __forceinline bool actor_type_flood_stalker_path_executing(long actor_index)
{
    bool result = false;
    actor_datum *actor = stalker_actor_get(actor_index);
    if (actor->path.valid && actor->path_status == _path_status_executing)
        result = true;
    return result;
}
static __forceinline bool actor_type_flood_stalker_path_finished(long actor_index)
{
    actor_datum *actor = stalker_actor_get(actor_index);
    return actor->path_status == _path_status_finished;
}
static __forceinline long actor_type_flood_stalker_unit_type(long unit_index)
{
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    return *(long *)((char *)unit + unit->unit.motor_offset);
}
static __forceinline void actor_type_flood_stalker_path_result_reset(long actor_index, bool reset_time)
{
    actor_datum *actor = stalker_actor_get(actor_index);
    actor->path.valid = false;
    actor->path.ignorable_object_index = -1;
    actor->path.ignorable_object_flags.clear();
    if (reset_time)
    {
        actor->path_error_stage = _path_error_stage_none;
        actor->path_error_num_thresholds = 0;
    }
}
static __forceinline void actor_type_flood_stalker_path_clear(long actor_index)
{
    actor_datum *actor = stalker_actor_get(actor_index);
    actor_type_flood_stalker_path_result_reset(actor_index, true);
    actor->path_status = _path_status_undefined;
    actor->destination_orders.clear();
}
static __forceinline void actor_type_flood_stalker_actor_path_clear(actor_datum *actor)
{
    actor->path.valid = false;
    actor->path.ignorable_object_index = NONE;
    actor->path.ignorable_object_flags.clear();
    actor->path_error_stage = _path_error_stage_none;
    actor->path_error_num_thresholds = 0;
    actor->path_status = _path_status_undefined;
    actor->destination_orders.clear();
}
}
// @address 0x58b928 ?stealth_morph_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
short stealth_morph_get_desire(long actor_index, s_behavior_input const *input, s_behavior_arguments const *arguments)
{
    short desire = _desire_none;
    actor_datum *actor = stalker_actor_get(actor_index);
    if (actor->morph.pending_form != -1 && actor->pathfinding_timeslice)
    {
        switch ((unsigned long)actor->morph.pending_form)
        {
        case _pureform_ranged:
        case _pureform_tank:
            desire = _desire_important;
            break;
        case _pureform_stealth:
            if (actor->morph.pending_form_priority >= _morph_priority_order_change)
                desire = _desire_important;
            else
                actor_type_flood_stalker_cancel_morph(actor_index);
            break;
        }
    }
    return desire;
}

// @address 0x58b9c8 ?stealth_morph_next@@YAFJPAVc_behavior_state@@0@Z
short stealth_morph_next(long actor_index, c_behavior_state *data, c_behavior_state *next_data)
{
    short next = -2;
    actor_datum *actor = (actor_datum *)stalker_pureform_datum_get(tls_actor_data(), actor_index, sizeof(actor_datum));
    if (stalker_pureform_current_form(actor_index) != _pureform_stealth)
        next = -1;
    else if (actor->morph.pending_form == -1)
        next = -1;
    return next;
}

namespace {




static __forceinline actor_datum *actor_type_flood_stalker_path_actor_get(long index)
{
    return &((actor_datum *)tls_actor_data()->data)[(unsigned short)index];
}
static __forceinline bool actor_type_flood_stalker_path_check_finished(long index)
{
    return actor_type_flood_stalker_path_actor_get(index)->path_status == _path_status_finished;
}
static __forceinline bool actor_type_flood_stalker_path_check_executing(long index)
{
    actor_datum *a = actor_type_flood_stalker_path_actor_get(index);
    bool result = false;
    if (a->path.valid && a->path_status == _path_status_executing)
        result = true;
    return result;
}
static __forceinline pathfinding_sector *pathfinding_sector_get(c_sector_ref ref)
{
    pathfinding_data *data = pathfinding_data_get(ref.m_bsp_index);
    return &((pathfinding_sector *)data->sectors.address)[(short)ref.sector_index];
}
static __forceinline long actor_type_flood_stalker_path_object_type(long index)
{
    unit_datum *unit = OBJECT_GET(index, unit_datum, _object_mask_all);
    return *(long *)((char *)unit + unit->unit.motor_offset);
}
}
// @address 0x58ba58 ?pathfind_to_tank@@YA_NJPA_N@Z
bool pathfind_to_tank(long actor_index, bool * ready)
{
    actor_datum *a = actor_type_flood_stalker_path_actor_get(actor_index);
    bool result = true;
    actor_find_pathfinding_location(actor_index);
    if (a->pathfinding_timeslice)
    {
        result = false;
        long target = a->target_prop_index;
        if (target != -1)
        {
            c_destination_orders orders;
            memset(&orders.m_destination_action.m_alignment, 0, sizeof(orders.m_destination_action.m_alignment));
            memset(&orders.m_destination_action, 0, sizeof(orders.m_destination_action));
            memset(&orders, 0, sizeof(orders));
            orders.to_prop(target);
            result = ::actor_move(actor_index, &orders, (path_state *)0);
        }
    }
    if (actor_type_flood_stalker_path_check_finished(actor_index))
        *ready = true;
    else if (actor_type_flood_stalker_path_check_executing(actor_index) && a->sector_ref.valid())
    {
        pathfinding_sector *s = pathfinding_sector_get(a->sector_ref);
        if (s && (s->flags & FLAG(_sector_floor)))
        {
            actor_path *p = &a->path;
            bool all = true;
            short count = p->step_count;
            for (short i = 0; i < count; i++)
            {
                if (p->steps[i].sector_ref.valid())
                {
                    pathfinding_sector *sector_data = pathfinding_sector_get(p->steps[i].sector_ref);
                    all &= sector_data && (sector_data->flags & FLAG(_sector_floor));
                    if (!all)
                        break;
                }
            }
            *ready = all;
        }
    }
    if (a->unit_index != -1 && actor_type_flood_stalker_path_object_type(a->unit_index) == 7)
        *ready = false;
    return result;
}
// @address 0x58bcb0 ?stealth_morph_perform@@YA_NJPAVc_behavior_state@@@Z
bool stealth_morph_perform(long actor_index, c_behavior_state *data)
{
    bool should_morph = false;
    actor_datum *actor = stalker_actor_get(actor_index);
    short pending_form = actor->morph.pending_form;
    if (pending_form != _pureform_ranged && actor->morph.pending_form_priority < _morph_priority_order_change) {
        if (pending_form == _pureform_tank)
            pathfind_to_tank(actor_index, &should_morph);
        else
            should_morph = true;
    } else {
        if (actor->pathfinding_timeslice != 0)
            pureform_pathfind_to_firing_position(actor_index, (e_pureform)pending_form, &should_morph, 0, 0, true, true);
    }
    if (should_morph)
        actor_morph_impl(actor_index, (e_pureform)pending_form, actor->morph.pending_form_propagate, true);
    return true;
}
// @address 0x58bd80 ?pureform_stealth_active_camo_control_get_impulse@@YAFJPAVc_behavior_state@@@Z
short pureform_stealth_active_camo_control_get_impulse(long actor_index, c_behavior_state *new_data)
{
    actor_set_active_camo(actor_index);
    return -1;
}
// @address 0x58be18 ?pureform_stealth_damage_morph_get_impulse@@YAFJPAVc_behavior_state@@@Z
short pureform_stealth_damage_morph_get_impulse(long actor_index, c_behavior_state *new_data)
{
    actor_datum *actor = &((actor_datum *)tls_actor_data()->data)[(unsigned short)actor_index];
    character_morph_properties *properties = character_definition_morph_properties_get(actor->character_index);
    if (properties && actor->recent_body_damage > properties->stealth_damage_morph_damage_threshold)
    {
        bool player_present = false;
        prop_ref_datum *player_pref = 0;
        actor_prop_ref_iterator iterator;
        actor_datum *iter_actor = &((actor_datum *)tls_actor_data()->data)[(unsigned short)actor_index];
        iterator.next_index = iter_actor->first_prop_ref_index;
        prop_ref_datum *pref;
        while (true)
        {
            if (iterator.next_index != -1)
            {
                pref = &((prop_ref_datum *)tls_prop_ref_data()->data)[(unsigned short)iterator.next_index];
                iterator.next_index = pref->actor_next_prop_ref_index;
            }
            else
                pref = 0;
            if (pref == 0)
                break;
            if (pref->stimulus == _prop_stimulus_damage)
            {
                prop_datum *prop = datum_get<prop_datum>(tls_ai_prop_data(), pref->prop_index);
                if (prop->player)
                {
                    player_pref = pref;
                    player_present = true;
                    break;
                }
            }
        }
        if (player_present)
        {
            e_pureform form = player_pref->distance > properties->stealth_damage_morph_distance_threshold ? _pureform_ranged : _pureform_tank;
            if (::actor_allowed_to_morph(actor_index, false, form))
                actor_set_pending_form_impl(actor_index, form, true, _morph_priority_behavior, false);
        }
    }
    return -1;
}


// @address 0x58bf50 ?pureform_search_morph_get_impulse@@YAFJPAVc_behavior_state@@@Z
short pureform_search_morph_get_impulse(long actor_index, c_behavior_state *new_data)
{
    actor_datum *actor = stalker_actor_get(actor_index);
    if (behavior_search_get_desire(actor_index, 0, 0) > _desire_none && ::actor_allowed_to_morph(actor_index, false, _pureform_stealth) &&
        ((int)::actor_get_current_form(actor_index)) != _pureform_stealth && !motor_animation_busy(actor->unit_index))
    {
        prop_ref_datum *ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
        prop_view *view = prop_view_get(ref);
        if (!actor->morph.currently_in_default_form || view->last_visible_time > actor->morph.last_morph_time)
        {
            actor->search_areas_available = true;
            if (behavior_allowed_to_investigate(actor_index, actor->target_prop_index))
            {
                actor_morph_impl(actor_index, _pureform_stealth, false, false);
                return -1;
            }
            actor_prop_abandon_search(actor_index, actor->target_prop_index, 3);
        }
    }
    return -1;
}

// @address 0x58c090 ?stealth_stalk_relevant@@YAFJ@Z
short stealth_stalk_relevant(long actor_index)
{
    short result = _desire_none;
    int entry_index = datum_get<actor_datum>(tls_actor_data(), actor_index)->target_prop_index;
    if (entry_index != -1) {
        int datum_index = datum_get<prop_ref_datum>(tls_prop_ref_data(), entry_index)->tracking_index;
        if (datum_index != -1) {
            tracking_datum *datum = datum_get<tracking_datum>(tls_prop_data(), datum_index);
            prop_view *view = datum ? &datum->view : 0;
            if (view)
                result = _desire_important;
        }
    }
    return result;
}

// @address 0x58c110 ?behavior_stealth_stalk_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
short behavior_stealth_stalk_get_desire(long actor_index, s_behavior_input const *input, s_behavior_arguments const *arguments)
{
    return stealth_stalk_relevant(actor_index);
}

// @address 0x58c118 ?behavior_stealth_stalk_activate@@YA_NJPAVc_behavior_state@@@Z
bool behavior_stealth_stalk_activate(long actor_index, c_behavior_state *behavior_state)
{
    c_stalker_stalker_data *stalk = (c_stalker_stalker_data *)behavior_state;
    bool result = stealth_stalk_relevant(actor_index) > _desire_none;
    if (result)
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        prop_state *state = (prop_state *)prop_state_get_by_index(actor->target_prop_index);
        actor_type_flood_stalker_path_clear(actor_index);
        stalk->close = 0;
        stalk->unable_to_stalk_ticks = 0;
        stalk->target_aiming_vector = state->aiming_position;
    }
    return result;
}

namespace {


}
// @address 0x58c1d8 ?behavior_stealth_stalk_next@@YAFJPAVc_behavior_state@@0@Z
short behavior_stealth_stalk_next(long actor_index, c_behavior_state *data, c_behavior_state *next_data)
{
    short result = -1;
    if (stealth_stalk_relevant(actor_index))
    {
        actor_datum *actor = &((actor_datum *)tls_actor_data()->data)[(unsigned short)actor_index];
        character_morph_properties *properties =
            (character_morph_properties *)character_definition_morph_properties_get(actor->character_index);
        prop_ref_datum *ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
        prop_view *view = 0;
        if (ref->tracking_index != -1)
        {
            long offset = (ref->tracking_index << 8) & 0xffff00;
            tracking_datum *datum = (tracking_datum *)((char *)tls_prop_data()->data + offset);
            if (datum)
                view = &datum->view;
        }
        bool charge = false;
        result = -2;
        if (ref->status >= _prop_status_acknowledged && ref->status <= _prop_status_becoming_orphaned && actor->arrived && ref->distance < properties->stalk_range_max &&
            view->prop_class >= _prop_class_certain_orphan && view->quantized_facing >= _prop_facing_peripheral && view->awareness_of_me < 0.8f)
            charge = true;
        if (charge && ::behavior_melee_charge_get_desire(actor_index, 0, 0) > _desire_none)
            result = -1;
    }
    return result;
}

// @address 0x58c738 ?behavior_stealth_stalk_control@@YAXJPAVc_behavior_state@@@Z
void behavior_stealth_stalk_control(long actor_index, c_behavior_state *data)
{
    actor_datum *actor = stalker_actor_get(actor_index);
    if (actor->target_prop_index != -1)
    {
        prop_ref_datum *prop = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
        c_stalker_stalker_data *stalk_state = (c_stalker_stalker_data *)data;
        float distance = stalk_state->close ? 6.0f : 4.0f;
        if (prop->distance < distance)
            stalk_state->close = true;
        else
            stalk_state->close = false;
        if (actor_type_flood_stalker_unit_type(actor->unit_index) != 7)
        {
            actor->aim_type = _aim_type_facing;
            actor->aim_direction.to_movement();
        }
        else if (stalk_state->close)
        {
            actor->aim_type = _aim_type_facing_fixed;
            actor->aim_direction.to_target();
        }
        else if (actor_type_flood_stalker_path_executing(actor_index))
        {
            actor->aim_type = _aim_type_facing;
            actor->aim_direction.to_movement();
        }
        else
        {
            actor->aim_type = _aim_type_default;
            actor->aim_direction.to_target();
        }
    }
}
// @address 0x58c860 ?behavior_charge_recover_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
short behavior_charge_recover_get_desire(long actor_index, s_behavior_input const *input, s_behavior_arguments const *arguments)
{
    short desire = _desire_none;
    actor_datum *actor = stalker_actor_get(actor_index);
    if (actor->target_prop_index != -1)
    {
        prop_ref_datum *prop = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
        if (prop->distance < 3.0f)
            desire = _desire_important;
    }
    return desire;
}
// @address 0x58c8c0 ?behavior_charge_recover_next@@YAFJPAVc_behavior_state@@0@Z
short behavior_charge_recover_next(long actor_index, c_behavior_state *data, c_behavior_state *next_data)
{
    short next = actor_type_flood_stalker_path_finished(actor_index) ? -1 : -2;
    return next;
}
// @address 0x58cb90 ?behavior_charge_recover_control@@YAXJPAVc_behavior_state@@@Z
void behavior_charge_recover_control(long actor_index, c_behavior_state *data)
{
    actor_datum *actor = stalker_actor_get(actor_index);
    actor->aim_type = _aim_type_default;
    actor->aim_direction.to_movement();
}

// @address 0x58cbc0 ?behavior_stealth_stalk_group_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
short behavior_stealth_stalk_group_get_desire(long actor_index, s_behavior_input const *input, s_behavior_arguments const *arguments)
{
    actor_datum *actor = stalker_actor_get(actor_index);
    unsigned short desire = _desire_none;
    if (actor->target_prop_index != -1) {
        prop_ref_datum *prop = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
        if (prop->line_of_sight >= _ai_line_of_sight_occluded)
            desire = _desire_important;
    }
    return desire;
}

// @address 0x55a390 ?behavior_stealth_stalk_group_next@@YAFJPAVc_behavior_state@@0@Z
short behavior_stealth_stalk_group_next(long actor_index, c_behavior_state *data, c_behavior_state *next_state)
{
    return -2;
}

// @address 0x58cc30 ?behavior_stealth_stalk_group_decide@@YAFJFPAVc_behavior_state@@@Z
short behavior_stealth_stalk_group_decide(long actor_index, short layer, c_behavior_state *new_state_data)
{
    actor_datum *actor = &((actor_datum *)tls_actor_data()->data)[(unsigned short)actor_index];
    c_stalker_stalk_group_data *group_state = (c_stalker_stalk_group_data *)actor_behavior_state_get(actor, layer);
    if (group_state->selected_child != -1 &&
        actor_behavior_state_get(actor, (short)(layer + 1))->behavior_index == _melee_charge_behavior &&
        actor->target_prop_index != -1)
    {
        prop_ref_datum *ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
        if (ref->distance > 3.0f)
        {
            prop_view *view = prop_view_get(ref);
            bool fail = false;
            if (ref->stimulus == _prop_stimulus_damage || (view && view->quantized_facing <= _prop_facing_direct && view->prop_class >= _prop_class_attacking_enemy))
                fail = true;
            if (fail)
            {
                group_state->selected_child = -1;
                group_state->child_status = _behavior_status_failed;
                actor_datum *path_actor = &((actor_datum *)tls_actor_data()->data)[(unsigned short)actor_index];
                path_actor->path.valid = 0;
                path_actor->path.ignorable_object_index = -1;
                path_actor->path.ignorable_object_flags.clear();
                path_actor->path_error_stage = _path_error_stage_none;
                path_actor->path_error_num_thresholds = 0;
                path_actor->path_status = _path_status_undefined;
                path_actor->destination_orders.clear();
            }
        }
        else
        {
            group_state->looking_ticks = 0;
        }
    }
    else
    {
        group_state->looking_ticks = 0;
    }
    return behavior_decide_sequential_looping(actor_index, layer, new_state_data);
}

// 0x572b38 stealth stalk group activate: reset path, seed target from prop object
namespace {

}
// @address 0x58c8f8 ?behavior_charge_recover_activate@@YA_NJPAVc_behavior_state@@@Z
bool behavior_charge_recover_activate(long actor_index, c_behavior_state *data)
{
    c_stalker_charge_recovery_data *recover = (c_stalker_charge_recovery_data *)data;
    actor_datum *actor = stalker_actor_get(actor_index);
    actor->path.valid = false;
    actor->path.ignorable_object_index = -1;
    actor->path.ignorable_object_flags.clear();
    actor->path_error_stage = _path_error_stage_none;
    actor->path_error_num_thresholds = 0;
    actor->path_status = _path_status_undefined;
    actor->destination_orders.clear();
    prop_ref_datum *ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
    object_header_datum *header = object_header_get(ref->object_index);
    long object_index = ref->object_index;
    long object_type_bit = 1 << header->object_type;
    if ((object_type_bit & _object_mask_unit) != 0)
    {
        unit_datum *unit = (unit_datum *)header->datum;
        recover->hint_vector = unit->unit.aiming_vector_as_point;
    }
    else
    {
        real_vector3d up;
        object_get_orientation(object_index, &recover->target_forward, &up);
    }
    return true;
}

struct path_state;

// @address 0x58c9e0 ?behavior_charge_recover_perform@@YA_NJPAVc_behavior_state@@@Z
bool behavior_charge_recover_perform(long actor_index, c_behavior_state *data)
{
    c_stalker_charge_recovery_data *recover = (c_stalker_charge_recovery_data *)data;
    actor_datum *actor = stalker_actor_get(actor_index);
    if ((!actor_type_flood_stalker_path_executing(actor_index) || fp_ref_equals(actor->current_position_index, FP_REF_NONE)) &&
        actor->unit_index != -1 && !actor_type_flood_stalker_path_executing(actor_index) && actor->pathfinding_timeslice) {
        c_path_state path;
        bool found;
        long index;
        firing_position position;
        firing_position_evaluation_context context;
        memset(&context, 0, sizeof(context));
        context.allow_perch = true;
        context.find_path_direction_from_target = true;
        context.target_has_hint_vector = true;
        context.panic_minimum_distance = 5.0f;
        context.panic_minimum_target_distance = 8.0f;
        context.panic_ideal_target_distance = 15.0f;
        context.maximum_search_range = 50.0f;
        context.target_hint_position = recover->hint_vector;
        context.evaluation_mode = _firing_point_evaluation_mode_vehicle_cover;
        context.target_vector_avoid = false;
        firing_position_ref ref = actor_active_select_firing_position(actor_index, &context,
            &position, &index, (path_state *)path.m_path_state, &found);
        if (!fp_ref_equals(ref, FP_REF_NONE)) {
            path_state *path_arg = (path_state *)path.m_path_state;
            if (!found)
                path_arg = 0;
            actor_change_firing_position(actor_index, ref, &position, index, path_arg, true);
        }
    }
    return true;
}

static const float k_stalk_thwart_seconds = 3.0f;
// @address 0x58c340 ?behavior_stealth_stalk_perform@@YA_NJPAVc_behavior_state@@@Z
bool behavior_stealth_stalk_perform(long actor_index, c_behavior_state *behavior_state)
{
    c_stalker_stalker_data *stalk = (c_stalker_stalker_data *)behavior_state;
    actor_datum *actor = stalker_actor_get(actor_index);
    character_morph_properties *properties = character_definition_morph_properties_get(actor->character_index);
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
    if (actor->unit_index != -1 && !actor_type_flood_stalker_path_executing(actor_index) &&
        !fp_ref_equals(actor->current_position_index, FP_REF_NONE) &&
        OBJECT_GET(actor->unit_index, unit_datum, _object_mask_unit)->object.current_body_damage > 0.0f) {
        actor_discard_firing_position(actor_index, actor->current_position_index, false);
        actor_change_firing_position(actor_index, FP_REF_NONE, 0, -1, 0, true);
    }
    if (actor->pathfinding_timeslice) {
        firing_position_evaluation_context context;
        memset(&context, 0, sizeof(context));
        context.evaluation_mode = _firing_point_evaluation_mode_fight;
        context.flag_prefs = 6;
        context.manual_combat_range_min = properties ? properties->stalk_range_min : 3.0f;
        context.manual_combat_range_max = properties ? properties->stalk_range_max : 10.0f;
        context.manual_firing_range_max = properties ? properties->stalk_range_hard_max : 12.0f;
        context.allow_perch = true;
        context.maximum_search_range = 50.0f;
        if (actor_type_flood_stalker_path_finished(actor_index)) {
            prop_state *prop = prop_state_get(prop_ref);
            stalk->target_aiming_vector = prop->aiming_position;
        }
        context.find_path_direction_from_target = true;
        context.target_has_hint_vector = true;
        context.target_vector_avoid = true;
        context.target_line_of_sight_optional = true;
        context.target_hint_position = stalk->target_aiming_vector;
        if (actor_type_flood_stalker_path_executing(actor_index) && actor->destination_orders.m_destination_type == _destination_firing_position) {
            firing_position_ref previous = actor->destination_orders.m_firing_position;
            if (!fp_ref_equals(previous, FP_REF_NONE)) {
                context.former_position_valid = true;
                context.former_position_index = previous;
            }
        }
        c_path_state path;
        bool found;
        long previous_owner;
        firing_position position;
        firing_position_ref selected = actor_active_select_firing_position(actor_index, &context,
            &position, &previous_owner, (path_state *)path.m_path_state, &found);
        if (!fp_ref_equals(selected, FP_REF_NONE)) {
            selected = actor_change_firing_position(actor_index, selected, &position, previous_owner,
                found ? (path_state *)path.m_path_state : 0, true);
        }
    }
    if (!style_vector_test(166))
        return true;
    if (!actor_type_flood_stalker_path_executing(actor_index) && actor->sector_ref.valid())
        stalk->unable_to_stalk_ticks++;
    else {
        short timer = stalk->unable_to_stalk_ticks;
        if (timer > 0) {
            timer -= 2;
            stalk->unable_to_stalk_ticks = timer;
            if (timer < 0)
                stalk->unable_to_stalk_ticks = 0;
        }
    }
    if (stalk->unable_to_stalk_ticks > (long)((float)tls_game_time_globals()->tick_rate * k_stalk_thwart_seconds + 0.5f) &&
        properties && !motor_animation_busy(actor->unit_index)) {
        e_pureform form = _pureform_tank;
        if (prop_ref->distance > properties->stealth_damage_morph_distance_threshold)
            form = _pureform_ranged;
        actor_set_pending_form_impl(actor_index, form, false, _morph_priority_behavior, false);
    }
    return true;
}

// @address 0x54eed0 ?stealth_morph_activate@@YA_NJPAVc_behavior_state@@@Z
bool stealth_morph_activate(long actor_index, c_behavior_state *data)
{
    actor_type_flood_stalker_actor_path_clear(stalker_actor_get(actor_index));
    return true;
}

// @address 0x58cc20 ?behavior_stealth_stalk_group_activate@@YA_NJPAVc_behavior_state@@@Z
bool behavior_stealth_stalk_group_activate(long actor_index, c_behavior_state *data)
{
    c_stalker_stalk_group_data *group = static_cast<c_stalker_stalk_group_data *>(data);
    group->looking_ticks = 0;
    return true;
}

// @address 0x233de8 ?stealth_morph_control@@YAXJPAVc_behavior_state@@@Z
void stealth_morph_control(long, c_behavior_state *)
{
}

// @address 0x7e6284 ?pureform_search_morph_impulse@@3VBehavior_impulse@@A
Behavior_impulse pureform_search_morph_impulse = Behavior_impulse(_pureform_search_morph_impulse, k_behavior_always, pureform_search_morph_get_impulse);

// @address 0x7e625c ?pureform_stealth_active_camo_control_impulse@@3VBehavior_impulse@@A
Behavior_impulse pureform_stealth_active_camo_control_impulse = Behavior_impulse(_pureform_stealth_active_camo_control_impulse, k_behavior_always,
    pureform_stealth_active_camo_control_get_impulse);

// @address 0x7e6270 ?pureform_stealth_damage_morph_impulse@@3VBehavior_impulse@@A
Behavior_impulse pureform_stealth_damage_morph_impulse = Behavior_impulse(_pureform_stealth_damage_morph_impulse, k_behavior_always,
    pureform_stealth_damage_morph_get_impulse);

// @address 0x7e6298 ?pureform_stealth_stalk_behavior@@3VPrimitive_behavior@@A
Primitive_behavior pureform_stealth_stalk_behavior = Primitive_behavior(_pureform_stealth_stalk_behavior, BEHAVIOR_WHEN(BEHAVIOR_STATUS_FROM(_actor_combat_status_uninspected), k_behavior_on_foot),
    behavior_stealth_stalk_get_desire, behavior_stealth_stalk_next, behavior_stealth_stalk_activate, 0, -1,
    behavior_stealth_stalk_perform, behavior_stealth_stalk_control);

// @address 0x74cd50 ?behavior_stealth_stalk_group_children@@3PAUchild_entry@@A
child_entry behavior_stealth_stalk_group_children[3] = {
    { _pureform_stealth_stalk_behavior, 0, true, _check_type_always, -1, 0.0f },
    { _melee_charge_behavior, 0, true, _check_type_always, -1, 0.0f },
    { _pureform_stealth_charge_recover_behavior, 0, true, _check_type_always, -1, 0.0f },
};

// @address 0x7e6338 ?pureform_stealth_stalk_group_behavior@@3VMutex_group@@A
Mutex_group pureform_stealth_stalk_group_behavior = Mutex_group(_pureform_stealth_stalk_group_behavior, BEHAVIOR_WHEN(BEHAVIOR_STATUS_FROM(_actor_combat_status_uninspected), k_behavior_on_foot),
    behavior_stealth_stalk_group_get_desire, behavior_stealth_stalk_group_next, behavior_stealth_stalk_group_activate,
    0, -1, behavior_stealth_stalk_group_decide, 3, behavior_stealth_stalk_group_children);

// @address 0x7e62e8 ?pureform_stealth_charge_recover_behavior@@3VPrimitive_behavior@@A
Primitive_behavior pureform_stealth_charge_recover_behavior = Primitive_behavior(_pureform_stealth_charge_recover_behavior, BEHAVIOR_WHEN(BEHAVIOR_STATUS_FROM(_actor_combat_status_uninspected), k_behavior_on_foot),
    behavior_charge_recover_get_desire, behavior_charge_recover_next, behavior_charge_recover_activate, 0,
    -1, behavior_charge_recover_perform, behavior_charge_recover_control);

// @address 0x7e6210 ?pureform_stealth_morph_behavior@@3VPrimitive_behavior@@A
Primitive_behavior pureform_stealth_morph_behavior = Primitive_behavior(_pureform_stealth_morph_behavior, k_behavior_always, stealth_morph_get_desire,
    stealth_morph_next, stealth_morph_activate, 0, -1, stealth_morph_perform, stealth_morph_control);
