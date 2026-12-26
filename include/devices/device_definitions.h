#ifndef DEVICES_DEVICE_DEFINITIONS_H
#define DEVICES_DEVICE_DEFINITIONS_H

#include <stddef.h>
#include "objects/object_definitions.h"

// bits of machine_definition::flags
enum
{
    _machine_is_pathfinding_obstacle_bit = 0,
    _machine_is_not_pathfinding_obstacle_when_open_bit,
    _machine_is_elevator_bit,
    _machine_is_door_portal_blocker_bit,
    _machine_is_pathfinding_stationary_bit,
    _machine_using_default_occlusion_bounds_bit
};

// bits of device_definition::device_flags
enum
{
    _device_position_loops_bit = 0,
    _device_unused_bit,
    _device_allow_interpolation_bit
};

struct device_definition : _object_definition
{
    unsigned long device_flags;
    float power_transition_time;
    float power_acceleration_time;
    float powered_position_transition_time;
    float powered_position_acceleration_time;
    float depowered_position_transition_time;
    float depowered_position_acceleration_time;
    unsigned short lightmap_flags;
    s_tag_reference positive_start_effect;
    s_tag_reference negative_start_effect;
    s_tag_reference positive_stop_effect;
    s_tag_reference negative_stop_effect;
    s_tag_reference depowered_effect;
    s_tag_reference repowered_effect;
    float delay_time;
    s_tag_reference delay_effect;
    float automatic_activation_radius;
};

// values of machine_definition::type
enum
{
    _machine_door = 0,
    _machine_platform,
    _machine_gear,
    NUMBER_OF_MACHINE_TYPES
};

// values of machine_definition::pathfinding_policy
enum
{
    _machine_pathfinding_policy_discs = 0,
    _machine_pathfinding_policy_sectors,
    _machine_pathfinding_policy_cut_out,
    _machine_pathfinding_policy_none,
    k_machine_pathfinding_policy_type_count
};

// Machine tag layout shared by reference-frame and device-machine code.
struct machine_definition : device_definition
{
    short type;
    unsigned short flags;
    long action_string;
    float door_occlusion_lower_bound;
    float door_occlusion_upper_bound;
    long pad1a0;
    short pathfinding_policy;
};

typedef char machine_definition_type_offset[(offsetof(machine_definition, type) == 0x190) ? 1 : -1];
typedef char machine_definition_flags_offset[(offsetof(machine_definition, flags) == 0x192) ? 1 : -1];
typedef char machine_definition_door_occlusion_lower_bound_offset[(offsetof(machine_definition, door_occlusion_lower_bound) == 0x198) ? 1 : -1];
typedef char machine_definition_door_occlusion_upper_bound_offset[(offsetof(machine_definition, door_occlusion_upper_bound) == 0x19c) ? 1 : -1];

// values of control_definition::type
enum
{
    _control_toggle_switch = 0,
    _control_on_button,
    _control_off_button,
    _control_call_button,
    NUMBER_OF_CONTROL_TYPES
};

struct control_definition : device_definition
{
    short type;
    short trigger;
    float call_value;
    long action_string;
    s_tag_reference on_effect;
    s_tag_reference off_effect;
    s_tag_reference deny_effect;
};

typedef char device_definition_open_offset[(offsetof(device_definition, positive_start_effect) == 0x118) ? 1 : -1];
typedef char device_definition_size[(sizeof(device_definition) == 0x190) ? 1 : -1];
typedef char control_definition_type_offset[(offsetof(control_definition, type) == 0x190) ? 1 : -1];
typedef char control_definition_call_value_offset[(offsetof(control_definition, call_value) == 0x194) ? 1 : -1];
typedef char control_definition_on_effect_offset[(offsetof(control_definition, on_effect) == 0x19c) ? 1 : -1];
typedef char control_definition_off_effect_offset[(offsetof(control_definition, off_effect) == 0x1ac) ? 1 : -1];
typedef char control_definition_deny_effect_offset[(offsetof(control_definition, deny_effect) == 0x1bc) ? 1 : -1];
typedef char control_definition_size[(sizeof(control_definition) == 0x1cc) ? 1 : -1];

typedef char machine_action_string_offset[(offsetof(machine_definition, action_string) == 0x194) ? 1 : -1];
#endif // DEVICES_DEVICE_DEFINITIONS_H
