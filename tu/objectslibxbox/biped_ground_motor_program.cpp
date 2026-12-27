#if !defined(_XBOX) || defined(__clang__)
#include "main/port_diagnostics.h"
#endif
// objectslibxbox/biped_ground_motor_program.obj: from the records 0xe63c0 0x382128 0x382198 0x382248 0x382348 0x382378 0x3823a0 0x382420 0x382530 0x382578 0x3825a0 0x3826f8 0x382850 0x382968 0x382a00 0x382aa0 0x382ae8 0x382c20 0x382d38 0x382e48 0x382f48 0x382fb0 0x383248 0x383b50 0x383eb8 0x384050 0x3842b8 0x384620 0x3846f8 0x384780 0x384920 0x384e48 0x385110 0x385230 0x385420 0x385508 0x385610
// @flags /TP /O2 /Oc
#include "game/game_time_types.h"
#include "physics/character_physics_component.h"
#include "physics/character_physics_globals.h"
#include "memory/tls_globals.h"
#include "units/unit_dialogue.h"
#include "units/motor_enums.h"
#include "animations/animation_state_change_settings.h"
#include "tag_files/tag_groups.h"
#include "tag_files/string_ids.h"
#include "units/unit_weapon_config_types.h"
#include "units/motor_program_state.h"
#include "physics/character_physics_input.h"
#include "physics/character_physics_output.h"
#include "objects/object_types.h"
#include "game/game_globals.h"
#include "game/falling_damage_types.h"
#include "math/real_math_constants.h"
// @address 0x22578 k_real_zero_storage
#include "animations/animation_id.h"
#include "units/motor_task.h"
// @address 0xe7508 ?motor_animation_resource_get_channel@@YAPAVc_animation_channel@@JW4e_motor_resource@@@Z
// @address 0x112108 ?motor_animation_task_get_channel@@YAPAVc_animation_channel@@JPAVc_motor_task@@@Z
// @address 0xf8a48 ?motor_animation_test_mode@@YA_NJJ@Z
// @address 0xf8270 ?motor_animation_test_mode@@YA_NJJJJ@Z
// @address 0xa9e58 ?object_get_origin@@YAPATreal_point3d@@JPAT1@@Z
// @address 0x3833f0 ?set_program@c_motor_program_state@@QAA_NJW4e_motor_program@@@Z
// @address 0x36c610 ?motor_task_set_posture@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@JJ_NPBTreal_point3d@@PBTreal_vector3d@@F2PA_N@Z
// @address 0x36aa10 ?unit_align_facing2d@@YAXJPBTreal_vector2d@@@Z
// @address 0x36b410 ?motor_animation_validate_animation@@YA_NJJJPA_N@Z
// @address 0x36d6b0 ?motor_task_start_animation@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@JJW4e_unit_weapon_config@@FM_N@Z
// @address 0xf64b8 ?biped_set_forward_vector@@YAXJPBTreal_vector3d@@@Z
// @address 0xac960 ?object_get_velocities@@YAXJPATreal_vector3d@@0@Z
#include <stdlib.h>
#include <ppcintrinsics.h>
#include "motor/action_system.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "motor/motor_system_biped.h"
#include "motor/weapon_actions.h"
#include "units/bipeds.h"
#include "ai/actor_moving_hints.h"
#include "motor/biped_ground_motor_program.h"
#include "effects/player_effects.h"
#include "objects/object_early_movers.h"
#include "physics/havok_component_class.h"
#include "animations/mixing_board/channels/channel_base.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "motor/state_change_flag_bits_types.h"
#include "motor/contact_point_types.h"
#include "motor/motor_event_types.h"
#include "cache/cache_files.h"
union real_vector3d;
class c_motor_task;
class c_animation_channel;
class c_animation_manager;

#include "math/real_math.h"
#include "math/matrix_math.h"

#include "units/motor_request.h"


#include "objects/object_header.h"
#include "motor/biped_ground_program_state.h"
#include "units/biped_types.h"
#include "physics/character_physics_mode_ground_datum.h"
#include "animations/animation_manager.h"

#include "animations/animation_control_data.h"

#include "ai/interaction_target.h"

#include "motor/mover_action_state.h"

struct c_biped_posture_state { c_motor_program_state motor; unsigned char evicted; bool bunker_state; char bunker_type; };

#include "units/biped_definitions.h"

#include "physics/character_physics_move_output.h"

#include "cutscene/cinematic_globals_types.h"


#include "effects/material_effect_types.h"
#include "effects/material_effects.h"
#include "effects/material_effect_enums.h"
#include "game/player_information_definition.h"




// @address 0x398298 ?biped_ground_land_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result biped_ground_land_submit(long object_index, const c_motor_request *motor_request)
{
    biped_start_landing(object_index, motor_request->m_land.landing_speed);
#if !defined(_XBOX) || defined(__clang__)
    PD_ADD(PM_LANDINGS, 1);
    PD_EVENT(PD_MOVEMENT, 2, object_index & 0xffff, motor_request->m_action, 0);
#endif
    return _motor_immediate;
}
static __forceinline char *biped_ground_object_get(int index)
{
    return (char *)object_header_get(index)->datum;
}

static __forceinline biped_datum *biped_ground_unit_get(long object_index)
{
    return (biped_datum *)object_header_get(object_index)->datum;
}

static __forceinline c_biped_ground_state *biped_ground_state_get(biped_datum *unit)
{
    return (c_biped_ground_state *)((char *)unit + unit->unit.motor_state_offset);
}

// @address 0x398048 ?biped_ground_default_event@@YA_NJPAVc_motor_task@@W4e_motor_event@@@Z
bool biped_ground_default_event(long biped_index, c_motor_task *motor_task, e_motor_event event_type)
{
    bool result = false;
    biped_datum *unit = biped_ground_unit_get(biped_index);
    c_biped_ground_state *state = biped_ground_state_get(unit);
    if (event_type == _motor_event_started_animation && state->snap_facing)
    {
        biped_set_forward_vector(biped_index, &unit->unit.desired_facing_vector);
        result = true;
    }
    return result;
}

// @address 0x3980b8 ?biped_ground_default_finished@@YA_NJPAVc_motor_task@@@Z
bool biped_ground_default_finished(long biped_index, c_motor_task *motor_task)
{
    bool result = false;
    long definition_index = ((c_animation_channel *)motor_animation_task_get_channel(biped_index, motor_task))->m_impulse_name;
    if (definition_index >= _string_id_global__land_soft && (definition_index <= _string_id_global__land_hard || definition_index == _string_id_global__leap_land))
    {
        biped_datum *unit = biped_ground_unit_get(biped_index);
    c_biped_ground_state *state = biped_ground_state_get(unit);
        state->landing = -1;
        state->landing_recovery_counter = 0;
        state->landing_recovery_time = 0;
        unit->biped.landing_recovery_offset = k_real_zero_storage;
        result = true;
    }
    return result;
}

// @address 0x398168 ?biped_ground_jump_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result biped_ground_jump_submit(long biped_index, const c_motor_request *motor_request)
{
    e_motor_result result = _motor_failed;
    biped_datum *biped = biped_ground_unit_get(biped_index);
    c_biped_ground_state *state = biped_ground_state_get(biped);
    if ((unsigned short)state->landing != _motor_program_biped_airborne && biped->biped.physics.m_mode != c_character_physics_component::_mode_melee)
    {
        if (motor_task_set_mode_and_state(biped_index, _motor_task_jump, (e_action)motor_request->m_action, _string_id_global__current,
            motor_request->m_jump.boosted ? _string_id_global__takeoff : _string_id_global__leap_start, 0.1f, _motor_resource_mask_state, 0, k_animation_playback_once_flags, motor_request->force()))
        {
            if (motor_request->m_jump.alignment_valid)
                unit_align_facing2d(biped_index, &motor_request->m_jump.alignment);
            if (motor_request->m_jump.boosted)
                biped_ground_unit_get(biped_index)->biped.gravity_scale = 0.5f;
            result = _motor_persistent;
        }
    }
#if !defined(_XBOX) || defined(__clang__)
    PD_ADD(PM_JUMP_REQUESTS, 1);
    if (result == _motor_persistent) PD_ADD(PM_JUMPS, 1);
    PD_EVENT(PD_MOVEMENT, 1, biped_index & 0xffff, result, motor_request->m_jump.boosted);
#endif
    return result;
}

// @address 0x398268 biped_ground_jump_interrupted
bool biped_ground_jump_interrupted(long biped_index, c_motor_task *)
{
    biped_ground_unit_get(biped_index)->biped.gravity_scale = 1.0f;
    return true;
}

static __forceinline void *biped_ground_block_get(long index, const short *offset)
{
    biped_datum *object = biped_ground_unit_get(index);
    return (char *)object + *offset;
}
static __forceinline long biped_ground_motor_program_get(long index)
{
    biped_datum *object = biped_ground_unit_get(index);
    c_biped_ground_state *state = (c_biped_ground_state *)biped_ground_block_get(index, &object->unit.motor_state_offset);
    return state->motor.m_program_type;
}

