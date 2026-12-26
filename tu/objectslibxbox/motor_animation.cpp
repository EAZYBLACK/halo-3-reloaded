// objectslibxbox/motor_animation.obj: from the records 0xb38f0 0xc15d0 0xd76b8 0xd8188 0xdc7d8 0xdc840 0xdcd10 0xdd038 0xdd0d0 0xdd230 0xdd308 0xdd3a8 0xdd5b0 0xdd7a8 0xe8418 0xe8bf0 0xe8fe8 0x102240 0x354ee0 0x354fd8 0x3550d8 0x355460 0x355538 0x3556b0 0x3557a8 0x3558d0 0x3559c8 0x355a60 0x355b38 0x355e10 0x355ec8 0x355f60 0x356178 0x3561f8 0x356528 0x356738 0x356830 0x356e80 0x356fb8 0x357110 0x357610 0x357718 0x3577d8 0x357bb0 0x357ca0 0x357e48 0x357fc0 0x358270
// @address 0x22e18 literal_0_1f
#include "game/weapon_set_types.h"
#include "math/real_constant_pool.h"
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "units/unit_animation_storage_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "networking/simulation_campaign_state.h"
#endif
#include "animations/animation_search_path_iterator.h"
#include "animations/animation_definition_types.h"
#include "math/real_math_constant_storage.h"
#include "math/real_math_globals.h"
#include "units/unit_seat.h"
#include "units/unit_seat_flags.h"
#include "units/unit_weapon_config_types.h"
#include "objects/object_datum.h"
#include "objects/object_header.h"
#include "game/players.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "units/units.h"
#include "ai/ai_vehicles.h"
#include "animations/animation_definitions.h"
#include "game/game_engine_notifications.h"
#include "items/items.h"
#include "items/weapons.h"
#include "motor/action_system.h"
#include "motor/motor_animation.h"
#include "motor/motor_system.h"
#include "motor/weapon_actions.h"
#include "objects/damage.h"
#include "objects/damage_owner.h"
#include "objects/objects.h"
#include "units/unit_animation.h"
#include "ai/character_definitions.h"
#include "animations/animation_manager.h"
#include "animations/animation_manager_mixing_board_inline.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "motor/motor_programs.h"
#include "objects/object_early_movers.h"
#include "ai/actor_datum.h"
#include "ai/character_properties_types.h"
#include "objects/object_reference_types.h"
#include "objects/object_types.h"

#include "motor/state_change_flag_bits_types.h"
#include "cache/cache_files.h"
#include "animations/animation_control_data.h"
#include "animations/mixing_board/mixing_board_definition.h"
#include "objects/object_type_definition.h"

class c_model_animation;
#include "math/real_math_types.h"
#include "objects/object_definitions.h"
#include "models/render_model_definitions.h"
#include "models/model_types.h"
#include "items/weapon_definitions.h"
#include "items/item_types.h"
#include "math/real_math_limit.h"
#include "math/matrix_math_types.h"
#include "units/unit_types.h"
#include "units/biped_types.h"
#include "units/biped_definitions.h"
#include "ai/weapon_datum_types.h"
#include "units/unit_definitions.h"
#include "motor/motor_program_definition.h"
#include "objects/object_flags.h"
#include "units/motor_request.h"
#include "animations/animation_id.h"
#include "math/matrix_math_functions.h"
#include "math/real_math_functions.h"
#include "units/bipeds.h"
#include "game/game_time_types.h"
#include "game/game_time_inline.h"
#include "objects/object_placement.h"
#include "units/motor_enums.h"
#include "units/motor_task.h"
#include "ai/actor_globals.h"
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "tag_files/tag_types.h"
#include "cseries/cseries_wrapped.h"
#include "memory/data_types.h"
#include "memory/datum_index.h"
#include "memory/tls_data_arrays.h"
#include "animations/animation_state_change_settings.h"
#include "units/action_request.h"
#include "tag_files/tag_groups.h"
#include "memory/data_typed_access.h"
#include "animations/animation_playback_flags.h"
#include "motor/mover_action_state.h"
#include "simulation/game_interface/simulation_game_object_data_types.h"
// @address 0x36bce8 ?motor_animation_set_mode_weapons_and_state@@YA_NJJJJJMJJ_N@Z
// @address 0x36be38 ?motor_animation_fix_pill@@YA_NJJJ@Z
// @address 0x36c610 ?motor_task_set_posture@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@JJ_NPBTreal_point3d@@PBTreal_vector3d@@F2PA_N@Z
// @address 0x36d5f0 ?motor_task_set_mode_and_state@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@JJMFJJ_N@Z
// @address 0x36da88 ?motor_task_recursive_start_animation@@YA_NJW4e_motor_task@@W4e_action@@J_N@Z
// @address 0x36d6b0 ?motor_task_start_animation@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@JJW4e_unit_weapon_config@@FM_N@Z
// @address 0x36db78 ?motor_task_set_ping@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@W4e_motor_resource@@JJJFFPAF3@Z
// @address 0x36e148 ?motor_task_execute_state_change_settings@@YAPAVc_motor_task@@JW4e_motor_task@@W4e_action@@PBUs_animation_state_change_settings@@F_N@Z
// @address 0xd13f8 ?motor_animation_action_loops@@YA_NJW4e_motor_resource@@@Z
// @address 0xe7508 ?motor_animation_resource_get_channel@@YAPAVc_animation_channel@@JW4e_motor_resource@@@Z
// @address 0xec628 ?clear@c_animation_channel_settings@@QAAXXZ
// @address 0xecb60 ??0c_animation_channel_settings@@QAA@XZ
// @address 0xece88 ?compare_goals@s_animation_goal_settings@@QBA?AV?$c_flags@W4e_goal_settings_comparison_bits@@K$03@@ABU1@@Z
// @address 0xed080 ?compare_base_settings@c_base_channel_settings@@QBA?AV?$c_flags@W4e_channel_settings_comparison_bits@@K$09@@ABV1@@Z
// @address 0xecf20 ?compare_settings@c_animation_channel_settings@@QBA?AV?$c_flags@W4e_channel_settings_comparison_bits@@K$09@@ABV1@@Z
// @address 0x112108 ?motor_animation_task_get_channel@@YAPAVc_animation_channel@@JPAVc_motor_task@@@Z
// @address 0xf8270 ?motor_animation_test_mode@@YA_NJJJJ@Z
// @address 0xf8a48 ?motor_animation_test_mode@@YA_NJJ@Z
// @address 0x36adb8 ?motor_animation_running@@YA_NJJ@Z
// @address 0x36b338 ?motor_animation_test_mode_and_impulse@@YA_NJJJJJ@Z
// @address 0x36b680 ?motor_animation_task_busy@@YA_NJPAVc_motor_task@@W4e_motor_resource@@_N2@Z
// @address 0x36b7a8 ?motor_animation_get_resource_owner@@YAPAVc_motor_task@@JW4e_motor_resource@@@Z
// @address 0x36bda0 ?motor_task_find_by_action@@YAPAVc_motor_task@@JW4e_action@@@Z
// @address 0x36c050 ?motor_animation_default_ground_mode@@YAJJ@Z
// @address 0x36cd58 ?motor_animation_unit_entry_finished@@YAXJJ@Z


// Forces walking animation regardless of movement speed.
struct object_region_information;
bool g_force_unit_walking;


/* enums and fixed classes */
typedef c_flags<e_goal_settings_comparison_bits, unsigned long, 4> c_goal_settings_comparison_flags;




typedef s_unit_animation_storage s_motor_animation_unit_animation;


enum e_action_interruption_context {
    _action_interruption_context_animation_damage_keyframe_past_bit,
    _action_interruption_context_animation_allow_interruption_keyframe_past_bit,
};

struct s_motor_program_data { e_motor_program program; };


/* 0x3556b0 */


struct s_motor_task_block { c_motor_task tasks[4]; };

struct s_motor_enter_seat_node_orientations {
    real_quaternion rotation;
    real_point3d position;
};

enum {
    k_motor_animation_start_default_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_allow_random_start) | FLAG(_animation_playback_allow_random_speed) |
        FLAG(_animation_playback_allow_random_variation)),
    k_motor_animation_start_flag_single = 1 << _animation_playback_right_arm_only,
    k_motor_animation_start_flag_dual = 1 << _animation_playback_left_arm_only,
};

struct s_motor_animation_analog_channels {
    c_animation_channel state;
    c_animation_channel transition;
};

static __forceinline c_animation_manager *object_get_block(char *object)
{
    return (c_animation_manager *)(object + ((object_datum *)object)->animation.offset);
}

static __forceinline s_motor_animation_unit_animation *motor_animation_unit_animation_get(unit_datum *object)
{
    return (s_motor_animation_unit_animation *)((char *)object + object->unit.animation_storage.offset);
}
static __forceinline c_animation_manager *motor_animation_manager_get(unit_datum *object)
{
    return (c_animation_manager *)((char *)object + object->object.animation.offset);
}
static __forceinline s_motor_task_block *motor_animation_tasks_get(unit_datum *object)
{
    return (s_motor_task_block *)((char *)object + object->unit.motor_tasks.offset);
}
static __forceinline long channel_impulse_name_get(const c_animation_channel *channel)
{
    return channel->m_impulse_name;
}
static __forceinline bool motor_task_valid(const c_motor_task *task)
{
    return task->task != NONE && task->program != NONE && task->m_valid != 0;
}
static __forceinline bool motor_task_conflicts(const c_motor_task *task, short resource_mask)
{
    return (resource_mask & (short)task->m_resource_mask) != 0;
}
static __forceinline bool motor_task_program_default(const c_motor_task *task)
{
    return motor_task_valid(task) && task->task == _motor_task_default;
}
static __forceinline bool animation_manager_validate_mode(const c_animation_manager *manager, long mode_name)
{
    bool result = false;
    if (manager->m_graph_tag_index != NONE) {
        const c_model_animation_graph *graph = (const c_model_animation_graph *)tag_get('jmad', manager->m_graph_tag_index);
        result = find_named_block_entry_with_size(&graph->m_modes, mode_name, sizeof(c_animation_mode)) != 0;
    }
    return result;
}

/* 0xc15d0 */
bool motor_animation_action_loops(long mover_index, e_motor_resource resource)
{
    bool result = false;
    c_animation_channel *channel = motor_animation_resource_get_channel(mover_index, resource);
    long definition_index = channel->m_impulse_name;
    switch (definition_index) {
    case _string_id_global__charged_1:
    case _string_id_global__charged_2:
    case _string_id_global__overheated:
    case _string_id_global__overheated_left:
        result = true;
        break;
    }
    return result;
}

/* 0xd76b8 */
c_animation_channel *motor_animation_resource_get_channel(long mover_index, e_motor_resource resource)
{
    s_object_header *header = object_header_get(mover_index);
    void *result = 0;
    char *object = (char *)header->datum;
    object_type_definition *definition = object_type_definitions[header->object_type];
    short count = 0;
    if (definition->animation_mixing_board_definition_index != -1) {
        c_mixing_board_definition *layout = &g_mixing_board_definition_list[definition->animation_mixing_board_definition_index];
        count = (short)layout->m_component_data[_mixing_board_animation_channel].count;
    }
    switch (resource) {
    case _motor_resource_state:
        result = object_get_block(object);
        break;
    case _motor_resource_overlay:
        if (count > 2)
            result = &((short *)object_get_block(object)->get_mixing_board_animation_channel(0))[g_mixing_board_component_sizes[_mixing_board_animation_channel]];
        break;
    case _motor_resource_primary_impulse:
        if (count > 0)
            result = object_get_block(object)->get_mixing_board_animation_channel(0);
        break;
    case _motor_resource_secondary_impulse:
        if (count > 1)
            result = &((char *)object_get_block(object)->get_mixing_board_animation_channel(0))[g_mixing_board_component_sizes[_mixing_board_animation_channel]];
        break;
    default:
        // match: 0xe7508: default __assume(0) omits the resource>3 range check (cmplwi r4,3, early bgtlr) from the channel switch.
        __assume(0);
    }
    return (c_animation_channel *)result;
}

// @address 0xe7fd8 ?motor_animation_resource_busy@@YA_NJW4e_motor_resource@@@Z
bool motor_animation_resource_busy(long mover_index, e_motor_resource resource)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    s_motor_task_block *tasks = motor_animation_tasks_get(object);
    bool current_empty = false;
    bool weapons_valid = false;
    bool busy = false;
    motor_interrupability(mover_index, &current_empty, &weapons_valid);
    for (short task_index = 0; task_index < 4; task_index++) {
        c_motor_task *task = &tasks->tasks[task_index];
        if (motor_task_conflicts(task, (short)(1 << resource))) {
            busy = motor_animation_task_busy(mover_index, (c_motor_task *)task, (e_motor_resource)task_index, current_empty, weapons_valid);
            if (busy)
                break;
        }
    }
    return busy;
}

