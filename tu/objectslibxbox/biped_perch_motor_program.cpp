// objectslibxbox/biped_perch_motor_program.obj: from the records 0x38ac40 0x38ae48 0x38afa8 0x38b118 0x38b1a0 0x38b248 0x38b398 0x38b498 0x38b4e8 0x38b5d8 0x38b800 0x38b928 0x38ba88 0x38bb18 0x38bc88 0x38bdf8 0x38be48 0x38c038
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "physics/character_physics_input.h"
#include "objects/object_header.h"
#include "math/matrix_math_types.h"
#include "units/motor_enums.h"
#include "units/motor_task.h"
#include "physics/character_physics_output.h"
#include "interface/gui_widget_types.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "motor/motor_system_biped.h"
#include "units/bipeds.h"
#include "units/unit_animation.h"
#include "objects/object_datum.h"
#include "animations/mixing_board/channels/channel_base.h"
#include "cache/cache_files.h"
#include "objects/object_reference_types.h"
#include "math/real_math_types.h"
#include <math.h>
#include <new>
#include "physics/character_physics_move_output.h"
#include "units/motor_request.h"
#include "units/motor_program_state.h"
#include "math/matrix_math.h"
#include "math/real_math_globals.h"
#include "animations/animation_control_data.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "animations/animation_manager.h"
#include "animations/animation_state_change_settings.h"
#include "units/biped_types.h"
#include "tag_files/tag_types.h"
// @address 0xeb460 ?matrix3x3_rotation_to_quaternion@@YAPAUreal_quaternion@@PBUreal_matrix3x3@@PAU1@@Z
// @address 0x102468 ?matrix4x3_inverse@@YAXPBUreal_matrix4x3@@PAU1@@Z
// @address 0x36c050 ?motor_animation_default_ground_mode@@YAJJ@Z
// @address 0x36b938 ?motor_task_interrupt@@YAXJFF@Z
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0x3833f0 ?set_program@c_motor_program_state@@QAA_NJW4e_motor_program@@@Z
// @address 0xd1460 ?program_default@c_motor_task@@QAA_NXZ
// @address 0xbe458 ?normalize2d@@YAMPATreal_vector2d@@@Z
// @address 0x3a0e48 ?biped_perch_attach_finished@@YA_NJPAVc_motor_task@@@Z
// @address 0x3a1f58 ?biped_bunker_move@@YA?AW4e_motor_program@@JPAVc_motor_request@@@Z
// @address 0x3a0fb8 ?biped_perch_detach_finished@@YA_NJPAVc_motor_task@@@Z
// @address 0x3a1040 ?biped_perch_detach_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3a10e8 ?biped_perch_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3a1238 ?biped_perch_takeoff_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3a13b8 ?biped_perch_activate@@YA_NJ@Z
// @address 0x3a1408 ?biped_update_perch_animation@@YAXJW4e_animation_state@@_NPAJ2PA_N@Z
// @address 0x3a1a38 ?biped_bunker_close_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3a1ba8 ?biped_bunker_open_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3a1d18 ?biped_bunker_activate@@YA_NJ@Z


struct c_biped_perch_state {
    c_motor_program_state motor;
    union { bool moved; unsigned short m_flags; };
    signed char m_perch_state;
    unsigned char m_evicted;
    unsigned char m_translate_origin;
    real_point3d m_translation;
};
// values of c_biped_bunker_state::m_bunker_state
enum
{
    _bunker_state_open = 0,
    _bunker_state_closed,
    k_bunker_state_count
};

struct c_biped_bunker_state {
    c_motor_program_state motor;
    bool m_evicted;
    signed char m_bunker_state;
    signed char m_bunker_type;
};
typedef char biped_perch_layout_70[(sizeof(c_biped_perch_state) == 0x1c) ? 1 : -1];
typedef char biped_perch_layout_71[(offsetof(c_biped_perch_state, m_perch_state) == 0x0a) ? 1 : -1];
typedef char biped_perch_layout_72[(offsetof(c_biped_perch_state, m_translation) == 0x10) ? 1 : -1];
typedef char biped_perch_layout_73[(sizeof(c_biped_bunker_state) == 0x0c) ? 1 : -1];
typedef char biped_perch_layout_74[(offsetof(c_biped_bunker_state, m_bunker_type) == 0x0a) ? 1 : -1];




