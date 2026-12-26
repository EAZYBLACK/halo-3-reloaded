// ailibxbox/ai_atom_scripting.obj: from the records 0x512328 0x5123b8 0x512530 0x512650 0x512710 0x5127e8 0x512878 0x5129a0 0x512a70 0x512ba8 0x512ce0 0x512e60 0x512ee0 0x512f58 0x513008 0x513080 0x513100 0x513170 0x5131f0 0x513290 0x513330 0x513430 0x513508 0x5135b8 0x513820 0x513890 0x513968 0x513a30
// @flags /TP /O2
#include "tag_files/string_ids.h"
#if !defined(_XBOX) || defined(__clang__)
#include "networking/simulation_campaign_state.h"
#endif
#include "units/action_request.h"
#include "math/matrix_math_types.h"
#include "game/game_time_types.h"
#include "game/player_types.h"
#include "objects/object_placement.h"
#include "units/unit_types.h"
#include "ai/prop_ref_datum.h"
#include "ai/prop_datum.h"
#include <math.h>
#include <string.h>
#include "memory/data_types.h"
#include "ai/actor_datum.h"
#include "ai/actor_moving.h"
#include "ai/ai_script.h"
#include "ai/cl_engine.h"
#include "motor/action_system.h"
#include "objects/object_scripting.h"
#include "objects/objects.h"
#include "objects/object_reference_types.h"
#include "math/real_math_types.h"
#include "ai/ai_point3d.h"
#include "ai/activities.h"
#include "ai/ai_atom_scripting.h"
#include "ai/ai_atoms.h"
#include "memory/data.h"
#include "sound/game_sound_definitions.h"
#include "sound/game_sound.h"
#include "ai/squad_iterator_types.h"
#include "memory/tls_globals.h"
#include "ai/command_script_data.h"
#include "objects/object_header.h"
#include "math/real_math.h"
#include "ai/ai_reference_frame.h"
#include "ai/cl_engine_commands.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario.h"
#include "scenario/scenario_access.h"
#include "ai/cs_scenario_definitions.h"
#include "ai/actor_prop_ref_iterator.h"
#include "ai/behavior_posture_info_types.h"
#include "motor/mover_inline.h"
#include "motor/mover_action_state.h"
// @address 0x52c1f8 ?cs_find_player_unit@@YAJJ@Z
// @address 0x52c490 ?cs_approach@@YAXJJ_NJMMM@Z
// @address 0x52cb20 ?cs_start_custom_animation_internal@@YAXJJ_N0JJ0J0@Z
// @address 0x52c6b8 ?cs_action_internal@@YAXJJ_NPBVc_ai_direction@@F@Z
// @address 0x52c8b0 cs_action_at_player
// @address 0x52cca0 ?cs_look_player@@YAXJJ_N@Z
// @address 0x52cd20 ?cs_aim@@YAXJJ_NJ@Z
// @address 0x52cd98 ?cs_aim_player@@YAXJJ_N@Z
// @address 0x52ce48 ?cs_aim_object@@YAXJJ_NJ@Z
// @address 0x52cf40 ?cs_face_object@@YAXJJ_NJ@Z
// @address 0x52cfb0 ?cs_face_player@@YAXJJ_N@Z
// @address 0x52d030 ?cs_shoot_at_target2@@YAXJJ_NJ@Z
// @address 0x52d0d0 ?cs_shoot_at_point@@YAXJJ_NJ@Z
// @address 0x52d170 ?cs_vehicle_speed_instantaneous@@YAXJJM@Z
// @address 0x52d348 ?cs_posture_exit@@YAXJJ@Z
// @address 0x52d3f8 ?cs_teleport@@YAXJJJJ@Z
// @address 0x52d660 ?cs_stop_custom_animation@@YAXJJ@Z
// @address 0x52d6d0 ?cs_melee_direction@@YAXJJ_NJ@Z
// @address 0x52d7a8 ?cs_player_melee@@YAXJJJ@Z
// @address 0x52d870 ?cs_smash_direction@@YAXJJ_NJ@Z


