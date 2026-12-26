#include "game/weapon_set_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "main/port_diagnostics.h"
#endif
// objectslibxbox/motor_tasks_common.obj: from the records 0x395420 0x3954f8 0x395508 0x395740 0x3958b0 0x3959d8 0x395a00 0x395c60 0x395d50 0x396160 0x396188 0x396320 0x3963a8 0x3963d0 0x396430 0x3964b8 0x396718 0x396790 0x396930 0x396a78 0x396bb8 0x396c40 0x396f60 0x397118 0x397370 0x3973c8 0x397518 0x397598 0x3975a8
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "ai/ai_information_data.h"
#include "units/unit_weapon_config_types.h"
#include "math/real_math_types.h"
#include <string.h>
#include "math/real_math.h"
#include <math.h>
#include "objects/object_reference_types.h"
#include "units/motor_enums.h"
#include "units/motor_request.h"
#include "units/motor_task.h"
#include "units/motor_program_state.h"
#include "motor/action_system.h"
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "units/units.h"
#include "ai/prop_dialogue.h"
#include "ai/swarms.h"
#include "motor/motor_system.h"
#include "motor/weapon_actions.h"
#include "objects/damage.h"
#include "physics/havok.h"
#include "units/unit_animation.h"
#include "units/unit_dialogue.h"
#include "motor/motor_tasks_common.h"
#include "game/player_types.h"
#include "animations/animation_id.h"
#include "animations/animation_manager.h"
#include "motor/motor_programs.h"
#include "motor/mover_action_state.h"
#include "motor/motor_event_types.h"
#include "animations/animation_definitions.h"
#include "cache/cache_files.h"
#include "memory/tls_globals.h"
#include "objects/object_header.h"
#include "units/biped_types.h"
#include "game/game_time_inline.h"
#include "ai/actor_datum.h"
#include "ai/actor_globals.h"
#include "ai/ai_dialogue.h"
#include "creatures/creature_datum.h"
#include "ai/behavior_posture_info_types.h"
#include "tag_files/tag_types.h"
#include "units/biped_definitions.h"
#include "items/weapon_definitions.h"
#include "ai/dialogue_event.h"
#include "ai/actor_posture.h"
#include "memory/data.h"
#include "tag_files/tag_groups.h"
#include "math/random_math_range.h"
#include "motor/mover_inline.h"
#include "units/unit_inventory_inline.h"
#include "tag_files/string_ids.h"
#include "units/unit_animation_types.h"
#include "motor/state_change_flag_bits_types.h"
#include "ai/actor_perception.h"
#include "ai/dialogue_event_types.h"

struct ai_information_packet;
// @address 0x3ab418 ?animation_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3ab8f8 ?unit_enter_finished@@YA_NJPAVc_motor_task@@@Z
// @address 0x3ac240 ?posture_exit_finished@@YA_NJPAVc_motor_task@@@Z
// @address 0x3ac2c8 ?posture_exit_interrupted@@YA_NJPAVc_motor_task@@@Z
// @address 0x3ac2f0 ?weapon_animation_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3ac350 ?weapon_stow_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3ac3d8 ?weapon_draw_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3ad038 ?posture_animation_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3ad290 ?biped_force_airborne_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3ad4b8 ?leap_anticipation_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3ad4c8 ?leap_recovery_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x2a04a0 ?find_goal@c_animation_manager@@QBA_NJJJJJ@Z
// @address 0x36c050 ?motor_animation_default_ground_mode@@YAJJ@Z
// @address 0x36bce8 ?motor_animation_set_mode_weapons_and_state@@YA_NJJJJJMJJ_N@Z
// @address 0xf8270 ?motor_animation_test_mode@@YA_NJJJJ@Z
// @address 0x36b338 ?motor_animation_test_mode_and_impulse@@YA_NJJJJJ@Z
// @address 0x36cd58 ?motor_animation_unit_entry_finished@@YAXJJ@Z
// @address 0x36b410 ?motor_animation_validate_animation@@YA_NJJJPA_N@Z
// @address 0xed400 ?motor_task_allow@@YA_NJW4e_action@@F@Z
// @address 0x36d6b0 ?motor_task_start_animation@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@JJW4e_unit_weapon_config@@FM_N@Z
// @address 0x3833f0 ?set_program@c_motor_program_state@@QAA_NJW4e_motor_program@@@Z
// @address 0x36a8f0 ?unit_align_facing@@YAXJPBTreal_vector3d@@@Z
// @address 0xe92c0 ?unit_weapon_next_index@@YAFJJFF@Z

static __forceinline long motor_tasks_common_mover_get_physics_mode(long object_index)
{
    long result = -1;
    unit_datum *unit = OBJECT_GET(object_index, unit_datum, _object_mask_unit);
    if (unit->object.type == _object_type_biped)
        result = OBJECT_GET(object_index, biped_datum, _object_mask_biped)->biped.physics.get_mode();
    return result;
}
static __forceinline void motor_tasks_common_posture_exit_end(long object_index)
{
    ::motor_animation_posture_exit_end(object_index, motor_animation_default_ground_mode(object_index), _string_id_global__current, _string_id_global__current, _string_id_global__idle);
}
static __forceinline long motor_tasks_common_unit_get_desired_ready_weapon_index(long object_index, long inventory)
{
    unit_datum *unit = OBJECT_GET(object_index, unit_datum, _object_mask_unit);
    long result = -1;
    if (inventory != -1)
    {
        for (long i = 0; i < 2; ++i)
        {
            if (unit->unit.current_weapon_indices[i] == inventory)
            {
                inventory = -1;
                break;
            }
        }
    }
    if (inventory != -1)
        result = unit->unit.weapon_object_indices[inventory];
    return result;
}
static __forceinline bool motor_tasks_common_motor_animation_validate_current(long object_index, long mode, long impulse)
{
    bool valid = false;
    if (motor_animation_test_mode_and_impulse(object_index, mode, _string_id_global__current, _string_id_global__current, impulse))
        valid = true;
    else
    {
        object_datum *object = OBJECT_GET(object_index, object_datum, _object_mask_unit | _object_mask_creature);
        if (((c_animation_manager *)object_header_block_get(object_get(object_index), &object->animation))->find_goal(mode, _string_id_global__current, _string_id_global__current, impulse, 0))
            valid = true;
    }
    return valid;
}
static __forceinline bool motor_tasks_common_ai_posture_allow_animation(long actor, const long &animation)
{
    long posture = actor_get_posture(actor);
    bool result = true;
    if (posture > _ai_posture_none)
    {
        const s_posture_info *info = &k_behavior_posture_info[posture];
        result = false;
        if (!info->debilitated_value)
        {
            switch (animation)
            {
            case _string_id_global__dive_front:
            case _string_id_global__dive_back:
            case _string_id_global__dive_left:
            case _string_id_global__dive_right:
            case _string_id_global__surprise_front:
            case _string_id_global__surprise_back:
            case _string_id_global__brace:
                result = true;
                break;
            }
        }
    }
    return result;
}