#include "animations/animation_data.h"

#include "units/biped_definitions.h"
#include "math/integer_math.h"
#include "animations/animation_definitions.h"
#include "tag_files/tag_groups.h"

static __forceinline long biped_perch_motor_program_get(long object_index)
{
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(object_index, _object_mask_biped));
    c_biped_perch_state *state = (c_biped_perch_state *)((char *)unit + unit->unit.motor_state_offset);
    return state->motor.m_program_type;
}

// @address 0x3a0ce8 ?biped_perch_attach_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result biped_perch_attach_submit(long unit_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped));
    if (biped->object.parent_object_index == -1) {
        if (request->m_attach.immediate) {
            real_vector3d forward;
            forward.i = request->m_attach.alignment.i;
            forward.j = request->m_attach.alignment.j;
            forward.k = 0.0f;
            if (normalize3d(&forward) > 0.0f) object_set_position_direct(unit_index, 0, &forward, &global_identity4x3->up, 0, false);
            ::biped_enter_climbing_physics(unit_index, &request->m_attach.position);
            result = _motor_immediate;
        } else {
            real_vector3d forward;
            forward.i = request->m_attach.alignment.i;
            forward.j = request->m_attach.alignment.j;
            forward.k = 0.0f;
            bool finished;
            if (motor_task_set_posture(unit_index, _motor_task_attach, (e_action)request->m_action, _string_id_global__attach, _string_id_global__climb, true, &request->m_attach.position,
                    &forward, _motor_resource_mask_all, request->force(), &finished))
                result = _motor_persistent;
            else if (finished) result = _motor_immediate;
        }
    }
    if (result != _motor_failed) {
        biped_datum *unit = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped));
        c_biped_perch_state *state = (c_biped_perch_state *)((char *)unit + unit->unit.motor_state_offset);
        state->motor.set_program(unit_index, _motor_program_biped_perch);
    }
    return result;
}

bool biped_perch_attach_finished(long unit_index, c_motor_task *task)
{
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped));
    real_matrix4x3 original = *(real_matrix4x3 *)((char *)unit + unit->object.node_matrices.offset);
    real_matrix4x3 matrix;
    real_matrix4x3 inverse;
    real_matrix4x3 world_inverse;
    real_quaternion rotation;
    ::motor_animation_posture_exit_end(unit_index, _string_id_global__climb, _string_id_global__current, _string_id_global__current, _string_id_global__idle);
    if (::unit_animation_build_root_matrix_by_seat_and_state(unit_index, _string_id_global__climb, _string_id_global__idle, false, 3, &matrix)) {
        matrix4x3_inverse(&matrix, &inverse);
        matrix4x3_multiply(&original, &inverse, &matrix);
        ::biped_enter_climbing_physics(unit_index, &matrix.position);
        unit = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped));
        // match: 0x3a0e48: __restrict keeps node stores on base r10 with grouped rotation loads; removal recolors base to r7, interleaves loads/stores.
        real_orientation *__restrict node = (real_orientation *)((char *)unit + unit->object.original_node_orientations.offset);
        ::object_get_world_matrix(unit_index, &inverse);
        matrix4x3_inverse(&inverse, &world_inverse);
        matrix4x3_multiply(&world_inverse, &original, &matrix);
        matrix3x3_rotation_to_quaternion((const real_matrix3x3 *)&matrix.forward, &rotation);
        node->translation = matrix.position;
        node->rotation = rotation;
    }
    unit = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped));
    c_biped_perch_state *block = (c_biped_perch_state *)((char *)unit + unit->unit.motor_state_offset);
    block->m_perch_state = _perch_state_moving;
    return true;
}

bool biped_perch_detach_finished(long unit_index, c_motor_task *task)
{
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped));
    c_biped_perch_state *state = (c_biped_perch_state *)((char *)unit + unit->unit.motor_state_offset);
    long ground_mode = motor_animation_default_ground_mode(unit_index);
    ::motor_animation_posture_exit_end(unit_index, ground_mode, _string_id_global__current, _string_id_global__current, _string_id_global__idle);
    return state->motor.set_program(unit_index, _motor_program_biped_ground);
}