namespace {
static __forceinline void cs_look(long actor_index, long cs_index, bool look, long target_index)
{
  if (cs_index != -1) {
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    script->look_at_target = look;
    if (look) {
      script->look_target.type = _cs_target_specification_point;
      script->look_target.index = target_index;
    }
  }
}
static __forceinline void cs_look_object(long actor_index, long cs_index, bool look, long object_index)
{
  if (cs_index != -1) {
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    script->look_at_target = look;
    if (look) {
      script->look_target.type = _cs_target_specification_object;
      script->look_target.index = object_index;
    }
  }
}
}


void cs_approach(long actor_index, long cs_index, bool blocking, long object_index,
                 float distance, float max_distance, float follow_distance)
{
    if (cs_index != -1)
    {
        command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
        cs_initialize_command(cs_index, _ai_atom_approach, blocking);
        cs_approach_reset(cs_index);
        script->approach_pending = true;
        script->approach_object_index = object_index;
        script->approach_distance_sq = distance * distance;
        script->approach_max_distance_sq = max_distance * max_distance;
        script->approach_follow_distance_sq = follow_distance * follow_distance;
        if (object_index != -1)
            cs_face_object(actor_index, cs_index, true, object_index);
    }
}

static __forceinline long ai_atom_scripting_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)tls_game_time_globals()->tick_rate + 0.5f);
}


// @address 0x52c628 cs_pause
void cs_pause(long actor_index, bool active, float seconds)
{
    cs_command *command = cs_initialize_command(actor_index, _ai_atom_pause, active);
    command->parameter1 = (float)ai_atom_scripting_seconds_to_ticks_round(seconds);
}


// @rdata 0x82024068 alias
static const long k_cs_custom_animation_impulses[21] = {
    _string_id_global__go_berserk, _string_id_global__surprise_front, _string_id_global__surprise_back,
    _string_id_global__evade_left, _string_id_global__evade_right, _string_id_global__dive_front,
    _string_id_global__dive_back, _string_id_global__dive_left, _string_id_global__dive_right,
    _string_id_global__advance, _string_id_global__cheer, _string_id_global__fallback,
    _string_id_global__hold, _string_id_global__point, _string_id_global__posing,
    _string_id_global__shakefist, _string_id_global__signal_attack, _string_id_global__signal_move,
    _string_id_global__taunt, _string_id_global__warn, _string_id_global__wave,
};


static __forceinline void ai_atom_scripting_action_clear(c_ai_action *action)
{
    action->m_ai_action = _ai_action_none;
    action->m_point_valid = false;
    action->m_pad0 = false;
    action->m_ticks = 0;
    action->m_animation_name = 0;
    action->m_point.set(global_origin3d);
    action->m_alignment.clear();
}

static __forceinline void ai_atom_scripting_action_setup_animation(c_ai_action *action, const c_ai_direction *alignment, long animation_name)
{
    action->m_ai_action = _ai_action_animation;
    action->m_point_valid = false;
    if (alignment)
        action->m_alignment = *alignment;
    else
        action->m_alignment.clear();
    action->m_animation_name = animation_name;
}

void cs_action_internal(long actor_index, long cs_index, bool blocking, const c_ai_direction *direction, short action_index)
{
    if (actor_index != -1 && direction->m_type != -1)
    {
        if (action_index >= 0 && action_index < 21)
        {
            long animation = k_cs_custom_animation_impulses[action_index];
            actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
            ai_atom_scripting_action_clear(&actor->actions);
            ai_atom_scripting_action_setup_animation(&actor->actions, direction, animation);
            cs_initialize_command(cs_index, _ai_atom_action, blocking);
        }
    }
}


static __forceinline void ai_atom_scripting_action_request_clear(action_request *request)
{
    memset(request, 0, sizeof(*request));
}

// 0x512e60 cs_look_player
void cs_look_player(long actor_index, long cs_index, bool look)
{
    if (cs_index != -1 && actor_index != -1)
    {
        command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
        if (look)
        {
            long player_unit = cs_find_player_unit(actor_index);
            if (player_unit != -1)
            {
                script->look_at_target = 1;
                script->look_target.type = _cs_target_specification_object;
                script->look_target.index = player_unit;
            }
            else
            {
                script->look_at_target = 0;
            }
        }
        else
        {
            script->look_at_target = 0;
        }
    }
}

void cs_aim(long actor_index, long cs_index, bool aim, long target_index)
{
  if (cs_index != -1) {
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    script->aim_at_target = aim;
    if (aim) {
      script->aim_target.type = _cs_target_specification_point;
      script->aim_target.index = target_index;
      script->face_at_target = 0;
      script->face_exactly = 0;
      script->face_lower_weapon = 0;
    }
    cs_look(actor_index, cs_index, aim, target_index);
  }
}