/* 0xdc7d8 */
inline void c_animation_channel_settings::clear()
{
    clear_base();
    m_playback_ratio = 0.0f;
    m_playback_speed = 1.0f;
    m_flags.clear();
    for (long i = 0; i < 2; i++)
    {
        m_blended_animation_id[i].clear();
        m_blended_animation_weight[i] = 0.0f;
    }
}

// match: 0x36ba10: auto_inline(off) keeps motor_animation_resource_get_channel a call in motor_animation_update_impulses_on_mode_change; removal inlines it.
#pragma auto_inline(off)
/* 0xdd038 */
c_goal_settings_comparison_flags s_animation_goal_settings::compare_goals(const s_animation_goal_settings &other) const
{
    c_goal_settings_comparison_flags result;
    result.clear();
    result.set(_new_mode, mode != other.mode);
    result.set(_new_weapon_class, weapon_class != other.weapon_class);
    result.set(_new_weapon_type, weapon_type != other.weapon_type);
    result.set(_new_state, state != other.state);
    return result;
}

/* 0xdd230 */
inline c_flags<e_channel_settings_comparison_bits, unsigned long, 10> c_base_channel_settings::compare_base_settings(const c_base_channel_settings &other) const
{
    c_flags<e_channel_settings_comparison_bits, unsigned long, 10> result;
    result.clear();
    result.set(_new_graph_index, m_graph_index != other.m_graph_index);
    result.set(_new_impulse_name, m_impulse_name != other.m_impulse_name);
    result.set(_new_primary_animation_id, m_primary_animation_id != other.m_primary_animation_id);
    result.set(_new_playback_flags, m_playback_flags.get_unsafe() != other.m_playback_flags.get_unsafe());
    result.set(_new_graph_location, m_graph_location != other.m_graph_location);
    return result;
}

/* 0xdd0d0 */
c_flags<e_channel_settings_comparison_bits, unsigned long, 10> c_animation_channel_settings::compare_settings(const c_animation_channel_settings &other) const
{
    c_flags<e_channel_settings_comparison_bits, unsigned long, 10> result = compare_base_settings(other);
    result.set(_new_pause_setting, m_flags.test(k_animation_channel_settings_paused) != other.m_flags.test(k_animation_channel_settings_paused));
    result.set(_new_playback_ratio, (float)fabs(m_playback_ratio - other.m_playback_ratio) >= 0.0001f);
    result.set(_new_playback_speed, (float)fabs(m_playback_speed - other.m_playback_speed) >= 0.0001f);
    for (long i = 0; i < 2; i++)
    {
        if (m_blended_animation_id[i] != other.m_blended_animation_id[i])
            result.set(_new_blend_id, true);
        if (m_blended_animation_weight[i] != other.m_blended_animation_weight[i])
            result.set(_new_blend_weight, true);
    }
    return result;
}
// match: 0x36ba10: auto_inline(on) ends the off-region above so only the compare helpers are affected.
#pragma auto_inline(on)

// @address 0xed158 ?compare_settings@s_animation_state_change_settings@@QBA_NABU1@PAUs_state_changes_requested@@@Z
bool s_animation_state_change_settings::compare_settings(const s_animation_state_change_settings &other, s_state_changes_requested *change_flags) const
{
    c_goal_settings_comparison_flags goal_changes;
    goal_changes = goal.compare_goals(other.goal);
    change_flags->goal_flags = goal_changes;
    c_flags<e_channel_settings_comparison_bits, unsigned long, 10> primary_changes;
    primary_changes = state.compare_settings(other.state);
    change_flags->state_flags = primary_changes;
    c_flags<e_channel_settings_comparison_bits, unsigned long, 10> transition_changes;
    transition_changes = transition.compare_settings(other.transition);
    change_flags->transition_flags = transition_changes;
    return change_flags->goal_flags.get_unsafe() == 0 && change_flags->state_flags.get_unsafe() == 0 && change_flags->transition_flags.get_unsafe() == 0;
}


typedef c_flags<e_action_interruption_context, unsigned short, 2> c_action_interruption_flags;

static __forceinline bool motor_animation_action_allow_interruption(e_action action, e_action task_action, c_action_interruption_flags *context)
{
    bool allow = true;
    if (task_action == _action_none)
        allow = true;
    else if (action == _action_none)
        allow = false;
    else if (action < k_action_count && task_action < k_action_count) {
        const s_action_usage *new_usage = &g_action_usage_definitions[action];
        const s_action_usage *task_usage = &g_action_usage_definitions[task_action];
        if ((task_usage->flags & FLAG(_action_usage_any_priority_interrupts_after_keyframe_bit)) != 0 && context->test(_action_interruption_context_animation_allow_interruption_keyframe_past_bit))
            allow = true;
        else if (task_usage->priority > new_usage->priority)
            allow = false;
        else if (task_usage->priority < new_usage->priority)
            allow = true;
        else if ((new_usage->flags & FLAG(_action_usage_interrupts_same_priority_bit)) != 0) {
            if ((task_usage->flags & FLAG(_action_usage_same_priority_only_interrupts_before_damage_keyframe_bit)) != 0 && context->test(_action_interruption_context_animation_damage_keyframe_past_bit))
                allow = false;
            else
                allow = true;
        } else
            allow = false;
    }
    return allow;
}

static __forceinline void motor_animation_get_interruption_context(
    long object_index, e_motor_resource resource, e_action action, c_action_interruption_flags *context)
{
    context->clear();
    c_animation_channel *channel = motor_animation_resource_get_channel(object_index, resource);
    c_flags_no_init<e_animation_frame_event_types, unsigned short, 13> event_flags = channel->get_past_event_flags();
    context->set(_action_interruption_context_animation_damage_keyframe_past_bit, event_flags.test(_animation_frame_event_primary_key_frame_bit));
    context->set(_action_interruption_context_animation_allow_interruption_keyframe_past_bit, event_flags.test(_animation_frame_event_allow_interruption_bit));
}

// @address 0xed400 ?motor_task_allow@@YA_NJW4e_action@@F@Z
bool motor_task_allow(long mover_index, e_action new_action_type, short resource_mask)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    s_motor_task_block *tasks = motor_animation_tasks_get(object);
    bool allow = true;
    bool weapons_valid;
    bool current_empty;
    motor_interrupability(mover_index, &current_empty, &weapons_valid);
    for (short task_index = 0; task_index < 4; task_index++) {
        c_motor_task *task = (c_motor_task *)&tasks->tasks[task_index];
        if (task->valid() && task->conflicts(resource_mask) &&
            motor_animation_task_busy(mover_index, task, (e_motor_resource)task_index, current_empty, weapons_valid)) {
            c_action_interruption_flags context;
            context.clear();
            motor_animation_get_interruption_context(mover_index, (e_motor_resource)task_index, task->action, &context);
            allow &= motor_animation_action_allow_interruption(new_action_type, task->action, &context);
            if (!allow)
                break;
        }
    }
    return allow;
}

static __forceinline s_motor_program_data *motor_animation_program_get(unit_datum *object)
{
    return (s_motor_program_data *)((char *)object + object->unit.motor_state.offset);
}
// @address 0xed5f8 ?motor_task_new@@YAPAVc_motor_task@@JW4e_motor_resource@@JJW4e_motor_task@@W4e_action@@@Z
c_motor_task *motor_task_new(
    long mover_index, e_motor_resource resource_type, long protected_resource_mask, long resource_mask, e_motor_task task_type, e_action action)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    s_motor_program_data *program = motor_animation_program_get(object);
    s_motor_task_block *tasks = motor_animation_tasks_get(object);
    for (short index = 0; index < 4; index++) {
        c_motor_task *task = (c_motor_task *)&tasks->tasks[index];
        if (task->valid() && task->conflicts((short)resource_mask))
            motor_system_interrupted(mover_index, task, (protected_resource_mask & (1 << index)) == 0);
    }
    c_motor_task *task = (c_motor_task *)&tasks->tasks[resource_type];
    task->set(task_type, action, program->program, (short)resource_mask);
    return task;
}

/* 0xe8418 */
bool motor_animation_test_mode(long mover_index, long mode_name, long weapon_class, long weapon_type)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    c_animation_manager *manager = (c_animation_manager *)motor_animation_manager_get(object);
    return manager->find_goal_animation_id(mode_name, weapon_class, weapon_type, _string_id_global__idle, FLAG(_allow_default_state)).valid();
}

/* 0xe8bf0 */
bool motor_animation_test_mode(long mover_index, long mode_name)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    c_animation_manager *manager = motor_animation_manager_get(object);
    return animation_manager_validate_mode(manager, mode_name);
}

/* 0x102240 */
c_animation_channel *motor_animation_task_get_channel(long mover_index, c_motor_task *task)
{
    void *result = 0;
    char *object = (char *)object_header_get(mover_index)->datum;
    c_motor_task *tasks = (c_motor_task *)(object + ((unit_datum *)object)->unit.motor_tasks.offset);
    for (short i = 0; i < 4; i++) {
        if (&tasks[i] == task) {
            short index = i;
            if (index != -1)
                result = motor_animation_resource_get_channel(mover_index, (e_motor_resource)index);
            break;
        }
    }
    return (c_animation_channel *)result;
}

// @address 0xc36d8 ?motor_animation_get_mode_and_state@@YA_NJPAJ0@Z
// match: 0xc36d8: pointer __restrict qualifier prevents alias reload
bool motor_animation_get_mode_and_state(long mover_index, long * __restrict current_mode, long * __restrict current_state)
{
  bool result = false;
  char *object = (char *)object_header_get(mover_index)->datum;
  c_animation_manager *block = object_get_block(object);
  bool valid = (block->m_flags >> _animation_manager_valid_goals_underway) & 1;
  if (valid) {
    *((int *)current_mode) = block->m_goal_settings.mode;
    result = true;
    *((int *)current_state) = block->m_goal_settings.state;
  } else {
    *((int *)current_mode) = -1;
    *((int *)current_state) = -1;
  }
  return result;
}

/* 0x354ee0 */
bool motor_animation_running(long mover_index, long animation_name)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    c_animation_manager *manager = motor_animation_manager_get(object);
    c_animation_channel *first_channel = manager->get_mixing_board_animation_channel(0);
    c_animation_channel *second_channel = manager->get_mixing_board_animation_channel(1);
    bool result = false;
    if (channel_impulse_name_get(first_channel) == animation_name)
        result = true;
    else if (channel_impulse_name_get(second_channel) == animation_name)
        result = true;
    else {
        int state;
        int mode;
        if (::motor_animation_get_mode_and_state(mover_index, (long *)(&mode), (long *)(&state)) && state == animation_name)
            result = true;
    }
    return result;
}

static __forceinline bool motor_animation_channel_view_valid(const c_animation_channel *channel)
{
    return channel->m_initialized && channel->m_graph_index != NONE && channel->m_animation_id.m_index >= 0;
}

// @address 0x36aeb0 ?motor_animation_get_animation_time@@YAMJPAM@Z
float motor_animation_get_animation_time(long mover_index, float *out_animation_duration)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    c_animation_channel *channel = (c_animation_channel *)motor_animation_manager_get(object);
    if (out_animation_duration) {
        float duration = 0.0f;
        if (motor_animation_channel_view_valid(channel))
            duration = ((c_channel_base *)channel)->get_authored_duration();
        *out_animation_duration = duration;
    }
    float time = 0.0f;
    if (motor_animation_channel_view_valid(channel))
        time = channel->m_frame_position * (1.0f / 30.0f);
    return time;
}

/* 0x3550d8 */


static const unsigned long k_animation_playback_default_flags = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_allow_random_start) | FLAG(_animation_playback_allow_random_speed) |
    FLAG(_animation_playback_allow_random_variation));


static __forceinline const c_model_animation_graph *motor_animation_graph_get(long graph_index)
{
    return (const c_model_animation_graph *)tag_get('jmad', graph_index);
}

static __forceinline const c_model_animation_graph *motor_animation_manager_get_graph(const c_animation_manager *manager)
{
    return motor_animation_graph_get(manager->m_graph_tag_index);
}

static __forceinline const c_model_animation *motor_animation_manager_get_animation(const c_animation_manager *manager, c_animation_id animation_id)
{
    return motor_animation_manager_get_graph(manager)->get_animation(animation_id);
}

