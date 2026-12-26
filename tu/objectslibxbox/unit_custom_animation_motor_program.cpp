// objectslibxbox/unit_custom_animation_motor_program.obj: from the records 0x390f60 0x3911f8 0x391248 0x391410 0x391488 0x391540 0x391e00 0x391ee0 0x3915b0
// @flags /TP /O2 /Oc
// @address 0x3a7330 ?unit_custom_animation_stop_animation_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
#include "game/weapon_set_types.h"
#include "tag_files/string_ids.h"
#include "physics/character_physics_input.h"
#include "animations/animation_control_data.h"
#include "math/matrix_math_types.h"
#include "math/real_math.h"
#include "tag_files/tag_types.h"
#include "animations/animation_id.h"
#include "objects/object_header.h"
#include "units/motor_enums.h"
#include "units/motor_request.h"
#include "units/motor_program_state.h"
#include "physics/character_physics_output.h"
#include "physics/character_physics_move_output.h"
#include <math.h>
#include <string.h>
#include "motor/motor_animation.h"
#include "objects/objects.h"
#include "motor/motor_system_biped.h"
#include "physics/havok.h"
#include "units/bipeds.h"
#include "units/giants.h"
#include "units/unit_animation.h"
#include "motor/motor_programs.h"
#include "motor/motor_system.h"
#include "cache/cache_files.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "objects/object_reference_types.h"
#include "units/motor_task.h"
#include "memory/datum_index.h"
#include "units/unit_types.h"
#include "units/biped_types.h"
#include "animations/animation_manager.h"
#include "items/weapon_definitions.h"
#include "ai/weapon_datum_types.h"
#include "objects/object_definitions.h"
#include "models/render_model_definitions.h"
#include "objects/object_runtime_tls.h"
#include "objects/object_runtime_globals_types.h"
#include "models/model_types.h"
#include "motor/mover_inline.h"
#include "units/unit_animation_storage_types.h"
#include "physics/collision_types.h"
#include "animations/animation_definition_types.h"
#include "animations/animation_graph_node_types.h"
#include "animations/animation_search_path_iterator.h"
#include "physics/collision_vector_query.h"
#include "motor/state_change_flag_bits_types.h"

struct c_unit_custom_animation_state
{
    c_motor_program_state motor;
    unsigned char finished;
    unsigned char animate_to_death;
    short finished_ticks;
    real_vector3d exit_translation_velocity;
};
typedef char custom_animation_layout_1[(sizeof(c_unit_custom_animation_state) == 0x18) ? 1 : -1];
typedef char custom_animation_layout_2[(offsetof(c_unit_custom_animation_state, finished) == 8) ? 1 : -1];
typedef char custom_animation_layout_3[(offsetof(c_unit_custom_animation_state, exit_translation_velocity) == 0x0c) ? 1 : -1];

typedef c_channel_base unit_custom_animation_channel;
typedef s_unit_animation_storage unit_custom_animation_flags_block;

static __forceinline bool unit_custom_animation_motor_program_mover_set_motor_program(long index,e_motor_program program) {
 unit_datum *datum = OBJECT_GET(index, unit_datum, _object_mask_unit | _object_mask_creature);
 c_motor_program_state *state=(c_motor_program_state *)object_header_block_get(object_get(index),&datum->unit.motor_state);
 bool result=false;
 if(state->m_program_type!=program)
  result=state->set_program(index,program);
 return result;
}

static __forceinline unsigned char unit_custom_animation_object_type_get(long index) {return object_header_get(index)->object_type;}