// @address 0x3ab340 animated_task_submit
extern "C" int animated_task_submit(long biped_index, long motor_task, const c_motor_request *request)
{
    int result = _motor_failed;
    bool used_default_mode = false;
    if (motor_animation_validate_animation(biped_index, request->m_animation.mode_name, request->m_animation.animation_name, &used_default_mode) && !used_default_mode)
    {
        long mode = request->m_animation.mode_name;
        long impulse = request->m_animation.animation_name;
        float speed = request->m_animation.interpolation_time;
        if (motor_task_start_animation(biped_index, (e_motor_task)motor_task, request->m_action, impulse, mode, k_unit_animation_current_weapon_config, 0, speed, request->force()))
        {
            if (request->m_animation.alignment_valid && object_get(biped_index)->parent_object_index == -1)
                unit_align_facing(biped_index, &request->m_animation.alignment);
            result = _motor_persistent;
        }
    }
    return result;
}

e_motor_result animation_task_submit(long biped_index, const c_motor_request *request)
{
    return (e_motor_result)animated_task_submit(biped_index, _motor_task_animation, request);
}


static __forceinline bool motor_tasks_common_biped_test_flag(const biped_definition *definition, long bit)
{
    return (definition->flags & (1 << bit)) != 0;
}

// @address 0x3ab660 ?biped_stun_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result biped_stun_submit(long biped_index, const c_motor_request *request)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    const biped_definition *definition = ((biped_definition *)tag_get(0, biped->object.definition_index));
    biped->biped.stun_ticks = (unsigned char)(game_seconds_to_ticks_round(definition->stun_duration) < 255
            ? game_seconds_to_ticks_round(definition->stun_duration)
            : 255);
    ::unit_scream(biped_index, _vocalization_stun, -1, _dialogue_priority_scream, 0, 0);
    if (biped->biped.stun_ticks > 1 && motor_tasks_common_biped_test_flag(definition, _biped_dead_physics_when_stunned_bit) && biped->biped.physics.get_mode() != c_character_physics_component::_mode_dead)
    {
        long half_ticks = biped->biped.stun_ticks >> 1;
        if (half_ticks > 0)
            biped->biped.stun_ticks += _random_range(tls_random_seed(), __FILE__, __FUNCTION__, __LINE__, 0, (short)half_ticks);
        object_set_at_rest(biped_index, false);
        c_motor_program_state *state = (c_motor_program_state *)((char *)biped + biped->unit.motor_state.offset);
        state->set_program(biped_index, _motor_program_biped_dead);
    }
    return _motor_immediate;
}


// @address 0x3ab7d0 ?unit_enter_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result unit_enter_submit(long unit_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    bool force = request->force();
    bool animate = request->m_unit_enter.immediate;
    short seat_index = request->m_unit_enter.seat_index;
    long vehicle_index = request->m_unit_enter.unit_index;
    e_action action = request->m_action;
    bool immediate = false;
    c_motor_task *task = 0;
    if ((force || motor_task_allow(unit_index, action, _motor_resource_mask_all)) &&
        motor_task_enter_seat_internal(unit_index, vehicle_index, seat_index, animate, action, &immediate, force))
    {
        if (immediate)
            motor_animation_unit_entry_finished(unit_index, action);
        else
            task = motor_task_new(unit_index, _motor_resource_state, _motor_resource_mask_state, _motor_resource_mask_all, _motor_task_unit_enter, action);
    }
    if (task || immediate)
    {
        result = immediate ? _motor_immediate : _motor_persistent;
        s_object_header *header = object_header_get(unit_index);
        if (header->object_type == _object_type_biped)
        {
            biped_datum *biped = (biped_datum *)header->datum;
            c_motor_program_state *state = (c_motor_program_state *)((char *)biped + biped->unit.motor_state.offset);
            state->set_program(unit_index, _motor_program_biped_vehicle);
        }
    }
#if !defined(_XBOX) || defined(__clang__)
    PD_EVENT(PD_VEHICLE, 1, unit_index & 0xffff, seat_index, result);
#endif
    return result;
}

bool unit_enter_finished(long unit_index, c_motor_task *motor_task)
{
    motor_animation_unit_entry_finished(unit_index, _action_vehicle_enter);
    return true;
}


static __forceinline c_motor_task *motor_tasks_common_motor_task_exit_seat(long unit_index, e_motor_task type, e_action action, bool force)
{
    c_motor_task *task = 0;
    if (force || motor_task_allow(unit_index, action, _motor_resource_mask_all))
    {
        bool exited = false;
        if (motor_animation_exit_seat_internal(unit_index, action == _action_vehicle_exit_and_detach ? _string_id_global__exit_and_detach : _string_id_global__exit, &exited) && !exited)
            task = motor_task_new(unit_index, _motor_resource_state, _motor_resource_mask_state, _motor_resource_mask_all, type, action);
    }
    return task;
}

