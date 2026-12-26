// ailibxbox/actor_moving.obj: from the records 0xb3838 0xb7c88 0xb7dd0 0xb8308 0xb8a00 0xb8c70 0xb9dd8 0xbb3b0 0xbb720 0xbbbd0 0xbbf40 0xc1570 0xc4f50 0xc7868 0xc78e0 0xc7aa0 0xca9f8 0xcc5b0 0xccbf8 0xccf60 0xcd3d8 0xd0fb8 0xd10f0 0x11e1f8 0x11ea28 0x11eac8 0x11eba8 0x11ed38 0x515190 0x515218 0x515290 0x5153e8 0x515560 0x515638 0x5157b0 0x515870 0x515a18 0x515ae8 0x515bd0 0x515f70 0x516228 0x516360 0x516748 0x516ac0 0x516c40 0x517238 0x5172f8 0x517438 0x5174e0 0x517540 0x518118 0x5182d8 0x518400 0x518520 0x518650 0x518688 0x5189b8 0x530cf0
#include "memory/data.h"
#include "ai/clump_iterator.h"
#include "ai/actor_behavior_state.h"
#include "ai/squad_data.h"
#include "math/real_constant_pool.h"
#include "ai/actor_queries.h"
#include "tag_files/string_ids.h"
#include "ai/behavior_cover_state.h"
#include "ai/firing_position_types.h"
#include "ai/actor_moving_globals.h"
#include "ai/command_script_data.h"
#include "game/game_allegiance_types.h"
#include "ai/actor_firing_position_selection.h"
#include "ai/pathfinding_geometry.h"
#include "ai/ai_globals_definition.h"
#include "units/biped_definitions.h"
#include "objects/object_definitions.h"
#include "ai/command_script_types.h"
#include "units/biped_types.h"
#include "memory/tls_globals.h"
#include "ai/actor_type_flood_types.h"
#include "ai/path_types.h"
#include "physics/havok_component.h"
#include "physics/havok_component_class.h"
#include "cseries/long_sort.h"
#include "math/matrix_math_types.h"
#include "physics/collision_types.h"
#include "game/game_globals_storage.h"
#include "memory/data_types.h"
#include "objects/object_types.h"
#include "tag_files/tag_types.h"
#include "game/game_types.h"
#include "units/motor_enums.h"
#include "ai/ai_point3d.h"
#include "ai/squad_types.h"
#include "ai/prop_ref_datum.h"
#include "ai/clump_datum.h"
#include <float.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "cseries/crt_xdk.h"
#include "math/real_math.h"
#include "game/game_globals.h"
#include "ai/actors.h"
#include "motor/action_system.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "units/units.h"
#include "units/unit_types.h"
#include "ai/actor_looking.h"
#include "ai/actor_moving.h"
#if !defined(_XBOX) || defined(__clang__)
#include "ai/actor_moving_hints.h"
#endif
#include "scenario/scenario.h"
#include "ai/actor_perception.h"
#include "ai/ai.h"
#include "ai/ai_actions.h"
#include "ai/ai_hint_definitions.h"
#include "ai/ai_player.h"
#include "ai/ai_reference_frame.h"
#include "units/motor_task.h"
#include "units/action_request.h"
#include "ai/path_obstacle_types.h"
#include "ai/ai_player_types.h"
#include "ai/behavior.h"
#include "ai/path.h"
#include "ai/path_flying.h"
#include "ai/props.h"
#include "ai/sector.h"
#include "ai/squads.h"
#include "items/projectiles.h"
#include "motor/motor_system.h"
#include "render/render_objects_static_lighting.h"
#include "units/unit_animation.h"
#include "objects/object_datum.h"
#include "ai/pathfinding_utilities.h"
#include "ai/character_definitions.h"
#include "game/game_allegiance.h"
#include "ai/clump.h"
#include "math/real_math_types.h"
#include "game/player_types.h"
#include "ai/prop_state.h"
#include "ai/prop_datum.h"
#include "animations/animation_manager.h"
#include "ai/actor_datum.h"
#include "ai/pathfinding_mode_types.h"
#include "cache/cache_files.h"
#include "ai/actor_moving_giant_scarab.h"
#include "ai/actor_moving_vehicle_directional_flying.h"
#include "ai/actor_moving_vehicle_nondirectional_flying.h"
#include "ai/special_movement_types.h"
#include "ai/behavior_posture_info_types.h"
#include "ai/firing_position_definition.h"
#include "ai/path_state.h"
#include "ai/path_state_types.h"
#include "ai/firing_position_accessors.h"
#include "ai/pathfinding_collision.h"
#include "ai/character_properties_types.h"
#include "objects/object_header.h"
#include "ai/firing_position_ref.h"
#include "ai/hint_ref.h"
#include "ai/pathfinding_data.h"
#include "ai/sector_analysis.h"
#include "memory/tls_data_arrays.h"
#include "ai/path_result.h"
#include "ai/pureform_types.h"
#include "ai/squad_area_iterator.h"
#include "ai/objective_definitions.h"
#include "ai/actor_firing_position_queries.h"
#include "ai/character_idle_properties.h"
#include "game/game_engine_team.h"
#include "ai/actor_moving_types.h"
#include "ai/actor_moving_ground.h"
#include "physics/collision_vector_query.h"
#include "tag_files/tag_groups.h"
#include "ai/pathfinding_pill_result.h"
#include "ai/character_weapon_properties.h"
#include "motor/mover_inline.h"
#include "game/game_time_inline.h"
#include "math/random_math_range.h"
#include "ai/actor_firing_position.h"
#include "ai/actor_types.h"

// @compiler xdk6021
// @flags /TP /O2 /Oc
// @address 0x75d044 g_actor_berserk_duration_limit
// @address 0x532360 ?actor_path_step_get_vector@@YA_NJFPATreal_vector3d@@@Z
// @address 0x12e998 ?clear@c_destination_orders@@QAAXXZ

struct s_task;


// match: 0xc7bb8: retain the orders subobject pointer across path_step_finish/path_finish.
struct actor_advance_path_state
{
    c_destination_orders orders;
    unsigned short state;
    bool path_refresh_disabled;
    short path_refresh_failures;
    actor_path path;
};
struct actor_camera_data
{
    real_point3d position;
    real_point3d focus;
};
struct moving_prop_ref_iterator
{
    long next_index;
};
enum e_deceleration_obstacle_results { _deceleration_result_none };
union path_refresh_scratch
{
    s_hint_penalty_cache reserved;
    real_point3d point;
};

// @address 0x7e4204 g_actor_moving_destination_direction_threshold
float g_actor_moving_destination_direction_threshold = 0.70710677f;

// match: 0xc80f0: the crouch test re-reads the actor datum through this copy; datum_get<actor_datum> there swaps the
// x/y load order of the position delta (actor+0x358 / +0x7f8) later in actor_move_update.
// match: 0xcb510: datum_get<actor_datum> for the obstacle actor swaps r10/r11 around the clrlwi/mulli 2700 index math.
static __forceinline actor_datum *actor_moving_deceleration_movement_actor_get(long index)
{
    return &((actor_datum *)actor_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(index)];
}
static __forceinline actor_datum *actor_move_update_actor_get(long actor_index)
{
    return &((actor_datum *)actor_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index)];
}

static __forceinline float actor_move_dot3d(const real_vector3d *a, const real_vector3d *b)
{
    return a->i * b->i + a->j * b->j + a->k * b->k;
}
static __forceinline float actor_move_dot2d(const real_vector3d *a, const real_vector3d *b)
{
    return a->i * b->i + a->j * b->j;
}


bool c_destination_orders::ground_destination()
{
    bool result = true;
    switch (m_destination_type)
    {
    case _destination_none:
    case _destination_raw_location:
        result = true;
        break;
    case _destination_raw_airborne_location:
        result = false;
        break;
    case _destination_firing_position:
        result = !m_flags.test(_destination_air_bit) && !m_flags.test(_destination_perch_bit);
        break;
    case _destination_prop:
        result = true;
        break;
    default:
        // match: 0xd7688: drops the cmplwi/bgt range check on type ahead of the jump table
        __assume(0);
        break;
    }
    return result;
}

extern "C" {
// @address 0x23a38 k_behavior_posture_info
}
static __forceinline long type_entry_find(long type)
{
  long result = 0;
  for (short i = 0; i < 60; i++) {
    if (k_behavior_posture_info[i].posture_name == type)
      result = i;
  }
  return result;
}
// @address 0xc3620 actor_get_posture
extern "C" long actor_get_posture(unsigned short actor_index)
{
  long result = _ai_posture_none;
  actor_datum *object = datum_get<actor_datum>(actor_data, actor_index);
  if (object->unit_index != -1) {
    int first, second;
    if (::motor_animation_get_mode_and_state(object->unit_index, (long *)(&first), (long *)(&second)))
      result = type_entry_find(first);
  }
  return result;
}

__forceinline float actor_moving_plane_distance(const real_plane3d *plane, const real_point3d *point)
{
    return plane->normal.i * point->x + plane->normal.j * point->y + plane->normal.k * point->z - plane->d;
}

// @address 0x12e0c8 actor_get_destination
extern "C" void actor_get_destination(unsigned short actor_index, real_point3d *position)
{
    actor_datum *player = datum_get<actor_datum>(actor_data, actor_index);
    bool attached = false;
    if (player->path.valid && player->path_status == _path_status_executing)
        attached = true;
    if (attached) {
        ::ai_point_get_position(&player->path.endpoint.m_point, position);
        return;
    }
    *position = player->position.body_position;
}


static __forceinline void actor_moving_point_set(c_ai_point3d *point, const real_vector3d *vector)
{
    memcpy(&point->m_point, vector, sizeof(point->m_point));
    point->m_reference_frame = -1;
    point->m_bsp_index = -1;
}

static __forceinline void actor_moving_direction_clear(c_ai_direction *direction)
{
    direction->m_type = -1;
    actor_moving_point_set(&direction->m_ai_point, global_forward3d);
}

// match: 0x12e998: action clear reads global_zero_vector3d and stores the direction's
// location -1/-1; c_ai_action::clear() / c_ai_direction::clear() in ai/ai_actions.h do neither.
static __forceinline void actor_moving_action_clear(c_ai_action *action)
{
    action->m_ai_action = _ai_action_none;
    action->m_point_valid = false;
    action->m_pad0 = false;
    action->m_ticks = 0;
    action->m_posture_name = 0;
    actor_moving_point_set(&action->m_point, global_zero_vector3d);
    actor_moving_direction_clear(&action->m_alignment);
}

static __forceinline void actor_moving_firing_flag_set(unsigned short *flags, int mask)
{
    *flags = *flags | mask;
}

// @address 0x12e8f8 ?to_firing_position@c_destination_orders@@QAA_NUfiring_position_ref@@@Z
bool c_destination_orders::to_firing_position(firing_position_ref fp_ref)
{
    firing_position_definition *position_definition;
    short position_flags;
    bool result;
    result = 0;
    clear();
    position_definition = firing_position_ref_get_definition(fp_ref);
    if (!((position_definition == 0))) {
        m_firing_position = fp_ref;
        m_destination_type = _destination_firing_position;
        position_flags = position_definition->flags;
        if (!(((position_flags & 32) == 0))) {
            m_flags.m_storage |= FLAG(_destination_perch_bit);
            result = true;
        }
        else if (!(((position_flags & 64) != 0))) {
            actor_moving_firing_flag_set((unsigned short *)&m_flags.m_storage, FLAG(_destination_air_bit));
            actor_moving_firing_flag_set((unsigned short *)&m_flags.m_storage, FLAG(_destination_keep_moving_bit));
        }
        result = true;
    }
    return result;
}

// @address 0x12e998 ?clear@c_destination_orders@@QAAXXZ
void c_destination_orders::clear()
{
    m_destination_type = _destination_none;
    m_flags.m_storage = 0;
    memset(&m_raw, 0, sizeof(m_raw));
    memset(&m_firing_position, 0, sizeof(m_firing_position));
    memset(&m_prop, 0, sizeof(m_prop));
    m_ignore_target_object_index = -1;
    m_scripted_speed = 0.0f;
    m_scripted_goal_throttle = 0.0f;
    m_destination_tolerance = 0.0f;
    m_raw_path_destination_tolerance = 0.0f;
    actor_moving_action_clear(&m_destination_action);
    m_destination_facing = *global_zero_vector3d;
}


__forceinline pathfinding_hint *actor_moving_get_hint(const c_hint_ref *ref)
{
    pathfinding_data *data = pathfinding_data_get(ref->m_structure_index);
    return &((pathfinding_hint *)data->hints.address)[ref->hint_index];
}
__forceinline void actor_moving_flags_set(unsigned long *flags, long bit, bool value)
{
    if (value)
        *flags |= 1 << bit;
    else
        *flags &= ~(1 << bit);
}
__forceinline void actor_moving_unit_pathfinding_attach(long index, c_sector_ref ref)
{
    unit_datum *unit = (unit_datum *)object_get(index);
    actor_moving_flags_set(&unit->unit.ai_flags, _unit_ai_pathfinding_attached_bit, true);
    unit->unit.ai_sector = ref;
}
__forceinline void actor_moving_unit_pathfinding_detach(long index)
{
    unit_datum *unit = (unit_datum *)object_get(index);
    actor_moving_flags_set(&unit->unit.ai_flags, _unit_ai_pathfinding_attached_bit, false);
    unit->unit.ai_sector.clear();
}


static __forceinline real_vector3d *actor_move_set_vector3d(real_vector3d *v, float i, float j, float k)
{
    v->i = i;
    v->j = j;
    v->k = k;
    return v;
}

#define actor_move_build_axes_from_forward(facing, out_left, out_up) \
    do { \
        real_vector3d forward_out_; \
        real_vector3d_build_axes_from_vectors((facing), &k_real_math_identity_matrix_storage.up, \
            &forward_out_, (out_left), (out_up)); \
    } while (0)

// @address 0xcb9c0 ?actor_move_calculate_free@@YAXJ_NPBTreal_vector3d@@1PAT1@@Z
void actor_move_calculate_free(long actor_index, bool move_in_3d, union real_vector3d const *movement_direction,
    union real_vector3d const *facing_direction, union real_vector3d *throttle)
{
    if (move_in_3d) {
        real_vector3d left, up;
        actor_move_build_axes_from_forward(facing_direction, &left, &up);
        throttle->i = actor_move_dot3d(movement_direction, facing_direction);
        throttle->j = actor_move_dot3d(movement_direction, &left);
        throttle->k = actor_move_dot3d(movement_direction, &up);
        normalize3d(throttle);
    } else {
        real_vector3d left;
        actor_move_set_vector3d(&left, -facing_direction->j, facing_direction->i, 0.0f);
        throttle->i = actor_move_dot2d(movement_direction, facing_direction);
        throttle->j = actor_move_dot2d(movement_direction, &left);
        throttle->k = 0.0f;
        normalize3d(throttle);
    }
}



static __forceinline prop_state *prop_state_get_inline(const prop_ref_datum *prop_ref)
{
    prop_state *result;
    if (prop_ref->tracking_index != -1)
        result = &datum_get<tracking_datum>(TLS_PROP_DATA, prop_ref->tracking_index)->state;
    else
        result = &datum_get<prop_datum>(prop_data, prop_ref->prop_index)->state;
    return result;
}

// @address 0xcbd30 ?to_prop@c_destination_orders@@QAA_NJ@Z
bool c_destination_orders::to_prop(long prop_ref_index)
{
    prop_ref_datum *prop_ref = datum_get<prop_ref_datum>(prop_ref_data, prop_ref_index);
    prop_state *state = prop_state_get_inline(prop_ref);
    clear();
    m_destination_type = _destination_prop;
    this->m_prop.prop_index = prop_ref_index;
    m_ignore_target_object_index = state->vehicle_index != -1 ? state->vehicle_index : prop_ref->object_index;
    return true;
}

// @address 0xd1398 ?actor_move_animation_busy@@YA_NJ@Z
bool actor_move_animation_busy(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    return actor->unit_index != -1 && motor_animation_busy(actor->unit_index);
}

// @address 0x52efd0 ?to_point@c_destination_orders@@QAA_NPAVc_ai_point3d@@PAVc_sector_ref@@@Z
bool c_destination_orders::to_point(c_ai_point3d *point, c_sector_ref *sector_ref)
{
    bool result = false;
    clear();
    if (sector_ref->valid()) {
        m_destination_type = _destination_raw_location;
        m_raw.point = *point;
        m_raw.sector_ref = *sector_ref;
        result = true;
    }
    return result;
}

// @address 0x52f058 ?to_air_point@c_destination_orders@@QAA_NPAVc_ai_point3d@@@Z
bool c_destination_orders::to_air_point(c_ai_point3d *point)
{
    clear();
    m_destination_type = _destination_raw_airborne_location;
    m_raw.point = *point;
    m_raw.sector_ref.clear();
    return true;
}

// @address 0x52f478 ?path_step_finish@@YAXJF@Z
void path_step_finish(long actor_index, short step_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    path_step *step = &actor->path.steps[step_index];
    switch (step->type) {
    case _hint_type_rail:
        if (actor->unit_index != -1 && step->hint_ref.valid() && step->sector_ref.valid()) {
            pathfinding_hint *hint = actor_moving_get_hint(&step->hint_ref);
            if ((short)hint->raw_data[1] & 1) {
                c_sector_ref ref;
                ref.set(step->hint_ref.m_structure_index, (unsigned short)hint->raw_data[0]);
                actor_moving_unit_pathfinding_attach(actor->unit_index, ref);
            } else
                actor_moving_unit_pathfinding_detach(actor->unit_index);
        }
        break;
    }
}