// @address 0x3a6e80 ?unit_custom_animation_play_animation_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result unit_custom_animation_play_animation_submit(long unit_index, const c_motor_request *request)
{
 long animation_index = request->m_custom_animation.animation_graph_index;
 long animation_name = request->m_custom_animation.animation_name_id;
 bool goal_flag = request->m_custom_animation.enable_looping;
 bool interpolate = request->m_custom_animation.interpolate;
 long land_index = request->m_custom_animation.relative_object_index;
 e_motor_result result = _motor_failed;
 if (unit_index != -1 && animation_index != -1)
 {
  unit_datum *datum = OBJECT_GET(unit_index, unit_datum, _object_mask_all);
  if (land_index != -1 && datum->unit.parent_seat_index != -1)
   motor_animation_exit_seat_immediate(unit_index, 0, 0, false, 0, 0);
  bool clear_custom;
  if (request->m_custom_animation.hold_last_frame || tls_object_runtime_globals()->custom_animations_hold_on_last_frame)
   clear_custom = true;
  else
   clear_custom = false;
  if (motor_task_start_custom_animation(unit_index, _motor_task_play_animation, request->m_action, animation_index,
      animation_name, goal_flag, clear_custom) != 0)
  {
   c_unit_custom_animation_state *motor_state = (c_unit_custom_animation_state *)((char *)datum + datum->unit.motor_state.offset);
   unit_custom_animation_flags_block *anim_task = (unit_custom_animation_flags_block *)((char *)datum + datum->unit.animation_storage.offset);
   motor_state->animate_to_death = request->m_custom_animation.animate_to_death;
   motor_state->exit_translation_velocity = *global_zero_vector3d;
   object_set_always_active(unit_index, true);
   if (interpolate != 0)
   {
    object_start_interpolation(unit_index, 0.26666668f);
   }
   else
   {
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_all);
    c_animation_manager *manager = (c_animation_manager *)((char *)object + object->object.animation.offset);
    manager->m_animation_node_interpolator.m_seconds_elapsed = 0.0f;
    manager->m_animation_node_interpolator.m_flags = 0;
    manager->m_animation_node_interpolator.m_seconds_total = 0.0f;
    object_wake(unit_index);
   }
   unsigned short flags = anim_task->flags;
   anim_task->custom_animation_object_index = land_index;
   anim_task->flags = (unsigned short)(flags | (FLAG(_unit_animation_postpone_weapon_ik_until_interpolation_ends_bit) | FLAG(_unit_animation_custom_bit)));
   motor_state->finished = 0;
   if (land_index != -1)
   {
    if (datum->object.parent_object_index != -1)
     object_detach(unit_index);
    if (((1 << unit_custom_animation_object_type_get(unit_index)) & _object_mask_biped) != 0)
     biped_enter_default_physics(unit_index);
    bool disconnect = ((datum->object.physics_flags >> _object_connected_to_physics_bit) & 1) != 0;
    if (disconnect)
     object_disconnect_from_physics(unit_index);
    object_set_position_direct(unit_index, global_origin3d, global_forward3d, global_up3d, 0, false);
    object_set_velocities(unit_index, global_zero_vector3d, global_zero_vector3d);
    object_wake(unit_index);
    object_set_in_limbo(unit_index, false);
    object_activate(unit_index);
   }
   else if (request->m_custom_animation.alignment_and_position_valid != 0 && unit_custom_animation_object_type_get(unit_index) == _object_type_biped)
   {
    biped_enter_posture_physics(unit_index, &request->m_custom_animation.position, &request->m_custom_animation.alignment);
   }
   object_set_at_rest(unit_index, true);
   object_compute_node_matrices(unit_index);
   result = _motor_persistent;
  }
 }
 return result;
}

// @address 0x3a7118 ?unit_custom_animation_play_animation_interrupted@@YA_NJPAVc_motor_task@@@Z
bool unit_custom_animation_play_animation_interrupted(long unit_index,c_motor_task *task) {
 if(mover_get_motor_program(unit_index)==_motor_program_unit_custom_animation) {
  unit_datum *datum = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
  c_unit_custom_animation_state *state=(c_unit_custom_animation_state *)object_header_block_get(object_get(unit_index),&datum->unit.motor_state);
  state->finished=true;
 }
 return true;
}

static __forceinline void unit_custom_animation_motor_program_set_animation_flag(unsigned short *flags, unsigned short bit)
{
    *flags = (unsigned short)(*flags | bit);
}

