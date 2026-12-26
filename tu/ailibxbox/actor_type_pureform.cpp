// ailibxbox/actor_type_pureform.obj: from the records 0xc8898 0xcb910 0xd0a78 0x50b430 0x50b490 0x50b5c8 0x50b640 0x50b6e8 0x50b800 0x50b920 0x50c148 0x50c2b8 0x50c3b0 0x50c430 0x50c7a8
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "ai/behavior_info.h"
#include "memory/data.h"
#include "ai/objective_definitions.h"
#include "ai/squad_data.h"
#include "ai/character_morph_properties.h"
#include "scenario/scenario.h"
#include "math/real_math_types.h"
#include "math/point_math.h"
#include "ai/actor_firing_position.h"
#include "math/real_math.h"
#include "ai/sector_ref.h"
#include "units/action_request.h"
#include "units/motor_enums.h"
#include "units/motor_program_state.h"
#include "objects/object_placement.h"
#include "ai/clump_datum.h"
#include "ai/actor_datum.h"
#include "ai/squad_types.h"
#include "ai/actors.h"
#include "motor/action_system.h"
#include "motor/motor_animation.h"
#include "motor/mover_action_state.h"
#include "objects/objects.h"
#include "ai/actor_type_pureform.h"
#include "ai/actor_type_flood_types.h"
#include "ai/path_types.h"
#include "ai/ai.h"
#include "ai/ai_script.h"
#include "ai/behavior.h"
#include "ai/actor_behavior_state.h"
#include "ai/sector.h"
#include "ai/squads.h"
#include "objects/widgets/muffins.h"
#include "units/unit_dialogue.h"
#include "ai/ai_actions.h"
#include "ai/character_definitions.h"
#include "ai/prop_ref_datum.h"
#include "units/unit_types.h"
#include "units/biped_types.h"
#include "physics/character_physics_mode_ground_datum.h"
#include "ai/firing_position_definition.h"
#include "objects/object_datum.h"
#include "ai/Zone.h"
#include "ai/zone_access.h"
#include "ai/firing_position_ref.h"
#include "ai/firing_position_ref_inline.h"
#include "memory/data_types.h"
#include "ai/pathfinding_sector_types.h"
#include "memory/tls_globals.h"
#include "ai/actor_globals.h"
#include "ai/squad_iterator_types.h"
#include "game/game_globals.h"
// match: 0x525760: precise rounding keeps game_seconds_to_ticks_round as fmuls+fadds, not fmadds
#pragma float_control(precise, on, push)
#include "game/game_time_inline.h"
// match: 0x525760: precise rounding keeps game_seconds_to_ticks_round as fmuls+fadds, not fmadds
#pragma float_control(pop)
#include "ai/ai_globals_definition.h"
#include "ai/pureform_types.h"
#include <string.h>
#include <math.h>
#include <float.h>
#include "ai/actor_type_pureform_globals.h"
#include "math/real_math_constants.h"
#include "ai/clump.h"
#include "ai/clump_iterator.h"
#include "tag_files/tag_groups.h"
#include "scenario/scenario_tag.h"
#include "ai/pathfinding_data.h"
#include "ai/path_state.h"
#include "ai/actor_types.h"

struct s_pureform_distribution {
    short counts[3];
};
// @address 0x525270 ?actor_set_pending_form_impl@@YA_NJW4e_pureform@@_NW4e_morph_priority@@1@Z
// @address 0x5252d0 ?actor_morph_impl@@YA_NJW4e_pureform@@_N1@Z
// @address 0x525480 ?actor_morph_inhibited@@YA_NJW4e_pureform@@@Z
// @address 0x525408 ?character_get_form@@YA?AW4e_pureform@@J@Z
// @address 0x5261f0 ?pureform_default_form_get_impulse@@YAFJPAVc_behavior_state@@@Z
// @address 0x5260f8 ?pureform_arrival_morph_get_impulse@@YAFJPAVc_behavior_state@@@Z
// @address 0x5265e8 ?ai_scripting_morph@@YA_NJF@Z
// @address 0x525640 ?actor_is_morphing@@YA_NJPAW4e_pureform@@0PA_N@Z

