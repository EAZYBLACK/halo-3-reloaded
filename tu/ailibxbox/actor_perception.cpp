#include "tag_files/string_ids.h"
#include "memory/tls_globals.h"
#include "ai/ai_player_tls.h"
// ailibxbox/actor_perception.obj: from the records 0xae250 0xae780 0xaefb8 0xafed8 0xaff38 0xb1168 0xb17b8 0xb2590 0xb3b40 0xb3c10 0xb4c98 0xb4f08 0xb50a0 0xb51e8 0xc80f0 0xd1c58 0xfb3f8 0x11bb78 0x11e268 0x11fa70 0x11fb90 0x562860 0x562880 0x562b10 0x562d28 0x562df0 0x5630a0 0x563240 0x5637a0 0x563808 0x5638e8 0x563c90 0x563f78 0x564098 0x564120 0x5641c8 0x5642a8
// @flags /TP /O2 /Oc
#include "ai/squad_data.h"
#include "ai/ai_player_types.h"
#include "ai/character_weapon_properties.h"
#include "ai/actor_type_flood_types.h"
#include "ai/behavior_stimulus_types.h"
#include "ai/clump_importance_types.h"
#include "memory/data_types.h"
#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "game/game_types.h"
#include "objects/object_types.h"
#include "ai/ai_point3d.h"
#include "ai/ai_direction.h"
#include "objects/object_reference_types.h"
#include "objects/object_datum.h"
#include "objects/object_placement.h"
#include "ai/squad_types.h"
#include "cseries/cseries_wrapped.h"
#include "ai/actor_datum.h"
#include "ai/character_properties_types.h"
#include "ai/clump_datum.h"
#include "memory/tls_data_arrays.h"
#include "ai/ai_information_data.h"
#include "ai/sector_ref.h"
#include "cseries/cseries.h"
// @address 0x57de08 ?calculate_awareness@@YAXPAUprop_ref_datum@@PAUprop_view@@@Z
// @address 0xc15a0 ?actor_audibility_at_point@@YAFJPAUactor_position_data@@PBTreal_point3d@@PBUs_location@@FMF@Z
// @address 0x57c9a0 ?actor_perception_assess_danger_zone_danger@@YAXJJ@Z
// @address 0x10b2c0 actor_perception_initialize_audibility_table
// @address 0xbfcb8 ?actor_get_perception_mode@@YA?AW4e_perception_mode@@J@Z
// @address 0xc3928 ?actor_prop_facing_category@@YAFPATreal_vector3d@@0M@Z
// @address 0x12ba40 ?target_get_prop_class@@YAFPAUactor_datum@@@Z
// @address 0x57c6f0 ?perception_qsort_compare_tracks@@YAHPBX0@Z
// @address 0x57d630 ?actor_perception_forget_recent_damage@@YAXJ@Z
// @address 0x57db20 ?calculate_prop_class@@YAFJW4e_ai_posture@@PAUprop_ref_datum@@@Z
// @address 0x57df28 ?actor_is_majorly_scary@@YA_NJ@Z
// @address 0x57dfb0 ?unit_has_scary_weapon@@YA_NJ@Z
// @address 0x57e058 ?calculate_scariness@@YAXJPBUprop_ref_datum@@PBUprop_datum@@PAUprop_view@@@Z
// @address 0x57e138 ?get_awareness_delta@@YAMJJF@Z
// @address 0xbfd18 ?actor_perception_find_target_data@@YAXJPAUactor_position_data@@@Z
// @address 0x57cf30 ?actor_perception_assess_suicide_danger@@YA_NJJ@Z
// @address 0xc0f50 ?actor_visibility_at_point@@YAFJPAUactor_position_data@@PBTreal_point3d@@1F_N2PA_N@Z
// @address 0x12f948 ?actor_visibility_test_frustum@@YAXJPATreal_vector3d@@000MMPAM1@Z
// @address 0xe1a28 ?actor_perception_find_sense_position@@YA_NJPBTreal_point3d@@PAUactor_position_data@@@Z
// @address 0xc39f8 ?actor_compute_prop_salience@@YAXJJW4e_prop_stimulus@@@Z
#include <stdlib.h>
// match: 0xc39f8: _rotl intrinsic pragma selects the rotate instruction
#pragma intrinsic(_rotl)
#include <float.h>
#include <limits.h>
#include <math.h>
#include <string.h>
#include "game/game_time_types.h"
#include "motor/motor_animation.h"
#include "ai/actor_perception.h"
#include "ai/actor_stimulus.h"
#include "ai/actors.h"
#include "ai/ai_script.h"
#include "ai/behavior.h"
#include "ai/objectives.h"
#include "ai/prop_dialogue.h"
#include "ai/props.h"
#include "ai/swarms.h"
#include "items/equipment.h"
#include "objects/objects.h"
#include "scenario/scenario.h"
#include "scenario/scenario_tag.h"
#include "units/unit_animation.h"
#include "units/units.h"
#include "ai/character_definitions.h"
#include "ai/character_perception.h"
#include "items/weapon_definitions.h"
#include "ai/weapon_datum_types.h"
#include "ai/pathfinding_utilities.h"
#include "ai/styles.h"
#include "memory/data.h"
#include "ai/ai.h"
#include "game/game_allegiance.h"
#include "math/matrix_math_types.h"
#include "ai/prop_state.h"
#include "ai/prop_datum.h"
#include "ai/prop_ref_datum.h"
#include "ai/actor_prop_ref_iterator.h"
#include "ai/objective_definitions.h"
#include "units/unit_types.h"
#include "units/unit_definitions.h"
#include "units/vehicle_definitions.h"
#include "units/biped_definitions.h"
#include "units/biped_types.h"
#include "animations/animation_manager.h"
#include "items/equipment_definitions.h"
#include "game/game_globals.h"
#include "ai/ai_globals_definition.h"
#include "units/unit_seat_source.h"
#include "ai/s12_types.h"
#include "ai/perception_mode_types.h"
#include "ai/prop_stimulus_types.h"
// match: noalias declaration preserves caller live registers
#include "math/real_math_functions.h"



#include "ai/prop_ref_flags.h"

#include "ai/prop_view.h"


#include "scenario/scenario_zone_set_audibility.h"
#include "scenario/scenario_definitions.h"
#include "ai/event_handling_sound_types.h"
#include "ai/actor_firing_position.h"
#include "ai/actor_types.h"
#include "ai/dialogue_event_types.h"

struct perception_track {
    long prop_ref_index;
    float score;
};


// 0xb17b8
#include "ai/actor_perception_runtime.h"



#include "math/real_math_globals.h"
#include "ai/behavior_posture_table.h"
#include "ai/actor_perception_constants.h"
#include "math/real_literal_pool.h"
#include "items/projectile_definitions.h"
#include "models/model_damage_info.h"
#include "math/real_math_constants.h"
#include "math/real_math.h"
#include "ai/command_script_types.h"
#include "ai/command_script_data.h"
namespace actor_perception_salience_squads {
#include "ai/squad_hierarchy.h"
}
#include "ai/prop_type_info.h"
#include "ai/actor_posture.h"
#include "ai/actor_queries.h"
#include "items/projectile_types.h"
#include "memory/data_typed_access.h"
#include "memory/datum_index.h"
#include "game/game_time_inline.h"
#include "game/game_time_inlines.h"
#include "math/random_math_range.h"
#include "units/unit_seat_helpers.h"
#include "objects/object_header_access.h"
#include "objects/object_header.h"
#include "motor/motor_animation_state.h"
#include "ai/prop_view_inline.h"
#include "math/real_math.h"
#include "tag_files/tag_groups.h"
e_perception_mode actor_get_perception_mode(long actor_index)
{
  actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);

  if (actor->root_vehicle_index != -1) {
    return _perception_mode_vehicle;
  }
  short state = actor->combat_status;
  if (state <= _actor_combat_status_idle) {
    return _perception_mode_idle;
  }
  if (state >= _actor_combat_status_uninspected) {
    return _perception_mode_focused;
  }
  return _perception_mode_alert;
}


static __forceinline float actor_perception_dot_product3d_any(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static __forceinline bool actor_perception_vector_plane_intersection(
    const real_point3d *point, const real_vector3d *vector, const real_plane3d *plane, float *t)
{
    bool result = true;
    float dot = actor_perception_dot_product3d_any(plane->normal.n, vector->n);
    if (fabs(dot) > 0.01)
        *t = -(dot_product3d(point, &plane->n) - plane->d) / dot;
    else
        result = false;
    return result;
}





const float k_actor_perception_close_distance = 6.0f;
const float k_actor_perception_idle_close_distance = 3.0f;

void actor_perception_find_target_data(long object_index, struct actor_position_data * target_data)
{
    object_datum *object = object_get(object_index);
    long root_index = inl_object_get_ultimate_parent(object_index);
    object_datum *root = object_get(root_index);
    object_get_origin(object_index, &target_data->body_position);
    object_get_velocities(root_index, &target_data->velocity, 0);
    target_data->body_location = root->location;
    if ((1 << object->object_identifier.get_type()) & _object_mask_unit) {
        unit_get_head_position(object_index, &target_data->head_position);
    } else if (object->object_identifier.get_type() == _object_type_creature) {
        object_marker marker;
        if (internal_object_get_markers_by_string_id(object_index, _string_id_global__head, &marker, 1, false) > 0)
            target_data->head_position = marker.matrix.position;
        else
            target_data->head_position = object_get(object_index)->bounding_sphere_center;
    } else {
        target_data->head_position = target_data->body_position;
    }
}

// 0xb1168
short actor_visibility_at_point(long actor_index, actor_position_data *sense_position, const real_point3d *position, const real_point3d *secondary_position,
    short line_of_sight, bool use_frustum, bool store_debugging_information, bool *out_of_range)
{
    short result = _actor_perception_none;
    if (line_of_sight == _ai_line_of_sight_clear || line_of_sight == _ai_line_of_sight_occluded)
    {
        actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
        character_perception_properties *properties = (character_perception_properties *)actor_perception_properties_get(actor_index);
        if (properties)
        {
            float maximum_distance = properties->maximum_vision_distance;
            real_vector3d vector;
            vector_from_points3d(&sense_position->head_position, position, &vector);
            if (secondary_position && !actor->swarm)
            {
                real_vector3d line;
                vector_from_points3d(position, secondary_position, &line);
                if (magnitude_squared3d(&line) > 0.0025000002f)
                {
                    real_plane3d plane;
                    float t;
                    plane3d_from_point_and_normal(&plane, &sense_position->head_position, &actor->looking_up_vector);
                    if (actor_perception_vector_plane_intersection(position, &line, &plane, &t))
                    {
                        t = PIN(t, 0.0f, 1.0f);
                        if (t > 0.0f)
                        {
                            real_point3d closest_point;
                            point_from_line3d(position, &line, t, &closest_point);
                            vector_from_points3d(&sense_position->head_position, &closest_point, &vector);
                        }
                    }
                }
            }
            float distance_squared = magnitude_squared3d(&vector);
            if (distance_squared < maximum_distance * maximum_distance)
            {
                float scale = 1.0f;
                scale = MAX(scale, 0.15f);
                if (distance_squared < maximum_distance * scale * (maximum_distance * scale))
                {
                    float peripheral_distance;
                    float central_distance;
                    if (!actor->swarm && use_frustum)
                    {
                        actor_visibility_test_frustum(actor_index, &vector, &actor->looking_vector, &actor->looking_left_vector, &actor->looking_up_vector,
                            maximum_distance, scale, &peripheral_distance, &central_distance);
                        if (actor->root_vehicle_index != -1)
                        {
                            unit_seat_source sources[64];
                            short source_count = unit_get_all_seats(actor->root_vehicle_index, sources, 64);
                            for (short source_index = 0; source_index < source_count; source_index++)
                            {
                                long occupant_index = ::unit_seat_get_occupant(sources[source_index].unit_index, sources[source_index].seat_index);
                                if (occupant_index != -1)
                                {
                                    unit_datum *unit =
                                        (unit_datum *)object_get_and_verify_type(occupant_index, _object_mask_unit);
                                    if (unit->unit.player_index != -1)
                                    {
                                        real_vector3d left;
                                        real_vector3d up;
                                        float seat_peripheral_distance;
                                        float seat_central_distance;
                                        cross_product3d(global_up3d, &unit->unit.looking_vector, &left);
                                        ::normalize3d(&left);
                                        cross_product3d(&unit->unit.looking_vector, &left, &up);
                                        actor_visibility_test_frustum(actor_index, &vector, &unit->unit.looking_vector, &left, &up,
                                            maximum_distance, scale, &seat_peripheral_distance, &seat_central_distance);
                                        if (seat_peripheral_distance > peripheral_distance)
                                            peripheral_distance = seat_peripheral_distance;
                                        if (seat_central_distance > central_distance)
                                            central_distance = seat_central_distance;
                                    }
                                }
                            }
                        }
                    }
                    else
                    {
                        central_distance = maximum_distance * scale;
                        peripheral_distance = 0.7f * central_distance;
                    }
                    if (line_of_sight == _ai_line_of_sight_clear && distance_squared < peripheral_distance * peripheral_distance)
                    {
                        float close_distance = actor_get_perception_mode(actor_index) == _perception_mode_idle ? k_actor_perception_idle_close_distance
                                                                                           : k_actor_perception_close_distance;
                        result = distance_squared < close_distance * close_distance ? _actor_perception_unmistakable : _actor_perception_full;
                    }
                    else if (distance_squared < central_distance * central_distance)
                    {
                        result = _actor_perception_partial;
                    }
                }
                else if (out_of_range)
                {
                    *out_of_range = true;
                }
            }
            else if (out_of_range)
            {
                *out_of_range = true;
            }
        }
    }
    return result;
}


short actor_prop_facing_category(real_vector3d *actor_to_prop, real_vector3d *facing_vector, float scale)
{
    short result = _prop_facing_behind;
    float dot = -dot_product3d(actor_to_prop, facing_vector);
    float distance;
    if (dot <= 0.0f)
        distance = FLT_MAX;
    else if (dot >= 1.0f)
        distance = 0.0f;
    else {
        float sine = sqrtf(1.0f - dot * dot);
        distance = sine * scale;
    }
    if (dot > 0.9925f || distance < 0.5f)
        result = _prop_facing_direct;
    else if (dot > 0.9063f || distance < 1.5f)
        result = _prop_facing_nearby;
    else if (dot > 0.5f)
        result = _prop_facing_central;
    else if (dot > 0.0f)
        result = _prop_facing_peripheral;
    else
        result = _prop_facing_behind;
    return result;
}

extern "C" {
// @address 0x23a38 k_behavior_posture_info
}

static __forceinline prop_state *actor_perception_prop_state_get(const prop_ref_datum *prop_ref)
{
    if (prop_ref->tracking_index != NONE)
        return &datum_get_typed<tracking_datum>(TLS_PROP_DATA, prop_ref->tracking_index)->state;
    return &datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index)->state;
}