// @address 0x52f928 actor_persistent_override_get_movement
// match: 0x52f928: keeps the actor flag and short field reads after the movement stores; without it their registers swap and the short test loses its extsh
extern "C" bool actor_persistent_override_get_movement(long actor_index, real_vector3d *__restrict override_direction)
{
    actor_datum *a = datum_get<actor_datum>(actor_data, actor_index);
    bool result = false;
    if (a->flags & FLAG(_actor_control_persistent_movement_override_valid_bit)) {
        result = true;
        if (actor_moving_plane_distance(&a->persistent_movement.plane, &a->position.body_position) > a->persistent_movement.persistent_movement_distance)
            result = false;
        else if (a->persistent_movement.persistent_movement_ticks == 0)
            result = false;
        else if (a->flags & FLAG(_actor_control_stuck_bit))
            result = false;
        else {
            *override_direction = a->persistent_movement.plane.normal;
            if (a->persistent_movement.persistent_movement_ticks > 0)
                --a->persistent_movement.persistent_movement_ticks;
        }
        if (!result) {
            a->flags &= ~FLAG(_actor_control_persistent_movement_override_valid_bit);
            a->persistent_movement.persistent_movement_ticks = 0;
        }
    }
    return result;
}

__forceinline unsigned char actor_moving_path_executing(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool executing = false;
    if (actor->path.valid != 0 && actor->path_status == _path_status_executing)
        executing = true;
    return executing;
}

static __forceinline void actor_moving_qsort_4byte(void *base, unsigned long count, bool (*compare)(long, long, const void *), const void *context)
{
    if (count >= 2)
        templated_sort<long>::qsort((long *)base, count, compare, context);
}

static __forceinline float actor_moving_reserve_distance3d(const real_point3d *a, const real_point3d *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static __forceinline float actor_moving_reserve_actor_distance3d(const real_point3d *a, const real_point3d *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;
    return sqrtf(dy * dy + (dz * dz + dx * dx));
}

// @address 0xdca18 actor_penalty_cache_new
// match: 0xdca18: without it the linked body grows by 4 bytes (872 to 876)
extern "C" void actor_penalty_cache_new(long actor_index, s_hint_penalty_cache *__restrict penalty_cache)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    memset(penalty_cache, 0, sizeof(*penalty_cache));
    if (actor->clump_index == -1)
        return;

    s_hint_penalty hints[25];
    short hint_count = 0;
    clump_actor_iterator iterator;
    clump_actor_iterator_new(&iterator, datum_get<clump_datum>(clump_data, actor->clump_index));
    actor_datum *member;
    while ((member = clump_actor_iterator_next(&iterator)) != 0)
    {
        if (!actor_path_executing(iterator.index))
            continue;

        actor_path *path = &member->path;
        for (short step_index = 0; step_index < path->step_count; step_index++)
        {
            path_step *step = &path->steps[step_index];
            if (step->type != _hint_type_hoist || !step->hint_ref.valid())
                continue;

            short found = -1;
            for (short i = 0; i < hint_count; i++)
            {
                if (hints[found].hint_index == step->hint_ref.hint_index && hints[found].structure_index == step->hint_ref.m_structure_index)
                {
                    found = i;
                    break;
                }
            }
            if (found == -1 && hint_count < 25)
            {
                found = hint_count;
                hints[hint_count].hint_index = step->hint_ref.hint_index;
                hints[hint_count].structure_index = (signed char)step->hint_ref.m_structure_index;
                hints[hint_count].usage_count = 0;
                hint_count++;
            }
            if (found != -1)
            {
                if (member == actor)
                {
                    hints[found].usage_count--;
                }
                else
                {
                    unsigned short vertex_index = (unsigned short)actor_moving_get_hint(&step->hint_ref)->raw_data[1];
                    real_point3d *point = &pathfinding_data_get(step->hint_ref.m_structure_index)->sector_vertices[vertex_index];
                    if (actor_moving_reserve_actor_distance3d(point, &actor->position.body_position) > actor_moving_reserve_distance3d(point,
                        &member->position.body_position) - 0.2f)
                        hints[found].usage_count++;
                }
            }
        }
    }

    if (hint_count > 4)
    {
        actor_moving_qsort_4byte(hints, hint_count, hint_penalty_compare, 0);
        hint_count = 4;
    }
    for (short i = 0; i < hint_count; i++)
    {
        if (hints[i].usage_count != 0)
        {
            penalty_cache->penalties[i] = hints[i];
            penalty_cache->count++;
        }
    }
}

static __forceinline void actor_moving_path_destination_set(
    c_path_destination *destination, const c_ai_point3d *point, const c_sector_ref *sector, float unknown)
{
    destination->m_point = *point;
    destination->m_sector_ref = *sector;
    destination->m_alignment = *global_zero_vector3d;
    destination->m_target_radius = unknown;
}


// @address 0x530900 ?actor_impulse_submit@@YA_NJJEPBTreal_vector3d@@@Z
bool actor_impulse_submit(long actor_index, long animation, unsigned char disallow_default_mode, union real_vector3d const * alignment)
{
    bool result = false;
    actor_datum *player = datum_get<actor_datum>(actor_data, actor_index);
    if (player->root_vehicle_index == -1)
    {
        action_request request;
        memset(&request, 0, sizeof(request));
        memset(&request, 0, sizeof(request));
        request.type = _action_ai_impulse;
        request.ai_impulse.animation = animation;
        request.ai_impulse.disallow_default_mode = disallow_default_mode;
        if (alignment)
        {
            request.ai_impulse.valid_alignment = 1;
            request.ai_impulse.alignment.words[0] = alignment->words[0];
            request.ai_impulse.alignment.words[1] = alignment->words[1];
            request.ai_impulse.alignment.words[2] = alignment->words[2];
        }
        switch (animation)
        {
        case _string_id_global__dive_front:
        case _string_id_global__dive_back:
        case _string_id_global__dive_left:
        case _string_id_global__dive_right:
        case _string_id_global__surprise_front:
        case _string_id_global__surprise_back:
            request.ai_impulse.interpolation_type = 1;
            break;
        default:
            request.ai_impulse.interpolation_type = 2;
            break;
        }
        result = action_submit(player->unit_index, &request);
    }
    return result;
}

// @address 0x531078 ?actor_test_movement_type@@YA_NJJ@Z
bool actor_test_movement_type(long actor_index, long movement_type)
{
    int unit_index;
    object_datum *unit;
    bool animation_available;
    character_charge_properties *charge_properties;
    bool result;
    result = 0;
    unit_index = datum_get<actor_datum>(actor_data, actor_index)->unit_index;
    if (unit_index != -1)
    {
        unit = (*object_header_get(unit_index)).datum;
        animation_available = ((const c_animation_manager *)(object_header_block_get(unit, &unit->animation)))->find_goal(movement_type, _string_id_global__current, _string_id_global__current, _string_id_global__idle, 0);
        if (animation_available && movement_type == _actor_movement_type_berserk)
        {
            charge_properties = character_definition_charge_multi_properties_get(actor_index);
            if (charge_properties && (charge_properties->flags & 4) != 0)
                return false;
        }
        result = animation_available;
    }
    return result;
}

// @address 0x532240 actor_path_distance_remaining
extern "C" float actor_path_distance_remaining(long actor_index, short final_step_index)
{
    float distance = 0.0f;
    if (actor_moving_path_executing(actor_index)) {
        actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
        actor_path *path = &actor->path;
        real_point3d previous;
        short i;
        distance = 0.0f;
        previous = actor->position.body_position;
        if (final_step_index == -1)
            final_step_index = path->step_count;
        for (i = path->step_index; i < final_step_index; i++) {
            real_point3d point;
            ::ai_point_get_position(&path->steps[i].point, &point);
            distance += distance3d(&point, &previous);
            previous = point;
        }
    }
    return distance;
}

// @address 0x532360 ?actor_path_step_get_vector@@YA_NJFPATreal_vector3d@@@Z
static __forceinline bool actor_moving_step_vector_path_executing(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool executing = false;
    if (actor->path.valid != 0 && actor->path_status == _path_status_executing)
        executing = true;
    return executing;
}
bool actor_path_step_get_vector(long actor_index, short step_index, real_vector3d *vector_ref)
{
    bool result = false;
    if (actor_moving_step_vector_path_executing(actor_index))
    {
        actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
        actor_path *path = &actor->path;
        if (step_index >= 0 && step_index < path->step_count)
        {
            path_step *step = &path->steps[step_index];
            real_vector3d step_vector;
            if (step_index == 0)
                ai_vector_from_points3d(&actor->position.body_position, &step->point, &step_vector);
            else
                ai_vector_from_points3d(&path->steps[step_index - 1].point, &step->point, &step_vector);
            long unit_index = ((actor_datum *)actor)->unit_index;
            if (unit_index != -1 && !mover_has_variable_camera_up(unit_index))
                step_vector.k = 0.0f;
            *vector_ref = step_vector;
            result = true;
        }
    }
    return result;
}

struct path_state;
// @address 0xe0f18 path_state_unit_distance
extern "C" float path_state_unit_distance(path_state *table, const c_ai_point3d *path_end_point, c_sector_ref path_end_sector_ref, long unit_index)
{
    short current = path_node_from_hash_table((path_state *)table, path_end_sector_ref);
    float maximum = 3.4028234663852886e38f;
    float minimum = maximum;
    real_point3d origin;
    ::ai_point_get_position(path_end_point, &origin);
    real_point3d target;
    object_get_origin(unit_index, &target);
    if (current != -1)
    {
        real_point3d point;
        do
        {
            path_node *entry = &table->node_list[current];
            const c_ai_point3d *attached = current == 0 ? &table->input.start_point : &entry->entry_point;
            if ((unsigned short)attached->m_reference_frame == 0xffff ||
                !ai_reference_frame_transform_point(attached->m_reference_frame, &attached->m_point, &point))
                point = attached->m_point;
            real_vector3d vector;
            vector.i = point.x - origin.x;
            vector.j = point.y - origin.y;
            vector.k = point.z - origin.z;
            float distance = point_to_line_distance_squared3d(&target, &origin, &vector);
            origin = point;
            if (!(distance > minimum))
                minimum = distance;
            current = entry->parent_node_index;
        } while (current != -1);
        if (minimum != maximum)
            return sqrtf(minimum);
        return maximum;
    }
    return maximum;
}


// match: 0x51ed28: retain the opaque firing-position call summary; naming this call changes actor_handle_change_internal.

// @address 0xd4d70 ?firing_position_valid@@YA_NJUfiring_position_ref@@_N@Z
bool firing_position_valid(long actor_index, struct firing_position_ref firing_position_index, bool goal_points_only)
{
    actor_datum *player = datum_get<actor_datum>(actor_data, actor_index);
    bool result = false;
    if (player->root_vehicle_index != -1 || player->attached_vehicle_index == -1 || player->dynamic_firing_set_index == -1 ||
        (firing_position_index.source_index & 0x8000) || firing_position_index.value == FP_REF_CURRENT.value)
    {
        long value = player->squad_index;
        if (value != -1)
        {
            squad_area_iterator iterator;
            squad_area_iterator_new(&iterator, (short)value, actor_get_area_flags(actor_index), actor_get_desired_area_type(actor_index), goal_points_only,
                (e_pureform)actor_pureform_get_firing_point_selection_form(actor_index));
            while (squad_area_iterator_next(&iterator) != -1)
            {
                result = area_valid_firing_positions((short)iterator.zone_index, (short)iterator.area_index, firing_position_index);
                if (result)
                    break;
            }
        }
    }
    return result;
}



// @address 0x531f58 actor_path_find_jump
extern "C" bool actor_path_find_jump(long actor_index, float *distance_sq_out, real_vector3d *jump_vector_out)
{
    bool tr3;
    tr3 = false;
    actor_datum *tr29;
    tr29 = datum_get<actor_datum>(actor_data, actor_index);
    actor_path *tr31;
    tr31 = &tr29->path;
    if (tr31->valid != 0) {
        unsigned short tr28;
        tr28 = (unsigned short)tr29->pathfinding_point.m_reference_frame;
        short tr30;
        tr30 = 0;
        int tr9;
        tr9 = tr31->step_count;
        float tf31;
        tf31 = k_real_constant_pool_zero[0];
        float tf30;
        tf30 = tf31;
        // Holds the candidate path point, then the direction derived from it.
        union
        {
            real_point3d l50;
            real_vector3d l50_vector;
        };
        if (tr9 > 0) {
            int tr11;
            tr11 = 0;
            path_step *tr10;
            for (;;) {
                tr10 = &tr31->steps[tr11];
                if (tr10->type != _hint_type_jump) {
                    tr30 = (short)(tr11 + 1);
                    tr11 = tr30;
                    if (tr11 < tr9) {
                        continue;
                    }
                } else {
                    ::ai_point_get_position(&tr10->point, &l50);
                    real_point3d l60;
                    ::ai_reference_frame_inverse_transform_point(tr28, &l50, &l60);
                    tr11 = tr30;
                    if (tr11 == 0) {
                        memcpy(&l50.x, &tr29->pathfinding_point.m_point.x, sizeof(l50.x));
                        memcpy(&l50.y, &tr29->pathfinding_point.m_point.y, sizeof(l50.y));
                        memcpy(&l50.z, &tr29->pathfinding_point.m_point.z, sizeof(l50.z));
                    } else {
                        real_point3d l70;
                        ::ai_point_get_position(&tr31->steps[tr11 - 1].point, &l70);
                        ::ai_reference_frame_inverse_transform_point(tr28, &l70, &l50);
                    }
                    float tf0;
                    tf0 = l50.x - tr29->pathfinding_point.m_point.x;
                    float tf13;
                    tf13 = l50.z - tr29->pathfinding_point.m_point.z;
                    float tf12;
                    tf12 = l50.y - tr29->pathfinding_point.m_point.y;
                    l50.x = l60.x - l50.x;
                    l50.z = tf31;
                    l50.y = l60.y - l50.y;
                    tf30 = tf12 * tf12 + (tf13 * tf13 + tf0 * tf0);
                    tr3 = normalize3d(&l50_vector) > tf31;
                }
                break;
            }
        }
        if (tr3) {
            if (distance_sq_out) {
                *distance_sq_out = tf30;
            }
            if (jump_vector_out) {
                memcpy(jump_vector_out, &l50, sizeof(*jump_vector_out));
            }
        }
    }
    return tr3;
}

// @address 0xe0de0 actor_check_player_in_front
extern "C" void actor_check_player_in_front(long actor_index, path_state *table)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor->in_front_distance = 0.0f;
    if (table->destination_valid != 0 && actor->unit_index != -1)
    {
        float initial_nearest = FLT_MAX;
        float nearest = initial_nearest;
        c_sector_ref key = table->destination.m_sector_ref;
        c_ai_point3d *start = &table->destination.m_point;
        c_data_iterator<player_datum> it;
        it.m_iterator.absolute_index = -1;
        it.m_iterator.index = -1;
        it.m_iterator.data = player_data;
        it.next();
        if (it.m_datum != 0)
        {
            do
            {
                long object_index = it.m_datum->unit_index;
                if (object_index != -1)
                {
                    real_point3d origin;
                    object_get_origin(object_index, &origin);
                    float dz = 0.0f, dx = 0.0f, dy = 0.0f;
                    dx = origin.x - actor->position.body_position.x;
                    dz = origin.z - actor->position.body_position.z;
                    dy = origin.y - actor->position.body_position.y;
                    float distance = sqrtf(dy * dy + (dz * dz + dx * dx));
                    if (path_state_unit_distance(table, start, key, object_index) > distance - 1.0f && nearest > distance)
                        nearest = distance;
                }
                it.next();
            } while (it.m_datum != 0);
            if (nearest != initial_nearest)
                actor->in_front_distance = nearest;
        }
    }
}

// @address 0x54aac8 behavior_cover_navigate_to_cover_point
extern "C" bool behavior_cover_navigate_to_cover_point(long actor_index,long new_firing_position_index,firing_position *runtime_firing_position,c_cover_state_data *state_data,void *area_path_state,bool area_path_valid,long previous_owner)
{
 actor_datum *a=datum_get<actor_datum>(actor_data, actor_index);
 bool success;
 state_data->flags &= ~FLAG(_cover_flags_alignment_valid_bit);
 if (!area_path_valid) area_path_state=0;
 firing_position_ref reference;
 reference.value = new_firing_position_index;
 firing_position_ref result = actor_change_firing_position(actor_index, reference, runtime_firing_position, previous_owner, (path_state *)area_path_state, true);
 state_data->flags &= ~FLAG(_cover_flags_find_new_firing_position_bit);
 if (*(long *)&result==(*(int *)&FP_REF_NONE)) { datum_get<actor_datum>(actor_data, actor_index)->pathfinding_timeslice=false; success=false; } else {
 prop_state *p=prop_state_get(datum_get<prop_ref_datum>(prop_ref_data, a->target_prop_index));
 a->flags &= ~FLAG(_actor_control_walk_path_bit);
 success=true;
 if (runtime_firing_position && (runtime_firing_position->line_of_sight==_ai_line_of_sight_to_cover ||  runtime_firing_position->two_sided_obstruction)) {
   vector_from_points3d(&runtime_firing_position->world_position,&p->body_position,&state_data->alignment);
   if (normalize3d(&state_data->alignment)>k_real_constant_pool_zero[0]) state_data->flags |= FLAG(_cover_flags_alignment_valid_bit);
 } else if (a->path.step_count>0) {
   actor_find_pathfinding_location(actor_index);
   c_ai_point3d *next=&a->path.steps[a->path.step_count-1].point;
   c_ai_point3d *prev=a->path.step_count>1? &a->path.steps[a->path.step_count-2].point : &a->pathfinding_point;
   if (next && prev) {
     ai_vector_from_points3d(next,prev,&state_data->alignment);
     float zero=k_real_constant_pool_zero[0];
     state_data->alignment.k=zero;
     if (normalize3d(&state_data->alignment)>zero) {
       real_vector3d v;
       ai_vector_from_points3d(&p->body_position,next,&v);
       v.k=zero;
       if (normalize3d(&v)>zero && dot_product3d(&state_data->alignment,&v)<g_actor_moving_destination_direction_threshold) state_data->flags |=FLAG(_cover_flags_alignment_valid_bit);
     }
   }
 }
 }
 return success;
}