// @address 0xfdec0 ?action_submit@@YA_NJPBUaction_request@@@Z
// @address 0x532d18 ?character_definition_morph_properties_get@@YAPAUcharacter_morph_properties@@J@Z
// @address 0xb0318 ?action_executing@@YA_NJW4e_action@@@Z


/* Tests the squad task inhibition bit for an actor pureform. */


bool actor_set_pending_form_impl(long actor_index, e_pureform form, bool propagate, e_morph_priority priority, bool form_is_default)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool result = false;
    if (actor->morph.pending_form_priority <= priority) {
        actor->morph.pending_form = (short)form;
        actor->morph.pending_form_priority = (short)priority;
        actor->morph.pending_form_is_default = form_is_default;
        actor->morph.pending_form_propagate = propagate;
        if (form_is_default) {
            actor->morph.default_form = (short)form;
        }
        result = true;
    }
    return result;
}

// 0x50b490

static __forceinline e_pureform actor_type_pureform_get_current_form(long actor_index)
{
    long form = -1;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (((1 << actor->type) & (FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) | FLAG(_actor_pureform_ranged))) != 0)
        form = character_get_form(actor->character_definition_index);
    return (e_pureform)form;
}

static __forceinline void actor_type_pureform_clear_pending_form(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor->morph.pending_form = -1;
    actor->morph.pending_form_priority = -1;
    actor->morph.pending_form_is_default = false;
    actor->morph.pending_form_propagate = false;
}

static __forceinline void actor_type_pureform_action_new(action_request *request, e_action action)
{
    memset(request, 0, sizeof(*request));
    request->type = action;
}

bool actor_morph_impl(long actor_index, e_pureform form, bool propagate, bool morph_to_pending)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    character_morph_properties *properties = character_definition_morph_properties_get(actor->character_definition_index);
    e_pureform current_form = actor_type_pureform_get_current_form(actor_index);
    bool result = false;
    if (current_form != form) {
        if (properties && properties->morph_reference[form].index != actor->character_definition_index) {
            action_request request;
            actor_type_pureform_action_new(&request, _action_morph);
            request.morph.character_definition_index = properties->morph_reference[form].index;
            request.morph.muffin_definition_index = properties->morph_time;
            request.morph.target_form = (char)form;
            request.morph.propagate = propagate;
            request.morph.morph_to_pending = morph_to_pending;
            request.morph.hostile = false;
            result = action_submit(actor->unit_index, &request);
        }
    } else {
        if (morph_to_pending) {
            if (actor->morph.pending_form_is_default)
                actor->morph.currently_in_default_form = true;
            actor_type_pureform_clear_pending_form(actor_index);
        }
        result = true;
    }
    return result;
}

// 0x50b5c8
e_pureform character_get_form(long character_definition_index)
{
    long result = -1;
    s_tag_reference *entries = (s_tag_reference *)character_definition_morph_properties_get(character_definition_index);
    if (entries) {
        for (short i = 0; i < 3; i++) {
            if (entries[i].index == character_definition_index) {
                result = i;
                break;
            }
        }
    }
    return (e_pureform)result;
}

bool actor_morph_inhibited(long actor_index, e_pureform target_form)
{
    bool result = 0;
    long squad_index = datum_get<actor_datum>(actor_data, actor_index)->squad_index;
    if (squad_index != -1) {
        s_task *task_flags = ::squad_get_task(
            datum_get<squad_datum>(squad_data, squad_index));
        if (task_flags)
            result = ((1 << ((short)target_form + 6)) & task_flags->inhibitions) != 0;
    }
    return result;
}

// 0x50c3b0
short pureform_default_form_get_impulse(long actor_index, c_behavior_state *behavior_state)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->situation.highest_prop_class <= _prop_class_disregarded_orphan && actor->morph.currently_in_default_form == 0) {
        if (actor->morph.pending_form != actor->morph.default_form) {
            actor_set_pending_form_impl(actor_index, (e_pureform)actor->morph.default_form, false, _morph_priority_behavior, true);
        }
    }
    return -1;
}

// @address 0xd86b8 ?actor_get_current_form@@YA?AW4e_pureform@@J@Z
enum e_pureform actor_get_current_form(long actor_index)
{
  actor_datum *actor;
  int result;
  result = -1;
  actor = datum_get<actor_datum>(actor_data, actor_index);
  if ((int)((1 << ((int)actor->type) & (FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) | FLAG(_actor_pureform_ranged)))) != 0) {
    result = character_get_form(actor->character_definition_index);
  }
  return (e_pureform)result;
}