// @address 0x3a7168 unit_custom_animation_play_animation_finished
extern "C" bool unit_custom_animation_play_animation_finished(long unit_index, c_motor_task *task)
{
 unit_datum *datum = OBJECT_GET(unit_index, unit_datum, _object_mask_all);
 c_unit_custom_animation_state *state = (c_unit_custom_animation_state *)((char *)datum + datum->unit.motor_state.offset);
 c_animation_manager *manager = (c_animation_manager *)((char *)datum + datum->object.animation.offset);
 unit_custom_animation_channel *channel = (unit_custom_animation_channel *)motor_animation_task_get_channel(unit_index, task);
 bool result = true;
 bool interrupted = false;
 if ((unsigned char)((channel->m_playback_flags.get_unsafe() >> _animation_playback_custom_animation_bit) & 1) != 0)
 {
  if (state->animate_to_death != 0)
  {
   interrupted = true;
   manager->m_flags |= FLAG(_animation_manager_pause_animation);
   if (unit_custom_animation_object_type_get(unit_index) == _object_type_biped)
   {
    const real_vector3d *zero_vector = global_zero_vector3d;
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_all);
    unit_custom_animation_motor_program_set_animation_flag(&((biped_datum *)object)->biped.flags, FLAG(_biped_request_immediate_ragdoll_bit));
    unit_custom_animation_motor_program_set_animation_flag(&((biped_datum *)object)->biped.flags, FLAG(_biped_request_immediate_dead_airborne_bit));
    state->exit_translation_velocity = *zero_vector;
    biped_get_velocity_from_root_movement(unit_index, &state->exit_translation_velocity, 0);
    limit3d(&state->exit_translation_velocity, 3.0f);
   }
   if (unit_index != -1)
   {
    unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_all);
    object->object.damage_flags |= FLAG(_object_die_act_of_god_silent_bit);
    object_wake(unit_index);
   }
   unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_all);
   c_animation_manager *reset = (c_animation_manager *)((char *)object + object->object.animation.offset);
   reset->m_animation_node_interpolator.m_seconds_elapsed = 0.0f;
   reset->m_animation_node_interpolator.m_seconds_total = 0.0f;
   reset->m_animation_node_interpolator.m_flags = 0;
   object_wake(unit_index);
  }
  else if ((unsigned char)((channel->m_playback_flags.get_unsafe() >> _animation_playback_loop_bit) & 1) != 0)
  {
   result = false;
  }
  else
  {
   unit_custom_animation_flags_block *block = (unit_custom_animation_flags_block *)((char *)datum + (short)datum->unit.animation_storage.offset);
   bool block_active = (unsigned char)((block->flags >> _unit_animation_reattach_after_custom_animation_bit) & 1) != 0;
   if (block_active)
   {
    manager->m_flags |= FLAG(_animation_manager_pause_animation);
    interrupted = true;
   }
   else
   {
    manager->m_flags |= FLAG(_animation_manager_pause_animation);
   }
  }
 }
 if (interrupted)
  state->finished = 1;
 return result;
}

// 0x391410
e_motor_result unit_custom_animation_stop_animation_submit(long unit_index,const c_motor_request *request)
{
 e_motor_program program=mover_default_program(unit_index);
 e_motor_result result=_motor_failed;
 if(program!=_motor_program_none) {
  unit_custom_animation_motor_program_mover_set_motor_program(unit_index,program);
  result=_motor_immediate;
 }
 return result;
}

// @address 0x3a73a8 ?unit_custom_animation_death_ping_submit@@YA?AW4e_motor_result@@JPBVc_motor_request@@@Z
e_motor_result unit_custom_animation_death_ping_submit(long unit_index, const c_motor_request *request)
{
 e_motor_result result = _motor_failed;
 if (unit_custom_animation_object_type_get(unit_index) == _object_type_biped) {
  if (request->m_ping.ping_type >= _unit_ping_death_soft) {
   if (motor_task_allow(unit_index, request->m_action, _motor_resource_mask_all)) {
    unit_datum *datum = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    c_motor_program_state *state = (c_motor_program_state *)object_header_block_get(object_get(unit_index), &datum->unit.motor_state);
    e_motor_program program = mover_default_program(unit_index);
    motor_task_interrupt(unit_index, _motor_resource_mask_all, 0);
    state->set_program(unit_index, program);
    motor_system_submit(unit_index, request);
   }
  }
 }
 return result;
}

