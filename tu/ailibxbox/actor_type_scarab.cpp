// ailibxbox/actor_type_scarab.obj: from the records 0x5740a8 0x574110 0x574180 0x5742e0 0x574338 0x5743b0 0x5743c8 0x574a00 0x574ad0 0x574b18 0x574b50 0x574b80 0x574bc0 0x574c60 0x574d68 0x574e68 0x574e90 0x574f90 0x575030 0x5750e0
#include "tag_files/tag_groups.h"
#include "memory/data.h"
#include "objects/object_header_access.h"
#include "math/random_math_range.h"
#include "game/game_time_inline.h"
#include "ai/firing_position_ref_inline.h"
#include "ai/ai_math_constants.h"
#include "ai/pathfinding_collision.h"
#include "scenario/scenario.h"
#include "memory/tls_data_arrays.h"
#include "memory/tls_globals.h"
#include "memory/data_types.h"
#include "objects/object_reference_types.h"
#include "ai/firing_position_ref.h"
#include "cache/cache_files.h"
#include "objects/object_datum.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "game/game_time_types.h"
#include "ai/sector_ref.h"
#include "ai/ai_point3d.h"
#include "ai/prop_ref_datum.h"
#include "ai/behavior.h"
#include "tag_files/tag_types.h"
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include "cseries/crt_xdk.h"
#include "ai/actor_moving.h"
#include "ai/actor_type_scarab.h"
#include "ai/ai.h"
#include "ai/props.h"
#include "ai/prop_view_inline.h"
#include "ai/character_definitions.h"
#include "ai/pathfinding_utilities.h"
#include "ai/path_types.h"
#include "ai/path_obstacle_types.h"
#include "ai/sector.h"
#include "ai/prop_state.h"
#include "ai/actor_datum.h"
#include "math/real_math_constants.h"
#include "ai/prop_datum.h"
#include "ai/character_behavior_properties.h"
#include "ai/character_scarab_properties.h"
#include "ai/actor_firing_position.h"
#include "ai/pathfinding_pill_result.h"
#include "ai/path_state.h"
#include "ai/ai_reference_frame.h"
#include "ai/sector_geometry.h"
#include "ai/actor_firing_position_selection.h"
// @flags /TP /O2 /Oc
#include "ai/behavior_info.h"
#include "ai/behavior_stimulus_types.h"
// @address 0x58de70 ?behavior_scarab_cure_isolation_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
// @address 0x58e0a8 ?behavior_scarab_fight_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
// @address 0x58e178 ?behavior_scarab_fight_activate@@YA_NJPAVc_behavior_state@@@Z
// @address 0x58e898 ?behavior_scarab_combat_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
// @address 0x58e8e0 ?behavior_scarab_combat_next@@YAFJPAVc_behavior_state@@0@Z
// @address 0x58e918 ?behavior_scarab_combat_activate@@YA_NJPAVc_behavior_state@@@Z
// @address 0x58e948 ?behavior_scarab_combat_deactivate@@YAXJPAVc_behavior_state@@@Z
// @address 0x58e988 ?behavior_scarab_search_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
// @address 0x58ea28 ?behavior_scarab_search_next@@YAFJPAVc_behavior_state@@0@Z
// @address 0x58ec30 ?behavior_scarab_search_deactivate@@YAXJPAVc_behavior_state@@@Z
// @address 0x58ec58 ?behavior_scarab_search_pause_activate@@YA_NJPAVc_behavior_state@@@Z


// The scarab behaviors' data after the layer header.
class c_scarab_fight_data : public c_behavior_state {
public:
    unsigned char retreating;
    unsigned char finished;
};
class c_search_state_data : public c_behavior_state {
public:
    short search_desired_time;
    long start_time;
    long cached_target_prop;
};
class c_scarab_search_pause_data : public c_behavior_state {
public:
    long end_time;
    bool crouch;
};
struct s_behavior_input;
struct s_behavior_arguments;