static __forceinline const c_model_animation *motor_animation_channel_get_animation(const c_animation_channel *channel)
{
    const c_model_animation *animation = 0;
    if (channel->m_animation_id.valid())
        animation = motor_animation_graph_get(channel->m_graph_index)->get_animation(channel->m_animation_id);
    return animation;
}

bool motor_animation_get_range(long mover_index, long mode_name, long state_name, short axis, bool allow_combat_mode,
    float *total_range, short *total_ticks, float *keyframe_range, short *keyframe_ticks)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    c_animation_manager *manager = (c_animation_manager *)motor_animation_manager_get(object);
    const c_model_animation *animation = 0;
    c_animation_id animation_id;
    bool result = false;
    animation_id = manager->find_goal_animation_id(mode_name, _string_id_global__current, _string_id_global__current, state_name, FLAG(_allow_weapon_change));
    if (animation_id.valid()) {
        animation = motor_animation_manager_get_animation(manager, animation_id);
    } else {
        c_animation_channel channel;
        if (manager->setup_animation_channel_by_parallel_impulse(&channel, _string_id_global__current, _string_id_global__current, state_name, k_animation_playback_default_flags) && channel.valid()) {
            animation_id = channel.m_animation_id;
            animation = motor_animation_channel_get_animation(&channel);
        }
        animation_channel_initialize_and_disable(&channel);
    }
    if (!animation && allow_combat_mode && mode_name != _string_id_global__combat) {
        int mode;
        int state;
        if (!::motor_animation_get_mode_and_state(mover_index, (long *)(&mode), (long *)(&state)) || mode != _string_id_global__combat) {
            animation_id = manager->find_goal_animation_id(_string_id_global__combat, _string_id_global__current, _string_id_global__current, state_name, FLAG(_allow_weapon_change));
            if (animation_id.valid())
                animation = motor_animation_manager_get_animation(manager, animation_id);
        }
    }
    if (animation) {
        model_animation_graph_get_axis_offsets(motor_animation_manager_get_graph(manager), animation_id, axis, keyframe_range, total_range);
        if (total_ticks)
            *total_ticks = (short)game_seconds_to_ticks_round(animation->get_frame_count() / 30.0f);
        if (keyframe_ticks) {
            long key_frame_index = animation->get_primary_key_frame_index();
            if (key_frame_index != NONE)
                *keyframe_ticks = (short)game_seconds_to_ticks_round(key_frame_index / 30.0f);
            else
                *keyframe_ticks = NONE;
        }
        result = true;
    }
    return result;
}

/* 0x355460 */
bool motor_animation_test_mode_and_impulse(long mover_index, long mode_name, long weapon_class_name, long weapon_type_name, long impulse_name)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    c_animation_manager *manager = motor_animation_manager_get(object);
    if (mode_name == _string_id_global__current) {
        mode_name = manager->m_goal_settings.mode;
        if (mode_name == -1)
            mode_name = _string_id_global__combat;
    } else if (mode_name == _string_id_global__default) {
        mode_name = _string_id_global__combat;
    }
    if (weapon_class_name == _string_id_global__current)
        weapon_class_name = manager->m_goal_settings.weapon_class;
    if (weapon_type_name == _string_id_global__current)
        weapon_type_name = manager->m_goal_settings.weapon_type;
    c_animation_id animation_id = ((const c_model_animation_graph *)tag_get('jmad', manager->m_graph_tag_index))
                                      ->find_overlay(mode_name, weapon_class_name, weapon_type_name, impulse_name, 0, 0, 0);
    return animation_id.m_index >= 0;
}

/* 0x355538 */
static __forceinline char *motor_animation_validate_animation_manager_get(long object_index)
{
    unit_datum *object = (unit_datum *)object_get(object_index);
    return (char *)motor_animation_manager_get(object);
}

static __forceinline bool motor_animation_validate_animation_test_mode_and_impulse(
    long object_index, long mode, long weapon_class, long weapon_type, long impulse)
{
    c_animation_manager *manager = (c_animation_manager *)motor_animation_validate_animation_manager_get(object_index);
    if (mode == _string_id_global__current) {
        mode = manager->m_goal_settings.mode;
        if (mode == NONE)
            mode = _string_id_global__combat;
    } else if (mode == _string_id_global__default) {
        mode = _string_id_global__combat;
    }
    if (weapon_class == _string_id_global__current)
        weapon_class = manager->m_goal_settings.weapon_class;
    if (weapon_type == _string_id_global__current)
        weapon_type = manager->m_goal_settings.weapon_type;
    c_animation_id animation_id = ((const c_model_animation_graph *)tag_get('jmad', manager->m_graph_tag_index))
                                      ->find_overlay(mode, weapon_class, weapon_type, impulse, 0, 0, 0);
    return animation_id.m_index >= 0;
}

static __forceinline bool motor_animation_validate_animation_test_mode_and_state(long object_index, long mode, long weapon_class, long weapon_type, long state)
{
    c_animation_manager *manager = (c_animation_manager *)motor_animation_validate_animation_manager_get(object_index);
    return ((const c_animation_manager *)manager)->find_goal(mode, weapon_class, weapon_type, state, 0);
}

// @address 0x36b410 ?motor_animation_validate_animation@@YA_NJJJPA_N@Z
bool motor_animation_validate_animation(long mover_index, long mode_name, long state_name, bool *combat_state_only)
{
    bool valid = false;
    if (combat_state_only)
        *combat_state_only = false;
    if (motor_animation_test_mode_and_impulse(mover_index, mode_name, _string_id_global__current, _string_id_global__current, state_name)) {
        valid = true;
    } else if (motor_animation_validate_animation_test_mode_and_state(mover_index, mode_name, _string_id_global__current, _string_id_global__current, state_name)) {
        valid = true;
    } else if (combat_state_only) {
        if (motor_animation_validate_animation_test_mode_and_impulse(mover_index, _string_id_global__combat, _string_id_global__current, _string_id_global__current, state_name)) {
            valid = true;
            *combat_state_only = true;
        } else if (motor_animation_validate_animation_test_mode_and_state(mover_index, _string_id_global__combat, _string_id_global__current, _string_id_global__current, state_name)) {
            valid = true;
            *combat_state_only = true;
        }
    }
    return valid;
}

// @address 0x36b588 motor_interrupability
// match: 0x36b588: pointer __restrict qualifier prevents alias reload
extern "C" void motor_interrupability(unsigned int mover_index, bool *__restrict weapon_interruptible, bool *__restrict animation_interruptible)
{
      *weapon_interruptible = false;
    *animation_interruptible = false;
    s_object_header *header = object_header_get(mover_index);
    if (((1 << header->object_type) & _object_mask_unit) == 0)
        return;
    unit_datum *unit = (unit_datum *)header->datum;
    if (unit->unit.player_index == NONE)
        return;
    if (unit->unit.current_weapon_index != -1) {
        long weapon_index = unit->unit.weapon_object_indices[unit->unit.current_weapon_index];
        if (weapon_index != -1)
            *weapon_interruptible = ((weapon_datum *)object_header_get(weapon_index)->datum)->state_timer <= 0;
    }
    if (unit->unit.desired_weapon_index != -1) {
        long weapon_index = unit->unit.weapon_object_indices[unit->unit.desired_weapon_index];
        if (weapon_index != -1) {
            bool empty = ((weapon_datum *)object_header_get(weapon_index)->datum)->state_timer <= 0;
            if (!empty)
                *weapon_interruptible = false;
        }
    }
    *animation_interruptible = true;
}

/* 0x3557a8 */
bool motor_animation_task_busy(long mover_index, c_motor_task *task, e_motor_resource resource, bool weapon_interruptible, bool animation_interruptible)
{
    c_motor_task *data = (c_motor_task *)task;
    bool result = false;
    if (motor_task_valid(data) && !task->program_default()) {
        result = true;
        if (data->action >= 0 && data->action < k_action_count) {
            s_action_usage *usage = &g_action_usage_definitions[data->action];
            if ((usage->flags & FLAG(_action_usage_busy_bit)) == 0)
                result = false;
            else if ((usage->flags & FLAG(_action_usage_weapon_interrupts_bit)) != 0)
                result = !weapon_interruptible;
            if (result && animation_interruptible && weapon_interruptible) {
                if (motor_animation_resource_get_channel(mover_index, resource)->get_past_event_flags().test(_animation_frame_event_allow_interruption_bit))
                    result = false;
            }
        }
    }
    return result;
}

/* 0x3558d0 */
c_motor_task *motor_animation_get_resource_owner(long mover_index, e_motor_resource resource)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    s_motor_task_block *tasks = motor_animation_tasks_get(object);
    c_motor_task *result = 0;
    for (short index = 0; index < 4; index++) {
        c_motor_task *task = &tasks->tasks[index];
        if (motor_task_conflicts(task, (short)(1 << resource)) && motor_task_valid(task) && !motor_task_program_default(task))
            result = (c_motor_task *)task;
    }
    return result;
}

// @address 0x36b8a0 ?motor_animation_busy@@YA_NJ@Z
bool motor_animation_busy(long mover_index)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    s_motor_task_block *tasks = motor_animation_tasks_get(object);
    bool weapons_valid = false;
    bool current_empty = false;
    bool busy = false;
    motor_interrupability(mover_index, &current_empty, &weapons_valid);
    for (short task_index = 0; task_index < 4; task_index++) {
        busy = motor_animation_task_busy(mover_index, (c_motor_task *)&tasks->tasks[task_index],
            (e_motor_resource)task_index, current_empty, weapons_valid);
        if (busy)
            break;
    }
    return busy;
}

// @address 0x36b938 ?motor_task_interrupt@@YAXJFF@Z
void motor_task_interrupt(long mover_index, short resource_mask, short restrict_resource_mask)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    s_motor_task_block *tasks = motor_animation_tasks_get(object);
    for (short index = 0; index < 4; index++) {
        c_motor_task *task = (c_motor_task *)&tasks->tasks[index];
        if (task->valid()) {
            long task_resources = (short)task->m_resource_mask;
            if ((short)(resource_mask & task_resources) != 0) {
                if (restrict_resource_mask == 0 || (task_resources & ~restrict_resource_mask) == 0)
                    motor_system_interrupted(mover_index, task, true);
            }
        }
    }
}

// @address 0x36ba10 ?motor_animation_update_impulses_on_mode_change@@YAXJ@Z
void motor_animation_update_impulses_on_mode_change(long mover_index)
{
    s_object_header *header = object_header_get(mover_index);
    unit_datum *object = (unit_datum *)header->datum;
    c_animation_manager *target = (c_animation_manager *)object_get_block((char *)object);
    c_animation_channel *second_block = motor_animation_resource_get_channel(mover_index, _motor_resource_primary_impulse);
    c_animation_channel *third_block = 0;
    object_type_definition *definition = object_type_definitions[header->object_type];
    short count = 0;
    if (definition->animation_mixing_board_definition_index != -1) {
        c_mixing_board_definition *layout = &g_mixing_board_definition_list[definition->animation_mixing_board_definition_index];
        count = (short)layout->m_component_data[_mixing_board_animation_channel].count;
    }
    if (count > 1) {
        // match: 0x36ba10: volatile load preserves memory access order
        c_animation_manager *manager = (c_animation_manager *)((char *)object + const_cast<volatile short &>(object->object.animation.offset));
        third_block = manager->get_mixing_board_animation_channel(1);
    }
    c_animation_channel *first_block = motor_animation_resource_get_channel(mover_index, _motor_resource_overlay);
    if (second_block != 0 && !target->update_animation_channel_on_graph_change(second_block, _string_id_global__current, _string_id_global__current)) {
        c_motor_task *entry = &motor_animation_tasks_get((unit_datum *)object_get(mover_index))->tasks[2];
        if (entry != 0 && motor_task_valid(entry))
            motor_system_interrupted(mover_index, (c_motor_task *)entry, true);
    }
    if (first_block != 0 && !target->update_animation_channel_on_graph_change(first_block, _string_id_global__current, _string_id_global__current)) {
        c_motor_task *entry = &motor_animation_tasks_get((unit_datum *)object_get(mover_index))->tasks[1];
        if (entry != 0 && motor_task_valid(entry))
            motor_system_interrupted(mover_index, (c_motor_task *)entry, true);
    }
    if (third_block != 0) {
        long value = -1;
        if (((1 << object_header_get(mover_index)->object_type) & _object_mask_unit) != 0)
            value = motor_animation_unit_animation_get(object)->weapon_type;
        if (!target->update_animation_channel_on_graph_change(third_block, _string_id_global__dual, value)) {
            c_motor_task *entry = &motor_animation_tasks_get((unit_datum *)object_get(mover_index))->tasks[3];
            if (entry != 0 && motor_task_valid(entry))
                motor_system_interrupted(mover_index, (c_motor_task *)entry, true);
        }
    }
}


