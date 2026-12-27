// objectslibxbox/biped_posture_motor_program.obj: from the records 0xe0e80 0x38e8e0 0x38ea98 0x38eb08 0x38eca8
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "math/real_math.h"
#include "units/motor_enums.h"
#include "units/motor_program_state.h"
#include "physics/character_physics_input.h"
#include "physics/character_physics_output.h"
#include <new>
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "objects/object_header.h"
#include "motor/motor_system_biped.h"
#include "objects/mover_datum.h"
#include "physics/havok.h"
#include "units/biped_types.h"
#include "animations/animation_control_data.h"
#include "animations/animation_state_change_settings.h"
#include "physics/character_physics_move_output.h"
#include "ai/ai_postures.h"
#include "units/motor_request.h"
// @address 0xf0cd8 ?biped_posture_deactivate@@YAXJ@Z



struct posture_motor_state : c_motor_program_state { bool active; };
#if defined(_M_PPCBE) || defined(_XBOX)
typedef char posture_motor_state_active_offset[((unsigned long)&((posture_motor_state *)0)->active == 8) ? 1 : -1];
#endif

#include "animations/mixing_board/channels/animation_channel.h"
#include "animations/animation_manager.h"
#include "units/motor_task.h"

void biped_posture_deactivate(long biped_index)
{
    biped_datum *datum = (biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped);
    posture_motor_state *block = (posture_motor_state *)((char *)datum + datum->unit.motor_state_offset);
    short flags = block->generic_flags;
    if ((flags & 4) == 0)
        return;
    block->generic_flags = flags & -5;
    ::havok_object_rebuild(biped_index, 0);
}

// @address 0x3a49b8 ?biped_posture_activate@@YA_NJ@Z
bool biped_posture_activate(long biped_index)
{
    biped_datum *datum = (biped_datum *)object_get_and_verify_type(biped_index, _object_mask_biped);
    posture_motor_state *block = (posture_motor_state *)((char *)datum + datum->unit.motor_state_offset);
    block->active = false;
    if (datum->biped.physics.m_mode != c_character_physics_component::_mode_posture) {
        block->generic_flags |= FLAG(_motor_generic_very_heavy_bit);
        ::havok_object_rebuild(biped_index, 0);
    }
    return true;
}

// @address 0xed400 ?motor_task_allow@@YA_NJW4e_action@@F@Z
// @address 0xf2a78 ?object_wake@@YAXJ@Z
// @address 0x36c610 ?motor_task_set_posture@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@JJ_NPBTreal_point3d@@PBTreal_vector3d@@F2PA_N@Z
// @address 0x3833f0 ?set_program@c_motor_program_state@@QAA_NJW4e_motor_program@@@Z






// @rdata 0x82022578
static const float biped_posture_disabled_interpolation_time = 0.0f;

static __forceinline mover_datum *posture_object_datum_get(long index) {
    return (mover_datum *)object_get_and_verify_type(index, _object_mask_biped);
}

// @address 0x3a4800 external_biped_posture_submit
e_motor_result external_biped_posture_submit(long unit_index,const c_motor_request *request)
{
    real_point3d position=request->m_posture.m_point;
    real_vector3d forward=request->m_posture.m_alignment;
    long posture=request->m_posture.m_mode_name;
    bool instant=request->m_posture.m_immediate;
    bool exit=request->m_posture.m_use_posture_physics;
    mover_datum *biped=posture_object_datum_get(unit_index);
    long mode=instant?_string_id_global__idle:_string_id_global__enter;
    e_motor_result result=_motor_failed;
    if(posture!=-1) {
        if(instant) {
            if(request->force()||motor_task_allow(unit_index,(e_action)request->m_action,_motor_resource_mask_all)) {
                if(motor_animation_set_posture(unit_index,mode,posture,exit,&position,&forward,0)) {
                    result=_motor_immediate;
                    mover_datum *object=posture_object_datum_get(unit_index);
                    c_animation_manager *animation=(c_animation_manager*)((char*)object+object->object.animation.offset);
                    animation->m_animation_node_interpolator.m_seconds_elapsed=biped_posture_disabled_interpolation_time;
                    animation->m_animation_node_interpolator.m_flags=0;
                    animation->m_animation_node_interpolator.m_seconds_total=biped_posture_disabled_interpolation_time;
                    object_wake(unit_index);
                }
            }
        } else {
            bool finished;
            if (motor_task_set_posture(unit_index, _motor_task_posture, (e_action)request->m_action, mode, posture, exit, &position, &forward,
                    _motor_resource_mask_all, request->force(), &finished))
                result = _motor_persistent;
            else if(finished) result=_motor_immediate;
        }
        if(result!=_motor_failed) {
            void *state=(char*)biped+biped->motor_state.offset;
            if(!((c_motor_program_state*)state)->set_program(unit_index,_motor_program_biped_posture)) result=_motor_failed;
        }
    }
    return result;
}