e_motor_result biped_perch_detach_submit(long unit_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    bool finished;
    if (::motor_task_set_posture(unit_index, _motor_task_detach, (e_action)request->m_action, _string_id_global__detach, _string_id_global__climb, true,
            &request->m_detach.point, &request->m_detach.alignment, _motor_resource_mask_all, request->force(), &finished))
    {
        result = _motor_persistent;
    } else if (finished) {
        biped_perch_detach_finished(unit_index, 0);
        result = _motor_immediate;
    }
    return result;
}

e_motor_result biped_perch_submit(long unit_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    long animation = -1;
    short perch_type = _perch_state_center;
    switch (request->m_perch.perch_type) {
    case _perch_action_perch_left: animation = _string_id_global__perch_wall_left; perch_type = _perch_state_left; break;
    case _perch_action_perch_right: animation = _string_id_global__perch_wall_right; perch_type = _perch_state_right; break;
    case _perch_action_perch_center: animation = _string_id_global__perch_wall_center; perch_type = _perch_state_center; break;
    case _perch_action_perch_ceiling: animation = _string_id_global__perch_wall_ceiling; perch_type = _perch_state_ceiling; break;
    }
    if (animation != -1) {
        long movement_type = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped))->biped.physics.m_mode;
        long mode = movement_type == c_character_physics_component::_mode_climbing || movement_type == c_character_physics_component::_mode_posture ? _string_id_global__idle : _string_id_global__enter;
        bool immediate;
        if (motor_task_set_posture(unit_index, _motor_task_perch, (e_action)request->m_action, mode, animation, true,
                &request->m_perch.point, &request->m_perch.alignment, _motor_resource_mask_all, request->force(), &immediate))
        {
            biped_datum *biped = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped));
            c_biped_perch_state *state = (c_biped_perch_state *)((char *)biped + biped->unit.motor_state_offset);
            if (state->motor.set_program(unit_index, _motor_program_biped_perch)) {
                c_biped_perch_state *perch_state = (c_biped_perch_state *)((char *)biped + biped->unit.motor_state_offset);
                perch_state->m_perch_state = (char)perch_type;
                if (immediate) result = _motor_immediate;
                else result = _motor_persistent;
            }
        }
    }
    return result;
}

e_motor_result biped_perch_takeoff_submit(long unit_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    if (request->m_takeoff.immediate) {
        biped_datum *perch = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped));
        c_biped_perch_state *state = (c_biped_perch_state *)((char *)perch + perch->unit.motor_state_offset);
        if (state->motor.set_program(unit_index, _motor_program_biped_flying)) {
            result = _motor_immediate;
        }
    } else {
        real_point3d origin;
        real_vector3d forward;
        bool immediate;
        object_get_origin(unit_index, &origin);
        ::object_get_orientation(unit_index, &forward, 0);
        if (::motor_task_set_posture(unit_index, _motor_task_takeoff, (e_action)request->m_action, _string_id_global__exit, _string_id_global__current, true,
                &origin, &forward, _motor_resource_mask_all, request->force(), &immediate))
        {
            result = immediate ? _motor_immediate : _motor_persistent;
        }
    }
    return result;
}

bool biped_perch_activate(long biped_index)
{
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    c_biped_perch_state *block = (c_biped_perch_state *)((char *)unit + unit->unit.motor_state_offset);
    block->m_flags = 0;
    block->motor.generic_flags = 0;
    block->m_perch_state = _perch_state_left;
    block->m_evicted = 0;
    block->m_translate_origin = 0;
    return true;
}

void biped_update_perch_animation(long object_index, e_animation_state animation_state, bool value, long *perch_value, long *perch_state, bool *perch_flag)
{
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(object_index, _object_mask_biped));
    c_biped_perch_state *block = (c_biped_perch_state *)((char *)unit + unit->unit.motor_state_offset);
    switch (block->m_perch_state) {
    case _perch_state_center: *perch_value = _string_id_global__perch_wall_center; break;
    case _perch_state_left: *perch_value = _string_id_global__perch_wall_left; break;
    case _perch_state_right: *perch_value = _string_id_global__perch_wall_right; break;
    case _perch_state_ceiling: *perch_value = _string_id_global__perch_wall_ceiling; break;
    case _perch_state_moving: *perch_value = _string_id_global__climb; break;
    }
    if (*perch_state == _string_id_global__idle) {
        switch (animation_state) {
        case s_character_physics_update_output_datum::_state_climb_down: *perch_state = _string_id_global__climb_down; break;
        case s_character_physics_update_output_datum::_state_climb_up: *perch_state = _string_id_global__climb_up; break;
        case _unfocused_ambient: *perch_state = _string_id_global__idle; break;
        }
        if (animation_state != _focused_ambient) *perch_flag = value;
    }
}