static __forceinline bool actor_perception_ai_index_matches_actor(actor_datum *actors, long ai_index, long actor_index)
{
    bool matches = false;
    switch ((unsigned long)ai_index >> 29) {
    case 1: case 2: case 5: {
        actor_datum *actor = &actors[datum_index_to_absolute_index(actor_index)];
        if (actor->squad_index != -1)
            matches = squad_member_of_ai_index(actor->squad_index, ai_index);
        break;
    }
    case 3: case 4:
        matches = !(ai_index_get_actor(ai_index) - actor_index);
        break;
    }
    return matches;
}

// 0xb3c10
extern "C" {
// @address 0x18d8 k_actor_perception_defending_status_weight
const float k_actor_perception_defending_status_weight = 0.85f;
// @address 0x960 literal_0_66f
const float literal_0_66f = 0.66f;
}

static __forceinline long actor_perception_salience_seconds_to_ticks_round()
{
#if defined(_XBOX) && !defined(__clang__)
    return (long)((float)TLS_GAME_TIME_GLOBALS->tick_rate * ACTOR_PERCEPTION_REAL_CONSTANTS[-7082] + 0.5f);
#else
    return (long)((float)TLS_GAME_TIME_GLOBALS->tick_rate * 5.0f + 0.5f);
#endif
}
static __forceinline float actor_perception_salience_dot(const real_vector3d &a, real_vector3d b) { return a.i*b.i + a.j*b.j + a.k*b.k; }
void actor_compute_prop_salience(long actor_index, long prop_ref_index, e_prop_stimulus stimulus)
{
    actor_datum *actors = (actor_datum *)actor_data->data;
    actor_datum *actor = &actors[datum_index_to_absolute_index(actor_index)];
    prop_ref_datum *prop_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, prop_ref_index);
    prop_datum *prop = datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index);
    stimulus = _prop_stimulus_none;
    prop_state *state = actor_perception_prop_state_get(prop_ref);
    prop_view *view = prop_view_get(prop_ref);
    stimulus = MAX(stimulus, (e_prop_stimulus)(signed char)prop_ref->stimulus);
    float salience;
    unsigned char salient;
    if (!prop->ignore && prop_ref->status > _prop_status_unacknowledged) {
        object_header_datum *headers = (object_header_datum *)object_header_data->data;
#if defined(_XBOX) && !defined(__clang__)
        const float *constants = ACTOR_PERCEPTION_REAL_CONSTANTS;
#endif
        float zero = 0.0f;
        float half = 0.5f;
        float four = 0.0f, two = 0.0f;
        float status_weight = zero;
        float range_weight = zero;
        float target_bonus = zero;
        float preference_bonus = zero;
        float damage_bonus = zero;
        bool self = false;
        long object_index = prop_ref->object_index;
        object_datum *object = headers[datum_index_to_absolute_index(object_index)].datum;
        short object_type = object->object_identifier.get_type();
        if (object_type == _object_type_biped) {
            long unit_index = actor->unit_index;
            if (unit_index != -1)
                self = object_accepted_local_physics_object_get(object_index) == unit_index;
        }
        salient = prop->enemy && !self && TEST_BIT(FLAG(_prop_type_enemy) | FLAG(_prop_type_enemy_body), prop_ref->type)
            && (!state->dead || (state->death_time != -1
                && game_time_get() - state->death_time < actor_perception_salience_seconds_to_ticks_round()))
            && !(state->dead && TEST_BIT(FLAG(_object_source_structure_object) | FLAG(_object_source_editor), object->object_identifier.m_source));
        if (salient && state->posture != _ai_posture_none && k_behavior_posture_info[state->posture].disallow_targeting)
            salient = false;
        if (salient && !actor->carrying_player) {
            if (prop->actor_index != -1) {
                actor_datum *owner = &actors[datum_index_to_absolute_index(prop->actor_index)];
                if (actor->target_group_unsigned != owner->target_group_unsigned)
                    salient = false;
            } else if (actor->target_group_unsigned != 0xffff) {
                salient = actor->target_group_include_player;
            }
        }
#if defined(_XBOX) && !defined(__clang__)
        four = constants[-986];
        two = constants[-7053];
#else
        four = 4.0f;
        two = 2.0f;
#endif
        float one = 1.0f;
        if (salient) {
            if (actor->swarm) {
                range_weight = zero;
            } else if (actor->boarding) {
                if (actor->root_vehicle_index == state->vehicle_index) {
                    unit_datum *unit = (unit_datum *)headers[datum_index_to_absolute_index(actor->unit_index)].datum;
                    range_weight = half;
                    if (unit->object.parent_object_index != -1 && unit->unit.parent_seat_index != -1) {
                        unit_datum *parent = (unit_datum *)headers[datum_index_to_absolute_index(unit->object.parent_object_index)].datum;
                        unit_definition *definition =
                            (unit_definition *)global_tag_instances[datum_index_to_absolute_index(parent->object.definition_index)].definition;
                        unit_seat *seat = (unit_seat *)tag_block_get_element_with_size(
                            &definition->seats, unit->unit.parent_seat_index, sizeof(unit_seat));
                        long occupant = ::unit_seat_get_occupant(unit->object.parent_object_index, seat->boarding_seat);
                        if (occupant == object_index)
                            range_weight = one;
                    }
                } else {
                    range_weight = zero;
                }
            } else if (!actor_has_ranged_weapon(actor_index)) {
                float charge_distance = two;
                character_charge_properties *charge = character_definition_charge_multi_properties_get(actor_index);
                if (charge && charge->melee_consider_range > charge_distance)
                    charge_distance = charge->melee_consider_range;
                if (state->vehicle_index != -1)
                    range_weight = zero;
                else if (pref_unreachable(prop_ref_index))
                    range_weight = zero;
                else if (prop_ref->distance < charge_distance &&
                    ((prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned) || !view || !TEST_BIT(view->flags, _actor_view_orphan_inspected_bit)))
                    range_weight = one;
            }
            range_weight *= four;
        }
        if (salient) {
            if (state->dead) {
#if defined(_XBOX) && !defined(__clang__)
                status_weight = constants[0];
#else
                status_weight = 0.15f;
#endif
            } else {
                unsigned long dead = actor->swarm;
                if (!dead && stimulus == _prop_stimulus_damage && !actor_is_giant(actor))
                status_weight = one;
            else if (stimulus == _prop_stimulus_bump && !actor_is_giant(actor))
                status_weight = one;
            else if (prop_ref->status >= _prop_status_acknowledged) {
                if (dead) {
                    status_weight = 0.3f;
                } else if (prop_ref->status <= _prop_status_becoming_orphaned) {
                    float close_weight = zero;
                    if (prop_ref->distance < four) {
                        float distance = prop_ref->distance * 0.25f;
                        close_weight = one - distance * distance;
                    }
                    if (stimulus == _prop_stimulus_shooting)
                    {
                        if (view && view->quantized_facing <= _prop_facing_nearby)
                            status_weight = k_actor_perception_defending_status_weight;
                        else
                            status_weight = 0.65f;
                    }
                    else
                        status_weight = 0.6f;
                    if (status_weight <= close_weight)
                        status_weight = close_weight;
                } else if (prop_ref->status >= _prop_status_orphan) {
                    if (view && !TEST_BIT(view->flags, _actor_view_orphan_inspected_bit))
                        status_weight = 0.3f;
                    else
#if defined(_XBOX) && !defined(__clang__)
                        status_weight = constants[0];
#else
                        status_weight = 0.15f;
#endif
                }
            }
            }
            status_weight *= 7.0f;
        }
        if (salient) {
            if (prop_ref_index == actor->target_prop_index && !state->dead) {
                if ((bool)(_rotl(actor->target_flags, 32 - _ai_target_loose_target_selection_bit) & 1))
                    target_bonus = 0.1f;
                else if (prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned)
                    target_bonus = one;
                else
                    target_bonus = half;
            }
            target_bonus *= two;
        }
        if (salient) {
            if (view) {
                damage_bonus = 0.1f * view->scariness;
                damage_bonus = PIN(damage_bonus, zero, one);
            }
            damage_bonus *= two;
        }
        float distance;
        float distance_weight;
        if (actor_is_giant(actor)) {
            distance = prop_ref->distance;
            distance_weight = literal_0_66f / (one + 0.025f * distance);
            distance_weight = PIN(distance_weight, zero, one);
        } else {
            distance = prop_ref->distance;
            distance_weight = one / (one + 0.1f * distance);
            distance_weight = PIN(distance_weight, zero, one);
        }
#if defined(_XBOX) && !defined(__clang__)
        distance_weight *= constants[-4899];
#else
        distance_weight *= 8.0f;
#endif

        if (salient) {
            if (state->preferred_target ||
                (actor->preferred_ai_index != -1 && prop->actor_index != -1 &&
                    actor_perception_ai_index_matches_actor(actors, actor->preferred_ai_index, prop->actor_index)))
            {
                preference_bonus = one;
            } else if (prop->player) {
                preference_bonus = 0.05f;
            } else if (distance < 100.0f && actor->root_vehicle_index != -1) {
                real_vector3d direction;
                long occupant_index;
                vehicle_player_occupant(actor->root_vehicle_index, &occupant_index, false);
                if (occupant_index != -1) {
                    unit_datum *occupant = (unit_datum *)headers[datum_index_to_absolute_index(occupant_index)].datum;
                    if (!game_team_is_enemy((e_game_team)actor->team_index, (e_game_team)occupant->unit.team_index)) {
                        if (view)
                            direction = view->actor_to_prop;
                        else {
                            vector_from_points3d(&actor->position.body_position, &state->body_position, &direction);
                            normalize3d(&direction);
                        }
                        preference_bonus = actor_perception_salience_dot(occupant->unit.desired_facing_vector, direction) < zero
                            ? zero
                            : actor_perception_salience_dot(occupant->unit.desired_facing_vector, direction);
                        if (prop_ref->distance > 50.0f)
                            preference_bonus *= one - (prop_ref->distance - 50.0f) * 0.02f;
                        preference_bonus = PIN(preference_bonus, zero, one);
                    }
                }
            }
            if (actor->preferred_target_team_index != -1 && prop->team_index == actor->preferred_target_team_index)
                preference_bonus = MAX(preference_bonus, half);
#if defined(_XBOX) && !defined(__clang__)
            preference_bonus *= constants[-4899];
#else
            preference_bonus *= 8.0f;
#endif
        }
        salience = (distance_weight + damage_bonus + preference_bonus + target_bonus + range_weight + status_weight) * 0.032258064f;
        if (prop_ref->type != _prop_type_enemy && !prop_ref->perception)
            salient = false;
    } else {
        salience = 0.0f;
        salient = false;
    }
    prop_ref->salience = salience;
    if (salient) prop_ref->flags.m_storage |= FLAG(_prop_ref_valid_target_bit); else prop_ref->flags.m_storage &= ~FLAG(_prop_ref_valid_target_bit);
    prop_ref->flags.set(_prop_ref_salience_dirty_bit, false);
    prop = datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index);
    if (prop->salience < salience)
        prop->salience = salience;
}

// @address 0x57d698 ?actor_perception_unreachable@@YAXJJ_N0@Z
void actor_perception_unreachable(long actor_index, long prop_ref_index, bool unreachable, bool recompute_salience)
{
    prop_ref_datum *prop_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, prop_ref_index);
    long view_index = prop_ref->tracking_index;
    if (view_index != -1) {
        tracking_datum *view_datum = datum_get_typed<tracking_datum>(TLS_PROP_DATA, view_index);
        if (view_datum != 0) {
            prop_view *view = &view_datum->view;
            if (view != 0) {
            if (unreachable) {
                view->last_unreachable_time = TLS_GAME_TIME_GLOBALS->time;
                if (!actor_has_ranged_weapon(actor_index))
                    actor_perception_unassailable(actor_index, prop_ref_index, unreachable, false);
            } else {
                view->last_unreachable_time = -1;
            }
            if (recompute_salience)
                actor_compute_prop_salience(actor_index, prop_ref_index, _prop_stimulus_none);
            }
        }
    }
}


bool actor_perception_danger_zone_interesting(long actor_index, long object_index, float distance, short danger_type)
{
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    bool result = false;
    if (actor->danger_zone.danger_type < danger_type) {
        result = true;
    } else if (actor->danger_zone.danger_type == danger_type && actor->danger_zone.object_index != object_index &&
               (distance < actor->danger_zone.current_distance_from_actor || actor->danger_zone.attached_to_us)) {
        result = true;
    }
    return result;
}


// 0xfb3f8
extern "C" void actor_perception_initialize_audibility_table(audibility_table *table, long scenario_index, long zone_set_index)
{
    scenario_index = global_scenario_index;
    table->audibility = 0;
    actor_audibility_bsp *bsp = table->cluster_reference_to_room_index;
    for (long bsp_left = 15; bsp_left >= 0; bsp_left--, bsp++) {
        bsp->values = 0;
        bsp->count = 0;
    }
    if (zone_set_index != -1) {
        scenario *scenario = (struct scenario *)tag_get('scnr', scenario_index);
        long audibility_index = ((s_scenario_zone_set *)scenario->zone_sets.address)[zone_set_index].new_audibility_index;
        if (audibility_index != -1) {
            table->audibility = &((s_game_audibility *)scenario->zone_set_audibility.address)[audibility_index];
            for (long bsp_index = 0; bsp_index < scenario->structure_bsp_references.count; bsp_index++) {
                actor_audibility_bsp &bsp = table->cluster_reference_to_room_index[bsp_index];
                s_game_audibility *audibility = (s_game_audibility *)table->audibility;
                s_game_audibility_bsp_mapping &entry =
                    ((s_game_audibility_bsp_mapping *)audibility->bsp_cluster_to_room_index_bounds.address)[bsp_index];
                long count = entry.room_index_count;
                short *values = &((short *)((s_game_audibility *)table->audibility)->cluster_reference_to_room_index_storage.address)[entry.first_room_index];
                bsp.values = values;
                bsp.count = count;
            }
        }
    }
}

// the class of the actor's current target prop (0 when it has none or the target has no view)
short target_get_prop_class(actor_datum *actor)
{
    return inl_target_get_prop_class(actor);
}