// @address 0x3a4bc8 ?biped_posture_move@@YA?AW4e_motor_program@@JPAVc_motor_request@@@Z
e_motor_program biped_posture_move(long biped_index, c_motor_request *new_program_motor_request)
{
    e_motor_program result = _motor_program_none;
    mover_datum *biped = posture_object_datum_get(biped_index);
    posture_motor_state *state = (posture_motor_state *)((char *)biped + biped->motor_state.offset);
    s_character_physics_move_output_datum output;
    motor_system_biped_move(biped_index, false, false, false, false, &output);
    if (state->active) {
        motor_animation_posture_exit_end(biped_index, _string_id_global__combat, _string_id_global__current, _string_id_global__current, _string_id_global__airborne);
        result = _motor_program_biped_airborne;
    }
    return result;
}


static __forceinline bool biped_posture_test_bit(unsigned long flags, long bit) { return (flags & (1UL << bit)) != 0; }
// @address 0x3a4a28 ?biped_posture_update@@YA_NJPAUs_animation_control_data@@@Z
bool biped_posture_update(long object_index, struct s_animation_control_data *animation_control_data)
{
    s_animation_control_data control;
    control.set_defaults();
    bool updated = false;
    biped_datum *datum = (biped_datum *)object_get_and_verify_type(object_index, _object_mask_biped);
    if (datum->object.havok_component_index != -1)
    {
        long next = datum->object.parent_object_index;
        while (next != -1)
        {
            if (!biped_posture_test_bit(((object_datum *)object_get_and_verify_type(next, NONE))->flags, _object_created_with_parent_bit))
                break;
            next = ((object_datum *)object_get_and_verify_type(next, NONE))->parent_object_index;
        }
        if (next == -1)
        {
            s_character_physics_update_input_datum input;
            s_character_physics_update_output_datum output;
            if (motor_system_biped_physics_preupdate_moving(object_index, &input, &output, false, false, 0.0f, false, false))
            {
                control.state_desired = _string_id_global__idle;
                control.mode_desired = _string_id_global__current;
                short motor_offset = datum->unit.motor_state_offset;
                control.state_is_urgent = false;
                posture_motor_state *state = (posture_motor_state *)((char *)datum + motor_offset);
                if ((output.flags & FLAG(s_character_physics_update_output_datum::_mode_failed_bit)) != 0)
                {
                    if (datum->unit.actor_index == -1 || ai_posture_allow_automatic_exit(datum->unit.actor_index))
                    {
                        state->active = true;
                    }
                }
                motor_system_biped_physics_postupdate_moving(object_index, &input, &output, &control.crouching);
                updated = true;
            }
        }
    }

    {
        s_animation_state_change_settings settings;
        s_state_changes_requested requested;
        settings.flags.clear();
        requested.goal_flags.clear();
        requested.transition_flags.clear();
        requested.state_flags.clear();
        motor_animation_build_state_change_settings_from_control_data(object_index, &control, &requested, &settings);
        updated = (0 != motor_task_execute_state_change_settings(object_index, _motor_task_default, _action_none, &settings, _motor_resource_mask_state, control.state_is_urgent)) | updated;
    }
    return updated;
}