// 0x512f58 cs_aim_player
void cs_aim_player(long actor_index, long cs_index, bool aim)
{
    if (cs_index != -1 && actor_index != -1)
    {
        command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
        if (aim)
        {
            long player_unit = cs_find_player_unit(actor_index);
            if (player_unit != -1)
            {
                script->face_at_target = 0;
                script->face_exactly = 0;
                script->aim_target.index = player_unit;
                script->aim_at_target = 1;
                script->aim_target.type = _cs_target_specification_object;
                cs_look_object(actor_index, cs_index, true, player_unit);
                script->face_lower_weapon = 0;
            }
            else
            {
                script->aim_at_target = 0;
                cs_look_object(actor_index, cs_index, false, -1);
            }
        }
        else
        {
            script->aim_at_target = 0;
            cs_look_object(actor_index, cs_index, false, -1);
        }
    }
}

void cs_aim_object(long actor_index, long cs_index, bool aim, long object_index)
{
  if (cs_index != -1) {
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    script->aim_at_target = aim;
    if (aim) {
      script->look_at_target = 0;
      script->aim_target.type = _cs_target_specification_object;
      script->aim_target.index = object_index;
      script->face_at_target = 0;
      script->face_exactly = 0;
      script->face_lower_weapon = 0;
    }
    cs_look_object(actor_index, cs_index, aim, object_index);
  }
}

// @address 0x52cec0 cs_face
void cs_face(long actor_index, long cs_index, bool face, long target_index)
{
    if (cs_index != -1)
    {
        command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
        cs_aim(actor_index, cs_index, face, target_index);
        if (face)
        {
            script->face_exactly = 1;
            script->aim_at_target = 0;
            script->look_at_target = 0;
            script->face_lower_weapon = 1;
            script->face_at_target = 1;
        }
        else
        {
            script->face_at_target = 0;
        }
    }
}

void cs_face_object(long actor_index, long cs_index, bool face, long object_index)
{
    if (cs_index != -1)
    {
        command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
        cs_aim_object(actor_index, cs_index, face, object_index);
        bool face_body;
        if (face)
        {
            face_body = 1;
            script->face_exactly = 1;
            script->face_lower_weapon = 1;
        }
        else
        {
            face_body = 0;
        }
        script->face_at_target = face_body;
    }
}

// 0x513170 cs_face_player
void cs_face_player(long actor_index, long cs_index, bool face)
{
    if (cs_index != -1)
    {
        command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
        cs_aim_player(actor_index, cs_index, face);
        bool face_body;
        if (face)
        {
            face_body = 1;
            script->face_exactly = 1;
            script->face_lower_weapon = 1;
        }
        else
        {
            face_body = 0;
        }
        script->face_at_target = face_body;
    }
}

void cs_shoot_at_target2(long actor_index, long cs_index, bool shoot, long object_index)
{
  command_script_datum *script;
  actor_datum *actor;

  if (cs_index != 0xffffffff) {
    script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    script->shoot_at_target = shoot;
    if (shoot != 0 && object_index != -1) {
      actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
      script->aim_at_target = 1;
      script->aim_target.type = _cs_target_specification_object;
      script->aim_target.index = object_index;
      script->look_at_target = 0;
      if (actor->combat_status < _actor_combat_status_active) {
        (datum_get<command_script_datum>(tls_command_script_data(), cs_index))->forced_combat_status = _actor_combat_status_active;
      }
    }
  }
}

void cs_shoot_at_point(long actor_index, long cs_index, bool shoot, long point_ref)
{
  command_script_datum *script;
  actor_datum *actor;

  if (cs_index != 0xffffffff) {
    script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    script->shoot_at_target = shoot;
    if (shoot != 0 && point_ref != -1) {
      actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
      script->aim_at_target = 1;
      script->aim_target.index = point_ref;
      script->aim_target.type = _cs_target_specification_point;
      script->look_at_target = 0;
      if (actor->combat_status < _actor_combat_status_active) {
        (datum_get<command_script_datum>(tls_command_script_data(), cs_index))->forced_combat_status = _actor_combat_status_active;
      }
    }
  }
}