/* 0x355e10 */
bool motor_animation_set_mode_weapons_and_state(
    long mover_index, long new_seat, long new_weapon_class, long new_weapon_type, long new_state, float minimum_interpolation_time, long flags, long playback_flags, bool force_update)
{
    bool result = false;
    s_animation_state_change_settings settings;
    if (motor_animation_recommend_state_change_settings(mover_index, new_seat, new_weapon_class, new_weapon_type, new_state, minimum_interpolation_time, flags, playback_flags, force_update, &settings))
        result = motor_animation_execute_state_change_settings(mover_index, &settings, force_update);
    return result;
}

/* 0x355ec8 */
c_motor_task *motor_task_find_by_action(long mover_index, e_action action)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    s_motor_task_block *tasks = motor_animation_tasks_get(object);
    c_motor_task *result = 0;
    for (short index = 0; index < 4; index++) {
        c_motor_task *task = &tasks->tasks[index];
        if (motor_task_valid(task) && task->action == action) {
            result = (c_motor_task *)task;
            break;
        } else {
            continue;
        }
    }
    return result;
}




static __forceinline object_datum *motor_animation_fix_pill_unit_get(long object_index)
{
    return (object_datum *)object_header_get(object_index)->datum;
}
static __forceinline render_model_definition *motor_animation_fix_pill_render_model_get(long model_index)
{
    s_model_definition *model = (s_model_definition *)tag_get('hlmt', model_index);
    render_model_definition *result = 0;
    if (model->render_model_index != NONE)
        result = (render_model_definition *)tag_get('mode', model->render_model_index);
    return result;
}
static __forceinline void *motor_animation_fix_pill_block_element_get(const long *block, long index, long size)
{
#ifdef HALO3_64BIT
    // tag blocks keep their 12-byte on-disk layout: the address is a 32-bit slot at offset 4
    return (char *)((const s_tag_block *)block)->address + index * size;
#else
    return (char *)((void **)block)[1] + index * size;
#endif
}
static __forceinline real_matrix4x3 *motor_animation_fix_pill_node_matrix_get(long object_index, short node)
{
    object_datum *object = motor_animation_fix_pill_unit_get(object_index);
    return (real_matrix4x3 *)((char *)object + object->node_matrices.offset) + node;
}
static __forceinline real_orientation *motor_animation_fix_pill_orientation_get(
    const object_datum *object, const object_header_block_reference *reference, long size, long *count)
{
    *count = reference->size / size;
    return (real_orientation *)((char *)object + reference->offset);
}

/* 0x355f60 */
bool motor_animation_fix_pill(long unit_index, long mode_name, long state_name)
{
    object_datum *unit = motor_animation_fix_pill_unit_get(unit_index);
    real_matrix4x3 *root = motor_animation_fix_pill_node_matrix_get(unit_index, 0);
    _object_definition *definition = (_object_definition *)tag_get(
        'unit', unit->definition);
    render_model_definition *model = motor_animation_fix_pill_render_model_get(definition->model.index);
    render_model_node *node = (render_model_node *)motor_animation_fix_pill_block_element_get(
        &model->nodes.count, 0, sizeof(render_model_node));
    real_matrix4x3 original_inverse;
    memcpy(&original_inverse, &node->default_inverse_matrix, sizeof(real_matrix4x3));
    real_point3d original_translation = node->default_translation;
    real_quaternion original_rotation = node->default_rotation;
    real_matrix4x3 *current = motor_animation_fix_pill_node_matrix_get(unit_index, 0);
    real_point3d position = current->position;
    position.z -= original_translation.z;
    real_matrix4x3 transformed;
    matrix4x3_multiply(current, &original_inverse, &transformed);
    real_vector3d forward = transformed.forward;
    forward.k = 0.0f;
    if (normalize3d(&forward) == 0.0f)
        forward = k_real_math_identity_matrix_storage.forward;
    object_set_position_direct(unit_index, &position, &forward, &k_real_math_identity_matrix_storage.up, 0, false);
    if (mode_name != NONE && state_name != NONE)
        motor_animation_set_mode_weapons_and_state(unit_index, mode_name, _string_id_global__current, _string_id_global__current, state_name, 0.0f, FLAG(_allow_default_state), k_animation_playback_once_flags, false);
    long count;
    real_orientation *original = motor_animation_fix_pill_orientation_get(
        unit, &unit->original_node_orientations, sizeof(real_orientation), &count);
    original[0].translation = original_translation;
    original[0].rotation = original_rotation;
    object_compute_node_matrices(unit_index);
    return true;
}

/* 0x356178 */
long motor_animation_default_ground_mode(long mover_index)
{
    long result = _string_id_global__combat;
    if (motor_animation_test_mode(mover_index, _string_id_global__armored)) {
        object_datum *object = (object_datum *)object_header_get(mover_index)->datum;
        if (object->shield_vitality > 0.0f)
            result = _string_id_global__armored;
    }
    return result;
}

// match: noalias declaration preserves caller live registers




static __forceinline biped_datum *motor_animation_posture_object_get(long object_index)
{
    return (biped_datum *)object_header_get(object_index)->datum;
}
static __forceinline real_orientation *motor_animation_posture_orientations_get(const biped_datum *object)
{
    return (real_orientation *)((char *)object + object->object.original_node_orientations.offset);
}
static __forceinline void motor_animation_posture_matrix_from_point_and_vectors(
    real_matrix4x3 *matrix, const real_point3d *position, const real_vector3d *forward)
{
    matrix4x3_rotation_from_vectors(matrix, forward, &k_real_math_identity_matrix_storage.up);
    matrix->position = *position;
}
static __forceinline void motor_animation_posture_matrix_rotation_to_quaternion(const real_matrix4x3 *matrix, real_quaternion *rotation)
{
    matrix3x3_rotation_to_quaternion(&matrix->rotation, rotation);
}
static __forceinline void motor_animation_posture_quaternion_inverse(real_quaternion *rotation)
{
    rotation->w *= -1.0f;
}


// @address 0x36c0d0 ?motor_animation_posture_exit_end@@YAXJJJJJ@Z
void motor_animation_posture_exit_end(long unit_index, long mode_name, long weapon_class, long weapon_type, long state_name)
{
    biped_datum *object = motor_animation_posture_object_get(unit_index);
    if (object->object.object_type != _object_type_biped || object->biped.physics.m_mode != c_character_physics_component::_mode_posture)
    {
        motor_animation_set_mode_weapons_and_state(unit_index, mode_name, weapon_class, weapon_type, state_name, 0.0f, FLAG(_allow_default_state), k_animation_playback_once_flags, false);
        if (!object->object.m_physics_flags.test(_object_connected_to_physics_bit))
            object_reconnect_to_physics(unit_index);
        return;
    }
    real_matrix4x3 matrix_a;
    object_get_world_matrix(unit_index, &matrix_a);
    biped_datum *node_object = motor_animation_posture_object_get(unit_index);
    real_matrix4x3 matrix_b;
    short node_offset = node_object->object.node_matrices.offset;
    memcpy(&matrix_b, (char *)node_object + node_offset, sizeof(matrix_b));
    real_matrix4x3 matrix_c;
    real_matrix4x3 inverse;
    union { real_point3d point; real_quaternion quat; } local_point;
    if (unit_animation_build_root_matrix_by_seat_and_state(unit_index, mode_name, state_name, false, 3, &matrix_c))
    {
        matrix4x3_inverse(&matrix_c, &inverse);
        matrix4x3_multiply(&matrix_b, &inverse, &matrix_c);
        real_vector3d forward_vec;
        forward_vec = matrix_c.forward;
        forward_vec.k = 0.0f;
        if (state_name == _string_id_global__airborne_dead)
        {
            _object_definition *object_def =
                (_object_definition *)tag_get('obje', object->object.definition_index);
            s_model_definition *model_def =
                (s_model_definition *)tag_get('hlmt', object_def->model.index);
            long render_index = model_def->render_model_index;
            void *render_def = 0;
            if (render_index != -1)
                render_def = tag_get('mode', render_index);
            local_point.point = matrix_b.position;
            local_point.point.z = matrix_b.position.z - ((render_model_node *)((render_model_definition *)render_def)->nodes.address)->default_translation.z;
            matrix4x3_from_point_and_nonaxial_vectors_using_up(&matrix_a, &local_point.point, &forward_vec, &k_real_math_identity_matrix_storage.up);
            object_set_position_direct(unit_index, &matrix_a.position, &matrix_a.forward, &matrix_a.up, 0, false);
        }
        else if (normalize3d(&forward_vec) > 0.0f)
            object_set_position_direct(unit_index, 0, &forward_vec, &k_real_math_identity_matrix_storage.up, 0, false);
    }
    if (state_name == _string_id_global__airborne_dead)
    {
        biped_enter_dead_physics(unit_index);
        object_set_position_direct(unit_index, &matrix_a.position, &matrix_a.forward, &matrix_a.up, 0, false);
        biped_pill_clear_obstacle(unit_index, -1);
    }
    else
        biped_enter_default_physics(unit_index);
    motor_animation_set_mode_weapons_and_state(unit_index, mode_name, weapon_class, weapon_type, state_name, 0.0f, FLAG(_allow_default_state), k_animation_playback_once_flags, false);
    real_orientation *orientations = motor_animation_posture_orientations_get(object);
    object_get_world_matrix(unit_index, &inverse);
    matrix4x3_inverse(&inverse, &matrix_c);
    matrix4x3_multiply(&matrix_c, &matrix_b, &matrix_a);
    motor_animation_posture_matrix_rotation_to_quaternion(&matrix_a, &local_point.quat);
    orientations->rotation = local_point.quat;
    orientations->translation = matrix_a.position;
    object_compute_node_matrices(unit_index);
}

// @address 0x36c400 motor_animation_set_posture
extern "C" bool motor_animation_set_posture(
    long unit_index, long state_entry_name, long mode_name, bool use_posture_physics, const real_point3d *position, const real_vector3d *alignment, bool *immediate_ref)
{
    bool result = false;
    biped_datum *object = motor_animation_posture_object_get(unit_index);
    if (immediate_ref)
        *immediate_ref = false;
#if defined(_XBOX) && !defined(__clang__)
    result = motor_animation_set_mode_weapons_and_state(unit_index, mode_name, _string_id_global__current, _string_id_global__current, state_entry_name, literal_0_1f[0], 0, 29, false);
    if (!result) {
        result = motor_animation_set_mode_weapons_and_state(unit_index, mode_name, _string_id_global__current, _string_id_global__current, _string_id_global__idle, literal_0_1f[0], 0, 31, false);
        if (result)
            *immediate_ref = true;
    }
#else
    result = motor_animation_set_mode_weapons_and_state(unit_index, mode_name, _string_id_global__current, _string_id_global__current, state_entry_name, 0.1f, 0, k_animation_playback_once_flags, false);
    if (!result) {
        result = motor_animation_set_mode_weapons_and_state(unit_index, mode_name, _string_id_global__current, _string_id_global__current, _string_id_global__idle, 0.1f, 0, k_animation_playback_looping_flags, false);
        if (result)
            *immediate_ref = true;
    }
#endif
    if (result && use_posture_physics && object->object.object_type == _object_type_biped) {
        if (object->object.parent_object_index != NONE)
            object_detach(unit_index);
        real_matrix4x3 original;
        ::object_get_world_matrix(unit_index, &original);
        biped_enter_posture_physics(unit_index, position, alignment);
        real_orientation *orientations = motor_animation_posture_orientations_get(object);
        real_matrix4x3 posture;
        motor_animation_posture_matrix_from_point_and_vectors(&posture, position, alignment);
        real_point3d new_position;
        matrix4x3_transform_point(&original, &orientations[0].translation, &new_position);
        matrix4x3_inverse_transform_point(&posture, &new_position, &new_position);
        real_quaternion original_rotation, posture_rotation, new_rotation;
        motor_animation_posture_matrix_rotation_to_quaternion(&original, &original_rotation);
        motor_animation_posture_matrix_rotation_to_quaternion(&posture, &posture_rotation);
        motor_animation_posture_quaternion_inverse(&posture_rotation);
        quaternions_multiply(&original_rotation, &orientations[0].rotation, &new_rotation);
        quaternions_multiply(&posture_rotation, &new_rotation, &new_rotation);
        orientations[0].translation = new_position;
        orientations[0].rotation = new_rotation;
        object_compute_node_matrices(unit_index);
    }
    return result;
}