// @address 0x3982c0 ?biped_ground_takeoff_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result biped_ground_takeoff_submit(long unit_index, const c_motor_request *motor_request)
{
    e_motor_result result = _motor_failed;
    if (motor_request->m_takeoff.immediate)
    {
        biped_datum *biped = biped_ground_unit_get(unit_index);
        c_motor_program_state *state = (c_motor_program_state *)biped_ground_block_get(unit_index, &biped->unit.motor_state_offset);
        if (state->set_program(unit_index, _motor_program_biped_flying))
            result = _motor_immediate;
    }
    else
    {
        real_point3d position;
        real_vector3d forward;
        bool finished;
        object_get_origin(unit_index, &position);
        ::object_get_orientation(unit_index, &forward, 0);
        if (motor_task_set_posture(unit_index, _motor_task_takeoff, (e_action)motor_request->m_action, _string_id_global__takeoff, _string_id_global__flight, true, &position, &forward, _motor_resource_mask_state,
                motor_request->force(), &finished))
            result = _motor_persistent;
        else if (finished)
            biped_ground_takeoff_finished(unit_index, 0);
    }
    return result;
}


// @address 0x3983d0 ?biped_ground_takeoff_update@@YA_NJ@Z
bool biped_ground_takeoff_update(long biped_index, c_motor_task *)
{
    bool result = true;
    c_biped_ground_state *state = biped_ground_state_get((biped_datum *)biped_ground_object_get(biped_index));
    if ((state->flags & 1) != 0) result = false;
    return result;
}

// @address 0x398418 ?biped_ground_takeoff_interrupted@@YA_NJPAVc_motor_task@@@Z
bool biped_ground_takeoff_interrupted(long biped_index, c_motor_task *task)
{
    biped_ground_takeoff_finished(biped_index, task);
    return true;
}

// @address 0x398440 ?biped_bunker_close_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
static e_motor_result biped_bunker_close_submit(long unit_index, const c_motor_request *motor_request)
{
    real_point3d position = motor_request->m_bunker_close.point;
    real_vector3d forward = motor_request->m_bunker_close.alignment;
    biped_datum *biped = biped_ground_unit_get(unit_index);
    e_motor_result result = _motor_failed;
    long state = _string_id_empty_string;
    switch (motor_request->m_bunker_close.corner_type)
    {
    case _action_corner_left: state = _string_id_global__corner_cover_left; break;
    case _action_corner_right: state = _string_id_global__corner_cover_right; break;
    case _action_bunker: state = _string_id_global__bunker_cover; break;
    }
    if (state != _string_id_empty_string)
    {
        bool finished = false;
        if (motor_task_set_posture(unit_index, _motor_task_bunker_close, (e_action)motor_request->m_action, _string_id_global__enter, state, true, &position,
                &forward, _motor_resource_mask_all, motor_request->force(), &finished))
            result = _motor_persistent;
        else if (finished)
            result = _motor_immediate;
        if (result != _motor_failed)
        {
            if (((c_motor_program_state *)biped_ground_state_get(biped))->set_program(unit_index, _motor_program_biped_bunker))
            {
                c_biped_posture_state *bunker = (c_biped_posture_state *)biped_ground_state_get(biped);
                bunker->bunker_state = true;
                bunker->bunker_type = (char)motor_request->m_bunker_close.corner_type;
            }
        }
    }
    return result;
}

// @address 0x398598 ?biped_bunker_open_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
static e_motor_result biped_bunker_open_submit(long unit_index, const c_motor_request *motor_request)
{
    real_point3d position = motor_request->m_bunker_open.point;
    real_vector3d forward = motor_request->m_bunker_open.alignment;
    biped_datum *biped = biped_ground_unit_get(unit_index);
    e_motor_result result = _motor_failed;
    long state = _string_id_empty_string;
    switch (motor_request->m_bunker_open.corner_type)
    {
    case _action_corner_left: state = _string_id_global__corner_open_left; break;
    case _action_corner_right: state = _string_id_global__corner_open_right; break;
    case _action_bunker: state = _string_id_global__bunker_open; break;
    }
    if (state != _string_id_empty_string)
    {
        bool finished = false;
        if (motor_task_set_posture(unit_index, _motor_task_bunker_open, (e_action)motor_request->m_action, _string_id_global__enter, state, true, &position,
                &forward, _motor_resource_mask_all, motor_request->force(), &finished))
            result = _motor_persistent;
        else if (finished)
            result = _motor_immediate;
        if (result != _motor_failed)
        {
            if (((c_motor_program_state *)biped_ground_state_get(biped))->set_program(unit_index, _motor_program_biped_bunker))
            {
                c_biped_posture_state *bunker = (c_biped_posture_state *)biped_ground_state_get(biped);
                bunker->bunker_state = false;
                bunker->bunker_type = (char)motor_request->m_bunker_open.corner_type;
            }
        }
    }
    return result;
}

// @address 0x3986f0 ?animation_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
static e_motor_result animation_task_submit(long biped_index, const c_motor_request *motor_request)
{
    e_motor_result result = _motor_failed;
    bool special = false;
    biped_datum *biped = biped_ground_unit_get(biped_index);
    c_biped_ground_state *state = biped_ground_state_get(biped);
    if (state->landing != _motor_program_biped_airborne &&
        motor_animation_validate_animation(biped_index, motor_request->m_animation.mode_name, motor_request->m_animation.animation_name, &special))
    {
        long state = -1;
        if (special)
        {
            if (!motor_request->m_animation.disallow_default_mode)
                state = _string_id_global__combat;
        }
        else
        {
            state = motor_request->m_animation.mode_name;
        }
        if (state != -1)
        {
            long animation = motor_request->m_animation.animation_name;
            float scale = motor_request->m_animation.interpolation_time;
            if (motor_task_start_animation(biped_index, _motor_task_animation, (e_action)motor_request->m_action, animation, state,
                    k_unit_animation_current_weapon_config, 0, scale, motor_request->force()))
            {
                if (motor_request->m_animation.alignment_valid && biped_ground_unit_get(biped_index)->object.parent_object_index == -1)
                    unit_align_facing2d(biped_index, &motor_request->m_animation.alignment.xy);
                result = _motor_persistent;
            }
        }
    }
    return result;
}

// @address 0x398808 ?transient_posture_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result transient_posture_task_submit(long biped_index, const c_motor_request *motor_request)
{
    e_motor_result result = _motor_failed;
    bool finished = false;
    if (motor_task_set_posture(biped_index, _motor_task_transient_posture, (e_action)motor_request->m_action, motor_request->m_transient_posture.state_name,
            motor_request->m_transient_posture.mode_name, true, &motor_request->m_transient_posture.position,
            &motor_request->m_transient_posture.alignment, _motor_resource_mask_state, motor_request->force(), &finished))
        result = _motor_persistent;
    else if (finished)
        result = _motor_immediate;
    return result;
}

static __forceinline unsigned short biped_ground_get_program(int index)
{
    biped_datum *unit = biped_ground_unit_get(index);
    c_biped_ground_state *state = biped_ground_state_get(unit);
    return (unsigned short)state->landing;
}

static __forceinline void biped_ground_clear_program(int index)
{
    biped_datum *unit = biped_ground_unit_get(index);
    c_biped_ground_state *state = biped_ground_state_get(unit);
    state->landing = -1;
    state->landing_recovery_counter = 0;
    state->landing_recovery_time = 0;
    unit->biped.landing_recovery_offset = k_real_zero_storage;
}

// @address 0x398de8 biped_ground_deactivate
void biped_ground_deactivate(long biped_index)
{
    if (biped_ground_get_program(biped_index) != 0xffff) biped_ground_clear_program(biped_index);
}

// @address 0x3988a0 ?transient_posture_task_update@@YA_NJPAVc_motor_task@@@Z
bool transient_posture_task_update(long biped_index, c_motor_task *task)
{
    bool result = true;
    if (biped_ground_motor_program_get(biped_index) == _motor_program_biped_ground)
    {
        biped_datum *biped = biped_ground_unit_get(biped_index);
        c_biped_ground_state *state = (c_biped_ground_state *)biped_ground_block_get(biped_index, &biped->unit.motor_state_offset);
        if (state->flags & 1)
        {
            s_action_state *manager = (s_action_state *)biped_ground_block_get(biped_index, &biped->unit.action_offset);
            if (manager->interaction_target.valid() && biped->unit.actor_index != -1)
                ai_handle_interaction_failure(biped->unit.actor_index, &manager->interaction_target);
            result = false;
        }
    }
    else result = false;
    return result;
}


// @address 0xf6218 ?biped_ground_jump_finished@@YA_NJPAVc_motor_task@@@Z
bool biped_ground_jump_finished(long biped_index, c_motor_task *task)
{
    bool jumped = biped_jump(biped_index);
    biped_datum *biped = biped_ground_unit_get(biped_index);
    if (jumped)
        ((c_motor_program_state *)biped_ground_state_get(biped))->set_program(biped_index, _motor_program_biped_airborne);
    else
        biped->biped.gravity_scale = 1.0f;
    return true;
}

// @address 0x3a1338 ?biped_ground_takeoff_finished@@YA_NJPAVc_motor_task@@@Z
bool biped_ground_takeoff_finished(long unit_index, c_motor_task *task)
{
    c_motor_program_state *state = (c_motor_program_state *)biped_ground_state_get(biped_ground_unit_get(unit_index));
    motor_animation_posture_exit_end(unit_index, _string_id_global__flight, _string_id_global__current, _string_id_global__current, _string_id_global__idle);
    state->set_program(unit_index, _motor_program_biped_flying);
    return true;
}