static __forceinline void unit_get_head_position(long unit_index, real_point3d *head_position)
{
    object_marker marker;
    internal_object_get_markers_by_string_id(unit_index, _string_id_global__head, &marker, 1, false);
    *head_position = marker.matrix.position;
}

// @address 0x52c7e0 cs_action
extern "C" void cs_action(long actor_index, long cs_index, bool blocking, long point_ref, short action_index)
{
    if (actor_index != -1 && cs_index != -1 && valid_point_ref(point_ref))
    {
        const cs_point *point = TAG_BLOCK_GET_ELEMENT(&cs_get_point_set((unsigned short)(point_ref >> 16))->point_data,
                                                      (unsigned short)point_ref, cs_point);
        c_ai_direction direction = {};
        direction.m_type = _ai_direction_ai_point;
        memcpy(&direction.m_ai_point, &point->position, sizeof(direction.m_ai_point));
        cs_action_internal(actor_index, cs_index, blocking, &direction, action_index);
    }
}


void cs_action_at_player(long actor_index, long cs_index, bool blocking, short action_index)
{
    if (actor_index != -1 && cs_index != -1)
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        float closest_distance = 3.4028234663852886e38f;
        long closest_unit = -1;
        {
            c_data_iterator<player_datum> players;
            players.begin(tls_player_data());
            if (players.next())
            {
                do
                {
                    player_datum *p = players.get_datum();
                    if (p->unit_index != -1)
                    {
                        real_point3d origin;
                        object_get_origin(p->unit_index, &origin);
                        real_vector3d offset;
                        vector_from_points3d(&actor->position.body_position, &origin, &offset);
                        // match: 0x52c1f8: sums j, then i + k
                        float d = offset.j * offset.j + (offset.i * offset.i + offset.k * offset.k);
                        if (!(d >= closest_distance))
                        {
                            closest_distance = d;
                            closest_unit = p->unit_index;
                        }
                    }
                } while (players.next());
            }
        }
        if (closest_unit != -1)
        {
            c_ai_direction direction = {};
            direction.m_object_index = closest_unit;
            direction.m_type = _ai_direction_object;
            cs_action_internal(actor_index, cs_index, blocking, &direction, action_index);
        }
    }
}

// 0x5123b8 cs_find_player_unit
long cs_find_player_unit(long actor_index)
{
    float closest_distance = 3.4028234663852886e38f;
    long result = -1;
    actor_prop_ref_iterator refs;
    actor_prop_ref_iterator_new(&refs, actor_index);
    prop_ref_datum *ref;
    while ((ref = actor_prop_ref_iterator_next(&refs)) != 0)
    {
        if (ref->status >= _prop_status_acknowledged &&
            (datum_get<prop_datum>(tls_ai_prop_data(), ref->prop_index))->player &&
            ref->distance < closest_distance)
        {
            result = ref->object_index;
            closest_distance = ref->distance;
        }
    }
    if (result == -1)
    {
        actor_datum *a = datum_get<actor_datum>(tls_actor_data(), actor_index);
        float distance = 3.4028234663852886e38f;
        c_data_iterator<player_datum> players;
        players.begin(tls_player_data());
        while (players.next())
        {
            player_datum *p = players.get_datum();
            if (p->unit_index != -1)
            {
                real_point3d head;
                unit_get_head_position(p->unit_index, &head);
                real_vector3d offset;
                vector_from_points3d(&head, &a->position.head_position, &offset);
                // match: 0x52c7e0: sums j, then i + k
                float d = offset.j * offset.j + (offset.i * offset.i + offset.k * offset.k);
                if (d < distance)
                {
                    result = p->unit_index;
                    distance = d;
                }
            }
        }
    }
    return result;
}

// @address 0x52c370 cs_go_to_nearest


// @address 0x52c168 cs_running_atom_internal
bool cs_running_atom_internal(long ai_index, short atom_mask)
{
    bool running = false;
    ai_index_actor_iterator iterator;
    ai_index_actor_iterator_new(ai_index, &iterator);
    actor_datum *actor;
    while ((actor = ai_index_actor_iterator_next(&iterator)) != 0)
    {
        if (actor->commands_active_list != -1)
        {
            if (::cs_atom_executing(iterator.actor_index, actor->commands_active_list, atom_mask))
            {
                running = true;
                break;
            }
        }
    }
    return running;
}

