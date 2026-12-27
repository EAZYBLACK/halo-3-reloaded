// objectslibxbox/device_controls.obj: from the records 0x36f618 0x36f6b8
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "objects/object_header.h"
#include "memory/data.h"
#include "tag_files/tag_groups.h"
#include "devices/devices.h"
#include "devices/device_group.h"
#include "devices/device_controls.h"
#include "devices/device_definitions.h"

// @address 0x385538 ?control_place@@YAXJPAUs_scenario_control@@@Z
void control_place(long control_index, s_scenario_control *scenario_control)
{
    control_datum *control = OBJECT_GET(control_index, control_datum, _object_mask_control);
    if ((scenario_control->control_flags & FLAG(_scenario_control_usable_from_both_sides_bit)) != 0)
        control->control_flags |= FLAG(_control_usable_from_both_sides_bit);
    if ((scenario_control->control_flags & 16) != 0)
        control->control_flags |= FLAG(_control_toggled_bit);
    control->control_flags &= ~FLAG(_control_toggled_bit);
    if ((scenario_control->device_flags & FLAG(_scenario_device_changes_only_once_bit)) != 0)
        control->control_flags |= FLAG(_control_toggle_only_once_bit);
    else
        control->control_flags &= ~FLAG(_control_toggle_only_once_bit);
    control->hud_override_index = (short)(scenario_control->hud_override_string_list_index - 1);
}

// @address 0x3855d8 ?control_toggle@@YAXJ@Z
void control_toggle(long control_index)
{
    control_datum *control = OBJECT_GET(control_index, control_datum, _object_mask_control);
    control_definition *definition = TAG_GET('ctrl', control_definition, control->definition_index);
    long group_index = control->position_group_index;
    if (group_index == -1)
        return;
    bool toggled = false;
    if ((control->control_flags & FLAG(_control_toggle_only_once_bit)) == 0 || (control->control_flags & FLAG(_control_toggled_bit)) == 0) {
        device_group_datum *group = &((device_group_datum *)g_device_groups_data->data)[(unsigned short)group_index];
        float value;
        switch (definition->type) {
        case _control_toggle_switch:
            if (group->desired_value > 0.5f)
                value = 0.0f;
            else
                value = 1.0f;
            break;
        case _control_on_button:
            value = 1.0f;
            break;
        case _control_off_button:
            value = 0.0f;
            break;
        case _control_call_button:
            value = definition->call_value;
            break;
        default:
            // match: 0x3855d8: unreachable hint omits dead branch check
            __assume(0);
        }
        if (device_group_set_desired_value(control_index, group_index, value)) {
            long effect_index;
            if (value > 0.5f)
                effect_index = definition->on_effect.index;
            else
                effect_index = definition->off_effect.index;
            device_effect_new(control_index, effect_index);
            toggled = true;
            control->control_flags |= FLAG(_control_toggled_bit);
        }
    }
    if (!toggled)
        device_effect_new(control_index, definition->deny_effect.index);
}