short actor_audibility_at_point(long actor_index, actor_position_data *sense_position, const real_point3d *position, const s_location *location,
    short sound_volume, float perception_factor, short line_of_sight)
{
    actor_datum *actor =
        datum_get_typed<actor_datum>(actor_data, actor_index);
    character_perception_properties *properties = (character_perception_properties *)actor_perception_properties_get(actor_index);
    actor_position_data *actor_position = (actor_position_data *)sense_position;
    short result = _actor_perception_none;
    if (properties != 0 && sound_volume != _ai_sound_volume_silent && (unsigned char)actor_position->body_location.cluster_reference.bsp_index != 255 &&
        (unsigned char)location->cluster_reference.bsp_index != 255)
    {
        real_vector3d delta;
        vector_from_points3d(&actor_position->head_position, position, &delta);
        float distance_squared = magnitude_squared3d(&delta);
        float hearing_distance = properties->hearing_distance;
        if (!(dot_product3d(&actor_position->body_facing, &delta) >= 0.0f))
            hearing_distance *= 0.8f;
        if (actor->state_mode == _actor_mode_alert)
            hearing_distance *= 0.7f;
        else if (actor->state_mode == _actor_mode_asleep)
            hearing_distance *= 0.4f;
        if (sound_volume == _ai_sound_volume_quiet) {
            hearing_distance *= 0.2f;
        } else {
            if (sound_volume == _ai_sound_volume_medium)
                hearing_distance *= 0.45f;
            else if (sound_volume == _ai_sound_volume_shout)
                hearing_distance *= 0.7f;
        }
        if (scenario_location_deafening(&actor_position->body_location) || scenario_location_deafening(location))
            hearing_distance *= 0.25f;
        if (line_of_sight != _ai_line_of_sight_clear && line_of_sight != _ai_line_of_sight_occluded)
            hearing_distance *= 0.7f;
        if (!(distance_squared >= hearing_distance * hearing_distance)) {
            audibility_table table;
            actor_perception_initialize_audibility_table(&table, global_scenario_index, global_zone_set_index);
            if (!structure_get_cluster_ai_deafening(
                    (s_structure_cluster_mapping *)&table, actor_position->body_location.cluster_reference, location->cluster_reference)) {
                float cluster_distance = structure_audibility_get_distance(
                    (s_structure_cluster_mapping *)&table, actor_position->body_location.cluster_packed, location->cluster_packed);
                float audible_distance = cluster_distance * AI_AUDIBILITY_DISTANCE_SCALE;
                audible_distance = MAX(audible_distance, sqrtf(distance_squared));
                if (!(audible_distance >= hearing_distance)) {
                    result = (short)(sound_volume >= _ai_sound_volume_shout ? _actor_perception_unmistakable : _actor_perception_full);
                }
            }
        }
    }
    return result;
}

// @address 0x12fa68 ?actor_get_vision_distances@@YAXJMMMPAM0@Z
void actor_get_vision_distances(long actor_index, float maximum_vision_distance, float perception_factor, float horizontal_angle, float *full_distance_reference, float *partial_distance_reference)
{
    character_perception_properties *properties = (character_perception_properties *)actor_perception_properties_get((int)actor_index);
    float peripheral = 0.0f;
    float central = 0.0f;
    if (properties)
    {
        if (horizontal_angle > properties->peripheral_vision_angle)
        {
            central = 0.0f;
            peripheral = central;
        }
        else
        {
            float near_distance = perception_factor * maximum_vision_distance;
            float far_distance = properties->peripheral_distance * perception_factor;
            float peripheral_near = 0.7f * near_distance;
            float peripheral_far = 0.7f * far_distance;
            peripheral_far = peripheral_far > 3.5f ? 3.5f : peripheral_far;
            if (horizontal_angle > properties->maximum_vision_angle)
            {
                central = far_distance;
                peripheral = peripheral_far;
            }
            else
            {
                float near_angle = properties->central_vision_angle;
                float peripheral_angle = near_angle * 0.8f;
                if (horizontal_angle < near_angle)
                    central = near_distance;
                else
                {
                    float delta = properties->maximum_vision_angle - near_angle;
                    if (delta <= 0.0f)
                        central = far_distance;
                    else
                    {
                        float t = (horizontal_angle - near_angle) / delta;
                        central = near_distance * (1.0f - t) + far_distance * t;
                    }
                }
                if (horizontal_angle < peripheral_angle)
                    peripheral = peripheral_near;
                else
                {
                    float delta = properties->maximum_vision_angle - peripheral_angle;
                    if (delta <= 0.0f)
                        peripheral = peripheral_far;
                    else
                    {
                        float t = (horizontal_angle - peripheral_angle) / delta;
                        peripheral = peripheral_near * (1.0f - t) + peripheral_far * t;
                    }
                }
            }
        }
    }
    *partial_distance_reference = central;
    *full_distance_reference = peripheral;
}

void actor_visibility_test_frustum(long actor_index, real_vector3d *relative_position, real_vector3d *forward, real_vector3d *left,
    real_vector3d *up, float vision_distance, float perception_factor, float *full_vision_distance, float *partial_vision_distance)
{
    float x = forward->i * relative_position->i + (forward->j * relative_position->j + forward->k * relative_position->k);
    float y = left->i * relative_position->i + (left->j * relative_position->j + left->k * relative_position->k);
    float z = up->i * relative_position->i + (up->j * relative_position->j + up->k * relative_position->k);
    float elevation = (float)atan2(z, sqrtf(y * y + x * x));
    if (elevation <= 0.5235988f && elevation >= -0.7853982f) {
        float azimuth = (float)atan2(y, x);
        actor_get_vision_distances(actor_index, vision_distance, perception_factor, (float)fabs(azimuth), full_vision_distance, partial_vision_distance);
    } else {
        *full_vision_distance = 0.0f;
        *partial_vision_distance = 0.0f;
    }
}

// 0x562860
int perception_qsort_compare_tracks(const void *p1, const void *p2)
{
    const perception_track *first = (const perception_track *)p1;
    const perception_track *second = (const perception_track *)p2;
    if (first->score >= second->score)
        return -1;
    return 1;
}

// 0x562b10
static __forceinline int actor_perception_dz_object_get_type(long object_index)
{
    // match: 0x57c9a0: zero-bit rotate keeps the signed compare form
    return _rotl(object_header_get(object_index)->type, 0) & 0xff;
}
static __forceinline equipment_definition *actor_perception_dz_equipment_definition_get(unsigned short definition_index)
{
    return (equipment_definition *)((void *)global_tag_instances[definition_index].definition);
}
static __forceinline const float &actor_perception_vehicle_margin_reference();
static __forceinline const float &actor_perception_danger_zone_zero_reference();

static __forceinline void actor_perception_dz_get_owner(long object_index, s_damage_owner *owner)
{
    object_header_datum *header = &((object_header_datum *)object_header_data->data)[(unsigned short)object_index];
    object_datum *object = header->datum;
    *owner = object->damage_owner;
}
void actor_perception_assess_danger_zone_danger(long actor_index, long prop_ref_index)
{
    actor_datum *actor = (actor_datum *)(actor_data->data + DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index) * sizeof(actor_datum));
    prop_ref_datum *prop_ref =
        (prop_ref_datum *)(prop_ref_data->data + DATUM_INDEX_TO_ABSOLUTE_INDEX(prop_ref_index) * sizeof(prop_ref_datum));
    object_header_datum *header = &((object_header_datum *)object_header_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(prop_ref->object_index)];
    object_datum *object = header->datum;
    float radius;
    if (actor_perception_dz_object_get_type(prop_ref->object_index) != 3) {
        radius = ((projectile_definition *)tag_get('proj', object->definition_index))->danger_radius;
    } else {
        equipment_definition *definition = actor_perception_dz_equipment_definition_get((unsigned short)object->definition_index);
        radius = definition->ai_danger_radius;
        if (definition->equipment_types[_equipment_type_motion_tracker_noise].count != 0) {
            s_damage_owner info;
            actor_perception_dz_get_owner(prop_ref->object_index, &info);
            if (!game_team_is_enemy((e_game_team)(short)actor->team_index, (e_game_team)info.damage_owner_team_index))
                return;
        }
    }
    if (radius > actor_perception_danger_zone_zero_reference() && prop_ref->distance < radius + actor_perception_vehicle_margin_reference() &&
        actor_perception_danger_zone_interesting(actor_index, prop_ref->object_index, prop_ref->distance, _actor_danger_zone_exploding))
    {
        long parent_index = -1;
        memset(&actor->danger_zone.danger_type, 0, sizeof(actor->danger_zone));
        actor->danger_zone.danger_type = _actor_danger_zone_exploding;
        actor->danger_zone.object_index = prop_ref->object_index;
        actor->danger_zone.danger_radius = radius;
        actor->danger_zone.hostility = _actor_danger_hostility_enemy;
        actor->danger_zone.pref_index = prop_ref_index;
        if (object->damage_owner.damage_owner_object_index != -1) {
            unit_datum *parent = (unit_datum *)object_try_and_get_and_verify_type(object->damage_owner.damage_owner_object_index, -1);
            if (parent != 0 && ((1 << parent->object.type) & _object_mask_unit) != 0) {
                parent_index = object->damage_owner.damage_owner_object_index;
                if (actor->unit_index != -1 && parent_index == actor->unit_index)
                    actor->danger_zone.hostility = _actor_danger_hostility_self;
                else if (!game_team_is_enemy((e_game_team)(short)actor->team_index, (e_game_team)parent->unit.team_index))
                    actor->danger_zone.hostility = _actor_danger_hostility_friend;
            }
        }
        actor->danger_zone.owner_unit_index = parent_index;
        actor_stimulus_switched_danger_zone(actor_index, prop_ref->object_index);
    }
}

// the object's first marker with a nonzero 12-bit index
// @address 0x57cbb8 ?destroyed_vehicle_is_dangerous@@YA_NJPAF@Z
bool destroyed_vehicle_is_dangerous(long object_index, short *ticks)
{
    bool found = false;
    short value = -1;
    object_datum *object = (*datum_get_typed<object_header_datum>(object_header_data, object_index)).datum;
    bool has_markers = (object->damage_flags >> _object_dead_bit) & 1;
    if (has_markers) {
        value = 0x7fff;
        int count = (unsigned int)object->damage_sections.size >> 3;
        object_damage_section *markers = (object_damage_section *)((char *)object + object->damage_sections.offset);
        for (short i = 0; i < count; i++) {
            object_damage_section *marker = &markers[i];
            if (marker->delayed_response_index != 0) {
                if (marker->delayed_response_index < 0x7fff) {
                    found = true;
                    value = marker->delayed_response_index;
                }
                break;
            }
        }
    }
    if (ticks) {
        if (found)
            *ticks = value;
        else
            *ticks = -1;
    }
    return found;
}

static __forceinline bool actor_perception_vehicle_flag(unsigned long flags, long bit) { return (flags >> bit) & 1; }
static __forceinline float actor_perception_vehicle_magnitude_squared(real_vector3d const *v) { return v->i*v->i + (v->j*v->j + v->k*v->k); }
static const float actor_perception_vehicle_wreck_radius_value = 3.5f;
static const float actor_perception_vehicle_speed_squared = 1.0f;
// @rdata 0x820228ac
static const float actor_perception_vehicle_margin_value = 10.0f;
// @address 0x57cc80 ?actor_perception_assess_vehicle_danger@@YA_NJJ@Z
bool actor_perception_assess_vehicle_danger(long actor_index, long prop_ref_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    prop_ref_datum *reference =
        datum_get_typed<prop_ref_datum>(prop_ref_data, prop_ref_index);
    unit_datum *vehicle = (unit_datum *)(*datum_get_typed<object_header_datum>(object_header_data, reference->object_index)).datum;
    vehicle_definition *definition =
            (vehicle_definition *)((void *)global_tag_instances[datum_index_to_absolute_index(vehicle->object.definition_index)].definition);
    float wreck_radius = actor_perception_vehicle_wreck_radius_value;
    long own_vehicle = ((actor_datum *)actor)->root_vehicle_index;
    bool result = false;
    bool larger = false;
    if (own_vehicle == -1) {
        larger = true;
    } else {
        unit_datum *own = (unit_datum *)(*datum_get_typed<object_header_datum>(object_header_data, own_vehicle)).datum;
        vehicle_definition *own_definition =
            (vehicle_definition *)((void *)global_tag_instances[datum_index_to_absolute_index(own->object.definition_index)].definition);
        larger = own_definition->physics.vehicle_size < definition->physics.vehicle_size;
    }
    if (larger) {
        real_vector3d velocity;
        object_get_velocities(reference->object_index, &velocity, 0);
        if (!actor_perception_vehicle_flag(definition->flags, _vehicle_does_not_cause_collision_damage_bit) &&
            actor_perception_vehicle_magnitude_squared(&velocity) > actor_perception_vehicle_speed_squared &&
            reference->distance < definition->bounding_radius + actor_perception_vehicle_margin_reference() &&
            actor_perception_danger_zone_interesting(actor_index, reference->object_index, reference->distance, _actor_danger_zone_vehicle))
        {
            memset(&actor->danger_zone.danger_type, 0, sizeof(actor->danger_zone));
            actor->danger_zone.danger_type = _actor_danger_zone_vehicle;
            actor->danger_zone.object_index = reference->object_index;
            actor->danger_zone.owner_unit_index = vehicle->unit.motion_control_unit_index;
            actor->danger_zone.danger_radius = definition->bounding_radius;
            actor->danger_zone.hostility = _actor_danger_hostility_enemy;
            actor->danger_zone.pref_index = prop_ref_index;
            if (actor->danger_zone.owner_unit_index != -1) {
                unit_datum *driver = (unit_datum *)(*datum_get_typed<object_header_datum>(object_header_data, actor->danger_zone.owner_unit_index)).datum;
                if (!game_team_is_enemy((e_game_team)(short)actor->team_index, (e_game_team)driver->unit.team_index)) actor->danger_zone.hostility = _actor_danger_hostility_friend;
            }
            actor_stimulus_switched_danger_zone(actor_index, reference->object_index);
            result = true;
        }
    }
    if (!result && vehicle->unit.motion_control_unit_index == -1 && reference->distance < wreck_radius + actor_perception_vehicle_margin_reference() &&
        actor_perception_danger_zone_interesting(actor_index, reference->object_index, reference->distance, _actor_danger_zone_exploding))
    {
        result = destroyed_vehicle_is_dangerous(reference->object_index, 0);
        if (result) {
            memset(&actor->danger_zone.danger_type, 0, sizeof(actor->danger_zone));
            actor->danger_zone.danger_type = _actor_danger_zone_exploding;
            actor->danger_zone.object_index = reference->object_index;
            actor->danger_zone.danger_radius = wreck_radius;
            actor->danger_zone.hostility = _actor_danger_hostility_enemy;
            actor->danger_zone.pref_index = prop_ref_index;
            actor->danger_zone.owner_unit_index = -1;
            actor_stimulus_switched_danger_zone(actor_index, reference->object_index);
        }
    }
    return result;
}