// @address 0x52f5f0 ?path_step_update@@YAXJ@Z
void path_step_update(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor_path *path = &actor->path;
    actor->flags |= FLAG(_actor_control_moving_bit);
    real_point3d center;
    if (actor->flying) {
        if (actor->root_vehicle_index != -1)
            ai_get_center_of_mass(actor->root_vehicle_index, &center);
        else
            ai_get_center_of_mass(actor->unit_index, &center);
    } else
        center = actor->position.body_position;
    ai_vector_from_points3d(&center, &path->steps[path->step_index].point, &actor->moving_towards_vector);
}

// @address 0x532490 hint_penalty_compare
extern "C" bool hint_penalty_compare(long a, long b, const void *context)
{
    signed char *pa = (signed char *)&a;
    signed char *pb = (signed char *)&b;
    signed char ab = pa[3];
    signed char bb = pb[3];
    bool result = false;
    if (ab > bb)
        return result;
    else if (ab < bb)
        result = true;
    return result;
}

static __forceinline float ai_hint_get_jump_velocity(short index, float velocity)
{
    s_game_globals *globals = global_game_globals;
    if (index >= 0 && index < 6 && globals && globals->ai_globals.count() > 0)
        velocity = ((s_ai_globals_definition *)globals->ai_globals.address)->jump_speeds[index];
    return velocity;
}
// @address 0x531138 ?actor_get_max_jump_speed@@YAMJPA_N@Z
float actor_get_max_jump_speed(long actor_index, bool *infinite_jump)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    object_datum *unit = object_get(actor->unit_index);
    character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x531138: the float loads through the constant-pool base register the function already holds
    float max_speed = k_real_constant_pool_zero[4058];
#else
    float max_speed = 1.5f;
#endif
    if (infinite_jump)
        *infinite_jump = false;
    if (movement && movement->jump_height > 0) {
        max_speed = ai_hint_get_jump_velocity((movement->jump_height < 6 ? movement->jump_height : 6) - 1, k_real_constant_pool_zero[0]);
        if (infinite_jump)
            *infinite_jump = movement->jump_height >= 7;
    } else if (unit->object_identifier.get_type() == _object_type_biped) {
        biped_definition *definition = TAG_GET('bipd', biped_definition, unit->definition_index);
        max_speed = definition->jump_velocity;
    }
    return max_speed;
}

// @address 0x531278 ?actor_test_jump@@YA_NJPATreal_point3d@@0@Z
bool actor_test_jump(long actor_index, union real_point3d *departure_point, union real_point3d *target_point)
{
    bool limited;
    float jump_speed = actor_get_max_jump_speed(actor_index, &limited);
    if (limited)
        return true;
    real_vector3d aim;
    return projectile_aim_ballistic(jump_speed, actor_get_gravity_scale(actor_index), departure_point, target_point, 0, 0, 0, false, &aim, 0, 0, 0, 0, 0);
}




static __forceinline bool sector_references_differ(const c_sector_ref *a, const c_sector_ref *b)
{
    return (unsigned short)a->m_bsp_index != (unsigned short)b->m_bsp_index
        || a->sector_index != b->sector_index;
}

// @address 0x12ec08 ?equals@c_destination_orders@@QAA_NJPAV1@@Z
bool c_destination_orders::equals(long actor_index, c_destination_orders *orders)
{
    bool result = true;
    if (m_destination_type == orders->m_destination_type
        && m_flags.m_storage == orders->m_flags.m_storage
        && m_ignore_target_object_index == orders->m_ignore_target_object_index
        && m_scripted_speed == orders->m_scripted_speed
        && m_scripted_goal_throttle == orders->m_scripted_goal_throttle
        && m_destination_tolerance == orders->m_destination_tolerance
        && m_raw_path_destination_tolerance == orders->m_raw_path_destination_tolerance
        && fabsf(m_destination_facing.i - orders->m_destination_facing.i) < 0.0001f
        && fabsf(m_destination_facing.j - orders->m_destination_facing.j) < 0.0001f
        && fabsf(m_destination_facing.k - orders->m_destination_facing.k) < 0.0001f)
    {
        bool has_action = (bool)(_rotl(m_flags.m_storage, 32 - _destination_action_valid_bit) & 1);
        if ((has_action) != 0)
        {
            if (m_destination_action.m_ai_action != orders->m_destination_action.m_ai_action || m_destination_action.m_posture_name != orders->m_destination_action.m_posture_name)
                result = false;
        }
    }
    else
    {
        result = false;
    }
    if (result)
    switch (m_destination_type)
    {
    case _destination_none:
        result = false;
        break;
    case _destination_raw_location:
        if (sector_references_differ(&m_raw.sector_ref, &orders->m_raw.sector_ref))
        {
            result = false;
            break;
        }
    case _destination_raw_airborne_location:
    {
        float dist = ::ai_distance_squared3d(&m_raw.point, &orders->m_raw.point);
        if (dist > 0.010000001f)
        {
            result = false;
            break;
        }
        break;
    }
    case _destination_firing_position:
        result = m_firing_position.value == orders->m_firing_position.value;
        break;
    case _destination_prop:
        if (m_prop.prop_index != orders->m_prop.prop_index)
        {
            result = false;
            break;
        }
        if (m_prop.prop_index == -1)
            break;
        {
            actor_datum *actor = (actor_datum *)(actor_data->data + (actor_index & 0xffff) * sizeof(actor_datum));
            prop_state *prop = (prop_state *)prop_state_get_by_index(m_prop.prop_index);
            prop_find_pathfinding_location(actor_index, m_prop.prop_index);
            const c_sector_ref *actor_sector = &actor->path.endpoint.m_sector_ref;
            const c_sector_ref *prop_sector = &prop->pathfinding_sector_ref;
            float distance;
            if (actor->flying != 0)
            {
                distance = sqrtf(::ai_distance_squared3d(&actor->path.endpoint.m_point, &prop->center_of_mass));
            }
            else
            {
                if (actor->path.endpoint.m_point.m_reference_frame != prop->pathfinding_point.m_reference_frame)
                {
                    result = false;
                    break;
                }
                if (*actor_sector != *prop_sector)
                {
                    result = false;
                    break;
                }
                distance = sqrtf(::ai_distance_squared3d(&actor->path.endpoint.m_point, &prop->pathfinding_point));
            }
            if (distance > m_destination_tolerance)
                result = false;
            break;
        }
    default:
        // match: 0x12ec08: drops the cmplwi/bgt range check on the jump table index
        __assume(0);
        break;
    }
    return result;
}

// Callees from other accepted units (see KIT.md)


// @address 0x530068 actor_move_try_evasion_vector
extern "C" bool actor_move_try_evasion_vector(
    long actor_index, const real_vector3d *evasion_vector, float evade_distance, float maximum_ledge_height, bool *evasion_is_ledge_reference, float *collision_t)
{
    actor_datum *moving_actor;
    c_sector_ref *actor_sector_ref;
    c_sector_ref current_sector;
    c_sector_ref none_sector;
    unsigned char has_valid_sector;
    bool can_move;
    real_vector3d transformed_vector;
    path_collision_result pathfinding_result;
    moving_actor = datum_get<actor_datum>(actor_data, actor_index);
    can_move = false;
    if (collision_t != NULL) {
#if defined(_XBOX) && !defined(__clang__)
        // match: 0x530068: the float loads through the constant-pool base register the function already holds
        *collision_t = k_real_constant_pool_zero[-200];
#else
        *collision_t = 1.0f;
#endif
    }
    if (!moving_actor->flying)
    {
        actor_find_pathfinding_location(actor_index);
        actor_sector_ref = &moving_actor->sector_ref;
        if (actor_sector_ref->valid())
        {
            ::ai_reference_frame_inverse_transform_vector(
                moving_actor->pathfinding_point.m_reference_frame, evasion_vector, &transformed_vector);
            current_sector = *actor_sector_ref;
            none_sector = g_sector_none;
            if ((((unsigned char)pathfinding_test_vector(
                     &moving_actor->pathfinding_point.m_point, current_sector, none_sector, &transformed_vector, evade_distance, 0, &pathfinding_result)) == 0))
            {
                has_valid_sector = ((unsigned short)pathfinding_result.sector_ref.m_bsp_index != 0xffff
                    || pathfinding_result.sector_ref.sector_index != 0xffff);

                if (!((((unsigned char)has_valid_sector) == 0))) {
                    can_move = true;
                }
                else if (collision_t != NULL)
                    *collision_t = (k_real_constant_pool_zero[0]);
            } else {
                if (collision_t != NULL)
                    *collision_t = pathfinding_result.t;
            }
        }
    }
    if (evasion_is_ledge_reference != NULL) {
        *evasion_is_ledge_reference = false;
    }
    return can_move;
}

static const float actor_moving_path_input_cautious_cost = 5.0f;

static __forceinline void actor_moving_path_input_initialize(
    path_input *input, float radius, long unit_index, unsigned char pathfinding_type, float danger_cost)
{
    memset(input, 0, sizeof(*input));
    input->pathfinding_radius = radius;
    input->ignore_source_object_index = unit_index;
    input->hint_link_penalty = danger_cost;
    input->ignore_broken_surfaces = pathfinding_type;
    input->ignore_target_object_index = -1;
}
static __forceinline void actor_moving_path_input_set_start(path_input *input, const c_ai_point3d *point, c_sector_ref sector)
{
    input->start_valid = true;
    input->start_point = *point;
    input->start_sector_ref = sector;
}
static __forceinline void actor_moving_path_input_set_start(path_input *input, const c_ai_point3d *point, const c_sector_ref *sector)
{
    input->start_valid = true;
    input->start_point = *point;
    input->start_sector_ref = *sector;
}
static __forceinline void actor_moving_path_input_set_air_point(c_ai_point3d *point, const real_point3d *position)
{
    point->m_reference_frame = -1;
    point->m_bsp_index = -1;
    point->m_point = *position;
}

// @address 0xdcd80 ?to_raw@c_destination_orders@@QAA_NJPAVc_path_destination@@PAW4e_pathfinding_mode@@@Z
bool c_destination_orders::to_raw(long actor_index, c_path_destination *raw, e_pathfinding_mode *pathfinding_mode_ref)
{
    // match: 0xdcd80: datum_get<actor_datum> here swaps the operands of the datum address add from r11,r9 to r9,r11.
    actor_datum *actor = &((actor_datum *)actor_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index)];
    bool result = true;
    long path_mode = actor->flying != 0;
    if (mover_get_motor_program(actor->unit_index) == _motor_program_biped_perch)
    {
        long character_index = actor->character_definition_index;
        character_general_properties *general = character_definition_general_properties_get(character_index);
        character_movement_properties *movement = character_definition_movement_properties_get(character_index);
        if (general != 0 && (general->flags & FLAG(_character_general_flying_bit)) == 0 && movement != 0 && (movement->flags & FLAG(_character_movement_has_flying_mode)) != 0)
            path_mode = 1;
    }
    switch (m_destination_type)
    {
    case _destination_raw_location:
        actor_moving_path_destination_set(raw, &m_raw.point, &m_raw.sector_ref, m_raw_path_destination_tolerance);
        break;
    case _destination_raw_airborne_location:
        path_mode = 1;
        actor_moving_path_destination_set(raw, &m_raw.point, &m_raw.sector_ref, 0.0f);
        break;
    case _destination_firing_position:
    {
        firing_position_definition *firing =
            (firing_position_definition *)firing_position_ref_get_definition(m_firing_position);
        if (firing != 0)
        {
            character_movement_properties *move_props = character_definition_movement_properties_get(actor->character_definition_index);
            c_sector_ref sector = firing->sector_ref;
            if (move_props != 0)
            {
                if (m_flags.test(_destination_air_bit))
                {
                    sector.clear();
                    if ((move_props->flags & FLAG(_character_movement_has_flying_mode)) != 0)
                        path_mode = 1;
                }
                else if (m_flags.test(_destination_perch_bit))
                {
                    if ((move_props->flags & FLAG(_character_movement_perch)) != 0 || (move_props->flags & FLAG(_character_movement_climb)) != 0)
                    {
                        result = true;
                        if ((move_props->flags & FLAG(_character_movement_has_flying_mode)) != 0)
                            path_mode = 1;
                    }
                    else
                        result = false;
                }
            }
            if (result)
                actor_moving_path_destination_set(raw, &firing->position, &sector, 0.0f);
        }
        else
            result = false;
        break;
    }
    case _destination_prop:
    {
        prop_ref_datum *ref = datum_get<prop_ref_datum>(prop_ref_data, m_prop.prop_index);
        prop_state *prop = (prop_state *)prop_state_get(ref);
        prop_find_pathfinding_location(actor_index, m_prop.prop_index);
        c_ai_point3d local_point;
        if (path_mode == 1)
        {
            local_point.m_point = prop->center_of_mass;
            local_point.m_reference_frame = -1;
            local_point.m_bsp_index = -1;
        }
        else
            local_point = prop->pathfinding_point;
        actor_moving_path_destination_set(raw, &local_point, &prop->pathfinding_sector_ref, m_raw_path_destination_tolerance);
        break;
    }
    default:
        // match: 0xdcd80: drops the default edge; without it the r10/r11 assignment of the datum loads (lwz 44h) after the switch swaps
        __assume(0);
        break;
    }
    if (m_destination_action.m_ai_action != _ai_action_none)
    {
        c_ai_point3d entry_point;
        real_vector3d entry_vector;
        c_sector_ref entry_sector;
        if (m_destination_action.get_entry_point(actor_index, &raw->m_point, &raw->m_sector_ref, &entry_point, &entry_vector, &entry_sector))
        {
            raw->m_sector_ref = entry_sector;
            raw->m_alignment = entry_vector;
            raw->m_point = entry_point;
        }
    }
    if (result && path_mode == 0 && raw->m_target_radius == 0.0f && !raw->m_sector_ref.valid())
        result = false;
    if (pathfinding_mode_ref != 0)
        *pathfinding_mode_ref = (e_pathfinding_mode)path_mode;
    return result;
}

// @address 0xdd1f8 ?actor_path_input_new@@YAXJPAUpath_input@@@Z
// match: 0xdd1f8: keeps input in r30 and the actor array base in r29; without it both move up a register (r31/r28)
void actor_path_input_new(long actor_index, path_input *__restrict input)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
    long unit_index = actor->unit_index;
    float radius = movement->pathfinding_radius;
    if (actor->driver || actor_is_giant(actor))
    {
        unit_index = actor_is_giant(actor) ? actor->unit_index : actor->root_vehicle_index;
        const object_datum *object = (const object_datum *)((*object_header_get(unit_index)).datum);
        const character_vehicle_properties *vehicle = character_vehicle_properties_get(actor_index, object->definition_index);
        if (vehicle && vehicle->ai_pathfinding_radius > 0.0f)
            radius = vehicle->ai_pathfinding_radius;
    }
    float danger_cost;
    if (movement->jump_height < 7)
    {
        if (actor->combat_status >= _actor_combat_status_active)
            danger_cost = 1.0f;
        else
            danger_cost = actor_moving_path_input_cautious_cost;
    }
    else
        danger_cost = 0.0f;
    actor_moving_path_input_initialize(input, radius, unit_index, actor->ignorant_of_broken_surfaces, danger_cost);
    if (actor->flying)
    {
        c_ai_point3d point;
        actor_moving_path_input_set_air_point(&point, &actor->position.body_position);
        actor_moving_path_input_set_start(input, &point, g_sector_none);
    }
    else
    {
        actor_find_pathfinding_location(actor_index);
        actor_moving_path_input_set_start(input, &actor->pathfinding_point, &actor->sector_ref);
    }
    input->giant = actor_is_giant(actor);
    input->vehicle = actor->root_vehicle_index != -1;
}



// @address 0x52f6b0 ?actor_test_destination_internal@@YA_NJM@Z
bool actor_test_destination_internal(long actor_index, float destination_tolerance)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    float distance_squared = ai_distance_squared3d(&actor->path.endpoint.m_point, &actor->position.body_position);
    bool result = false;
    if (actor->root_vehicle_index == -1 && actor->destination_orders.m_flags.test(_destination_keep_moving_bit))
    {
        if (actor->path.step_index == actor->path.step_count - 1)
        {
            real_vector3d path_vector;
            real_vector3d destination_vector;
            if (actor->path.step_index - 1 >= 0)
                ai_vector_from_points3d(&actor->path.steps[actor->path.step_index - 1].point, &actor->path.endpoint.m_point, &path_vector);
            else
                ai_vector_from_points3d(&actor->path.start_point, &actor->path.endpoint.m_point, &path_vector);
            ai_vector_from_points3d(&actor->position.body_position, &actor->path.endpoint.m_point, &destination_vector);
            result = actor_move_dot3d(&path_vector, &destination_vector) < 0.0f;
        }
    }
    else if (distance_squared < destination_tolerance * destination_tolerance)
    {
        result = true;
    }
    else
    {
        if (actor->destination_orders.m_flags.test(_destination_keep_moving_bit) && distance_squared < (destination_tolerance + 0.5f) * (destination_tolerance + 0.5f))
        {
            real_vector3d velocity;
            real_vector3d destination_vector;
            ai_vector_from_points3d(&actor->position.body_position, &actor->path.endpoint.m_point, &destination_vector);
            object_get_velocities(actor->unit_index, &velocity, 0);
            if (actor_move_dot3d(&velocity, &destination_vector) < 0.0f)
                result = true;
        }
    }
    return result;
}


