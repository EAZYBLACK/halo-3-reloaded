// objectslibxbox/biped_flying_motor_program.obj: from the records 0x38a580 0x38a6a0 0x38a708 0x38a788 0x38a860 0x38a968 0x38aa60 0x38ac08
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "physics/character_physics_input.h"
#include "math/real_math.h"
#include "units/motor_enums.h"
#include "objects/object_header.h"
#include "units/motor_program_state.h"
#include "physics/character_physics_output.h"
#include "game/game_time_types.h"
#include "motor/motor_animation.h"
#include "motor/motor_system_biped.h"
#include "physics/character_physics_utilities.h"
#include "physics/character_physics_component.h"
#include "motor/biped_flying_motor_program.h"
#include "motor/biped_ground_motor_program.h"
#include "physics/character_physics_mode_flying.h"
#include "animations/animation_manager.h"
#include "units/biped_types.h"
#include "cache/cache_files.h"
#include "tag_files/tag_groups.h"
#include "animations/animation_control_data.h"
#include "tag_files/tag_types.h"
#include "units/biped_definitions.h"
// @address 0x3a0420 ?biped_flying_land_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3a0700 ?biped_update_choose_seat_and_state_from_physics_animation_state@@YAXJW4e_animation_state@s_character_physics_update_output_datum@@_NPAJ2PA_N@Z
// @address 0x3a0808 ?biped_flying_update_moving@@YAXJPAUs_animation_control_data@@PAUs_character_physics_update_input_datum@@PAUs_character_physics_update_output_datum@@@Z
// @address 0x39a598 ?get_biped_state_index_from_string@@YADPAVc_animation_manager@@J@Z
// @address 0xf8a48 ?motor_animation_test_mode@@YA_NJJ@Z
// @address 0x36bce8 ?motor_animation_set_mode_weapons_and_state@@YA_NJJJJJMJJ_N@Z
// @address 0x36c610 ?motor_task_set_posture@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@JJ_NPBTreal_point3d@@PBTreal_vector3d@@F2PA_N@Z
// @address 0x3833f0 ?set_program@c_motor_program_state@@QAA_NJW4e_motor_program@@@Z


#include "units/motor_request.h"
#include "physics/character_physics_definition_types.h"
#include "units/motor_task.h"
#include "physics/character_physics_move_output.h"
#include "animations/animation_state_change_settings.h"



// The flying program's state in the biped's motor program block (unit.motor_state). biped_flying_activate
// clears activation_flags the way biped_ground_activate and biped_vehicle_activate clear theirs;
// angular_velocity is the turning rate character_physics_flying_update_turning keeps between ticks.
struct c_biped_flying_state : c_motor_program_state
{
    unsigned short flags;
    unsigned char state;
    unsigned char last_desired_biped_state;
    unsigned char idle_enter_ticks;
    float bank;
};
#if defined(_M_PPCBE) || defined(_XBOX)
typedef char biped_flying_motor_state_flying_offset[((unsigned long)&((c_biped_flying_state *)0)->state == 0xa) ? 1 : -1];
typedef char biped_flying_motor_state_angular_velocity_offset[((unsigned long)&((c_biped_flying_state *)0)->bank == 0x10) ? 1 : -1];
#endif






static __forceinline biped_datum *biped_flying_unit_get(long object_index)
{
    return (biped_datum *)object_header_get(object_index)->datum;
}

e_motor_result biped_flying_land_submit(long unit_index, const c_motor_request *motor_request)
{
    e_motor_result result = _motor_failed;
    if (motor_request->m_land.anchor_valid) {
        long mode;
        long state;
        e_motor_result submit = _motor_failed;
        c_motor_task *task = motor_task_set_posture(unit_index, _motor_task_land, (e_action)motor_request->m_action, _string_id_global__land, _string_id_global__flight, true,
            &motor_request->m_land.point, &motor_request->m_land.alignment, 1, motor_request->force(), 0);
        ::motor_animation_get_mode_and_state(unit_index, (long *)(&mode), (long *)(&state));
        if (task != 0 && state == 687) {
            submit = _motor_persistent;
        } else if (motor_animation_set_mode_weapons_and_state(unit_index, _string_id_global__combat, _string_id_global__current, _string_id_global__current, _string_id_global__idle, 8.0f, 0, k_animation_playback_looping_flags, submit != _motor_failed)) {
            submit = _motor_immediate;
        }
        if (submit != _motor_failed) {
            biped_datum *unit = biped_flying_unit_get(unit_index);
            c_motor_program_state *state_block = (c_motor_program_state *)((char *)unit + unit->unit.motor_state_offset);
            state_block->set_program(unit_index, _motor_program_biped_ground);
        }
        result = submit;
    }
    return result;
}

