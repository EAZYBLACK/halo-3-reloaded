// ailibxbox/ai_atoms.obj: from the records 0xb71f8 0x565048 0x565068 0x565088 0x5650c0 0x565518 0x5656d8 0x5659b0 0x565ae8 0x565cc0 0x565f50 0x565fb0 0x566388 0x5664f8 0x566530 0x566708 0x5667c0 0x5669e8 0x566b18 0x566ba0 0x566bd8 0x566ca8 0x566cf0 0x566d88 0x566e08 0x566e48 0x566eb0 0x566ef0 0x566fd0 0x567088 0x567160 0x5675d8 0x567630 0x567668 0x5676c0 0x567718 0x5678a8 0x567908 0x567a00
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "units/action_request.h"
#include "objects/object_header.h"
#include "memory/data_types.h"
#include "math/matrix_math_types.h"
#include "math/real_math_types.h"
#include "math/real_math.h"
#include "ai/sector_ref.h"
#include "units/motor_enums.h"
#include "units/motor_program_state.h"
#include "motor/mover_inline.h"
#include "ai/ai_point3d.h"
#include "ai/cl_engine.h"
#include "game/game_types.h"
// @address 0xb0318 ?action_executing@@YA_NJW4e_action@@@Z
// @address 0xc6fe0 ?cs_approach_reset@@YAXJ@Z
// @address 0x57ef18 ?custom_animation_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x57f840 ?move_direction_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x57f978 ?cs_directmovement_update_facing@@YAXJJPAUs_atom_control@@@Z
// @address 0x57fb50 ?move_direction_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x580218 ?grenade_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x5809a8 ?vehicle_atom_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x580a30 ?vehicle_atom_handle_deleted_object@@YAXJJJ@Z
// @address 0x580b38 ?recording_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x580c98 ?vocalize_atom_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x580cd8 ?die_atom_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x580d40 ?behavior_atom_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x580d80 ?formation_atom_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x580e60 ?deploy_atom_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x580f18 ?approach_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
// @address 0x581468 ?approach_atom_end@@YAXJJPAUs_atom_control@@J@Z
// @address 0x5814c0 ?approach_atom_handle_deleted_object@@YAXJJJ@Z

#include "cseries/cseries.h"
#include <string.h>
#include <math.h>
#include "game/game_time_types.h"
#include "objects/object_datum.h"
#include "tag_files/tag_types.h"
#include "motor/action_system.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "units/units.h"
#include "ai/actor_combat.h"
#include "ai/actor_moving.h"
#include "ai/ai_vehicles.h"
#include "ai/behavior.h"
#include "ai/joint_behavior.h"
#include "cutscene/recorded_animations.h"
#include "units/unit_dialogue.h"
#include "units/unit_speech_item.h"
#include "ai/ai_atoms.h"
#include "ai/cl_engine_data.h"
#include "ai/pathfinding_utilities.h"
#include "memory/data.h"
#include "ai/actor_datum.h"
#include "scenario/scenario_tag.h"
#include "game/player_types.h"
#include "units/unit_types.h"
#include "units/unit_dialogue_datum_types.h"
#include "cache/cache_files.h"
#include "memory/tls_globals.h"
#include "ai/command_script_data.h"
#include "hs/hs_unit_seats.h"
#include "units/unit_seat_source.h"
#include "units/unit_seat.h"
#include "scenario/scenario.h"
#include "ai/ai_reference_frame.h"
#include "ai/cs_scenario_definitions.h"
#include <stdlib.h>



struct path_state;


#include "ai/unit_dialogue_types.h"


typedef char check_orders_size[sizeof(c_destination_orders) == 0x68 ? 1 : -1];
typedef char check_actor_size[sizeof(actor_datum) == 0xA8C ? 1 : -1];




#include "units/biped_definitions.h"
#include "units/unit_seat_flags.h"



static __forceinline void ai_atoms_action_request_clear(action_request *request)
{
    memset(request, 0, sizeof(*request));
}

static __forceinline long ai_atoms_seconds_to_ticks_round(float seconds)
{
    return (long)(seconds * (float)TLS_GAME_TIME_GLOBALS->tick_rate + 0.5f);
}

static __forceinline long ai_atoms_seconds_to_ticks(long seconds)
{
    return seconds * TLS_GAME_TIME_GLOBALS->tick_rate;
}



static __forceinline void ai_atoms_path_result_reset(long actor_index, bool reset_time)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    actor->path.valid = 0;
    actor->path.ignorable_object_index = -1;
    actor->path.ignorable_object_flags.clear();
    if (reset_time)
    {
        actor->path_error_stage = _path_error_stage_none;
        actor->path_error_num_thresholds = 0;
    }
}

static __forceinline void ai_atoms_actor_path_clear(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    ai_atoms_path_result_reset(actor_index, true);
    actor->path_status = _path_status_undefined;
    actor->destination_orders.clear();
}

void cs_approach_reset(long cs_index)
{
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    if (script->approach_pending || script->approach_object_index != -1)
    {
        script->approach_pending = false;
        script->approach_object_index = -1;
        script->approach_within_range = false;
        script->aim_at_target = false;
        script->look_at_target = false;
    }
}

// @address 0x57eed8 ?pause_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool pause_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    simple_control->pause_timer = (short)command->parameter1;
    return true;
}

// @address 0x57eef8 ?pause_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short pause_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    long result;
    if (simple_control->pause_timer <= 0)
        result = _cs_finished;
    else
        result = _cs_executing;
    return result;
}

short custom_animation_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    return ((unsigned char)action_executing(object_index, _action_custom_animation) != 0 ? -1 : 0) & 2;
}

bool move_direction_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    object_get_origin(object_index, &simple_control->directmovement_start_position);
    vector3d_from_angle(&simple_control->directmovement_vector, command->parameter2 * 0.017453292f);
    simple_control->simple_control_flags |= FLAG(_simple_control_directmovement_bit);
    simple_control->directmovement_facing = -1;
    if (command->atom_modifier >= 0 && command->atom_modifier <= _ai_atom_move_direction_modifier_backward)
    {
        switch (command->atom_modifier)
        {
        case _ai_atom_move_direction_modifier_forward:
            simple_control->directmovement_facing = _biped_facing_forward;
            break;
        case _ai_atom_move_direction_modifier_left:
            simple_control->directmovement_facing = _biped_facing_left;
            break;
        case _ai_atom_move_direction_modifier_right:
            simple_control->directmovement_facing = _biped_facing_right;
            break;
        case _ai_atom_move_direction_modifier_backward:
            simple_control->directmovement_facing = _biped_facing_backward;
            break;
        }
    }
    if (actor->unit_index == object_index)
        ai_atoms_actor_path_clear(actor_index);
    simple_control->simple_control_flags = (simple_control->simple_control_flags & ~(FLAG(_simple_control_directmovement_bit) |
        FLAG(_simple_control_directmovement_update_continuously_bit))) | (1 << _simple_control_directmovement_bit);
    return true;
}