// @address 0x398940 ?transient_posture_task_interrupted@@YA_NJPAVc_motor_task@@@Z
bool transient_posture_task_interrupted(long mover_index, c_motor_task *motor_task)
{
    motor_animation_posture_exit_end(mover_index, motor_animation_default_ground_mode(mover_index), _string_id_global__current, _string_id_global__current, _string_id_global__idle);
    return true;
}

// @address 0x398988 ?hoist_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result hoist_task_submit(long biped_index, const c_motor_request *motor_request)
{
    e_motor_result result = _motor_failed;
    bool interrupted = false;
    long posture = -1;
    switch (motor_request->m_hoist.height)
    {
    case _action_hoist_default: posture = _string_id_global__hoist; break;
    case _action_hoist_crouch: posture = _string_id_global__hoist_crouch; break;
    case _action_hoist_stand: posture = _string_id_global__hoist_stand; break;
    }
    if (posture != -1)
    {
        if (motor_task_set_posture(biped_index, _motor_task_hoist, (e_action)motor_request->m_action, _string_id_global__enter, posture, true,
                &motor_request->m_hoist.position, &motor_request->m_hoist.alignment, _motor_resource_mask_state, motor_request->force(), &interrupted))
            result = _motor_persistent;
        else if (interrupted)
            result = _motor_immediate;
        else if (posture != _string_id_global__hoist)
        {
            posture = _string_id_global__hoist;
            if (motor_task_set_posture(biped_index, _motor_task_hoist, (e_action)motor_request->m_action, _string_id_global__enter, posture, true,
                    &motor_request->m_hoist.position, &motor_request->m_hoist.alignment, _motor_resource_mask_state, motor_request->force(), &interrupted))
                result = _motor_persistent;
            else if (interrupted)
                result = _motor_immediate;
        }
    }
    if (result == _motor_persistent)
        unit_grunt(biped_index, _vocalization_lift, -1, _dialogue_priority_react, 0);
    return result;
}

static __forceinline float biped_ground_magnitude_squared3d(const real_vector3d *v)
{
    return v->i * v->i + v->j * v->j + v->k * v->k;
}

// @address 0x398ac0 ?hoist_task_update@@YA_NJPAVc_motor_task@@@Z
bool hoist_task_update(long biped_index, c_motor_task *task)
{
    bool result = true;
    if (biped_ground_motor_program_get(biped_index) == _motor_program_biped_ground)
    {
        biped_datum *biped = biped_ground_unit_get(biped_index);
        c_biped_ground_state *state = (c_biped_ground_state *)biped_ground_block_get(biped_index, &biped->unit.motor_state_offset);
        if (state->flags & 1)
        {
            real_vector3d velocity = state->sentinel_offset;
            if (velocity.k < 0.0f)
                velocity.k = 0.0f;
            if (biped_ground_magnitude_squared3d(&velocity) > 0.1f * 0.1f)
            {
                s_action_state *manager = (s_action_state *)biped_ground_block_get(biped_index, &biped->unit.action_offset);
                if (manager->interaction_target.valid() && biped->unit.actor_index != -1)
                {
                    ai_handle_interaction_failure(biped->unit.actor_index, &manager->interaction_target);
                    unit_grunt(biped_index, _vocalization_bump, -1, _dialogue_priority_react, 0);
                }
                result = false;
            }
        }
    }
    else
        result = false;
    return result;
}

// @address 0x3999f0 ?biped_ground_get_desired_mode@@YAJJ@Z
long biped_ground_get_desired_mode(long biped_index)
{
    long mode = _string_id_global__current;
    bool crouch = false;
    bool valid = false;

    biped_datum *unit = biped_ground_unit_get(biped_index);
    long desired_mode = unit->unit.desired_animation_seat;
    switch (desired_mode)
    {
    case _string_id_global__patrol:
    case _string_id_global__combat:
    case _string_id_global__armored:
    case _string_id_global__protected:
        if ((unsigned char)((unsigned int)unit->unit.unit_flags >> _unit_crouching_bit) & 1)
            crouch = true;
    case _string_id_global__berserk:
    case _string_id_global__flaming:
    case _string_id_global__asleep:
    case _string_id_global__flee:
    case _string_id_global__stunned:
        valid = true;
        break;

    default:
        mode = _string_id_global__combat;
        break;
    }

    if (crouch)
    {
        mode = _string_id_global__crouch;
    }
    else
    {
        if (valid)
            mode = unit->unit.desired_animation_seat;
    }

    if (mode != _string_id_global__combat)
    {
        bool done = false;
        c_animation_manager *animation = (c_animation_manager *)((char *)unit + unit->object.animation.offset);
        long weapon_class = animation->m_goal_settings.weapon_class;
        long weapon_type = animation->m_goal_settings.weapon_type;
    
        if (crouch)
        {
            if (motor_animation_test_mode(biped_index, mode, weapon_class, weapon_type))
            {
                done = true;
            }
            else if (!valid || (mode = unit->unit.desired_animation_seat) == _string_id_global__combat)
            {
                mode = _string_id_global__combat;
                done = true;
            }
        }
    
        if (!done)
        {
            if (!motor_animation_test_mode(biped_index, mode, weapon_class, weapon_type))
                return _string_id_global__combat;
        }
    }

    return mode;
}

// @address 0x39a598 ?get_biped_state_index_from_string@@YADPAVc_animation_manager@@J@Z
char get_biped_state_index_from_string(c_animation_manager *animation_manager, long state_name)
{
    char result = 2;
    switch (state_name)
    {
    case _string_id_global__idle: case _string_id_global__turn_left: case _string_id_global__turn_right:
        result = 0;
        break;
    case _string_id_global__move_front: case _string_id_global__move_back: case _string_id_global__move_left: case _string_id_global__move_right:
    case _string_id_global__airborne: case _string_id_global__airborne_dead: case _string_id_global__airborne_arc:
        result = 1;
        break;
    }
    return result;
}


struct cache_file_tag_instance;


static const float biped_ground_minimum_jump_hold_seconds = 0.16f;

// @address 0x39afb0 ?biped_update_jumping@@YA_NJ@Z
bool biped_update_jumping(long biped_index)
{
    bool result = false;
    biped_datum *biped = biped_ground_unit_get(biped_index);
    bool requested = (bool)((biped->unit.control_flags >> _unit_control_jump_bit) & 1);
    c_biped_ground_state *state = biped_ground_state_get(biped);
    signed char count = state->jump_recovery_timer;
    if (count < 127)
        state->jump_recovery_timer = (signed char)(count + 1);
    if (requested)
    {
        long jump_count = (long)((float)game_time_globals->tick_rate * 0.3f + 0.5f);
        if (biped->unit.player_index == -1 || biped->biped.jump_control_ticks < jump_count)
        {
            if (game_time_globals->tick_length * (float)state->jump_recovery_timer > biped_ground_minimum_jump_hold_seconds)
            {
                if (biped_jump(biped_index))
                {
                    biped->biped.jump_control_ticks = (signed char)jump_count;
                    result = true;
                }
            }
        }
    }
    return result;
}

// @address 0x399d58 ?biped_update_choose_seat_and_state_from_physics_animation_state@@YAXJW4e_animation_state@s_character_physics_update_output_datum@@_NPAJ2PA_N@Z
static void biped_update_choose_seat_and_state_from_physics_animation_state(
    long biped_index,
    s_character_physics_update_output_datum::e_animation_state animation_state,
    bool physics_state_urgent,
    long *seat_desired,
    long *state_desired,
    bool *state_is_urgent)
{
    if ((unsigned short)biped_ground_state_get(biped_ground_unit_get(biped_index))->landing == _biped_landing_hard)
        return;

    long desired_mode = biped_ground_get_desired_mode(biped_index);
    *seat_desired = desired_mode;
    if (!motor_animation_test_mode(biped_index, desired_mode))
        *seat_desired = _string_id_global__combat;

    if (*state_desired == _string_id_global__idle)
    {
        switch (animation_state)
        {
        case s_character_physics_update_output_datum::_state_idle: *state_desired = _string_id_global__idle; break;
        case s_character_physics_update_output_datum::_state_move_right: *state_desired = _string_id_global__move_right; break;
        case s_character_physics_update_output_datum::_state_move_left: *state_desired = _string_id_global__move_left; break;
        case s_character_physics_update_output_datum::_state_move_front: *state_desired = _string_id_global__move_front; break;
        case s_character_physics_update_output_datum::_state_move_back: *state_desired = _string_id_global__move_back; break;
        case s_character_physics_update_output_datum::_state_stunned_move_right: *state_desired = _string_id_global__stunned_right; break;
        case s_character_physics_update_output_datum::_state_stunned_move_left: *state_desired = _string_id_global__stunned_left; break;
        case s_character_physics_update_output_datum::_state_stunned_move_front: *state_desired = _string_id_global__stunned_front; break;
        case s_character_physics_update_output_datum::_state_stunned_move_back: *state_desired = _string_id_global__stunned_back; break;
        case s_character_physics_update_output_datum::_state_climb_up:
            *state_desired = _string_id_global__climb_up;
            break;
        case s_character_physics_update_output_datum::_state_climb_down:
            *state_desired = _string_id_global__climb_down;
            break;
        }

        if (animation_state != s_character_physics_update_output_datum::_state_none)
            *state_is_urgent = physics_state_urgent;

        if (*state_desired == _string_id_global__idle && !*state_is_urgent)
        {
            c_animation_channel *channel = (c_animation_channel *)motor_animation_resource_get_channel(biped_index, _motor_resource_state);
            if ((channel->m_state_flags.get_unsafe() & FLAG(_animation_state_reached_last_frame_bit)) == 0 && channel->m_impulse_name >= _string_id_global__turn_left && channel->m_impulse_name <= _string_id_global__turn_right)
                *state_desired = channel->m_impulse_name;
        }
    }
}