// @address 0xc87e8 actor_throttle_vehicle_speed
extern "C" void actor_throttle_vehicle_speed(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool driving = false;
    if (actor->vehicle_driver_type == _actor_vehicle_driver_nondirectional_ground || actor->vehicle_driver_type == _actor_vehicle_driver_directional_ground)
        driving = true;
    float distance_squared;
    real_vector3d direction;
    if (driving && actor_path_find_jump(actor_index, &distance_squared, &direction))
    {
        real_vector3d facing = actor->facing_vector;
        object_datum *vehicle = (object_datum *)(datum_get<object_header_datum>(object_header_data, actor->root_vehicle_index)->datum);
        character_vehicle_properties *properties = character_vehicle_properties_get(actor_index, vehicle->definition_index);
        facing.k = 0.0f;
        normalize3d(&facing);
        float dot = dot_product3d(&facing, &direction);
        if (distance_squared < properties->ai_decel_distance * properties->ai_decel_distance && dot > 0.70710677f)
        {
            if (dot > 0.98f)
                actor_unit_control_boost(actor_index, true);
            return;
        }
    }
    if (actor->destination_orders.m_scripted_speed != 0.0f)
    {
        actor->throttle_vehicle_speed = true;
        actor->throttle_vehicle_desired = actor->destination_orders.m_scripted_speed;
        return;
    }
    if (actor->squad_index != -1 && !actor->carrying_player && driving && actor->throttle_vehicle_speed)
    {
        s_task *task = ::squad_get_task((&((squad_datum *)squad_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor->squad_index)]));
        if (task)
        {
            switch (task->follow_type)
            {
            case _task_follow_lead_player:
                if (!game_team_is_enemy((e_game_team)actor->team_index, _campaign_team_player))
                {
                    float distance = task->follow_radius > 0.0f ? task->follow_radius : 10.0f;
                    if (actor->in_front_distance > distance)
                    {
                        actor->scripted_disallow_movement = true;
                        return;
                    }
                    float slow_distance = distance * 0.5f;
                    if (actor->in_front_distance > slow_distance)
                        actor->throttle_vehicle_desired = (distance - actor->in_front_distance) / slow_distance * 0.4f + 0.6f;
                }
                break;
            case _task_follow_none:
                if (actor->goal_status != _actor_goal_en_route)
                    actor->throttle_vehicle_desired = 0.6f;
                break;
            }
        }
    }
}

// @rdata 0x82022578
static const float actor_moving_rays_zero = 0.0f;
// @rdata 0x8202496c
static const float actor_moving_rays_epsilon = 0.0001f;
static __forceinline float actor_moving_rays_get_zero() { return actor_moving_rays_zero; }

static __forceinline float actor_moving_rays_dot_x(const real_vector2d *a, const real_vector2d *b) { float x = a->i * b->i; return x + a->j * b->j; }

static __forceinline float actor_moving_rays_magnitude_xy(float x, float y) { return sqrtf(x * x + y * y); }


// @address 0x5327f8 ?rays_nearest_distance@@YAMPATreal_point2d@@PATreal_vector2d@@01PA_NPAM3@Z
float rays_nearest_distance(real_point2d *point, real_vector2d *vector, real_point2d *point2, real_vector2d *vector2,
    // match: 0x5327f8: keeps the fr31 save and the order of the opening lfs loads; without it the entry loads reorder and fr31 goes unused
    bool *__restrict collision_course_ref, float *__restrict t0_ref, float *__restrict t1_ref)
{
    float result = 3.402823466e+38f;
    real_vector2d perpendicular = {-vector->j, vector->i};
    real_vector2d delta;
    vector_from_points2d(point, point2, &delta);
    float denominator = actor_moving_rays_dot_x(&perpendicular, vector2);
    *collision_course_ref = true;
    *t0_ref = actor_moving_rays_get_zero();
    *t1_ref = actor_moving_rays_get_zero();
    if (fabs(denominator) > actor_moving_rays_epsilon)
    {
        float t2 = dot_product2d(&delta, &perpendicular) * (-1.0f / denominator);
        t2 = t2 > actor_moving_rays_zero ? t2 : actor_moving_rays_get_zero();
        real_point2d nearest2;
        point_from_line2d(point2, vector2, t2, &nearest2);
        *t1_ref = t2;
        real_vector2d relative;
        vector_from_points2d(point, &nearest2, &relative);
        float t = dot_product2d(vector, &relative);
        *collision_course_ref = t >= actor_moving_rays_get_zero();
        t = t > actor_moving_rays_zero ? t : actor_moving_rays_get_zero();
        real_point2d nearest;
        point_from_line2d(point, vector, t, &nearest);
        *t0_ref = t;
        result = distance2d(&nearest, &nearest2);
    }
    else
    {
        bool same_direction = dot_product2d(vector, vector2) > actor_moving_rays_get_zero();
        bool in_front = dot_product2d(vector, &delta) > actor_moving_rays_get_zero();
        if (same_direction || in_front)
        {
            *collision_course_ref = in_front;
            result = (float)fabs(dot_product2d(&perpendicular, &delta));
        }
        else
        {
            *collision_course_ref = false;
            result = actor_moving_rays_magnitude_xy(delta.i, delta.j);
        }
    }
    return result;
}


// @address 0xd78c0 ?actor_special_movement_new@@YA_NJPAUspecial_movement@@@Z
bool actor_special_movement_new(long actor_index, special_movement *special)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    character_definition *character = TAG_GET('char', character_definition, actor->character_definition_index);
    long style_tag = character->style_reference.index;
    if (style_tag != -1)
    {
        style_definition *style = TAG_GET('styl', style_definition, style_tag);
        if (style == 0)
            special->flags = 0x7ff;
        else if (style->special_movement.count() > 0)
            special->flags = style->special_movement[0] << 1;
        else
            special->flags = 0;
    }
    else
        special->flags = 0x7ff;
    long script_index = actor->first_command_script_index;
    if (script_index != -1)
    {
        command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), script_index);
        if (script->style_index_valid)
        {
            style_definition *command_style = TAG_GET('styl', style_definition, script->style_index);
            if (command_style->special_movement.count() > 0)
                special->flags = command_style->special_movement[0] << 1 & special->flags;
        }
    }
    special->flags |= 0x301;
    character_movement_properties *movement = (character_movement_properties *)character_definition_movement_properties_get(actor->character_definition_index);
    special->jump_infinite = false;
    special->jump_height_flags = 0;
    special->hint_type_flags = 0;
    special->ignore_size = _rigid_body_size_default;
    special->swipable_size = _rigid_body_size_default;
    special->leapable_size_min = _rigid_body_size_default;
    special->leapable_size_max = _rigid_body_size_default;
    if (!actor->driver || actor->unit_index == actor->root_vehicle_index)
    {
        if (movement != 0)
        {
            if ((movement->flags & FLAG(_character_movement_allow_boosted_jump)) != 0)
                special->jump_infinite = true;
            else
            {
                long height = movement->jump_height;
                if (height > 0)
                {
                    if (height > 6)
                        height = 6;
                    special->jump_height_flags = (1 << height) - 1;
                    if (movement->jump_height >= 7)
                        special->jump_infinite = true;
                }
            }
            special->hint_type_flags = movement->movement_hint_flags;
            special->ignore_size = movement->obstacle_ignore_size;
            special->swipable_size = movement->obstacle_smashable_size;
            special->leapable_size_min = movement->obstacle_leap_size_min;
            special->leapable_size_max = movement->obstacle_leap_size_max;
        }
    }
    else
    {
        const object_datum *object = (const object_datum *)((*object_header_get(actor->root_vehicle_index)).datum);
        character_vehicle_properties *properties = character_vehicle_properties_get(actor_index, object->definition_index);
        if (properties != 0)
            special->ignore_size = properties->object_ignore_size;
        special->jump_height_flags = FLAG(_jump_height_down_bit);
    }
    special->recent_obstacles = actor->recent_obstacles;
    return true;
}

static __forceinline void actor_move_halt_orders_construct(c_destination_orders *orders)
{
    memset(&orders->m_destination_action.m_alignment, 0, sizeof(orders->m_destination_action.m_alignment));
    memset(&orders->m_destination_action, 0, sizeof(orders->m_destination_action));
    memset(orders, 0, sizeof(*orders));
}


// @address 0x52fdb0 ?actor_move_halt@@YA_NJ@Z
bool actor_move_halt(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->vehicle_driver_type == _actor_vehicle_driver_directional_flying && (actor->flags & FLAG(_actor_control_moving_bit)))
    {
        c_destination_orders orders;
        actor_move_halt_orders_construct(&orders);
        c_ai_point3d point;
        point.m_point = actor->position.body_position;
        point.m_reference_frame = -1;
        point.m_bsp_index = -1;
        orders.to_air_point(&point);
        orders.m_flags.set(_destination_keep_moving_bit, true);
        return actor_move(actor_index, &orders, 0);
    }
    actor_set_current_firing_position(actor_index, FP_REF_NONE.value);
    actor = datum_get<actor_datum>(actor_data, actor_index);
    actor->path.valid = false;
    actor->path.ignorable_object_index = -1;
    actor->path.ignorable_object_flags.clear();
    actor->path_error_stage = _path_error_stage_none;
    actor->path_error_num_thresholds = 0;
    actor->path_status = _path_status_undefined;
    actor->destination_orders.clear();
    return true;
}


// @address 0x531320 ?actor_moving_jump@@YA_NJPATreal_point3d@@_N@Z
bool actor_moving_jump(long actor_index, real_point3d *target_point, bool force_any_velocity)
{
    c_ai_point3d point;
    point.m_point = *target_point;
    point.m_reference_frame = -1;
    point.m_bsp_index = -1;
    return actor_moving_jump(actor_index, 0, false, 0, &point, g_sector_none, force_any_velocity);
}


// @address 0x532118 ?path_finish@@YAXJ_N@Z
void path_finish(long actor_index, bool allow_attach)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool finished = false;
    c_destination_orders *orders = &actor->destination_orders;
    actor->path.valid = true;
    actor->path_status = _path_status_finished;
    if (!actor->arrived &&
        (orders->m_destination_type == _destination_firing_position || ::firing_position_valid(actor_index, orders->m_firing_position, false)))
    {
        float distance = sqrtf(ai_distance_squared3d(
            &((firing_position_definition *)firing_position_ref_get_definition(
                orders->m_firing_position))->position, &actor->position.body_position));
        if (distance <= ::actor_destination_tolerance(actor_index) + 0.2)
            finished = true;
    }
    if (allow_attach && orders->m_destination_action.m_ai_action != _ai_action_none && orders->m_destination_action.execute(actor_index) == _ai_action_finished)
        finished = true;
    if (finished && orders->m_destination_type == _destination_firing_position)
    {
        const firing_position_ref *reference = &orders->m_firing_position;
        if (!(reference->source_index & 0x8000) || reference->value == FP_REF_CURRENT.value)
            actor->arrived = true;
    }
}

// @address 0x52f858 ?actor_test_destination@@YA_NJ@Z
bool actor_test_destination(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool result = false;
    bool moving = false;
    if (actor->path.valid && actor->path_status == _path_status_executing)
        moving = true;
    if (moving)
    {
        if (actor->path.step_index >= actor->path.step_count)
            result = true;
        else
            result = actor_test_destination_internal(actor_index, ::actor_destination_tolerance(actor_index));
    }
    if (result)
        path_finish(actor_index, true);
    return result;
}

static __forceinline bool actor_advance_path_executing(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool executing = false;
    if (actor->path.valid && actor->path_status == _path_status_executing)
        executing = true;
    return executing;
}


// @address 0xc7a70 ?actor_destination_update@@YAXJ@Z
void actor_destination_update(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->pathfinding_timeslice && !actor->path_refreshed_this_tick) {
        if (actor_advance_path_executing(actor_index) || actor->path_status == _path_status_failed)
            actor_path_refresh(actor_index, false, NULL);
    }
    actor_test_destination(actor_index);
    if (actor_advance_path_executing(actor_index)) {
        path_step_update(actor_index);
        if (actor->current_position_is_goal
            && ai_distance_squared3d(&actor->path.endpoint.m_point, &actor->position.body_position)
                < (::actor_destination_tolerance(actor_index) * 3.0f) * (::actor_destination_tolerance(actor_index) * 3.0f))
            actor->goal_status = _actor_goal_achieved;
    } else {
        actor->path.valid = false;
        actor->flags &= ~FLAG(_actor_control_moving_bit);
    }
}

// @address 0xc7bb8 ?actor_advance_path@@YA_NJ@Z
bool actor_advance_path(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool result = false;
    if (actor_advance_path_executing(actor_index))
    {
        actor_advance_path_state *state = (actor_advance_path_state *)&actor->destination_orders;
        actor_path *path = &state->path;
        path_step_finish(actor_index, path->step_index);
        if (path->step_index < path->step_count - 1)
        {
            path->step_index++;
            path_step_update(actor_index);
            result = true;
        }
        else
        {
            if (actor->path.steps_finish_path)
                path_finish(actor_index, true);
            else
                state->state = 4;
            actor->flags &= ~FLAG(_actor_control_moving_bit);
        }
    }
    return result;
}

static __forceinline bool actor_moving_action_setup_land(c_ai_action *action, const c_ai_point3d *anchor_point)
{
    bool result = false;
    if (anchor_point)
    {
        action->m_ai_action = _ai_action_land;
        action->m_point_valid = true;
        action->m_point = *anchor_point;
        actor_moving_direction_clear(&action->m_alignment);
        result = true;
    }
    return result;
}

static __forceinline void actor_moving_action_setup_posture(c_ai_action *action, const c_ai_point3d *anchor_point, const c_ai_direction *anchor_alignment, long posture_name)
{
    action->m_ai_action = _ai_action_posture;
    action->m_point_valid = true;
    action->m_point = *anchor_point;
    action->m_alignment = *anchor_alignment;
    action->m_posture_name = posture_name;
}

// @address 0x52f3a0 ?land@c_destination_orders@@QAA_NJ@Z
bool c_destination_orders::land(long actor_index)
{
    bool result = false;
    if (m_destination_type != _destination_none)
    {
        m_destination_action.m_ai_action = _ai_action_none;
        c_path_destination destination;
        if (to_raw(actor_index, &destination, 0))
        {
            actor_moving_action_setup_land(&m_destination_action, &destination.m_point);
            m_flags.set(_destination_action_valid_bit, true);
            result = true;
        }
    }
    return result;
}

static __forceinline bool actor_moving_action_valid(const c_ai_action *action)
{
    return action->m_ai_action != _ai_action_none;
}

static __forceinline void action_interrupt_inline(long object_index, e_action action)
{
    c_motor_task *task = motor_task_find_by_action(object_index, action);
    if (task)
        motor_system_interrupted(object_index, task, true);
}
// @address 0x52fa10 ?actor_movement_update_posing@@YAXJ@Z
void actor_movement_update_posing(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool posing = false;
    bool in_pose = false;
    character_idle_properties *idle = character_definition_idle_multi_properties_get(actor_index);
    if (!actor->swarm && idle) {
        long flags = actor->flags;
        if (flags & FLAG(_actor_control_allow_poses_bit)) {
            int mode, state;
            if (::motor_animation_get_mode_and_state(actor->unit_index, (long *)(&mode), (long *)(&state)))
                in_pose = state == _string_id_global__posing;
        }
        if (actor->first_command_script_index != -1)
            posing = false;
        else if (actor->combat_status >= _actor_combat_status_certain ||
            (actor->output_movement_type == _actor_movement_type_combat && unit_animation_weapon_raised(actor->unit_index) && !motor_animation_busy(actor->unit_index)))
            posing = false;
        else if (actor->output_movement_type == _actor_movement_type_asleep)
            posing = false;
        else if (!in_pose && motor_animation_busy(actor->unit_index))
            posing = false;
        else if (actor_moving_action_valid(&actor->actions))
            posing = false;
        else if (!in_pose && actor->glance_timer > 0)
            posing = false;
        else if (actor->moving_crouch || actor->stationary_crouch)
            posing = false;
        else {
            bool moving = (flags & FLAG(_actor_control_moving_bit)) || (flags & FLAG(_actor_control_intend_to_move_bit));
            bool can_pose;
            if (actor->combat_status <= _actor_combat_status_idle)
                can_pose = in_pose || !moving;
            else
                can_pose = !moving;
            posing = actor->allow_poses & can_pose;
        }
        if (in_pose && !posing) {
            action_interrupt_inline(actor->unit_index, _action_ai_impulse);
        } else if (!(flags & FLAG(_actor_control_allow_poses_bit)) && posing) {
            actor->pose_timer = game_seconds_to_ticks_round(
                _real_random_range(TLS_RANDOM_SEED, NULL, NULL, 0, idle->min_pose_delay_time, idle->max_pose_delay_time));
        }
        if (posing && !in_pose) {
            if (--actor->pose_timer <= 0) {
                float seconds = _real_random_range(TLS_RANDOM_SEED, NULL, NULL, 0, idle->min_pose_delay_time, idle->max_pose_delay_time);
                ::actor_impulse_submit(actor_index, _string_id_global__posing, 1, NULL);
                actor->pose_timer = game_seconds_to_ticks_round(seconds);
            }
        }
    }
    if (posing)
        actor->flags |= FLAG(_actor_control_allow_poses_bit);
    else
        actor->flags &= ~FLAG(_actor_control_allow_poses_bit);
}


static __forceinline void moving_prop_ref_iterator_new(moving_prop_ref_iterator *iterator, long actor_index)
{
    actor_datum *actor = (actor_datum *)(actor_data->data + (unsigned short)actor_index * 2700);
    iterator->next_index = actor->first_prop_ref_index;
}
static __forceinline prop_ref_datum *moving_prop_ref_iterator_next(moving_prop_ref_iterator *iterator)
{
    prop_ref_datum *result = 0;
    if (iterator->next_index != -1)
    {
        result = datum_get<prop_ref_datum>(prop_ref_data, iterator->next_index);
        iterator->next_index = result->actor_next_prop_ref_index;
    }
    return result;
}