static __forceinline bool biped_perch_transition_underway(const c_animation_channel *channel)
{
    return channel->m_initialized && channel->m_graph_index != -1 && (unsigned short)channel->m_animation_id.m_index < 0x8000;
}

e_motor_result biped_bunker_close_submit(long unit_index, const c_motor_request *request)
{
    long result = _motor_failed;
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped));
    c_biped_bunker_state *block = (c_biped_bunker_state *)((char *)unit + unit->unit.motor_state_offset);
    if (block->m_bunker_state != _bunker_state_closed) {
        int state;
        int mode;
        if (::motor_animation_get_mode_and_state(unit_index, (long *)(&mode), (long *)(&state)) && state == _string_id_global__idle) {
            c_animation_manager *manager = (c_animation_manager *)((char *)unit + unit->object.animation.offset);
            if (!biped_perch_transition_underway(&manager->m_transition_channel)) {
                signed char variant = (signed char)block->m_bunker_type;
                switch (variant) {
                case _action_bunker: mode = _string_id_global__bunker_cover; break;
                case _action_corner_right: mode = _string_id_global__corner_cover_right; break;
                case _action_corner_left: mode = _string_id_global__corner_cover_left; break;
                }
                c_motor_task *task = motor_task_set_mode_and_state(
                    unit_index, _motor_task_bunker_close, (e_action)request->m_action, mode, _string_id_global__idle, 0.1f, _motor_resource_mask_all, 0, 31, request->force());
                result = (task != 0) + 1;
                block->m_bunker_state = _bunker_state_closed;
            }
        }
    } else {
        result = _motor_immediate;
    }
    return (e_motor_result)result;
}

e_motor_result biped_bunker_open_submit(long unit_index, const c_motor_request *request)
{
    long result = _motor_failed;
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(unit_index, _object_mask_biped));
    c_biped_bunker_state *block = (c_biped_bunker_state *)((char *)unit + unit->unit.motor_state_offset);
    if (block->m_bunker_state) {
        int state;
        int mode;
        if (::motor_animation_get_mode_and_state(unit_index, (long *)(&mode), (long *)(&state)) && state == _string_id_global__idle) {
            c_animation_manager *manager = (c_animation_manager *)((char *)unit + unit->object.animation.offset);
            if (!biped_perch_transition_underway(&manager->m_transition_channel)) {
                signed char variant = (signed char)block->m_bunker_type;
                switch (variant) {
                case _action_bunker: mode = _string_id_global__bunker_open; break;
                case _action_corner_right: mode = _string_id_global__corner_open_right; break;
                case _action_corner_left: mode = _string_id_global__corner_open_left; break;
                }
                c_motor_task *task = motor_task_set_mode_and_state(
                    unit_index, _motor_task_bunker_open, (e_action)request->m_action, mode, _string_id_global__idle, 0.1f, _motor_resource_mask_all, 0, 31, request->force());
                result = (task != 0) + 1;
                block->m_bunker_state = _bunker_state_open;
            }
        }
    } else {
        result = _motor_immediate;
    }
    return (e_motor_result)result;
}

bool biped_bunker_activate(long biped_index)
{
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    c_biped_bunker_state *block = (c_biped_bunker_state *)((char *)unit + unit->unit.motor_state_offset);
    block->motor.generic_flags = 0;
    block->m_evicted = false;
    block->m_bunker_state = _bunker_state_closed;
    block->m_bunker_type = _action_bunker;
    return true;
}

// @address 0x11ece8 ?biped_bunker_transition_update@@YA_NJPAVc_motor_task@@@Z
bool biped_bunker_transition_update(long object_index, c_motor_task *)
{
    object_datum *object = object_get(object_index);
    c_animation_manager *animation_manager = (c_animation_manager *)((char *)object + object->animation.offset);
    return animation_manager->m_transition_channel.m_initialized &&
           animation_manager->m_transition_channel.m_graph_index != -1 &&
           (unsigned short)animation_manager->m_transition_channel.m_animation_id.m_index < 0x8000;
}