// @address 0x3a05a8 ?biped_flying_activate@@YA_NJ@Z
bool biped_flying_activate(long biped_index)
{
    biped_datum *biped = biped_flying_unit_get(biped_index);
    c_biped_flying_state *motor = (c_biped_flying_state *)((char *)biped + biped->unit.motor_state_offset);
    motor->bank = 0.0f;
    motor->flags = 0;
    motor->generic_flags = 0;
    motor->state = 0;
    biped_flying_unit_get(biped_index)->biped.physics.set_mode(c_character_physics_component::_mode_flying);
    return true;
}


// @rdata 0x82029144
static const float k_biped_flying_turning_velocity_override = 0.99f;


// @address 0x3a0628 ?biped_update_turning@@YA_NJPAUs_animation_control_data@@@Z
bool biped_update_turning(long biped_index, s_animation_control_data *animation_control)
{
    biped_datum *biped = biped_flying_unit_get(biped_index);
    c_biped_flying_state *motor = (c_biped_flying_state *)((char *)biped + biped->unit.motor_state_offset);
    biped_definition *definition = TAG_GET('bipd', biped_definition, biped->object.definition_index);
    if (!biped->biped.physics.get_mode_flying()->is_turning_disabled()) {
        float turning_velocity;
        if (biped->unit.control_flags & FLAG(_unit_control_exact_facing_bit))
            turning_velocity = k_biped_flying_turning_velocity_override;
        else
            turning_velocity = definition->runtime_cosine_stationary_turning_threshold;
        character_physics_flying_update_turning(biped_index, &definition->physics.flying,
            &biped->unit.desired_facing_vector, &biped->unit.throttle, turning_velocity, &motor->bank);
        return false;
    }
    motor->bank = 0.0f;
    return false;
}

static void biped_update_choose_seat_and_state_from_physics_animation_state(long biped_index,
    s_character_physics_update_output_datum::e_animation_state animation_state, bool physics_state_urgent, long *seat_desired, long *state_desired, bool *state_is_urgent)
{
    if (motor_animation_test_mode(biped_index, _string_id_global__flight))
        *seat_desired = _string_id_global__flight;
    if (*state_desired == _string_id_global__idle) {
        switch (animation_state) {
        case s_character_physics_update_output_datum::_state_idle: *state_desired = _string_id_global__idle; break;
        case s_character_physics_update_output_datum::_state_move_right: *state_desired = _string_id_global__move_right; break;
        case s_character_physics_update_output_datum::_state_move_left: *state_desired = _string_id_global__move_left; break;
        case s_character_physics_update_output_datum::_state_move_front: *state_desired = _string_id_global__move_front; break;
        case s_character_physics_update_output_datum::_state_move_back: *state_desired = _string_id_global__move_back; break;
        case s_character_physics_update_output_datum::_state_stunned_move_right: *state_desired = _string_id_global__stunned_right; break;
        case s_character_physics_update_output_datum::_state_stunned_move_left: *state_desired = _string_id_global__stunned_left; break;
        case s_character_physics_update_output_datum::_state_stunned_move_front: *state_desired = _string_id_global__stunned_front; break;
        case s_character_physics_update_output_datum::_state_stunned_move_back: *state_desired = _string_id_global__stunned_back; break;
        case s_character_physics_update_output_datum::_state_climb_up: *state_desired = _string_id_global__climb_up; break;
        case s_character_physics_update_output_datum::_state_climb_down: *state_desired = _string_id_global__climb_down; break;
        }
        if (animation_state != s_character_physics_update_output_datum::_state_none)
            *state_is_urgent = physics_state_urgent;
    }
}

static __forceinline void *biped_flying_block_get(long object_index, const short *offset)
{
    return (char *)biped_flying_unit_get(object_index) + *offset;
}

static __forceinline float biped_flying_ticks_to_seconds(long ticks)
{
    return tls_game_time_globals()->tick_length * ticks;
}