// @address 0x57f978 ?cs_directmovement_update_facing@@YAXJJPAUs_atom_control@@@Z
void cs_directmovement_update_facing(long actor_index, long unit_index, s_atom_control *simple_control)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    long facing;
    real_vector3d direction;
    if (unit_index == actor->unit_index)
        direction = actor->facing_vector;
    else
        ::object_get_orientation(unit_index, &direction, 0);
    facing = simple_control->directmovement_facing;
    switch (facing)
    {
    case _biped_facing_forward:
        simple_control->directmovement_vector = direction;
        break;
    case _biped_facing_backward:
        negate_vector3d(&direction, &simple_control->directmovement_vector);
        break;
    case _biped_facing_left:
    case _biped_facing_right:
    {
        const real_vector3d up = { 0.0f, 0.0f, 1.0f };
        real_vector3d perpendicular;
        cross_product3d(&up, &direction, &perpendicular);
        if (::normalize3d(&perpendicular) == 0.0f)
        {
            object_datum *object = (object_datum *)object_get_and_verify_type(unit_index, _object_mask_all);
            cross_product3d(&object->up, &direction, &perpendicular);
            if (::normalize3d(&perpendicular) == 0.0f)
                perpendicular = global_identity4x3->forward;
        }
        if (facing == _biped_facing_left)
            simple_control->directmovement_vector = perpendicular;
        else
            negate_vector3d(&perpendicular, &simple_control->directmovement_vector);
        break;
    }
    }
}

// @address 0x57fb50 ?move_direction_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short move_direction_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    short result = _cs_executing;
    real_point3d origin;
    real_vector3d displacement;
    object_get_origin(object_index, &origin);
    vector_from_points3d(&simple_control->directmovement_start_position, &origin, &displacement);
    float distance = dot_product3d(&displacement, &simple_control->directmovement_vector);
    if (distance > command->parameter1)
        result = _cs_finished;
    if (simple_control->simple_control_flags & FLAG(_simple_control_directmovement_update_continuously_bit))
        cs_directmovement_update_facing(actor_index, object_index, simple_control);
    if (!actor->swarm)
    {
        actor->override_movement_direction = true;
        actor->override_movement_direction_vector = simple_control->directmovement_vector;
    }
    if (!actor->swarm)
    {
        unit_datum *unit = (unit_datum *)object_get_and_verify_type(object_index, NONE);
        const real_vector3d *up;
        if (mover_has_variable_camera_up(object_index))
            up = &unit->object.up;
        else
            up = &global_identity4x3->up;
        real_vector3d movement;
        switch (simple_control->directmovement_facing)
        {
        case _biped_facing_forward:
            movement = simple_control->directmovement_vector;
            break;
        case _biped_facing_left:
            cross_product3d(up, &simple_control->directmovement_vector, &movement);
            normalize3d(&movement);
            break;
        case _biped_facing_right:
            cross_product3d(&simple_control->directmovement_vector, up, &movement);
            normalize3d(&movement);
            break;
        case _biped_facing_backward:
            scale_vector3d(&simple_control->directmovement_vector, -1.0f, &movement);
            break;
        }
        actor->aim_type = _aim_type_facing_fixed;
        actor->aim_direction.to_vector(&movement);
    }
    return result;
}

// @address 0x57fde0 ?move_towards_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool move_towards_start(long actor_index, long atom_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    bool result = false;
    long object_index = command->ref_index;
    if (object_index != -1 && object_try_and_get_and_verify_type(object_index, _object_mask_all) != 0)
    {
        result = true;
        simple_control->object_index = object_index;
    }
    simple_control->simple_control_flags |= FLAG(_simple_control_move_towards_bit);
    return result;
}

// @address 0x580218 ?grenade_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short grenade_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    if (script->grenade_throw_started)
    {
        simple_control->pause_timer = (short)((actor->grenade_request_ticks > 0 || action_executing(actor->unit_index, _action_grenade))
            ? ai_atoms_seconds_to_ticks(1) : 0);
    }
    else if (!motor_animation_busy(object_index))
    {
        if (::actor_combat_plan_grenade_trajectory(actor_index, script->grenade_throw_trajectory_type, &script->grenade_target, -1, -1, FLAG(_plan_grenade_scripted_bit)))
            script->grenade_throw_started = true;
    }
    return simple_control->pause_timer != 0 ? _cs_executing : _cs_finished;
}

// @address 0x580388 ?actor_is_using_equipment@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short actor_is_using_equipment(long actor_index, long object_index, cs_command *command, s_atom_control *control, long command_index)
{
    return ((unsigned char)action_executing(object_index, _action_equipment) != 0 ? -1 : 0) & 2;
}

// @address 0x580598 ?jump_targeted_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool jump_targeted_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    bool result = false;
    actor_datum *a = datum_get<actor_datum>(actor_data, actor_index);
    if (object_index != a->unit_index || a->root_vehicle_index == -1)
    {
        simple_control->simple_control_flags = (simple_control->simple_control_flags & ~(7 << 5)) | (5 << 5);
        simple_control->jump_delay_ticks = 0;
        simple_control->directmovement_vector.i = command->parameter1;
        simple_control->directmovement_vector.j = command->parameter2;
        simple_control->pause_timer = (short)ai_atoms_seconds_to_ticks_round(2.0f);
        result = true;
    }
    return result;
}


