// ailibxbox/actor_type_flood_tank.obj: from the records 0x573a60 0x573b18 0x573ba8 0x573ca0 0x573e68
// @flags /TP /O2 /Oc
#include "ai/behavior_info.h"
#include "math/real_math_types.h"
#include "ai/character_morph_properties.h"
#include "memory/tls_globals.h"
#include "memory/data.h"
#include "game/game_time_inline.h"
#include "game/game_time_types.h"
#include "ai/prop_ref_datum.h"
#include "ai/prop_datum.h"
#include "cseries/cseries.h"
// @address 0x58d828 ?tank_morph_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
// @address 0x58d8e0 ?tank_morph_next@@YAFJPAVc_behavior_state@@0@Z
// @address 0x58da68 ?pureform_tank_throttle_control_get_impulse@@YAFJPAVc_behavior_state@@@Z
#include <math.h>
#include "ai/actor_datum.h"

#include "motor/motor_animation.h"
#include "ai/behavior.h"
#include "ai/character_definitions.h"
#include "ai/actor_type_flood_tank.h"
#include "ai/actor_type_pureform.h"
#include "ai/ai_reference_frame.h"
#include "ai/pureform_types.h"
#include "ai/ai_point3d.h"
#include "ai/actor_types.h"
#include "ai/prop_stimulus_types.h"


extern "C" {
}
struct s_behavior_input;
struct s_behavior_arguments;
#define actor_data tls_actor_data()
#define actor_get(actor_index) datum_get<actor_datum>(actor_data, (actor_index))
// match: 0x58d8e0 uses this existing inline form; 0x573e68 calls the out-of-line actor_get_current_form.
static __forceinline e_pureform actor_type_flood_tank_get_current_form(long actor_index)
{
    e_pureform form = (e_pureform)NONE;
    actor_datum *actor = actor_get(actor_index);
    if ((FLAG(actor->type) & (FLAG(_actor_pureform_stealth) | FLAG(_actor_pureform_tank) | FLAG(_actor_pureform_ranged))) != 0)
        form = character_get_form(actor->character_definition_index);
    return form;
}

short tank_morph_get_desire(long actor_index, const s_behavior_input *input, const s_behavior_arguments *arguments)
{
    actor_datum *actor = actor_get(actor_index);
    short result = _desire_none;
    int form = actor->morph.pending_form;

    if (form != -1 && !motor_animation_busy(actor->unit_index) && actor_executing_layer(actor_index, _melee_charge_behavior) == -1)
    {
        if ((unsigned int)form >= _pureform_stealth)
        {
            if ((unsigned int)form == _pureform_stealth)
                actor_morph_impl(actor_index, _pureform_stealth, actor->morph.pending_form_propagate, true);
        }
        else if (actor->pathfinding_timeslice)
        {
            result = _desire_important;
        }
    }
    return result;
}

short tank_morph_next(long actor_index, c_behavior_state *data, c_behavior_state *next_data)
{
    actor_datum *actor = actor_get(actor_index);
    short result = -2;

    if (actor_type_flood_tank_get_current_form(actor_index) != _pureform_tank)
    {
        result = -1;
    }
    else if (actor->morph.pending_form == NONE)
    {
        result = -1;
    }
    return result;
}

// @address 0x58d970 ?tank_morph_perform@@YA_NJPAVc_behavior_state@@@Z
bool tank_morph_perform(long actor_index, c_behavior_state *data)
{
    bool reached = false;
    bool failed = false;
    actor_datum *actor = actor_get(actor_index);
    e_pureform target_form = (e_pureform)actor->morph.pending_form;
    float distance;

    if (target_form == _pureform_stealth)
    {
        reached = true;
    }
    else if (actor->pathfinding_timeslice)
    {
        if (pureform_pathfind_to_firing_position(actor_index, target_form, &reached, &failed, &distance, true, true)
            && (failed || distance > 5.0f))
        {
            actor_morph_impl(actor_index, _pureform_stealth, false, false);
            return true;
        }
    }

    if (reached)
        actor_morph_impl(actor_index, target_form, actor->morph.pending_form_propagate, true);
    return true;
}





// 0x573ca0
short pureform_tank_throttle_control_get_impulse(long actor_index, c_behavior_state *new_data)
{
    actor_datum *actor = actor_get(actor_index);
    character_morph_properties *morph = character_definition_morph_properties_get(actor->character_definition_index);

    if (actor_executing_layer(actor_index, _perimeter_behavior) == NONE && morph != 0)
    {
        bool path_executing = false;
        if (actor->path.valid != 0 && actor->path_status == _path_status_executing)
            path_executing = true;
        if (path_executing && actor->target_prop_index != NONE)
        {
            float far_distance = 5.0f;
            float near_distance = 3.0f;
            float distance = ai_distance3d(&actor->path.endpoint.m_point, &actor->position.body_position);

            if (morph->throttle_control_distance_outer > 0.0f)
                far_distance = morph->throttle_control_distance_outer;
            if (morph->throttle_control_distance_inner > 0.0f)
                near_distance = morph->throttle_control_distance_inner;

            bool close = (actor->flags & FLAG(_actor_control_tank_throttle_near_target_bit)) != 0;

            if (close && distance > far_distance)
                close = false;
            else if (!close && distance < near_distance)
                close = true;

            actor->walk = close;
            if (close)
                actor->flags |= FLAG(_actor_control_tank_throttle_near_target_bit);
            else
                actor->flags &= ~FLAG(_actor_control_tank_throttle_near_target_bit);
        }
        else
        {
            actor->flags &= ~FLAG(_actor_control_tank_throttle_near_target_bit);
        }
    }
    else
    {
        actor->flags &= ~FLAG(_actor_control_tank_throttle_near_target_bit);
    }

    if (morph != 0)
    {
        float speed = morph->tank_protect_damage;
        if (!(speed > 0.0f))
            speed = 0.2f;
        if (actor->recent_body_damage > speed)
        {
            float seconds = morph->tank_protect_time;
            if (!(seconds > 0.0f))
                seconds = 3.0f;
            actor->protecting = (short)game_seconds_to_ticks_round(seconds);
        }
    }
    return -1;
}