void biped_flying_update_moving(long biped_index, s_animation_control_data *animation_control,
    s_character_physics_update_input_datum *physics_input, s_character_physics_update_output_datum *physics_output)
{
    biped_datum *biped = biped_flying_unit_get(biped_index);
    c_biped_flying_state *motor = (c_biped_flying_state *)biped_flying_block_get(biped_index, &biped->unit.motor_state_offset);
    c_animation_manager *animation = (c_animation_manager *)biped_flying_block_get(biped_index, &biped->object.animation.offset);
    biped_update_choose_seat_and_state_from_physics_animation_state(biped_index, physics_output->animation_state, physics_output->animation_state_urgent,
        &animation_control->mode_desired, &animation_control->state_desired, &animation_control->state_is_urgent);
    if (biped->unit.player_index != -1) {
        long state = animation_control->state_desired;
        if (state == _string_id_global__idle && motor->state == 1) {
            if (motor->last_desired_biped_state) motor->idle_enter_ticks = 0;
            else ++motor->idle_enter_ticks;
            if (biped_flying_ticks_to_seconds(motor->idle_enter_ticks) < 0.1f) animation_control->state_desired = animation->m_goal_settings.state;
        }
        motor->last_desired_biped_state = get_biped_state_index_from_string(animation, state);
    }
}


// @address 0x3a0aa8 ?biped_flying_move@@YA?AW4e_motor_program@@JPAVc_motor_request@@@Z
e_motor_program biped_flying_move(long biped_index, c_motor_request *new_program_motor_request)
{
    s_character_physics_move_output_datum output;
    motor_system_biped_move(biped_index, true, false, false, false, &output);
    return _motor_program_none;
}

// @address 0x3a0540 ?biped_flying_land_finished@@YA_NJPAVc_motor_task@@@Z
bool biped_flying_land_finished(long unit_index, c_motor_task *motor_task)
{
    ::motor_animation_posture_exit_end(unit_index, _string_id_global__combat, _string_id_global__current, _string_id_global__current, _string_id_global__idle);
    biped_datum *unit = (biped_datum *)object_header_get(unit_index)->datum;
    unit->biped.physics.set_mode(c_character_physics_component::_mode_ground);
    return true;
}

static __forceinline long biped_flying_object_get_root_object(long object_index)
{
    while (object_index != -1)
    {
        biped_datum *object = (biped_datum *)biped_flying_unit_get(object_index);
        if (!(bool)((object->object.flags >> _object_created_with_parent_bit) & 1))
            break;
        object_index = object->object.parent_object_index;
    }
    return object_index;
}
// @address 0x3a0900 ?biped_flying_update@@YA_NJPAUs_animation_control_data@@@Z
bool biped_flying_update(long object_index, s_animation_control_data *animation_control_data)
{
    s_animation_control_data control;
    control.set_defaults();
    biped_datum *datum = (biped_datum *)biped_flying_unit_get(object_index);
    c_animation_manager *animation = (c_animation_manager *)((char *)datum + datum->object.animation.offset);
    c_biped_flying_state *motor = (c_biped_flying_state *)((char *)datum + datum->unit.motor_state_offset);
    bool result = false;
    if (datum->object.havok_component_index != -1 && biped_flying_object_get_root_object(datum->object.parent_object_index) == -1)
    {
        long state = animation->m_goal_settings.state;
        s_character_physics_update_input_datum input;
        s_character_physics_update_output_datum output;
        motor->state = get_biped_state_index_from_string(animation, state);
        result = biped_update_turning(object_index, &control) | true;
        if (motor_system_biped_physics_preupdate_moving(object_index, &input, &output, false, true, motor->bank, false, false))
        {
            biped_flying_update_moving(object_index, &control, &input, &output);
            motor_system_biped_physics_postupdate_moving(object_index, &input, &output, &control.crouching);
        }
    }
    {
        s_animation_state_change_settings settings;
        s_state_changes_requested requested;
        settings.flags = 0;
        requested.goal_flags = 0;
        requested.transition_flags = 0;
        requested.state_flags = 0;
        motor_animation_build_state_change_settings_from_control_data(object_index, &control, &requested, &settings);
        result = (0 != motor_task_execute_state_change_settings(object_index, _motor_task_default, _action_none, &settings, _motor_resource_mask_state, control.state_is_urgent)) | result;
    }
    motor_animation_update_analog_blending(object_index);
    return result;
}