// @address 0xdb730 actor_pureform_get_firing_point_selection_form
extern "C" int actor_pureform_get_firing_point_selection_form(int actor_index)
{
    int result = -1;
    actor_datum *player = datum_get<actor_datum>(actor_data, actor_index);
    if (((1 << player->type) & (FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) | FLAG(_actor_pureform_ranged))) != 0) {
        short index = player->morph.pending_form;
        if (index != -1) {
            if (player->morph.pending_form_is_default)
                result = index;
        } else if (player->morph.currently_in_default_form) {
            result = ((int)::actor_get_current_form(actor_index));
        }
    }
    return result;
}

// @address 0x3b08c k_real_math_origin3d
inline long pureform_motor_program(long unit_index)
{
    unit_datum *object = (unit_datum *)((object_header_datum *)object_header_data->data)[(unsigned short)unit_index].datum;
    return ((c_motor_program_state *)((char *)object + object->unit.motor_state_offset))->m_program_type;
}
// @address 0x525528 ?actor_allowed_to_morph@@YA_NJ_NW4e_pureform@@@Z
bool actor_allowed_to_morph(long actor_index, bool lenient, enum e_pureform target_form)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (g_morph_disallowed || actor->morph.morph_delay_ticks > 0)
        return false;
    long unit_index = actor->unit_index;
    if (unit_index == -1 || action_executing(unit_index, _action_morph) || (unsigned short)actor->morph.pending_form != 0xffff)
        return false;
    bool result = !actor_morph_inhibited(actor_index, (e_pureform)((long)target_form));
    if (result) {
        long motor_program = pureform_motor_program(unit_index);
        if (motor_program == _motor_program_biped_climb) {
            if (((int)::actor_get_current_form(actor_index)) == _pureform_stealth && ((long)target_form) == _pureform_ranged)
                result = true;
            else if (((int)::actor_get_current_form(actor_index)) == _pureform_ranged && ((long)target_form) == _pureform_stealth)
                result = true;
            else result = false;
        } else if (motor_program != _motor_program_biped_ground)
            result = false;
    }
    return result;
}

bool actor_is_morphing(long actor_index, e_pureform *current_form, e_pureform *target_form, bool *propagate)
{
    bool result = false;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (current_form) {
        long form = -1;
        if (((1 << actor->type) & (FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) | FLAG(_actor_pureform_ranged))) != 0)
            form = character_get_form(actor->character_definition_index);
        *current_form = (e_pureform)form;
    }
    if (target_form)
        *target_form = _pureform_none;
    if (propagate)
        *propagate = false;
    long unit_index = actor->unit_index;
    if (unit_index != -1 && (action_executing(unit_index, _action_morph) || action_executing(unit_index, _action_hostile_morph))) {
        unit_datum *object = (unit_datum *)datum_get<object_header_datum>(object_header_data, unit_index)->datum;
        s_action_state *motor = (s_action_state *)((char *)object + object->unit.action_offset);
        long tag = motor->morph_character_definition_index;
        if (tag != -1 && target_form)
            *target_form = character_get_form(tag);
        if (propagate)
            *(unsigned char *)propagate = motor->morph_propagate;
        result = true;
    }
    return result;
}

static __forceinline actor_datum *actor_type_pureform_clump_actor_iterator_next(clump_actor_iterator *iterator)
{
    actor_datum *result = 0;
    if (iterator->next_index != -1) {
        result = datum_get<actor_datum>(actor_data, iterator->next_index);
        iterator->index = iterator->next_index;
        iterator->next_index = result->clump_next_actor_index;
    }
    return result;
}

