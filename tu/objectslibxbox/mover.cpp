// objectslibxbox/mover.obj: from the records 0xdc030 0xed230 0x107fd0 0x3532c0 0x353488 0x3534f8 0x353558 0xd65f0
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "math/real_math_types.h"
#include "animations/animation_id.h"
#include "units/motor_enums.h"
#include "units/motor_program_state.h"
#include "units/motor_task.h"
#include "objects/object_datum.h"
#include "objects/objects.h"
#include "objects/object_header.h"
#include "objects/object_type_definition.h"
#include "motor/motor_system.h"
#include "motor/mover.h"
#include "objects/mover_datum.h"
#include "units/unit_animation.h"
#include "units/unit_types.h"
#include "units/units.h"
#include "motor/motor_programs.h"
#include "motor/motor_program_definition.h"
#include "motor/motor_animation.h"
#include "units/motor_request.h"
#include "animations/animation_manager.h"
#include "animations/mixing_board/mixing_board_definition.h"
#include "animations/animation_manager_mixing_board_inline.h"
#include "ai/interaction_target.h"
#include "motor/mover_action_state.h"
#include <stddef.h>
#include <string.h>

// @address 0x7bdc14 ?biped_mover_definition_data@@3Vc_mover_definition_data@@A
c_mover_definition_data biped_mover_definition_data = { 4, 0xf0, 2 };
// @address 0x7bdc1c ?vehicle_mover_definition_data@@3Vc_mover_definition_data@@A
c_mover_definition_data vehicle_mover_definition_data = { 4, 0x18, 2 };
// @address 0x7bdc24 ?creature_mover_definition_data@@3Vc_mover_definition_data@@A
c_mover_definition_data creature_mover_definition_data = { 4, 0x0c, 2 };
// @address 0x7bdc2c ?giant_mover_definition_data@@3Vc_mover_definition_data@@A
c_mover_definition_data giant_mover_definition_data = { 4, 0x18, 2 };

// @address 0xebe80 ?mover_post_update@@YA_NJ@Z
bool mover_post_update(long mover_index)
{
    return motor_system_update(mover_index);
}

bool mover_is_in_entering_state(long mover_index)
{
    s_object_header *header = object_header_get(mover_index);
    mover_datum *object = (mover_datum *)header->datum;
    bool found;
    if ((1 << header->object_type) & _object_mask_unit) {
        long state = ((c_animation_manager *)object_header_block_get(object, &object->object.animation))->get_state_name();
        long *entering_state = unit_vehicle_enter_animation_names;
        found = false;
        for (; !found && (ptrdiff_t)entering_state < (ptrdiff_t)(unit_vehicle_enter_animation_names + 5); entering_state++) {
            if (*entering_state == state)
                found = true;
        }
    } else {
        found = ((c_animation_manager *)object_header_block_get(object, &object->object.animation))->get_state_name() == _string_id_global__enter;
    }
    return found;
}

// @address 0x117e98 ?mover_move@@YAXJ@Z
void mover_move(long mover_index)
{
    mover_datum *object = (mover_datum *)object_get_and_verify_type(mover_index, NONE);
    c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(object, &object->motor_state);
    if (state->m_program_type != _motor_program_none) {
#ifdef HALO3_64BIT
        if ((unsigned long)state->m_program_type >= k_motor_program_type_count)
            return;
#endif
        c_motor_program_definition *program = g_program_definition[state->m_program_type];
        if (program != 0) {
            c_motor_request request;
            e_motor_program next_program = program->move(mover_index, &request);
            if (next_program != _motor_program_none) {
#ifdef HALO3_64BIT
                // program->move() can trigger object deletion or g_object_memory_pool compaction,
                // invalidating the pre-call object and state pointers.
                object = (mover_datum *)object_try_and_get_and_verify_type(mover_index, NONE);
                if (object == 0 || object->motor_state.size <= 0)
                    return;
                state = (c_motor_program_state *)object_header_block_get(object, &object->motor_state);
#endif
                state->set_program(mover_index, next_program);
                if (request.valid())
                    motor_system_submit(mover_index, &request);
            }
        }
    }
}