// @address 0x580878 ?vehicle_atom_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool vehicle_atom_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    bool result = false;
    if (command->ref_index != -1)
    {
        actor_attach_to_vehicle(actor_index, command->ref_index, true);
        if (command->ref_index2 != -1)
        {
            actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
            unit_seat_source seats[64];
            short count = (short)hs_get_unit_seats(command->ref_index, command->ref_index2, _vehicle_seat_desire_any,
                _unit_seat_empty, seats, 64);
            for (short i = 0; i < count; ++i)
            {
                unit_seat_source *seat = &seats[i];
                long vehicle_index = seat->unit_index;
                if (vehicle_index != -1)
                {
                    short seat_index = seat->seat_index;
                    if (seat_index != -1 && unit_has_seat_entrance_animation(actor->unit_index, vehicle_index, seat_index)
                        && ::unit_seat_get_occupant(vehicle_index, seat_index) == -1
                        && !(_rotl(seat->seat->flags, 32 - _unit_seat_boarding_bit) & 1))
                    {
                        actor_attach_to_seat(actor_index, seat->unit_index, seat->seat_index, 0.0f, true);
                        result = true;
                        break;
                    }
                }
            }
        }
        else
            result = true;
    }
    return result;
}

short vehicle_atom_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    short result = _cs_executing;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (!(simple_control->simple_control_flags & FLAG(_simple_control_executing_behavior)) && actor->root_vehicle_index == -1)
    {
        if (actor->attachment_status == _vehicle_attachment_locked && actor->attached_seat_unit_index != -1 && actor->attached_seat_index_unsigned != 0xffff)
        {
            *global_new_behavior = _enter_vehicle_behavior;
            simple_control->simple_control_flags |= FLAG(_simple_control_executing_behavior);
        }
    }
    else
        result = _cs_finished;
    return result;
}

void vehicle_atom_handle_deleted_object(long actor_index, long cs_index, long deleted_object_index)
{
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    cs_command *vehicle = &script->command[0];
    if (vehicle->ref_index != deleted_object_index)
        return;
    vehicle->ref_index = -1;
}

short recording_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    short result = _cs_finished;
    if (recorded_animation_controlling_unit(object_index))
        result = _cs_executing;
    return result;
}

// @address 0x580b80 ?action_atom_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short action_atom_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    short result = _cs_finished;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    if (actor->actions.m_ai_action != _ai_action_none && actor->actions.m_ai_action == _ai_action_animation)
        result = _cs_executing;
    else if (actor->unit_index != -1 && motor_animation_busy(actor->unit_index))
        result = _cs_executing;
    return result;
}

// @address 0x580c18 ?vocalize_atom_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool vocalize_atom_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    unit_speech_item speech;
    memset(&speech, 0, sizeof(speech));
    speech.priority = _dialogue_priority_scripted;
    speech.vocalization_index = command->atom_modifier;
    speech.ai_notification_delay = 0;
    speech.pause_time = 0;
    speech.sound_definition_index = -1;
    speech.vocalization_record_index = -1;
    speech.ai.dialogue_index = -1;
    speech.ai.listener_object_index = -1;
    speech.ai.information_data.information_type = -1;
    ::unit_speak(object_index, &speech);
    return true;
}

static __forceinline void ai_atoms_action_construct(c_ai_action *action)
{
    memset(&action->m_alignment, 0, sizeof(action->m_alignment));
    memset(action, 0, sizeof(*action));
}
static __forceinline void ai_atoms_orders_construct(c_destination_orders *orders)
{
    ai_atoms_action_construct(&orders->m_destination_action);
    memset(orders, 0, sizeof(*orders));
}

static __forceinline void ai_atoms_actor_stop_path(long actor_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    bool moving = false;
    if (actor->path.valid != 0 && actor->path_status == _path_status_executing)
        moving = true;
    if (moving)
        ai_atoms_actor_path_clear(actor_index);
}

// @address 0x580f18 ?approach_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool approach_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    actor_find_pathfinding_location(actor_index);
    float radius = script->approach_max_distance_sq;
    script->approach_within_range = false;
    script->approach_pending = true;
    if (radius <= 0.0f)
        script->approach_max_distance_sq = 16.0f;
    float path_radius = script->approach_max_distance_sq;
    if (script->approach_follow_distance_sq < path_radius)
        script->approach_follow_distance_sq = (sqrtf(path_radius) + 2.0f) * (sqrtf(path_radius) + 2.0f);
    ai_atoms_actor_path_clear(actor_index);
    return true;
}
// @address 0x580ff0 ?approach_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short approach_update(long actor_index, long unit_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    short result = _cs_executing;
    bool proceed = false;
    real_point3d origin;
    if (script->approach_pending)
    {
        if (script->approach_object_index == -1)
        {
            float best_distance = script->approach_max_distance_sq;
            c_data_iterator<player_datum> iterator;
            iterator.m_iterator.data = tls_player_data();
            iterator.m_iterator.absolute_index = -1;
            iterator.m_iterator.index = -1;
            while (iterator.next())
            {
                long object_index = iterator.get_datum()->unit_index;
                if (object_index != -1)
                {
                    object_get_origin(object_index, &origin);
                    float dist_sq = distance_squared3d(&actor->position.body_position, &origin);
                    if (dist_sq < best_distance)
                    {
                        best_distance = dist_sq;
                        script->approach_object_index = object_index;
                    }
                }
            }
            if (script->approach_object_index != -1)
            {
                script->aim_at_target = true;
                script->aim_target.type = _cs_target_specification_object;
                script->aim_target.index = script->approach_object_index;
                script->look_at_target = true;
                script->look_target.type = _cs_target_specification_object;
                script->look_target.index = script->approach_object_index;
                script->face_lower_weapon = true;
            }
        }
        if (script->approach_object_index != -1)
        {
            object_get_origin(script->approach_object_index, &origin);
            float dist_sq = distance_squared3d(&actor->position.body_position, &origin);
            if (dist_sq < script->approach_max_distance_sq)
                script->approach_pending = false;
        }
    }
    if (!script->approach_pending)
    {
        proceed = true;
        if (script->approach_object_index != -1)
        {
            object_get_origin(script->approach_object_index, &origin);
            float dist_sq = distance_squared3d(&actor->position.body_position, &origin);
            if (dist_sq < script->approach_distance_sq)
            {
                proceed = false;
                ai_atoms_actor_stop_path(actor_index);
                if (!script->approach_within_range)
                {
                    script->approach_within_range = true;
                    command->flags &= ~FLAG(_cs_command_blocking_bit);
                }
            }
            else
            {
                if (dist_sq > script->approach_follow_distance_sq)
                {
                    proceed = false;
                    script->approach_pending = true;
                }
            }
        }
        else
        {
            result = _cs_finished;
        }
    }
    if (proceed && actor->pathfinding_timeslice && script->approach_object_index != -1)
    {
        long target_object = -1;
        c_ai_point3d point;
        c_sector_ref sector;
        bool destination_found = false;
        s_object_header *header = object_header_get(script->approach_object_index);
        if (((1 << header->object_type) & _object_mask_unit) != 0)
        {
            unit_datum *seat_object = (unit_datum *)header->datum;
            if (!actor->flying)
            {
                if (seat_object->unit.parent_seat_index != -1)
                {
                    bool valid = false;
                    if (unit_get_best_seat_entrance_animation(actor->unit_index, seat_object->object.parent_object_index,
                        seat_object->unit.parent_seat_index,
                            &point.m_point, &origin) == -1)
                        object_get_origin(script->approach_object_index, &origin);
                    if (vehicle_find_destination(actor_index, seat_object->object.parent_object_index, &origin, &point, &sector, &valid, false))
                    {
                        destination_found = true;
                        target_object = valid ? -1 : seat_object->object.parent_object_index;
                    }
                }
            }
        }
        if (!destination_found)
        {
            object_get_pathfinding_location(script->approach_object_index, &sector, &point);
            if (actor->flying)
            {
                s_object_header *header2 = object_header_get(script->approach_object_index);
                if (((1 << header2->object_type) & _object_mask_unit) != 0)
                    unit_get_head_position(script->approach_object_index, &origin);
                else
                    object_get_center_of_mass(script->approach_object_index, &origin);
                ai_reference_frame_inverse_transform_point(point.attachment_index, &origin, &point.m_point);
            }
            target_object = script->approach_object_index;
        }
        c_destination_orders orders;
        ai_atoms_orders_construct(&orders);
        if (actor->flying)
            orders.to_air_point(&point);
        else
            orders.to_point(&point, &sector);
        float stop_distance_squared = script->approach_distance_sq;
        orders.m_ignore_target_object_index = target_object;
        if (stop_distance_squared > 0.0f)
            orders.m_destination_tolerance = sqrtf(stop_distance_squared) * 0.75f;
        actor_move(actor_index, &orders, 0);
    }
    return result;
}