// 16-byte aligned holder for a firing position value.
struct __declspec(align(16)) aligned_firing_position
{
    firing_position value;
    aligned_firing_position() {}
};

static __forceinline void actor_type_scarab_flag_clear(short *flags, int mask)
{
    *flags = *flags & ~mask;
}


short behavior_scarab_cure_isolation_get_desire(long actor_index, const s_behavior_input *, const s_behavior_arguments *)
{
    short result = _desire_none;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->pathfinding_currently_invalid != 0) {
        if (actor->last_valid_sector.valid())
            result = _desire_important;
    }
    return result;
}

short behavior_scarab_cure_isolation_next(long actor_index, c_behavior_state *, c_behavior_state *)
{
    short result = -2;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor_find_pathfinding_location(actor_index);
    if (actor->sector_ref.valid())
        result = -1;
    return result;
}

// @address 0x58df48 ?behavior_scarab_cure_isolation_perform@@YA_NJPAVc_behavior_state@@@Z
bool behavior_scarab_cure_isolation_perform(long actor_index, c_behavior_state *)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->unit_index != -1) {
        object_datum *object = object_get(actor->unit_index);
        real_vector3d direction;
        ai_vector_from_points3d(&object->bounding_sphere_center, &actor->last_valid_pathfinding_point, &direction);
#if defined(_XBOX) && !defined(__clang__)
        float zero = AI_REAL_CONSTANTS[-553];
#else
        float zero = 0.0f;
#endif
        direction.k = zero;
        float distance = normalize3d(&direction);
        if (distance > zero) {
#if defined(_XBOX) && !defined(__clang__)
            float extra_distance = AI_REAL_CONSTANTS[1350];
#else
            float extra_distance = 2.0f;
#endif
            character_vehicle_properties *properties = (character_vehicle_properties *)character_vehicle_properties_get(actor_index, object->definition_index);
            if (properties)
                extra_distance = properties->ai_pathfinding_radius * AI_REAL_CONSTANTS[0];
            scale_vector3d(&direction, distance + extra_distance, &direction);
            actor->override_movement_direction = true;
            actor->override_movement_direction_vector = direction;
        }
    }
    long target_prop_index = actor->target_prop_index;
    if (target_prop_index != -1) {
        prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, target_prop_index);
        if (prop_ref->status >= _prop_status_acknowledged && prop_ref->status <= _prop_status_becoming_orphaned) {
            actor->aim_type = _aim_type_facing_fixed;
            actor->aim_direction.to_target();
        }
    }
    return true;
}

short behavior_scarab_fight_get_desire(long actor_index, const s_behavior_input *, const s_behavior_arguments *)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    prop_ref_datum *first = datum_get<prop_ref_datum>(prop_ref_data, actor->target_prop_index);
    long high = ((unsigned long)(unsigned char)first->visibility_and_line_of_sight << 24) & 0xf0000000;
    if (high < 0x10000000)
        return _desire_none;
    return _desire_important;
}

namespace {
static __forceinline short scarab_fight_desire(long actor_index)
{
    short result = 0;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, actor->target_prop_index);
    long level = ((unsigned long)(unsigned char)prop_ref->visibility_and_line_of_sight << 24) & 0xf0000000;
    if (level >= 0x10000000)
        result = 3;
    return result;
}
}
// @address 0x58e100 ?behavior_scarab_fight_next@@YAFJPAVc_behavior_state@@0@Z
short behavior_scarab_fight_next(long actor_index, c_behavior_state *data, c_behavior_state *)
{
    c_scarab_fight_data *fight = (c_scarab_fight_data *)data;
    short result = -2;
    short desire = scarab_fight_desire(actor_index);
    if (desire == 0 || (signed char)fight->finished != 0)
        result = -1;
    return result;
}

bool behavior_scarab_fight_activate(long actor_index, c_behavior_state *behavior_state)
{
    c_scarab_fight_data *fight = (c_scarab_fight_data *)behavior_state;
    fight->finished = 0;
    fight->retreating = 0;
    return true;
}