// record verbatim, decls renamed on clash
__forceinline actor_datum *actor_perception_suicide_actor_get(long index)
{
    return datum_get_typed<actor_datum>(actor_data, index);
}
__forceinline prop_ref_datum *actor_perception_suicide_prop_ref_get(long index)
{
    return datum_get_typed<prop_ref_datum>(prop_ref_data, index);
}
__forceinline prop_datum *actor_perception_suicide_prop_get(long index)
{
    return datum_get_typed<prop_datum>(prop_data, index);
}
__forceinline unit_definition *actor_perception_suicide_definition_get(long index)
{
    return (unit_definition *)((void *)global_tag_instances[datum_index_to_absolute_index(index)].definition);
}

bool actor_perception_assess_suicide_danger(long actor_index, long prop_ref_index) {
 actor_datum *actor=actor_perception_suicide_actor_get(actor_index);
 prop_ref_datum *pref=actor_perception_suicide_prop_ref_get(prop_ref_index);
 float radius=1.5f;
 bool suicide=false;
 bool result=false;
 if(pref->status>=_prop_status_acknowledged && radius>0.0f && pref->distance<radius+10.0f) {
  object_datum *unit=object_get(pref->object_index);
  unit_definition *definition=actor_perception_suicide_definition_get(unit->definition_index);
  if(motor_animation_get_state(pref->object_index)==_string_id_global__landing_dead) suicide=(definition->flags>>_unit_is_destroyed_after_dying_bit)&1;
  // match: 0x57cf30: fresh prop_ref lookups reload object_index for both calls; pref->object_index reuses the object_get index register
  else if(unit_animation_get_action_name(actor_perception_suicide_prop_ref_get(prop_ref_index)->object_index)==_string_id_global__melee) suicide=(definition->flags>>_unit_melee_attack_is_fatal_bit)&1;
  if(suicide && actor_perception_danger_zone_interesting(actor_index,actor_perception_suicide_prop_ref_get(prop_ref_index)->object_index,pref->distance,_actor_danger_zone_suicide)) {
   prop_datum *prop=actor_perception_suicide_prop_get(pref->prop_index);
   memset(&actor->danger_zone, 0, sizeof(actor->danger_zone));
   actor->danger_zone.danger_type=_actor_danger_zone_suicide;
   actor->danger_zone.object_index=pref->object_index;
   actor->danger_zone.danger_radius=1.5f;
   actor->danger_zone.hostility=!prop->enemy;
   actor->danger_zone.pref_index=-1;
   actor_stimulus_switched_danger_zone(actor_index,pref->object_index);
   result=true;
  }
 }
 return result;
}

void actor_perception_forget_recent_damage(long actor_index)
{
    actor_prop_ref_iterator iterator;
    prop_ref_datum *prop_ref;
    actor_prop_ref_iterator_new(&iterator, actor_index);
    while ((prop_ref = actor_prop_ref_iterator_next(&iterator)) != 0) {
        if (prop_ref->stimulus == _prop_stimulus_damage) {
            prop_ref->stimulus = -1;
            prop_ref->stimulus_decay_ticks = 0;
        }
    }
}


// 0x563c90
short calculate_prop_class(long actor_index, e_ai_posture my_posture, prop_ref_datum *prop_ref)
{
    prop_view *view = prop_view_get(prop_ref);
    short prop_class = _prop_class_none;
    if (prop_ref->status == _prop_status_unacknowledged) {
        prop_class = _prop_class_none;
    } else if (prop_ref->type != _prop_type_enemy && prop_ref->type != _prop_type_enemy_body) {
        prop_class = _prop_class_none;
    } else if (prop_state_get(prop_ref)->dead) {
        prop_class = _prop_class_dead_enemy;
    } else if (prop_ref->stimulus == _prop_stimulus_damage) {
        prop_class = _prop_class_damaging_enemy;
    } else if (prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned) {
        bool unattended = false;
        if (my_posture > _ai_posture_none && k_behavior_posture_info[my_posture].disallow_targeting) {
            prop_datum *prop = datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index);
            if (prop->actor_index != -1) {
                actor_datum *actor = datum_get_typed<actor_datum>(actor_data, prop->actor_index);
                unattended = true;
                if (actor->target_prop_index != -1) {
                    prop_ref_datum *target_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, actor->target_prop_index);
                    if ((datum_get_typed<prop_datum>(prop_data, target_ref->prop_index))->actor_index == actor_index)
                        unattended = false;
                }
            }
            if (unattended)
                prop_class = _prop_class_non_attacking_enemy;
        }
        if (!unattended) {
            prop_class = _prop_class_visible_enemy;
            if (prop_ref->distance < 2.0f) {
                prop_class = _prop_class_very_close_enemy;
            } else {
                if (prop_ref->distance < 12.0f)
                    prop_class = _prop_class_nearby_enemy;
                if (view && view->quantized_facing <= _prop_facing_central) {
                    prop_class = _prop_class_potentially_dangerous_enemy;
                    if (prop_state_get(prop_ref)->shooting) {
                        prop_class = _prop_class_dangerous_enemy;
                        if (view->quantized_facing <= _prop_facing_nearby)
                            prop_class = _prop_class_attacking_enemy;
                    }
                }
            }
        }
    } else if (prop_ref->status >= _prop_status_orphan) {
        if (view) {
            if ((view->flags & FLAG(_actor_view_abandoned_search_bit)) != 0)
                prop_class = _prop_class_disregarded_orphan;
            else if ((view->flags & FLAG(_actor_view_orphan_inspected_bit)) != 0)
                prop_class = _prop_class_inspected_orphan;
            else if ((float)(TLS_GAME_TIME_GLOBALS->time - view->last_visible_time) * TLS_GAME_TIME_GLOBALS->tick_length < 1.0f && view->prop_class >= _prop_class_certain_orphan)
                prop_class = _prop_class_certain_orphan;
            else
                prop_class = _prop_class_uninspected_orphan;
        } else {
            prop_class = _prop_class_disregarded_orphan;
        }
    }
    if (view)
        view->prop_class = prop_class;
    return prop_class;
}

bool actor_is_majorly_scary(long actor_index)
{
  actor_datum *owner = datum_get_typed<actor_datum>(actor_data, actor_index);
  character_general_properties *definition = (character_general_properties *)character_definition_general_properties_get(owner->character_definition_index);
  bool result = false;
  if (definition && global_game_globals->ai_globals.count() > 0)
    result = definition->scariness >= ((s_ai_globals_definition *)global_game_globals->ai_globals.address)->scary_target_threshold;
  return result;
}


bool unit_has_scary_weapon(long unit_index)
{
    object_header_datum *headers = (object_header_datum *)object_header_data->data;
    long weapon_index = -1;
    unit_datum *unit = (unit_datum *)headers[datum_index_to_absolute_index(unit_index)].datum;
    if (unit->unit.current_weapon_index != -1)
        weapon_index = unit->unit.weapon_object_indices[unit->unit.current_weapon_index];
    bool result = false;
    if (weapon_index != -1 && global_game_globals->ai_globals.count() > 0) {
        object_datum *weapon = (object_datum *)headers[datum_index_to_absolute_index(weapon_index)].datum;
        result = ((weapon_definition *)global_tag_instances[datum_index_to_absolute_index(weapon->definition_index)].definition)->scariness >=
            ((s_ai_globals_definition *)global_game_globals->ai_globals.address)->scary_weapon_threshold;
    }
    return result;
}



void calculate_scariness(long actor_index, const prop_ref_datum *prop_ref, const prop_datum *owner_prop, prop_view *view)
{
  const prop_datum *prop = datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index);
  if (prop->enemy && prop_state_get(prop_ref)->dead == false) {
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    float scariness;
    if (owner_prop->actor_index != -1) {
      actor_datum *owner = datum_get_typed<actor_datum>(actor_data, owner_prop->actor_index);
      scariness = owner->scariness;
    } else {
      scariness = actor_get_inherent_scariness(prop_ref->object_index);
    }
    float delta = scariness - actor->scariness;
    if (delta < 0.0f)
      delta = 0.0f;
    view->scariness = delta;
  } else {
    view->scariness = 0.0f;
  }
}

// 0x5642a8
float get_awareness_delta(long actor_index, long prop_ref_index, short perception)
{
    float delta = 0.0f;
    character_perception_properties *properties = actor_perception_properties_get(actor_index);
    if (properties) {
        prop_ref_datum *prop_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, prop_ref_index);
        switch (prop_ref->type - 1) {
        case 2: {
            delta = 1.0f;
            object_header_datum *header = datum_get_typed<object_header_datum>(object_header_data, prop_ref->object_index);
            if (header->type == _object_type_equipment) {
                object_datum *object = (object_datum *)header->datum;
                equipment_definition *definition =
                    (equipment_definition *)global_tag_instances[datum_index_to_absolute_index(object->definition_index)].definition;
                if (definition->ai_awareness_time > 0.0f)
                    delta = TLS_GAME_TIME_GLOBALS->tick_length / definition->ai_awareness_time;
            }
            break;
        }
        case 1:
        case 3:
        case 7:
            delta = 1.0f;
            break;
        case 0:
            if (prop_state_get(prop_ref)->vehicle_index != -1) {
                delta = 1.0f;
                break;
            }
        case 4:
        case 5:
        case 6: {
            e_perception_mode mode = actor_get_perception_mode(actor_index);
            long table[4][4] = {
                { 0, 1, 2, 3 },
                { 0, 1, 2, 3 },
                { 0, 2, 4, 4 },
                { 0, 0, 2, 4 }
            };
            if (properties->awareness_time > 0.0f)
                delta = TLS_GAME_TIME_GLOBALS->tick_length / properties->awareness_time;
            else
                delta = 1.0f;
            short level = (short)table[mode][perception];
            switch (level) {
            case 0:
                delta = 0.0f;
                break;
            case 1:
                delta = delta * 0.5f;
                break;
            case 3:
                delta = delta * 2.0f;
                break;
            case 4:
                delta = 1.0f;
                break;
            case 2:
            default:
                break;
            }
            delta = (delta > 0.0f ? delta : 0.0f) < 1.0f ? (delta > 0.0f ? delta : 0.0f) : 1.0f;
            break;
        }
        default:
            break;
        }
    }
    return delta;
}


#if defined(_XBOX) && !defined(__clang__)
#define k_actor_perception_real_one AI_PERCEPTION_REAL_CONSTANTS[0]
#define k_actor_perception_real_zero AI_PERCEPTION_REAL_CONSTANTS[200]
#define k_actor_perception_real_0_8 AI_PERCEPTION_REAL_CONSTANTS[197]
#define k_actor_perception_real_0_6 AI_PERCEPTION_REAL_CONSTANTS[198]
#define k_actor_perception_real_0_3 AI_PERCEPTION_REAL_CONSTANTS[199]
#else
#define k_actor_perception_real_one 1.0f
#define k_actor_perception_real_zero 0.0f
#define k_actor_perception_real_0_8 0.8f
#define k_actor_perception_real_0_6 0.6f
#define k_actor_perception_real_0_3 0.3f
#endif

void calculate_awareness(prop_ref_datum *prop_ref, prop_view *view) {
 if ((*datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index)).enemy && !prop_state_get(prop_ref)->dead) {
  float one=k_actor_perception_real_one;
  if(view->awareness_of_me > one) view->awareness_of_me=one;
  float awareness;
  if(prop_ref->stimulus == _prop_stimulus_damage) awareness=one;
  else if(prop_ref->line_of_sight >= _ai_line_of_sight_from_cover) {
   if(view->quantized_facing == _prop_facing_behind) awareness=k_actor_perception_real_zero;
   else if(view->quantized_facing == _prop_facing_peripheral) awareness=k_actor_perception_real_0_3;
   else if(view->quantized_facing == _prop_facing_central) awareness=k_actor_perception_real_0_6;
   else awareness=k_actor_perception_real_0_8;
  } else awareness=k_actor_perception_real_zero;
  if(awareness >= view->awareness_of_me) view->awareness_of_me=awareness;
  else view->awareness_of_me=0.995f*view->awareness_of_me+0.004999995f*awareness;
 } else view->awareness_of_me=k_actor_perception_real_zero;
}


typedef real_vector2d real_vector2d_t;

static __forceinline biped_datum *actor_perception_blockage_object_get(long index)
{
    return (biped_datum *)(*datum_get_typed<object_header_datum>(object_header_data, index)).datum;
}
static __forceinline bool actor_perception_blockage_test_flag(unsigned long flags, long bit)
{
    return (flags >> bit) & 1;
}
static __forceinline float actor_perception_blockage_dot2d(real_vector2d horizontal, const real_vector3d &offset)
{
    return horizontal.i * offset.i + horizontal.j * offset.j;
}
// @rdata 0x82022570
static const float k_actor_perception_blockage_outer_margin = 0.6f;
// @rdata 0x82022574
static const float k_actor_perception_blockage_inner_margin = 0.3f;
// @rdata 0x82024334
static const float k_actor_perception_blockage_crouch_scale = 2.0f;
static __forceinline float actor_perception_blockage_cone_threshold(float distance)
{
    return distance * 0.8660254f;
}
static __forceinline bool actor_perception_blockage_object_valid(long index)
{
    bool valid = false;
    if (index != -1) {
        object_header_datum *header = datum_get_typed<object_header_datum>(object_header_data, index);
        if (((1 << header->type) & _object_mask_biped) != 0) {
            biped_datum *object = (biped_datum *)header->datum;
            if (actor_perception_blockage_test_flag(object->object.physics_flags, _object_connected_to_physics_bit)
                && (object->biped.physics.m_mode == c_character_physics_component::_mode_ground || object->biped.physics.m_mode == c_character_physics_component::_mode_posture))
                valid = true;
        }
    }
    return valid;
}
// @address 0x12e138 actor_perception_aiming_vector_test_blockage
extern "C" short actor_perception_aiming_vector_test_blockage(const real_point3d *source_position, const real_vector3d *source_vector,
    const real_point3d *friend_position, long object_index, real_vector3d *friend_direction_to_aiming_vector, float *distance_to_friend_ref)
{
    short result = _actor_aiming_clear;
    if (actor_perception_blockage_object_valid(object_index)) {
        if (distance_to_friend_ref)
            *distance_to_friend_ref = 0.0f;
        if (friend_direction_to_aiming_vector)
            *friend_direction_to_aiming_vector = *global_zero_vector3d;
        biped_datum *object = actor_perception_blockage_object_get(object_index);
        const biped_definition *definition =
            (const biped_definition *)tag_get('bipd', object->object.definition_index);
        float height = actor_perception_blockage_test_flag(definition->physics.flags, s_character_physics_definition::_shape_spherical_bit)
            ? definition->physics.collision_radius * k_actor_perception_blockage_crouch_scale
            : definition->physics.collision_height_standing;
        real_vector2d horizontal = source_vector->xy;
        if (normalize2d(&horizontal) > 0.0f) {
            real_vector3d offset;
            vector_from_points3d(source_position, friend_position, &offset);
            float distance = magnitude2d(&offset.xy);
            if (distance_to_friend_ref)
                *distance_to_friend_ref = distance;
            float dot = actor_perception_blockage_dot2d(horizontal, offset);
            if (dot > actor_perception_blockage_cone_threshold(distance)) {
                real_vector3d projection;
                point_from_line3d(&offset, source_vector, -dot, &projection);
                if (friend_direction_to_aiming_vector) {
                    friend_direction_to_aiming_vector->i = -projection.i;
                    friend_direction_to_aiming_vector->j = -projection.j;
                    friend_direction_to_aiming_vector->k = -projection.k;
                }
                if (projection.k > -0.3f && projection.k < height + k_actor_perception_blockage_inner_margin)
                    result = _actor_aiming_blocked;
                else if (projection.k > -0.6f && projection.k < height + k_actor_perception_blockage_outer_margin)
                    result = _actor_aiming_occluded;
                else
                    result = _actor_aiming_clear;
                if (result > _actor_aiming_clear) {
                    float distance_squared = projection.i * projection.i + projection.j * projection.j;
                    if (distance_squared >= 0.36f) {
                        if (distance_squared < 1.21f)
                            result = _actor_aiming_occluded;
                        else
                            result = _actor_aiming_clear;
                    }
                }
            }
        }
    }
    return result;
}