short vocalize_atom_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    s_unit_dialogue_datum *unit = (s_unit_dialogue_datum *)object_get_and_verify_type(object_index, _object_mask_biped);
    s_unit_speech *dialogue = (s_unit_speech *)((char *)unit + unit->dialogue_offset);
    return (dialogue->current.priority == _dialogue_priority_scripted) ? _cs_executing : _cs_finished;
}

bool die_atom_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    object_datum *unit = (object_datum *)object_get_and_verify_type(object_index, _object_mask_biped);
    if (command->atom_modifier == _ai_atom_move_direction_modifier_left)
        unit->damage_flags |= FLAG(_object_die_act_of_god_silent_bit);
    else
        unit->damage_flags |= FLAG(_object_die_act_of_god_bit);
    object_wake(object_index);
    return true;
}

short behavior_atom_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    short result = _cs_executing;
    short flags = simple_control->simple_control_flags;
    if (flags & FLAG(_simple_control_executing_behavior))
        result = _cs_finished;
    else
    {
        simple_control->simple_control_flags = flags | FLAG(_simple_control_executing_behavior);
        *global_new_behavior = command->atom_modifier;
    }
    return result;
}



// March 82fb02e8 calls behavior_formation_setup (82ee8ce0).
inline void ai_atoms_formation_setup(long actor_index, short formation, long ai_index,
    long point_ref, long seat, c_formation_data *state)
{
    state->type = formation;
    state->valid = 1;
    state->ai_index = ai_index;
    state->point_ref = point_ref;
    state->point_ref_destination = seat;
}

// @address 0x580d80 ?formation_atom_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short formation_atom_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    short result = _cs_executing;
    if (simple_control->simple_control_flags & FLAG(_simple_control_executing_behavior))
        result = _cs_finished;
    else
    {
        long point = command->ref_index;
        if (valid_point_ref(point))
        {
            long seat = command->ref_index2;
            if (valid_point_ref(seat))
            {
                c_formation_data *state = (c_formation_data *)global_new_state_data;
                ai_atoms_formation_setup(actor_index, command->atom_modifier, command->integer_parameter1,
                    command->ref_index, command->ref_index2, state);
                simple_control->simple_control_flags |= FLAG(_simple_control_executing_behavior);
                *global_new_behavior = _formation_behavior;
            }
            else
                result = _cs_failed;
        }
        else
            result = _cs_failed;
    }
    return result;
}

short deploy_atom_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    short result = _cs_executing;
    if (simple_control->simple_control_flags & FLAG(_simple_control_executing_behavior))
        result = _cs_finished;
    else
    {
        long target = command->ref_index;
        if (valid_point_ref(target))
        {
            c_deploy_turret_data *request = ((c_deploy_turret_data *)global_new_state_data);
            if (valid_point_ref(target))
            {
                request->scripted_cs_index = target;
                request->scripted_cs_index_valid = 1;
            }
            simple_control->simple_control_flags |= FLAG(_simple_control_executing_behavior);
            *global_new_behavior = _deploy_turret_behavior;
        }
        else
            result = _cs_failed;
    }
    return result;
}

void approach_atom_end(long actor_index, long object_index, s_atom_control *simple_control, long cs_index)
{
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    if (!script->approach_pending && script->approach_object_index == -1)
        return;
    script->approach_pending = false;
    script->approach_object_index = -1;
    script->approach_within_range = false;
    script->aim_at_target = false;
    script->look_at_target = false;
}

void approach_atom_handle_deleted_object(long actor_index, long cs_index, long deleted_object_index)
{
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    if (script->approach_object_index != deleted_object_index)
        return;
    cs_approach_reset(cs_index);
}

// @address 0x5814f8 ?melee_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short melee_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    unsigned char executing = action_executing(datum_get<actor_datum>(actor_data, actor_index)->unit_index, _action_melee_ai);
    return (executing != '\0') ? _cs_executing : _cs_finished;
}

// @address 0x581550 ?smash_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short smash_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    unsigned char executing = action_executing(datum_get<actor_datum>(actor_data, actor_index)->unit_index, _action_smash);
    return (executing != '\0') ? _cs_executing : _cs_finished;
}