// 0x573e68 (pureform_tank_distance_damage_morph_get_impulse)
// @address 0x58dc30 ?pureform_tank_distance_damage_morph_get_impulse@@YAFJPAVc_behavior_state@@@Z
short pureform_tank_distance_damage_morph_get_impulse(long actor_index, c_behavior_state *new_data)
{
    actor_datum *actor = actor_get(actor_index);
    character_morph_properties *morph = character_definition_morph_properties_get(actor->character_definition_index);

    if (morph == 0 || actor->target_prop_index == NONE)
        return -1;

    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
    prop_datum *prop = datum_get<prop_datum>(tls_ai_prop_data(), prop_ref->prop_index);
    if (prop->player == 0)
        return -1;

    short damage_ticks = actor->morph.ticks_getting_damaged_outside_range;
    float threshold;
    if (damage_ticks > 0)
        threshold = morph->distance_damage_radius_inner;
    else
        threshold = morph->distance_damage_radius_outer;
    if (actor_executing_layer(actor_index, _melee_charge_behavior) != NONE)
        threshold *= 2.0f;

    if (!(prop_ref->distance >= threshold))
    {
        actor->morph.ticks_since_getting_damaged_outside_range = 0;
        actor->morph.ticks_getting_damaged_outside_range = 0;
        return -1;
    }

    if (prop_ref->stimulus == _prop_stimulus_damage)
    {
        actor->morph.ticks_getting_damaged_outside_range = damage_ticks + 1;
        actor->morph.ticks_since_getting_damaged_outside_range = 0;
    }
    else if (damage_ticks > 0)
    {
        short reset_ticks = (short)(actor->morph.ticks_since_getting_damaged_outside_range + 1);
        actor->morph.ticks_getting_damaged_outside_range = damage_ticks + 1;
        actor->morph.ticks_since_getting_damaged_outside_range = reset_ticks;
        if (reset_ticks > game_seconds_to_ticks_round(morph->distance_damage_reset_time))
        {
            actor->morph.ticks_getting_damaged_outside_range = 0;
            actor->morph.ticks_since_getting_damaged_outside_range = 0;
        }
    }

    if (actor->morph.ticks_getting_damaged_outside_range > game_seconds_to_ticks_round(morph->distance_damage_time)
        && actor_get_current_form(actor_index) != _pureform_ranged
        && ::actor_allowed_to_morph(actor_index, false, _pureform_ranged)
        && !motor_animation_busy(actor->unit_index)
        && actor_morph_impl(actor_index, _pureform_ranged, true, false))
    {
        actor->morph.ticks_getting_damaged_outside_range = 0;
        actor->morph.ticks_since_getting_damaged_outside_range = 0;
    }
    return -1;
}

// @address 0x55a910 ?tank_morph_activate@@YA_NJPAVc_behavior_state@@@Z
bool tank_morph_activate(long, c_behavior_state *)
{
    return true;
}

// @address 0x233de8 ?tank_morph_control@@YAXJPAVc_behavior_state@@@Z
void tank_morph_control(long, c_behavior_state *)
{
}

// @address 0x7e64e8 ?pureform_tank_distance_damage_morph_impulse@@3VBehavior_impulse@@A
Behavior_impulse pureform_tank_distance_damage_morph_impulse = Behavior_impulse(_pureform_tank_distance_damage_morph_impulse, BEHAVIOR_WHEN(BEHAVIOR_STATUS_FROM(_actor_combat_status_certain), k_behavior_on_foot),
    pureform_tank_distance_damage_morph_get_impulse);

// @address 0x7e64d4 ?pureform_tank_throttle_control_impulse@@3VBehavior_impulse@@A
Behavior_impulse pureform_tank_throttle_control_impulse = Behavior_impulse(_pureform_tank_throttle_control_impulse, k_behavior_always,
    pureform_tank_throttle_control_get_impulse);

// @address 0x7e6488 ?pureform_tank_morph_behavior@@3VPrimitive_behavior@@A
Primitive_behavior pureform_tank_morph_behavior = Primitive_behavior(_pureform_tank_morph_behavior, k_behavior_always, tank_morph_get_desire,
    tank_morph_next, tank_morph_activate, 0, -1, tank_morph_perform, tank_morph_control);