// @address 0x525f88 ?group_morph_get_impulse@@YAFJPAVc_behavior_state@@@Z
short group_morph_get_impulse(long actor_index, c_behavior_state *behavior_state)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    character_morph_properties *properties = character_definition_morph_properties_get(actor->character_definition_index);
    if (properties && actor->clump_index != -1) {
        short current_form = (short)((int)::actor_get_current_form(actor_index));
        clump_actor_iterator iterator;
        clump_actor_iterator_new(&iterator, actor->clump_index);
        short result = -1;
        actor_datum *other;
        while ((other = actor_type_pureform_clump_actor_iterator_next(&iterator)) != 0) {
            if (distance3d(&actor->position.body_position, &other->position.body_position) >= properties->group_morph_distance)
                continue;
            e_pureform pureform = _pureform_none;
            e_pureform pureform2 = _pureform_none;
            bool immediate = false;
            if (actor_is_morphing(iterator.index, &pureform, &pureform2, &immediate)
                && immediate
                && pureform2 != -1
                && pureform2 != (e_pureform)current_form
                && pureform2 != _pureform_stealth
                && ::actor_allowed_to_morph(actor_index, false, (e_pureform)(long)pureform2)) {
                result = (short)pureform2;
                break;
            }
        }
        if (result != -1)
            actor_morph_impl(actor_index, (e_pureform)result, true, false);
    }
    return -1;
}

// @address 0x36b8a0 ?motor_animation_busy@@YA_NJ@Z
short pureform_arrival_morph_get_impulse(long actor_index, c_behavior_state *behavior_state)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    unsigned short pending_form = (unsigned short)actor->morph.pending_form;
    if (pending_form != 0xffff && actor->morph.pending_form_priority == _morph_priority_order_change) {
        long unit_index = actor->unit_index;
        if (!motor_animation_busy(unit_index) && actor->arrived != 0) {
            if ((short)pending_form != ((int)::actor_get_current_form(actor_index))) {
                if (!(pureform_motor_program(unit_index) == _motor_program_biped_climb && (short)pending_form == 1)) {
                    long tag = actor->character_definition_index;
                    character_morph_properties *properties = character_definition_morph_properties_get(tag);
                    if (properties && properties->morph_reference[(short)pending_form].index != tag)
                        actor_morph_impl(actor_index, (e_pureform)(short)pending_form, false, true);
                }
            }
        }
    }
    return -1;
}

// @address 0xe4db0 ?ai_index_actor_iterator_new@@YAXJPAUai_index_actor_iterator@@@Z
// @address 0xe4e90 ?ai_index_actor_iterator_next@@YAPAUactor_datum@@PAUai_index_actor_iterator@@@Z
bool ai_scripting_morph(long ai_index, short form)
{
    bool result = false;
    if (form >= 0 && form < k_pureform_count) {
        ai_index_actor_iterator iterator;
        ai_index_actor_iterator_new(ai_index, &iterator);
        actor_datum *actor;
        while ((actor = (actor_datum *)ai_index_actor_iterator_next(&iterator)) != 0) {
            character_morph_properties *properties = character_definition_morph_properties_get(actor->character_definition_index);
            long iterated_actor_index = iterator.actor_index;
            e_pureform current_form = actor_type_pureform_get_current_form(iterated_actor_index);
            if (properties && current_form != -1)
                result |= actor_morph_impl(iterated_actor_index, (e_pureform)form, false, false);
        }
    }
    return result;
}













extern "C" {
// @address 0x7e69d4 pureform_preferences
s_pureform_preferences pureform_preferences[3] = {
    { 5.0f, { _pureform_tank, _pureform_stealth, _pureform_ranged } },
    { 10.0f, { _pureform_stealth, _pureform_tank, _pureform_ranged } },
    { FLT_MAX, { _pureform_ranged, _pureform_stealth, _pureform_tank } },
};
}

// @address 0x8e69b0 g_morph_disallowed
bool g_morph_disallowed;

static __forceinline bool actor_type_pureform_set_pending_form_impl(
    long actor_index, e_pureform form, bool force, e_morph_priority priority, bool immediate)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool result = false;
    if (actor->morph.pending_form_priority <= priority) {
        actor->morph.pending_form = (short)form;
        actor->morph.pending_form_priority = (short)priority;
        actor->morph.pending_form_is_default = immediate;
        actor->morph.pending_form_propagate = force;
        if (immediate) {
            actor->morph.default_form = (short)form;
        }
        result = true;
    }
    return result;
}

static __forceinline void actor_type_pureform_squad_actor_iterator_new(squad_actor_iterator *iterator, long squad_index, bool active_only)
{
    if (ai_globals->ai_initialized_for_map) {
        iterator->squad_index = squad_index;
        iterator->index = -1;
        iterator->active_only = active_only;
        if (squad_index == -1) {
            iterator->next_index = ai_globals->first_squadless_actor_index;
        } else {
            squad_datum *squad = datum_get<squad_datum>(squad_data, squad_index);
            iterator->next_index = squad->first_actor_index;
        }
    }
}