static __forceinline bool biped_ground_is_running_invisible_crouched_uber_melee(long object_index)
{
    biped_datum *biped = biped_ground_unit_get(object_index);
    bool result = false;
    if (biped->biped.physics.m_mode == c_character_physics_component::_mode_melee &&
        biped->biped.physics.get_mode_melee()->is_running_invisible_crouched_uber_melee())
        result = true;
    return result;
}

// @address 0x399ef0 ?biped_ground_update_moving@@YA_NJPAUs_animation_control_data@@PAUs_character_physics_update_input_datum@@PAUs_character_physics_update_output_datum@@@Z
bool biped_ground_update_moving(long biped_index, s_animation_control_data *animation_control_data,
    s_character_physics_update_input_datum *physics_input, s_character_physics_update_output_datum *physics_output)
{
    biped_datum *biped = biped_ground_unit_get(biped_index);
    c_biped_ground_state *state = biped_ground_state_get(biped);
    c_animation_manager *manager = (c_animation_manager *)((char *)biped + biped->object.animation.offset);
    biped_update_choose_seat_and_state_from_physics_animation_state(biped_index, physics_output->animation_state, physics_output->animation_state_urgent,
        &animation_control_data->mode_desired, &animation_control_data->state_desired, &animation_control_data->state_is_urgent);
    if (biped->unit.player_index != -1)
    {
        bool enabled = ((((biped_definition *)tag_get('bipd', biped->object.definition_index))->physics.flags >> s_character_physics_definition::_use_player_physics_bit) & 1) != 0;
        if (enabled)
        {
            long animation_state = animation_control_data->state_desired;
            if (animation_control_data->state_desired == _string_id_global__idle && state->state == 1)
            {
                if (state->last_desired_biped_state)
                    state->idle_enter_ticks = 0;
                else
                    state->idle_enter_ticks++;
                if (game_time_globals->tick_length * (float)state->idle_enter_ticks < 0.1f)
                    animation_control_data->state_desired = manager->m_goal_settings.state;
            }
            state->last_desired_biped_state = get_biped_state_index_from_string((c_animation_manager *)manager, animation_state);
        }
    }
    if (biped->biped.physics.m_mode == c_character_physics_component::_mode_ground && (unsigned short)state->landing != 0xffff)
        biped_landing_animation(biped_index, animation_control_data);
    else
        biped->biped.landing_recovery_offset = 0.0f;
    state->flags &= ~1;
    if (physics_output->flags & FLAG(s_character_physics_update_output_datum::_mode_failed_bit))
    {
        bool enter = true;
        switch (biped->biped.physics.m_mode)
        {
        case c_character_physics_component::_mode_posture:
            state->flags |= 1;
            state->sentinel_offset.i = physics_input->sentinel.animation_position.x - physics_input->sentinel.position.x;
            state->sentinel_offset.j = physics_input->sentinel.animation_position.y - physics_input->sentinel.position.y;
            state->sentinel_offset.k = physics_input->sentinel.animation_position.z - physics_input->sentinel.position.z;
            enter = false;
            break;
        case c_character_physics_component::_mode_melee:
        {
            s_action_state *animation = (s_action_state *)((char *)biped + biped->unit.action_offset);
            if (animation->player_melee_state != -1 && animation->player_melee_tick <= animation->player_melee_attack_tick)
                enter = false;
            else if (biped_ground_is_running_invisible_crouched_uber_melee(biped_index))
                ::biped_exit_invisible_crouched_uber_melee(biped_index);
            break;
        }
        }
        if (enter)
            ::biped_enter_default_physics(biped_index);
    }
    return true;
}

enum e_effect_type;
enum e_contact_point;

// @address 0x39a4c0 ?biped_slipping_sounds@@YAXJPAUs_animation_control_data@@@Z
void biped_slipping_sounds(long biped_index, s_animation_control_data *animation_control_data)
{
    real_vector3d velocity;
    float seconds_per_tick = game_time_globals->tick_length;
    biped_datum *biped = biped_ground_unit_get(biped_index);
    c_biped_ground_state *state = biped_ground_state_get(biped);
    if ((float)state->slipping_ticks * seconds_per_tick > 0.1f)
    {
        object_get_velocities(biped_index, &velocity, 0);
        if (biped_ground_magnitude_squared3d(&velocity) > 1.0f)
            biped_make_footstep(biped_index, _material_effect_biped_sliding, _contact_point_both_feet, 1.0f);
    }
}

// @address 0x39b2c0 biped_ground_transition_to_airborne
extern "C" bool biped_ground_transition_to_airborne(int object_index)
{
    float scale = 0.18f;
    biped_datum *unit = biped_ground_unit_get(object_index);
    c_biped_ground_state *state = biped_ground_state_get(unit);
    biped_definition *definition = (biped_definition *)tag_get('bipd', unit->object.definition_index);
    float multiplier = definition->physics.ground.airborne_reaction_time_scale;
    if (multiplier > 0.0f) scale = multiplier * scale;
    return !(bool)(_rotl(unit->object.physics_flags, 32 - _object_at_rest_bit) & 1) && (unit->biped.physics.m_flags & FLAG(c_character_physics_component::_no_contact_with_ground_bit)) != 0
        && state->airborne_ticks >= (int)((float)game_time_globals->tick_rate * scale + 0.5f)
        && unit->biped.physics.m_mode == c_character_physics_component::_mode_ground;
}


static __forceinline real_vector2d *biped_ground_set_real_vector2d(real_vector2d *vector, float i, float j)
{
    vector->i = i;
    vector->j = j;
    return vector;
}

static __forceinline float biped_ground_dot_product2d(const real_vector2d *a, const real_vector2d *b)
{
    return a->i * b->i + a->j * b->j;
}

static __forceinline float biped_ground_game_tick_length()
{
    return game_time_globals->tick_length;
}

// match: 0x398e50: precise float keeps fsubs+fsqrts unfused in the pivot discriminant.
#pragma float_control(precise, on, push)
// match: 0x398e50: fenv access serializes the pivot discriminant FP evaluation.
#pragma fenv_access(on)
static __forceinline float biped_ground_pivot_discriminant(float determinant_term, float radius_term)
{
    return radius_term - determinant_term;
}
// match: 0x398e50: restores default fenv access after the pivot discriminant.
#pragma fenv_access(off)
// match: 0x398e50: restores default float control after the pivot discriminant.
#pragma float_control(pop)

static __forceinline bool biped_ground_test_pivot_flag(unsigned short flags, long bit)
{
    return (flags & (1UL << bit)) != 0;
}

static __forceinline bool biped_ground_test_physics_flag(unsigned long flags, long bit)
{
    return (flags & (1UL << bit)) != 0;
}

// @address 0x398e50 ?limit_moving_turn_amount_using_pivot@@YAMJM@Z
float limit_moving_turn_amount_using_pivot(long biped_index, float proposed_turning_amount)
{
    biped_datum *biped = biped_ground_unit_get(biped_index);
    biped_definition *definition = (biped_definition *)tag_get('bipd', biped->object.definition_index);
    float result = proposed_turning_amount;
    if (biped_ground_test_pivot_flag(biped->biped.flags, _biped_turn_on_pivot_point) && !biped_ground_test_physics_flag(definition->physics.flags, s_character_physics_definition::_climb_any_surface_bit))
    {
        real_matrix4x3 world_matrix;
        real_matrix4x3 inverse_matrix;
        real_point3d local_pivot;
        object_get_world_matrix(biped_index, &world_matrix);
        memcpy(&inverse_matrix, &world_matrix, sizeof(real_matrix4x3));
        matrix4x3_transform_point(&world_matrix, &biped->biped.pivot_point, &inverse_matrix.position);
        matrix4x3_inverse_transform_point(&inverse_matrix, &world_matrix.position, &local_pivot);
        real_vector2d pivot_vector;
        biped_ground_set_real_vector2d(&pivot_vector, local_pivot.x, local_pivot.y);
        float pivot_distance_squared = biped_ground_dot_product2d(&pivot_vector, &pivot_vector);
        if (pivot_distance_squared > 0.0001f)
        {
            real_vector3d velocity;
            object_get_velocities(biped_index, &velocity, 0);
            real_point2d future_position;
            float velocity_i = velocity.i;
            float velocity_j = velocity.j;
            float tick_length = biped_ground_game_tick_length();
            future_position.x = world_matrix.position.x - velocity_i * tick_length;
            future_position.y = world_matrix.position.y - velocity_j * tick_length;
            float speed_squared = velocity_i * velocity_i + velocity_j * velocity_j;
            if (speed_squared < 0.0001f)
            {
                result = 0.0f;
            }
            else
            {
                real_vector2d direction;
                direction.i = velocity.i;
                direction.j = velocity.j;
                normalize2d(&direction);
                float dx = direction.j;
                float dy = -direction.i;
                float x1 = future_position.x;
                float y1 = future_position.y;
                float x2 = future_position.x + dx;
                float determinant = x1 * (future_position.y + dy) - x2 * y1;
                float dr_squared = dx * dx + dy * dy;
                float radius_term = pivot_distance_squared * dr_squared;
                float determinant_term = determinant * determinant;
                float discriminant = biped_ground_pivot_discriminant(determinant_term, radius_term);
                if (discriminant > 0.0f)
                {
                    float sign_dy;
                    if (!(dy < 0.0f))
                        sign_dy = 1.0f;
                    else
                        sign_dy = -1.0f;
                    float abs_dy = (float)fabs((double)dy);
                    float root = __fsqrts(biped_ground_pivot_discriminant(determinant_term, radius_term));
                    float inverse_dr_squared = 1.0f / dr_squared;
                    float determinant_dy = determinant * dy;
                    float root_abs_dy = root * abs_dy;
                    float negative_determinant_dx = -(determinant * dx);
                    float root_sign_dx = (root * sign_dy) * dx;
                    real_vector2d intersection0;
                    intersection0.i = (root_sign_dx + determinant_dy) * inverse_dr_squared;
                    intersection0.j = (negative_determinant_dx + root_abs_dy) * inverse_dr_squared;
                    normalize2d(&intersection0);
                    real_vector2d intersection1;
                    intersection1.i = (determinant_dy - root_sign_dx) * inverse_dr_squared;
                    intersection1.j = (negative_determinant_dx - root_abs_dy) * inverse_dr_squared;
                    normalize2d(&intersection1);
                    float angle0 = signed_angle_between_vectors2d(&pivot_vector, &intersection0);
                    float angle1 = signed_angle_between_vectors2d(&pivot_vector, &intersection1);
                    float minimum_angle = angle0 > angle1 ? angle1 : angle0;
                    float maximum_angle = angle0 > angle1 ? angle0 : angle1;
                    result = PIN(proposed_turning_amount, minimum_angle, maximum_angle);
                }
            }
        }
    }
    return result;
}