short behavior_scarab_combat_get_desire(long actor_index, const s_behavior_input *, const s_behavior_arguments *)
{
    short result = _desire_none;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->target_prop_index != -1) {
        bool locked = (actor->stimulus_flags & FLAG(_stimulus_enemy_vehicle)) != 0;
        if (locked)
            result = _desire_important;
    }
    return result;
}

short behavior_scarab_combat_next(long actor_index, c_behavior_state *, c_behavior_state *)
{
    short next = -2;
    if (datum_get<actor_datum>(actor_data, actor_index)->target_prop_index == -1)
        next = -1;
    return next;
}

bool behavior_scarab_combat_activate(long actor_index, c_behavior_state *)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor->target_flags |= FLAG(_ai_target_loose_target_selection_bit);
    return true;
}

void behavior_scarab_combat_deactivate(long actor_index, c_behavior_state *)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor_type_scarab_flag_clear(&actor->target_flags, FLAG(_ai_target_disallow_target_change_bit));
    actor_type_scarab_flag_clear(&actor->target_flags, FLAG(_ai_target_loose_target_selection_bit));
}

short behavior_scarab_search_get_desire(long actor_index, const s_behavior_input *, const s_behavior_arguments *)
{
    short result = _desire_none;
    long first_index = datum_get<actor_datum>(actor_data, actor_index)->target_prop_index;
    if (first_index != -1) {
        prop_ref_datum *first = datum_get<prop_ref_datum>(prop_ref_data, first_index);
        long second_index = first->tracking_index;
        if (second_index != -1) {
            tracking_datum *second = datum_get<tracking_datum>(TLS_PROP_DATA, second_index);
            if (second != 0) {
                short *flags = &second->view.flags;
                if (flags != 0) {
                    if (first->status >= _prop_status_orphan) {
                        if ((*flags & 16) == 0) {
                            result = _desire_important;
                        }
                    }
                }
            }
        }
    }
    return result;
}



namespace {

static __forceinline bool actor_type_scarab_path_finished(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    return actor->path_status == _path_status_finished;
}
static __forceinline void actor_type_scarab_path_result_reset(long actor_index, bool reset_time)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor->path.valid = 0;
    actor->path.ignorable_object_index = -1;
    actor->path.ignorable_object_flags.clear();
    if (reset_time) {
        actor->path_error_stage = _path_error_stage_none;
        actor->path_error_num_thresholds = 0;
    }
}
static __forceinline void actor_type_scarab_actor_path_clear(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor_type_scarab_path_result_reset(actor_index, true);
    actor->path_status = _path_status_undefined;
    actor->destination_orders.clear();
}
}

// @address 0x58e7c8 ?scarab_target_lock_get_impulse@@YAFJPAVc_behavior_state@@@Z
short scarab_target_lock_get_impulse(long actor_index, c_behavior_state *)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, actor->target_prop_index);
    short result;
    if (datum_get<prop_datum>(prop_data, prop_ref->prop_index)->player != 0) {
        if (prop_ref->tracking_index != -1) {
            tracking_datum *prop = datum_get<tracking_datum>(TLS_PROP_DATA, prop_ref->tracking_index);
            if (prop != 0) {
                prop_view *view = &prop->view;
                result = -1;
                if (view != 0 && view->prop_class >= _prop_class_potentially_dangerous_enemy)
                    actor->target_flags |= FLAG(_ai_target_disallow_target_change_bit);
            } else {
                result = -1;
            }
        } else {
            result = -1;
        }
    } else {
        actor->target_flags &= ~FLAG(_ai_target_disallow_target_change_bit);
        result = -1;
    }
    return result;
}