// @address 0xc8a58 actor_player_update_combat_movement
extern "C" void actor_player_update_combat_movement(long actor_index)
{
    long actor_offset = (unsigned short)actor_index * 2700;
    long game_mode = game_globals->options.game_mode;
    bool enemy_team = true;
    actor_datum *actor = (actor_datum *)(actor_data->data + actor_offset);
    long team = actor->team_index;
    if (game_mode == _game_mode_multiplayer)
    {
        enemy_team = game_engine_team_is_enemy((e_game_team)team, _campaign_team_player);
    }
    else if (team == _campaign_team_player)
    {
        enemy_team = false;
    }
    else if (team != -1 && game_mode == _game_mode_campaign && (unsigned int)team <= 15)
    {
        int bit = (team << 4) + 1;
        enemy_team = (tls_game_allegiance_globals()->friendly_bitvector[bit >> 5] & (1 << (bit & 31))) == 0;
    }
    if (enemy_team == 0 && actor->unit_index != -1 && mover_get_motor_program(actor->unit_index) == _motor_program_biped_ground && actor->root_vehicle_index == -1 &&
        actor->disallow_combat_crouch == 0 && actor->berserk == 0 && actor->first_command_script_index == -1)
    {
        bool player_visible = false;
                            if (actor->combat_status > _actor_combat_status_definite)
                            {
                                moving_prop_ref_iterator iterator;
                                moving_prop_ref_iterator_new(&iterator, actor_index);
                                prop_ref_datum *prop_ref;
                                while ((prop_ref = moving_prop_ref_iterator_next(&iterator)) != 0)
                                {
                                    prop_datum *prop = datum_get<prop_datum>(prop_data, prop_ref->prop_index);
                                    prop_state *state = prop_state_get(prop_ref);
                                    if (prop->enemy != 0)
                                        continue;
                                    if (prop->player == 0)
                                        continue;
                                    if (state->vehicle_index != -1)
                                        continue;
                                    if (state->dead)
                                        continue;
                                    long target_object = prop->object_index;
                                    unit_datum *target = (unit_datum *)object_get(target_object);
                                    long player_index = target->unit.player_index;
                                    if (player_index == -1 || target->object.parent_object_index != -1)
                                        continue;
                                    ai_player_state *player_state = ai_player_state_get(player_index);
                                    if (!player_state)
                                        continue;
                                    real_vector3d reset;
                                    if (!actor_player_is_attacking(target_object, &reset))
                                        continue;
                                    real_vector3d zero = { 0.0f, 0.0f, 0.0f };
                                    actor_camera_data camera;
                                    unit_get_camera_position(target_object, &camera.position);
                                    if (actor_perception_aiming_vector_test_blockage(&camera.position, &reset,
                                            &actor->position.body_position, actor->unit_index, &zero, 0) < _actor_aiming_occluded)
                                        continue;
                                    player_visible = true;
                                    actor->crouch_blocking_player_line_of_fire = 1;
                                }
                            }

        if (player_visible == 0)
        {
            if (actor->crouch_timer > 0)
            {
                actor->crouch_timer--;
                return;
            }
        }
        else
        {
            actor->crouch_timer = (short)game_seconds_to_ticks_round(1.5f);
            return;
        }
    }
    else
    {
        actor->moving_into_player_line_of_fire_timer = 0;
        actor->crouch_timer = 0;
    }
    actor->moving_into_player_line_of_fire = 0;
    actor->crouch_blocking_player_line_of_fire = 0;
}

struct character_weapon_properties;

// @address 0xc80f0 ?actor_move_update@@YAXJ@Z
void actor_move_update(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    short iteration = 0;
    long result = _movement_failed;
    actor_look_affect_movement(actor_index);
    actor->flags = (actor->flags & ~(FLAG(_actor_control_free_facing_vector_bit) | FLAG(_actor_control_face_exactly_bit))) | (_rotl(1, 9) & 0x600);
    actor->desired_facing_vector = actor->facing_vector;
    if ((actor->flags & FLAG(_actor_control_persistent_movement_override_valid_bit)) != 0)
    {
        union { real_point3d point; real_vector3d vector; } movement;
        if (actor_persistent_override_get_movement(actor_index, &movement.vector))
        {
            actor->override_movement_direction = 1;
            actor->override_movement_direction_vector_as_point = movement.point;
        }
    }
    if (actor->override_movement_direction != 0)
    {
        actor->flags = (actor->flags & ~(FLAG(_actor_control_moving_bit) | FLAG(_actor_control_free_facing_vector_bit))) | FLAG(_actor_control_moving_bit);
        actor->moving_towards_vector = actor->override_movement_direction_vector;
    }
    short timer = actor->move_freeze_ticks;
    if (timer > 0)
    {
        actor->scripted_disallow_movement = 1;
        actor->move_freeze_ticks = timer - 1;
    }
    if (actor->root_vehicle_index != -1 && actor->driver != 0)
        actor_throttle_vehicle_speed(actor_index);
    if (actor->scripted_disallow_movement != 0)
        actor->flags &= ~FLAG(_actor_control_moving_bit);
    else
    {
        long weapon_index = actor_get_weapon(actor_index);
        if (weapon_index != -1)
        {
            object_datum *weapon = (object_datum *)(datum_get<object_header_datum>(object_header_data, weapon_index)->datum);
            character_weapon_properties *properties = character_weapon_properties_get(
                datum_get<actor_datum>(actor_data, actor_index)->character_definition_index, weapon->definition_index);
            if (properties != 0 && (properties->flags & FLAG(_character_weapon_burst_inhibits_movement_bit)) != 0 && actor->fire_state == _actor_fire_state_bursting)
                actor->flags &= ~FLAG(_actor_control_moving_bit);
        }
    }
    if (actor->deceleration_object_index != -1)
    {
        short remaining = (short)(actor->deceleration_ticks - 1);
        actor->deceleration_ticks = remaining;
        if (remaining <= 0)
        {
            actor->deceleration_ticks = 0;
            actor->deceleration_object_index = -1;
        }
    }
    long flags = actor->flags;
    if ((flags & FLAG(_actor_control_moving_bit)) != 0 || (flags & FLAG(_actor_control_intend_to_move_bit)) != 0)
        actor->flags = flags | FLAG(_actor_control_intend_to_move_bit);
    actor_player_update_combat_movement(actor_index);
    do
    {
        switch (actor->vehicle_driver_type)
        {
        case _actor_vehicle_driver_directional_ground:
            result = actor_move_calculate_directional_ground_movement(
                actor_index, actor->root_vehicle_index, &actor->moving_towards_vector, &actor->desired_facing_vector, &actor->output_throttle, iteration);
            break;
        case _actor_vehicle_driver_directional_flying:
            result = actor_move_calculate_directional_flying_movement(
                actor_index, actor->root_vehicle_index, &actor->moving_towards_vector, &actor->desired_facing_vector, &actor->output_throttle, iteration);
            break;
        case _actor_vehicle_driver_nondirectional_flying:
            result = actor_move_calculate_nondirectional_flying_movement(
                actor_index, actor->root_vehicle_index, &actor->moving_towards_vector, &actor->desired_facing_vector, &actor->output_throttle, iteration);
            break;
        case _actor_vehicle_driver_nondirectional_ground:
            result = actor_move_calculate_nondirectional_ground_movement(
                actor_index, actor->root_vehicle_index, &actor->moving_towards_vector, &actor->desired_facing_vector, &actor->output_throttle, iteration);
            break;
        case _actor_vehicle_driver_none:
        {
            long unit_index = actor->unit_index;
            if (actor->flying != 0)
                result = actor_move_calculate_nondirectional_flying_movement(
                    actor_index, unit_index, &actor->moving_towards_vector, &actor->desired_facing_vector, &actor->output_throttle, iteration);
            else
            {
                unit_datum *unit = (unit_datum *)(datum_get<object_header_datum>(object_header_data, unit_index)->datum);
                signed char object_type = unit->object.type;
                if (object_type == _object_type_biped)
                {
                    long motor_mode = *(long *)((char *)unit + unit->unit.motor_state_offset);
                    switch (motor_mode)
                    {
                    case 3:
                        break;
                    case 4:
                        result = actor_move_calculate_nondirectional_flying_movement(
                            actor_index, unit_index, &actor->moving_towards_vector, &actor->desired_facing_vector, &actor->output_throttle, iteration);
                        break;
                    case 5:
                        result = actor_move_calculate_climbing_movement(actor_index, &actor->moving_towards_vector, &actor->desired_facing_vector, &actor->output_throttle, iteration);
                        break;
                    default:
                        result = actor_move_calculate_ground_movement(actor_index, &actor->moving_towards_vector, &actor->desired_facing_vector, &actor->output_throttle, iteration);
                        break;
                    }
                }
                else if (object_type == _object_type_giant)
                    result = actor_move_calculate_giant_scarab_movement(
                        actor_index, unit_index, &actor->moving_towards_vector, &actor->desired_facing_vector, &actor->output_throttle, iteration);
            }
            break;
        }
        case _actor_vehicle_driver_unknown:
        default:
            actor->flags &= ~FLAG(_actor_control_moving_bit);
            result = _movement_failed;
            break;
        }
        iteration++;
    } while (actor->override_movement_direction == 0 && result == _movement_complete && actor_advance_path(actor_index));
    if (result == _movement_complete)
        actor->flags &= ~FLAG(_actor_control_moving_bit);
    if ((actor->flags & FLAG(_actor_control_moving_bit)) != 0 && result != _movement_failed)
    {
        real_vector3d delta;
        if (magnitude_squared3d(vector_from_points3d(&actor->position.body_position, &actor->stuck_point, &delta)) < 0.0009f)
            actor->stuck_ticks++;
        else
        {
            actor->stuck_ticks = 0;
            actor->stuck_point = actor->position.body_position;
        }
        if (((game_time_globals_definition *)TLS_GAME_TIME_GLOBALS)->tick_length * (float)actor->stuck_ticks > 2.0f)
        {
            bool executing = false;
            actor->flags |= FLAG(_actor_control_stuck_bit);
            actor_datum *path_actor = datum_get<actor_datum>(actor_data, actor_index);
            if (path_actor->path.valid != 0 && path_actor->path_status == _path_status_executing)
                executing = true;
            if (executing)
            {
                short path_timer = (short)(actor->path_error_stage + 1);
                actor->path_error_stage = path_timer;
                if (path_timer > 32)
                    actor->path_error_stage = _path_error_stage_none;
                actor->stuck_ticks = 0;
            }
        }
    }
    else
    {
        actor->flags &= ~FLAG(_actor_control_stuck_bit);
        actor->stuck_point = actor->position.body_position;
        actor->stuck_ticks = 0;
    }
    if ((actor->flags & FLAG(_actor_control_moving_bit)) != 0 || result != _movement_ongoing)
        actor->flags &= ~FLAG(_actor_control_intend_to_move_bit);
    if ((actor->flags & FLAG(_actor_control_moving_bit)) != 0)
        actor->flags &= ~FLAG(_actor_control_free_facing_vector_bit);
    character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
    bool crouch = false;
    if ((movement == 0 || (movement->flags & FLAG(_character_movement_disallow_crouch)) == 0) && actor->passenger == 0)
    {
        if (actor_move_update_actor_get(actor_index)->path.valid != 0 && (actor->flags & FLAG(_actor_control_moving_bit)) != 0)
            crouch = actor->moving_crouch;
        else
            crouch = actor->stationary_crouch;
    }
    actor_unit_control_crouch(actor_index, crouch);
    actor_movement_update_posing(actor_index);
}

static long actor_select_combat_movement_type(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    long movement = _actor_movement_type_combat;
    if (actor->protecting > 0)
        movement = _actor_movement_type_protected;
    else if (actor->armored)
        movement = _actor_movement_type_armored;
    return movement;
}

// @address 0xd7700 ?actor_get_movement_type@@YAJJ@Z
long actor_get_movement_type(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    long movement;
    long stored_movement_type = actor->override_movement_type;
    if (stored_movement_type != -1)
        movement = stored_movement_type;
    else
    {
        movement = _actor_movement_type_combat;
        if (actor->flaming)
            movement = _actor_movement_type_flaming;
        else if (actor->panicked)
            movement = _actor_movement_type_panic;
        else
        {
            if (actor->berserk && (actor->output_movement_type == _actor_movement_type_berserk || actor_test_movement_type(actor_index, _actor_movement_type_berserk)))
                movement = _actor_movement_type_berserk;
            else
            {
                switch (actor->state_mode)
                {
                case _actor_mode_asleep:
                case _actor_mode_alert:
                    if (actor->stowed)
                    {
                        movement = _actor_movement_type_alert;
                        break;
                    }
                case _actor_mode_combat:
                    movement = actor_select_combat_movement_type(actor_index);
                    break;
                case _actor_mode_retreat:
                    movement = _actor_movement_type_panic;
                    break;
                default:
                    break;
                }
            }
        }
    }
    if (movement == _actor_movement_type_asleep)
        actor->not_sleeping_ticks = 0;
    else if (movement != _actor_movement_type_panic)
        return movement;
    else if ((actor->flags & FLAG(_actor_control_moving_bit)) == 0 &&
        (game_globals->options.game_mode != _game_mode_campaign || (actor->team_index != _campaign_team_player && game_team_is_enemy((e_game_team)actor->team_index, _campaign_team_player))))
        movement = _actor_movement_type_combat;
    return movement;
}


// @address 0xda818 ?steering_control2d@@YA_NJJPBTreal_vector3d@@MMMMPAMPAT1@@Z
bool steering_control2d(long actor_index, long unit_index, const real_vector3d *current_facing_vector, float yaw_angle, float angle_bonus, float urgency,
    float last_yaw_angle, float *yaw_out, real_vector3d *facing_vector_out)
{
    const object_datum *object = (const object_datum *)((*object_header_get(unit_index)).datum);
    const character_vehicle_properties *properties = (const character_vehicle_properties *)character_vehicle_properties_get(
        actor_index, object->definition_index);
    bool result = false;
    float maximum;
    float difference;
    float limit;
    yaw_angle += angle_bonus;
    if (properties->ai_oversteer_scale > 0.0f)
        yaw_angle *= properties->ai_oversteer_scale;
    if (properties->ai_max_steering_trigger_angle > 0.0f)
        maximum = 0.017453292f * properties->ai_max_steering_trigger_angle;
    else
        maximum = 1.5707964f;
    if (urgency > 0.0f)
        maximum *= urgency;
    yaw_angle = PIN(yaw_angle, -maximum, maximum);
    difference = yaw_angle - last_yaw_angle;
    if (properties->ai_max_angle_delta > 0.0f)
    {
        if (difference * last_yaw_angle >= 0.0f && urgency > 0.0f)
            limit = properties->ai_max_angle_delta * urgency * 0.017453292f;
        else
            limit = 0.017453292f * properties->ai_max_angle_delta;
    }
    else
        limit = 6.2831855f;
    difference = PIN(difference, -limit, limit);
    yaw_angle = difference + last_yaw_angle;
    *facing_vector_out = *current_facing_vector;
    facing_vector_out->k = 0.0f;
    if (normalize3d(facing_vector_out) != 0.0f)
    {
        float cosine = (float)cos(yaw_angle);
        float sine = (float)sin(yaw_angle);
        rotate_vector_about_axis(facing_vector_out, &k_real_math_identity_matrix_storage.up, sine, cosine);
        *yaw_out = yaw_angle;
        result = true;
    }
    return result;
}

static __forceinline void actor_moving_direction_set_vector(c_ai_direction *direction, const real_vector3d *vector)
{
    memset(direction, 0, sizeof(*direction));
    direction->m_type = _ai_direction_vector;
    memcpy(&direction->m_ai_point.m_point, vector, sizeof(direction->m_ai_point.m_point));
}

static __forceinline void actor_moving_action_setup_corner(c_ai_action *action, const c_ai_point3d *anchor_point, const c_ai_direction *anchor_alignment, short corner_type, bool corner_open)
{
    action->m_ai_action = _ai_action_corner;
    action->m_point_valid = true;
    action->m_point = *anchor_point;
    action->m_alignment = *anchor_alignment;
    action->m_corner.m_corner_type = corner_type;
    action->m_corner.m_open = corner_open;
}

// @address 0x52f0d0 ?corner@c_destination_orders@@QAA_NJPBVc_ai_point3d@@PATreal_vector3d@@F_N@Z
bool c_destination_orders::corner(long actor_index, const c_ai_point3d *anchor_point, real_vector3d *anchor_alignment, short corner_type, bool open)
{
    bool result = false;
    if (m_destination_type != _destination_none)
    {
        m_destination_action.m_ai_action = _ai_action_none;
        c_path_destination destination;
        if (to_raw(actor_index, &destination, 0) && anchor_point->m_reference_frame == destination.m_point.m_reference_frame)
        {
            c_ai_point3d entry;
            c_sector_ref entry_sector;
            if (runtime_cornering_get_entry(actor_index, &destination.m_point, destination.m_sector_ref, anchor_point, anchor_alignment, corner_type, open, &entry, &entry_sector))
            {
                c_ai_direction direction;
                actor_moving_direction_set_vector(&direction, anchor_alignment);
                actor_moving_action_setup_corner(&m_destination_action, anchor_point, &direction, corner_type, open);
                m_flags.set(_destination_action_valid_bit, true);
                result = true;
            }
        }
    }
    return result;
}

// @address 0x52f228 ?posture@c_destination_orders@@QAA_NJPBVc_ai_point3d@@PATreal_vector3d@@J@Z
bool c_destination_orders::posture(long actor_index, const c_ai_point3d *anchor_point, real_vector3d *anchor_alignment, long posture_name)
{
    bool result = false;
    if (m_destination_type != _destination_none)
    {
        m_destination_action.m_ai_action = _ai_action_none;
        c_path_destination destination;
        real_matrix4x3 matrix;
        if (to_raw(actor_index, &destination, 0) && anchor_point->m_reference_frame == destination.m_point.m_reference_frame)
        {
            bool entry = false;
            if (actor_index == -1 ||
                ai_hint_find_root_entry_matrix(
                    datum_get<actor_datum>(actor_data, actor_index)->unit_index, posture_name, _string_id_global__enter, &anchor_point->m_point, anchor_alignment, &matrix))
                entry = true;
            if (entry)
            {
                c_ai_direction direction;
                memset(&direction, 0, sizeof(direction));
                direction.m_type = _ai_direction_vector;
                memcpy(&direction.m_ai_point.m_point, anchor_alignment, sizeof(direction.m_ai_point.m_point));
                actor_moving_action_setup_posture(&m_destination_action, anchor_point, &direction, posture_name);
                m_flags.set(_destination_action_valid_bit, true);
                result = true;
            }
        }
    }
    return result;
}