// @address 0x369360 ?mover_delete@@YAXJ@Z
void mover_delete(long mover_index)
{
    mover_datum *object = (mover_datum *)object_get_and_verify_type(mover_index, NONE);
    if (object->motor_state.size > 0) {
        c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(object, &object->motor_state);
        if (state->m_program_type != _motor_program_none) {
            c_motor_program_definition *definition = g_program_definition[state->m_program_type];
            if (definition != 0) {
                void (*dispose)(long) = definition->program_delete;
                if (dispose != 0)
                    dispose(mover_index);
            }
        }
    }
}


// @address 0x369198 ?mover_new@@YA_NJPAUobject_placement_data@@PA_N@Z
bool mover_new(long mover_index, object_placement_data *placement, bool *out_of_memory)
{
    mover_datum *mover = (mover_datum *)object_get_and_verify_type(mover_index, NONE);
    object_type_definition *definition = object_type_definitions[mover->object.identifier_type];
    c_mover_definition_data *data = definition->mover_definition;
    bool success = true;
    success = success && ::object_header_block_allocate(mover_index, offsetof(mover_datum, motor_tasks), (short)(data->m_num_tasks * sizeof(c_motor_task)), 2);
    success = success && ::object_header_block_allocate(mover_index, offsetof(mover_datum, motor_state), data->allocation_size, data->alignment_bits);
    success = success && ::object_header_block_allocate(mover_index, offsetof(mover_datum, action_state_storage), sizeof(s_action_state), 2);
    if (success) {
        c_motor_program_state *program = (c_motor_program_state *)object_header_block_get(mover, &mover->motor_state);
        c_motor_task *tasks = (c_motor_task *)object_header_block_get(mover, &mover->motor_tasks);
        program->initialize();
        for (short i = 0; i < definition->mover_definition->m_num_tasks; ++i)
            tasks[i].clear();
        s_action_state *state = (s_action_state *)object_header_block_get(mover, &mover->action_state_storage);
        memset(state, 0, sizeof(*state));
        state->throw_object_index = -1;
        state->throw_type_index = -1;
        state->smash_object_index = -1;
        state->player_melee_state = -1;
        state->interaction_target.clear();
    } else {
        *out_of_memory = true;
    }
    return success;
}

namespace {
static __forceinline mover_datum *mover_get_object(long object_index)
{
    return (mover_datum *)object_get_and_verify_type(object_index, NONE);
}
static __forceinline c_motor_program_state *mover_get_program_state(mover_datum *object)
{
    return (c_motor_program_state *)object_header_block_get(object, &object->motor_state);
}
}

// @address 0x120b68 ?mover_handle_deleted_object@@YAXJJ@Z
void mover_handle_deleted_object(long mover_index, long deleted_object_index)
{
    mover_datum *object = mover_get_object(mover_index);
    c_motor_program_state *state = mover_get_program_state(object);
    c_motor_program_definition *definition = state->definition_get();
    if (definition != 0 && definition->handle_deleted_object != 0)
        definition->handle_deleted_object(mover_index, deleted_object_index);
}

// @address 0x3693d0 ?mover_fix_transform_to_physics@@YAXJPAUreal_matrix4x3@@@Z
void mover_fix_transform_to_physics(long mover_index, real_matrix4x3 *world_matrix)
{
    mover_datum *object = mover_get_object(mover_index);
    c_motor_program_state *state = mover_get_program_state(object);
    c_motor_program_definition *definition = state->definition_get();
    if (definition != 0 && definition->fix_transform_to_physics != 0)
        definition->fix_transform_to_physics(mover_index, world_matrix);
}

// @address 0x118490 ?mover_fix_transform_from_physics@@YAXJPAUreal_matrix4x3@@@Z
void mover_fix_transform_from_physics(long mover_index, real_matrix4x3 *world_matrix)
{
    mover_datum *object = mover_get_object(mover_index);
    c_motor_program_state *state = mover_get_program_state(object);
    c_motor_program_definition *definition = state->definition_get();
    if (definition != 0 && definition->fix_transform_from_physics != 0)
        definition->fix_transform_from_physics(mover_index, world_matrix);
}