e_motor_program biped_bunker_move(long biped_index, c_motor_request *new_program_motor_request)
{
    e_motor_program result = _motor_program_none;
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    c_biped_bunker_state *state = (c_biped_bunker_state *)((char *)unit + unit->unit.motor_state_offset);
    s_character_physics_move_output_datum output;
    motor_system_biped_move(biped_index, false, false, false, false, &output);
    if (state->m_evicted) {
        motor_task_interrupt(biped_index, _motor_resource_mask_all, 0);
        if (unit->biped.physics.m_mode == c_character_physics_component::_mode_posture) ::motor_animation_posture_exit_end(biped_index, _string_id_global__combat, _string_id_global__current, _string_id_global__current, _string_id_global__idle);
        if (biped_perch_motor_program_get(biped_index) == _motor_program_biped_bunker) result = _motor_program_biped_ground;
    }
    return result;
}

// @address 0x3a14f8 ?biped_update_perch_state@@YAXJPAUs_character_physics_update_output_datum@@@Z
void biped_update_perch_state(long biped_index, s_character_physics_update_output_datum *physics_output)
{
    biped_datum *biped = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    c_biped_perch_state *perch = (c_biped_perch_state *)((char *)biped + biped->unit.motor_state_offset);
    real_point3d origin;
    real_vector3d forward;
    real_vector3d up;
    object_get_origin(biped_index, &origin);
    ::object_get_orientation(biped_index, &forward, &up);
    if (fabsf(biped->unit.throttle.k) > 0.0f || perch->m_perch_state == _perch_state_moving)
    {
        perch->m_perch_state = _perch_state_moving;
        biped_datum *unit = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
        c_motor_task *task = (c_motor_task *)((char *)unit + unit->unit.motor_tasks.offset);
        if (task && (task->program_default() || !task->valid()) && biped->biped.physics.m_mode != c_character_physics_component::_mode_climbing)
            ::biped_enter_climbing_physics(biped_index, &origin);
    }
    else
    {
        if (biped->biped.physics.m_mode != c_character_physics_component::_mode_posture)
            biped_enter_posture_physics(biped_index, &origin, 0);
        int mode;
        int state;
        if (::motor_animation_get_mode_and_state(biped_index, (long *)(&mode), (long *)(&state)) && state == 12)
        {
            bool known = false;
            bool positive;
            switch (perch->m_perch_state)
            {
            case _perch_state_left:
                positive = true;
                known = true;
                break;
            case _perch_state_right:
                positive = false;
                known = true;
                break;
            }
            if (known)
            {
                real_vector2d heading = biped->unit.desired_aiming_vector.xy;
                real_vector2d facing = forward.xy;
                if (normalize2d(&heading) > 0.0f && normalize2d(&facing) > 0.0f)
                {
                    float angle = signed_angle_between_vectors2d(&facing, &heading);
                    bool angle_positive = angle > 0.0f;
                    if (angle_positive != positive && fabsf(angle) > 0.34906584f)
                        perch->m_perch_state = angle_positive ? _perch_state_left : _perch_state_right;
                }
            }
        }
    }
}

// @address 0x3a19a8 biped_perch_move
e_motor_program biped_perch_move(long biped_index, c_motor_request *)
{
    e_motor_program result = _motor_program_none;
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    c_biped_perch_state *block = (c_biped_perch_state *)((char *)unit + unit->unit.motor_state_offset);
    s_character_physics_move_output_datum output;
    motor_system_biped_move(biped_index, false, false, false, false, &output);
    if (block->m_evicted) {
        ::motor_animation_posture_exit_end(biped_index, _string_id_global__combat, _string_id_global__current, _string_id_global__current, _string_id_global__airborne);
        result = _motor_program_biped_airborne;
    }
    return result;
}

static __forceinline bool biped_perch_moving_in_climbing_physics(long object_index)
{
    long movement_type = ((biped_datum *)object_get_and_verify_type(object_index, _object_mask_biped))->biped.physics.m_mode;
    return movement_type == c_character_physics_component::_mode_posture || movement_type == c_character_physics_component::_mode_climbing;
}