struct s_attached_point;
// @address 0x57ef50 ?cs_movement_perform@@YA_NJPAUcs_command@@JPA_N@Z
bool cs_movement_perform(long actor_index, cs_command *current_command, long cs_index, bool *exiting_vehicle)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    bool v = false;
    if (valid_point_ref(current_command->ref_index))
    {
        long unit = actor->unit_index;
        v = true;
        long point_index = current_command->ref_index & 0xffff;
        cs_point_set *set = cs_get_point_set((current_command->ref_index >> 16) & 0xffff);
        cs_point *point = TAG_BLOCK_GET_ELEMENT(&set->point_data, point_index, cs_point);
        if (unit != -1)
        {
            c_destination_orders orders;
            ai_atoms_orders_construct(&orders);
            bool air = current_command->atom_type == _ai_atom_go_by || current_command->atom_type == _ai_atom_fly_by;
            actor->ignore_obstacles = script->ignore_obstacles;
            long vehicle = actor->root_vehicle_index;
            if (vehicle != -1 && !actor->driver)
            {
                if (!action_executing(unit, _action_vehicle_exit))
                {
                    bool flag = false;
                    if (ai_vehicle_get_driver(vehicle, (e_game_team)actor->team_index) == -1
                        && ((unit_datum *)object_get_and_verify_type(actor->root_vehicle_index, NONE))->unit.motion_control_unit_index == -1)
                        flag = true;
                    if (flag)
                    {
                        action_submit(actor->unit_index, _action_vehicle_exit);
                        *exiting_vehicle = true;
                    }
                }
                else
                    *exiting_vehicle = true;
            }
            switch (current_command->atom_type)
            {
            case _ai_atom_fly_to:
            case _ai_atom_fly_by:
            case _ai_atom_fly_to_and_face:
                orders.to_air_point(&point->position);
                orders.m_flags.set(_destination_keep_moving_bit, air);
                orders.m_destination_tolerance = current_command->parameter1;
                break;
            case _ai_atom_go_to:
            case _ai_atom_go_by:
            case _ai_atom_go_to_and_face:
            {
                c_sector_ref *sector = &point->sector_ref;
                if (sector->valid())
                {
                    bool set_radius = air | (current_command->parameter1 != 0.0f);
                    orders.to_point(&point->position, sector);
                    if (set_radius)
                        orders.m_flags.m_storage |= FLAG(_destination_keep_moving_bit);
                    else
                        orders.m_flags.m_storage &= ~FLAG(_destination_keep_moving_bit);
                    if (set_radius)
                        orders.m_scripted_goal_throttle = current_command->parameter1;
                }
                else
                    v = false;
                break;
            }
            case _ai_atom_go_to_and_posture:
            {
                c_sector_ref *sector = &point->sector_ref;
                if (sector->valid())
                {
                    real_vector3d euler;
                    vector3d_from_euler_angles2d(&euler, &point->facing);
                    orders.to_point(&point->position, sector);
                    v = orders.posture(actor_index, &point->position, &euler, current_command->ref_index2);
                }
                else
                    v = false;
                break;
            }
            default:
                break;
            }
            if (v)
            {
                signed char type = current_command->atom_type;
                if (type >= _ai_atom_go_by && (type <= _ai_atom_go_to_and_face || type == _ai_atom_fly_to_and_face) && valid_point_ref(current_command->ref_index2))
                {
                    cs_point_set *seat_set = cs_get_point_set((current_command->ref_index2 >> 16) & 0xffff);
                    cs_point *seat_point = TAG_BLOCK_GET_ELEMENT(&seat_set->point_data, current_command->ref_index2 & 0xffff, cs_point);
                    ai_vector_from_points3d(&point->position, &seat_point->position, &orders.m_destination_facing);
                    if (normalize3d(&orders.m_destination_facing) != 0.0f)
                    {
                        if (type == _ai_atom_go_by)
                            orders.m_flags.m_storage |= FLAG(_destination_desired_facing_go_by_bit);
                        else
                            orders.m_flags.m_storage |= FLAG(_destination_desired_facing_valid_bit);
                    }
                }
                v = actor_move(actor_index, &orders, 0);
                if (v)
                    actor->flags &= ~FLAG(_actor_control_walk_path_bit);
            }
        }
    }
    return v;
}
// @address 0x57f3a8 ?move_atom_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool move_atom_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    bool valid = true;
    bool result = false;
    if (!valid_point_ref(command->ref_index))
        valid = false;
    else if (command->atom_type >= _ai_atom_go_by && (command->atom_type <= _ai_atom_go_to_and_face || command->atom_type == _ai_atom_fly_to_and_face))
    {
        if (!valid_point_ref(command->ref_index2))
            valid = false;
    }
    if (valid)
    {
        if (actor->swarm_index != NONE)
        {
            if (command->atom_type == _ai_atom_go_to)
            {
                long point_index = command->ref_index & 0xffff;
                cs_point_set *set = cs_get_point_set((command->ref_index >> 16) & 0xffff);
                simple_control->point = TAG_BLOCK_GET_ELEMENT(&set->point_data, point_index, cs_point)->position;
                simple_control->simple_control_flags |= FLAG(_simple_control_point_destination);
                result = true;
            }
        }
        else
        {
            bool failed = false;
            if (command->atom_type == _ai_atom_go_to_and_face)
                simple_control->pause_timer = 0;
            if (cs_movement_perform(actor_index, command, cs_index, &failed))
            {
                simple_control->simple_control_flags |= FLAG(_simple_control_started_path_bit);
                result = true;
            }
            else if (script->failsafe_pathfinding || failed)
            {
                simple_control->simple_control_flags &= ~FLAG(_simple_control_started_path_bit);
                result = true;
            }
        }
    }
    return result;
}

// @address 0x581738 ?swarm_to_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short swarm_to_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    real_point3d origin;
    object_get_origin(object_index, &origin);
    float distance = sqrtf(::ai_distance_squared3d((c_ai_point3d const *)((const s_attached_point *)&simple_control->jump_delay_ticks),
        (real_point3d const *)&origin));
    short result = distance > simple_control->directmovement_start_position.x ? _cs_executing : _cs_finished;
    return result;
}
// @address 0x581798 ?swarm_from_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool swarm_from_start(long actor_index,long object_index,cs_command *command,s_atom_control *simple_control,long cs_index)
{
 bool result=false;
 if(valid_point_ref(command->ref_index)) {
  long point_index=command->ref_index&0xffff;
  cs_point_set *set=cs_get_point_set((command->ref_index>>16)&0xffff);
  cs_point *point=TAG_BLOCK_GET_ELEMENT(&set->point_data, point_index, cs_point);
  object_get_origin(object_index,&simple_control->directmovement_start_position);
  ai_vector_from_points3d(&simple_control->directmovement_start_position,&point->position,&simple_control->directmovement_vector);
  scale_vector3d(&simple_control->directmovement_vector,-1.0f,&simple_control->directmovement_vector);
  if(normalize3d(&simple_control->directmovement_vector)>0.0f) {
   simple_control->jump_delay_ticks=-1;
   simple_control->simple_control_flags|=FLAG(_simple_control_directmovement_bit);
   simple_control->simple_control_flags&=~FLAG(_simple_control_directmovement_update_continuously_bit);
   result=true;
  }
 }
 return result;
}
// @address 0x581890 ?swarm_from_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short swarm_from_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    short result = _cs_executing;
    real_point3d origin;
    real_vector3d vec1;
    object_get_origin(object_index, &origin);
    vector_from_points3d(&simple_control->directmovement_start_position, &origin, &vec1);
    if (dot_product3d(&simple_control->directmovement_vector, &vec1) > command->parameter1)
        result = _cs_finished;
    return result;
}