// @address 0x58ea28 ?behavior_scarab_search_next@@YAFJPAVc_behavior_state@@0@Z
short behavior_scarab_search_next(long actor_index, c_behavior_state *data, c_behavior_state *)
{
    short result = -1;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    c_search_state_data *search = (c_search_state_data *)data;
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, actor->target_prop_index);
    if (prop_ref->status >= _prop_status_orphan) {
        prop_view *view = prop_view_get(prop_ref);
        if (view && !(view->flags & FLAG(_actor_view_abandoned_search_bit))) {
            if (search->start_time + search->search_desired_time < TLS_GAME_TIME_GLOBALS->time) {
                actor_prop_abandon_search(actor_index, actor->target_prop_index, 1);
                actor->target_flags &= ~FLAG(_ai_target_disallow_target_change_bit);
            } else {
                result = -2;
            }
        }
    }
    return result;
}

// @address 0x58eb30 ?behavior_scarab_search_activate@@YA_NJPAVc_behavior_state@@@Z
bool behavior_scarab_search_activate(long actor_index, c_behavior_state *data)
{
    bool result = true;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    c_search_state_data *search = (c_search_state_data *)data;
    character_search_properties *properties = character_definition_search_multi_properties_get(actor_index);
    float search_time = 40.0f;
    if (properties)
        search_time = _real_random_range(TLS_RANDOM_SEED, properties->search_time_lower_bound, properties->search_time_upper_bound);
    search->search_desired_time = (short)game_seconds_to_ticks_round(search_time);
    search->start_time = TLS_GAME_TIME_GLOBALS->time;
    search->cached_target_prop = -1;
    actor->searching = 1;
    return result;
}

void behavior_scarab_search_deactivate(long actor_index, c_behavior_state *)
{
    datum_get<actor_datum>(actor_data, actor_index)->searching = 0;
}

// @address 0x58ec58 ?behavior_scarab_search_pause_activate@@YA_NJPAVc_behavior_state@@@Z
bool behavior_scarab_search_pause_activate(long actor_index, c_behavior_state *data)
{
    c_scarab_search_pause_data *pause = (c_scarab_search_pause_data *)data;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    prop_state *prop = (prop_state *)prop_state_get_by_index(actor->target_prop_index);
    bool pause_flag = (actor->position.head_position.z - prop->body_position.z > 2.0f);
    game_time_globals_definition *time_globals = TLS_GAME_TIME_GLOBALS;
    pause->crouch = pause_flag;
    pause->end_time = (long)((float)time_globals->tick_rate * 15.0f + 0.5f) + time_globals->time;
    actor_datum *path_actor = datum_get<actor_datum>(actor_data, actor_index);
    path_actor->path.valid = 0;
    path_actor->path.ignorable_object_index = -1;
    path_actor->path.ignorable_object_flags.clear();
    path_actor->path_error_stage = _path_error_stage_none;
    path_actor->path_error_num_thresholds = 0;
    path_actor->path_status = _path_status_undefined;
    path_actor->destination_orders.clear();
    return true;
}

// @address 0x58ed58 ?behavior_scarab_pause_next@@YAFJPAVc_behavior_state@@0@Z
short behavior_scarab_pause_next(long actor_index, c_behavior_state *data, c_behavior_state *)
{
    c_scarab_search_pause_data *pause = (c_scarab_search_pause_data *)data;
    short result = -2;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (TLS_GAME_TIME_GLOBALS->time > pause->end_time)
        result = -1;
    if (result == -1 && actor->target_prop_index != -1) {
        actor_prop_abandon_search(actor_index, actor->target_prop_index, 0);
        actor->target_flags &= ~FLAG(_ai_target_disallow_target_change_bit);
    }
    return result;
}