static __forceinline void biped_perch_moving_translate(const real_point3d &origin, real_point3d *point)
{
    point->x += origin.x;
    point->y += origin.y;
    point->z += origin.z;
}

// @address 0x3a1720 ?biped_perch_update_moving@@YAXJPAUs_animation_control_data@@PAUs_character_physics_update_input_datum@@PAUs_character_physics_update_output_datum@@@Z
void biped_perch_update_moving(long biped_index, struct s_animation_control_data *animation_control_data,
    struct s_character_physics_update_input_datum *character_physics_update_input_datum,
    struct s_character_physics_update_output_datum *character_physics_update_output_datum)
{
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    c_biped_perch_state *perch = (c_biped_perch_state *)((char *)unit + unit->unit.motor_state_offset);
    biped_update_perch_state(biped_index, character_physics_update_output_datum);
    biped_update_perch_animation(biped_index, (e_animation_state)character_physics_update_output_datum->animation_state,
        character_physics_update_output_datum->animation_state_urgent, &animation_control_data->mode_desired, &animation_control_data->state_desired,
        &animation_control_data->state_is_urgent);
    if (character_physics_update_output_datum->flags & FLAG(s_character_physics_update_output_datum::_mode_failed_bit)) {
        perch->m_evicted = 1;
        return;
    }
    if (perch->m_translate_origin) {
        if (biped_perch_moving_in_climbing_physics(biped_index)) {
            unit = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
            real_point3d position = {{perch->m_translation.x, perch->m_translation.y, perch->m_translation.z}};
            biped_perch_moving_translate(unit->object.relative_position, &position);
            object_set_position_direct(biped_index, &position, 0, 0, 0, false);
        }
        perch->m_translate_origin = 0;
    }
}


static __forceinline long biped_bunker_object_get_root_object(long object_index)
{
    while (object_index != -1)
    {
        biped_datum *object = (biped_datum *)object_get_and_verify_type(object_index, NONE);
        if (!(bool)((object->object.flags >> _object_created_with_parent_bit) & 1))
            break;
        object_index = object->object.parent_object_index;
    }
    return object_index;
}

// @address 0x3a1848 ?biped_perch_update@@YA_NJPAUs_animation_control_data@@@Z
bool biped_perch_update(long object_index, s_animation_control_data *animation_control_data)
{
    s_animation_control_data control;
    control.set_defaults();
    biped_datum *biped = (biped_datum *)object_get_and_verify_type(object_index, NONE);
    bool result = false;
    if (biped->object.havok_component_index != -1 && biped_bunker_object_get_root_object(biped->object.parent_object_index) == -1)
    {
        s_character_physics_update_input_datum input;
        s_character_physics_update_output_datum output;
        if (::motor_system_biped_physics_preupdate_moving(object_index, &input,
                &output, false, false, 0.0f, false, false))
        {
            biped_perch_update_moving(object_index, &control, &input, &output);
            motor_system_biped_physics_postupdate_moving(object_index, &input, &output, &control.crouching);
            result = true;
        }
    }
    {
        s_animation_state_change_settings settings;
        s_state_changes_requested requested;
        ::motor_animation_build_state_change_settings_from_control_data(object_index, &control,
            &requested, &settings);
        result = (0 != motor_task_execute_state_change_settings(object_index, _motor_task_default, _action_none, &settings, _motor_resource_mask_state, control.state_is_urgent)) | result;
    }
    return result;
}