static __forceinline bool ai_atoms_recording_name_matches(const char *name, const char *point_name)
{
    return ::csstricmp((char const *)(name), (char const *)(point_name)) == 0;
}

// @address 0x580a68 ?recording_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool recording_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    struct scenario *scenario = global_scenario;
    bool result = false;
    long point_index = command->ref_index;
    if (point_index >= 0 && point_index < scenario->ai_recording_references.count)
    {
        const char *point_name = ((char *)scenario->ai_recording_references.address) + (command->ref_index) * 40;
        short recording = -1;
        for (short i = 0; i < scenario->recorded_animations.count; i++)
        {
            if (ai_atoms_recording_name_matches(((char *)scenario->recorded_animations.address) + i * 64, point_name))
            {
                recording = i;
                break;
            }
        }
        if (recording != -1)
            result = recorded_animation_play_internal(object_index, recording, 0);
    }
    return result;
}

static const float ai_atoms_jump_delay = 0.5f;
static const float ai_atoms_jump_zero = 0.0f;
static const float ai_atoms_jump_low_threshold = 0.7f;

// @address 0x580650 ?jump_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short jump_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    short result = _cs_executing;
    short flags = simple_control->simple_control_flags;
    if (!(flags & FLAG(_simple_control_jump_bit)))
        result = _cs_finished;
    else
    {
        actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
        bool airborne = object_index == actor->unit_index ? actor->in_midair : true;
        long started = flags & FLAG(_simple_control_jump_jumped_bit);
        if (started && airborne)
            simple_control->pause_timer = 0;
        if (simple_control->pause_timer == 0)
            result = _cs_finished;
        else
        {
            bool face = false;
            if (simple_control->jump_delay_ticks > 0)
                --simple_control->jump_delay_ticks;
            if (started)
                face = simple_control->jump_delay_ticks > 0;
            else if (simple_control->jump_delay_ticks == 0 && !actor->in_midair && !motor_animation_busy(actor->unit_index))
            {
                real_vector2d direction = actor->facing_vector.xy;
                float magnitude = normalize2d(&direction);
                real_vector2d jump_direction;
                if (magnitude == ai_atoms_jump_zero)
                    jump_direction = *global_forward2d;
                else
                    jump_direction = direction;
                actor->order_jump = true;
                actor->order_jump_leap = simple_control->directmovement_vector.j < simple_control->directmovement_vector.i * ai_atoms_jump_low_threshold;
                actor->order_jump_alignment_vector = jump_direction;
                actor->order_jump_targeted = true;
                actor->order_jump_target_horizontal_vel = simple_control->directmovement_vector.i;
                actor->order_jump_target_vertical_vel = simple_control->directmovement_vector.j;
                actor->order_jump_target_pref_index = -1;
                flags = simple_control->simple_control_flags | FLAG(_simple_control_jump_jumped_bit);
                simple_control->simple_control_flags = flags;
                if (!(flags & FLAG(_simple_control_jump_targeted_bit)))
                {
                    float tick_rate = (float)TLS_GAME_TIME_GLOBALS->tick_rate;
                    float ticks = ai_atoms_jump_delay * tick_rate;
                    simple_control->jump_delay_ticks = (short)(long)(ticks + 0.5f);
                }
            }
            else
                face = true;
            if (face)
            {
                actor->override_movement_direction = true;
                actor->override_movement_direction_vector = actor->facing_vector;
            }
        }
    }
    return result;
}

static __forceinline long ai_atoms_move_facing(short mode, const command_script_datum *script)
{
    if (mode == _path_status_finished || (mode == _path_status_failed && !script->failsafe_pathfinding))
        return true;
    return false;
}

static __forceinline float ai_atoms_move_dot(const real_vector2d *direction, const real_vector3d *facing)
{
    return direction->i * facing->i + direction->j * facing->j;
}

// @address 0x57f568 ?move_atom_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short move_atom_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    short result = _cs_executing;
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    command_script_datum *script = datum_get<command_script_datum>(tls_command_script_data(), cs_index);
    if (actor->swarm_index != NONE)
    {
        if (command->atom_type == _ai_atom_go_to)
        {
            real_point3d origin;
            object_get_origin(object_index, &origin);
            if (ai_distance_squared3d((const c_ai_point3d *)&simple_control->jump_delay_ticks, &origin) < 1.0f)
                result = _cs_finished;
        }
        else
        {
            result = _cs_failed;
        }
        return result;
    }
    if ((simple_control->simple_control_flags & FLAG(_simple_control_started_path_bit)) == 0)
    {
        result = _cs_executing;
        if (actor->pathfinding_timeslice)
        {
            bool failed = false;
            if (cs_movement_perform(actor_index, command, cs_index, &failed))
                simple_control->simple_control_flags |= FLAG(_simple_control_started_path_bit);
            else if (!script->failsafe_pathfinding && !failed)
                result = _cs_failed;
        }
    }
    if ((simple_control->simple_control_flags & FLAG(_simple_control_started_path_bit)) != 0)
    {
        short mode = datum_get<actor_datum>(actor_data, actor_index)->path_status;
        unsigned char facing = (unsigned char)ai_atoms_move_facing(mode, script);
        if (facing)
        {
            unsigned long order_flag = _rotl((unsigned short)actor->destination_orders.m_flags.m_storage, 32 - _destination_desired_facing_valid_bit) & 1;
            if (order_flag != 0 && actor->vehicle_driver_type == _actor_vehicle_driver_none)
            {
                real_vector2d direction = actor->destination_orders.m_destination_facing.xy;
                float alignment = 1.0f;
                if (normalize2d(&direction) > 0.0f)
                    alignment = ai_atoms_move_dot(&direction, &actor->facing_vector);
                if (alignment < 0.984f)
                {
                    actor->look_type = _look_type_default;
                    facing = false;
                    actor->look_direction.to_vector(&actor->destination_orders.m_destination_facing);
                    actor->aim_type = _aim_type_facing_fixed;
                    actor->aim_direction.to_vector(&actor->destination_orders.m_destination_facing);
                    actor->move_face_exactly = 1;
                }
            }
        }
        if (facing)
        {
            actor_move_halt(actor_index);
            result = _cs_finished;
        }
        else
        {
            actor = datum_get<actor_datum>(actor_data, actor_index);
            if (actor->path_status != _path_status_finished)
            {
                bool clear = false;
                if (actor->path.valid != 0 && datum_get<actor_datum>(actor_data, actor_index)->path_status == _path_status_executing)
                    clear = true;
                if (!clear && actor->path_status != _path_status_failed)
                    simple_control->simple_control_flags &= ~FLAG(_simple_control_started_path_bit);
            }
        }
    }
    return result;
}