static __forceinline void motor_tasks_common_actor_handle_seat_exit_start(long actor_index)
{
    if (tls_actor_globals()->ai_initialized_for_map)
        actor_dialogue_event(actor_index, _dialogue_vehicle_exit, datum_get<actor_datum>(tls_actor_data(), actor_index)->root_vehicle_index, NULL);
}

static __forceinline void motor_tasks_common_ai_player_handle_seat_exit_start(long player_index)
{
    c_dialogue_event event(_dialogue_vehicle_exit, datum_get<player_datum>(tls_player_data(), player_index)->unit_index, -1, -1, -1, 0);
    ai_dialogue_event(&event);
}

// @address 0x3ab920 ?unit_exit_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result unit_exit_submit(long unit_index, const c_motor_request *request)
{
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    e_motor_result result = _motor_failed;
    if (request->m_exit.immediate)
    {
        e_motor_program program = _motor_program_none;
        if (request->force() || motor_task_allow(unit_index, request->m_action, _motor_resource_mask_state))
        {
            motor_task_interrupt(unit_index, _motor_resource_mask_state, 0);
            motor_animation_exit_seat_immediate(unit_index, 0, 0, false, 0, (long *)&program);
            if (object_header_get(unit_index)->object_type == _object_type_biped)
            {
                c_motor_program_state *state = (c_motor_program_state *)((char *)unit + unit->unit.motor_state.offset);
                state->set_program(unit_index, _motor_program_biped_airborne);
            }
            result = _motor_immediate;
        }
    }
    else
    {
        unit->unit.impulse_vehicle_from_seat_ticks = false;
        if (motor_tasks_common_motor_task_exit_seat(unit_index, _motor_task_exit, request->m_action, request->force()))
        {
            s_action_state *action = (s_action_state *)((char *)unit + unit->unit.action.offset);
            if (request->m_exit.exit_to_standing)
                action->flags |= FLAG(_unit_action_vehicle_exit_to_standing_bit);
            else
                action->flags &= ~FLAG(_unit_action_vehicle_exit_to_standing_bit);
            if (request->m_exit.exit_and_detach)
                action->flags |= FLAG(_unit_action_vehicle_exit_and_detach_bit);
            else
                action->flags &= ~FLAG(_unit_action_vehicle_exit_and_detach_bit);
            if (unit->unit.actor_index != -1)
                motor_tasks_common_actor_handle_seat_exit_start(unit->unit.actor_index);
            else if (unit->unit.player_index != -1)
                motor_tasks_common_ai_player_handle_seat_exit_start(unit->unit.player_index);
            result = _motor_persistent;
        }
    }
#if !defined(_XBOX) || defined(__clang__)
    PD_EVENT(PD_VEHICLE, 2, unit_index & 0xffff, request->m_exit.immediate, result);
#endif
    return result;
}


// @address 0x3abc70 ?biped_accelerate@@YAXJPBTreal_vector3d@@@Z
void biped_accelerate(long biped_index, const real_vector3d *acceleration)
{
    biped_datum *biped = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    const biped_definition *definition = ((biped_definition *)tag_get(0, biped->object.definition_index));
    if (!(bool)((definition->unit.flags >> _unit_is_special_bit) & 1))
    {
        bool relaxing = motor_system_relaxation_state(biped_index) != _biped_relaxation_state_none;
        bool airborne;
        if (relaxing || magnitude_squared3d(acceleration) > 1.4f * 1.4f)
            airborne = true;
        else
            airborne = false;
        bool apply_angular = false;
        real_vector3d linear_acceleration = *acceleration;
        real_vector3d angular_acceleration = *global_zero_vector3d;
        if (!(bool)((biped->object.damage_flags >> _object_dead_bit) & 1))
            scale_vector3d(&linear_acceleration, 0.5f, &linear_acceleration);
        if (!relaxing)
        {
            float magnitude = sqrtf(magnitude_squared3d(&linear_acceleration));
            normalize3d(&linear_acceleration);
            linear_acceleration.k += 0.45f;
            normalize3d(&linear_acceleration);
            linear_acceleration.i *= magnitude;
            linear_acceleration.j *= magnitude;
            linear_acceleration.k *= magnitude;
        }
        biped->biped.physics.m_flags |= FLAG(c_character_physics_component::_slipping_bit);
        if ((bool)((biped->object.damage_flags >> _object_dead_bit) & 1) || (bool)((definition->physics.flags >> s_character_physics_definition::_climb_any_surface_bit) & 1) || biped->biped.physics.get_mode() == c_character_physics_component::_mode_flying)
        {
            unsigned long *seed = tls_random_seed();
            random_seed_next(seed);
            float random = (float)(*seed >> 16) * 1.5259022e-05f;
            float angular_speed = sqrtf(magnitude_squared3d(&linear_acceleration)) * ((random + 1.0f) * 0.5f) * 1.5707964f;
            if (angular_speed >= 0.3f)
                angular_speed = 0.3f;
            real_vector3d axis;
            cross_product3d(global_up3d, &linear_acceleration, &axis);
            normalize3d(&axis);
            scale_vector3d(&axis, angular_speed, &angular_acceleration);
            apply_angular = airborne || !(bool)((biped->object.damage_flags >> _object_dead_bit) & 1);
        }
        if (airborne)
        {
            c_motor_request request;
            request.setup_force_airborne(_action_none);
            motor_system_submit(biped_index, &request);
        }
        bool apply_linear = biped->biped.physics.get_mode() != c_character_physics_component::_mode_dead || airborne;
        if (apply_linear || apply_angular)
            object_apply_acceleration(biped_index, -1, NULL, apply_linear ? &linear_acceleration : NULL, apply_angular ? &angular_acceleration : NULL);
        if ((bool)((biped->object.damage_flags >> _object_dead_bit) & 1) && airborne && biped->object.parent_object_index == -1 && biped->biped.physics.get_mode() == c_character_physics_component::_mode_dead &&
            motor_system_relaxation_state(biped_index) == _biped_relaxation_state_none && acceleration->i * acceleration->i + (acceleration->j * acceleration->j +
                acceleration->k * acceleration->k) > 1.4f * 1.4f)
        {
            real_vector3d forward = *acceleration;
            forward.k = 0.0f;
            if (normalize3d(&forward) > 0.0f)
                object_set_position_direct(biped_index, NULL, &forward, global_up3d, NULL, false);
        }
    }
}