// @address 0x3a1d68 ?biped_bunker_update@@YA_NJPAUs_animation_control_data@@@Z
bool biped_bunker_update(long object_index, struct s_animation_control_data *animation_control_data)
{
    s_animation_control_data control;
    control.set_defaults();
    biped_datum *biped = (biped_datum *)object_get_and_verify_type(object_index, NONE);
    bool result = false;
    if (biped->object.havok_component_index != -1 && biped_bunker_object_get_root_object(biped->object.parent_object_index) == -1)
    {
        s_character_physics_update_input_datum input;
        s_character_physics_update_output_datum output;
        if (::motor_system_biped_physics_preupdate_moving(object_index, &input,
                &output, false, false, 0.0f, false, false))
        {
            c_biped_bunker_state *bunker = (c_biped_bunker_state *)((char *)biped + biped->unit.motor_state_offset);
            control.state_desired = _string_id_global__idle;
            control.state_is_urgent = false;
            switch (bunker->m_bunker_type)
            {
            case _action_corner_left:
                control.mode_desired = bunker->m_bunker_state ? _string_id_global__corner_cover_left : _string_id_global__corner_open_left;
                break;
            case _action_corner_right:
                control.mode_desired = bunker->m_bunker_state ? _string_id_global__corner_cover_right : _string_id_global__corner_open_right;
                break;
            case _action_bunker:
                control.mode_desired = bunker->m_bunker_state ? _string_id_global__bunker_cover : _string_id_global__bunker_open;
                break;
            }
            if (output.flags & FLAG(s_character_physics_update_output_datum::_mode_failed_bit))
                bunker->m_evicted = true;
            motor_system_biped_physics_postupdate_moving(object_index, &input, &output, &control.crouching);
            result = true;
        }
    }
    {
        s_animation_state_change_settings settings;
        s_state_changes_requested requested;
        ::motor_animation_build_state_change_settings_from_control_data(object_index, &control,
            &requested, &settings);
        result = (0 != motor_task_execute_state_change_settings(object_index, _motor_task_default, _action_none, &settings, _motor_resource_mask_state, control.state_is_urgent)) | result;
    }
    return result;
}


// @address 0x311b40 ?get_keyframe_translation@c_channel_base@@QBAXMGFPATreal_point3d@@@Z

static __forceinline long biped_perch_animation_node_flags_offset(const c_animation_data *data)
{
    return (((data->m_node_count + 31) >> 3) & ~3) + data->m_data_sizes->m_default_data;
}
static __forceinline const unsigned long *biped_perch_animation_node_bits(const c_animation_data *data, long flags_offset)
{
    return (const unsigned long *)(data->m_data + data->m_data_sizes->m_static_node_flags + data->m_data_sizes->m_compressed_data + flags_offset);
}
static __forceinline bool biped_perch_animation_node_is_animated(const c_animation_data *data, short node_index, long flags_offset)
{
    const unsigned long *bits = biped_perch_animation_node_bits(data, flags_offset);
    return (bits[node_index >> 5] & (1UL << (node_index & 31))) != 0;
}

// @address 0x3a0ae0 ?biped_perch_default_finished@@YA_NJPAVc_motor_task@@@Z
bool biped_perch_default_finished(long biped_index, c_motor_task *)
{
    biped_datum *unit = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
    c_animation_manager *animation = (c_animation_manager *)((char *)unit + unit->object.animation.offset);
    if (animation->m_goal_settings.state != _string_id_global__climb_up && animation->m_goal_settings.state != _string_id_global__climb_down)
        return true;
    long perch_index =
        TAG_GET('bipd', const biped_definition, unit->object.definition_index)->runtime_pelvis_node_index;
    if (perch_index == -1)
        return true;
    c_animation_data data;
    real_point3d point;
    data.m_data = 0;
    data.m_data_sizes = 0;
    data.m_node_count = 0;
    data.m_movement_data_type = _animation_frame_info_none;
    real_point3d translation;
    long flags_offset;
    if (animation_definitions_try_and_get_data((const c_channel_base *)animation, &data) &&
        biped_perch_animation_node_is_animated(&data, perch_index, flags_offset = biped_perch_animation_node_flags_offset(&data)))
    {
        long count = bit_vector_count_bits(biped_perch_animation_node_bits(&data, flags_offset), perch_index + 1);
        long keyframe = count - 1;
        real_matrix4x3 world;
        object_get_world_matrix(biped_index, &world);
        ((const c_channel_base *)animation)->get_keyframe_translation(0.0f, keyframe, perch_index, &point);
        matrix4x3_transform_point(&world, &point, &point);
        biped_datum *node_unit = ((biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped));
        const real_matrix4x3 *node = (const real_matrix4x3 *)((const char *)node_unit +
            (node_unit->object.node_matrices.offset + (short)perch_index * sizeof(real_matrix4x3)));
        translation.x = node->position.x - point.x;
        translation.y = node->position.y - point.y;
        translation.z = node->position.z - point.z;
    }
    else
    {
        translation = *global_origin3d;
    }
    c_biped_perch_state *motor = (c_biped_perch_state *)((char *)unit + unit->unit.motor_state_offset);
    motor->m_translate_origin = 1;
    motor->m_translation = translation;
    return true;
}
