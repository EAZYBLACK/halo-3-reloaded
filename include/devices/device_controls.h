#ifndef DEVICES_DEVICE_CONTROLS_H
#define DEVICES_DEVICE_CONTROLS_H

#include <stddef.h>
#include "devices/device_datum.h"
#include "scenario/scenario_objects.h"

// bits of control_datum::control_flags
enum
{
    _control_usable_from_both_sides_bit = 0,
    _control_toggled_bit,
    _control_toggle_only_once_bit
};

struct control_datum : _device_datum
{
    unsigned long control_flags;
    short hud_override_index;
};

// bits of s_scenario_control::control_flags
enum
{
    _scenario_control_usable_from_both_sides_bit = 0
};

// bits of s_scenario_device_datum::flags
enum
{
    _scenario_device_initially_open_bit = 0,
    _scenario_device_initially_off_bit,
    _scenario_device_changes_only_once_bit,
    _scenario_device_position_reversed_bit,
    _scenario_device_not_usable_bit,
    SCENARIO_DEVICE_DATUM_FLAGS
};

struct s_scenario_control : s_scenario_object_datum
{
    short power_group_index;
    short position_group_index;
    unsigned long device_flags;
    unsigned long control_flags;
    short hud_override_string_list_index;
};

typedef char control_datum_flags_offset[(sizeof(void *) != 4 || (offsetof(control_datum, control_flags) == 0x228)) ? 1 : -1];
typedef char scenario_control_device_flags_offset[(offsetof(s_scenario_control, device_flags) == 0x58) ? 1 : -1];
typedef char scenario_control_flags_offset[(offsetof(s_scenario_control, control_flags) == 0x5c) ? 1 : -1];
typedef char scenario_control_label_offset[(offsetof(s_scenario_control, hud_override_string_list_index) == 0x60) ? 1 : -1];
typedef char scenario_control_size[(sizeof(s_scenario_control) == 0x64) ? 1 : -1];

// Functions defined in tu/objectslibxbox/device_controls.cpp that other units call.

void control_place(long control_index, s_scenario_control *scenario_control);
void control_toggle(long control_index);

#endif // DEVICES_DEVICE_CONTROLS_H