extern "C" {
// @address 0x74d280 k_clump_state_combat_status
short k_clump_state_combat_status[] = { _actor_combat_status_asleep, _actor_combat_status_asleep, _actor_combat_status_alert, _actor_combat_status_active };
// @address 0x74f78c k_movement_combat_status_index
short k_movement_combat_status_index[] = { 0, 3, 0, 3 };
// @address 0x74c808 k_movement_combat_status_table
short k_movement_combat_status_table[] = { _actor_combat_status_asleep, _actor_combat_status_idle, _actor_combat_status_alert, _actor_combat_status_active };
}

static __forceinline short actor_perception_ai_player_index_get(long player_index)
{
 short result = -1;
 for (long index = 0; index < 4; index++) {
  if (tls_ai_players()[index].player_index == player_index) { result = (short)index; break; }
 }
 return result;
}
static __forceinline short actor_perception_latched_combat_status(long actor_index)
{
 short status=global_style_status_mapping[0];
 style_definition *style=actor_get_task_style(actor_index);
 if(style) status=global_style_status_mapping[style->status_decay_option];
 return status;
}


// 0xd1c58 actor_perception_find_sense_position: actor sense-position fallback.
// The datum is the 0xa8c-byte actor array entry; a swarm-driven actor forwards
// to swarm_perception_find_sense_position, otherwise its stored 52-byte sense
// position (a full actor_position_data) is copied out with memcpy.
bool actor_perception_find_sense_position(long actor_index, const real_point3d *position, actor_position_data *sense_position)
{
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    if (actor->swarm && actor->swarm_index != -1)
        return swarm_perception_find_sense_position(actor->swarm_index, position, sense_position);
    memcpy(sense_position, &actor->position, sizeof(actor->position));
    return true;
}


// The AI-script unit uses the C++ declaration of the accepted C operation.
// Keep the linkage bridge transparent so both declarations share its body.

extern "C++" {
    bool squad_ancestor_of_squad_group(unsigned int squad_index, int squad_group_index)
    {
        return actor_perception_salience_squads::squad_ancestor_of_squad_group(squad_index, squad_group_index);
    }
}

// @address 0xc4cf0 ?actor_perception_set_target@@YAXJJ@Z
void actor_perception_set_target(long actor_index, long best_target_prop_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    long old_target_prop_index = actor->target_prop_index;
    actor->target_prop_index = best_target_prop_index;
    if (old_target_prop_index != -1)
        actor_compute_prop_salience(actor_index, old_target_prop_index, _prop_stimulus_none);
    if (best_target_prop_index != -1)
        actor_compute_prop_salience(actor_index, actor->target_prop_index, _prop_stimulus_none);
}

// @address 0xbe2f0 ?actor_get_weapon@@YAJJ@Z
// @address 0xbe3c0 ?actor_executing_layer@@YAFJF@Z
// @address 0xfb880 ?equipment_active_fraction@@YAMJ@Z
static __forceinline unit_datum *scariness_object_get(long index)
{
    return (unit_datum *)(*datum_get_typed<object_header_datum>(object_header_data, index)).datum;
}
static __forceinline void *scariness_tag_get(long index)
{
    return ((void *)global_tag_instances[datum_index_to_absolute_index(index)].definition);
}
static __forceinline long scariness_inventory_get_weapon(unit_datum *unit, signed char slot)
{
    long result = -1;
    if (slot != -1)
        result = unit->unit.weapon_object_indices[slot];
    return result;
}

// @address 0xbe030 ?actor_get_inherent_scariness@@YAMJ@Z
float actor_get_inherent_scariness(long object_index)
{
    float scariness = k_actor_perception_real_zero;
    if (object_index != -1) {
        unit_datum *unit = scariness_object_get(object_index);
        s_game_globals *game_globals = (s_game_globals *)global_game_globals;
        s_ai_globals_definition *ai_globals = 0;
        if (game_globals->ai_globals.count() > 0)
            ai_globals = (s_ai_globals_definition *)game_globals->ai_globals.address;
        if ((_rotl(unit->object.damage_flags, 32 - _object_dead_bit) & 1) == 0 && ((1 << unit->object.object_identifier.get_type()) & _object_mask_unit) != 0) {
            long actor_index = unit->unit.actor_index;
            actor_datum *actor = 0;
            if (actor_index != -1)
                actor = (actor_datum *)(actor_data->data + (unsigned short)actor_index * sizeof(actor_datum));
            long weapon_index;
            if (actor) {
                character_general_properties *general = (character_general_properties *)character_definition_general_properties_get(actor->character_definition_index);
                scariness = general->scariness;
                weapon_index = actor_get_weapon(actor_index);
            } else {
                weapon_index = scariness_inventory_get_weapon(unit, unit->unit.current_weapon_index);
                if (unit->unit.player_index != -1 && ai_globals)
                    scariness = ai_globals->player_scariness;
            }
            long secondary_weapon_index = scariness_inventory_get_weapon(unit, unit->unit.secondary_weapon_index);
            if (unit->object.parent_object_index != -1) {
                unit_datum *parent = scariness_object_get(unit->object.parent_object_index);
                if (parent->object.object_identifier.get_type() == _object_type_vehicle) {
                    unit_definition *vehicle = (unit_definition *)scariness_tag_get(parent->object.definition_index);
                    short seat_index = unit->unit.parent_seat_index;
                    if (seat_index != -1)
                        scariness += ((unit_seat *)vehicle->seats.address)[seat_index].scariness;
                }
            }
            if (weapon_index != -1) {
                weapon_datum *weapon = (weapon_datum *)scariness_object_get(weapon_index);
                weapon_definition *definition = (weapon_definition *)scariness_tag_get(weapon->definition_index);
                scariness += definition->scariness;
            }
            if (secondary_weapon_index != -1) {
                weapon_datum *weapon = (weapon_datum *)scariness_object_get(secondary_weapon_index);
                weapon_definition *definition = (weapon_definition *)scariness_tag_get(weapon->definition_index);
                scariness += definition->scariness;
            }
            if (actor && ai_globals) {
                if (actor->berserk)
                    scariness += ai_globals->berserking_actor_scariness;
                if (actor_executing_layer(actor_index, _kamikaze_behavior) != -1)
                    scariness += ai_globals->kamikazeing_actor_scariness;
            }
            if (ai_globals && unit->unit.player_index != -1) {
                long equipment_index = unit->unit.equipment_object_index;
                if (equipment_index != -1) {
                    float fraction = equipment_active_fraction(equipment_index);
                    equipment_datum *equipment = (equipment_datum *)scariness_object_get(equipment_index);
                    equipment_definition *definition = (equipment_definition *)scariness_tag_get(equipment->item.object.definition_index);
                    if (fraction > k_actor_perception_real_zero &&
                        (k_actor_perception_real_one - fraction) * definition->duration > definition->ai_awareness_time
                        && definition->equipment_types[_equipment_type_invincibility].count != 0)
                        scariness += ai_globals->invincible_scariness;
                }
            }
        } else {
            scariness = k_actor_perception_real_zero;
        }
    }
    return scariness;
}

#undef k_actor_perception_real_one
#undef k_actor_perception_real_zero
#undef k_actor_perception_real_0_8
#undef k_actor_perception_real_0_6
#undef k_actor_perception_real_0_3

static __forceinline unsigned long *actor_perception_random_seed_address()
{
    return TLS_RANDOM_SEED;
}

// @address 0xd7f10 ?actor_perception_unassailable@@YAXJJ_N0@Z
void actor_perception_unassailable(long actor_index, long prop_ref_index, bool unassailable, bool recompute_salience)
{
    prop_ref_datum *prop_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, prop_ref_index);
    prop_view *view = prop_view_get(prop_ref);
    if (view != 0) {
        if (!unassailable) {
            view->unassailable_reset_time = -1;
        } else if (prop_ref->status >= _prop_status_acknowledged) {
            view->unassailable_reset_time = game_time_get() +
                game_seconds_to_ticks_round(
                    _real_random_range(actor_perception_random_seed_address(), 5.0f, 7.0f));
        }
        if (recompute_salience)
            actor_compute_prop_salience(actor_index, prop_ref_index, _prop_stimulus_none);
    }
}

extern "C" {
// @address 0x74d2b8 global_prop_types
const prop_type global_prop_types[] = {
    { _prop_type_unused, 0, -1, 65535, -1, 0, 0 },
    { _prop_type_enemy, 5, _prop_acknowledge_never, _prop_update_on_observation, _prop_track_always, 0, 0 },
    { _prop_type_friend, 2, _prop_acknowledge_never, _prop_update_on_observation, _prop_track_never, 0, 0 },
    { _prop_type_danger_zone, 5, _prop_acknowledge_never, _prop_update_on_observation, _prop_track_never, 0, 0 },
    { _prop_type_vehicle, 1, _prop_acknowledge_once, _prop_update_always, _prop_track_never, 0, 0 },
    { _prop_type_neutral_body, 1, _prop_acknowledge_once, _prop_update_always, _prop_track_never, 0, 0 },
    { _prop_type_enemy_body, 1, _prop_acknowledge_once, _prop_update_always, _prop_track_never, 0, 0 },
    { _prop_type_friend_body, 5, _prop_acknowledge_once, _prop_update_always, _prop_track_never, 0, 0 },
    { _prop_type_interesting_object, 1, _prop_acknowledge_once, _prop_update_always, _prop_track_never, 0, 0 },
};
}
// @address 0x57c710 ?actor_acknowledged_props_update@@YAXJ@Z
void actor_acknowledged_props_update(long actor_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    perception_track tracks[256];
    short track_count = 0;
    bool cleanup_attempted = false;
    actor_prop_ref_iterator iterator;
    // match: 0x57c710: reuse the actor lookup when initializing the shared cursor.
    iterator.index = -1;
    iterator.next_index = actor->first_prop_ref_index;
    prop_ref_datum *prop_ref;
    while ((prop_ref = (prop_ref_datum *)actor_prop_ref_iterator_next(&iterator)) != 0) {
        float weight = prop_track_weight(iterator.index);
        if (weight > 0.0f && prop_ref->status >= _prop_status_acknowledged && global_prop_types[prop_ref->type].track_policy == _prop_track_always) {
            tracks[track_count].prop_ref_index = iterator.index;
            tracks[track_count].score = weight;
            track_count++;
        } else if (prop_ref->tracking_index != NONE) {
            prop_remove_tracking(actor_index, iterator.index);
        }
    }
    if (track_count > 4)
        qsort(tracks, track_count, sizeof(perception_track), perception_qsort_compare_tracks);
    for (short i = 0; i < track_count; i++) {
        short track_index = track_count > 4 ? (short)((i + 4) % track_count) : i;
        perception_track *track = &tracks[track_index];
        long prop_ref_index = track->prop_ref_index;
        prop_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, prop_ref_index);
        if (track_index < 4) {
            if (prop_ref->tracking_index == NONE && track->score > actor->min_trackable_weight) {
                actor_position_data target_position;
                actor_position_data sense_position;
                ::actor_perception_find_target_data(prop_ref->object_index, &target_position);
                if (actor_perception_find_sense_position(actor_index, &target_position.body_position, &sense_position)) {
                    prop_ref->tracking_index = datum_new(TLS_PROP_DATA);
                    if (prop_ref->tracking_index == NONE && !cleanup_attempted) {
                        if (tracking_data_cleanup(actor_index, track->score))
                            prop_ref->tracking_index = datum_new(TLS_PROP_DATA);
                        cleanup_attempted = true;
                    }
                    if (prop_ref->tracking_index != NONE) {
                        tracking_datum *view_datum = datum_get_typed<tracking_datum>(TLS_PROP_DATA, prop_ref->tracking_index);
                        prop_state_new(&view_datum->state);
                        prop_view_new(&view_datum->view);
                        actor_prop_state_refresh(actor_index, prop_ref_index, &sense_position, &target_position, true);
                    }
                }
            }
        } else if (prop_ref->tracking_index != NONE) {
            prop_remove_tracking(actor_index, prop_ref_index);
            actor_compute_prop_salience(actor_index, prop_ref_index, _prop_stimulus_none);
        }
    }
}

// @rdata 0x82022578
static const float k_actor_perception_zero_salience = 0.0f;

static __forceinline void actor_perception_refresh_awareness_count(actor_datum *actor)
{
    if (actor->target_prop_index != -1) {
        const prop_ref_datum *target_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, actor->target_prop_index);
        signed char awareness = target_ref->status;
        if (awareness >= _prop_status_acknowledged && awareness <= _prop_status_becoming_orphaned) {
            actor->since_any_target_visible_timer = 0;
            return;
        }
    }
    long count = actor->since_any_target_visible_timer;
    if (count != -1 && count < 0x7fff)
        actor->since_any_target_visible_timer = count + 1;
}