// @address 0x12ea78 ?actor_move@@YA_NJPAVc_destination_orders@@PAUpath_state@@@Z
bool actor_move(long actor_index, c_destination_orders *orders, path_state *cached_path_state)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool changed = false;
    if (!actor->destination_orders.equals(actor_index, orders))
    {
        actor_datum *reset = datum_get<actor_datum>(actor_data, actor_index);
        reset->path.valid = false;
        reset->path.ignorable_object_index = -1;
        reset->path.ignorable_object_flags.clear();
        reset->path_error_stage = _path_error_stage_none;
        reset->path_error_num_thresholds = 0;
        reset->path_status = _path_status_undefined;
        reset->destination_orders.clear();
        if (cached_path_state)
        {
            actor->path_error_info = cached_path_state->error_info;
        }
        if (actor->flying)
            actor->flying_turn_movement_mode = _movement_mode_none;
        long motor_program = mover_get_motor_program(actor->unit_index);
        if ((motor_program == _motor_program_biped_flying || motor_program == _motor_program_biped_perch) && orders->ground_destination())
            orders->land(actor_index);
        memcpy(&actor->destination_orders, orders, sizeof(actor->destination_orders));
        changed = true;
    }
    else if (actor->path_error_stage > _path_error_stage_none)
    {
        cached_path_state = 0;
    }
    actor->anchor_valid = false;
    actor->anchor_point = *global_origin3d;
    return actor_path_refresh(actor_index, changed, cached_path_state);
}

static __forceinline void actor_moving_deceleration_copy_position(const real_point3d *in, real_point3d *out)
{
    *out = *in;
}
static __forceinline const s_data_array &actor_moving_deceleration_actor_array()
{
    return *actor_data;
}
static __forceinline actor_datum *actor_moving_deceleration_actor_get_absolute(long absolute_index)
{
    return &((actor_datum *)actor_moving_deceleration_actor_array().data)[absolute_index];
}
static __forceinline unit_datum *actor_moving_deceleration_object_get(long index)
{
    return (unit_datum *)(*object_header_get(index)).datum;
}
static __forceinline void actor_moving_deceleration_body_position(long index, real_point3d *position)
{
    if (index != -1)
    {
        c_havok_component *component = datum_get<c_havok_component>(g_havok_component_data, index);
        if (component->get_rigid_body_count() > 0)
        {
            component->get_rigid_body_position(0, position);
        }
    }
}
static __forceinline const real_point3d *actor_moving_deceleration_get_position(const unit_datum *object) { return &object->object.bounding_sphere_center; }
// @address 0xcb510 ?deceleration_obstacle_attenuation@@YAMJJMMMMPBTreal_vector2d@@PATreal_point3d@@PAMPAW4e_deceleration_obstacle_results@@@Z
float deceleration_obstacle_attenuation(long actor_index, long unit_index, float pathfinding_radius, float deceleration_distance,
    float normalized_speed, float buffer_distance, const real_vector2d *desired_movement_direction, real_point3d *obstacle_position_out,
    float *obstacle_radius_out, e_deceleration_obstacle_results *explanation)
{
    long actor_slot = actor_index & 0xffff;
    actor_datum *actor = actor_moving_deceleration_actor_get_absolute(actor_slot);
    unit_datum *object = actor_moving_deceleration_object_get(unit_index);
    const float one = 1.0f;
    float attenuation = one;
    if (actor->deceleration_object_index != -1)
    {
        long obstacle_index = actor->deceleration_object_index;
        unit_datum *obstacle = actor_moving_deceleration_object_get(obstacle_index);
        real_point3d position = *actor_moving_deceleration_get_position(object);
        real_point3d obstacle_position = *actor_moving_deceleration_get_position(obstacle);
        float obstacle_radius = obstacle->object.bounding_sphere_radius;
        long other_actor_index = -1;
        bool compatible = true;
        long object_type = object->object.object_identifier.get_type();
        long obstacle_type = obstacle->object.object_identifier.get_type();
        if (((1 << object_type) & _object_mask_biped) && ((1 << obstacle_type) & _object_mask_biped))
        {
            const biped_definition *definition = TAG_GET('bipd', const biped_definition, obstacle->object.definition_index);
            obstacle_radius = definition->physics.collision_radius;
            other_actor_index = obstacle->unit.actor_index;
            actor_moving_deceleration_body_position(object->object.havok_component_index, &position);
            actor_moving_deceleration_body_position(obstacle->object.havok_component_index, &obstacle_position);
        }
        else if (((1 << object_type) & _object_mask_vehicle) && ((1 << obstacle_type) & _object_mask_vehicle))
        {
            if (obstacle->unit.motion_control_unit_index != -1)
                other_actor_index = actor_moving_deceleration_object_get(obstacle->unit.motion_control_unit_index)->unit.actor_index;
        }
        else
            compatible = false;
        if (!compatible)
            attenuation = one;
        else
        {
        float combined_radius = obstacle_radius + pathfinding_radius;
        float distance = distance2d(&obstacle_position.xy, &position.xy) - combined_radius;
        if (distance <= 0.0f)
            distance = 0.0f;
        if (distance < deceleration_distance)
        {
            bool avoid = true;
            bool obstacle_follows = false;
            bool actor_follows = false;
            {
                real_vector3d velocity;
                object_get_velocities(unit_index, &velocity, 0);
            }
            {
                real_vector3d velocity;
                object_get_velocities(obstacle_index, &velocity, 0);
            }
            if (other_actor_index != -1)
            {
                real_vector2d movement = *desired_movement_direction;
                real_vector2d obstacle_movement = actor_moving_deceleration_movement_actor_get(other_actor_index)->moving_towards_vector.xy;
                if (normalize2d(&movement) > 0.0f && normalize2d(&obstacle_movement) > 0.0f)
                {
                    float along, obstacle_along;
                    float nearest = rays_nearest_distance(&position.xy, &movement, &obstacle_position.xy,
                        &obstacle_movement, &avoid, &along, &obstacle_along);
                    if (avoid)
                    {
                        if (nearest > combined_radius * 0.5f)
                            avoid = false;
                        else
                        {
                            obstacle_follows = obstacle_along - along > 0.15f;
                            actor_follows = along - obstacle_along > 0.15f;
                        }
                    }
                }
            }
            if (avoid && other_actor_index != -1 && datum_get<actor_datum>(actor_data, other_actor_index)->deceleration_object_index == unit_index)
            {
                if (obstacle_follows)
                    avoid = false;
                else if (!actor_follows)
                {
                    short other_rank = actor_get_rank(other_actor_index);
                    short rank = actor_get_rank(actor_index);
                    if (rank > other_rank || actor_slot < (other_actor_index & 0xffff))
                        avoid = false;
                }
            }
            if (avoid)
            {
                float actor_velocity = dot_product2d(&object->object.translational_velocity.xy, desired_movement_direction);
                float obstacle_velocity = dot_product2d(desired_movement_direction, &obstacle->object.translational_velocity.xy);
                float relative_velocity = actor_velocity - obstacle_velocity;
                if (relative_velocity > 0.0f && deceleration_distance > 0.0f && normalized_speed > 0.0f)
                {
                    float proximity = (deceleration_distance - distance) / deceleration_distance;
                    proximity = PIN(proximity, 0.0f, one);
                    attenuation = (float)pow(one - proximity, relative_velocity / normalized_speed);
                }
                if (distance < buffer_distance)
                {
                    float stop_attenuation = one - (buffer_distance - distance) / buffer_distance;
                    if (attenuation > stop_attenuation)
                        attenuation = stop_attenuation;
                }
            }
        }
        }
    }
    return attenuation;
}



static __forceinline object_datum *actor_moving_vehicle_object_get(long object_index)
{
    return (object_datum *)((*object_header_get(object_index)).datum);
}

// @address 0xcb1a0 ?actor_moving_vehicle_desired_speed@@YAMJJPBTreal_point2d@@PBTreal_vector2d@@111M_N@Z
float actor_moving_vehicle_desired_speed(long actor_index, long unit_index, const real_point2d *position, const real_vector2d *desired_movement_direction,
    const real_vector2d *desired_facing_vector, const real_vector2d *current_facing_vector, const real_vector2d *next_step_direction, float distance, bool nondirectional)
{
    real_vector2d velocity;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    object_datum *object = actor_moving_vehicle_object_get(unit_index);
    character_vehicle_properties *vehicle = character_vehicle_properties_get(actor_index, object->definition_index);
    actor_path *path = &actor->path;
    float direction_attenuation = 1.0f;
    float turn_attenuation = 1.0f;
    float velocity_attenuation = 1.0f;
    float obstacle_attenuation = 1.0f;
    float throttle = 1.0f;
    float goal_attenuation = 1.0f;
    if (actor->throttle_vehicle_speed)
    {
        float scale = actor->throttle_vehicle_desired;
        if (scale != 0.0f)
            throttle = scale;
    }
    if (!nondirectional)
    {
        float direction_factor = vehicle->ai_min_throttle_scale_direction;
        float alignment = dot_product2d(desired_facing_vector, current_facing_vector);
        if (!(alignment > 0.0f))
            alignment = 0.0f;
        direction_attenuation = (1.0f - direction_factor) * alignment + direction_factor;
        if (object->type == _object_type_vehicle)
        {
            velocity = object->translational_velocity.xy;
            normalize2d(&velocity);
            velocity_attenuation = (dot_product2d(&velocity, current_facing_vector) + 2.0f) / 3.0f;
        }
    }
    float boost = vehicle->ai_decel_distance;
    if (next_step_direction)
    {
        float limit = boost * 2.0f;
        if (distance < limit)
        {
            float turn_factor = vehicle->ai_min_throttle_scale_turn;
            float raw_cosine = dot_product2d(current_facing_vector, next_step_direction);
            float cosine = (float)PIN(raw_cosine, -1.0, 1.0);
            float angle = arccosine(cosine) * 0.31830987f;
            if (!(angle <= 1.0f))
                angle = 1.0f;
            float blend_input = 1.0f - angle;
            float blend = (1.0f - turn_factor) * blend_input * blend_input + turn_factor;
            turn_attenuation = (1.0f - blend) * (distance * distance) / (limit * limit) + blend;
        }
    }
    bool path_executing = actor_moving_step_vector_path_executing(actor_index);
    if (path_executing)
    {
        if ((_rotl(actor->destination_orders.m_flags.m_storage, 32 - _destination_keep_moving_bit) & 1) == 0)
        {
            float distance_to_goal = distance2d(position, &path->endpoint.m_point.m_point.xy);
            if (!(distance_to_goal >= boost))
            {
                float goal_base = vehicle->ai_min_throttle_scale_goal;
                goal_attenuation = (1.0f - goal_base) / boost * distance_to_goal + goal_base;
            }
        }
        else
        {
            float actor_goal = actor->destination_orders.m_scripted_goal_throttle;
            if (actor_goal != 0.0f)
            {
                real_vector2d delta;
                vector_from_points2d(position, &path->endpoint.m_point.m_point.xy, &delta);
                float distance_to_goal = sqrtf(delta.j * delta.j + delta.i * delta.i);
                if (!(distance_to_goal >= boost))
                {
                    float scaled_goal = actor_goal / throttle;
                    goal_attenuation = (1.0f - scaled_goal) / boost * distance_to_goal + scaled_goal;
                }
            }
        }
    }
    bool obstacle_checking = actor_moving_step_vector_path_executing(actor_index);
    if (obstacle_checking)
    {
        obstacle_attenuation = deceleration_obstacle_attenuation(actor_index, unit_index, vehicle->ai_pathfinding_radius,
            vehicle->ai_decel_distance, 2.0f, 2.0f, desired_movement_direction, NULL, NULL, NULL);
    }
    float desired_speed = direction_attenuation > (turn_attenuation > goal_attenuation ? goal_attenuation : turn_attenuation)
        ? (turn_attenuation > goal_attenuation ? goal_attenuation : turn_attenuation) : direction_attenuation;
    desired_speed = desired_speed > obstacle_attenuation ? obstacle_attenuation : desired_speed;
    desired_speed *= velocity_attenuation;
    desired_speed *= throttle;
    return desired_speed;
}

// @address 0x530588 actor_aim_jump
#if !defined(_XBOX) || defined(__clang__)
extern "C" bool actor_aim_jump(long actor_index, long object_index, unsigned char flag, float, real_vector3d *out_vector)
#else
extern "C" int actor_aim_jump(long actor_index, long object_index, unsigned char flag, long, real_vector3d *out_vector)
#endif
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->root_vehicle_index == -1 && TEST_BIT(actor->flags, _actor_control_jumping_targeted_bit))
    {
        long prop_ref_index = actor->jump_target_pref_index;
        if (prop_ref_index != -1 && flag)
        {
            if (TEST_BIT(1 << (*object_header_get(object_index)).type, _object_type_biped))
            {
                character_charge_properties *charge = character_definition_charge_multi_properties_get(actor_index);
                if (charge != 0)
                {
                    prop_ref_datum *prop_ref = (prop_ref_datum *)datum_try_and_get((const s_data_array *)prop_ref_data, prop_ref_index);
                    if (prop_ref != 0)
                    {
                        prop_state *prop = (prop_state *)prop_state_get(prop_ref);
                        float time_scale = actor->jump_target_horizontal_vel;
                        float speed = charge->melee_leap_ideal_velocity;
                        float one;
                        real_vector3d dir;
                        float out_f4;
                        float out_f0;
                        real_point3d target;
                        float flight_time;
                        real_vector3d launch;
                        float minimum_speed;
                        target = prop->body_position;
                        float zero = 0.0f;
                        flight_time = 2.0f;
                        if (time_scale > zero)
                        {
                            float dx = actor->position.body_position.x - prop->body_position.x;
                            float dy = actor->position.body_position.y - prop->body_position.y;
                            float dz = actor->position.body_position.z - prop->body_position.z;
                            flight_time = sqrtf(dx * dx + (dz * dz + dy * dy)) / time_scale;
                        }
                        collision_result collision;
                        dir = prop->velocity;
                        dir.k = zero;
                        scale_vector3d(&dir, flight_time, &launch);
                        float distance = normalize3d(&dir);
                        if (distance > zero)
                        {
                            float radius = TAG_GET('bipd', const biped_definition, object_get(object_index)->definition_index)->physics.collision_radius;
                            if (collision_test_vector(k_movement_collision_flags, false, &prop->center_of_mass, &launch, -1, -1, -1, &collision))
                                distance = sqrtf(magnitude_squared3d(&launch)) * collision.t;
                            float t = distance - radius;
                            point_from_line3d(&prop->body_position, &dir, t, &target);
                        }
                        one = 1.0f;
                        unsigned char aimed = projectile_aim_ballistic(
                            speed, one, &actor->position.body_position, &target, &minimum_speed, 0, 0, false, &dir, 0, 0, 0, &out_f0, &out_f4);
                        if (!aimed)
                            aimed = projectile_aim_ballistic(
                                minimum_speed + 0.03f, one, &actor->position.body_position, &target, 0, 0, 0, false, &dir, 0, 0, 0, &out_f0, &out_f4);
                        if (aimed)
                        {
                            actor->jump_target_horizontal_vel = out_f4;
                            actor->jump_target_vertical_vel = out_f0;
                            dir.k = zero;
                            if (normalize3d(&dir) > zero)
                                actor->jump_alignment_vector = dir.xy;
                        }
                    }
                }
            }
        }
        float duration = actor->jump_target_horizontal_vel;
        float scaled_j = actor->jump_alignment_vector.j * duration;
        float k_val = actor->jump_target_vertical_vel;
        float scaled_i = actor->jump_alignment_vector.i * duration;
        out_vector->i = scaled_i;
        out_vector->k = k_val;
        out_vector->j = scaled_j;
    }
    actor->flags &= ~FLAG(_actor_control_jumping_targeted_bit);
    return 1;
}



struct path_debug_storage;

struct path_result;










static __forceinline void actor_moving_path_result_reset(long actor_index, bool reset_errors)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor->path.valid = false;
    actor->path.ignorable_object_index = -1;
    actor->path.ignorable_object_flags.clear();
    if (reset_errors)
    {
        actor->path_error_stage = _path_error_stage_none;
        actor->path_error_num_thresholds = 0;
    }
}

static __forceinline void actor_moving_actor_path_clear(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor_moving_path_result_reset(actor_index, true);
    actor->path_status = _path_status_undefined;
    actor->destination_orders.clear();
}

static __forceinline void actor_moving_path_state_set_destination(path_state *state, const c_path_destination *destination)
{
    state->destination = *destination;
}