// @address 0x3ac080 ?biped_accelerate_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result biped_accelerate_submit(long object_index, const c_motor_request *request)
{
    biped_accelerate(object_index, &request->m_accelerate.acceleration);
    return _motor_immediate;
}

// @rdata 0x82022e18
static const float k_posture_exit_interpolation_time = 0.1f;

// @address 0x3ac0a8 ?posture_exit_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result posture_exit_submit(long unit_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    if (motor_tasks_common_mover_get_physics_mode(unit_index) == c_character_physics_component::_mode_posture || mover_get_motor_program(unit_index) == _motor_program_biped_posture)
    {
        if (request->m_exit.immediate)
            result = _motor_immediate;
        else
        {
            bool force = request->force();
            if (force || motor_task_allow(unit_index, request->m_action, _motor_resource_mask_state))
            {
                c_motor_task *task = 0;
                if (request->m_exit.attempt_idle_exit)
                {
                    force = request->force();
                    task = motor_task_set_mode_and_state(unit_index, _motor_task_exit, request->m_action, _string_id_global__current, _string_id_global__exit_patrol,
                        k_posture_exit_interpolation_time, _motor_resource_mask_all, 0, k_animation_playback_once_flags, force);
                }
                if (!task)
                    task = motor_task_set_mode_and_state(unit_index, _motor_task_exit, request->m_action, _string_id_global__current, _string_id_global__exit,
                        k_posture_exit_interpolation_time, _motor_resource_mask_all, 0, k_animation_playback_once_flags, request->force());
                if (task)
                {
                    task->exit_to_standing = request->m_exit.exit_to_standing;
                    result = _motor_persistent;
                }
                else
                    result = _motor_immediate;
            }
            else
                result = _motor_failed;
        }
        if (result == _motor_immediate)
        {
            c_motor_program_state *state = (c_motor_program_state *)((char *)object + object->unit.motor_state.offset);
            motor_tasks_common_posture_exit_end(unit_index);
            if (request->m_exit.exit_to_standing)
                state->set_program(unit_index, _motor_program_biped_ground);
            else
                state->set_program(unit_index, _motor_program_biped_airborne);
        }
    }
    return result;
}

bool posture_exit_finished(long unit_index, c_motor_task *motor_task)
{
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(object_get(unit_index), &object->unit.motor_state);
    motor_tasks_common_posture_exit_end(unit_index);
    if (motor_task->exit_to_standing)
        state->set_program(unit_index, _motor_program_biped_ground);
    else
        state->set_program(unit_index, _motor_program_biped_airborne);
    return true;
}

bool posture_exit_interrupted(long unit_index, c_motor_task *motor_task)
{
    posture_exit_finished(unit_index, motor_task);
    return true;
}

e_motor_result weapon_animation_submit(long mover_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    bool force = request->force();
    float speed = request->m_weapon_animation.interpolation_time;
    long config = request->m_weapon_animation.weapon_config;
    long animation = request->m_weapon_animation.animation_name;
    e_action action = request->m_action;
    if (motor_task_start_animation(mover_index, _motor_task_weapon_animation, action, animation, _string_id_global__current, (e_unit_weapon_config)config, 0, speed, force))
    {
        result = _motor_persistent;
    }
    return result;
}

e_motor_result weapon_stow_submit(long unit_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    signed char ready_index = unit->unit.current_weapon_indices[_unit_weapon_set_primary];
    if (ready_index != -1 && unit->unit.weapon_object_indices[ready_index] != -1 && unit_action_weapon_stow_immediate(unit_index, true))
        result = _motor_immediate;
    return result;
}

e_motor_result weapon_draw_submit(long unit_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    if (unit_inventory_get_weapon_or_none(unit_index, unit->unit.current_weapon_indices[_unit_weapon_set_primary]) != -1)
    {
        result = _motor_immediate;
    }
    else if (request->m_weapon_draw.m_immediate || motor_task_allow(unit_index, request->m_action, _motor_resource_mask_all))
    {
        result = _motor_immediate;
        short inventory = unit_weapon_next_index(unit_index, _string_id_global__armored, -1, 0);
        long mode;
        if (inventory != -1)
        {
            mode = _string_id_global__armored;
        }
        else
        {
            inventory = unit_weapon_next_index(unit_index, _string_id_global__combat, -1, 0);
            if (inventory != -1)
                mode = _string_id_global__combat;
        }
        if (inventory != -1)
        {
            unit->unit.desired_weapon_indices[_unit_weapon_set_primary] = (unsigned char)inventory;
            long weapon_index = motor_tasks_common_unit_get_desired_ready_weapon_index(unit_index, inventory);
            if (weapon_index != -1)
            {
                object_datum *weapon = OBJECT_GET(weapon_index, object_datum, _object_mask_weapon);
                weapon_definition *definition = ((weapon_definition *)tag_get(0, weapon->definition));
                long weapon_class = definition->weapon_class_name;
                long weapon_type = definition->weapon_name;
                if (motor_animation_test_mode(unit_index, mode, weapon_class, weapon_type))
                {
                    c_motor_task *task = 0;
                    bool alternate = request->m_weapon_draw.m_to_weapon_up;
                    long animation = alternate ? _string_id_global__draw_wpn_fast : _string_id_global__draw_wpn_slow;
                    ::unit_animation_set_weapon(unit_index, weapon_class, weapon_type, true);
                    if (!request->m_weapon_draw.m_immediate)
                        task = motor_task_start_animation(unit_index, request->m_task, request->m_action, animation, mode,
                            k_unit_animation_primary_weapon_only, _motor_resource_mask_impulse, k_standard_interpolation_time, true);
                    if (task)
                    {
                        result = _motor_persistent;
                    }
                    else if (request->m_weapon_draw.m_immediate ||
                        motor_animation_set_mode_weapons_and_state(
                            unit_index, mode, weapon_class, weapon_type, _string_id_global__idle, 0.0f, FLAG(_allow_default_state), k_animation_playback_once_flags, false))
                    {
                        ::weapon_draw_event(unit_index, task, _motor_event_animation_event);
                        result = _motor_immediate;
                    }
                }
            }
        }
    }
    return result;
}