/* 0x356738 */
c_motor_task *motor_task_set_posture(long mover_index, e_motor_task task_type, e_action action_type, long state_name, long mode_name, bool use_posture_physics,
    const real_point3d *position, const real_vector3d *alignment, short resource_mask, bool force, bool *immediate_ref)
{
    c_motor_task *result = 0;
    if (immediate_ref)
        *immediate_ref = false;
    resource_mask |= _motor_resource_mask_state;
    if (force || motor_task_allow(mover_index, action_type, resource_mask)) {
        bool interrupt = false;
        if (motor_animation_set_posture(mover_index, state_name, mode_name, use_posture_physics, position, alignment, &interrupt)) {
            if (!interrupt)
                result = motor_task_new(mover_index, _motor_resource_state, _motor_resource_mask_state, resource_mask, task_type, action_type);
            if (immediate_ref)
                *immediate_ref = interrupt;
        }
    }
    return result;
}


/* 0x356e80 */
void motor_animation_unit_entry_finished(long unit_index, long)
{
    unit_datum *unit = (unit_datum *)object_header_get(unit_index)->datum;
    if (unit->object.parent_object_index == NONE)
        return;
    if (unit->unit.parent_seat_index == NONE)
        return;
    unit_datum *parent = (unit_datum *)object_header_get(unit->object.parent_object_index)->datum;
    unit_definition *definition = (unit_definition *)tag_get('unit', parent->object.definition_index);
    unit_seat *seat = &definition->seats[unit->unit.parent_seat_index];
    ::object_set_hidden(unit_index, (seat->flags & FLAG(_unit_seat_is_invisible_bit)) != 0);
    if ((bool)(_rotl(seat->flags, 32 - _unit_seat_is_invisible_under_major_damage_bit) & 1) && seat->invisible_seat_runtime_region_index != NONE) {
        bool hidden = false;
        int region_count;
        int unknown_out[2];
        object_region_information *regions;
        ::object_get_region_information(unit->object.parent_object_index, (long *)(&region_count), (char **)(unknown_out), (char **)(0),
            &regions);
        if (seat->invisible_seat_runtime_region_index < region_count) {
            object_region_information *region = &regions[seat->invisible_seat_runtime_region_index];
            hidden = region->region_state < _model_state_major_damage;
        }
        ::object_set_hidden(unit_index, hidden);
    }
    if (!(bool)(_rotl(parent->unit.unit_flags, 32 - _unit_doesnt_auto_openclose) & 1))
        ::unit_seat_try_closing(unit->object.parent_object_index, unit->unit.parent_seat_index, false, false, false);
}

// match: 0x36c708: the inline clear boundary and alignment cast preserve the 128-byte request storage.
static __forceinline void motor_animation_clear_action_request(action_request *request)
{
    memset((__int64 *)request, 0, sizeof(*request));
}


static __forceinline biped_datum *motor_enter_seat_object_get(long object_index)
{
    return (biped_datum *)object_header_get(object_index)->datum;
}
static __forceinline long motor_enter_seat_object_get_type(long object_index)
{
    return object_header_get(object_index)->object_type;
}
static __forceinline c_character_physics_component::e_mode motor_enter_seat_mover_get_physics_mode(long object_index)
{
    biped_datum *object = motor_enter_seat_object_get(object_index);
    c_character_physics_component::e_mode mode = c_character_physics_component::_mode_none;
    if (object->object.object_type == _object_type_biped)
        mode = object->biped.physics.get_mode();
    return mode;
}
static __forceinline long motor_enter_seat_unit_inventory_get_weapon(long unit_index, short inventory_index)
{
    biped_datum *unit = motor_enter_seat_object_get(unit_index);
    long weapon_index = NONE;
    if (inventory_index != NONE)
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
    return weapon_index;
}
static __forceinline const weapon_definition *motor_enter_seat_weapon_definition_get(long weapon_index)
{
    biped_datum *weapon = motor_enter_seat_object_get(weapon_index);
    return (const weapon_definition *)tag_get('weap', weapon->object.definition_index);
}
static __forceinline bool motor_enter_seat_weapon_is_support_weapon(long weapon_index)
{
    return (motor_enter_seat_weapon_definition_get(weapon_index)->flags & (1 << _weapon_support_bit)) != 0;
}
static __forceinline bool motor_enter_seat_weapon_must_be_readied(long weapon_index)
{
    return (motor_enter_seat_weapon_definition_get(weapon_index)->flags & (1 << _weapon_must_be_readied_bit)) != 0;
}
static __forceinline void motor_enter_seat_object_reset_interpolation(long object_index)
{
    biped_datum *object = motor_enter_seat_object_get(object_index);
    c_animation_manager *animation = (c_animation_manager *)((char *)object + object->object.animation.offset);
    animation->m_animation_node_interpolator.m_seconds_elapsed = 0.0f;
    animation->m_animation_node_interpolator.m_flags = 0;
    animation->m_animation_node_interpolator.m_seconds_total = 0.0f;
    object_wake(object_index);
}
static __forceinline void motor_enter_seat_unit_reset_seat_acceleration_data(long unit_index)
{
    biped_datum *unit = motor_enter_seat_object_get(unit_index);
    unit->unit.m_unit_flags.set(_unit_acceleration_clear_bit, true);
    unit->unit.seat_acceleration = *global_zero_vector3d;
}

// @address 0x36c708 ?motor_task_enter_seat_internal@@YA_NJJF_NJPA_N0@Z
bool motor_task_enter_seat_internal(long unit_index, long parent_unit_index, short seat_index, bool immediate, long action_type,
    bool *out_entered_immediate, bool force_entry)
{
    bool finished = false;
    bool result = false;
    if (force_entry || unit_can_enter_seat(unit_index, parent_unit_index, seat_index, NULL, NULL, NULL)) {
        biped_datum *unit = motor_enter_seat_object_get(unit_index);
        if (unit->object.parent_object_index == NONE) {
            if (motor_enter_seat_mover_get_physics_mode(unit_index) == c_character_physics_component::_mode_posture)
                motor_animation_posture_exit_end(unit_index, motor_animation_default_ground_mode(unit_index), _string_id_global__current, _string_id_global__current, _string_id_global__idle);
            if (((1 << motor_enter_seat_object_get_type(unit_index)) & _object_mask_biped) != 0 && motor_enter_seat_object_get(unit_index)->biped.physics.is_sentinel_mode())
                biped_enter_default_physics(unit_index);
            motor_task_interrupt(unit_index, _motor_resource_mask_all, 0);
            long entrance_animation = NONE;
            if (!immediate)
                entrance_animation = unit_get_best_seat_entrance_animation(unit_index, parent_unit_index, seat_index, NULL, NULL);
            bool unit_is_vehicle = ((1 << motor_enter_seat_object_get_type(unit_index)) & _object_mask_vehicle) != 0;
            biped_datum *parent = motor_enter_seat_object_get(parent_unit_index);
            unit_definition *definition =
                (unit_definition *)tag_get('unit', parent->object.definition_index);
            unit_seat *seat = &definition->seats[(long)seat_index];
            action_submit(unit_index, _action_secondary_weapon_drop);
            biped_datum *object = motor_enter_seat_object_get(unit_index);
            real_matrix4x3 *node_matrix = (real_matrix4x3 *)((char *)object + object->object.node_matrices.offset);
            object_marker markers;
            internal_object_get_markers_by_string_id(parent_unit_index, seat->marker, &markers, 1, false);
            real_matrix4x3 inverse;
            matrix4x3_inverse(&markers.matrix, &inverse);
            real_matrix4x3 multiplied;
            matrix4x3_multiply(&inverse, node_matrix, &multiplied);
            object_attach_to_marker(parent_unit_index, seat->marker, unit_index, _string_id_empty_string);
            unit->unit.parent_seat_index = seat_index;
            simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_parent_vehicle_bit));
            unit_update_driver_and_gunner(parent_unit_index);
            if (!unit_is_vehicle) {
                action_submit(unit_index, _action_secondary_weapon_drop);
                long weapon_index = motor_enter_seat_unit_inventory_get_weapon(unit_index, motor_enter_seat_object_get(unit_index)->unit.current_weapon_index);
                if (weapon_index != NONE) {
                    bool is_support_weapon = motor_enter_seat_weapon_is_support_weapon(weapon_index);
                    if (is_support_weapon || !unit_can_use_weapon_in_seat(unit_index, NONE, weapon_index)) {
                        if (is_support_weapon || motor_enter_seat_weapon_must_be_readied(weapon_index)) {
                            action_request request;
                            motor_animation_clear_action_request(&request);
                            request.type = _action_primary_weapon_drop;
                            request.weapon_drop.dont_ready_next_weapon = true;
                            action_submit(unit_index, &request);
                        } else {
                            unit_action_weapon_put_away_end(unit_index, true);
                        }
                        weapon_index = NONE;
                    }
                }
                if (weapon_index == NONE || seat->test_flag(_unit_seat_prevents_stowing_bit)) {
                    long hidden_weapon_index = unit->unit.hidden_weapon_index;
                    for (long i = 0; i < 4; i++) {
                        if (i != hidden_weapon_index) {
                            long item_index = unit->unit.weapon_object_indices[i];
                            if (item_index != NONE && ((item_datum *)motor_enter_seat_object_get(item_index))->inventory_state == _item_inventory_state_stowed)
                                item_hide_inventory(item_index);
                        }
                    }
                }
                if (weapon_index == NONE)
                    unit_action_weapon_set_unarmed_animation(unit_index, true);
                long mode = seat->label;
                long entrance_state = entrance_animation != NONE ? entrance_animation : _string_id_global__idle;
                motor_animation_set_mode_weapons_and_state(unit_index, mode, _string_id_global__current, _string_id_global__current, entrance_state, 0.0f, FLAG(_allow_default_state), k_animation_playback_once_flags, false);
            }
            s_motor_enter_seat_node_orientations *orientations =
                (s_motor_enter_seat_node_orientations *)((char *)unit + unit->object.original_node_orientations.offset);
            real_quaternion rotation;
            matrix3x3_rotation_to_quaternion(&multiplied.rotation, &rotation);
            orientations->position = multiplied.position;
            orientations->rotation = rotation;
            if (entrance_animation == NONE) {
                motor_enter_seat_object_reset_interpolation(unit_index);
                motor_enter_seat_unit_reset_seat_acceleration_data(unit_index);
                finished = true;
            }
            object_compute_node_matrices(unit_index);
            game_engine_unit_entered_vehicle(unit_index, parent_unit_index);
            unit_unzoom(unit_index, false);
            motor_enter_seat_unit_reset_seat_acceleration_data(unit_index);
            unit->unit.impulse_vehicle_from_seat_ticks = 0;
            if (unit->unit.actor_index != NONE)
                actor_handle_seat_entry(unit->unit.actor_index, unit->object.parent_object_index, unit->unit.parent_seat_index);
            if (unit->unit.player_index != NONE)
                ai_player_handle_seat_entry(unit->unit.player_index, unit->object.parent_object_index, unit->unit.parent_seat_index);
            if (unit->unit.player_index != NONE && seat->test_flag(_unit_seat_is_driver_bit))
                player_set_facing(unit->unit.player_index, &parent->unit.facing_vector);
            result = true;
            if (force_entry) {
                long occupant = unit_seat_get_occupant(parent_unit_index, seat_index);
                if (occupant != unit_index && occupant != NONE) {
                    action_request request;
                    motor_animation_clear_action_request(&request);
                    request.type = _action_vehicle_ejection;
                    request.vehicle_ejection.kill = false;
                    request.vehicle_ejection.immediate = true;
                    result = action_submit(occupant, &request);
                }
            }
            if (result && !parent->unit.m_unit_flags.test(_unit_doesnt_auto_openclose))
                unit_seat_try_closing(unit->object.parent_object_index, unit->unit.parent_seat_index, false, false, true);
        }
    }
    if (out_entered_immediate != NULL)
        *out_entered_immediate = finished;
    return result;
}

/* 0x357718 */
c_motor_task *motor_task_set_mode_and_state(long mover_index, e_motor_task task_type, e_action action_type, long new_mode, long new_state, float minimum_interpolation_time,
    short resource_mask, long flags, long playback_flags, bool force)
{
    c_motor_task *result = 0;
    s_animation_state_change_settings settings;
    if (motor_animation_recommend_state_change_settings(mover_index, new_mode, _string_id_global__current, _string_id_global__current, new_state, minimum_interpolation_time, flags, playback_flags, force, &settings))
        result = motor_task_execute_state_change_settings(mover_index, task_type, action_type, &settings, resource_mask, force);
    return result;
}