static __forceinline float biped_ground_turning_cosine(float angle)
{
    return (float)cos((double)angle);
}

static __forceinline float biped_ground_turning_sine(float angle)
{
    return (float)sin((double)angle);
}

static __forceinline void biped_ground_facing_cross(const real_vector3d *forward, const real_vector3d *desired, float *result)
{
    *result = desired->i * forward->j - desired->j * forward->i;
}

static __forceinline void biped_ground_facing_dot(const real_vector3d *forward, const real_vector3d *desired, float *result)
{
    *result = forward->i * desired->i + forward->j * desired->j;
}

static __forceinline real_vector2d *biped_ground_rotate_vector2d(const real_vector2d *vector, float sine, float cosine, real_vector2d *result)
{
    float j = sine * vector->i + cosine * vector->j;
    result->i = cosine * vector->i - sine * vector->j;
    result->j = j;
    return result;
}

static __forceinline real_vector3d *biped_ground_set_real_vector3d(real_vector3d *vector, float i, float j, float k)
{
    vector->i = i;
    vector->j = j;
    vector->k = k;
    return vector;
}

// @rdata 0x820222ec
static const float k_biped_ground_maximum_throttle = 1.0f;

// @address 0x3990e8 ?biped_ground_update_turning@@YA_NJPAUs_animation_control_data@@@Z
bool biped_ground_update_turning(long biped_index, s_animation_control_data *animation_control_data)
{
    biped_datum *biped = biped_ground_unit_get(biped_index);
    biped_definition *definition = (biped_definition *)tag_get('bipd', biped->object.definition_index);
    c_biped_ground_state *state = biped_ground_state_get(biped);
    c_animation_manager *animation_manager = (c_animation_manager *)((char *)biped + biped->object.animation.offset);
    bool result = false;
    float remaining_turn = 0.0f;
    if (biped->biped.physics.m_mode != c_character_physics_component::_mode_dead)
    {
        result = true;
        if (biped->biped.physics.m_mode != c_character_physics_component::_mode_melee &&
            biped->biped.physics.m_mode != c_character_physics_component::_mode_climbing)
        {
            bool climbing = false;
            bool melee = false;
            if (animation_manager->m_goal_settings.mode == _string_id_global__asleep)
                climbing = true;
            else if (animation_manager->m_goal_settings.mode == _string_id_global__flaming)
                melee = true;
            if (!climbing)
            {
                biped->object.up = *global_up3d;
                if (biped->object.forward.k != 0.0f)
                {
                    biped->object.forward.k = 0.0f;
                    if (normalize2d(&biped->object.forward.xy) == 0.0f)
                        biped->object.forward = *global_forward3d;
                }
                real_vector3d facing_vector = biped->unit.desired_facing_vector;
                facing_vector.k = 0.0f;
                if (normalize2d(&facing_vector.xy) == 0.0f)
                    facing_vector = biped->object.forward;
                float facing_cross;
                biped_ground_facing_cross(&biped->object.forward, &facing_vector, &facing_cross);
                float facing_dot;
                biped_ground_facing_dot(&biped->object.forward, &facing_vector, &facing_dot);
                bool turning_left = facing_cross > 0.0f;
                if (facing_dot < -0.9f)
                {
                    if (animation_manager->m_goal_settings.state == _string_id_global__turn_right)
                        turning_left = true;
                    else if (animation_manager->m_goal_settings.state == _string_id_global__turn_left)
                        turning_left = false;
                }
                if ((signed char)state->state == 1 || biped_ground_test_physics_flag(definition->flags, _biped_turns_without_animating_bit))
                {
                    float maximum_turning_angle = definition->moving_turning_speed * biped_ground_game_tick_length();
                    real_vector3d new_facing_vector = biped->object.forward;
                    float accumulated_turning_angle = maximum_turning_angle;
                    float turn_amount = maximum_turning_angle;
                    if (biped->unit.player_index == -1)
                    {
                        if (biped_ground_test_pivot_flag(biped->biped.flags, _biped_turn_on_pivot_point))
                        {
                            accumulated_turning_angle += biped->biped.pivot_on_foot_scale_boost;
                            turn_amount = biped->biped.pivot_on_foot_scale * accumulated_turning_angle;
                        }
                        float signed_turn_amount = turning_left ? -turn_amount : turn_amount;
                        float limited_turn_amount = limit_moving_turn_amount_using_pivot(biped_index, signed_turn_amount);
                        turn_amount = PIN((float)fabs((double)limited_turn_amount), 0.0f, k_pi);
                        remaining_turn = MAX(0.0f, accumulated_turning_angle - turn_amount);
                    }
                    float current_facing_angle = (float)fabs((double)angle_between_vectors3d(&facing_vector, &biped->object.forward));
                    if (turn_amount > current_facing_angle * 0.33f)
                        turn_amount = current_facing_angle * 0.33f;
                    float cosine = biped_ground_turning_cosine(turn_amount);
                    float sine = biped_ground_turning_sine(turn_amount);
                    if (turning_left)
                        sine = -sine;
                    if (biped_ground_test_physics_flag(definition->physics.flags, s_character_physics_definition::_climb_any_surface_bit))
                    {
                        rotate_vector_about_axis(&new_facing_vector, &biped->object.up, sine, cosine);
                        real_vector3d relative_vector;
                        cross_product3d(&facing_vector, &new_facing_vector, &relative_vector);
                        facing_cross = dot_product3d(&relative_vector, &biped->object.up);
                    }
                    else
                    {
                        biped_ground_rotate_vector2d(&new_facing_vector.xy, sine, cosine, &new_facing_vector.xy);
                        facing_cross = cross_product2d(&facing_vector.xy, &new_facing_vector.xy);
                    }
                    if ((turning_left && facing_cross < 0.0f) || (!turning_left && facing_cross > 0.0f))
                    {
                        if (biped_ground_test_physics_flag(definition->physics.flags, s_character_physics_definition::_climb_any_surface_bit))
                        {
                            real_vector3d left;
                            cross_product3d(&biped->object.up, &facing_vector, &left);
                            if (normalize3d(&left) > 0.0f)
                                cross_product3d(&left, &biped->object.up, &new_facing_vector);
                        }
                        else
                        {
                            new_facing_vector = facing_vector;
                        }
                        normalize3d(&new_facing_vector);
                    }
                    if (biped->unit.player_index == -1)
                    {
                        float minimum_throttle = MAX(definition->pivot_throttle_scale, 0.1f);
                        float throttle_alignment = dot_product2d(&biped->unit.desired_facing_vector.xy, &new_facing_vector.xy);
                        float maximum_throttle = PIN(throttle_alignment + 0.1f, minimum_throttle, k_biped_ground_maximum_throttle);
                        float throttle_magnitude = square_root(magnitude_squared3d(&biped->unit.animation_throttle));
                        if (maximum_throttle < throttle_magnitude)
                        {
                            float throttle_scale = maximum_throttle / throttle_magnitude;
                            scale_vector3d(&biped->unit.animation_throttle, throttle_scale, &biped->unit.animation_throttle);
                        }
                    }
                    real_vector3d previous_facing_vector = biped->object.forward;
                    biped_set_forward_vector(biped_index, &new_facing_vector);
                    if (biped_ground_test_pivot_flag(biped->biped.flags, _biped_turn_on_pivot_point))
                    {
                        biped->biped.pivot_fixup = *global_zero_vector2d;
                        if (fabs((double)(previous_facing_vector.i - new_facing_vector.i)) >= 0.0001f ||
                            fabs((double)(previous_facing_vector.j - new_facing_vector.j)) >= 0.0001f ||
                            fabs((double)(previous_facing_vector.k - new_facing_vector.k)) >= 0.0001f)
                        {
                            real_matrix4x3 world;
                            real_matrix4x3 previous_world;
                            object_get_world_matrix(biped_index, &world);
                            memcpy(&previous_world, &world, sizeof(real_matrix4x3));
                            previous_world.forward = previous_facing_vector;
                            cross_product3d(&previous_world.up, &previous_world.forward, &previous_world.left);
                            normalize3d(&previous_world.left);
                            cross_product3d(&previous_world.forward, &previous_world.left, &previous_world.up);
                            normalize3d(&previous_world.up);
                            real_point3d pivot;
                            memcpy(&pivot, &biped->biped.pivot_point, sizeof(pivot));
                            real_point3d previous_pivot;
                            real_point3d current_pivot;
                            matrix4x3_transform_point(&previous_world, &pivot, &previous_pivot);
                            matrix4x3_transform_point(&world, &pivot, &current_pivot);
                            real_vector3d delta;
                            vector_from_points3d(&current_pivot, &previous_pivot, &delta);
                            real_vector3d velocity;
                            object_get_velocities(biped_index, &velocity, 0);
                            scale_vector3d(&delta, (float)game_time_globals->tick_rate, &delta);
                            real_vector3d local_velocity;
                            matrix4x3_inverse_transform_vector(&world, &delta, &local_velocity);
                            biped->biped.pivot_fixup.i = local_velocity.i;
                            biped->biped.pivot_fixup.j = local_velocity.j;
                        }
                    }
                }
                else if ((signed char)state->state == 0 && !melee && !biped_ground_test_physics_flag(biped->unit.unit_flags, _unit_aim_without_turning_bit))
                {
                    float turning_threshold = 0.99f;
                    if ((biped->unit.control_flags & FLAG(_unit_control_exact_facing_bit)) == 0)
                        turning_threshold = definition->runtime_cosine_stationary_turning_threshold + 0.0001f;
                    if (facing_dot <= turning_threshold && !biped_ground_test_physics_flag(definition->unit.flags, _unit_is_special_bit))
                    {
                        if (biped->unit.player_index == -1 && biped_ground_test_physics_flag(definition->flags, _biped_snap_turns_bit) &&
                            sqrtf(biped->unit.throttle.k * biped->unit.throttle.k +
                                (biped->unit.throttle.i * biped->unit.throttle.i +
                                biped->unit.throttle.j * biped->unit.throttle.j)) > 0.001f)
                        {
                            biped_set_forward_vector(biped_index, &biped_ground_unit_get(biped_index)->unit.desired_facing_vector);
                        }
                        else
                        {
                            animation_control_data->state_desired = (turning_left ? 1 : 0) + _string_id_global__turn_left;
                        }
                    }
                    if (biped->unit.player_index != -1 && !biped_ground_test_physics_flag(definition->flags, _biped_turns_without_animating_bit) &&
                        !biped_ground_test_physics_flag(definition->physics.flags, s_character_physics_definition::_climb_any_surface_bit))
                    {
                        real_vector2d desired_facing;
                        real_vector2d current_facing;
                        biped_ground_set_real_vector2d(&desired_facing, biped->unit.desired_facing_vector.i, biped->unit.desired_facing_vector.j);
                        biped_ground_set_real_vector2d(&current_facing, biped->object.forward.i, biped->object.forward.j);
                        normalize2d(&desired_facing);
                        normalize2d(&current_facing);
                        float stationary_facing_dot = dot_product2d(&desired_facing, &current_facing);
                        if (stationary_facing_dot < -0.6f)
                        {
                            float stationary_facing_cross = cross_product2d(&desired_facing, &current_facing);
                            if (stationary_facing_cross > 0.0f)
                                biped_ground_rotate_vector2d(&desired_facing,
                                    (float)sin(120.0 * k_degrees_to_radians),
                                    (float)cos(120.0 * k_degrees_to_radians), &current_facing);
                            else
                                biped_ground_rotate_vector2d(&desired_facing,
                                    (float)sin(-120.0 * k_degrees_to_radians),
                                    (float)cos(-120.0 * k_degrees_to_radians), &current_facing);
                            biped_ground_set_real_vector3d(&biped->object.forward, current_facing.i, current_facing.j, 0.0f);
                        }
                    }
                }
            }
        }
    }
    biped->biped.pivot_on_foot_scale_boost = remaining_turn;
    return result;
}