// @address 0xdc3d0 ?actor_path_refresh@@YA_NJ_NPAUpath_state@@@Z
bool actor_path_refresh(long actor_index, bool new_destination, path_state *cached_path_state)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    c_destination_orders *orders = &actor->destination_orders;
    bool trivial = false;
    bool result = true;
    e_pathfinding_mode mode;
    c_path_destination destination;
    if (actor->movement_disallowed)
    {
        result = false;
        actor_moving_actor_path_clear(actor_index);
    }
    else if (actor->scripted_disallow_movement)
    {
        result = true;
    }
    else
    {
        if ((unsigned short)datum_get<actor_datum>(actor_data, actor_index)->path_status == _path_status_finished &&
            actor_test_destination_internal(actor_index, actor_destination_tolerance(actor_index) * 3.0f))
        {
            path_finish(actor_index, false);
            result = true;
        }
        else if (orders->m_destination_type == _destination_none)
        {
            actor_moving_actor_path_clear(actor_index);
        }
        else
        {
            path_refresh_scratch scratch;
            actor_penalty_cache_new(actor_index, &scratch.reserved);
            actor_moving_path_result_reset(actor_index, false);
            actor->path_status = _path_status_undefined;
            result = orders->to_raw(actor_index, &destination, &mode);
            if (result)
            {
                switch (mode)
                {
                case _pathfinding_mode_flying:
                {
                    long second_ignore = -1;
                    firing_position_ref reference = FP_REF_NONE;
                    if (orders->m_destination_type == _destination_firing_position)
                    {
                        reference = orders->m_firing_position;
                    }
                    else if (orders->m_destination_type == _destination_prop)
                    {
                        long object_index = datum_get<prop_ref_datum>(prop_ref_data, orders->m_prop.prop_index)->object_index;
                        long parent_index = NONE;
                        while (object_index != NONE)
                        {
                            parent_index = object_index;
                            object_index = object_get(object_index)->parent_object_index;
                        }
                        second_ignore = parent_index;
                    }
                    if (orders->m_ignore_target_object_index != -1)
                        second_ignore = orders->m_ignore_target_object_index;
                    if (actor->root_vehicle_index != -1)
                        ai_get_center_of_mass(actor->root_vehicle_index, &scratch.point);
                    else
                        ai_get_center_of_mass(actor->unit_index, &scratch.point);
                    flight_evaluation_cache *cache = cached_path_state != 0 ? &cached_path_state->flight_cache : 0;
                    result = path_3d_build_path(actor_index, orders, &scratch.point, &destination, reference, cache, second_ignore,
                        (path_result *)&actor->path.valid);
                    if (result)
                        trivial = true;
                }
                    break;
                case _pathfinding_mode_sectors:
                {
                    if (cached_path_state == 0 || cached_path_state->node_count <= 0)
                    {
                        result = false;
                        path_input input;
                        actor_path_input_new(actor_index, &input);
                        if (orders->m_ignore_target_object_index != -1)
                            input.ignore_target_object_index = orders->m_ignore_target_object_index;
                        if (actor->danger_zone.danger_type > _actor_danger_zone_none && actor->danger_zone.attached_to_us == 0)
                        {
                            input.attractor_valid = true;
                            input.obstacle_avoid_attractor = true;
                            input.attractor_weight = 10.0f;
                            input.attractor_object_index = actor->danger_zone.object_index;
                            input.attractor_radius = actor->danger_zone.danger_radius;
                            input.attractor_obstacle_radius = actor->danger_zone.danger_radius;
                            input.attractor_point = actor->danger_zone.position;
                        }
                        special_movement special;
                        actor_special_movement_new(actor_index, &special);
                        c_path_state path;
                        path_state *scratch_state = (path_state *)path.m_path_state;
                        path_state_new(&input, scratch_state, &actor->path_error_info, 0, &special, &scratch.reserved);
                        actor_moving_path_state_set_destination(scratch_state, &destination);
                        scratch_state->destination_valid = true;
                        if (path_state_find(scratch_state))
                        {
                            result = path_state_build_path(actor_index, scratch_state, (path_result *)&actor->path.valid);
                            if (result)
                            {
                                actor_check_player_in_front(actor_index, (path_state *)scratch_state);
                                trivial = scratch_state->closest_distance == 0.0f;
                            }
                            else if (actor->path.obstacle_on_goal != 0 && orders->m_destination_type == _destination_firing_position)
                            {
                                actor_discard_firing_position(actor_index, orders->m_firing_position, false);
                            }
                        }
                        else
                        {
                            actor->path_error_info = scratch_state->error_info;
                        }
                    }
                    else
                    {
                        actor_moving_path_state_set_destination(cached_path_state, &destination);
                        cached_path_state->destination_valid = true;
                        result = path_state_build_path(actor_index, cached_path_state, (path_result *)&actor->path.valid);
                        if (result)
                        {
                            actor_check_player_in_front(actor_index, (path_state *)cached_path_state);
                            trivial = cached_path_state->closest_distance == 0.0f;
                        }
                    }
                }
                    break;
                default:
                    result = false;
                    break;
                }
                actor->path_refreshed_this_tick = true;
            }
            if (result)
            {
                actor->path_status = _path_status_executing;
                actor->isolation_count = 0;
            }
            else
            {
                actor_datum *failed = datum_get<actor_datum>(actor_data, actor_index);
                failed->path.valid = false;
                failed->path_status = _path_status_failed;
                failed->path_failure_count++;
            }
        }
    }
    if (new_destination)
    {
        bool set_flag = false;
        if (result && !actor->berserk && actor_executing_layer(actor_index, _melee_charge_behavior) == -1)
        {
            character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
            if (movement != 0)
            {
                float max_distance = movement->walk_distance;
                if (!(max_distance < 0.0f) && actor->path.steps_finish_path)
                {
                    float distance = actor_path_distance_remaining(actor_index, -1);
                    set_flag = distance != 0.0f && distance < max_distance;
                }
            }
        }
        if (set_flag)
            actor->flags |= FLAG(_actor_control_walk_path_bit);
        else
            actor->flags &= ~FLAG(_actor_control_walk_path_bit);
    }
    switch (orders->m_destination_type)
    {
    case _destination_firing_position:
        if (new_destination)
        {
            const firing_position_ref *reference = &orders->m_firing_position;
            if (!(reference->source_index & 0x8000) || orders->m_firing_position.value == FP_REF_CURRENT.value)
            {
                if (reference->value != FP_REF_CURRENT.value)
                    actor_move_to_firing_position_update_status(actor_index, *reference);
            }
        }
        break;
    case _destination_prop:
        if (result == 0 || trivial)
            actor_perception_unreachable(actor_index, orders->m_firing_position.value, result == 0, true);
        break;
    }
    return result;
}

static __forceinline character_guardian_properties *actor_moving_jump_guardian_properties_get(long character_index)
{
    character_guardian_properties *result = 0;
    while (character_index != -1)
    {
        character_definition *definition = TAG_GET('char', character_definition, character_index);
        if (definition->guardian.count > 0)
        {
            result = (character_guardian_properties *)definition->guardian.address;
            break;
        }
        character_index = definition->parent_reference.index;
    }
    return result;
}
static __forceinline bool actor_moving_jump_get_destination_normal(
    const c_hint_ref *hint_ref, const hint_jump_data *jump, real_vector3d *normal)
{
    bool result = false;
    if (TEST_BIT(jump->flags, _jump_control_contains_normals_bit))
    {
        if (TEST_BIT(jump->flags, _jump_control_seam_bit))
        {
            result = false;
        }
        else
        {
            pathfinding_data *data = pathfinding_data_get(hint_ref->m_structure_index);
            long index = jump->vertex2;
            memcpy(normal, &data->sector_vertices[index], sizeof(*normal));
            normalize3d(normal);
            result = true;
        }
    }
    return result;
}
static __forceinline float actor_moving_jump_game_seconds_to_ticks_real(float seconds)
{
    return seconds * (float)TLS_GAME_TIME_GLOBALS->tick_rate;
}
// @rdata 0x82022e14
static const float actor_moving_jump_maneuver_padding = 0.4f;
// @rdata 0x82022e1c
static const float actor_moving_jump_half = 0.5f;
// @rdata 0x82033e58
static const float actor_moving_jump_ground_offset = 0.2f;
static __forceinline long actor_moving_jump_game_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)TLS_GAME_TIME_GLOBALS->tick_rate + actor_moving_jump_half);
}
static __forceinline long actor_moving_jump_round_ticks(float ticks)
{
    long rounded;
    __stfiwx(__fctiwz(ticks + actor_moving_jump_half), 0, &rounded);
    return rounded;
}
static __forceinline void actor_moving_jump_set_persistent_movement_override(
    long actor_index, const real_point3d *point, const real_vector3d *vector, float distance, short ticks)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor_persistent_movement *persistent = &actor->persistent_movement;
    persistent->direction = *vector;
    persistent->offset = dot_product3d(point, &persistent->direction);
    actor->persistent_movement.persistent_movement_distance = distance;
    actor->persistent_movement.persistent_movement_ticks = ticks;
    actor->flags = (actor->flags & ~FLAG(_actor_control_stuck_bit)) | FLAG(_actor_control_persistent_movement_override_valid_bit);
}

// match: 0x531380: datum_get<actor_datum> for the jumping actor swaps the operands of the datum address add.
static __forceinline actor_datum *actor_moving_jump_actor_get(long actor_index)
{
    return &((actor_datum *)actor_data->data)[DATUM_INDEX_TO_ABSOLUTE_INDEX(actor_index)];
}
// @address 0x531380 ?actor_moving_jump@@YA_NJPAVc_hint_ref@@_NDPAVc_ai_point3d@@Vc_sector_ref@@1@Z
bool actor_moving_jump(long actor_index, c_hint_ref *hint_ref, bool valid_jump_flags, char jump_flags, c_ai_point3d *ai_target_point,
    c_sector_ref sector_ref, bool force_any_velocity)
{
    actor_datum *actor = actor_moving_jump_actor_get(actor_index);
    character_movement_properties *movement = character_definition_movement_properties_get(actor->character_definition_index);
    bool limited = false;
    bool success = false;
    float minimum_speed = 0.0f;
    bool small_jump = false;
    bool boosted = false;
    bool forced_boost = false;
    short jump_level = _character_jump_crouch;
    real_point3d destination_position;
    float max_speed;

    ai_point_get_position(ai_target_point, &destination_position);
    max_speed = actor_get_max_jump_speed(actor_index, &limited);
    if (movement && TEST_BIT(movement->flags, _character_movement_allow_boosted_jump))
    {
        force_any_velocity = false;
        forced_boost = true;
    }
    if (!valid_jump_flags)
    {
        success = true;
    }
    else if (movement)
    {
        short max_index = (movement->jump_height < 6 ? movement->jump_height : 6) - 1;
        if (force_any_velocity)
        {
            short mask = (short)(((1 << (max_index + 1)) - 1) | jump_flags);
            if (mask != 0)
            {
                small_jump = (jump_flags & 1) != 0;
                success = true;
            }
        }
        else
        {
            for (short level = 0; level < 6; level++)
            {
                if (TEST_BIT(jump_flags, level))
                {
                    jump_level = level + 1;
                    if (level <= max_index)
                        max_index = level;
                    max_speed = ai_hint_get_jump_velocity(max_index, 0.0f);
                    small_jump = level == 0;
                    success = true;
                    break;
                }
            }
        }
    }
    if (limited)
        force_any_velocity = true;
    if (forced_boost)
        success = true;

    if (success)
    {
        pathfinding_hint *hint = 0;
        float jump_speed = max_speed;
        float horizontal_velocity;
        float vertical_velocity;
        float speed_padding = 0.03f;
        real_vector3d aim_vector;
        action_request maneuver_request;
        action_request destination_request;
        action_request guardian_request;
        action_request motor_request;
        if (hint_ref && hint_ref->valid())
        {
            hint = (pathfinding_hint *)actor_moving_get_hint(hint_ref);
            if (hint && TEST_BIT(hint->jump.flags, _jump_control_railing_bit))
                speed_padding = actor_moving_jump_maneuver_padding;
        }
        success = false;
        if (hint && TEST_BIT(hint->jump.flags, _jump_control_vault_bit) && actor->root_vehicle_index == -1)
        {
            c_ai_point3d start_point;
            c_ai_point3d end_point;
            pathfinding_data *data = pathfinding_data_get(hint_ref->m_structure_index);
            if (ai_hint_get_jump_maneuver_point(data, (struct pathfinding_hint_data *)hint, ai_target_point, sector_ref,
                    movement->pathfinding_radius, &start_point, 0, &end_point, 0))
            {
                real_point3d start_position;
                real_point3d end_position;
                ai_point_get_position(&start_point, &start_position);
                ai_point_get_position(&end_point, &end_position);
                vector_from_points3d(&start_position, &end_position, &aim_vector);
                aim_vector.k = 0.0f;
                if (normalize3d(&aim_vector) > 0.0f)
                {
                    real_point3d test_point;
                    real_vector3d test_vector;
                    collision_result collision;
                    s_collision_test_flags test_flags;
                    point_from_line3d(&start_position, &aim_vector, 0.15f, &test_point);
                    point_from_line3d(&test_point, global_up3d, actor_moving_jump_maneuver_padding + actor_moving_jump_ground_offset, &test_point);
                    scale_vector3d(global_down3d, 2.0f * actor_moving_jump_ground_offset, &test_vector);
                    test_flags.collision_flags = (FLAG(_collision_test_structure_bit) | FLAG(_collision_test_instanced_geometry_bit) | FLAG(_collision_test_front_facing_surfaces_bit));
                    test_flags.object_flags = FLAG(_collision_test_objects_bit);
                    if (collision_test_vector(test_flags, false, &test_point, &test_vector, -1, -1, -1, &collision))
                    {
                        test_point = collision.point;
                    }
                    else
                    {
                        point_from_line3d(&test_point, global_down3d, actor_moving_jump_ground_offset, &test_point);
                    }
                    csmemset(&maneuver_request, 0, sizeof(maneuver_request));
                    maneuver_request.type = _action_vault;
                    maneuver_request.vault.alignment = aim_vector;
                    maneuver_request.vault.point = test_point;
                    maneuver_request.vault.target.clear();
                    success = action_submit(actor->unit_index, &maneuver_request);
                }
            }
            if (!success)
                speed_padding = actor_moving_jump_maneuver_padding;
        }
        if (!success)
        {
            if (!forced_boost || (jump_level <= _character_jump_stand && valid_jump_flags))
            {
                success = projectile_aim_ballistic(max_speed, actor_get_gravity_scale(actor_index), &actor->position.body_position, &destination_position,
                    &minimum_speed, 0, 0, true, &aim_vector, 0, 0, 0, &vertical_velocity, &horizontal_velocity);
                if (force_any_velocity || minimum_speed < max_speed * 1.25f)
                {
                    float boosted_speed = speed_padding + minimum_speed;
                    float boosted_minimum_speed;
                    float boosted_vertical;
                    float boosted_horizontal;
                    if (projectile_aim_ballistic(boosted_speed, actor_get_gravity_scale(actor_index), &actor->position.body_position,
                            &destination_position, &boosted_minimum_speed, 0, 0, true, &aim_vector, 0, 0, 0, &boosted_vertical,
                            &boosted_horizontal))
                    {
                        horizontal_velocity = boosted_horizontal;
                        success = true;
                        vertical_velocity = boosted_vertical;
                        jump_speed = boosted_speed;
                    }
                }
            }
            else
            {
                success = false;
            }
            if (!success && forced_boost)
            {
                float boost_minimum_speed;
                float vertical;
                float horizontal;
                float boost_speed = max_speed;
                bool aimed = projectile_aim_ballistic(boost_speed, actor_moving_jump_half, &actor->position.body_position, &destination_position,
                    &boost_minimum_speed, 0, 0, true, &aim_vector, 0, 0, 0, &vertical, &horizontal);
                if (!aimed)
                {
                    boost_speed = boost_minimum_speed + speed_padding;
                    aimed = projectile_aim_ballistic(boost_speed, actor_moving_jump_half, &actor->position.body_position, &destination_position,
                        &boost_minimum_speed, 0, 0, true, &aim_vector, 0, 0, 0, &vertical, &horizontal);
                }
                if (aimed)
                {
                    success = true;
                    horizontal_velocity = horizontal;
                    vertical_velocity = vertical;
                    jump_speed = boost_speed;
                    boosted = true;
                }
            }
            if (success)
            {
                long motor_program = mover_get_motor_program(actor->unit_index);
                if (motor_program == _motor_program_biped_perch)
                {
                    csmemset(&motor_request, 0, sizeof(motor_request));
                    motor_request.type = _action_perch_jump;
                    motor_request.perch_jump.target_point = destination_position;
                    success = action_submit(actor->unit_index, &motor_request);
                }
                else if (actor->type == _actor_guardian)
                {
                    csmemset(&guardian_request, 0, sizeof(guardian_request));
                    float gravity_scale = 1.0f;
                    character_guardian_properties *guardian = actor_moving_jump_guardian_properties_get(actor->character_definition_index);
                    if (guardian)
                        gravity_scale = guardian->phase_time;
                    guardian_request.type = _action_phase;
                    guardian_request.phase.phase_destination = destination_position;
                    guardian_request.phase.time = gravity_scale;
                    success = action_submit(actor->unit_index, &guardian_request);
                }
                else if (hint && hint->type == _hint_type_wall_jump && !boosted)
                {
                    csmemset(&destination_request, 0, sizeof(destination_request));
                    real_vector3d normal = *global_up3d;
                    if (TEST_BIT(hint->jump.flags, _jump_control_contains_normals_bit))
                    {
                        if (!actor_moving_jump_get_destination_normal(hint_ref, &hint->jump, &normal))
                            normal = *global_up3d;
                    }
                    destination_request.type = _action_leap_anticipation;
                    destination_request.leap.destination = destination_position;
                    destination_request.leap.normal = normal;
                    success = action_submit(actor->unit_index, &destination_request);
                }
                else if (!small_jump && jump_speed > ai_hint_get_jump_velocity(0, 0.0f) * 1.2f)
                {
                    actor->order_jump_target_horizontal_vel = horizontal_velocity;
                    actor->order_jump = true;
                    actor->order_jump_targeted = true;
                    actor->order_jump_target_vertical_vel = vertical_velocity > 1.2f ? vertical_velocity : 1.2f;
                    actor->order_jump_target_pref_index = -1;
                    aim_vector.k = 0.0f;
                    actor->jump_boosted = boosted;
                    if (normalize2d(&aim_vector.xy) > 0.0f)
                    {
                        actor->order_jump_alignment_vector = aim_vector.xy;
                    }
                    else
                    {
                        aim_vector = actor->facing_vector;
                        if (aim_vector.k != 0.0f)
                        {
                            aim_vector.k = 0.0f;
                            if (normalize2d(&aim_vector.xy) <= 0.0f)
                                aim_vector = *global_forward3d;
                        }
                        actor->order_jump_alignment_vector = aim_vector.xy;
                    }
                }
                else if (!TEST_BIT(actor->flags, _actor_control_persistent_movement_override_valid_bit) && motor_program == _motor_program_biped_ground)
                {
                    real_vector3d direction;
                    vector_from_points3d(&actor->position.body_position, &destination_position, &direction);
                    direction.k = 0.0f;
                    float distance = normalize3d(&direction) + movement->pathfinding_radius;
                    actor_moving_jump_set_persistent_movement_override(actor_index, &actor->position.body_position, &direction, distance,
                        (short)actor_moving_jump_game_seconds_to_ticks_round((distance + movement->pathfinding_radius) * 4.0f));
                }
            }
        }
    }
    if (success)
    {
        object_header_datum *header = datum_get<object_header_datum>(object_header_data, actor->unit_index);
        if (TEST_BIT(1 << ((object_header_datum *)header)->type, _object_type_biped))
        {
            biped_datum *unit = (biped_datum *)header->datum;
            unit->biped.airborne_intentional_ticks = (unsigned char)((long)(actor_moving_jump_game_seconds_to_ticks_real(2.0f) + actor_moving_jump_half) > 0xffff
                    ? 0xffff
                    : actor_moving_jump_round_ticks(actor_moving_jump_game_seconds_to_ticks_real(2.0f)));
        }
    }
    return success;
}