enum
{
    _animation_damage_type_soft_ping = 0,
    _animation_damage_type_hard_ping,
    _animation_damage_type_soft_kill,
    _animation_damage_type_hard_kill,
    NUMBER_OF_ANIMATION_DAMAGE_TYPES
};

// Per unit ping type: the animation damage type, animation name and animation class the ping plays.
// @rdata 0x82028b74..0x82028bd4
static const long k_unit_ping_damage_types[8] = { -1, _animation_damage_type_soft_ping, _animation_damage_type_hard_ping, _animation_damage_type_soft_kill, _animation_damage_type_soft_kill, -1, -1, _animation_damage_type_hard_kill };
static const long k_unit_ping_animation_names[8] = {
    -1, -1, _string_id_global__h_ping, _string_id_global__landing_dead, _string_id_global__landing_dead, _string_id_global__airborne_dead, _string_id_global__landing_dead, _string_id_global__landing_dead
};
static const long k_unit_ping_animation_classes[8] = {
    -1, -1, -1, _string_id_global__combat, _string_id_global__combat, _string_id_global__combat, _string_id_global__combat, _string_id_global__combat
};
// @rdata-end

void motor_ping_get_animation_data(short ping_type, long *state_ref, long *mode_ref, long *damage_impulse_ref)
{
    if (state_ref)
        *state_ref = k_unit_ping_animation_names[ping_type];
    if (mode_ref)
        *mode_ref = k_unit_ping_animation_classes[ping_type];
    if (damage_impulse_ref)
    {
        short damage_type = (short)k_unit_ping_damage_types[ping_type];
        if (damage_type != -1)
            *damage_impulse_ref = damage_type_string_id_list[damage_type];
        else
            *damage_impulse_ref = -1;
    }
}


// @address 0x3acb60 ?ping_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result ping_task_submit(long unit_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    bool align = request->m_ping.alignment_valid;
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit | _object_mask_creature);
    unsigned short *ping_flags = (unsigned short *)object_header_block_get(object_get(unit_index), &unit->unit.animation_storage);
    c_animation_manager *animation_manager =
        (c_animation_manager *)object_header_block_get(object_get(unit_index), &unit->object.animation);
    short actual_direction = -1;
    long animation, animation_class, damage;
    motor_ping_get_animation_data(request->m_ping.ping_type, &animation, &animation_class, &damage);

    long mode = -1;
    e_motor_resource resource;
    if (animation != -1)
    {
        mode = _string_id_global__current;
        if ((unit->object.parent_object_index == -1 || unit->unit.parent_seat_index == -1) && animation_class != -1)
            mode = animation_class;
        resource = _motor_resource_state;
    }
    else
    {
        resource = _motor_resource_overlay;
    }

    short actual_region;
    if (motor_task_set_ping(unit_index, _motor_task_ping, request->m_action, resource, animation, mode, damage, request->m_ping.damage_direction,
            request->m_ping.damage_part, &actual_direction, &actual_region))
    {
        if (resource == _motor_resource_state)
        {
            object_start_interpolation(unit_index, 0.13333334f);
            *ping_flags |= FLAG(_unit_animation_postpone_weapon_ik_until_interpolation_ends_bit);
        }
        result = _motor_persistent;
        align = (actual_direction == request->m_ping.damage_direction) & align;
    }

    if (request->m_ping.ping_type >= _unit_ping_death_soft)
    {
        bool enable_ping_direction = actual_direction == _animation_damage_direction_back;
        if (enable_ping_direction)
            *ping_flags |= FLAG(_unit_animation_fallen_on_front_bit);
        else
            *ping_flags &= ~FLAG(_unit_animation_fallen_on_front_bit);
        if (result == _motor_failed)
        {
            const biped_definition *definition = ((biped_definition *)tag_get(0, unit->object.definition_index));
            animation_manager->m_flags |= FLAG(_animation_manager_pause_animation);
            *ping_flags |= FLAG(_unit_animation_ignore_translation_bit);
            bool destroy_on_death = (definition->unit.flags >> _unit_is_destroyed_after_dying_bit) & 1;
            if (destroy_on_death && !simulation_query_object_is_predicted(unit_index))
                ::object_destroy_with_information(unit_index, -1, -1, 0, 0);
        }
    }

    if (result != _motor_failed && align && actual_direction != -1)
    {
        real_vector3d facing;
        switch (actual_direction)
        {
        case _animation_damage_direction_back:
            facing = request->m_ping.alignment_vector;
            break;
        case _animation_damage_direction_front:
            negate_vector3d(&request->m_ping.alignment_vector, &facing);
            break;
        case _animation_damage_direction_left:
            cross_product3d(&unit->object.up, &request->m_ping.alignment_vector, &facing);
            break;
        case _animation_damage_direction_right:
            cross_product3d(&request->m_ping.alignment_vector, &unit->object.up, &facing);
            break;
        default:
            // match: 0x3acb60: unreachable hint omits dead branch check
            __assume(0);
        }
        unit_align_facing(unit_index, &facing);
    }
    return result;
}