// @address 0x58edf8 ?behavior_scarab_search_pause_control@@YAXJPAVc_behavior_state@@@Z
void behavior_scarab_search_pause_control(long actor_index, c_behavior_state *data)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    c_scarab_search_pause_data *pause = (c_scarab_search_pause_data *)data;
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(tls_prop_ref_data(), actor->target_prop_index);
    prop_view *view = prop_view_get(prop_ref);
    float facing = dot_product2d(&view->actor_to_prop.xy, &actor->facing_vector.xy);
    if (!(facing <= 0.8660254f))
        actor->stationary_crouch = pause->crouch;
    else {
        actor->aim_type = _aim_type_facing_fixed;
        actor->aim_direction.to_target();
    }
}



// @rdata 0x82022578
static const float k_scarab_pursuit_zero = 0.0f;
// @rdata 0x8202a6fc
static const float k_scarab_pursuit_distance = 4.0f;
static __forceinline float actor_type_scarab_pursuit_zero()
{
    return k_scarab_pursuit_zero;
}
static __forceinline real_point3d *actor_type_scarab_pursuit_point_from_line(
    const real_point3d *origin, const real_vector3d *direction, float distance, real_point3d *point)
{
    point->x = origin->x + direction->i * distance;
    point->y = origin->y + direction->j * distance;
    point->z = origin->z + direction->k * distance;
    return point;
}
static __forceinline void actor_type_scarab_pursuit_set_point(c_ai_point3d *destination, const real_point3d *point, short frame_index, short bsp_index);
static __forceinline void actor_type_scarab_pursuit_set_point(
    // match: 0x58eea8: __restrict keeps the three point loads ahead of the stores
    c_ai_point3d *__restrict destination, const real_point3d *point, short frame_index, short bsp_index)
{
    destination->m_point = *point;
    destination->location[0] = frame_index;
    destination->location[1] = bsp_index;
}
static __forceinline void actor_type_scarab_pursuit_calculate(
    long actor_index, actor_datum *actor, prop_ref_datum *prop, prop_view *view, real_vector3d direction, bool &result)
{
        direction.k = actor_type_scarab_pursuit_zero();
        if (normalize3d(&direction) != actor_type_scarab_pursuit_zero())
        {
            actor_find_pathfinding_location(actor_index);
            path_collision_result collision;
            pathfinding_test_vector(&actor->pathfinding_point.m_point, actor->sector_ref, g_sector_none, &direction, prop->distance, 0, &collision);
            if (!collision.collision || collision.t > k_scarab_pursuit_distance)
            {
                real_point3d point;
                actor_type_scarab_pursuit_point_from_line(&collision.point, &direction, -k_scarab_pursuit_distance, &point);
                c_sector_ref sector = giant_sector_from_point(&point);
                if (sector.valid())
                {
                    s_cluster_reference cluster = scenario_cluster_reference_from_point(sector.m_bsp_index, &point);
                    view->location.type = _pursuit_location_position;
                    actor_type_scarab_pursuit_set_point(&view->location.position, &point, -1, sector.m_bsp_index);
                    view->location.sector_ref = sector;
                    view->location.static_cluster_ref = cluster;
                    result = true;
                }
            }
        }
}
// @address 0x58eea8 ?giant_find_pursuit_position@@YA_NJJ@Z
bool giant_find_pursuit_position(long actor_index, long prop_ref_index)
{
    bool result = false;
    prop_ref_datum *prop = datum_get<prop_ref_datum>(prop_ref_data, prop_ref_index);
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    prop_view *view = prop_view_get(prop);
    if (view && prop->distance > k_scarab_pursuit_distance)
        actor_type_scarab_pursuit_calculate(actor_index, actor, prop, view, view->actor_to_prop, result);
    return result;
}


static __forceinline character_scarab_properties *character_definition_scarab_properties_get(long character_definition_index)
{
    character_scarab_properties *result = 0;
    long definition_index = datum_get<actor_datum>(actor_data, character_definition_index)->character_index;
    while (definition_index != -1) {
        character_definition *definition = (character_definition *)tag_get(0, definition_index);
        if (definition->scarab.count > 0) {
            result = (character_scarab_properties *)definition->scarab.address;
            break;
        }
        definition_index = definition->parent_reference.index;
    }
    return result;
}