static __forceinline float actor_type_pureform_redistribution_distance3d(const real_point3d *a, const real_point3d *b)
{
    real_vector3d v;
    vector_from_points3d(a, b, &v);
    return sqrtf(v.i * v.i + (v.j * v.j + v.k * v.k));
}

// @address 0x525760 ?squad_handle_morph_redistribution@@YAXJPAUs_pureform_distribution@@PAUs_tag_block@@@Z
void squad_handle_morph_redistribution(long squad_index, s_pureform_distribution *distribution, s_tag_block *area_set)
{
    short pureform_count = 0;
    squad_datum *squad = datum_get<squad_datum>(squad_data, squad_index);
    s_task *task = ::squad_get_task(squad);

    if (task != 0) {
        if (TEST_BIT(task->inhibitions, _inhibit_pureform_stalker_bit) && TEST_BIT(task->inhibitions, _inhibit_pureform_ranged_bit) && TEST_BIT(task->inhibitions, _inhibit_pureform_tank_bit))
            return;

        squad_actor_iterator iterator;
        squad_actor_iterator_new(&iterator, squad_index, true);
        actor_datum *actor;
        while ((actor = (actor_datum *)::squad_actor_iterator_next(&iterator)) != 0) {
            if (((1 << actor->type) & (FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) | FLAG(_actor_pureform_ranged))) == 0)
                continue;

            pureform_count++;
            short current_form = (short)actor_type_pureform_get_current_form(iterator.index);
            if (TEST_BIT(task->inhibitions, current_form + 6)) {
                float distance = 0.0f;
                if (actor->target_prop_index != NONE)
                    distance = datum_get<prop_ref_datum>(prop_ref_data, actor->target_prop_index)->distance;

                actor_type_pureform_clear_pending_form(iterator.index);
                for (short range = 0; range < 3; range++) {
                    if (distance < pureform_preferences[range].distance) {
                        for (short i = 0; i < 3; i++) {
                            if (!TEST_BIT(task->inhibitions, (short)pureform_preferences[range].preferences[i] + 6)) {
                                actor_type_pureform_set_pending_form_impl(
                                    iterator.index, pureform_preferences[range].preferences[i], false, _morph_priority_order_change, true);
                                break;
                            }
                        }
                        break;
                    }
                }
            } else if (actor->morph.pending_form != NONE && TEST_BIT(task->inhibitions, actor->morph.pending_form + 6)) {
                actor_type_pureform_clear_pending_form(iterator.index);
            }
        }
    }

    if (distribution != 0) {
        short counts[3];
        short desired_counts[3] = {
            distribution->counts[0],
            distribution->counts[1],
            distribution->counts[2],
        };
        real_point3d centers[3];

        for (short i = 0; i < 3; i++) {
            centers[i] = k_real_math_origin3d;
            counts[i] = 0;
        }

        for (short i = 0; i < area_set->count; i++) {
            s_area_reference *reference = TAG_BLOCK_GET_ELEMENT(area_set, i, s_area_reference);
            if (reference->zone_index != NONE && reference->area_index != NONE) {
                zone_definition *zone = zone_definition_get((unsigned short)reference->zone_index);
                area_definition *area = TAG_BLOCK_GET_ELEMENT(&zone->areas, reference->area_index, area_definition);
                if (area->count > 0) {
                    for (short form = 0; form < k_pureform_count; form++) {
                        if (reference->character_flags == 0 || TEST_BIT(reference->character_flags, form)) {
                            add_points3d(&centers[form], &area->mean_point.m_point, &centers[form]);
                            counts[form]++;
                        }
                    }
                }
            }
        }

        for (short form = 0; form < k_pureform_count; form++) {
            if (counts[form] > 0) {
                scale_point3d(&centers[form], 1.0f / (float)counts[form], &centers[form]);
            }
        }

        bool redistributed = true;
        while (redistributed) {
            redistributed = false;
            for (short form = 0; form < k_pureform_count; form++) {
                if (desired_counts[form] > 0) {
                    long best_actor_index = NONE;
                    float best_score = 0.0f;
                    squad_actor_iterator iterator;
                    actor_type_pureform_squad_actor_iterator_new(&iterator, squad_index, true);
                    redistributed = true;
                    actor_datum *actor;
                    while ((actor = (actor_datum *)::squad_actor_iterator_next(&iterator)) != 0) {
                        if (((1 << actor->type) & (FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) | FLAG(_actor_pureform_ranged))) != 0 && actor->morph.pending_form_priority < _morph_priority_order_change) {
                            float score = 0.0f;
                            if (counts[form] > 0) {
                                float distance = actor_type_pureform_redistribution_distance3d(&actor->position.body_position, &centers[form]);
                                score = 10.0f / (1.0f + 0.6f * distance);
                            }
                            if (actor_type_pureform_get_current_form(iterator.index) == (e_pureform)form)
                                score += 5.0f;
                            if (score > best_score) {
                                best_actor_index = iterator.index;
                                best_score = score;
                            }
                        }
                    }
                    if (best_actor_index != NONE) {
                        actor_datum *best_actor = datum_get<actor_datum>(actor_data, best_actor_index);
                        actor_type_pureform_set_pending_form_impl(best_actor_index, (e_pureform)form, false, _morph_priority_order_change, true);
                        if (form == _pureform_tank) {
                            if (!fp_ref_equals(best_actor->current_position_index, FP_REF_NONE)) {
                                firing_position_definition *element = (firing_position_definition
                                    *)firing_position_ref_get_definition(best_actor->current_position_index);
                                if (TEST_BIT(element->flags, _firing_position_perch_bit)) {
                                    actor_set_current_firing_position(best_actor_index, FP_REF_NONE.value);
                                    best_actor->arrived = 0;
                                }
                            }
                        }
                    }
                    desired_counts[form]--;
                }
            }
        }
    }

    if (pureform_count > 0) {
        squad_actor_iterator iterator;
        actor_type_pureform_squad_actor_iterator_new(&iterator, squad_index, true);
        actor_datum *actor;
        while ((actor = (actor_datum *)::squad_actor_iterator_next(&iterator)) != 0) {
            if (actor_type_pureform_get_current_form(iterator.index) == _pureform_ranged &&
                actor->morph.pending_form == NONE &&
                actor->first_active_time != NONE &&
                TLS_GAME_TIME_GLOBALS->time - actor->first_active_time > game_seconds_to_ticks_round(0.5f)) {
                actor_type_pureform_set_pending_form_impl(iterator.index, _pureform_ranged, false, _morph_priority_order_change, true);
            }
        }
    }
}