// @address 0x3b08c k_real_math_zero_vector3d_storage

// @address 0x398ce8 ?biped_ground_activate@@YA_NJ@Z
bool biped_ground_activate(long biped_index)
{
    biped_datum *biped = biped_ground_unit_get(biped_index);
    c_biped_ground_state *state = (c_biped_ground_state *)biped_ground_block_get(biped_index, &biped->unit.motor_state_offset);
    state->flags = 0;
    state->motor.generic_flags = 0;
    state->slipping_ticks = 0;
    state->state = 0;
    state->facing_direction = 0;
    state->movement_vector = k_real_math_zero_vector3d_storage;
    state->landing_velocity = 0.0f;
    state->landing_offset = 0.0f;
    state->airborne_ticks = 0;
    state->jump_recovery_timer = 127;
    state->landing_recovery_counter = 0;
    state->landing_recovery_time = 0;
    state->landing = -1;
    state->stop_ticks = 0;
    state->sentinel_offset = k_real_math_zero_vector3d_storage;
    if (biped->biped.physics.m_mode == c_character_physics_component::_mode_flying || biped->biped.physics.m_mode == c_character_physics_component::_mode_dead)
    {
        biped_datum *current = biped_ground_unit_get(biped_index);
        c_character_physics_component *physics = (c_character_physics_component *)&current->biped.physics.m_flags;
        physics->set_mode(c_character_physics_component::_mode_ground);
    }
    return true;
}

// @address 0x39b3a8 ?biped_ground_move@@YA?AW4e_motor_program@@JPAVc_motor_request@@@Z
e_motor_program biped_ground_move(long biped_index, c_motor_request *new_program_motor_request)
{
  e_motor_program result = _motor_program_none;
  biped_datum *unit = biped_ground_unit_get(biped_index);
  c_biped_ground_state *state = biped_ground_state_get(unit);
  s_character_physics_move_output_datum output;
  if (motor_system_biped_move(biped_index, false, (float)state->jump_recovery_timer * game_time_globals->tick_length < 0.16f, false, false, &output) &&
      unit->biped.physics.m_mode == c_character_physics_component::_mode_ground && (output.flags & FLAG(s_character_physics_move_output_datum::_landed_bit)) != 0)
    biped_start_landing(biped_index, unit->biped.physics.get_mode_ground()->get_landing_velocity());
  if (biped_update_jumping(biped_index) || biped_ground_transition_to_airborne(biped_index))
    result = _motor_program_biped_airborne;
  return result;
}


e_motor_result biped_ground_dash_submit(long object_index, const c_motor_request *motor_request)
{
    biped_dash(object_index, motor_request->m_dash.target_unit_index, motor_request->m_dash.ticks_until_attack, motor_request->m_dash.uber_dash);
    return _motor_immediate;
}


static __forceinline real_vector3d *biped_ground_vector_from_points(const real_point3d *a, const real_point3d *b, real_vector3d *v)
{
    v->i = b->x - a->x;
    v->j = b->y - a->y;
    v->k = b->z - a->z;
    return v;
}

// @address 0x398bd8 ?get_infected_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result get_infected_task_submit(long mover_index, const c_motor_request *motor_request)
{
    e_motor_result result = _motor_failed;
    real_point3d position;
    real_vector3d forward;
    object_get_origin(mover_index, &position);
    {
        real_point3d target_position;
        object_get_origin(motor_request->m_get_infected.m_attacking_mover_index, &target_position);
        biped_ground_vector_from_points(&position, &target_position, &forward);
    }
    forward.k = 0.0f;
    if (normalize3d(&forward) <= 0.0f)
    {
        real_vector3d up;
        object_get_orientation(mover_index, &forward, &up);
    }
    if (motor_task_set_posture(mover_index, (e_motor_task)motor_request->m_task, (e_action)motor_request->m_action, _string_id_global__infection_wrestle, _string_id_global__current, true,
            &position, &forward, _motor_resource_mask_all, false, 0))
    {
        biped_datum *unit = biped_ground_unit_get(mover_index);
        unit_action_weapon_stow_immediate(mover_index, true);
        unit->object.body_vitality = 1.0f;
        result = _motor_persistent;
    }
    return result;
}
// @address 0x8e649b ?g_biped_fake_hard_landing@@3_NA
bool g_biped_fake_hard_landing;


// @rdata 0x82022e1c
static const float k_biped_ground_landing_absorbtion = 0.5f;

