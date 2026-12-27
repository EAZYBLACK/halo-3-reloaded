// objectslibxbox/biped_vehicle_motor_program.obj: from the records 0xee7e0 0x38a028 0x38a090 0x38a1c8 0x38a1f0 0x38a2c8 0x38a308 0x38a458 0x38a4d0
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "cseries/cseries.h"
#include "game/game_globals_storage.h"
#include "objects/object_datum.h"
#include "units/motor_enums.h"
#include "objects/object_header.h"
#include "memory/datum_index.h"
#include "units/motor_program_state.h"
#include "units/unit_seat.h"
#include "units/unit_seat_flags.h"
#include "units/unit_weapon_config_types.h"
#include "game/game_simulation_predicates.h"
#include "motor/motor_animation.h"
#include "motor/mover_action_state.h"
#include "objects/objects.h"
#include "units/units.h"
#include "motor/motor_system_biped.h"
#include "motor/biped_vehicle_motor_program.h"
#include "animations/animation_manager.h"
#include "units/biped_types.h"
#include "cache/cache_files.h"
#include "units/motor_request.h"
#include "units/unit_definitions.h"
#include "tag_files/tag_groups.h"
#include "animations/animation_control_data.h"
#include "animations/animation_state_change_settings.h"
#include "physics/character_physics_move_output.h"
// @address 0x3a0168 ?biped_vehicle_activate@@YA_NJ@Z
// @address 0x39fec8 ?biped_vehicle_board_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x3a0068 ?biped_vehicle_board_interrupted@@YA_NJPAVc_motor_task@@@Z
// @address 0x3a0090 ?biped_vehicle_ejection_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
// @address 0x36d5f0 ?motor_task_set_mode_and_state@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@JJMFJJ_N@Z
// @address 0x36d6b0 ?motor_task_start_animation@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@JJW4e_unit_weapon_config@@FM_N@Z

// The biped_vehicle program block (unit.motor_state): the common program state, then one word that
// biped_vehicle_activate clears (biped_ground_activate clears its own activation_flags the same way).
struct c_biped_vehicle_state {
    c_motor_program_state program;
    unsigned short flags;
};
#if defined(_M_PPCBE) || defined(_XBOX)
typedef char biped_vehicle_motor_state_flags_offset[(offsetof(c_biped_vehicle_state, flags) == 8) ? 1 : -1];
#endif


// @address 0xfe6a8 biped_vehicle_ejection_finished
bool biped_vehicle_ejection_finished(long unit_index, c_motor_task *task)
{
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    s_action_state *action = (s_action_state *)object_header_block_get(object, &object->unit.action);
    c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(object, &object->unit.motor_state);
    bool ejected = (action->flags >> _unit_action_vehicle_ejection_kill_bit) & 1;
    state->set_program(unit_index, _motor_program_biped_airborne);
    motor_animation_exit_seat_immediate(unit_index, 0, 1, true, 0, 0);
    if (ejected && unit_index != -1) {
        OBJECT_GET(unit_index, unit_datum, _object_mask_unit)->object.damage_flags |= FLAG(_object_die_act_of_god_bit);
        object_wake(unit_index);
    }
    object_header_datum *header = object_header_get(unit_index);
    if ((1 << header->type) & _object_mask_biped)
        ((biped_datum *)header->datum)->biped.flags |= FLAG(_biped_ejected_from_seat_bit);
    return true;
}

// @address 0x3a0370 ?vehicle_throw_grenade_finished@@YA_NJPAVc_motor_task@@@Z
bool vehicle_throw_grenade_finished(long unit_index, c_motor_task *task)
{
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    if (object->object.parent_object_index != -1 && object->unit.parent_seat_index != -1 &&
        unit_seat_test_flag(object->object.parent_object_index, object->unit.parent_seat_index, _unit_seat_boarding_bit)) {
        motor_animation_exit_seat_immediate(unit_index, 1, 0, false, 0, 0);
        c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(object, &object->unit.motor_state);
        state->set_program(unit_index, _motor_program_biped_airborne);
    }
    return true;
}

bool biped_vehicle_activate(long biped_index)
{
    unit_datum *object = OBJECT_GET(biped_index, unit_datum, _object_mask_unit);
    c_biped_vehicle_state *motor = (c_biped_vehicle_state *)object_header_block_get(object, &object->unit.motor_state);
    motor->flags = 0;
    motor->program.generic_flags = 0;
    return true;
}

e_motor_result biped_vehicle_board_submit(long unit_index, const c_motor_request *motor_request)
{
    e_motor_result result = _motor_failed;
    if (motor_task_start_animation(unit_index, _motor_task_board, (e_action)motor_request->m_action, _string_id_global__board, _string_id_global__current, k_unit_animation_current_weapon_config, 0,
            0.0f, motor_request->force()) != 0)
    {
        result = _motor_persistent;
    }
    return result;
}