// @address 0x369430 ?mover_preprocess_node_orientations@@YAXJPBV?$c_static_flags@$0PP@@@JPAUreal_orientation@@@Z
void mover_preprocess_node_orientations(long mover_index, const c_static_flags<255> *node_mask, long node_orientation_count,
    real_orientation *node_orientations)
{
    mover_datum *object = mover_get_object(mover_index);
    c_motor_program_state *state = mover_get_program_state(object);
    c_motor_program_definition *definition = state->definition_get();
    if (definition != 0 && definition->preprocess_node_orientations != 0)
        definition->preprocess_node_orientations(mover_index, node_mask, node_orientation_count, node_orientations);
}

// @address 0x117e38 ?mover_preprocess_root_node_matrix@@YAXJPAUreal_matrix4x3@@@Z
void mover_preprocess_root_node_matrix(long mover_index, real_matrix4x3 *world_matrix)
{
    mover_datum *object = mover_get_object(mover_index);
    c_motor_program_state *state = mover_get_program_state(object);
    c_motor_program_definition *definition = state->definition_get();
    if (definition != 0 && definition->preprocess_root_node_matrix != 0)
        definition->preprocess_root_node_matrix(mover_index, world_matrix);
}

// ---- 0xd65f0 mover_update ----
static __forceinline c_animation_manager *mover_update_manager_get(mover_datum *mover)
{
    return (c_animation_manager *)object_header_block_get(mover, &mover->object.animation);
}
static __forceinline c_motor_task *mover_update_task_get(long object_index, long resource)
{
    mover_datum *mover = (mover_datum *)object_get_and_verify_type(object_index, NONE);
    return (c_motor_task *)object_header_block_get(mover, &mover->motor_tasks) + resource;
}
static __forceinline bool mover_channel_valid(const c_animation_channel *channel)
{
    return channel->m_initialized != 0 && channel->m_graph_index != -1 && (unsigned short)channel->m_animation_id.m_index < 0x8000;
}
static __forceinline mover_datum *mover_update_object_get(long object_index)
{
    return (mover_datum *)object_get_and_verify_type(object_index, NONE);
}
static __forceinline unsigned char mover_update_object_type_get(long object_index)
{
    return object_header_get(object_index)->object_type;
}
static __forceinline void *mover_update_block_get(long object_index, const object_header_block_reference *reference)
{
    mover_datum *object = mover_update_object_get(object_index);
    return object_header_block_get(object, reference);
}
static __forceinline c_animation_channel *mover_update_channel3_get(long object_index)
{
    mover_datum *object = mover_update_object_get(object_index);
    object_type_definition *type_definition = object_type_definitions[mover_update_object_type_get(object_index)];
    c_animation_channel *channel = 0;
    short count = 0;
    if (type_definition->animation_mixing_board_definition_index != -1)
        count = (short)g_mixing_board_definition_list[type_definition->animation_mixing_board_definition_index].get_component_type_count(_mixing_board_animation_channel);
    if (count > 1)
        channel = ((c_animation_manager *)mover_update_block_get(object_index, &object->object.animation))->get_mixing_board_animation_channel(1);
    return channel;
}