// @address 0x39a158 ?biped_landing_animation@@YAXJPAUs_animation_control_data@@@Z
void biped_landing_animation(long biped_index, s_animation_control_data *animation_control_data)
{
    biped_datum *biped = biped_ground_unit_get(biped_index);
    c_biped_ground_state *motor_state = (c_biped_ground_state *)biped_ground_block_get(biped_index, &biped->unit.motor_state_offset);
    biped->biped.landing_recovery_offset = 0.0f;
    e_effect_type effect_type = (unsigned short)motor_state->landing == _biped_landing_hard ? _material_effect_biped_jump_land_hard : _material_effect_biped_jump_land;

    bool first = ++motor_state->landing_recovery_counter >= motor_state->landing_recovery_time && motor_state->landing_recovery_counter <= 1;

    if (motor_state->landing_recovery_counter >= motor_state->landing_recovery_time)
    {
        biped_datum *unit = biped_ground_unit_get(biped_index);
        c_biped_ground_state *state = biped_ground_state_get(unit);
        state->landing = -1;
        state->landing_recovery_counter = 0;
        state->landing_recovery_time = 0;
        unit->biped.landing_recovery_offset = 0.0f;
    }

    bool cinematic_in_progress = false;
    if (cinematic_globals)
        cinematic_in_progress = cinematic_globals->cinematic_in_progress;

    if (!cinematic_in_progress && (motor_state->landing_recovery_counter == 1 || first))
        biped_make_footstep(biped_index, effect_type, _contact_point_both_feet, k_biped_ground_maximum_throttle);

    if ((unsigned short)motor_state->landing != 0xffff)
    {
        if (((c_animation_manager *)((char *)biped + biped->object.animation.offset))->m_goal_settings.state == _string_id_global__leap_airborne
            || ((c_animation_manager *)((char *)biped + biped->object.animation.offset))->m_goal_settings.state == _string_id_global__leap_land)
        {
            biped_datum *unit = biped_ground_unit_get(biped_index);
            if (((c_animation_manager *)((char *)unit + unit->object.animation.offset))->find_goal(_string_id_global__current, _string_id_global__current, _string_id_global__current, _string_id_global__leap_land, 0))
            {
                animation_control_data->state_desired = _string_id_global__leap_land;
                return;
            }
        }

        long previous_state = animation_control_data->state_desired;
        biped->biped.landing_recovery_offset = 0.0f;
        short landing = motor_state->landing;
        if (landing == _biped_landing_hard)
        {
            animation_control_data->state_desired = _string_id_global__land_hard;
            if (g_biped_fake_hard_landing)
            {
                animation_control_data->state_desired = _string_id_global__idle;
                if (motor_state->landing_recovery_time > 0)
                {
                    float recovery = (float)motor_state->landing_recovery_counter / (float)motor_state->landing_recovery_time;
                    recovery = PIN(recovery * recovery, 0.0f, k_biped_ground_maximum_throttle);
                    motor_state->landing_offset = motor_state->landing_velocity + motor_state->landing_offset;

                    motor_state->landing_velocity *= k_biped_ground_landing_absorbtion;
                    biped->biped.landing_recovery_offset = -((k_biped_ground_maximum_throttle - recovery) * motor_state->landing_offset);
                    return;
                }
            }
        }
        else if (landing == _biped_landing_soft)
        {
            animation_control_data->state_desired = _string_id_global__idle;
            if (motor_state->landing_recovery_time > 0)
            {
                float recovery = (float)motor_state->landing_recovery_counter / (float)motor_state->landing_recovery_time;
                recovery = PIN(recovery * recovery, 0.0f, k_biped_ground_maximum_throttle);
                motor_state->landing_offset = motor_state->landing_velocity + motor_state->landing_offset;

                motor_state->landing_velocity *= k_biped_ground_landing_absorbtion;
                biped->biped.landing_recovery_offset = (k_biped_ground_maximum_throttle - recovery) * motor_state->landing_offset * -0.75f;
            }
            if (previous_state == _string_id_global__move_front || previous_state == _string_id_global__move_back
                || previous_state == _string_id_global__move_left || previous_state == _string_id_global__move_right)
                animation_control_data->state_desired = previous_state;
        }
    }
}

// @address 0x39a620 ?biped_try_to_make_footsteps@@YAXJ@Z
void biped_try_to_make_footsteps(long biped_index)
{
    bool loud = false;
    bool animate = false;
    biped_datum *unit = biped_ground_unit_get(biped_index);
    c_biped_ground_state *state = biped_ground_state_get(unit);
    unsigned int mode = (unsigned int)(signed char)state->state;
    if (mode >= 1)
    {
        if (mode != 1)
            state->stop_ticks = 0;
        else
            state->stop_ticks = 1;
    }
    else
    {
        signed char count = (signed char)state->stop_ticks;
        if (count > 0)
        {
            count++;
            state->stop_ticks = count;
            if (game_time_globals->tick_length * (float)count > 0.1f)
            {
                loud = true;
                state->stop_ticks = 0;
            }
        }
    }
    if (!loud)
    {
        c_animation_manager *manager = (c_animation_manager *)((char *)unit + unit->object.animation.offset);
        if (manager->m_goal_settings.state == _string_id_global__turn_left || manager->m_goal_settings.state == _string_id_global__turn_right)
        {
            if (((c_animation_manager *)manager)->get_authored_state_time() == 0.0f)
                animate = true;
        }
    }
    if (!loud && !animate)
        return;
    float volume = 1.0f;
    if (loud)
    {
        volume = (float)unit->biped.last_known_speed_scale * 0.007874016f;
        volume = PIN(volume, 0.0f, 1.0f);
    }
    biped_make_footstep(biped_index, _material_effect_biped_shuffle, _contact_point_both_feet, volume);
    unit->biped.last_known_speed_scale = 0;
}


// @address 0x39ace8 ?biped_jump@@YA_NJ@Z
bool biped_jump(long biped_index)
{
    bool result = false;
    biped_datum *biped = biped_ground_unit_get(biped_index);
    c_biped_ground_state *state = biped_ground_state_get(biped);
    c_animation_manager *manager = (c_animation_manager *)
        biped_ground_block_get(biped_index, &biped->object.animation.offset);
    if ((unsigned short)state->landing != _motor_program_biped_airborne && biped->biped.physics.m_mode != c_character_physics_component::_mode_melee)
    {
        float jump_velocity = ((biped_definition *)
            tag_get('bipd', biped->object.definition_index))->jump_velocity;
        real_point3d center_of_mass;
        real_vector3d offset;
        object_get_center_of_mass(biped_index, &center_of_mass);
        bool early;
        {
            real_vector3d axis;
            early = object_get_early_mover_local_space_velocity(biped_index, &center_of_mass, &offset, &axis, false, true);
        }
        long player_index = biped->unit.player_index;
        float offset_k = offset.k;
        float offset_j = offset.j;
        float offset_i = offset.i;
        result = true;
        float one = 1.0f;
        if (player_index != -1)
        {
            float scale = global_game_globals->player_information.begin()->stun_turning_penalty;
            jump_velocity = (one - scale * biped->unit.movement_stun) * jump_velocity;
        }
        real_vector3d point;
        object_get_velocities(biped_index, &point, 0);
        real_vector3d new_point = point;
        real_vector3d velocity = point;
        if (early)
        {
            velocity.i -= offset_i;
            velocity.j -= offset_j;
            velocity.k -= offset_k;
        }
        float up_dot = biped->object.up.i * velocity.i + (biped->object.up.j * velocity.j + biped->object.up.k * velocity.k);
        if (!(up_dot >= jump_velocity))
            point_from_line3d(&new_point, &biped->object.up, jump_velocity - up_dot, &new_point);
        long actor_index = biped->unit.actor_index;
        if (actor_index != -1)
        {
            bool jump_animation = manager->get_state_name() == _string_id_global__leap_start || manager->get_state_name() == _string_id_global__leap_airborne;
            result = actor_aim_jump(actor_index, biped_index, jump_animation,
                jump_velocity, &new_point);
            if (result && early)
            {
                new_point.i += offset_i;
                new_point.j += offset_j;
                new_point.k += offset_k;
            }
        }
        if (result)
        {
            const s_game_globals_falling_damage *effects =
                (const s_game_globals_falling_damage *)global_game_globals->falling_damage.address;
            biped_make_footstep(biped_index, _material_effect_biped_jump, _contact_point_both_feet, one);
            state->jump_recovery_timer = 0;
            object_set_velocities(biped_index, &new_point, 0);
            long effect = effects->jumping_damage.index;
            if (effect != -1)
            {
                real_vector3d neg_up;
                negate_vector3d(&biped->unit.aiming_vector, &neg_up);
                player_effect_start(biped_index, -1, effect, damage_owner_unknown(), &neg_up, one, one, 0, false);
            }
        }
    }
    return result;
}

static __forceinline void biped_ground_clear_landing_flag(unsigned short *flags)
{
    *flags &= ~FLAG(_biped_ejected_from_seat_bit);
}

static __forceinline long biped_ground_round_landing_ticks(float ticks)
{
    return (long)(ticks + 0.5f);
}

static __forceinline float biped_ground_landing_tick_rate_real(const short &ticks_per_second)
{
    return (float)ticks_per_second;
}

static __forceinline float biped_ground_landing_seconds_to_ticks_real(float seconds)
{
    return biped_ground_landing_tick_rate_real(game_time_globals->tick_rate) * seconds;
}