static const float ai_atoms_jump_delay_fraction = 0.33f;
// @rdata 0x82025034 ai_atoms_degrees_to_radians
static const float ai_atoms_degrees_to_radians = 0.017453292f;
static __forceinline bool ai_atoms_jump_object_airborne(long object_index)
{
    const object_datum *object = (const object_datum *)object_get_and_verify_type(object_index, _object_mask_biped);
    return object->parent_object_index == -1 &&
        dot_product3d(&object->translational_velocity, &object->forward) > 2.0f;
}
static __forceinline float ai_atoms_jump_cosine(float angle)
{
    return (float)cos((double)angle);
}
static __forceinline float ai_atoms_jump_sine(float angle)
{
    return (float)sin((double)angle);
}

static __forceinline float ai_atoms_jump_scale(float value, float scale)
{
    return value * scale;
}

static __forceinline float ai_atoms_jump_constant(const float *value);

// @address 0x5803c0 ?jump_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool jump_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    const actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    // match: 0x5803c0: the game-time slot named directly below; TLS_GAME_TIME_GLOBALS flips the cos/sin fmuls operand tie
    bool result = false;
    if (object_index != actor->unit_index || actor->root_vehicle_index == -1)
    {
        simple_control->simple_control_flags = (simple_control->simple_control_flags & ~(FLAG(_simple_control_jump_bit) |
            FLAG(_simple_control_jump_jumped_bit) | FLAG(_simple_control_jump_targeted_bit))) | FLAG(_simple_control_jump_bit);
        bool airborne = object_index == actor->unit_index ? (actor->flags & FLAG(_actor_control_moving_bit)) != 0 : ai_atoms_jump_object_airborne(object_index);
        simple_control->jump_delay_ticks = airborne
            ? 0
            : (long)((float)TLS_GAME_TIME_GLOBALS->tick_rate * ai_atoms_jump_constant(&ai_atoms_jump_delay_fraction) + 0.5f);
        simple_control->pause_timer = (short)(long)((float)TLS_GAME_TIME_GLOBALS->tick_rate * 2.0f + 0.5f);
        float cosine = ai_atoms_jump_cosine(ai_atoms_degrees_to_radians * command->parameter1);
        simple_control->directmovement_vector.i = ai_atoms_jump_scale(cosine, command->parameter2);
        float sine = ai_atoms_jump_sine(ai_atoms_degrees_to_radians * command->parameter1);
        simple_control->directmovement_vector.j = ai_atoms_jump_scale(sine, command->parameter2);
        if (simple_control->directmovement_vector.i < 0.0f)
            simple_control->jump_delay_ticks = 0;
        result = true;
    }
    return result;
}

static __forceinline float ai_atoms_jump_constant(const float * value)
{
    return *value;
}

// @rdata 0x82021784 ai_atoms_swarm_max_distance
static const float ai_atoms_swarm_max_distance = 3.4028234663852886e+38f;
// @rdata 0x82022574 ai_atoms_swarm_min_radius
static const float ai_atoms_swarm_min_radius = 0.3f;
static __forceinline unsigned long ai_atoms_swarm_random_next(unsigned long *seed)
{
    *seed = *seed * 1664525UL + 1013904223UL;
    return *seed >> 16;
}
static __forceinline float ai_atoms_swarm_random_real(unsigned long *seed)
{
    return (float)ai_atoms_swarm_random_next(seed) * 1.5259022e-05f;
}
static __forceinline float ai_atoms_swarm_random_range(unsigned long *seed, float minimum, float maximum)
{
    float random = ai_atoms_swarm_random_real(seed);
    return minimum + (maximum - minimum) * random;
}
// @address 0x5815a8 ?swarm_to_start@@YA_NJJPAUcs_command@@PAUs_atom_control@@J@Z
bool swarm_to_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    bool result = false;
    if (valid_point_set(command->ref_index))
    {
        short point_index = (short)command->ref_index;
        cs_point_set *point_set = cs_get_point_set((command->ref_index >> 16) & 0xffff);
        if (point_index == -1)
        {
            float closest_distance = ai_atoms_swarm_max_distance;
            real_point3d origin;
            object_get_origin(object_index, &origin);
            long point_count = point_set->point_data.count;
            short index = 0;
            if (point_count > 0)
            {
                cs_point *points = (cs_point *)point_set->point_data.address;
                do
                {
                    float distance = ai_distance_squared3d(&points[index].position, &origin);
                    if (distance < closest_distance)
                    {
                        closest_distance = distance;
                        point_index = index;
                    }
                    ++index;
                } while (index < point_count);
            }
        }
        if (point_index != -1)
        {
            const cs_point *point = TAG_BLOCK_GET_ELEMENT(&point_set->point_data, point_index, cs_point);
            simple_control->simple_control_flags |= FLAG(_simple_control_point_destination);
            simple_control->point = point->position;
            simple_control->directmovement_start_position.x = ai_atoms_swarm_random_range(tls_random_seed(), ai_atoms_swarm_min_radius, command->parameter1);
            result = true;
        }
    }
    return result;
}

// @rdata 0x82022578
static const float k_approach_zero = 0.0f;
// @rdata 0x82022e14
static const float k_approach_contact_distance = 0.4f;