// @address 0x75bc20 ?g_ping_task@@3Us_motor_task_definition@@A
s_motor_task_definition g_ping_task = { _motor_task_ping, "ping", ping_task_submit, 0, 0, 0, 0, 0 };

e_motor_result posture_animation_task_submit(long biped_index, const c_motor_request *request)
{
    long previous_program = mover_get_motor_program(biped_index);
    long mode = _string_id_global__current;
    e_motor_result result = _motor_failed;
    bool valid = motor_tasks_common_motor_animation_validate_current(biped_index, mode, request->m_animation.animation_name);
    if (!valid)
    {
        biped_datum *unit = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
        bool allowed = true;
        if (unit->unit.actor_index != -1)
            allowed = motor_tasks_common_ai_posture_allow_animation(unit->unit.actor_index, request->m_animation.animation_name);
        if (allowed)
        {
            long ground_mode = motor_animation_default_ground_mode(biped_index);
            bool used_default = false;
            if (motor_animation_validate_animation(biped_index, ground_mode, request->m_animation.animation_name, &used_default))
            {
                if (used_default)
                {
                    if (request->m_animation.disallow_default_mode)
                        mode = -1;
                    else
                        mode = _string_id_global__combat;
                }
                else
                {
                    mode = ground_mode;
                }
                if (mode != -1)
                {
                    c_motor_program_state *state = (c_motor_program_state *)((char *)unit + unit->unit.motor_state.offset);
                    ::motor_animation_posture_exit_end(biped_index, motor_animation_default_ground_mode(biped_index), _string_id_global__current, _string_id_global__current, _string_id_global__idle);
                    state->set_program(biped_index, _motor_program_biped_ground);
                    valid = true;
                }
            }
        }
    }
    if (valid)
    {
        bool force = request->force();
        float playback_speed = request->m_animation.interpolation_time;
        long animation = request->m_animation.animation_name;
        e_action action = request->m_action;
        c_motor_task *task = motor_task_start_animation(
            biped_index, _motor_task_animation, action, animation, mode, k_unit_animation_current_weapon_config, 0, playback_speed, force);
        if (task)
        {
            task->program = (e_motor_program)previous_program;
            result = _motor_persistent;
        }
    }
    return result;
}

e_motor_result biped_force_airborne_submit(long biped_index, const c_motor_request *request)
{
    biped_datum *object = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
    c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(object_get(biped_index), &object->unit.motor_state);
    state->set_program(biped_index, _motor_program_biped_airborne);
    return _motor_immediate;
}

e_motor_result leap_anticipation_task_submit(long biped_index, const c_motor_request *request)
{
    return (e_motor_result)animated_task_submit(biped_index, _motor_task_leap_anticipation, request);
}

e_motor_result leap_recovery_task_submit(long biped_index, const c_motor_request *request)
{
    return (e_motor_result)animated_task_submit(biped_index, _motor_task_leap_recovery, request);
}


static __forceinline c_motor_task *motor_tasks_common_throw_first(long object_index, e_motor_task type, e_action action, float speed, bool force)
{
    return motor_task_start_animation(object_index, type, action, _string_id_global__throw_overheated, _string_id_global__current, k_unit_animation_current_weapon_config, 0, speed, force);
}
static __forceinline c_motor_task *motor_tasks_common_throw_second(long object_index, e_motor_task type, e_action action, float speed, bool force)
{
    return motor_task_start_animation(object_index, type, action, _string_id_global__throw_grenade, _string_id_global__current, k_unit_animation_current_weapon_config, 0, speed, force);
}
static __forceinline c_motor_task *motor_tasks_common_throw_third(long object_index, e_motor_task type, e_action action, float speed, bool force)
{
    return motor_task_start_animation(object_index, type, action, _string_id_global__throw_grenade, _string_id_global__combat, k_unit_animation_current_weapon_config, 0, speed, force);
}

// @address 0x3ac6b0 ?throw_grenade_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result throw_grenade_submit(long unit_index, const c_motor_request *request)
{
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    bool overheated = unit_weapon_in_overheated_loop(unit_index, 0);
    e_motor_result result = _motor_failed;
    const float speed = 0.13333334f;
    if (overheated != 0 && motor_tasks_common_throw_first(unit_index, request->m_task, request->m_action, speed, request->force()) != 0)
        result = _motor_persistent;
    if ((overheated == 0 || result == _motor_failed) &&
        motor_tasks_common_throw_second(unit_index, request->m_task, request->m_action, speed, request->force()) != 0)
        result = _motor_persistent;
    if (result == _motor_failed)
    {
        long motor_program = mover_get_motor_program(unit_index);
        int mode;
        int state;
        if ((motor_program == _motor_program_biped_ground || motor_program == _motor_program_biped_climb)
            && ::motor_animation_get_mode_and_state(unit_index, (long *)(&mode), (long *)(&state)) && mode != _string_id_global__combat
            && motor_tasks_common_throw_third(unit_index, request->m_task, request->m_action, speed, request->force()) != 0)
            result = _motor_persistent;
    }
    if (result != _motor_failed && object->object.parent_object_index == -1)
        unit_align_facing(unit_index, &OBJECT_GET(unit_index, unit_datum, _object_mask_all)->unit.aiming_vector);
    return result;
}


static __forceinline c_motor_task *motor_tasks_common_start_stand(long object_index, e_motor_task type, e_action action, bool force)
{
    return motor_task_start_animation(object_index, type, action, _string_id_global__throw_equipment, _string_id_global__current, k_unit_animation_current_weapon_config, 0, 0.13333334f, force);
}