typedef s_unit_animation_storage s_motor_animation_start_weapons;
static __forceinline bool motor_animation_start_allows_interpolation_in(const c_channel_base *channel)
{
    bool result = true;
    if (channel->valid()) {
        const c_model_animation *animation = 0;
        if (channel->m_animation_id.m_index >= 0)
            animation = ((const c_model_animation_graph *)tag_get('jmad', channel->m_graph_index))->get_animation(channel->m_animation_id);
        result = (animation->playback_flags & FLAG(_disable_interpolation_in)) == 0;
    }
    return result;
}

static __forceinline bool motor_animation_start_unit_has_weapons(long object_index)
{
    bool result = false;
    unit_datum *object = (unit_datum *)(unit_datum *)object_get(object_index);
    if (object->unit.current_weapon_index != NONE && object->unit.desired_weapon_index != NONE)
        result = true;
    return result;
}

static __forceinline unsigned long motor_animation_start_playback_flags(long object_index, long weapon_class, e_unit_weapon_config unit_weapon_config)
{
    unsigned long flags = k_motor_animation_start_default_flags;
    if (weapon_class == _string_id_global__dual || (weapon_class == _string_id_global__current && motor_animation_start_unit_has_weapons(object_index))) {
        if (unit_weapon_config == k_unit_animation_dual_weapon_only || unit_weapon_config == k_unit_animation_secondary_weapon_only)
            flags |= k_motor_animation_start_flag_dual;
        else
            flags |= k_motor_animation_start_flag_single;
    }
    return flags;
}

/* 0x3577d8 */
c_motor_task *motor_task_start_animation(long mover_index, e_motor_task task_type, e_action action_type, long animation_name, long mode_name,
    e_unit_weapon_config unit_weapon_config, short reserve_resource_mask, float interpolation_time, bool force)
{
    unit_datum *object = (unit_datum *)(unit_datum *)object_get(mover_index);
    c_animation_manager *manager = (c_animation_manager *)((char *)object + object->object.animation.offset);
    c_animation_manager *block = (c_animation_manager *)manager;
    long weapon_class = _string_id_global__current;
    long weapon_type = _string_id_global__current;
    c_motor_task *result = 0;
    short retained_resources = 0;
    e_motor_resource resource = (e_motor_resource)((unit_weapon_config == k_unit_animation_secondary_weapon_only) + 2);
    c_animation_channel *channel = motor_animation_resource_get_channel(mover_index, resource);
    if ((1 << object_header_get(mover_index)->object_type & _object_mask_unit) != 0) {
        s_motor_animation_start_weapons *weapons = (s_motor_animation_start_weapons *)((char *)object + object->unit.animation_storage.offset);
        if (unit_weapon_config == k_unit_animation_dual_weapon_only || unit_weapon_config == k_unit_animation_secondary_weapon_only) {
            weapon_class = _string_id_global__dual;
            weapon_type = weapons->weapon_type;
        } else if (unit_weapon_config == k_unit_animation_primary_weapon_only && block->m_goal_settings.weapon_class == _string_id_global__dual) {
            weapon_class = weapons->weapon_class;
            weapon_type = _string_id_global__current;
        }
    }
    bool can_interpolate_out = channel->animation_allows_interpolation_out();
    if (mode_name != NONE && mode_name != _string_id_global__current && mode_name != block->m_goal_settings.mode)
        retained_resources = (short)(retained_resources | 1);
    else
        mode_name = _string_id_global__current;
    if ((force || motor_task_allow(mover_index, action_type, (short)(reserve_resource_mask | retained_resources | (1 << resource)))) &&
        motor_animation_test_mode_and_impulse(mover_index, mode_name, weapon_class, weapon_type, animation_name))
    {
        short started_resources = 0;
        if (mode_name != _string_id_global__current) {
            motor_animation_set_mode_weapons_and_state(mover_index, mode_name, _string_id_global__current, _string_id_global__current, _string_id_global__current, 0.0f, 0, k_motor_animation_start_default_flags, false);
            motor_task_interrupt(mover_index, _motor_resource_mask_state, 0);
        }
        if (manager->setup_animation_channel_by_parallel_impulse(channel, weapon_class, weapon_type, animation_name,
                motor_animation_start_playback_flags(mover_index, weapon_class, unit_weapon_config)))
        {
            if (interpolation_time > 0.0f && can_interpolate_out && motor_animation_start_allows_interpolation_in(channel))
                object_start_interpolation(mover_index, interpolation_time);
            started_resources = (short)(started_resources | 1 << resource);
        }
        if (started_resources != 0)
            result = motor_task_new(mover_index, resource, started_resources, started_resources | reserve_resource_mask, task_type, action_type);
    }
    if (result == 0) {
        short resources = (short)(reserve_resource_mask | 1);
        if ((force || motor_task_allow(mover_index, action_type, resources)) &&
            motor_animation_set_mode_weapons_and_state(
                mover_index, mode_name, _string_id_global__current, _string_id_global__current, animation_name, interpolation_time, 0, k_motor_animation_start_default_flags, false))
            result = motor_task_new(mover_index, _motor_resource_state, _motor_resource_mask_state, resources, task_type, action_type);
    }
    return result;
}


static __forceinline void motor_animation_system_event(long object_index, c_motor_task *task, e_motor_event event)
{
    if (task != 0 && task->valid()) {
        c_motor_program_definition *program = g_program_definition[task->program];
        s_motor_task_definition *definition = program->find_task_definition(task->task);
        if (definition != 0 && definition->motor_event != 0)
            definition->motor_event(object_index, task, event);
    }
}



/* 0x357bb0 */
bool motor_task_recursive_start_animation(long mover_index, e_motor_task task_type, e_action action_type, long state_name, bool force)
{
    bool result = false;
    object_datum *object = (object_datum *)object_header_get(mover_index)->datum;
    c_animation_manager *block = (c_animation_manager *)((char *)object + object->animation.offset);
    if (block->m_goal_settings.state != state_name &&
        motor_task_start_animation(mover_index, task_type, action_type, state_name, _string_id_global__current, k_unit_animation_current_weapon_config, 0, 0.0f, force) != 0)
    {
        result = true;
        long child_index = object->first_child_object_index;
        while (child_index != NONE) {
            s_object_header *child_header = object_header_get(child_index);
            object_datum *child = (object_datum *)child_header->datum;
            if ((bool)(_rotl(child->flags, 32 - _object_created_with_parent_bit) & 1) && ((result << child_header->object_type) & _object_mask_mover) != 0)
                motor_task_recursive_start_animation(child_index, task_type, action_type, state_name, force);
            child_index = child->next_object_index;
        }
    }
    return result;
}

/* 0x357ca0 */
c_motor_task *motor_task_set_ping(long mover_index, e_motor_task task_type, e_action action_type, e_motor_resource motor_resource, long state_name,
    long mode_name, long damage_impulse_name, short damage_direction, short damage_part, short *actual_direction, short *actual_part)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    c_animation_manager *manager = motor_animation_manager_get(object);
    c_motor_task *result = 0;
    short resources = _motor_resource_state;
    short interruptions = 0;
    if (motor_task_allow(mover_index, action_type, (short)(1 << motor_resource))) {
        bool played = false;
        if (state_name != NONE && mode_name != NONE) {
            long change_flags = 2;
            if (damage_impulse_name != NONE)
                change_flags |= (FLAG(_animation_not_required) | FLAG(_do_not_play_animation));
            if (motor_animation_set_mode_weapons_and_state(mover_index, mode_name, _string_id_global__current, _string_id_global__current, state_name, 0.0f, change_flags, k_animation_playback_once_flags, false)) {
                resources = _motor_resource_mask_all;
                interruptions |= 1;
                played = true;
            }
        }
        c_animation_channel *channel = motor_animation_resource_get_channel(mover_index, motor_resource);
        if (((c_animation_manager *)manager)
                ->setup_animation_channel_by_death_or_damage(
                    channel, _string_id_global__current, damage_impulse_name, damage_direction, damage_part, actual_direction, actual_part))
        {
            if (((1 << object_header_get(mover_index)->object_type) & _object_mask_unit) && motor_resource == _motor_resource_overlay)
                motor_animation_unit_animation_get(object)->flag_bits.set(_unit_animation_playing_soft_ping, true);
            resources |= (1 << motor_resource);
            interruptions |= (1 << motor_resource);
            played = true;
        }
        if (played)
            result = motor_task_new(mover_index, motor_resource, interruptions, resources, _motor_task_ping, action_type);
    }
    return result;
}

/* 0x358270 */
c_motor_task *motor_task_execute_state_change_settings(long mover_index, e_motor_task task_type, e_action action_type,
    const s_animation_state_change_settings *state_change_settings, short resource_mask, bool force)
{
    c_motor_task *result = 0;
    if ((force || motor_task_allow(mover_index, action_type, resource_mask)) &&
        motor_animation_execute_state_change_settings(mover_index, state_change_settings, force))
    {
        result = motor_task_new(mover_index, _motor_resource_state, _motor_resource_mask_state, resource_mask, task_type, action_type);
        if (result != 0 && task_type == _motor_task_default)
            motor_animation_system_event(mover_index, result, _motor_event_started_animation);
    }
    return result;
}


// @address 0xed1f8 motor_task_start_custom_animation
extern "C" c_motor_task *motor_task_start_custom_animation(long mover_index, e_motor_task task_type, e_action action_type,
    long animation_graph_index, long animation_name, bool enable_looping, bool hold_on_last_frame)
{
    c_motor_task *result = 0;
    unit_datum *object = (unit_datum *)object_header_get(mover_index)->datum;
    if ((unsigned short)object->object.animation.offset != 0xffff
        && ((1 << object_header_get(mover_index)->object_type) & _object_mask_unit) != 0
        && motor_task_allow(mover_index, action_type, _motor_resource_mask_all)) {
        const c_model_animation_graph *definition = (const c_model_animation_graph *)tag_get('jmad', animation_graph_index);
        if (definition != 0) {
            c_animation_id animation_id = definition->find_animation(animation_name);
            if (animation_id.m_index >= 0) {
                bool custom_set = false;
                short manager_offset = object->object.animation.offset;
                short unit_offset = object->unit.animation_storage.offset;
                long unit_byte_offset = unit_offset;
                c_animation_manager *manager = (c_animation_manager *)((char *)object + manager_offset);
                const _object_definition *object_definition = (const _object_definition *) tag_get('obje', object->object.definition_index);
                if (manager->m_graph_tag_index == animation_graph_index
                    || manager->reset_graph(animation_graph_index, object_definition->model.index, true)) {
                    c_animation_id manager_animation =
                        ((const c_model_animation_graph *)tag_get('jmad', manager->m_graph_tag_index))
                            ->find_animation(animation_name);
                    unit_animation_reset(mover_index);
                    long goal_flags = FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_custom_animation_bit);
                    if (enable_looping)
                        goal_flags |= FLAG(_animation_playback_loop_bit);
                    else
                        goal_flags &= ~FLAG(_animation_playback_loop_bit);
                    const c_model_animation *animation =
                        ((const c_model_animation_graph *)tag_get('jmad', manager->m_graph_tag_index))->get_animation(
                            manager_animation);
                    if (animation->animation_type == 0) {
                        custom_set = (manager)->set_custom_goal(manager_animation, goal_flags);
                        if (custom_set) {
                            if (!hold_on_last_frame)
                                *(unsigned short *)((char *)object + unit_byte_offset) |= FLAG(_unit_animation_reattach_after_custom_animation_bit);
                            else
                                *(unsigned short *)((char *)object + unit_byte_offset) &= ~FLAG(_unit_animation_reattach_after_custom_animation_bit);
                        }
                    }
                    unit_animation_locate_constant_overlay(mover_index);
                }
                if (custom_set) {
                    result = motor_task_new(mover_index, _motor_resource_state, 0, _motor_resource_mask_all, _motor_task_play_animation, action_type);
                    manager->m_flags &= ~FLAG(_animation_manager_pause_animation);
                }
            }
        }
    }
    return result;
}


static __forceinline void motor_animation13_locate_auxilary_animations(c_animation_manager *manager)
{
    if (manager->m_mixing_board_definition_index <= 2) {
        c_mixing_board_definition *system = (c_mixing_board_definition *)&g_mixing_board_definition_list[manager->m_mixing_board_definition_index];
        if (system != 0 && system->locate_auxilary_animations_function != 0)
            system->locate_auxilary_animations_function(manager->m_object_index);
    }
}

static __forceinline c_motor_program_definition *motor_animation13_program_definition_get(long *state)
{
    if (*state != NONE)
        return g_program_definition[*state];
    return 0;
}