bool biped_vehicle_board_interrupted(long unit_index, c_motor_task *task)
{
    biped_vehicle_board_end(unit_index);
    return true;
}

e_motor_result biped_vehicle_ejection_submit(long unit_index, const c_motor_request *request)
{
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    s_action_state *action = (s_action_state *)object_header_block_get(object, &object->unit.action);
    e_motor_result result = _motor_failed;
    if (request->m_ejection.immediate) {
        biped_vehicle_ejection_finished(unit_index, 0);
        result = _motor_immediate;
    } else if (motor_task_set_mode_and_state(unit_index, _motor_task_ejection, (e_action)request->m_action, _string_id_global__current, _string_id_global__ejection, 0.0f, _motor_resource_mask_all,
        FLAG(_allow_default_state), k_animation_playback_once_flags, request->force())) {
        if (request->m_ejection.kill) {
            action->flags |= FLAG(_unit_action_vehicle_ejection_kill_bit);
        } else {
            action->flags &= ~FLAG(_unit_action_vehicle_ejection_kill_bit);
        }
        result = _motor_persistent;
    }
    return result;
}

// @address 0x39ff30 ?biped_vehicle_board_end@@YAXJ@Z
void biped_vehicle_board_end(long unit_index)
{
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    long parent_object_index = object->object.parent_object_index;
    if (parent_object_index != -1 && object->unit.parent_seat_index != -1)
    {
        unit_datum *parent = OBJECT_GET(parent_object_index, unit_datum, _object_mask_unit);
        unit_definition *definition = (unit_definition *)tag_get('unit', parent->object.definition_index);
        unit_seat *seat = &definition->seats[object->unit.parent_seat_index];
        if (seat->boarding_seat != NONE)
        {
            bool exit_to_linked_seat = ((seat->flags >> _unit_seat_boarding_enter_seat_bit) & 1) != 0;
            if (exit_to_linked_seat)
            {
                unit_evict_parent_seat_occupant(unit_index, false, true);
                motor_animation_exit_seat_immediate(unit_index, 1, 0, false, 0, 0);
                if (motor_task_enter_seat_internal(unit_index, parent_object_index, seat->boarding_seat, true, _action_vehicle_board, 0, false))
                {
                    motor_animation_unit_entry_finished(unit_index, _action_vehicle_board);
                    return;
                }
            }
            else
            {
                motor_animation_exit_seat_immediate(unit_index, 1, 0, false, 0, 0);
            }
            c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(object, &object->unit.motor_state);
            state->set_program(unit_index, _motor_program_biped_airborne);
        }
    }
}

// @address 0x3a01a8 ?biped_vehicle_update@@YA_NJPAUs_animation_control_data@@@Z
bool biped_vehicle_update(long object_index, s_animation_control_data *animation_control_data)
{
    s_state_changes_requested requested;
    s_animation_control_data control;
    control.set_defaults();
    object_header_datum *headers = (object_header_datum *)tls_object_header_data()->data;
    unit_datum *object = (unit_datum *)headers[datum_index_to_absolute_index(object_index)].datum;
    long parent_object_index = object->object.parent_object_index;
    if (object->object.havok_component_index != -1)
    {
        object_header_datum *parent_header = &headers[datum_index_to_absolute_index(parent_object_index)];
        control.mode_desired = _string_id_global__current;
        control.state_desired = _string_id_global__idle;
        if (((1 << parent_header->type) & _object_mask_unit) != 0)
        {
            unit_datum *parent = (unit_datum *)headers[datum_index_to_absolute_index(parent_object_index)].datum;
            unit_definition *definition = (unit_definition *)tag_get('unit', parent->object.definition_index);
            unit_seat *seat = &definition->seats[object->unit.parent_seat_index];
            bool linked = ((seat->flags >> _unit_seat_boarding_bit) & 1) != 0;
            if (linked && seat->boarding_seat != NONE)
                control.animation_flags |= FLAG(_animation_not_required);
        }
    }
    s_animation_state_change_settings settings;
    settings.flags = 0;
    requested.goal_flags = 0;
    requested.transition_flags = 0;
    requested.state_flags = 0;
    motor_animation_build_state_change_settings_from_control_data(object_index, &control, &requested, &settings);
    return 0 != motor_task_execute_state_change_settings(object_index, _motor_task_default, _action_none, &settings, _motor_resource_mask_state, control.state_is_urgent);
}

// @address 0x3a02f8 ?biped_vehicle_move@@YA?AW4e_motor_program@@JPAVc_motor_request@@@Z
enum e_motor_program biped_vehicle_move(long biped_index, class c_motor_request *new_program_motor_request)
{
    e_motor_program result = _motor_program_none;
    s_character_physics_move_output_datum move_output;
    motor_system_biped_move(biped_index, false, false, false, false, &move_output);
    if (!game_simulation::game_is_predicted())
        biped_falling_damage(biped_index);
    return result;
}