/* 0x50c430 pureform_pathfind_to_firing_position */

// @address 0x526270 ?pureform_pathfind_to_firing_position@@YA_NJW4e_pureform@@PA_N1PAM_N3@Z
bool pureform_pathfind_to_firing_position(long actor_index, e_pureform target_form, bool *ready_ref, bool *needs_wall_ref, float *distance_ref, bool line_of_sight_optional, bool prefer_former_position)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool result = false;
    if (actor->pathfinding_timeslice) {
        long character_tag = actor->character_definition_index;
        character_morph_properties *properties = character_definition_morph_properties_get(character_tag);
        if (properties) {
            if (properties->morph_reference[2].index != -1) {
                bool saved_394 = actor->movement_disallowed;
                actor->character_definition_index = properties->morph_reference[2].index;
                actor->movement_disallowed = false;
                firing_position_evaluation_context context;
                memset(&context, 0, sizeof(context));
                context.evaluation_mode = _firing_point_evaluation_mode_fight;
                context.target_line_of_sight_optional = line_of_sight_optional;
                context.disallow_perch = (target_form == _pureform_tank);
                if (prefer_former_position) {
                    if (!fp_ref_equals(actor->current_position_index, FP_REF_NONE)) {
                        context.former_position_valid = true;
                        context.former_position_prefer_strongly = true;
                        context.former_position_index = actor->current_position_index;
                    }
                }
                {
                    c_path_state path;
                    firing_position position;
                    do {
                        {
                            long previous_owner;
                            bool found;
                            firing_position_ref selected = actor_active_select_firing_position(
                                actor_index, &context, &position, &previous_owner, (path_state *)path.m_path_state, &found);
                            if (fp_ref_equals(selected, FP_REF_NONE)) {
                                result = false;
                                break;
                            }
                            {
                                firing_position_ref updated = actor_change_firing_position(
                                    actor_index, selected, &position, previous_owner, found ? (path_state *)path.m_path_state : NULL, true);
                                if (fp_ref_equals(updated, FP_REF_NONE)) {
                                    result = false;
                                    break;
                                }
                            }
                        }
                        result = true;
                        if (needs_wall_ref) {
                            if (position.perch_point)
                                *needs_wall_ref = true;
                            else if (actor_path_executing(actor_index)) {
                                actor_path *corner_array = &actor->path;
                                for (short i = 0; i < corner_array->step_count; i++) {
                                    path_step *corner = &corner_array->steps[i];
                                    if (corner->type == _hint_type_wall_jump)
                                        *needs_wall_ref = true;
                                    else if (corner->sector_ref.valid()) {
                                        *needs_wall_ref = (pathfinding_get_sector(corner->sector_ref)->flags & FLAG(_sector_floor)) == 0;
                                    }
                                    if (*needs_wall_ref)
                                        break;
                                }
                            }
                        }
                        if (distance_ref) {
                            if (actor_path_executing(actor_index))
                                *distance_ref = actor_path_distance_remaining(actor_index, -1);
                            else
                                *distance_ref = 0.0f;
                        }
                    } while (false);
                    if (!result)
                        datum_get<actor_datum>(actor_data, actor_index)->pathfinding_timeslice = false;
                }
                actor->character_definition_index = character_tag;
                actor->movement_disallowed = saved_394;
            }
        }
    }
    if (ready_ref) {
        bool path_finished = datum_get<actor_datum>(actor_data, actor_index)->path_status == _path_status_finished;
        if (path_finished) {
            long unit_index = actor->unit_index;
            if (unit_index != NONE && target_form == _pureform_tank && pureform_motor_program(unit_index) == _motor_program_biped_climb)
                path_finished = false;
        }
        *ready_ref = path_finished;
    }
    return result;
}