void cs_go_to_nearest(long actor_index, long cs_index, bool blocking, long point_ref)
{
    if (actor_index != -1) {
        scenario *s = global_scenario_get();
        if (s->cs_script_data.count > 0) {
            actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
            short set_index = (short)(point_ref >> 16);
            if (set_index >= 0 && set_index < cs_scenario_get_script_data(s)->point_sets.count) {
                cs_point_set *set = cs_get_point_set(set_index);
                float best_distance = 3.4028234663852886e38f;
                short nearest = -1;
                int count = set->point_data.count;
                short i = 0;
                if (count > 0) {
                    cs_point *points = (cs_point *)set->point_data.address;
                    do {
                    float distance = ::ai_distance_squared3d(&points[i].position, &actor->position.body_position);
                    if (distance < best_distance) {
                        best_distance = distance;
                        nearest = i;
                    }
                    ++i;
                    } while (i < count);
                }
                if (nearest != -1 && cs_index != -1) {
                    cs_command *command = cs_initialize_command(cs_index, _ai_atom_go_to, blocking);
                    command->parameter1 = 0.0f;
                    command->ref_index = (set_index << 16) | (unsigned short)nearest;
                }
            }
        }
    }
}


// 0x513330 cs_vehicle_speed_instantaneous
void cs_vehicle_speed_instantaneous(long actor_index, long cs_index, float speed)
{
    if (actor_index != -1 && cs_index != -1)
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
        if (actor->driver)
        {
            float direction = 0.0f;
            object_scripting_set_velocity2(actor->root_vehicle_index, speed, 0.0f, 0.0f);
            script->vehicle_speed = speed;
            script->vehicle_speed_valid = 1;
            if ((float)fabs(speed) >= 1.5f)
                direction = speed > 0.0f ? 1.0 : -1.0;
            if (actor->vehicle_driver_type != _actor_vehicle_driver_nondirectional_ground)
            {
                if (actor->vehicle_driver_type != _actor_vehicle_driver_directional_ground)
                    return;
                actor->flying_turn_current_throttle.k = direction;
                return;
            }
            actor->flying_turn_last_yaw_angle = direction;
        }
    }
}

// 0x513508 cs_posture_exit
void cs_posture_exit(long actor_index, long cs_index)
{
    if (cs_index != -1 && actor_index != -1)
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        long unit_index = actor->unit_index;
        if (unit_index != -1 && mover_get_motor_program(unit_index) == _motor_program_biped_posture)
        {
            command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
            ::actor_exit_posture(actor_index);
            script->script_initiated_posture = false;
        }
    }
}


// 0x5135b8 cs_teleport
void cs_teleport(long actor_index, long cs_index, long point1, long point2)
{
    if (actor_index != -1 && valid_point_ref(point1) && valid_point_ref(point2))
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        long unit_index = actor->unit_index;
        if (unit_index != -1)
        {
            cs_point_set *point_sets = (cs_point_set *)cs_scenario_get_script_data(global_scenario_get())->point_sets.address;
            cs_point *from_point = TAG_BLOCK_GET_ELEMENT(
                &point_sets[point_reference_get_point_set_index(point1)].point_data, point_reference_get_point_index(point1), cs_point);
            real_point3d from;
            ai_point_get_position(&from_point->position, &from);
            cs_point *facing_point = TAG_BLOCK_GET_ELEMENT(
                &point_sets[point_reference_get_point_set_index(point2)].point_data, point_reference_get_point_index(point2), cs_point);
            union
            {
                real_point3d to;
                real_vector3d up;
            };
            ai_point_get_position(&facing_point->position, &to);
            real_vector3d forward;
            forward.i = to.x - from.x;
            forward.j = to.y - from.y;
            forward.k = to.z - from.z;
            if (actor->flying)
            {
                if (normalize3d(&forward) == 0.0f)
                    ::object_get_orientation(unit_index, &forward, 0);
                generate_up_vector3d(&forward, &up);
            }
            else
            {
                forward.k = 0.0f;
                if (normalize2d(&forward.xy) == 0.0f)
                {
                    ::object_get_orientation(unit_index, &forward, 0);
                    forward.k = 0.0f;
                    if (normalize2d(&forward.xy) == 0.0f)
                        forward = *global_forward3d;
                }
                up = *global_up3d;
            }
            long root_index = -1;
            long parent_index = actor->unit_index;
            if (parent_index != -1)
            {
                do
                {
                    root_index = parent_index;
                    parent_index = datum_get<object_header_datum>(tls_object_header_data(), parent_index)->datum->parent_object_index;
                } while (parent_index != -1);
            }
            object_set_position_direct(root_index, &from, &forward, &up, 0, false);
            object_reset(root_index);
            actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
            actor->path.valid = 0;
            actor->path.ignorable_object_index = -1;
            actor->path.ignorable_object_flags.clear();
            actor->path_error_stage = _path_error_stage_none;
            actor->path_error_num_thresholds = 0;
            actor->path_status = _path_status_undefined;
            actor->destination_orders.clear();
        }
    }
}