// @address 0xc4a80 actor_situation_update
extern "C" void actor_situation_update(long actor_index)
{
    float best_salience = k_actor_perception_zero_salience;
    long best_prop = -1;
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    short best_class = _prop_class_none;
    long best_index = -1;
    bool target_seen = false;
    e_ai_posture posture = (e_ai_posture)actor_get_posture(actor_index);
    prop_datum *prop;
    memset(&actor->situation, 0, sizeof(actor->situation));
    actor_prop_ref_iterator iterator;
    actor_prop_ref_iterator_new(&iterator, actor_index);
    prop_ref_datum *prop_ref;
    while ((prop_ref = (prop_ref_datum *)actor_prop_ref_iterator_next(&iterator)) != 0) {
        long current_prop = iterator.index;
        prop_view *view = 0;
        if (prop_ref->tracking_index != -1) {
            tracking_datum *view_datum = datum_get_typed<tracking_datum>(TLS_PROP_DATA, prop_ref->tracking_index);
            if (view_datum)
                view = &view_datum->view;
        }
        prop = datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index);
        if ((prop_ref->flags.m_storage & FLAG(_prop_ref_salience_dirty_bit)) != 0)
            actor_compute_prop_salience(actor_index, current_prop, _prop_stimulus_none);
        if ((prop_ref->flags.m_storage & FLAG(_prop_ref_valid_target_bit)) == 0)
            continue;
        if (current_prop == actor->target_prop_index)
            target_seen = true;
        if (!(prop_ref->salience <= best_salience)) {
            best_prop = current_prop;
            best_salience = prop_ref->salience;
        }
        short prop_class = calculate_prop_class(actor_index, posture, prop_ref);
        if (prop_class > best_class) {
            best_class = prop_class;
            best_index = current_prop;
        }
        if (!view)
            continue;
        calculate_awareness(prop_ref, view);
        calculate_scariness(actor_index, prop_ref, prop, view);
        actor->situation.known_enemies++;
    }
    actor->situation.highest_prop_class = best_class;
    actor->situation.highest_prop_class_prop_index = best_index;
    if (best_prop != actor->target_prop_index && (((_rotl(actor->target_flags, 32 - _ai_target_disallow_target_change_bit) & 1) == 0) || !target_seen)) {
        actor_perception_set_target(actor_index, best_prop);
        stimulus_register(actor_index, _stimulus_changed_target, 1, _desire_important);
    }
    actor_perception_refresh_awareness_count(actor);
    actor->target_flags &= ~FLAG(_ai_target_region_chosen_this_tick_bit);
    actor_combat_status_update(actor_index);
}


static __forceinline const float &actor_perception_vehicle_margin_reference()
{
    return actor_perception_vehicle_margin_value;
}

static __forceinline const float &actor_perception_danger_zone_zero_reference()
{
    return k_actor_perception_zero_salience;
}

// @rdata 0x820224fc..0x82022468
static const short actor_perception_combat_status_table[14] = { _actor_combat_status_idle, _actor_combat_status_idle, _actor_combat_status_idle, _actor_combat_status_alert, _actor_combat_status_active, _actor_combat_status_uninspected, _actor_combat_status_certain, _actor_combat_status_visible, _actor_combat_status_clear_los, _actor_combat_status_clear_los, _actor_combat_status_dangerous, _actor_combat_status_dangerous, _actor_combat_status_dangerous, _actor_combat_status_dangerous };
// @rdata-end

// @address 0x57d778 ?actor_combat_status_update@@YAXJ@Z
void actor_combat_status_update(long actor_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    short clump_status = _actor_combat_status_idle;
    short danger_status = _actor_combat_status_asleep;
    short state_status = actor_perception_combat_status_table[actor->situation.highest_prop_class];
    if (actor->clump_index != -1)
    {
        clump_datum *clump = datum_get_typed<clump_datum>(clump_data, actor->clump_index);
        clump_status = k_clump_state_combat_status[clump->behavior_current_state];
    }
    if (actor->root_vehicle_index == -1 && state_status == _actor_combat_status_idle && actor->combat_status == _actor_combat_status_asleep)
        state_status = _actor_combat_status_asleep;
    if (actor->danger_zone.danger_type > _actor_danger_zone_none)
        danger_status = _actor_combat_status_alert;
    short status = MAX(state_status, MAX(clump_status, danger_status));

    if (status < 3)
    {
        bool forced = false;
        if (actor->combat_status > _actor_combat_status_active)
        {
            actor->combat_status_timer = 0;
            actor->combat_status = _actor_combat_status_active;
        }
        if (actor->squad_index != -1 && actor->combat_status > _actor_combat_status_asleep)
        {
            squad_datum *squad = datum_get_typed<squad_datum>(squad_data, actor->squad_index);
            if (squad_valid_task(squad))
            {
                s_task *task = &((s_task *)((s_objective *)global_scenario->ai_objectives.address)[squad->objective_index].tasks.address)[squad->task_index];
                long movement = objective_task_get_movement(actor->team_index, task);
                if (status < k_movement_combat_status_table[k_movement_combat_status_index[movement]])
                {
                    status = k_movement_combat_status_table[k_movement_combat_status_index[movement]];
                    forced = true;
                }
            }
        }
        if (!forced)
        {
            short style_status = actor_perception_latched_combat_status(actor_index);
            if (actor->combat_status >= style_status && status < style_status)
                status = style_status;
        }
        short current_status = actor->combat_status;
        if (status < current_status)
        {
            short ticks = (short)actor->combat_status_timer;
            status = current_status;
            switch (current_status)
            {
            case _actor_combat_status_active:
                if (TLS_GAME_TIME_GLOBALS->tick_length * (float)ticks < 0.0f)
                    break;
                status = _actor_combat_status_alert;
            case _actor_combat_status_alert:
                if (TLS_GAME_TIME_GLOBALS->tick_length * (float)ticks >= 15.0f)
                    status = _actor_combat_status_idle;
                break;
            }
        }
        else
            actor->combat_status_timer = 0;
    }
    else
        actor->combat_status_timer = 0;

    if (actor->first_command_script_index != -1)
    {
        command_script_datum *script = datum_get_typed<command_script_datum>(tls_command_script_data(), actor->first_command_script_index);
        if (script->forced_combat_status > status)
        {
            status = script->forced_combat_status;
            actor->combat_status_timer = 0;
        }
    }
    if (actor->combat_status != status)
    {
        if (status >= _actor_combat_status_active && actor->combat_status < _actor_combat_status_alert)
            stimulus_register(actor_index, _stimulus_surprise_combat_started, 2, _desire_important);
        actor->combat_status_timer = 0;
        actor->combat_status = status;
    }
    else
        actor->combat_status_timer++;
    if (actor->combat_status >= _actor_combat_status_visible)
        actor->had_visible_enemy = true;
}
static __forceinline bool prop_status_location_valid(const s_location *location)
{
    return (unsigned char)location->cluster_reference.bsp_index != 255;
}
static __forceinline s_cluster_reference *prop_status_cluster_reference_invalidate(s_cluster_reference *reference)
{
    *(short *)reference = -1;
    return reference;
}
static __forceinline s_cluster_reference prop_status_invalid_cluster_reference_get()
{
    s_cluster_reference result;
    prop_status_cluster_reference_invalidate(&result);
    return result;
}
static __forceinline s_cluster_reference prop_status_location_cluster_reference_get(const s_location *location)
{
    if (prop_status_location_valid(location))
        return location->cluster_reference;
    return prop_status_invalid_cluster_reference_get();
}
static __forceinline s_cluster_reference prop_status_position_cluster_reference_get(const actor_position_data *position)
{
    if ((unsigned char)position->body_location.cluster_reference.bsp_index != 255)
        return position->body_location.cluster_reference;
    return prop_status_invalid_cluster_reference_get();
}
static __forceinline unit_datum *prop_status_object_get(object_header_datum *headers, long index)
{
    return (unit_datum *)headers[datum_index_to_absolute_index(index)].datum;
}
static __forceinline long prop_status_get_root_object(object_header_datum *headers, long index)
{
    while (index != -1) {
        unit_datum *object = prop_status_object_get(headers, index);
        if (!actor_perception_vehicle_flag(object->object.flags, _object_created_with_parent_bit))
            break;
        index = object->object.parent_object_index;
    }
    return index;
}
static __forceinline prop_ref_datum *prop_status_prop_ref_get(long prop_ref_index)
{
    return datum_get_typed<prop_ref_datum>(prop_ref_data, prop_ref_index);
}
static __forceinline short prop_status_get_ineffability(long actor_index, long prop_ref_index)
{
    prop_ref_datum *prop_ref = prop_status_prop_ref_get(prop_ref_index);
    prop_datum *prop = datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index);
    short result = _actor_perception_none;
    if (prop->magic_sight_ticks > 0) {
        result = _actor_perception_unmistakable;
    } else if (prop->player && prop->enemy) {
        actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
        long squad_index = actor->squad_index;
        if (squad_index != -1 && ((*datum_get_typed<squad_datum>(squad_data, squad_index)).flags & FLAG(_squad_runtime_magically_see_player_bit)))
            result = _actor_perception_unmistakable;
    }
    return result;
}
// @address 0xbed98 ?prop_status_refresh@@YAXJJPAUactor_position_data@@0@Z
void prop_status_refresh(long actor_index, long prop_ref_index, actor_position_data *sense_position, actor_position_data *target_data)
{
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    if (!actor->active)
        return;
    prop_ref_datum *prop_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, prop_ref_index);
    prop_view *view = prop_view_get(prop_ref);
    prop_datum *prop = datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index);
    unit_datum *track_object = 0;
    long game_time = game_time_get();
    bool blind = actor_is_blind(actor_index);
    bool same_target = actor->target_prop_index == prop_ref_index;
    object_header_datum *headers = (object_header_datum *)object_header_data->data;
    unit_datum *object = prop_status_object_get(headers, prop_ref->object_index);
    if (object->object.type == _object_type_biped)
        track_object = object;
    if (actor->type == _actor_mounted_weapon && actor->unit_index != -1) {
        long vehicle = prop_status_get_root_object(headers, actor->unit_index);
        long marker_index = -1;
        bool adopted = false;
        if (vehicle != actor->unit_index) {
            unit_datum *root_object = prop_status_object_get(headers, vehicle);
            long seat_index = root_object->unit.motion_control_unit_index;
            if (seat_index != -1) {
                if (seat_index != actor->unit_index)
                    marker_index = prop_status_object_get(headers, seat_index)->unit.actor_index;
            } else if (root_object->unit.actor_index != -1) {
                marker_index = root_object->unit.actor_index;
            }
        }
        if (marker_index != -1) {
            long new_prop_ref_index = prop_ref_get_by_object_index(marker_index, prop_ref->object_index, false, _clump_importance_ignore);
            if (new_prop_ref_index != -1) {
            prop_ref_datum *new_prop_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, new_prop_ref_index);
            prop_view *new_view = prop_view_get(new_prop_ref);
            prop_ref->perception = new_prop_ref->perception;
            prop_ref->visibility_and_line_of_sight = (new_prop_ref->visibility_and_line_of_sight & 0xF0) | (prop_ref->visibility_and_line_of_sight & 0x0F);
            if (view) {
                if (new_view) {
                    view->line_of_sight = new_view->line_of_sight;
                    view->audibility = new_view->audibility;
                    view->ineffability = new_view->ineffability;
                    view->orphan_visibility = new_view->orphan_visibility;
                    view->orphan_los = new_view->orphan_los;
                } else {
                    view->line_of_sight = _ai_line_of_sight_obstructed;
                    view->orphan_los = _ai_line_of_sight_obstructed;
                    view->ineffability = _actor_perception_none;
                    view->audibility = _actor_perception_none;
                    view->orphan_visibility = _actor_perception_none;
                }
            }
            adopted = true;
            }
        }
        if (!adopted) {
            prop_ref->perception = _actor_perception_none;
            prop_ref->visibility_and_line_of_sight &= 0x0f;
            if (!view)
                return;
            view->line_of_sight = _ai_line_of_sight_obstructed;
            view->orphan_los = _ai_line_of_sight_obstructed;
            view->audibility = _actor_perception_none;
            view->ineffability = _actor_perception_none;
            view->orphan_visibility = _actor_perception_none;
        }
    } else {
        bool transparent_hit = false;
        object_header_datum *headers_los = (object_header_datum *)object_header_data->data;
        long node;
        if (track_object && track_object->object.parent_object_index != -1) {
            node = prop_status_get_root_object(headers_los, track_object->object.parent_object_index);
        } else {
            node = prop_status_get_root_object(headers_los, prop_ref->object_index);
        }
        long *hit_object = same_target ? &actor->target_occluding_object_index : 0;
        long ignore_b = actor->unit_index;
        if (ignore_b != -1) {
            long root_b = ignore_b;
            do {
                root_b = ignore_b;
                ignore_b = prop_status_object_get(headers_los, ignore_b)->object.parent_object_index;
            } while (ignore_b != -1);
            ignore_b = root_b;
        } else {
            ignore_b = -1;
        }
        long mode = prop->player && prop->enemy ? _ai_line_of_sight_expand_target : _ai_line_of_sight_normal;
        actor_position_data *sense = (actor_position_data *)sense_position;
        actor_position_data *target = (actor_position_data *)target_data;
        s_cluster_reference target_cluster = prop_status_position_cluster_reference_get(target);
        s_cluster_reference sense_cluster = prop_status_position_cluster_reference_get(sense);
        bool alternate = !same_target;
        short los = ai_test_line_of_sight(&sense->head_position, sense_cluster, &target->head_position, target_cluster, mode, false, node, ignore_b, false,
            alternate, hit_object, &transparent_hit);
        prop_ref->visibility_and_line_of_sight = (prop_ref->visibility_and_line_of_sight & 0xF0) | (los & 0x0F);
        if (prop->player) {
            long clump_index = (*datum_get_typed<actor_datum>(actor_data, actor_index)).clump_index;
            if (clump_index != -1 && los <= _ai_line_of_sight_occluded && prop_status_prop_ref_get(prop_ref_index)->distance < 25.0f)
                (*datum_get_typed<clump_datum>(clump_data, clump_index)).last_relevance_time = game_time_get();
        }
        if (view)
            view->line_of_sight = los;
        if (transparent_hit)
            prop_ref->flags.m_storage |= (unsigned char)FLAG(_prop_ref_behind_glass);
        else
            prop_ref->flags.m_storage &= (unsigned char)~FLAG(_prop_ref_behind_glass);
        if (!prop->ignore && !blind) {
            bool visible_out = false;
            short visibility = prop_get_visibility(actor_index, prop_ref_index, prop->player, los, sense_position, target_data, &visible_out);
            if (view && prop_ref->status >= _prop_status_orphan) {
                prop_state *state = prop_state_get(prop_ref);
                if (!(view->flags & FLAG(_actor_view_orphan_inspected_bit))) {
                    long *hit_object2 = same_target ? &actor->target_occluding_object_index : 0;
                    long ignore_b2 = actor->unit_index;
                    if (ignore_b2 != -1) {
                        s_data_array *header_array2 = object_header_data;
                        long root_b2 = ignore_b2;
                        do {
                            root_b2 = ignore_b2;
                            ignore_b2 = prop_status_object_get((object_header_datum *)header_array2->data, ignore_b2)->object.parent_object_index;
                        } while (ignore_b2 != -1);
                        ignore_b2 = root_b2;
                    } else {
                        ignore_b2 = -1;
                    }
                    long mode2 = prop->player && prop->enemy ? _ai_line_of_sight_expand_target : _ai_line_of_sight_normal;
                    s_cluster_reference state_cluster = prop_status_location_cluster_reference_get(
                        (const s_location *)&state->body_location);
                    s_cluster_reference sense_cluster2 = prop_status_position_cluster_reference_get(sense);
                    short los2 = ai_test_line_of_sight(&sense->head_position, sense_cluster2, &state->head_position, state_cluster, mode2, false,
                        node, ignore_b2, false, alternate, hit_object2, 0);
                    view->orphan_los = los2;
                    view->orphan_visibility = actor_visibility_at_point(actor_index, sense_position, &state->head_position, 0, los2, true, false, 0);
                } else {
                    view->orphan_visibility = _actor_perception_unmistakable;
                    if (same_target)
                        actor->target_occluding_object_index = -1;
                }
            }
            short audibility = prop_get_audibility(actor_index, prop_ref->object_index, sense_position, &target->body_position, (s_location *)&target->body_location, los);
            short ineffability = prop_status_get_ineffability(actor_index, prop_ref_index);
            prop_ref->visibility_and_line_of_sight = (prop_ref->visibility_and_line_of_sight & 0x0F) | (visibility << 4);
            if (view) {
                view->audibility = audibility;
                view->ineffability = ineffability;
            }
            signed char level = (signed char)MAX(visibility, MAX(audibility, ineffability));
            prop_ref->perception = level;
            if (level == _actor_perception_partial && prop_ref->status >= _prop_status_acknowledged)
                prop_ref->perception = _actor_perception_full;
        } else {
            prop_ref->perception = _actor_perception_none;
            prop_ref->visibility_and_line_of_sight &= 0x0f;
            if (!view)
                return;
            view->ineffability = _actor_perception_none;
            view->audibility = _actor_perception_none;
        }
    }
    if (view) {
        if (prop_ref->perception >= _actor_perception_full)
            view->last_perceived_time = game_time;
        if (prop_ref->line_of_sight > _ai_line_of_sight_clear) {
            object_get_pathfinding_location(prop_ref->object_index, 0, &view->last_visible_position);
            view->last_visible_time = game_time;
        }
    }
}