static __forceinline object_header_datum *actor_moving_destination_vehicle_object_header_get(long object_index)
{
    return &((object_header_datum *)object_header_data->data)[(unsigned short)object_index];
}
static __forceinline object_datum *actor_moving_destination_vehicle_object_get(long object_index)
{
    object_header_datum *header = actor_moving_destination_vehicle_object_header_get(object_index);
    return (object_datum *)header->datum;
}

// @address 0xc9bc8 actor_moving_vehicle_test_destination
extern "C" bool actor_moving_vehicle_test_destination(long actor_index, long unit_index, real_point3d *position, float distance,
    bool move_in_3d, bool *last_step_ref, bool *next_step_valid_ref, real_vector3d *next_step_direction_ref)
{
    bool result = false;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor_path *path = &actor->path;
    object_datum *object = actor_moving_destination_vehicle_object_get(unit_index);
    _object_definition *definition = (_object_definition *)tag_get('vehi', object->definition_index);
    long current_step_index = path->step_index;
    bool last_step = current_step_index + 1 >= path->step_count;
    long definition_index = object->definition_index;
    bool next_step_valid = false;
    real_vector3d next_step_direction;
    if (actor->override_movement_direction)
    {
        next_step_valid = false;
        last_step = true;
    }
    else if (!last_step)
    {
        ai_vector_from_points3d(&path->steps[path->step_index].point, &path->steps[path->step_index + 1].point, &next_step_direction);
        if (!move_in_3d)
            next_step_direction.k = 0.0f;
        if (normalize3d(&next_step_direction) > 0.0001f)
            next_step_valid = true;
    }
    else
    {
        if (actor->destination_orders.m_flags.test(_destination_desired_facing_valid_bit) || actor->destination_orders.m_flags.test(_destination_desired_facing_go_by_bit))
        {
            next_step_direction = actor->destination_orders.m_destination_facing;
            if (!move_in_3d)
                next_step_direction.k = 0.0f;
            if (normalize3d(&next_step_direction) != 0.0f)
                next_step_valid = true;
        }
        float tolerance = actor_destination_tolerance(actor_index);
        if (distance < tolerance)
            result = true;
    }
    if (!result && next_step_valid && (!last_step || actor->destination_orders.m_flags.test(_destination_desired_facing_go_by_bit)))
    {
        real_vector3d *direction = 0;
        real_vector3d step_direction;
        if (!last_step)
        {
            const c_ai_point3d *previous;
            if (current_step_index > 0)
                previous = &path->steps[current_step_index - 1].point;
            else
                previous = &path->start_point;
            ai_vector_from_points3d(previous, &path->steps[current_step_index].point, &step_direction);
            if (!move_in_3d)
                step_direction.k = 0.0f;
            float length = normalize3d(&step_direction);
            if (length > 0.0f)
                direction = &step_direction;
        }
        else
            direction = &next_step_direction;
        if (direction)
        {
            character_vehicle_properties *properties = character_vehicle_properties_get(actor_index, definition_index);
            float radius = definition->bounding_radius;
            if (properties)
                radius = properties->ai_pathfinding_radius > properties->ai_destination_radius ? properties->ai_destination_radius : properties->ai_pathfinding_radius;
            const real_point3d *step_position = &path->steps[current_step_index].point.m_point;
            float step_projection = dot_product3d(step_position, direction);
            float projection = dot_product3d(position, direction);
            if (step_projection - projection < radius * 1.2f)
                result = true;
        }
    }
    *last_step_ref = last_step;
    if (last_step && !actor->destination_orders.m_flags.test(_destination_desired_facing_valid_bit))
        *next_step_valid_ref = false;
    else
    {
        *next_step_valid_ref = next_step_valid;
        *next_step_direction_ref = next_step_direction;
    }
    return result;
}





// @address 0x5301a0
bool actor_move_find_evasion_direction(long actor_index, real_vector3d *target_vector, real_vector3d *alignment_vector,
    short *evade_direction_reference, float maximum_ledge_height, bool *evasion_is_ledge_reference)
{
    actor_datum *evading_actor = datum_get<actor_datum>(actor_data, actor_index);
    object_datum *object = 0;
    bool success = false;
    short iteration = 0;
    short direction_count = 1;
    float best_score = -0.1f;
    short best_direction = -1;
    bool best_blocked = false;
    float radius = 0.2f;
    character_movement_properties *movement = character_definition_movement_properties_get(evading_actor->character_definition_index);
    if (movement)
        radius = movement->pathfinding_radius;
    short evade_direction = *evade_direction_reference;
    object = (object_datum *)((*object_header_get(evading_actor->unit_index)).datum);
    const real_vector3d *up = &object->up;
    if (evade_direction == _actor_evade_random_all)
    {
        evade_direction = _actor_evade_left;
        direction_count = 4;
    }
    else if (evade_direction == _actor_evade_random_side)
    {
        evade_direction = _actor_evade_left;
        direction_count = 2;
        if ((long)(evading_actor->flags & FLAG(_actor_control_moving_bit)))
        {
            real_vector3d side;
            cross_product3d(up, alignment_vector, &side);
            float projection = dot_product3d(&evading_actor->moving_towards_vector, &side);
            if (projection > 0.5f)
            {
                evade_direction = _actor_evade_left;
                direction_count = 1;
            }
            else if (projection < -0.5f)
            {
                evade_direction = _actor_evade_right;
                direction_count = 1;
            }
        }
    }
    for (; iteration < direction_count; ++iteration, evade_direction = (evade_direction + 1) % 4)
    {
        short component;
        real_vector3d direction;
        long animation;
        switch (evade_direction)
        {
        case _actor_evade_left:
            cross_product3d(up, alignment_vector, &direction);
            animation = _string_id_global__evade_left;
            component = 1;
            break;
        case _actor_evade_right:
            cross_product3d(alignment_vector, up, &direction);
            animation = _string_id_global__evade_right;
            component = 1;
            break;
        case _actor_evade_forward:
            direction = *alignment_vector;
            animation = _string_id_global__evade_front;
            component = 0;
            break;
        case _actor_evade_back:
            scale_vector3d(alignment_vector, -1.0f, &direction);
            animation = _string_id_global__evade_back;
            component = 0;
            break;
        }
        float score = 1.0f - fabsf(target_vector->i * direction.i + (target_vector->j * direction.j + target_vector->k * direction.k))
            + 0.5f * _real_random_range(TLS_RANDOM_SEED, NULL, NULL, 0, 0.0f, 1.0f);
        float distance;
        if (score > best_score && motor_animation_get_range(evading_actor->unit_index, _string_id_global__current, animation, component, true, &distance, 0, 0, 0))
        {
            distance = fabsf(distance) + radius + 0.1f;
            bool blocked;
            if (actor_move_try_evasion_vector(actor_index, &direction, distance, 0.0f, &blocked, 0))
            {
                best_direction = evade_direction;
                best_blocked = blocked;
                best_score = score;
                success = true;
            }
        }
    }
    *evade_direction_reference = best_direction;
    if (evasion_is_ledge_reference)
        *evasion_is_ledge_reference = best_blocked;
    return success;
}



static __forceinline const real_matrix4x3 *actor_moving_climbing_object_get_node_matrix(long object_index, short node_index)
{
    object_datum *object = (object_datum *)((*object_header_get(object_index)).datum);
    return &((const real_matrix4x3 *)((char *)object + object->node_matrices.offset))[node_index];
}

// @address 0x530a80 ?actor_move_calculate_climbing_movement@@YA?AW4e_movement_result@@JPBTreal_vector3d@@PAT2@1F@Z
e_movement_result actor_move_calculate_climbing_movement(
    long actor_index, const real_vector3d *desired_movement_vector, real_vector3d *desired_facing_vector, real_vector3d *desired_throttle, short iteration_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    float step_distance = 3.4028234663852886e38f;
    path_step *step = NULL;
    pathfinding_hint *hint = NULL;
    e_movement_result movement_result = _movement_ongoing;
    real_vector3d facing = actor->facing_vector;
    real_vector3d climb_vector = *global_zero_vector3d;
    actor->flags &= ~FLAG(_actor_control_free_facing_vector_bit);
    if (TEST_BIT(actor->flags, _actor_control_moving_bit) && VALID_INDEX(actor->path.step_index, actor->path.step_count))
    {
        real_point3d position = actor->position.body_position;
        if (actor->unit_index != NONE)
            position.z = actor_moving_climbing_object_get_node_matrix(actor->unit_index, 0)->position.z;
        if (actor_moving_step_vector_path_executing(actor_index))
        {
            step = &actor->path.steps[actor->path.step_index];
            if (step->hint_ref.valid())
                hint = (pathfinding_hint *)actor_moving_get_hint(&step->hint_ref);
            step_distance = sqrtf(ai_distance_squared3d(&step->point, &position));
        }
        real_vector3d movement_direction = *desired_movement_vector;
        if (normalize3d(&movement_direction) == 0.0f)
            movement_direction = *global_up3d;
        object_get_orientation(actor->unit_index, &facing, NULL);
        facing.k = 0.0f;
        if (normalize3d(&facing) == 0.0f)
        {
            facing = actor->facing_vector;
            facing.k = 0.0f;
            if (normalize3d(&facing) == 0.0f)
                facing = *global_forward3d;
        }
        if (TEST_BIT(actor->flags, _actor_control_moving_bit))
        {
            character_movement_properties *movement_properties = character_definition_movement_properties_get(actor->character_definition_index);
            if (movement_properties && !motor_animation_busy(actor->unit_index) && actor_moving_step_vector_path_executing(actor_index))
            {
                bool handled = false;
                if (step->type == NONE && step_distance < 0.1f)
                {
                    movement_result = _movement_complete;
                    handled = true;
                }
                if (!handled && actor->destination_orders.m_destination_type == _destination_firing_position && !actor->destination_orders.ground_destination() &&
                    !actor->flying && TEST_BIT(movement_properties->flags, _character_movement_has_flying_mode))
                {
                    action_submit(actor->unit_index, _action_takeoff);
                    handled = true;
                }
                if (!handled && step->type == NONE)
                {
                    character_general_properties *general_properties = character_definition_general_properties_get(actor->character_definition_index);
                    if (TEST_BIT(movement_properties->flags, _character_movement_has_flying_mode) || general_properties && TEST_BIT(general_properties->flags, _character_general_flying_bit))
                        action_submit(actor->unit_index, _action_takeoff);
                    else
                        actor_exit_posture(actor_index);
                    handled = true;
                }
                if (!handled && step->type == _hint_type_jump || step->type == _hint_type_wall_jump)
                {
                    bool jumping = false;
                    handled = true;
                    actor_find_pathfinding_location(actor_index);
                    *desired_throttle = *global_zero_vector3d;
                    actor->flags |= FLAG(_actor_control_face_exactly_bit);
                    actor->flags &= ~FLAG(_actor_control_free_facing_vector_bit);
                    if (actor->sector_ref == step->sector_ref)
                    {
                        movement_result = _movement_complete;
                    }
                    else
                    {
                        bool blocked = hint && hint->jump_geometry_end != hint->jump_geometry_start;
                        char jump_height = hint ? hint->jump_height : 0;
                        jumping = actor_moving_jump(actor_index, &step->hint_ref, hint != NULL, jump_height, &step->point, step->sector_ref, !blocked);
                        if (jumping)
                        {
                            *desired_throttle = *global_forward3d;
                        }
                        else if (blocked)
                        {
                            *desired_throttle = *global_zero_vector3d;
                            actor->flags &= ~FLAG(_actor_control_moving_bit);
                        }
                        else
                        {
                            actor->order_jump = true;
                            actor->order_jump_targeted = true;
                            actor->order_jump_alignment_vector = movement_direction.xy;
                            actor->order_jump_target_horizontal_vel = 1.5f;
                            actor->order_jump_target_vertical_vel = 1.5f;
                            actor->order_jump_target_pref_index = NONE;
                            jumping = true;
                        }
                    }
                }
                if (handled)
                    actor->flags &= ~FLAG(_actor_control_moving_bit);
            }
        }
        if (movement_result != _movement_complete && TEST_BIT(actor->flags, _actor_control_moving_bit))
        {
            if (movement_direction.k > 0.0f)
                actor_move_set_vector3d(&climb_vector, 0.0f, 0.0f, 1.0f);
            else if (movement_direction.k < 0.0f)
                actor_move_set_vector3d(&climb_vector, 0.0f, 0.0f, -1.0f);
        }
    }
    if (desired_facing_vector)
        *desired_facing_vector = facing;
    if (desired_throttle)
        *desired_throttle = climb_vector;
    return movement_result;
}

// @rdata 0x8275d044
static const float k_lean_pivot_ratio = 1.3f;

// @address 0x5324c8
float actor_moving_vehicle_round_turn(long actor_index, long unit_index, short type, real_point2d *position, real_point2d *target_point,
    real_vector2d *next_step_direction, obstacles *obstacle_list)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    object_datum *vehicle = (object_datum *)((*object_header_get(unit_index)).datum);
    character_vehicle_properties *vehicle_properties = character_vehicle_properties_get(actor_index, vehicle->definition_index);
    float result = 0.0f;
    bool valid = false;
    float radius = vehicle_properties->ai_ideal_turning_radius;
    real_vector2d direction;
    vector_from_points2d(position, target_point, &direction);
    normalize2d(&direction);
    real_vector2d perpendicular;
    perpendicular.i = -direction.j;
    perpendicular.j = direction.i;
    bool left = dot_product2d(&perpendicular, next_step_direction) > 0.0f;
    real_point2d center;
    // match: 0x5324c8: an early return for an unsupported type merges the restore paths and copies the turn angle into f22.
    for (;;)
    {
        if (type == _actor_moving_round_turn_in)
        {
            real_vector2d next_perpendicular;
            next_perpendicular.i = -next_step_direction->j;
            next_perpendicular.j = next_step_direction->i;
            if (left)
                point_from_line2d(target_point, &next_perpendicular, radius, &center);
            else
                point_from_line2d(target_point, &next_perpendicular, -radius, &center);
        }
        else if (type == _actor_moving_round_turn_average)
        {
            real_vector2d bisector;
            subtract_vectors2d(&direction, next_step_direction, &bisector);
            normalize2d(&bisector);
            point_from_line2d(target_point, &bisector, -radius, &center);
        }
        else
            break;

        real_point2d aim_point;
        if (left)
            point_from_line2d(&center, &perpendicular, -radius, &aim_point);
        else
            point_from_line2d(&center, &perpendicular, radius, &aim_point);
        float forward_projection = dot_product2d(&direction, position);
        float side_projection = dot_product2d(&perpendicular, position);
        float side_distance = dot_product2d(&perpendicular, &aim_point) - side_projection;
        float forward_distance = dot_product2d(&direction, &aim_point) - forward_projection;
        if (forward_distance > 0.11f * radius)
        {
            float scale = 1.0f;
            if (forward_distance > k_lean_pivot_ratio * radius)
                scale = 1.0f;
            else
                scale = (forward_distance - 0.11f * radius) / ((k_lean_pivot_ratio - 0.11f) * radius);
            point_from_line2d(&aim_point, &perpendicular, (1.5f * scale - 1.0f) * side_distance, &aim_point);
            valid = true;
        }
        if (!valid)
            break;
        real_vector2d aim_direction;
        vector_from_points2d(position, &aim_point, &aim_direction);
        float length = normalize2d(&aim_direction);
        real_vector3d local_direction = {aim_direction.i, aim_direction.j, 0.0f};
        real_point3d local_position = {position->x, position->y, actor->position.body_position.z};
        ai_reference_frame_inverse_transform_vector(actor->pathfinding_point.reference_frame(), &local_direction, &local_direction);
        ai_reference_frame_inverse_transform_point(actor->pathfinding_point.reference_frame(), &local_position, &local_position);
        pathfinding_test_pill2d_result collision;
        if (actor->sector_ref.valid() &&
            pathfinding_test_pill2d(false, obstacle_list, -1, 2, true, &local_position, actor->sector_ref, g_sector_none,
                &local_direction, vehicle_properties->ai_pathfinding_radius, length, false, false, false, 0, &collision))
            break;
        float cosine = dot_product2d(&aim_direction, &direction);
        result = arccosine(cosine > 1.0f ? 1.0 : cosine);
        if (left)
            result = -result;
        break;
    }
    return result;
}