// @address 0xe6440 ?mover_update@@YA_NJ@Z
bool mover_update(long mover_index)
{
    bool result = false;
    mover_datum *mover = (mover_datum *)object_get_and_verify_type(mover_index, NONE);
    c_animation_manager *manager = mover_update_manager_get(mover);
    long node_count = (long)((unsigned long)mover->object.node_orientations.size >> 5);
    real_orientation *source = (real_orientation *)object_header_block_get(mover, &mover->object.node_orientations);
    real_orientation *orientations = (real_orientation *)object_header_block_get(mover, &mover->object.original_node_orientations);
    if (manager->m_graph_tag_index != -1 && !manager->paused()) {
        bool state_changed = manager->update_state_animation(object_animation_callback, mover_index, node_count, orientations, source);
        result = manager->update_mixing_board_components(object_animation_callback, mover_index) | state_changed;
    }
    bool changed = result;
    {
        c_motor_task *task0 = mover_update_task_get(mover_index, _motor_resource_state);
        c_animation_channel *channel0 = motor_animation_resource_get_channel(mover_index, _motor_resource_state);
        if (mover_channel_valid(channel0)) {
            if (task0 != 0 && task0->valid()) {
                unsigned short event_flags = channel0->m_event_flags;
                if (event_flags != 0)
                    motor_system_animation_event(mover_index, task0, event_flags);
            }
            if ((channel0->m_state_flags & 2) != 0) {
                if (task0 != 0 && task0->valid())
                    motor_system_finished(mover_index, task0, channel0);
            }
            if (channel0->playing())
                changed = true;
        }
    }
    if (!manager->paused()) {
        c_motor_task *task1 = mover_update_task_get(mover_index, _motor_resource_overlay);
        c_animation_channel *channel1 = motor_animation_resource_get_channel(mover_index, _motor_resource_overlay);
        if (channel1 != 0) {
            if (mover_channel_valid(channel1)) {
                if ((channel1->m_state_flags & 2) != 0) {
                    if (task1 != 0 && task1->valid())
                        motor_system_finished(mover_index, task1, channel1);
                    channel1->reset();
                    if (((1 << object_header_get(mover_index)->object_type) & _object_mask_unit) != 0) {
                        unit_datum *unit = (unit_datum *)mover;
                        unsigned short *animation_flags = (unsigned short *)object_header_block_get(unit, &unit->unit.animation_storage);
                        *animation_flags = (unsigned short)(*animation_flags & 0xfdff);
                        unit_animation_locate_constant_overlay(mover_index);
                    }
                }
                if (mover_channel_valid(channel1) && channel1->playing())
                    changed = true;
            }
        }
    }
    if (!manager->paused()) {
        c_motor_task *task2 = mover_update_task_get(mover_index, _motor_resource_primary_impulse);
        c_animation_channel *channel2 = motor_animation_resource_get_channel(mover_index, _motor_resource_primary_impulse);
        if (channel2 != 0) {
            if (mover_channel_valid(channel2)) {
                long saved_definition = channel2->m_impulse_name;
                if (task2 != 0 && task2->valid()) {
                    unsigned short event_flags = channel2->m_event_flags;
                    if (event_flags != 0)
                        motor_system_animation_event(mover_index, task2, event_flags);
                }
                if ((channel2->m_state_flags & 2) != 0) {
                    if (task2 != 0 && task2->valid())
                        motor_system_finished(mover_index, task2, channel2);
                    if (channel2->m_impulse_name == saved_definition && !motor_animation_action_loops(mover_index, _motor_resource_primary_impulse)) {
                        channel2->reset();
                        if (mover->object.object_type != _object_type_vehicle)
                            object_start_interpolation(mover_index, 0.26666668f);
                    }
                }
                if (mover_channel_valid(channel2) && channel2->playing())
                    changed = true;
            }
        }
    }
    if (!manager->paused()) {
        c_motor_task *task3 = mover_update_task_get(mover_index, _motor_resource_secondary_impulse);
        c_animation_channel *channel3 = mover_update_channel3_get(mover_index);
        if (channel3 != 0 && mover_channel_valid(channel3)) {
            long saved_definition = channel3->m_impulse_name;
            if (task3 != 0 && task3->valid()) {
                unsigned short event_flags = channel3->m_event_flags;
                if (event_flags != 0)
                    motor_system_animation_event(mover_index, task3, event_flags);
            }
            if ((channel3->m_state_flags & 2) != 0) {
                if (task3 != 0 && task3->valid())
                    motor_system_finished(mover_index, task3, channel3);
                if (channel3->m_impulse_name == saved_definition && !motor_animation_action_loops(mover_index, _motor_resource_secondary_impulse)) {
                    channel3->reset();
                    if (mover->object.object_type != _object_type_vehicle)
                        object_start_interpolation(mover_index, 0.13333334f);
                }
            }
            if (mover_channel_valid(channel3) && channel3->playing())
                return true;
        }
    }
    return changed;
}