// 0x513820 cs_stop_custom_animation
void cs_stop_custom_animation(long actor_index, long cs_index)
{
    if (cs_index != -1 && actor_index != -1)
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        long unit_index = actor->unit_index;
        if (unit_index != -1)
        {
            if (mover_get_motor_program(unit_index) == _motor_program_unit_custom_animation)
            {
                action_submit(unit_index, _action_stop_custom_animation);
            }
        }
    }
}

// 0x513890 cs_melee_direction
void cs_melee_direction(long actor_index, long cs_index, bool blocking, long unit_melee_direction)
{
    if (cs_index != -1 && actor_index != -1)
    {
        if (unit_melee_direction >= 0 && unit_melee_direction < k_unit_melee_direction_count)
        {
            cs_initialize_command(cs_index, _ai_atom_melee, blocking);
            actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
            if (actor->unit_index != -1)
            {
                action_request request;
                ai_atom_scripting_action_request_clear(&request);
                memset(&request, 0, sizeof(request));
                request.type = _action_melee_ai;
                request.melee_ai.melee_direction = (short)unit_melee_direction;
                action_submit(actor->unit_index, &request);
            }
        }
    }
}

void cs_player_melee(long actor_index, long script_index, long type)
{
    if (actor_index != -1)
    {
        if (type > _unit_melee_player_type_none && type < k_unit_melee_player_type_count)
        {
            actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
            if (actor->unit_index != -1)
            {
                action_request request;
                ai_atom_scripting_action_request_clear(&request);
                memset(&request, 0, sizeof(request));
                request.type = _action_melee_player;
                request.melee_player.melee_player_type = (short)((type > _unit_melee_player_type_none ? type : _unit_melee_player_type_none) < _unit_melee_player_type_lunge_unaimed ? (type > _unit_melee_player_type_none ? type : _unit_melee_player_type_none) : _unit_melee_player_type_lunge_unaimed);
                request.melee_player.target_unit_index = -1;
                action_submit(actor->unit_index, &request);
            }
        }
    }
}

// 0x513a30 cs_smash_direction
void cs_smash_direction(long actor_index, long cs_index, bool blocking, long unit_smash_direction)
{
    if (cs_index != -1 && actor_index != -1)
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        if (actor->unit_index != -1)
        {
            cs_initialize_command(cs_index, _ai_atom_smash, blocking);
            action_request request;
            ai_atom_scripting_action_request_clear(&request);
            memset(&request, 0, sizeof(request));
            request.type = _action_smash;
            request.smash.smash_direction = (short)((unit_smash_direction > _action_smash_forward ? unit_smash_direction : _action_smash_forward) < _action_smash_right ? (unit_smash_direction > _action_smash_forward ? unit_smash_direction : _action_smash_forward) : _action_smash_right);
            request.smash.object_index = -1;
            request.smash.smash_blind = 1;
            action_submit(actor->unit_index, &request);
        }
    }
}

// @address 0x52c550 ?cs_move_in_direction@@YAXJ_NMMM@Z
void cs_move_in_direction(long script_index, bool blocking, float angle, float parameter, float direction)
{
    cs_command *command = cs_initialize_command(script_index, _ai_atom_move_direction, blocking);
    command->parameter1 = parameter;
    command->parameter2 = angle;
    command->ref_index = -1;
    if (!(fabs(direction) > 45.0f))
        command->atom_modifier = _ai_atom_move_direction_modifier_forward;
    else if (direction > 0.0f && direction < 135.0f)
        command->atom_modifier = _ai_atom_move_direction_modifier_left;
    else if (direction < 0.0f && direction > -135.0f)
        command->atom_modifier = _ai_atom_move_direction_modifier_right;
    else if (fabs(direction) >= 135.0f)
        command->atom_modifier = _ai_atom_move_direction_modifier_backward;
}


