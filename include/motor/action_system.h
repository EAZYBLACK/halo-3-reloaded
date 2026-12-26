#ifndef MOTOR_ACTION_SYSTEM_H
#define MOTOR_ACTION_SYSTEM_H

#include "units/motor_enums.h"

// Functions defined in tu/objectslibxbox/action_system.cpp that other units call.

struct action_request;
union real_vector2d;
union real_vector3d;

bool action_update(long mover_index);
bool action_submit(long mover_index, const action_request *request);
void unit_align_facing(long unit_index, const real_vector3d *alignment_vector);
void unit_align_facing2d(long unit_index, const real_vector2d *alignment_vector);
bool action_submit(long mover_index, e_action action_type);
extern "C" void unit_handle_message_from_weapon(long unit_index, long weapon_index, long unit_message, long weapon_slot);
extern "C" bool ai_scripting_biped_morph(long object_index);
bool action_executing(long mover_index, e_action action_type);

// bits of s_action_usage::flags
enum
{
    _action_usage_interrupts_same_priority_bit = 0,
    _action_usage_same_priority_only_interrupts_before_damage_keyframe_bit,
    _action_usage_any_priority_interrupts_after_keyframe_bit,
    _action_usage_busy_bit,
    _action_usage_weapon_interrupts_bit,
    k_action_usage_flags_count
};

// One row per e_action: the action's name, its priority against other actions and its flags.
struct s_action_usage
{
    const char *name;
    short priority;
    short flags;
};

extern s_action_usage g_action_usage_definitions[k_action_count];

// The callbacks of one action (March: const s_action_definition *action_get_definition(e_action), asserting
// action). The table of these is indexed
// by e_action; its entries' first slots are the *_submit functions (unit_action_ping_submit,
// action_custom_animation_submit, action_get_infected_submit, ...). action_system.cpp calls submit and update;
// motor_system.cpp calls action_event, finished and interrupted.
struct s_action_definition
{
    bool (*submit)(long object_index, const action_request *request);
    bool (*update)(long object_index, e_action action);
    void (*action_event)(long object_index, e_action action, long event);
    void (*finished)(long object_index, e_action action);
    void (*interrupt)(long object_index, e_action action);
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char action_definition_size[(sizeof(void *) != 4 || (sizeof(s_action_definition) == 0x14)) ? 1 : -1];
#endif

// The table is a file static of action_system.cpp in March (March 0x83ce4918 bears no symbol of its own),
// so it takes a descriptive name.
extern "C" s_action_definition *g_action_definitions[];

// Returns the callbacks for an action.
static __forceinline const s_action_definition *action_get_definition(e_action action)
{
    return g_action_definitions[action];
}

#endif // MOTOR_ACTION_SYSTEM_H