struct path_state;


// @address 0x58e190 ?behavior_scarab_fight_perform@@YA_NJPAVc_behavior_state@@@Z
bool behavior_scarab_fight_perform(long actor_index, c_behavior_state *data)
{
    c_scarab_fight_data *fight = (c_scarab_fight_data *)data;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, actor->target_prop_index);
    if (prop_ref->object_index == -1)
        return true;
    if (((1 << datum_get<object_header_datum>(object_header_data, prop_ref->object_index)->object_type) & _object_mask_unit) == 0)
        return true;
    prop_state *prop = prop_state_get(prop_ref);
    bool select_firing_position = false;
    float distance = 0.0f;
    bool move_to_target = false;
    bool close_to_target = false;
    float min_distance = 14.0f;
    float max_distance = 30.0f;
    character_scarab_properties *scarab = character_definition_scarab_properties_get(actor_index);
    if (scarab) {
        min_distance = scarab->fighting_min_radius;
        max_distance = scarab->fighting_max_radius;
    }
    distance = prop_ref->distance;
    if (distance < min_distance && prop_ref->line_of_sight >= _ai_line_of_sight_occluded) {
        if (fight->retreating != 0) {
            close_to_target = true;
        } else {
            actor_type_scarab_actor_path_clear(actor_index);
            if (distance > 0.01f) {
                actor_find_pathfinding_location(actor_index);
                if (actor->sector_ref.valid()) {
                    object_datum *object = object_get(actor->unit_index);
                    character_vehicle_properties *properties = (character_vehicle_properties *)character_vehicle_properties_get(
                        actor_index, object->definition_index);
                    float radius = 8.0f;
                    if (properties)
                        radius = properties->ai_pathfinding_radius;
                    real_vector3d direction;
                    vector_from_points3d(&prop->body_position, &actor->position.body_position, &direction);
                    direction.k = 0.0f;
                    if (normalize3d(&direction) == 0.0f)
                        direction = *global_forward3d;
                    real_point3d point;
                    ai_point_get_position(&actor->pathfinding_point, &point);
                    pathfinding_test_pill2d_result test_result;
                    if (!pathfinding_test_pill2d(false, 0, -1, 2, true, &point, actor->sector_ref, g_sector_none, &direction,
                            radius, min_distance, false, false, false, 0, &test_result))
                    {
                        scale_vector3d(&direction, min_distance, &direction);
                        actor->override_movement_direction = true;
                        actor->override_movement_direction_vector = direction;
                    } else {
                        close_to_target = true;
                        fight->retreating = 1;
                    }
                }
            }
        }
    } else if (distance < max_distance && prop_ref->line_of_sight >= _ai_line_of_sight_occluded) {
        fight->retreating = 0;
        actor_type_scarab_actor_path_clear(actor_index);
        select_firing_position = true;
    } else {
        fight->retreating = 0;
        move_to_target = true;
    }
    if (actor->pathfinding_timeslice != 0) {
        if (move_to_target) {
            prop_find_pathfinding_location(actor_index, actor->target_prop_index);
            if (prop->pathfinding_sector_ref.valid()) {
                c_destination_orders orders;
                memset(&orders.m_destination_action.m_alignment, 0, sizeof(orders.m_destination_action.m_alignment));
                memset(&orders.m_destination_action, 0, sizeof(orders.m_destination_action));
                memset(&orders, 0, sizeof(orders));
                orders.to_prop(actor->target_prop_index);
                orders.m_raw_path_destination_tolerance = 10.0f;
                actor_move(actor_index, &orders, 0);
            } else {
                close_to_target = true;
            }
        }
        if (close_to_target) {
            firing_position_evaluation_context context;
            memset(&context, 0, sizeof(context));
            context.evaluation_mode = _firing_point_evaluation_mode_fight;
            context.manual_combat_range_min = min_distance;
            context.manual_combat_range_max = max_distance;
            context.manual_firing_range_max = max_distance;
            c_path_state path;
            aligned_firing_position position;
            long previous_owner;
            bool found;
            firing_position_ref selected = actor_active_select_firing_position(
                actor_index, &context, &position.value, &previous_owner, (path_state *)path.m_path_state, &found);
            if (!fp_ref_equals(selected, FP_REF_NONE)) {
                actor_change_firing_position(actor_index, selected, &position.value, previous_owner, found ? (path_state *)path.m_path_state : 0, true);
            }
        }
        if (actor_type_scarab_path_finished(actor_index))
            select_firing_position = true;
    }
    actor->look_type = _look_type_default;
    actor->look_direction.to_target();
    actor->aim_type = _aim_type_facing_fixed;
    actor->aim_direction.to_target();
    if (distance >= min_distance) {
        actor->shoot_at_target = 1;
        if (prop_ref->line_of_sight < _ai_line_of_sight_occluded) {
            prop_view *view = prop_view_get(prop_ref);
            if (TLS_GAME_TIME_GLOBALS->time - view->last_visible_time < game_seconds_to_ticks_round(7.0f)) {
                real_point3d point;
                ai_point_get_position(&view->last_visible_position, &point);
                actor->aim_type = _aim_type_facing_fixed;
                actor->aim_direction.to_point(&point);
                actor->look_type = _look_type_default;
                actor->look_direction.to_point(&point);
                actor->disregard_visibility = 1;
                actor->fire_target_type = _actor_fire_target_manual_point;
                actor->fire_target_point = view->last_visible_position;
                return true;
            }
            if (select_firing_position)
                fight->finished = 1;
        }
    } else {
        if (select_firing_position && prop_ref->line_of_sight < _ai_line_of_sight_occluded)
            fight->finished = 1;
    }
    return true;
}