// 0x512ce0 cs_start_custom_animation_internal
void cs_start_custom_animation_internal(long actor_index, long cs_index, bool blocking, bool looping,
    long animation_graph_index, long animation_name_id, bool interpolate, long point_ref, bool animate_to_death)
{
    if (cs_index != -1 && actor_index != -1)
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        if (actor->unit_index != -1)
        {
            action_request request;
            ai_atom_scripting_action_request_clear(&request);
            request.type = _action_custom_animation;
            request.custom_animation.animation_graph_index = animation_graph_index;
            request.custom_animation.animation_name_id = animation_name_id;
            request.custom_animation.interpolate = interpolate;
            request.custom_animation.relative_object_index = -1;
            request.custom_animation.enable_looping = looping;
            request.custom_animation.animate_to_death = animate_to_death;
            request.custom_animation.alignment_and_position_valid = false;
            request.custom_animation.hold_last_frame = true;
            if (valid_point_ref(point_ref))
            {
                cs_point *point = TAG_BLOCK_GET_ELEMENT(&cs_get_point_set((unsigned short)(point_ref >> 16))->point_data, (unsigned short)point_ref, cs_point);
                ai_point_get_position(&point->position, &request.custom_animation.position);
                vector3d_from_euler_angles2d(&request.custom_animation.alignment, &point->facing);
                request.custom_animation.alignment.k = 0.0f;
                if (normalize3d(&request.custom_animation.alignment) > 0.0f)
                    request.custom_animation.alignment_and_position_valid = true;
            }
            if (action_submit(actor->unit_index, &request))
            {
                command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
                if (!looping)
                    cs_initialize_command(cs_index, _ai_atom_custom_animation, blocking);
                script->script_initiated_custom_animation = true;
            }
        }
    }
}


// @address 0x36504 k_scripted_sound_default_decibels

static __forceinline void ai_atom_scripting_actor_suppress_shooting(long actor_index, short ticks)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    if (actor->suppress_shooting_ticks < ticks)
        actor->suppress_shooting_ticks = ticks;
}

// @address 0x52c9e8 ?ai_scripting_play_sound_internal@@YAMJJ_NJJMM@Z
float ai_scripting_play_sound_internal(
    long actor_index, long cs_index, bool blocking, long sound_definition_index, long sound_effect_id, float blocking_fraction, float sound_scale)
{
    actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
    float duration;
    {
        float playing_time = 0.0f;
        scripted_sound_new_internal(sound_definition_index, actor->unit_index, sound_scale,
            k_scripted_sound_default_decibels, k_scripted_sound_default_decibels, sound_effect_id, &playing_time);
#if !defined(_XBOX) || defined(__clang__)
        simulation_campaign_state_record_line(actor->unit_index, sound_definition_index, sound_effect_id, sound_scale);
#endif
        duration = playing_time * blocking_fraction;
    }
    long ticks = (long)((float)tls_game_time_globals()->tick_rate * duration + 0.5f);
    if (cs_index != -1)
    {
        cs_command *command = cs_initialize_command(cs_index, _ai_atom_play_sound, blocking);
        command->parameter1 = (float)ticks;
    }
    else
    {
        ai_atom_scripting_actor_suppress_shooting(actor_index, (short)ticks);
    }
    return duration;
}


// @address 0x52d270 ?cs_posture_set@@YAXJJJ_N@Z
void cs_posture_set(long actor_index, long cs_index, long posture_name, bool immediate)
{
    if (cs_index != -1 && actor_index != -1)
    {
        actor_datum *actor = datum_get<actor_datum>(tls_actor_data(), actor_index);
        if (actor->unit_index != -1)
        {
            s_posture_info *info = posture_info_get_by_name(posture_name);
            if (info)
            {
                action_request request;
                ai_atom_scripting_action_request_clear(&request);
                request.posture.point_and_alignment_valid = false;
                request.posture.mode_name = posture_name;
                request.posture.immediate = immediate;
                request.type = _action_posture;
                request.posture.use_posture_physics = info->use_posture_physics;
                if (action_submit(actor->unit_index, &request))
                {
                    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
                    script->script_initiated_posture = true;
                }
            }
        }
    }
}