static __forceinline const long &actor_perception_refresh_unit_player_index(long object_index)
{
    unsigned long header_offset = ((unsigned long)object_index * sizeof(object_header_datum)) & (0xffff * sizeof(object_header_datum));
    object_header_datum *header = (object_header_datum *)((char *)object_header_data->data + header_offset);
    unit_datum *unit = (unit_datum *)header->datum;
    return unit->unit.player_index;
}

static __forceinline void actor_perception_refresh_aiming_vector(long unit_index, real_vector3d *aiming)
{
    const object_header_datum *headers = (object_header_datum *)object_header_data->data;
    long absolute_index = unit_index;
    absolute_index = datum_index_to_absolute_index(unit_index);
    *aiming = ((const unit_datum *)headers[absolute_index].datum)->unit.aiming_vector;
}

static __forceinline void actor_perception_refresh_player_index(long player_index, short *index)
{
    *index = actor_perception_ai_player_index_get(player_index);
}

static __forceinline void actor_perception_refresh_register_impulse(actor_datum *actor, const prop_ref_datum *reference)
{
    actor->glance_timer = (short)game_seconds_to_ticks_round(4.0f);
    actor->glance_direction.m_object_index = reference->object_index;
    actor->glance_direction.m_type = _ai_direction_object;
    short *impulse = &actor->glance_priority;
    *impulse = 1;
}

// @rdata 0x820244a4
static const float k_actor_perception_player_relevance_distance = 25.0f;
// @address 0xc4fd0 ?actor_player_prop_state_refresh@@YAXJJ@Z
void actor_player_prop_state_refresh(long actor_index, long prop_ref_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    prop_ref_datum *reference = datum_get_typed<prop_ref_datum>(prop_ref_data, prop_ref_index);
    prop_datum *prop = datum_get_typed<prop_datum>(prop_data, reference->prop_index);
    actor->player_looking_at_me = false;
    if (!prop->enemy && reference->distance < 3.0f && reference->status >= _prop_status_acknowledged && reference->status <= _prop_status_becoming_orphaned) {
        long object_index = reference->object_index;
        real_point3d position;
        object_get_origin(object_index, &position);
        object_index = reference->object_index;
        real_vector3d aiming;
        actor_perception_refresh_aiming_vector(object_index, &aiming);
        real_vector3d direction;
        vector_from_points3d(&actor->position.body_position, &position, &direction);
        if (normalize3d(&direction) == 0.0f)
            direction = *global_forward3d;
        short facing = actor_prop_facing_category(&direction, &aiming, reference->distance);
        if (!(prop->flags & FLAG(_prop_flag_greeted))) {
            if (facing <= _prop_facing_central) {
                if (TLS_GAME_TIME_GLOBALS->time - actor->spawn_time > game_seconds_to_ticks_round(4.0f))
                    actor_dialogue_event(actor_index, _dialogue_greet, object_index, NULL);
                prop->flags |= FLAG(_prop_flag_greeted);
                actor->player_looking_ticks = 0;
            }
        } else {
            const long &player_index = actor_perception_refresh_unit_player_index(object_index);
            if (player_index != -1) {
                if (facing <= _prop_facing_direct) {
                    actor_perception_refresh_player_index(player_index, &actor->player_looking_index);
                    actor->player_looking_at_me = true;
                } else {
                    actor->player_looking_at_me = false;
                    actor->player_looking_index = -1;
                    actor->player_looking_ticks = 0;
                }
            }
        }
        if (!actor->greeting_stare) {
            if (actor->root_vehicle_index == -1 && actor->combat_status <= _actor_combat_status_active && actor->glance_priority <= _glance_priority_aim) {
                actor_perception_refresh_register_impulse(actor, reference);
                actor->greeting_stare = true;
            } else {
                actor->greeting_stare = true;
            }
        }
    }
    if (actor->clump_index != -1) {
        prop_view *view = prop_view_get(reference);
        if (view && view->prop_class >= _prop_class_uninspected_orphan && reference->distance < k_actor_perception_player_relevance_distance) {
            clump_datum *clump = datum_get_typed<clump_datum>(clump_data, actor->clump_index);
            clump->last_relevance_time = TLS_GAME_TIME_GLOBALS->time;
        }
    }
}

// @rdata 0x82022e1c pooled
static const float k_actor_prop_state_half = 0.5f;
// @rdata 0x82021784
static const float k_actor_prop_state_unknown_distance = FLT_MAX;
static __forceinline long actor_prop_state_game_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)TLS_GAME_TIME_GLOBALS->tick_rate + k_actor_prop_state_half);
}
// match: 0xC2378: named tick rate preserves the timeout register allocation.
static __forceinline long actor_prop_state_unreachable_timeout_ticks(float seconds)
{
    const long &ticks_per_second = TLS_GAME_TIME_GLOBALS->tick_rate;
    return (long)(seconds * (float)ticks_per_second + k_actor_prop_state_half);
}
static __forceinline bool actor_perception_prop_should_refresh_state(const prop_ref_datum *prop_ref)
{
    return (prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned)
        || (prop_ref->status >= _prop_status_acknowledged && prop_ref->perception > _actor_perception_none);
}
static __forceinline bool actor_perception_prop_allow_state_update(prop_datum *prop)
{
    bool allow = false;
    if (global_prop_types[prop->type].update_policy == _prop_update_on_observation
        && game_time_get() > ((prop_datum *)prop)->state.last_update_time)
        allow = true;
    return allow;
}
static __forceinline void actor_perception_unit_get_aiming_vector(long unit_index, real_vector3d *aiming_vector)
{
    *aiming_vector = ((unit_datum *)object_get(unit_index))->unit.aiming_vector;
}
// @address 0xc2378 ?actor_prop_state_refresh@@YAXJJPAUactor_position_data@@0_N@Z
void actor_prop_state_refresh(long actor_index, long prop_ref_index, actor_position_data *sense_position, actor_position_data *target_data, bool forced_position_update)
{
    prop_ref_datum *prop_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, prop_ref_index);
    object_datum *object = datum_get_typed<object_header_datum>(object_header_data, prop_ref->object_index)->datum;
    prop_datum *prop = datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index);
    unit_datum *unit = 0;
    prop_state *state = 0;
    prop_view *view = 0;
    long time = game_time_get();
    bool refresh = false;
    if (TEST_BIT(_object_mask_unit, object->object_identifier.get_type()))
        unit = (unit_datum *)object;
    if (actor_perception_prop_should_refresh_state(prop_ref) || forced_position_update)
        refresh = true;
    if (prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned) {
        prop_ref->type = (signed char)prop->type;
    } else if (prop_ref->type != prop->type && unit && prop->type == _prop_type_enemy_body) {
        if (game_ticks_to_seconds((float)(time - unit->unit.time_of_death)) > 5.0f)
            prop_ref->type = (signed char)prop->type;
    }
    if (prop_ref->tracking_index != NONE) {
        tracking_datum *datum = datum_get_typed<tracking_datum>(TLS_PROP_DATA, prop_ref->tracking_index);
        state = &datum->state;
        view = &datum->view;
    } else if (actor_perception_prop_allow_state_update(prop)) {
        state = &((prop_datum *)prop)->state;
    }
    if (state && refresh) {
        if (view && prop->swarm && prop->actor_index != NONE) {
            actor_datum *owner = datum_get_typed<actor_datum>(actor_data, prop->actor_index);
            long creature_index = swarm_perception_creature_from_swarm(owner->swarm_index, sense_position, prop_ref->object_index);
            if (creature_index != prop_ref->object_index)
                prop_ref->object_index = creature_index;
        }
        prop_state_refresh(state, prop_ref->object_index, (short)(signed char)prop_ref->stimulus, target_data);
        if ((*datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index)).enemy && state->vehicle_index != NONE)
            stimulus_register(actor_index, _stimulus_enemy_vehicle, 1, _desire_important);
    }
    prop_state *known_state = actor_perception_prop_state_get(prop_ref);
    if (view) {
        real_vector3d *direction = &view->actor_to_prop;
        vector_from_points3d(&sense_position->body_position, &known_state->body_position, direction);
        prop_ref->distance = normalize3d(direction);
        if (prop_ref->distance == 0.0f)
            *direction = *global_forward3d;
        if (view->last_unreachable_time != NONE && view->last_unreachable_time + actor_prop_state_unreachable_timeout_ticks(5.0f) < time)
            actor_perception_unreachable(actor_index, prop_ref_index, false, false);
        if (prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned)
            actor_prop_update_new_position(actor_index, prop_ref_index, true);
        if (view->unassailable_reset_time != NONE && view->unassailable_reset_time < time)
            actor_perception_unassailable(actor_index, prop_ref_index, false, false);
    } else {
        if (known_state->last_update_time == NONE)
            prop_ref->distance = k_actor_prop_state_unknown_distance;
        else {
            real_vector3d vector;
            vector_from_points3d(&sense_position->body_position, &known_state->body_position, &vector);
            prop_ref->distance = magnitude3d(&vector);
        }
    }
    if (view && refresh) {
        real_vector3d velocity;
        object_get_velocities(prop_ref->object_index, &velocity, 0);
        if (-dot_product3d(&velocity, &view->actor_to_prop) < k_actor_prop_state_half) {
            view->flags &= ~FLAG(_actor_view_advancing_bit);
            view->advancing_ticks = 0;
        } else {
            view->advancing_ticks++;
            if (view->advancing_ticks >= actor_prop_state_game_seconds_to_ticks_round(0.2f)) {
                view->advancing_ticks = (short)game_seconds_integer_to_ticks(1);
                view->flags |= FLAG(_actor_view_advancing_bit);
            }
        }
        real_vector3d aiming_vector;
        if (unit)
            actor_perception_unit_get_aiming_vector(prop_ref->object_index, &aiming_vector);
        else
            aiming_vector = object->forward;
        view->quantized_facing = (signed char)actor_prop_facing_category(&view->actor_to_prop, &aiming_vector, prop_ref->distance);
    }
    if (refresh) {
        if (known_state->dangerous_vehicle_driver) {
            long parent_prop_ref_index = prop_ref_get_by_object_index(actor_index, known_state->vehicle_index, false, _clump_importance_ignore);
            if (parent_prop_ref_index != NONE) {
                prop_ref_datum *parent_prop_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, parent_prop_ref_index);
                real_point3d origin;
                object_get_origin(parent_prop_ref->object_index, &origin);
                parent_prop_ref->distance = distance3d(&sense_position->body_position, &origin);
                actor_perception_assess_vehicle_danger(actor_index, parent_prop_ref_index);
            }
        } else if (prop_ref->type == _prop_type_danger_zone) {
            actor_perception_assess_danger_zone_danger(actor_index, prop_ref_index);
        } else if (prop_ref->type == _prop_type_vehicle) {
            actor_perception_assess_vehicle_danger(actor_index, prop_ref_index);
        } else if (unit) {
            actor_perception_assess_suicide_danger(actor_index, prop_ref_index);
        }
        if (prop->player)
            actor_player_prop_state_refresh(actor_index, prop_ref_index);
        if (unit && unit->object.parent_object_index == NONE && prop_ref->flags.test(_prop_ref_unboardable_bit))
            prop_ref->flags.set(_prop_ref_unboardable_bit, false);
    }
    actor_compute_prop_salience(actor_index, prop_ref_index, _prop_stimulus_none);
    prop_ref->state_refresh_timer = 0;
}