// @address 0x3a7460 ?unit_custom_animation_activate@@YA_NJ@Z
bool unit_custom_animation_activate(long unit_index)
{
 unit_datum *datum = OBJECT_GET(unit_index, unit_datum, _object_mask_unit | _object_mask_creature);
 c_unit_custom_animation_state *state = (c_unit_custom_animation_state *)object_header_block_get(object_get(unit_index), &datum->unit.motor_state);
 unsigned short flags = state->motor.generic_flags;
 state->animate_to_death = 0;
 state->finished = 0;
 state->finished_ticks = 0;
 state->motor.generic_flags = flags | FLAG(_motor_generic_very_heavy_bit);
 // match: 0x3a7460: value range assumption guides branch lowering
 __assume((flags | 4) != 0);
 ::havok_object_rebuild(unit_index, 0);
 return true;
}

// @address 0x3a7e00 ?unit_custom_animation_move@@YA?AW4e_motor_program@@JPAVc_motor_request@@@Z
e_motor_program unit_custom_animation_move(long unit_index, c_motor_request *new_program_motor_request)
{
 e_motor_program program = _motor_program_none;
 unit_datum *datum = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
 c_unit_custom_animation_state *state = (c_unit_custom_animation_state *)object_header_block_get(object_get(unit_index), &datum->unit.motor_state);
 if (datum->object.object_type == _object_type_biped) {
  s_character_physics_move_output_datum output;
  motor_system_biped_move(unit_index, false, false, false, false, &output);
 }
 if (state->finished) {
  state->finished_ticks++;
  if (state->finished_ticks > 1)
   program = mover_default_program(unit_index);
 }
 return program;
}

// @address 0x3a7d20 ?unit_custom_animation_update@@YA_NJPAUs_animation_control_data@@@Z
bool unit_custom_animation_update(long unit_index, s_animation_control_data *animation_control_data)
{
    unit_datum *datum = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    if (unit_custom_animation_object_type_get(unit_index) == _object_type_biped && datum->object.havok_component_index != -1 && datum->object.parent_object_index == -1)
    {
        s_character_physics_update_input_datum input;
        s_character_physics_update_output_datum output;
        if (motor_system_biped_physics_preupdate_moving(unit_index, &input, &output, false, false, 0.0f, false, false))
        {
            bool result = false;
            motor_system_biped_physics_postupdate_moving(unit_index, &input, &output, &result);
        }
    }
    if (unit_custom_animation_object_type_get(unit_index) == _object_type_giant)
        giant_handle_motor_update(unit_index, false);
    object_set_requires_motion(unit_index);
    return true;
}

static __forceinline void *unit_custom_animation_tag_get(long tag_index)
{
    return global_tag_instances[datum_index_to_absolute_index(tag_index)].definition;
}

__forceinline long c_animation_manager::find_node(long node_name) const
{
    const c_model_animation_graph *graph = (const c_model_animation_graph *)unit_custom_animation_tag_get(m_graph_tag_index);
    for (long node_index = 0; node_index < graph->m_node_list.count; node_index++)
    {
        if (((const animation_graph_node *)graph->m_node_list.address)[node_index].name == node_name)
            return node_index;
    }
    return -1;
}

// @rdata 0x8202496c
static const float unit_custom_animation_epsilon = 0.0001f;