// @address 0x55abc8 ?behavior_scarab_root_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
short behavior_scarab_root_get_desire(long, const s_behavior_input *, const s_behavior_arguments *)
{
    return _desire_important;
}

// @address 0x55a390 ?behavior_scarab_root_next@@YAFJPAVc_behavior_state@@0@Z
short behavior_scarab_root_next(long, c_behavior_state *, c_behavior_state *)
{
    return -2;
}

// @address 0x55a910 ?behavior_scarab_cure_isolation_activate@@YA_NJPAVc_behavior_state@@@Z
bool behavior_scarab_cure_isolation_activate(long, c_behavior_state *)
{
    return true;
}

// @address 0x55abc8 ?behavior_scarab_search_pause_get_desire@@YAFJPBUs_behavior_input@@PBUs_behavior_arguments@@@Z
short behavior_scarab_search_pause_get_desire(long, const s_behavior_input *, const s_behavior_arguments *)
{
    return _desire_important;
}

// @address 0x55a910 ?behavior_scarab_search_pause_perform@@YA_NJPAVc_behavior_state@@@Z
bool behavior_scarab_search_pause_perform(long, c_behavior_state *)
{
    return true;
}

// @address 0x74cc28 ?behavior_scarab_root_children@@3PAUchild_entry@@A
child_entry behavior_scarab_root_children[5] = {
    { _obey_behavior, 0, true, _check_type_always, -1, 0.0f },
    { _scarab_cure_isolation_behavior, 0, true, _check_type_always, -1, 0.0f },
    { _scarab_combat_behavior, 0, true, _check_type_always, -1, 0.0f },
    { _patrol_behavior, 0, true, _check_type_always, -1, 0.0f },
    { _guard_behavior, 0, true, _check_type_always, -1, 0.0f },
};

// @address 0x7e66a0 ?scarab_root_behavior@@3VMutex_group@@A
Mutex_group scarab_root_behavior = Mutex_group(_scarab_root_behavior, k_behavior_always, behavior_scarab_root_get_desire,
    behavior_scarab_root_next, 0, 0, -1, behavior_decide_prioritized, 5, behavior_scarab_root_children);