static __forceinline unsigned char actor_danger_zone_object_get_type(long object_index)
{
    return (*datum_get_typed<object_header_datum>(object_header_data, object_index)).type;
}
// @address 0x57d0d0 ?actor_perception_refresh_danger_zone@@YAXJ@Z
void actor_perception_refresh_danger_zone(long actor_index)
{
    actor_datum *actor = (actor_datum *)(actor_data->data + DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index) * sizeof(actor_datum));
    if (actor->danger_zone.danger_type > _actor_danger_zone_none) {
        object_datum *object = (object_datum *)object_try_and_get_and_verify_type(actor->danger_zone.object_index, NONE);
        if (!object) {
            actor->danger_zone.danger_type = _actor_danger_zone_none;
        } else {
            object_get_origin(actor->danger_zone.object_index, &actor->danger_zone.position);
            object_get_velocities(actor->danger_zone.object_index, &actor->danger_zone.velocity, 0);
            actor_position_data sense_position;
            if (actor_perception_find_sense_position(actor_index, &actor->danger_zone.position, &sense_position)) {
                actor->danger_zone.current_distance_from_actor = distance3d(&sense_position.body_position, &actor->danger_zone.position);
                actor->danger_zone.current_distance_from_center = distance_squared3d(&sense_position.body_position, &actor->danger_zone.bounding_sphere_center);
            }
            point_from_line3d(&actor->danger_zone.position, &actor->danger_zone.velocity, 1.5f, &actor->danger_zone.predict_danger_position);
            midpoint3d(&actor->danger_zone.position, &actor->danger_zone.predict_danger_position, &actor->danger_zone.bounding_sphere_center);
            actor->danger_zone.bounding_sphere_radius = distance3d(&actor->danger_zone.bounding_sphere_center, &actor->danger_zone.position) + actor->danger_zone.danger_radius;
            prop_ref_datum *prop_ref = (prop_ref_datum *)datum_try_and_get(prop_ref_data, actor->danger_zone.pref_index);
            bool acknowledged = prop_ref ? (prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned) : false;
            bool alerted = false;
            bool attached = false;
            switch (actor->danger_zone.danger_type) {
            case _actor_danger_zone_tracking_projectile: {
                projectile_datum *projectile = (projectile_datum *)object;
                attached = projectile->projectile.flags.test(_projectile_attached_bit);
                break;
            }
            case _actor_danger_zone_exploding: {
                short ticks = NONE;
                if (actor->unit_index != NONE && object->parent_object_index == actor->unit_index)
                    attached = true;
                switch (actor_danger_zone_object_get_type(actor->danger_zone.object_index)) {
                case _object_type_vehicle:
                    if (!destroyed_vehicle_is_dangerous(actor->danger_zone.object_index, &ticks))
                        actor->danger_zone.danger_type = _actor_danger_zone_none;
                    break;
                case _object_type_equipment:
                    break;
                case _object_type_projectile: {
                    projectile_datum *projectile = (projectile_datum *)object;
                    if (projectile->projectile.detonation_timer > 0.0f && projectile->projectile.detonation_timer_delta > 0.0f)
                        ticks = (short)(long)((1.0f - projectile->projectile.detonation_timer) / projectile->projectile.detonation_timer_delta + 0.5f);
                    break;
                }
                default:
                    // match: 0x57d0d0: unreachable hint omits dead branch check
                    __assume(0);
                }
                actor->danger_zone.time_until_explosion = ticks;
                break;
            }
            case _actor_danger_zone_vehicle: {
                unit_datum *vehicle = (unit_datum *)object;
                vehicle_definition *definition =
            (vehicle_definition *)((void *)global_tag_instances[datum_index_to_absolute_index(vehicle->object.definition_index)].definition);
                real_vector3d velocity;
                object_get_velocities(actor->danger_zone.object_index, &velocity, 0);
                if (actor_perception_vehicle_magnitude_squared(&velocity) < 0.2f * 0.2f || actor->danger_zone.current_distance_from_actor > definition->bounding_radius + 10.0f) {
                    actor->danger_zone.danger_type = _actor_danger_zone_none;
                } else if (!acknowledged) {
                    long driver_prop_ref_index = NONE;
                    if (vehicle->unit.motion_control_unit_index != NONE) {
                        driver_prop_ref_index = prop_ref_get_acknowledged_by_object_index(actor_index, vehicle->unit.motion_control_unit_index);
                        if (driver_prop_ref_index != NONE) {
                            prop_ref_datum *driver_prop_ref = datum_get_typed<prop_ref_datum>(prop_ref_data, driver_prop_ref_index);
                            acknowledged = driver_prop_ref->status >= _prop_status_acknowledged && driver_prop_ref->status <= _prop_status_becoming_orphaned;
                            alerted = acknowledged;
                        }
                    }
                }
                break;
            }
            case _actor_danger_zone_suicide:
                if (motor_animation_get_state(actor->danger_zone.object_index) == _string_id_global__landing_dead ||
                    unit_animation_get_action_name(actor->danger_zone.object_index) == _string_id_global__melee)
                {
                    float duration;
                    float time = motor_animation_get_animation_time(actor->danger_zone.object_index, &duration);
                    actor->danger_zone.time_until_explosion = (short)game_seconds_to_ticks_round(duration - time);
                } else {
                    actor->danger_zone.danger_type = _actor_danger_zone_none;
                }
                break;
            default:
                // match: 0x57d0d0: unreachable hint omits dead branch check
                __assume(0);
            }
            if (!acknowledged && alerted && actor->glance_priority <= _glance_priority_look) {
                actor->glance_timer = (short)game_seconds_to_ticks_round(2.0f);
                actor->glance_direction.to_danger();
                actor->glance_priority = _glance_priority_look;
            }
            if (!acknowledged && actor->danger_zone.pref_index != NONE && (actor->danger_zone.hostility != _actor_danger_hostility_enemy || attached)) {
                prop_perceive(actor_index, actor->danger_zone.object_index, _perception_modality_none, _prop_stimulus_none, 0, actor->danger_zone.pref_index, NONE, NONE);
                acknowledged = true;
            }
            actor->danger_zone.attached_to_us = attached;
            if (attached) {
                actor->danger_zone.allow_dive_evasion = false;
                actor->danger_zone.allow_brace_evasion = false;
            }
        }
    }
}


static __forceinline bool actor_perception_prop_acknowledged_once(const prop_ref_datum *prop_ref)
{
    const prop_type *type = &global_prop_types[prop_ref->type];
    prop_datum *prop = datum_get_typed<prop_datum>(prop_data, prop_ref->prop_index);
    bool acknowledged_once = false;
    if (prop->status == _prop_status_acknowledged && type->update_policy == _prop_update_always)
        acknowledged_once = true;
    return acknowledged_once;
}
// search ticks drained per update while a prop is being searched for: 2 when the view's bit-4 flag is set;
// a prop that is not the actor's current target drains one more (the decay is even, so the extra tick is or-ed in)
static __forceinline long actor_perception_search_decay(const prop_view *view)
{
    return TEST_BIT(view->flags, _actor_view_abandoned_search_bit) ? 2 : 0;
}

// @address 0xbe560 ?actor_perception_update@@YAXJ@Z
void actor_perception_update(long actor_index)
{
    actor_datum *actor = datum_get_typed<actor_datum>(actor_data, actor_index);
    short highest_state_refresh_ticks = 1;
    short highest_status_refresh_ticks = 1;
    bool status_refreshed = false;
    bool state_refreshed = false;
    if (actor->perception_timeslice)
        actor_acknowledged_props_update(actor_index);
    actor_perception_refresh_danger_zone(actor_index);

    actor_prop_ref_iterator iterator;
    actor_prop_ref_iterator_new(&iterator, actor_index);
    prop_ref_datum *prop_ref;
    while ((prop_ref = (prop_ref_datum *)actor_prop_ref_iterator_next(&iterator)) != 0) {
        bool refresh_state = false;
        bool refresh_status = false;
        actor_position_data target_position;
        actor_position_data sense_position;

        if (prop_ref->stimulus_decay_ticks != 0) {
            if (--prop_ref->stimulus_decay_ticks == 0) {
                prop_ref->stimulus = _prop_stimulus_none;
                prop_ref->flags.set(_prop_ref_salience_dirty_bit, true);
            }
        }
        prop_view *view = prop_view_get(prop_ref);
        if (view) {
            if (view->ticks_until_orphan > 0)
                view->ticks_until_orphan--;
            if (prop_ref->line_of_sight >= _ai_line_of_sight_occluded) {
                if (view->visible_ticks < SHRT_MAX)
                    view->visible_ticks++;
            } else {
                view->visible_ticks = 0;
            }
        }

        if (prop_should_refresh_status(prop_ref)) {
            if (!status_refreshed && actor->allowed_to_refresh_status
                && prop_ref->status_refresh_timer >= actor->highest_prop_status_timer) {
                refresh_state = true;
                prop_ref->status_refresh_timer = 0;
                refresh_status = true;
                status_refreshed = true;
            } else {
                prop_ref->status_refresh_timer += global_prop_types[prop_ref->type].refresh_weight;
                if (iterator.index == actor->target_prop_index)
                    prop_ref->status_refresh_timer += 25;
            }
            if (prop_ref->status_refresh_timer > highest_status_refresh_ticks)
                highest_status_refresh_ticks = prop_ref->status_refresh_timer;
        }
        if (actor_perception_prop_should_refresh_state(prop_ref)) {
            if (!state_refreshed && prop_ref->state_refresh_timer >= actor->highest_prop_state_timer) {
                refresh_state = true;
                prop_ref->state_refresh_timer = 0;
                state_refreshed = true;
            } else {
                prop_ref->state_refresh_timer += global_prop_types[prop_ref->type].refresh_weight;
                if (iterator.index == actor->target_prop_index)
                    prop_ref->state_refresh_timer += 25;
            }
        } else {
            prop_ref->state_refresh_timer = 0;
        }
        if (iterator.index == actor->target_prop_index)
            refresh_state = true;

        if (refresh_state) {
            actor_perception_find_target_data(prop_ref->object_index, &target_position);
            if (actor_perception_find_sense_position(actor_index, &target_position.body_position, &sense_position)) {
                if (refresh_status)
                    prop_status_refresh(actor_index, iterator.index, &sense_position, &target_position);
            } else {
                refresh_state = false;
            }
        }

        switch (prop_ref->status) {
        case _prop_status_unacknowledged:
            if (actor_perception_prop_acknowledged_once(prop_ref)) {
                prop_acknowledge(actor_index, iterator.index, true);
                prop_ref->awareness = 1.0f;
            } else if (prop_ref->perception > _actor_perception_none) {
                prop_ref->awareness += get_awareness_delta(actor_index, iterator.index, prop_ref->perception);
                if (prop_ref->awareness >= 1.0f) {
                    if (prop_acknowledge(actor_index, iterator.index, prop_ref->line_of_sight > _ai_line_of_sight_clear))
                        prop_ref->awareness = 1.0f;
                    else
                        prop_ref->awareness = 0.0f;
                }
            } else {
                prop_ref->awareness = 0.0f;
            }
            break;
        case _prop_status_becoming_acknowledged:
            if (prop_ref->line_of_sight == _ai_line_of_sight_clear) {
                prop_orphan(actor_index, iterator.index, false);
                prop_ref->awareness = 0.0f;
            } else {
                prop_ref->awareness += get_awareness_delta(actor_index, iterator.index, prop_ref->perception);
                if (prop_ref->awareness >= 1.0f)
                    prop_acknowledge(actor_index, iterator.index, true);
            }
            break;
        case _prop_status_becoming_orphaned:
            if (allow_orphanhood(prop_ref)) {
                if (prop_ref->line_of_sight > _ai_line_of_sight_clear) {
                    prop_acknowledge(actor_index, iterator.index, true);
                } else {
                    prop_view *orphan_view = prop_view_get(prop_ref);
                    real_point3d origin;
                    object_get_origin(prop_ref->object_index, &origin);
                    if (!orphan_view || !orphan_view->ticks_until_orphan
                        || distance_squared2d(&origin.xy, &prop_state_get(prop_ref)->body_position.xy) > 1.0f)
                        prop_orphan(actor_index, iterator.index, false);
                }
            } else {
                actor_flush_prop(actor_index, iterator.index);
                prop_unacknowledge(actor_index, iterator.index);
            }
            break;
        case _prop_status_acknowledged:
            if (prop_ref->line_of_sight == _ai_line_of_sight_clear && prop_should_refresh_status(prop_ref)) {
                if (allow_orphanhood(prop_ref)) {
                    prop_view *orphan_view = prop_view_get(prop_ref);
                    prop_ref->status = _prop_status_becoming_orphaned;
                    if (orphan_view)
                        orphan_view->ticks_until_orphan = (short)game_seconds_to_ticks_round(0.33f);
                } else {
                    prop_unacknowledge(actor_index, iterator.index);
                }
            }
            break;
        case _prop_status_orphan:
            if (allow_orphanhood(prop_ref)) {
                prop_view *search_view = prop_view_get(iterator.index);
                if (search_view && !TEST_BIT(search_view->flags, _actor_view_orphan_inspected_bit)) {
                    float search_time = 1.5f;
                    character_weapon_properties *weapon = actor_weapon_properties_get(actor_index);
                    if (weapon && weapon->weapon_bombardment_range > 0.0f)
                        search_time = 10.0f;
                    if (search_view->orphan_visibility >= _actor_perception_full || search_view->orphan_inspection_ticks > 0) {
                        search_view->orphan_inspection_ticks++;
                        if (game_ticks_to_seconds((float)search_view->orphan_inspection_ticks) >= search_time)
                            search_view->flags |= FLAG(_actor_view_orphan_inspected_bit);
                    }
                }
                if (prop_ref->line_of_sight > _ai_line_of_sight_clear) {
                    prop_ref->awareness = 0.0f;
                    prop_ref->status = _prop_status_becoming_acknowledged;
                } else if (search_view) {
                    short decay;
                    if (iterator.index == actor->target_prop_index)
                        decay = actor_perception_search_decay(search_view);
                    else
                        decay = actor_perception_search_decay(search_view) | 1;
                    search_view->orphan_lifespan_ticks -= decay;
                    if (search_view->orphan_lifespan_ticks < 0) {
                        actor_flush_prop(actor_index, iterator.index);
                        prop_unacknowledge(actor_index, iterator.index);
                    }
                }
            } else {
                actor_flush_prop(actor_index, iterator.index);
                prop_unacknowledge(actor_index, iterator.index);
            }
            break;
        }

        if (refresh_state)
            actor_prop_state_refresh(actor_index, iterator.index, &sense_position, &target_position, false);
        if (prop_ref->status >= _prop_status_acknowledged)
            actor_stimulus_allegiance_update(actor_index, iterator.index);
        if (prop_ref->state_refresh_timer > highest_state_refresh_ticks)
            highest_state_refresh_ticks = prop_ref->state_refresh_timer;
    }

    if (inl_target_get_prop_class(actor) >= _prop_class_certain_orphan)
        actor->target_flags |= FLAG(_ai_target_any_target_ever_bit);
    actor->highest_prop_status_timer = highest_status_refresh_ticks;
    actor->highest_prop_state_timer = highest_state_refresh_ticks;
}