// @address 0x3ac850 throw_equipment_submit
e_motor_result throw_equipment_submit(long unit_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    object_datum *object = object_get(unit_index);
    const float speed = 0.13333334f;
    long motor_program;
    int mode;
    int state;
    if (motor_tasks_common_start_stand(unit_index, request->m_task, request->m_action, request->force()) != 0
        || (((motor_program = mover_get_motor_program(unit_index)) == _motor_program_biped_ground || motor_program == _motor_program_biped_climb) &&
            ::motor_animation_get_mode_and_state(unit_index, (long *)(&mode), (long *)(&state)) && mode != _string_id_global__combat
            && motor_task_start_animation(unit_index, request->m_task, request->m_action, _string_id_global__throw_equipment, _string_id_global__combat, k_unit_animation_current_weapon_config, 0, speed, request->force()) != 0))
    {
        result = _motor_persistent;
        if (object->parent_object_index == -1)
            unit_align_facing(unit_index, &OBJECT_GET(unit_index, unit_datum, _object_mask_all)->unit.aiming_vector);
    }
    return result;
}

// @address 0x3ad438 ?biped_force_heavy_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result biped_force_heavy_submit(long biped_index, const c_motor_request *request)
{
    unit_datum *unit = OBJECT_GET(biped_index, unit_datum, _object_mask_unit);
    c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(unit, &unit->unit.motor_state);
    if (request->m_heavy.heavy != TEST_BIT(state->generic_flags, _motor_generic_very_heavy_bit))
    {
        if (request->m_heavy.heavy)
            state->generic_flags |= FLAG(_motor_generic_very_heavy_bit);
        else
            state->generic_flags &= ~FLAG(_motor_generic_very_heavy_bit);
        ::havok_object_rebuild(biped_index, 0);
    }
    return _motor_immediate;
}

static __forceinline bool motor_tasks_common_task_conflicts(const c_motor_task *task, short resource_mask)
{
    return (resource_mask & task->m_resource_mask) != 0;
}

static __forceinline void motor_tasks_common_reset_interpolation(long object_index)
{
    object_datum *object = object_get(object_index);
    c_animation_manager *animation_manager = (c_animation_manager *)object_header_block_get(object_get(object_index), &object->animation);
    animation_manager->animation_interpolator()->disable();
    object_wake(object_index);
}

// @address 0x3ab428 ?unit_die_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result unit_die_submit(long unit_index, const c_motor_request *request)
{
    s_object_header *header = object_header_get(unit_index);
    unit_datum *object = (unit_datum *)header->datum;
    long object_type = header->object_type;
    c_motor_program_state *state = (c_motor_program_state *)((char *)object + object->unit.motor_state.offset);
    bool was_seated = false;
    if (object->unit.parent_seat_index != -1)
    {
        motor_animation_exit_seat_immediate(unit_index, 0, 0, false, 0, 0);
        motor_task_interrupt(unit_index, _motor_resource_mask_all, 0);
        was_seated = true;
        if (object_type == _object_type_biped)
        {
            motor_task_set_mode_and_state(unit_index, _motor_task_default, _action_none, _string_id_global__current, _string_id_global__airborne_dead, 0.0f, _motor_resource_mask_state,
                FLAG(_stop_current_animation) | FLAG(_disable_transitions), k_animation_playback_looping_flags, true);
            motor_tasks_common_reset_interpolation(unit_index);
        }
    }
    if ((1L << object_type) & _object_mask_biped)
    {
        biped_datum *biped = OBJECT_GET(unit_index, biped_datum, _object_mask_biped);
        bool airborne = motor_system_in_airborne_state(unit_index);
        bool dead_in_air = state->m_program_type == _motor_program_unit_custom_animation && (bool)((biped->biped.flags >> _biped_request_immediate_ragdoll_bit) & 1)
            && (bool)(((biped->biped.flags >> 12) & 15) & 1);
        state->set_program(unit_index, _motor_program_biped_dead);
        if (request->m_die.immediate)
        {
            c_motor_request death_request;
            death_request.setup_force_relaxation_state(_action_none, c_motor_request::_force_relaxation_type_finish, false);
            motor_system_submit(unit_index, &death_request);
        }
        if (was_seated || airborne || dead_in_air)
        {
            c_motor_request airborne_request;
            airborne_request.setup_force_airborne(_action_none);
            motor_system_submit(unit_index, &airborne_request);
        }
        if (dead_in_air)
            motor_tasks_common_reset_interpolation(unit_index);
    }
    return _motor_immediate;
}

// @address 0x3ac998 ?melee_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result melee_task_submit(long mover_index, const c_motor_request *request)
{
    const long animation = request->m_melee.melee_animation;
    const e_action action = request->m_action;
    e_motor_result result = _motor_failed;
    c_motor_task *task = motor_task_start_animation(mover_index, _motor_task_melee, action, animation, _string_id_global__current, k_unit_animation_current_weapon_config, 0, 0.0f, false);
    if (task)
    {
        result = _motor_persistent;
        if (!request->m_melee.use_interpolation)
            motor_tasks_common_reset_interpolation(mover_index);
        if (motor_tasks_common_task_conflicts(task, _motor_resource_mask_state))
        {
            s_object_header *header = object_header_get(mover_index);
            unit_datum *object = (unit_datum *)header->datum;
            if (object->object.parent_object_index == -1 && ((1L << header->object_type) & _object_mask_unit))
            {
                if (request->m_melee.alignment_valid)
                    unit_align_facing2d(mover_index, &request->m_melee.alignment_vector);
                else
                    unit_align_facing(mover_index, &object->unit.aiming_vector);
            }
        }
    }
    return result;
}


static __forceinline creature_datum *motor_tasks_common_creature_get(long creature_index)
{
    return OBJECT_GET(creature_index, creature_datum, _object_mask_creature);
}