// @address 0x7e6500 ?scarab_cure_isolation_behavior@@3VPrimitive_behavior@@A
Primitive_behavior scarab_cure_isolation_behavior = Primitive_behavior(_scarab_cure_isolation_behavior, k_behavior_always,
    behavior_scarab_cure_isolation_get_desire, behavior_scarab_cure_isolation_next,
    behavior_scarab_cure_isolation_activate, 0, -1, behavior_scarab_cure_isolation_perform, 0);

// @address 0x74cb08 ?behavior_scarab_combat_children@@3PAUchild_entry@@A
child_entry behavior_scarab_combat_children[4] = {
    { _scarab_target_lock_impulse, 0, true, _check_type_always, -1, 0.0f },
    { _scarab_fight_behavior, 0, true, _check_type_always, -1, 0.0f },
    { _scarab_search_behavior, 0, true, _check_type_always, -1, 0.0f },
    { _guard_behavior, 0, true, _check_type_always, -1, 0.0f },
};

// @address 0x7e65b0 ?scarab_combat_behavior@@3VMutex_group@@A
Mutex_group scarab_combat_behavior = Mutex_group(_scarab_combat_behavior, k_behavior_always, behavior_scarab_combat_get_desire,
    behavior_scarab_combat_next, behavior_scarab_combat_activate, behavior_scarab_combat_deactivate, -1,
    behavior_decide_prioritized, 4, behavior_scarab_combat_children);

// @address 0x7e6550 ?scarab_fight_behavior@@3VPrimitive_behavior@@A
Primitive_behavior scarab_fight_behavior = Primitive_behavior(_scarab_fight_behavior, BEHAVIOR_WHEN(BEHAVIOR_STATUS_FROM(_actor_combat_status_uninspected), k_behavior_on_foot), behavior_scarab_fight_get_desire,
    behavior_scarab_fight_next, behavior_scarab_fight_activate, 0, -1, behavior_scarab_fight_perform, 0);

// @address 0x7e659c ?scarab_target_lock_impulse@@3VBehavior_impulse@@A
Behavior_impulse scarab_target_lock_impulse = Behavior_impulse(_scarab_target_lock_impulse, BEHAVIOR_WHEN(k_behavior_any_status, k_behavior_on_foot), scarab_target_lock_get_impulse);

// @address 0x74cbb0 ?behavior_scarab_search_children@@3PAUchild_entry@@A
child_entry behavior_scarab_search_children[3] = {
    { _find_pursuit_behavior, 0, true, _check_type_always, -1, 0.0f },
    { _investigate_behavior, 0, true, _check_type_always, -1, 0.0f },
    { _scarab_search_pause_behavior, 0, true, _check_type_always, -1, 0.0f },
};

// @address 0x7e6600 ?scarab_search_behavior@@3VMutex_group@@A
Mutex_group scarab_search_behavior = Mutex_group(_scarab_search_behavior, BEHAVIOR_WHEN(BEHAVIOR_STATUS(_actor_combat_status_asleep, _actor_combat_status_certain), k_behavior_on_foot), behavior_scarab_search_get_desire,
    behavior_scarab_search_next, behavior_scarab_search_activate, behavior_scarab_search_deactivate, -1,
    behavior_decide_sequential, 3, behavior_scarab_search_children);

// @address 0x7e6650 ?scarab_search_pause_behavior@@3VPrimitive_behavior@@A
Primitive_behavior scarab_search_pause_behavior = Primitive_behavior(_scarab_search_pause_behavior, BEHAVIOR_WHEN(BEHAVIOR_STATUS(_actor_combat_status_asleep, _actor_combat_status_certain), k_behavior_on_foot),
    behavior_scarab_search_pause_get_desire, behavior_scarab_pause_next, behavior_scarab_search_pause_activate,
    0, -1, behavior_scarab_search_pause_perform, behavior_scarab_search_pause_control);