// @address 0x39b0d0 ?biped_start_landing@@YAXJM@Z
void biped_start_landing(long biped_index, float landing_velocity)
{
    const s_game_globals_falling_damage *effects =
        (const s_game_globals_falling_damage *)global_game_globals->falling_damage.address;
    biped_datum *biped = biped_ground_unit_get(biped_index);
    bool force_hard_landing = (bool)((biped->biped.flags >> _biped_ejected_from_seat_bit) & 1);
    c_biped_ground_state *state = biped_ground_state_get(biped);
    const biped_definition *definition = (const biped_definition *)
        tag_get('bipd', biped->object.definition_index);
    float soft_velocity = definition->minimum_soft_landing_velocity;
    float hard_velocity = definition->minimum_hard_landing_velocity;
    float maximum_velocity = definition->maximum_hard_landing_velocity;
    if (force_hard_landing || landing_velocity >= soft_velocity)
    {
        long effect_index;
        float recovery_time;
        float velocity_delta;
        float velocity_range;
        long landing_type;
        if (force_hard_landing)
        {
            recovery_time = definition->maximum_hard_landing_time;
            effect_index = effects->hard_landing_damage.index;
            velocity_delta = maximum_velocity;
            biped_ground_clear_landing_flag(&biped->biped.flags);
            velocity_range = maximum_velocity - hard_velocity;
            landing_type = _biped_landing_hard;
        }
        else
        {
            if (landing_velocity <= 0.0f)
                return;
            if (landing_velocity < hard_velocity)
            {
                recovery_time = definition->maximum_soft_landing_time;
                effect_index = effects->soft_landing_damage.index;
                velocity_delta = landing_velocity - soft_velocity;
                landing_type = _biped_landing_soft;
                velocity_range = hard_velocity - soft_velocity;
            }
            else
            {
                recovery_time = definition->maximum_hard_landing_time;
                effect_index = effects->hard_landing_damage.index;
                velocity_delta = landing_velocity;
                velocity_range = maximum_velocity - hard_velocity;
                landing_type = _biped_landing_hard;
            }
        }
        if (effect_index != -1)
        {
            real_vector3d direction;
            negate_vector3d(&biped->unit.aiming_vector, &direction);
            player_effect_start(biped_index, -1, effect_index, damage_owner_unknown(),
                &direction, 1.0f, 1.0f, 0, false);
        }
        if (velocity_range > 0.0f)
        {
            float scale = velocity_delta / velocity_range;
            scale = PIN(scale, 0.0f, 1.0f);
            long ticks = biped_ground_round_landing_ticks(
                biped_ground_landing_seconds_to_ticks_real(recovery_time) * scale);
            state->landing = landing_type;
            state->landing_recovery_counter = 0;
            state->landing_recovery_time = (signed char)MIN(127, ticks);
            state->landing_velocity = game_time_globals->tick_length * landing_velocity;
        }
    }
}


static __forceinline long biped_ground_object_get_root_object(long object_index)
{
    while (object_index != NONE)
    {
        biped_datum *object = biped_ground_unit_get(object_index);
        if (!(bool)((object->object.flags >> _object_created_with_parent_bit) & 1))
            break;
        object_index = object->object.parent_object_index;
    }
    return object_index;
}



// @address 0x39a7c0 ?biped_ground_update@@YA_NJPAUs_animation_control_data@@@Z
bool biped_ground_update(long object_index, s_animation_control_data *animation_control_data)
{
    s_animation_control_data control;
    control.set_defaults();
    biped_datum *biped = biped_ground_unit_get(object_index);
    c_animation_manager *animation_manager = (c_animation_manager *)((char *)biped + biped->object.animation.offset);
    c_biped_ground_state *state = biped_ground_state_get(biped);
    bool result = false;
    if (biped->object.havok_component_index != NONE && biped_ground_object_get_root_object(biped->object.parent_object_index) == NONE)
    {
        state->state = get_biped_state_index_from_string(animation_manager, animation_manager->get_state_name());
        if (biped->biped.physics.m_flags & FLAG(c_character_physics_component::_no_contact_with_ground_bit))
        {
            if (state->airborne_ticks < 127)
                state->airborne_ticks++;
            result = true;
        }
        else
        {
            state->airborne_ticks = 0;
        }
        if (biped->biped.physics.m_flags & FLAG(c_character_physics_component::_slipping_bit))
        {
            if (state->slipping_ticks < 127)
                state->slipping_ticks++;
            result = true;
        }
        else
        {
            state->slipping_ticks = 0;
        }
        s_character_physics_update_input_datum input;
        biped_update_desired_facing(object_index, false, &state->facing_direction, &state->movement_vector, &state->snap_facing);
        result |= biped_ground_update_turning(object_index, &control);
        result |= biped_update_melee_turning(object_index, &control);
        s_character_physics_update_output_datum output;
        if (motor_system_biped_physics_preupdate_moving(object_index, &input, &output, state->landing == _biped_landing_hard, false, 0.0f, false, false))
        {
            biped_ground_update_moving(object_index, &control, &input, &output);
            motor_system_biped_physics_postupdate_moving(object_index, &input, &output, &control.crouching);
            result = true;
        }
        if (biped->biped.physics.m_mode == c_character_physics_component::_mode_ground &&
            (biped->biped.physics.m_flags & FLAG(c_character_physics_component::_slipping_bit)) && (unsigned short)state->landing == 0xffff)
            biped_slipping_sounds(object_index, &control);
        biped_try_to_make_footsteps(object_index);
    }
    s_animation_state_change_settings settings;
    s_state_changes_requested state_changes;
    bool force = false;
    motor_animation_build_state_change_settings_from_control_data(object_index, &control, &state_changes, &settings);
    {
        s_animation_state_change_settings current_settings;
        animation_manager->get_current_settings(&current_settings);
        s_state_changes_requested changes;
        if (!current_settings.compare_settings(settings, &changes))
        {
            if ((changes.goal_flags.test(_new_mode) || changes.goal_flags.test(_new_state))
                && current_settings.transition.m_primary_animation_id.valid())
            {
                const s_animation_goal_settings *previous_goal = animation_manager->get_previous_goal();
                if (current_settings.transition.m_playback_ratio < 0.75f)
                {
                    if (previous_goal->mode != NONE
                        && previous_goal->weapon_class == settings.goal.weapon_class
                        && previous_goal->weapon_type == settings.goal.weapon_type
                        && previous_goal->state != NONE)
                    {
                        long frame_delay;
                        settings.transition.m_primary_animation_id = animation_manager->locate_transition_animation(
                            previous_goal->mode, previous_goal->state, settings.goal.mode, settings.goal.state, &frame_delay);
                        if (settings.transition.m_primary_animation_id.valid())
                        {
                            settings.transition.m_playback_ratio = current_settings.transition.m_playback_ratio;
                            settings.transition.m_playback_flags.set_unsafe(FLAG(_animation_playback_autoplay_bit) |
                                FLAG(_animation_playback_allow_random_start) | FLAG(_animation_playback_allow_random_variation));
                        }
                        else
                        {
                            settings.transition.m_playback_ratio = 0.0f;
                        }
                        for (long i = 0; i < NUMBEROF(settings.transition.m_blended_animation_id); i++)
                        {
                            settings.transition.m_blended_animation_id[i].clear();
                            settings.transition.m_blended_animation_weight[i] = 0.0f;
                        }
                    }
                }
                else if (previous_goal->mode == settings.goal.mode
                    && previous_goal->weapon_class == settings.goal.weapon_class
                    && previous_goal->weapon_type == settings.goal.weapon_type
                    && previous_goal->state == settings.goal.state
                    && settings.transition.m_primary_animation_id.valid())
                {
                    settings.transition.m_playback_ratio = PIN(1.0f - current_settings.transition.m_playback_ratio, 0.0f, 1.0f);
                }
            }
            if (changes.goal_flags.test(_new_state) && (unsigned short)biped_ground_state_get(biped)->landing != 0xffff)
                settings.interpolation_time = 0.13333334f;
        }
        else
        {
            biped_datum *unit = biped_ground_unit_get(object_index);
            c_motor_task *task = (c_motor_task *)((char *)unit + unit->unit.motor_tasks.offset);
            if (!task || task->program_default())
            {
                c_animation_channel *channel = (c_animation_channel *)motor_animation_resource_get_channel(object_index, _motor_resource_state);
                if ((channel->m_state_flags.get_unsafe() & FLAG(_animation_state_reached_last_frame_bit)) && !current_settings.state.m_playback_flags.test(_animation_playback_loop_bit))
                {
                    settings.state.m_flags.set(k_animation_channel_settings_paused, false);
                    settings.state.m_playback_ratio = 0.0f;
                    force = true;
                    settings.interpolation_time = 0.26666668f;
                }
            }
        }
    }
    result = (NULL != motor_task_execute_state_change_settings(object_index, _motor_task_default, _action_none, &settings, _motor_resource_mask_state, force || control.state_is_urgent)) | result;
    motor_animation_update_analog_blending(object_index);
    return result;
}

// tmp/probe (GAME-CHANGES F52): external names for the retail motor program tables (tmp/probe/fill/motor.spec `name`
// lines) that point at this unit's static submit functions (retail 0x3825a0, 0x3826f8, 0x382850).
e_motor_result biped_ground_bunker_close_submit(long object_index, const c_motor_request *request) { return biped_bunker_close_submit(object_index, request); }
e_motor_result biped_ground_bunker_open_submit(long object_index, const c_motor_request *request) { return biped_bunker_open_submit(object_index, request); }
e_motor_result biped_ground_animation_task_submit(long object_index, const c_motor_request *request) { return animation_task_submit(object_index, request); }