// @address 0xe08a0 ?actor_handle_morph@@YA_NJJJ_N@Z
bool actor_handle_morph(long actor_index, long old_unit_index, long character_definition_index, bool morph_to_pending)
{
    character_definition *tag_definition = (character_definition *)tag_get('char', character_definition_index);
    object_placement_data placement;
    long previous_form;
    if (actor_index != -1)
        previous_form = actor_type_pureform_get_current_form(actor_index);
    else
        previous_form = -1;
    bool result = false;
    long new_object = -1;
    {
        object_placement_data_new(&placement, tag_definition->unit_reference.index, -1, 0);
        object_get_origin(old_unit_index, &placement.position);
        object_get_orientation(old_unit_index, &placement.forward, &placement.up);
        placement.variant_name = 0;
        ai_object_match_change_colors(old_unit_index, &placement);
        new_object = object_new(&placement);
    }
    if (new_object != -1) {
        character_general_properties *general = character_definition_general_properties_get(character_definition_index);
        character_morph_properties *morph = character_definition_morph_properties_get(character_definition_index);
        short form = (short)character_get_form(character_definition_index);
        long primary_weapon = -1;
        short grenade_type = -1;
        if (morph)
            primary_weapon = morph->weapon_reference[form].index;
        actor_select_character_voice(character_definition_index, new_object);
        if (actor_index != -1) {
            actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
            actor->character_definition_index = character_definition_index;
            if (general) {
                actor->type = general->type;
                if (general->default_grenade_type > 0)
                    grenade_type = general->default_grenade_type - 1;
            }
            actor_customize_unit(character_definition_index, new_object, primary_weapon, -1, grenade_type, -1);
            actor_attach_unit(actor_index, new_object);
        } else {
            actor_customize_unit(character_definition_index, new_object, -1, -1, -1, -1);
            actor_index = actor_create(new_object, character_definition_index, -1, false);
        }
        long old_program = pureform_motor_program(old_unit_index);
        object_header_datum *new_header = &((object_header_datum *)object_header_data->data)[(unsigned short)new_object];
        biped_datum *new_datum = (biped_datum *)new_header->datum;
        c_motor_program_state *new_mover = (c_motor_program_state *)((char *)new_datum + new_datum->unit.motor_state_offset);
        if (new_mover->m_program_type != (e_motor_program)old_program)
            new_mover->set_program(new_object, (e_motor_program)old_program);
        if (((object_header_datum *)object_header_data->data)[(unsigned short)old_unit_index].type == _object_type_biped) {
            biped_datum *old_verified = (biped_datum *)((object_header_datum *)object_header_data->data)[(unsigned short)old_unit_index].datum;
            biped_datum *new_verified = (biped_datum *)((object_header_datum *)object_header_data->data)[(unsigned short)new_object].datum;
            if (old_verified->biped.physics.m_mode == c_character_physics_component::_mode_ground && new_verified->biped.physics.m_mode == c_character_physics_component::_mode_ground)
                new_verified->biped.physics.get_mode_ground()->set_ground_plane(old_verified->biped.physics.get_mode_ground()->get_ground_plane());
        }
        real_point3d origin;
        real_vector3d forward;
        real_vector3d up;
        object_get_origin(old_unit_index, &origin);
        object_get_orientation(old_unit_index, &forward, &up);
        object_set_position_direct(new_object, &origin, &forward, &up, 0, false);
        action_request request;
        memset(&request, 0, sizeof(request));
        request.type = _action_morph_arrival;
        request.morph_arrival.source_form = (char)previous_form;
        action_submit(new_object, &request);
        object_compute_node_matrices(new_object);
        if (object_has_muffins(old_unit_index))
            muffins_transfer_to_new_object(old_unit_index, new_object);
        object_delete(old_unit_index);
        if (actor_index != -1) {
            actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
            behavior_change(actor_index, 0, _root_behavior, 0);
            if (form >= 0 && form < k_pureform_count) {
                s_game_globals *game_globals = global_game_globals;
                if (game_globals && game_globals->ai_globals.count() > 0)
                    actor->morph.morph_delay_ticks = (short)(long)((float)TLS_GAME_TIME_GLOBALS->tick_rate
                        * ((s_ai_globals_definition *)game_globals->ai_globals.address)->morph_delays[form] + 0.5f);
                else
                    actor->morph.morph_delay_ticks = (short)(long)((float)TLS_GAME_TIME_GLOBALS->tick_rate * 3.0f + 0.5f);
            } else {
                long unit_index = datum_get<actor_datum>(actor_data, actor_index)->unit_index;
                if (unit_index != -1)
                    unit_scream(unit_index, _vocalization_scream_reanimate, -1, _dialogue_priority_scream, 0, 0);
            }
            actor->morph.currently_in_default_form = 0;
            actor->morph.last_morph_time = TLS_GAME_TIME_GLOBALS->time;
            if (morph_to_pending) {
                actor->morph.currently_in_default_form = actor->morph.pending_form_is_default;
                if (actor->morph.pending_form_priority < _morph_priority_order_change || actor->arrived != 0)
                    actor_type_pureform_clear_pending_form(actor_index);
            }
        }
        result = true;
    } else {
        if (actor_index != -1) {
            actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
            actor->morph.last_morph_time = TLS_GAME_TIME_GLOBALS->time;
            actor_type_pureform_clear_pending_form(actor_index);
        }
    }
    return result;
}

// @address 0x7e4174 ?pureform_group_morph_impulse@@3VBehavior_impulse@@A
Behavior_impulse pureform_group_morph_impulse = Behavior_impulse(_pureform_group_morph_impulse, BEHAVIOR_WHEN(BEHAVIOR_STATUS_FROM(_actor_combat_status_certain), k_behavior_on_foot), group_morph_get_impulse);

// @address 0x7e4188 ?pureform_arrival_morph_impulse@@3VBehavior_impulse@@A
Behavior_impulse pureform_arrival_morph_impulse = Behavior_impulse(_pureform_arrival_morph_impulse, k_behavior_always, pureform_arrival_morph_get_impulse);

// @address 0x7e419c ?pureform_default_form_impulse@@3VBehavior_impulse@@A
Behavior_impulse pureform_default_form_impulse = Behavior_impulse(_pureform_default_form_impulse, BEHAVIOR_WHEN(BEHAVIOR_STATUS(_actor_combat_status_idle, _actor_combat_status_active), k_behavior_on_foot),
    pureform_default_form_get_impulse);