static __forceinline void unit_custom_animation_restore_graph(long object_index)
{
    unit_datum *datum = OBJECT_GET(object_index, unit_datum, _object_mask_unit);
    c_animation_manager *animation = (c_animation_manager *)object_header_block_get(object_get(object_index), &datum->object.animation);
    const _object_definition *object_definition = (const _object_definition *)unit_custom_animation_tag_get(datum->object.definition_index);
    const s_model_definition *model = (const s_model_definition *)unit_custom_animation_tag_get(object_definition->model.index);
    if (animation->m_graph_tag_index != model->animation_graph.index)
    {
        animation->reset_graph(model->animation_graph.index, object_definition->model.index, true);
        animation->reset_weapon();
        unit_animation_reset(object_index);
    }
}

static __forceinline bool unit_custom_animation_unit_is_dual_wielding(long unit_index)
{
    unit_datum *datum = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    bool result = false;
    if (datum->unit.current_weapon_indices[_unit_weapon_set_primary] != -1 && datum->unit.current_weapon_indices[_unit_weapon_set_secondary] != -1)
        result = true;
    return result;
}

static __forceinline const real_matrix4x3 *unit_custom_animation_object_get_node_matrix(long object_index, short node_index)
{
    unit_datum *object = OBJECT_GET(object_index, unit_datum, _object_mask_all);
    return (const real_matrix4x3 *)object_header_block_get(object_get(object_index), &object->object.node_matrices) + node_index;
}

static __forceinline bool unit_custom_animation_object_can_interpolate(long object_index)
{
    unit_datum *object = OBJECT_GET(object_index, unit_datum, _object_mask_all);
    return object->object.node_orientations.offset != -1;
}

static __forceinline void unit_custom_animation_object_reset_interpolation(long object_index)
{
    unit_datum *object = OBJECT_GET(object_index, unit_datum, _object_mask_all);
    c_animation_manager *animation = (c_animation_manager *)object_header_block_get(object_get(object_index), &object->object.animation);
    animation->animation_interpolator()->disable();
    object_wake(object_index);
}

static __forceinline const render_model_definition *unit_custom_animation_model_get_render_model(long model_index)
{
    const s_model_definition *model = (const s_model_definition *)unit_custom_animation_tag_get(model_index);
    const render_model_definition *render_model = 0;
    if (model->render_model_index != -1)
        render_model = (const render_model_definition *)unit_custom_animation_tag_get(model->render_model_index);
    return render_model;
}

static __forceinline void unit_custom_animation_matrix4x3_from_point_and_vectors(
    real_matrix4x3 *matrix, const real_point3d *position, const real_vector3d *forward, const real_vector3d *up)
{
    matrix4x3_rotation_from_vectors(matrix, forward, up);
    matrix->position = *position;
}

static __forceinline void unit_custom_animation_clear_physics_flag(unsigned long *flags, long bit)
{
    *flags &= ~(1 << bit);
}

static __forceinline void *unit_custom_animation_block_get(const unit_datum *object, const object_header_block_reference *block)
{
    return (char *)object + block->offset;
}