static __forceinline object_datum *ai_atoms_approach_object_get(long index)
{
    return (object_datum *)object_get_and_verify_type(index, NONE);
}
static __forceinline long ai_atoms_approach_object_root(long index)
{
    long root = -1;
    while (index != -1)
    {
        root = index;
        index = ai_atoms_approach_object_get(index)->parent_object_index;
    }
    return root;
}

// @address 0x57fe40 ?move_towards_update@@YAFJJPAUcs_command@@PAUs_atom_control@@J@Z
short move_towards_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    actor_datum *actor = datum_get<actor_datum>(actor_data, actor_index);
    long target_index = simple_control->object_index;
    short result = _cs_executing;
    if (object_try_and_get_and_verify_type(target_index, _object_mask_all))
    {
        if (!actor->swarm)
        {
            real_point3d target;
            object_get_origin(target_index, &target);
            real_vector3d direction;
            direction.k = k_approach_zero;
            vector_from_points2d(&actor->position.body_position.xy, &target.xy, &direction.xy);
            float distance = normalize3d(&direction);
            actor->override_movement_direction = true;
            actor->override_movement_direction_vector = direction;
            if (command->bool_param2 && actor->unit_index != -1)
            {
                object_datum *unit = ai_atoms_approach_object_get(actor->unit_index);
                if (unit->parent_object_index == -1)
                {
                    long root = ai_atoms_approach_object_root(simple_control->object_index);
                    object_datum *target_object = ai_atoms_approach_object_get(root);
                    float radius = unit->bounding_sphere_radius;
                    float target_radius = target_object->bounding_sphere_radius;
                    if (((1 << unit->object_type) & _object_mask_biped) != 0)
                        radius = TAG_GET('bipd', biped_definition, unit->definition_index)->physics.collision_radius;
                    if (((1 << target_object->object_type) & _object_mask_biped) != 0)
                        target_radius = TAG_GET('bipd', biped_definition, target_object->definition_index)->physics.collision_radius;
                    if (distance - radius - target_radius < k_approach_contact_distance)
                    {
                        action_request request;
                        ai_atoms_action_request_clear(&request);
                        // match: 0x57fe40: the request is cleared a second time before its type is set.
                        memset(&request, 0, sizeof(request));
                        request.type = _action_melee_ai;
                        request.melee_ai.melee_direction = _unit_melee_direction_front;
                        request.melee_ai.align_facing = true;
                        request.melee_ai.alignment_vector = direction.xy;
                        action_submit(actor->unit_index, &request);
                    }
                }
            }
        }
    }
    else
        result = _cs_failed;
    return result;
}

#if !defined(_XBOX) || defined(__clang__)
// The Xbox link folds these bodies into shared "return true" (0x42d380) and "return 0" (0x42d298) code; the PC
// build needs them as functions of their own.
bool action_atom_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    return true;
}

bool custom_animation_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    return true;
}

bool melee_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    return true;
}

bool smash_start(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    return true;
}

short die_atom_update(long actor_index, long object_index, cs_command *command, s_atom_control *simple_control, long cs_index)
{
    return _cs_finished;
}

// unit_actor_try_use_equipment takes only the actor and unit; this gives it the atom start signature.
static bool equipment_atom_start(long actor_index, long unit_index, cs_command *command, s_atom_control *control, long command_index)
{
    return unit_actor_try_use_equipment(actor_index, unit_index) != 0;
}

// The image holds these 29 definitions 16 bytes apart from rva 0x72d094, in g_atom_definitions order.
s_atom_definition g_atom_pause = { pause_start, pause_update, 0, 0 };
s_atom_definition g_atom_go_to = { move_atom_start, move_atom_update, 0, 0 };
s_atom_definition g_atom_go_by = { move_atom_start, move_atom_update, 0, 0 };
s_atom_definition g_atom_go_to_and_face = { move_atom_start, move_atom_update, 0, 0 };
s_atom_definition g_atom_go_to_and_posture = { move_atom_start, move_atom_update, 0, 0 };
s_atom_definition g_atom_move_direction = { move_direction_start, move_direction_update, 0, 0 };
s_atom_definition g_atom_approach_object = { move_towards_start, move_towards_update, 0, 0 };
s_atom_definition g_atom_grenade = { grenade_start, grenade_update, 0, 0 };
s_atom_definition g_atom_equipment = { equipment_atom_start, actor_is_using_equipment, 0, 0 };
s_atom_definition g_atom_vehicle = { vehicle_atom_start, vehicle_atom_update, 0, vehicle_atom_handle_deleted_object };
s_atom_definition g_atom_jump = { jump_start, jump_update, 0, 0 };
s_atom_definition g_atom_targeted_jump = { jump_targeted_start, jump_update, 0, 0 };
s_atom_definition g_atom_recording = { recording_start, recording_update, 0, 0 };
s_atom_definition g_atom_action = { action_atom_start, action_atom_update, 0, 0 };
s_atom_definition g_atom_vocalize = { vocalize_atom_start, vocalize_atom_update, 0, 0 };
s_atom_definition g_atom_die = { die_atom_start, die_atom_update, 0, 0 };
s_atom_definition g_atom_behavior = { 0, behavior_atom_update, 0, 0 };
s_atom_definition g_atom_fly_to = { move_atom_start, move_atom_update, 0, 0 };
s_atom_definition g_atom_fly_by = { move_atom_start, move_atom_update, 0, 0 };
s_atom_definition g_atom_fly_to_and_face = { move_atom_start, move_atom_update, 0, 0 };
s_atom_definition g_atom_formation = { 0, formation_atom_update, 0, 0 };
s_atom_definition g_atom_approach = { approach_start, approach_update, approach_atom_end, approach_atom_handle_deleted_object };
s_atom_definition g_atom_deploy_turret = { 0, deploy_atom_update, 0, 0 };
s_atom_definition g_atom_custom_animation = { custom_animation_start, custom_animation_update, 0, 0 };
s_atom_definition g_atom_play_sound = { pause_start, pause_update, 0, 0 };
s_atom_definition g_atom_melee = { melee_start, melee_update, 0, 0 };
s_atom_definition g_atom_smash = { smash_start, smash_update, 0, 0 };
s_atom_definition g_atom_swarm_to = { swarm_to_start, swarm_to_update, 0, 0 };
s_atom_definition g_atom_swarm_from = { swarm_from_start, swarm_from_update, 0, 0 };
#endif