// @address 0x36dd20 ?motor_animation_recommend_state_change_settings@@YA_NJJJJJMJJ_NPAUs_animation_state_change_settings@@@Z
bool motor_animation_recommend_state_change_settings(long mover_index, long new_seat, long new_weapon_class, long new_weapon_type, long new_state,
    float minimum_interpolation_time, long flags, long playback_flags, bool force_update, s_animation_state_change_settings *state_change_settings)
{
    unit_datum *object = (unit_datum *)object_header_get(mover_index)->datum;
    c_animation_manager *manager = (c_animation_manager *)((char *)object + object->object.animation.offset);
    long current_mode = manager->m_goal_settings.mode;
    long current_state = manager->m_goal_settings.state;
    bool result = false;
    if (((1 << object_header_get(mover_index)->object_type) & _object_mask_unit) != 0) {
        if (object->unit.player_index != NONE && !enable_player_transitions)
            flags |= FLAG(_disable_transitions);
    }
    if (new_seat == _string_id_global__current && new_state == _string_id_global__current && (playback_flags & FLAG(_animation_playback_allow_random_variation)) == 0 && !manager->state_channel_finished()) {
        result = true;
        manager->get_current_settings(state_change_settings);
        state_change_settings->interpolation_time = 0.0f;
    } else if (manager->recommend_state_change(new_seat, new_weapon_class, new_weapon_type, new_state, flags, playback_flags, state_change_settings)) {
        result = true;
        bool force_standard = !((current_mode == new_seat || new_seat == _string_id_global__current) && !force_update);
        state_change_settings->interpolation_time = unit_animation_compute_interpolation_time(false, force_standard, current_state, new_state, minimum_interpolation_time);
    }
    return result;
}

// @address 0x36de98 ?motor_animation_execute_state_change_settings@@YA_NJPBUs_animation_state_change_settings@@_N@Z
bool motor_animation_execute_state_change_settings(long mover_index, const s_animation_state_change_settings *state_change_settings, bool force_update)
{
    bool result = false;
    unit_datum *object = (unit_datum *)object_header_get(mover_index)->datum;
    c_animation_manager *manager = (c_animation_manager *)((char *)object + object->object.animation.offset);
    long old_mode = manager->m_goal_settings.mode;
    long old_state = manager->m_goal_settings.state;
    s_animation_state_change_settings current;
    current.flags.clear();
    manager->get_current_settings(&current);
    s_state_changes_requested changed;
    changed.goal_flags.clear();
    changed.transition_flags.clear();
    changed.state_flags.clear();
    bool same = state_change_settings->compare_settings(current, &changed);
    if (!force_update && same)
        result = true;
    else if (changed.goal_flags.is_empty() && changed.state_flags.get_unsafe() == 32) {
        manager->pause_state_channel(state_change_settings->state.m_flags.test(k_animation_channel_settings_paused));
        result = true;
    } else {
        long *motor = (long *)((char *)object + object->unit.motor_state.offset);
        c_motor_program_definition *program = motor_animation13_program_definition_get(motor);
        s_animation_state_change_settings desired;
        memcpy(&desired, state_change_settings, sizeof(desired));
        if (program == 0 || program->validate_state_change == 0 || program->validate_state_change(mover_index, &desired)) {
            result = manager->execute_state_change(&desired);
            if (result) {
                bool mode_changed = (old_mode != desired.goal.mode && desired.goal.mode != _string_id_global__current) || force_update;
                bool state_changed = (old_state != desired.goal.state && desired.goal.state != _string_id_global__current) || force_update;
                if (mode_changed) {
                    motor_animation_update_impulses_on_mode_change(mover_index);
                    if (((1 << object_header_get(mover_index)->object_type) & _object_mask_unit) != 0) {
                        unsigned short *unit_flags = (unsigned short *)((char *)object + object->unit.animation_storage.offset);
                        bool acceleration = animation_manager_current_mode_contains_acceleration_screen(manager);
                        if (acceleration)
                            *unit_flags |= FLAG(_unit_animation_showing_acceleration_bit);
                        else
                            *unit_flags &= ~FLAG(_unit_animation_showing_acceleration_bit);
                    }
                }
                if (mode_changed || state_changed) {
                    if (((1 << object_header_get(mover_index)->object_type) & _object_mask_unit) != 0)
                        motor_animation13_locate_auxilary_animations(manager);
                }
            }
        }
    }
    return result;
}

/* 0xdcd10 */
c_animation_channel_settings::c_animation_channel_settings()
{
    clear();
}

/* 0x357110 */



static __forceinline bool motor_animation_exit_test_bit(unsigned long flags, long bit)
{
    return ((flags >> bit) & 1) != 0;
}
static __forceinline real_vector3d *motor_animation_exit_add_vectors3d(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
    result->i = a->i + b->i;
    result->j = a->j + b->j;
    result->k = a->k + b->k;
    return result;
}
static __forceinline real_vector3d *motor_animation_exit_subtract_vectors3d(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
    result->i = a->i - b->i;
    result->j = a->j - b->j;
    result->k = a->k - b->k;
    return result;
}
static __forceinline unit_datum *motor_animation_exit_unit_get(long object_index)
{
    return (unit_datum *)object_header_get(object_index)->datum;
}

static __forceinline long motor_animation_exit_unit_inventory_get_weapon(long unit_index, short inventory_index)
{
    unit_datum *unit = motor_animation_exit_unit_get(unit_index);
    long weapon_index = NONE;
    if (inventory_index != NONE)
        weapon_index = unit->unit.weapon_object_indices[inventory_index];
    return weapon_index;
}

// @address 0x36cfe8 motor_animation_exit_seat_immediate_internal
extern "C" void motor_animation_exit_seat_immediate_internal(long unit_index, long exit_to_standing, long, long instant_weapon_ready, long *desired_program)
{
    unit_datum *unit = motor_animation_exit_unit_get(unit_index);
    bool vehicle = ((1 << unit->object.object_type) & _object_mask_vehicle) != 0;
    if (desired_program != NULL)
        *desired_program = -1;
    if (unit->object.parent_object_index == NONE || unit->unit.parent_seat_index == NONE)
        return;
    long parent_index = unit->object.parent_object_index;
    long seat_index = unit->unit.parent_seat_index;

    long desired_seat = NONE;
    long state = NONE;
    if (!vehicle) {
        desired_seat = unit_animation_get_desired_seat(unit_index, false, true);
        state = (unsigned char)exit_to_standing ? _string_id_global__idle : _string_id_global__airborne;
    }
    if (!motor_animation_exit_test_bit(motor_animation_exit_unit_get(parent_index)->unit.unit_flags, _unit_doesnt_auto_openclose))
        unit_seat_try_opening(parent_index, seat_index, false, false, true);
    unit->unit.last_vehicle_index = parent_index;
    unit->unit.game_time_at_last_vehicle_exit = game_time_globals->time;
    unit->unit.parent_seat_index = NONE;
    object_detach_immediate(unit_index);
    object_set_at_rest(unit_index, false);
    object_set_hidden(unit_index, false);

    real_vector3d linear_velocity;
    real_point3d center;
    real_vector3d early_mover_velocity;
    real_vector3d early_mover_angular_velocity;
    object_get_velocities(unit_index, &linear_velocity, NULL);
    object_get_center_of_mass(unit_index, &center);
    bool early_mover = object_get_early_mover_local_space_velocity(unit_index, &center, &early_mover_velocity, &early_mover_angular_velocity, true, false);
    if (early_mover) {
        motor_animation_exit_subtract_vectors3d(&linear_velocity, &early_mover_velocity, &linear_velocity);
    }
    limit3d(&linear_velocity, 5.0f);
    if (early_mover) {
        motor_animation_exit_add_vectors3d(&linear_velocity, &early_mover_velocity, &linear_velocity);
    }
    object_set_velocities(unit_index, &linear_velocity, NULL);
    simulation_action_object_update(unit_index, FLAG(_simulation_unit_update_parent_vehicle_bit));
#if !defined(_XBOX) || defined(__clang__)
    simulation_campaign_state_exit_seat(unit_index, parent_index, seat_index);
#endif

    if (!vehicle) {
        if (motor_animation_exit_unit_inventory_get_weapon(unit_index, motor_animation_exit_unit_get(unit_index)->unit.current_weapon_index) == NONE) {
            unit->unit.desired_weapon_indices[_unit_weapon_set_primary] = (unsigned char)unit_weapon_next_index(unit_index, desired_seat, NONE, 0);
            if ((unsigned char)instant_weapon_ready)
                unit_action_weapon_ready(unit_index, desired_seat, true, true, true);
            else
                unit_action_weapon_ready(unit_index, desired_seat, false, false, true);
        } else {
            unit_definition *definition =
                (unit_definition *)
                    tag_get('unit', motor_animation_exit_unit_get(parent_index)->object.definition_index);
            unit_seat *seat = &definition->seats[seat_index];
            if (motor_animation_exit_test_bit(seat->flags, _unit_seat_prevents_stowing_bit)) {
                long best_time = 0x80000000;
                long best_weapon = NONE;
                for (long i = 0; i < 4; i++) {
                    long weapon_index = unit->unit.weapon_object_indices[i];
                    long last_used_time = unit->unit.weapon_last_used_at_game_time[i];
                    if (weapon_index != NONE && ((item_datum *)object_header_get(weapon_index)->datum)->inventory_state != _item_inventory_state_readied &&
                        best_time < last_used_time)
                    {
                        best_time = last_used_time;
                        best_weapon = weapon_index;
                    }
                }
                if (best_weapon != NONE && weapon_can_be_stowed(best_weapon, unit_index) &&
                    ((item_datum *)object_header_get(best_weapon)->datum)->inventory_state != _item_inventory_state_stowed)
                {
                    item_show_inventory_unattached(best_weapon, unit_index);
                    weapon_stow(best_weapon, unit_index);
                }
            }
        }
        motor_animation_fix_pill(unit_index, desired_seat, state);
    }

    unit_update_driver_and_gunner(parent_index);
    if (unit_seat_test_flag(parent_index, seat_index, _unit_seat_is_driver_bit)) {
        s_damage_owner damage_owner;
        damage_compute_damage_owner_from_object_index(unit_index, &damage_owner);
        object_set_damage_owner(parent_index, &damage_owner, false);
    }
    if (unit->object.object_type == _object_type_biped) {
        long vehicle_index = parent_index;
        long object_index = parent_index;
        while (object_index != NONE) {
            unit_datum *object = motor_animation_exit_unit_get(object_index);
            if (!motor_animation_exit_test_bit(object->object.object_flags, _object_created_with_parent_bit))
                break;
            object_index = object->object.parent_object_index;
        }
        if (object_index != NONE && ((1 << object_header_get(object_index)->object_type) & _object_mask_vehicle) != 0)
            vehicle_index = object_index;
        biped_pill_clear_obstacle(unit_index, vehicle_index);
    }
    object_compute_node_matrices(unit_index);
    if (unit->unit.actor_index != NONE && ai_globals->ai_initialized_for_map)
        actor_handle_seat_exit(unit->unit.actor_index, parent_index, seat_index, (e_motor_program *)desired_program);
    if (unit->unit.player_index != NONE)
        ai_player_handle_seat_exit(unit->unit.player_index, parent_index, seat_index);
    damage_handle_vehicle_exit(unit_index, parent_index);
    motor_enter_seat_unit_reset_seat_acceleration_data(unit_index);
}

// @address 0x36d4e8 ?motor_animation_exit_seat_immediate@@YAXJJJ_NJPAJ@Z
void motor_animation_exit_seat_immediate(long unit_index, long exit_to_standing, long boarded, bool transfer_velocity, long instant_ready_weapon, long *desired_motor_program)
{
    real_vector3d velocity, camera_velocity;
    velocity = *global_zero_vector3d;
    biped_datum *object = motor_animation_posture_object_get(unit_index);
    camera_velocity = *global_zero_vector3d;
    if (desired_motor_program != NULL)
        *desired_motor_program = -1;
    if (((1 << object->object.object_type) & _object_mask_biped) != 0)
        biped_get_velocity_from_root_movement(unit_index, &velocity, &camera_velocity);
    motor_animation_exit_seat_immediate_internal(unit_index, exit_to_standing, boarded, instant_ready_weapon, desired_motor_program);
    if (transfer_velocity) {
        limit3d(&velocity, 3.0f);
        object_set_velocities(unit_index, &velocity, &camera_velocity);
    }
}