static __forceinline c_motor_task *motor_tasks_common_motor_task_get(long object_index, long resource)
{
    unit_datum *object = OBJECT_GET(object_index, unit_datum, _object_mask_unit);
    c_motor_task *tasks = (c_motor_task *)object_header_block_get(object_get(object_index), &object->unit.motor_tasks);
    return &tasks[resource];
}

static __forceinline void motor_tasks_common_ai_creature_handle_action_finished(long creature_index, long mode_name, long state_name)
{
    creature_datum *creature = motor_tasks_common_creature_get(creature_index);
    switch (creature->creature.ai_state_type)
    {
    case _ai_creature_state_swarm:
        swarm_creature_handle_action_finished(creature_index, mode_name, state_name);
        break;
    }
}

// @address 0x3ad2e8 ?creature_ground_default_finished@@YA_NJPAVc_motor_task@@@Z
bool creature_ground_default_finished(long creature_index, c_motor_task *motor_task)
{
    bool finished = false;
    if (motor_tasks_common_motor_task_get(creature_index, 0) == motor_task)
    {
        creature_datum *creature = motor_tasks_common_creature_get(creature_index);
        c_animation_manager *animation_manager =
            (c_animation_manager *)object_header_block_get(object_get(creature_index), &creature->object.animation);
        const c_channel_base *state_channel = animation_manager->get_state_channel();
        if (state_channel->valid())
        {
            switch (animation_manager->get_state_name())
            {
            case _string_id_global__landing_dead:
                creature->creature.m_flags.set(_creature_ignore_translation_bit, true);
                animation_manager->pause_playback(true);
                break;
            }
            if (creature->creature.m_flags.test(_creature_action_playing_bit))
            {
                finished = true;
                if (!creature->creature.m_flags.test(_creature_action_looping_bit))
                {
                    creature->creature.m_flags.set(_creature_action_playing_bit, false);
                    if (creature->creature.ai_state_type != -1)
                    {
                        motor_tasks_common_ai_creature_handle_action_finished(
                            creature_index,
                            animation_manager->get_mode_name(),
                            animation_manager->get_state_name());
                    }
                }
                else
                {
                    finished = false;
                }
            }
        }
    }
    return finished;
}

// @address 0x3ac638 ?weapon_draw_event@@YA_NJPAVc_motor_task@@W4e_motor_event@@@Z
bool weapon_draw_event(long unit_index, class c_motor_task *motor_task, enum e_motor_event event_type)
{
    unit_datum *unit = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    signed char index = unit->unit.current_weapon_indices[_unit_weapon_set_primary];
    if (index != -1 && unit->unit.weapon_object_indices[index] != -1)
    {
        return true;
    }
    unit_action_weapon_ready(unit_index, _string_id_global__current, true, false, true);
    return true;
}


static __forceinline bool motor_tasks_common_ai_posture_allow_hard_ping(long actor_index)
{
    long posture = actor_get_posture(actor_index);
    bool result = true;
    if (posture > _ai_posture_none)
        result = k_behavior_posture_info[posture].debilitated_value == 0;
    return result;
}

// @address 0x3abb80 ?unit_exit_finished@@YA_NJPAVc_motor_task@@@Z
bool unit_exit_finished(long unit_index, c_motor_task *motor_task)
{
    long result = -1;
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(object_get(unit_index), &object->unit.motor_state);
    long parent_object = object->object.parent_object_index;
    s_action_state *action = (s_action_state *)object_header_block_get(object_get(unit_index), &object->unit.action);
    unsigned long immediate = action->flags & FLAG(_unit_action_vehicle_exit_to_standing_bit);
    unsigned long detach = (action->flags >> _unit_action_vehicle_exit_and_detach_bit) & 1;
    motor_animation_exit_seat_immediate(unit_index, immediate, 0, true, detach, &result);
    if (detach != 0)
        unit_perform_detach_and_damage(unit_index, parent_object);
    if (result != -1)
        state->set_program(unit_index, (e_motor_program)result);
    else if (object_header_get(unit_index)->object_type == _object_type_biped)
    {
        if ((immediate & 0xff) != 0)
            state->set_program(unit_index, _motor_program_biped_ground);
        else
            state->set_program(unit_index, _motor_program_biped_airborne);
    }
    return true;
}

// @address 0x3ace80 ?posture_ping_task_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result posture_ping_task_submit(long biped_index, const c_motor_request *request)
{
    e_motor_result result = _motor_failed;
    if (motor_task_allow(biped_index, request->m_action, _motor_resource_mask_all))
    {
        biped_datum *object = OBJECT_GET(biped_index, biped_datum, _object_mask_biped);
        long actor = object->unit.actor_index;
        bool hard_ping_allowed = actor != -1 && motor_tasks_common_ai_posture_allow_hard_ping(actor);
        short ping_type = request->m_ping.ping_type;
        if (ping_type >= _unit_ping_hard)
        {
            if (ping_type >= _unit_ping_death_soft || actor == -1 || hard_ping_allowed)
            {
                c_motor_program_state *state = (c_motor_program_state *)((char *)object + object->unit.motor_state.offset);
                motor_task_interrupt(biped_index, _motor_resource_mask_all, 0);
                motor_tasks_common_posture_exit_end(biped_index);
                state->set_program(biped_index, _motor_program_biped_ground);
                result = motor_system_submit(biped_index, request);
            }
            else
            {
                ping_type = _unit_ping_soft;
            }
        }
        if (ping_type < 2)
        {
            c_motor_request ping_request;
            memcpy(&ping_request, request, sizeof(ping_request));
            ping_request.m_ping.ping_type = (signed char)ping_type;
            result = g_ping_task.submit(biped_index, &ping_request);
        }
        if (ping_type >= _unit_ping_death_soft)
        {
            if (!hard_ping_allowed)
                object->biped.m_flags.set(_biped_request_immediate_ragdoll_bit, true);
        }
    }
    return result;
}

// tmp/probe (GAME-CHANGES F52): an external name for the retail motor task tables (retail 0x3954f8).