// @address 0x3a74d0 ?unit_custom_animation_deactivate@@YAXJ@Z
void unit_custom_animation_deactivate(long unit_index)
{
    unit_datum *datum = OBJECT_GET(unit_index, unit_datum, _object_mask_unit);
    c_unit_custom_animation_state *motor = (c_unit_custom_animation_state *)unit_custom_animation_block_get(datum, &datum->unit.motor_state);
    c_animation_manager *animation = (c_animation_manager *)unit_custom_animation_block_get(datum, &datum->object.animation);
    unit_custom_animation_flags_block *custom_animation =
        (unit_custom_animation_flags_block *)unit_custom_animation_block_get(datum, &datum->unit.animation_storage);
    const c_model_animation *state_animation = animation->get_state_animation();
    bool world_relative = state_animation != 0 && state_animation->animation_is_world_relative();
    motor_task_interrupt(unit_index, _motor_resource_mask_all, 0);
    motor->motor.generic_flags &= ~FLAG(_motor_generic_very_heavy_bit);
    havok_object_rebuild(unit_index, 0);
    if (custom_animation->test_flag(_unit_animation_custom_bit))
    {
        long saved_land_index = custom_animation->custom_animation_object_index;
        custom_animation->flags &= ~(FLAG(_unit_animation_custom_bit) | FLAG(_unit_animation_reattach_after_custom_animation_bit));
        custom_animation->custom_animation_object_index = -1;
        object_set_always_active(unit_index, false);
        bool frozen = datum->object.object_type == _object_type_biped && motor->animate_to_death != 0;
        if (frozen)
            object_freeze_node_orientations(unit_index, true);
        unit_custom_animation_restore_graph(unit_index);
        bool dual_wielding = unit_custom_animation_unit_is_dual_wielding(unit_index);
        long weapon_class = _string_id_global__current;
        long weapon_type = _string_id_global__current;
        if (datum->unit.current_weapon_indices[_unit_weapon_set_primary] != -1)
        {
            long weapon_index = datum->unit.weapon_object_indices[datum->unit.current_weapon_indices[_unit_weapon_set_primary]];
            if (weapon_index != -1)
            {
                weapon_datum *weapon = OBJECT_GET(weapon_index, weapon_datum, _object_mask_weapon);
                const weapon_definition *definition = (const weapon_definition *)unit_custom_animation_tag_get(weapon->definition_index);
                weapon_class = dual_wielding ? _string_id_global__dual : definition->weapon_class_name;
                weapon_type = definition->weapon_name;
            }
        }
        long state;
        long mode;
        if (frozen)
        {
            state = _string_id_global__airborne_dead;
            mode = _string_id_global__combat;
        }
        else
        {
            state = _string_id_global__idle;
            mode = motor_animation_test_mode_and_impulse(unit_index, _string_id_global__patrol, weapon_class, weapon_type, _string_id_global__idle) ? _string_id_global__patrol : _string_id_global__combat;
        }
        animation->m_flags &= ~FLAG(_animation_manager_pause_animation);
        if (datum->object.object_type == _object_type_biped && ((biped_datum *)datum)->biped.physics.m_mode == c_character_physics_component::_mode_posture)
        {
            motor_animation_posture_exit_end(unit_index, mode, weapon_class, weapon_type, state);
        }
        else
        {
            motor_animation_set_mode_weapons_and_state(unit_index, mode, weapon_class, weapon_type, state, 0.0f, FLAG(_allow_default_state), k_animation_playback_looping_flags, true);
            long node_index = animation->find_node(_string_id_global__origin_marker);
            if (node_index != -1)
            {
                const real_matrix4x3 *node_matrix = unit_custom_animation_object_get_node_matrix(unit_index, (short)node_index);
                real_matrix4x3 matrix;
                matrix4x3_from_point_and_nonaxial_vectors_using_up(&matrix, &node_matrix->position, &node_matrix->forward, global_up3d);
                real_point3d point;
                point_from_line3d(&matrix.position, global_up3d, datum->object.bounding_sphere_radius * 0.1f, &point);
                real_vector3d vector;
                scale_vector3d(global_up3d, -datum->object.bounding_sphere_radius, &vector);
                collision_result collision;
                if (collision_test_vector(_collision_test_structure_geometry_flags, false, &point, &vector, unit_index, -1, -1, &collision))
                    matrix.position = collision.point;
                real_vector3d forward = matrix.forward;
                real_vector3d up = matrix.up;
                normalize3d(&forward);
                normalize3d(&up);
                real_matrix4x3 world_matrix;
                object_get_world_matrix(unit_index, &world_matrix);
                if (fabsf(world_matrix.position.x - matrix.position.x) >= unit_custom_animation_epsilon ||
                    fabsf(world_matrix.position.y - matrix.position.y) >= unit_custom_animation_epsilon ||
                    fabsf(world_matrix.position.z - matrix.position.z) >= unit_custom_animation_epsilon ||
                    fabsf(world_matrix.forward.i - forward.i) >= unit_custom_animation_epsilon ||
                    fabsf(world_matrix.forward.j - forward.j) >= unit_custom_animation_epsilon ||
                    fabsf(world_matrix.forward.k - forward.k) >= unit_custom_animation_epsilon ||
                    fabsf(world_matrix.up.i - up.i) >= unit_custom_animation_epsilon ||
                    fabsf(world_matrix.up.j - up.j) >= unit_custom_animation_epsilon ||
                    fabsf(world_matrix.up.k - up.k) >= unit_custom_animation_epsilon)
                {
                    object_set_position_direct(unit_index, &matrix.position, &matrix.forward, &matrix.up, 0, false);
                    if (unit_custom_animation_object_can_interpolate(unit_index))
                    {
                        unit_datum *object = OBJECT_GET(unit_index, unit_datum, _object_mask_all);
                        real_orientation *node_orientations =
                            (real_orientation *)object_header_block_get(object_get(unit_index), &object->object.node_orientations);
                        real_orientation *original_orientations = (real_orientation *)object_header_block_get(
                            object_get(unit_index), &object->object.original_node_orientations);
                        real_orientation orientation;
                        if (!world_relative)
                        {
                            matrix4x3_to_orientation(&world_matrix, &orientation);
                            orientations_multiply(&orientation, node_orientations, node_orientations);
                            orientations_multiply(&orientation, original_orientations, original_orientations);
                        }
                        unit_custom_animation_matrix4x3_from_point_and_vectors(&world_matrix, &datum->object.relative_position,
                            &datum->object.forward, &datum->object.up);
                        real_matrix4x3 inverse;
                        matrix4x3_inverse(&world_matrix, &inverse);
                        matrix4x3_to_orientation(&inverse, &orientation);
                        orientations_multiply(&orientation, node_orientations, node_orientations);
                        orientations_multiply(&orientation, original_orientations, original_orientations);
                    }
                }
            }
            else if (saved_land_index != -1)
            {
                unit_custom_animation_object_reset_interpolation(unit_index);
                const _object_definition *object_definition = (const _object_definition *)unit_custom_animation_tag_get(datum->object.definition_index);
                const render_model_definition *render_model = unit_custom_animation_model_get_render_model(object_definition->model.index);
                real_matrix4x3 matrix;
                if (render_model != 0)
                    matrix4x3_multiply(unit_custom_animation_object_get_node_matrix(unit_index, 0),
                        &((const render_model_node *)render_model->nodes.address)->default_inverse_matrix, &matrix);
                else
                    memcpy(&matrix, unit_custom_animation_object_get_node_matrix(unit_index, 0), sizeof(matrix));
                unit_custom_animation_clear_physics_flag(&datum->object.physics_flags, _object_disable_physics_bit);
                if (datum->object.parent_object_index == -1)
                {
                    object_set_position_direct(unit_index, &matrix.position, &matrix.forward, &matrix.up, 0, false);
                    object_set_velocities(unit_index, global_zero_vector3d, global_zero_vector3d);
                    object_reconnect_to_physics(unit_index);
                }
            }
            if (datum->object.object_type == _object_type_giant)
                giant_handle_motor_update(unit_index, false);
        }
        if (datum->unit.current_weapon_indices[_unit_weapon_set_secondary] != -1)
        {
            long weapon_index = datum->unit.weapon_object_indices[datum->unit.current_weapon_indices[_unit_weapon_set_secondary]];
            if (weapon_index != -1)
            {
                weapon_datum *weapon = OBJECT_GET(weapon_index, weapon_datum, _object_mask_weapon);
                const weapon_definition *definition = (const weapon_definition *)unit_custom_animation_tag_get(weapon->definition_index);
                long secondary_class = dual_wielding ? _string_id_global__dual : definition->weapon_class_name;
                unit_animation_set_weapon(unit_index, secondary_class, definition->weapon_name, false);
            }
        }
        if (frozen)
        {
            object_freeze_node_orientations(unit_index, false);
            object_set_velocities(unit_index, &motor->exit_translation_velocity, 0);
            unit_custom_animation_object_reset_interpolation(unit_index);
        }
    }
}