// @address 0x36ce90 motor_animation_exit_seat_internal
extern "C" bool motor_animation_exit_seat_internal(long unit_index, long exit_type, bool *exit_completed)
{
    bool result = false;
    unit_datum *unit = (unit_datum *)object_header_get(unit_index)->datum;
    if (exit_completed)
        *exit_completed = false;
    long parent_index = unit->object.parent_object_index;
    if (parent_index != NONE) {
        short seat_index = unit->unit.parent_seat_index;
        if (seat_index != NONE) {
            action_submit(unit_index, _action_secondary_weapon_drop);
            if (unit->object.object_type == _object_type_vehicle) {
                motor_animation_exit_seat_immediate(unit_index, 0, 0, false, 0, NULL);
                result = true;
                if (exit_completed)
                    *exit_completed = true;
            } else if (motor_animation_set_mode_weapons_and_state(unit_index, _string_id_global__current, _string_id_global__current, _string_id_global__current, exit_type, 0.0f, FLAG(_allow_default_state), k_animation_playback_once_flags, false)) {
                ::object_set_hidden(unit_index, false);
                simulation_action_unit_exit_vehicle(unit_index);
                game_engine_unit_exited_vehicle(unit_index, parent_index);
                result = true;
            }
            if (result) {
                unit_datum *parent = (unit_datum *)object_header_get(parent_index)->datum;
                if (!(bool)(_rotl(parent->unit.unit_flags, 32 - _unit_doesnt_auto_openclose) & 1))
                    unit_seat_try_opening(parent_index, seat_index, false, false, false);
            }
        }
    }
    return result;
}

typedef void (c_animation_channel_settings::*motor_animation_channel_settings_clear_member)();
motor_animation_channel_settings_clear_member motor_animation_channel_settings_clear_odr_use() { return &c_animation_channel_settings::clear; }

typedef s_unit_animation_storage s_motor_unit_animation_view;
static __forceinline s_motor_unit_animation_view *motor_animation_unit_view_get(unit_datum *unit)
{
    return (s_motor_unit_animation_view *)((char *)unit + unit->unit.animation_storage.offset);
}
inline bool s_animation_state_change_settings::changes_should_interpolate(const s_animation_state_change_settings &other) const
{
    c_goal_settings_comparison_flags goals_changed;
    goals_changed = goal.compare_goals(other.goal);
    c_flags<e_channel_settings_comparison_bits, unsigned long, 10> primary_changed;
    primary_changed = state.compare_settings(other.state);
    c_flags<e_channel_settings_comparison_bits, unsigned long, 10> transition_changed;
    transition_changed = transition.compare_settings(other.transition);
    return goals_changed.get_unsafe() != 0 || (primary_changed.get_unsafe() & (FLAG(_new_graph_index) | FLAG(_new_impulse_name) | FLAG(_new_graph_location))) != 0 || (transition_changed.get_unsafe() & (FLAG(_new_graph_index) | FLAG(_new_impulse_name) | FLAG(_new_graph_location))) != 0;
}

static __forceinline bool motor_animation_playback_flag_test(unsigned short flags, long bit) { return (flags & FLAG(bit)) != 0; }
// @address 0xec690 ?motor_animation_build_state_change_settings_from_control_data@@YA_NJPBUs_animation_control_data@@PAUs_state_changes_requested@@PAUs_animation_state_change_settings@@@Z
bool motor_animation_build_state_change_settings_from_control_data(long mover_index, const s_animation_control_data *control,
    s_state_changes_requested *state_changes_found, s_animation_state_change_settings *state_change_settings)
{
    unit_datum *object = (unit_datum *)object_get(mover_index);
    c_animation_manager *manager = (c_animation_manager *)((char *)object + object->object.animation.offset);
    long mode = _string_id_global__current;
    long state = _string_id_global__current;
    bool built = false;
    s_animation_state_change_settings current;
    manager->get_current_settings(&current);
    memcpy(state_change_settings, &current, sizeof(current));
    if (control->mode_desired != NONE && control->mode_desired != _string_id_empty_string)
        mode = control->mode_desired;
    if (control->state_desired != NONE && control->state_desired != _string_id_empty_string)
        state = control->state_desired;
    if (object->object.parent_object_index == NONE) {
        if (manager->m_goal_settings.mode == _string_id_global__ui) {
            mode = _string_id_global__ui;
        } else if ((_rotl(object->object.damage_flags, 32 - _object_dead_bit) & 1) != 0) {
            mode = _string_id_global__combat;
        } else if ((FLAG(object->object.object_type) & _object_mask_unit) != 0) {
            long unit_mode = motor_animation_unit_view_get((unit_datum *)object_get(mover_index))->desired_mode;
            if (unit_mode != NONE)
                mode = unit_mode;
        }
    }
    c_motor_task *task = (c_motor_task *)&motor_animation_tasks_get((unit_datum *)object_get(mover_index))->tasks[0];
    const c_animation_channel *state_channel = manager->get_state_channel();
    bool channel_valid = state_channel->m_initialized != 0
        && state_channel->m_graph_index != NONE
        && (unsigned short)state_channel->m_animation_id.m_index < 0x8000;
    bool settings_changed = false;
    bool build = false;
    long current_mode = manager->m_goal_settings.mode;
    if (mode != current_mode && mode != _string_id_global__current)
        settings_changed = true;
    if (state != manager->m_goal_settings.state && state != _string_id_global__current)
        settings_changed = true;
    if (const bool &playback_complete = state_channel->playback_complete()) {
        settings_changed = true;
    } else if (const bool &reached_last_frame = state_channel->reached_last_frame()) {
        const c_model_animation *animation = state_channel->get_dominant_animation();
        if (animation != 0
            && animation->get_loop_frame_index() == 0
            && !motor_animation_playback_flag_test(state_channel->m_playback_flags.m_storage, _animation_playback_no_random_variation_on_loop))
            settings_changed = true;
    }
    if (!task->valid()
        || !channel_valid
        || (settings_changed
            && task->program_default()
            && !motor_animation_resource_busy(mover_index, _motor_resource_state)))
        build = true;
    if (build) {
        if (state == _string_id_global__pause) {
            if ((unsigned short)state_change_settings->state.m_primary_animation_id.m_index < 0x8000)
                state_change_settings->state.m_flags.set(k_animation_channel_settings_paused, true);
            if ((unsigned short)state_change_settings->transition.m_primary_animation_id.m_index < 0x8000)
                state_change_settings->transition.m_flags.set(k_animation_channel_settings_paused, true);
        } else {
            long flags = control->animation_flags;
            if ((FLAG(((s_object_header *)object_header_data->data)[datum_index_to_absolute_index(mover_index)].object_type) & _object_mask_unit) != 0
                && object->unit.player_index != NONE
                && !enable_player_transitions)
                flags |= FLAG(_disable_transitions);
            s_animation_state_change_settings recommended;
            if (manager->recommend_state_change(mode, _string_id_global__current, _string_id_global__current, state, flags, control->playback_flags, &recommended)) {
                memcpy(state_change_settings, &recommended, sizeof(recommended));
                built = true;
            }
        }
    } else if (task->program_default()) {
        built = true;
    }
    if (built) {
        for (long i = 0; i < 2; i++) {
            if (control->blend_state[i] != NONE) {
                c_animation_id animation = manager->find_goal_animation_id(
                    state_change_settings->goal.mode, state_change_settings->goal.weapon_class, state_change_settings->goal.weapon_type,
                    control->blend_state[i], 0);
                if (animation.m_index >= 0) {
                    state_change_settings->state.m_blended_animation_id[i] = animation;
                    state_change_settings->state.m_blended_animation_weight[i] = control->blend_weight[i];
                }
            }
        }
    }
    if (current.changes_should_interpolate(*state_change_settings))
        state_change_settings->interpolation_time = 0.26666668f;
    else
        state_change_settings->interpolation_time = 0.0f;
    return current.compare_settings(*state_change_settings, state_changes_found) == 0;
}
/* 0xe8fe8: analog blend throttling */
// @address 0x75cc48 ?g_animation_throttle_dampening_scale@@3MA
float g_animation_throttle_dampening_scale = 0.5f;
// @address 0x8e6499 ?g_force_unit_walking@@3_NA


static __forceinline bool motor_animation_channel_valid(const c_animation_channel *channel)
{
    return channel->m_initialized && channel->m_graph_index != NONE && channel->m_animation_id.m_index >= 0;
}

static __forceinline unit_datum *motor_animation_analog_object_get(long object_index)
{
    return (unit_datum *)object_header_get(object_index)->datum;
}
static __forceinline bool motor_animation_analog_has_manager(long object_index)
{
    unit_datum *object = motor_animation_analog_object_get(object_index);
    return (unsigned short)object->object.animation.offset != 0xffff;
}
static __forceinline void *motor_animation_analog_header_block_get(long object_index, const object_header_block_reference *reference)
{
    return (char *)motor_animation_analog_object_get(object_index) + reference->offset;
}
static __forceinline bool motor_animation_analog_update_desired_velocity(
    c_animation_manager *manager, long object_index, const real_vector3d *velocity, bool force_walking)
{
    s_motor_animation_analog_channels *channels = (s_motor_animation_analog_channels *)manager;
    bool result = false;
    if (motor_animation_channel_valid(&channels->transition))
        result = animation_channel_update_analog_blend_from_velocity(&channels->transition, velocity, 0.0f, force_walking);
    else
        result = animation_channel_update_analog_blend_from_velocity(&channels->state, velocity, 0.0f, force_walking);
    return result;
}
static __forceinline float motor_animation_analog_property_scale(const character_movement_properties *properties)
{
    float result = 0.0f;
    if (properties)
        result = properties->throttle_dampening_scale;
    return result;
}
static __forceinline real_vector3d *motor_animation_analog_subtract_vectors3d(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
    result->i = a->i - b->i;
    result->j = a->j - b->j;
    result->k = a->k - b->k;
    return result;
}
static __forceinline real_vector3d *motor_animation_analog_point_from_line3d(
    const real_vector3d *point, const real_vector3d *vector, float t, real_vector3d *result)
{
    result->i = point->i + vector->i * t;
    result->j = point->j + vector->j * t;
    result->k = point->k + vector->k * t;
    return result;
}

// @address 0xf8e40 ?motor_animation_update_analog_blending@@YAXJ@Z
void motor_animation_update_analog_blending(long object_index)
{
    unit_datum *object = motor_animation_analog_object_get(object_index);
    if (!motor_animation_analog_has_manager(object_index))
        return;
    bool use_velocity = true;
    c_animation_manager *manager = (c_animation_manager *)motor_animation_analog_header_block_get(object_index, &object->object.animation);
    s_motor_animation_analog_channels *channels = (s_motor_animation_analog_channels *)manager;
    if ((1 << object->object.identifier.get_type()) & _object_mask_unit) {
        use_velocity = false;
        if ((1 << object->object.identifier.get_type()) & _object_mask_biped) {
            const biped_definition *definition =
                (const biped_definition *)tag_get('bipd', object->object.definition_index);
            use_velocity = (definition->physics.flags >> s_character_physics_definition::_use_player_physics_bit) & 1;
        }
        if (!use_velocity) {
            float throttle_scale = 0.0f;
            if (object->unit.actor_index != NONE) {
                actor_datum *actor = datum_get_typed<actor_datum>(actor_data, object->unit.actor_index);
                character_movement_properties *properties =
                    character_definition_movement_properties_get(actor->character_index);
                throttle_scale = motor_animation_analog_property_scale(properties);
            }

            real_vector3d target = object->unit.throttle;
            if (!motor_animation_channel_valid(&channels->transition)) {
                g_animation_throttle_dampening_scale = PIN(g_animation_throttle_dampening_scale, 0.0f, 1.0f);
                real_vector3d difference;
                motor_animation_analog_subtract_vectors3d(&target, &object->unit.animation_throttle, &difference);
                motor_animation_analog_point_from_line3d(&object->unit.animation_throttle, &difference,
                    1.0f - g_animation_throttle_dampening_scale, &object->unit.animation_throttle);
            } else {
                object->unit.animation_throttle = target;
            }
            animation_manager_update_analog_movement_from_throttle(manager, object_index, &object->unit.animation_throttle, throttle_scale,
                (object->unit.control_flags >> _unit_control_walk_bit & 1) | g_force_unit_walking);
        }
    }

    if (use_velocity) {
        real_vector3d velocity = object->object.translational_velocity;
        real_matrix4x3 matrix;
        matrix4x3_rotation_from_vectors(&matrix, &object->object.forward, &object->object.up);
        real_vector3d local_velocity;
        matrix4x3_inverse_transform_vector(&matrix, &velocity, &local_velocity);
        motor_animation_analog_update_desired_velocity(manager, object_index, &local_velocity, g_force_unit_walking);
    }
}
