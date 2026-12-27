#ifndef UNITS_UNIT_SCRIPTING_H
#define UNITS_UNIT_SCRIPTING_H

#include "motor/action_system.h"

// Functions defined in tu/objectslibxbox/unit_scripting.cpp that other units call.

void unit_scripting_set_maximum_vitality(long unit_index, float body_vitality, float shield_vitality);
void units_scripting_set_maximum_vitality(long object_list_index, float body_vitality, float shield_vitality);
extern "C" void units_scripting_set_current_vitality(long object_list_index, float body_vitality, float shield_vitality);
void unit_scripting_doesnt_drop_items(long object_list_index);
void unit_scripting_impervious(long object_list_index, bool impervious);
void unit_scripting_limit_lipsync_to_mouth_only(long unit_index, bool limit);
bool unit_scripting_start_user_animation_list(long object_list_index, long animation_graph_index, long animation_name_id, bool interpolate);
bool unit_scripting_vehicle_test_seat(long unit_index, long seat_name_id, long child_index);
bool unit_scripting_vehicle_test_seat_list(long parent_unit_index, long seat_name_id, long object_list_index);
void unit_scripting_enter_vehicle(long unit_index, long parent_unit_index, long seat_name_id);
void unit_scripting_exit_vehicle(long unit_index, short exit_type);
long unit_scripting_object_get_turret(long object_index, short turret_index);
short vehicle_scripting_load_magic(long parent_object_index, long hs_unit_seat_designator, long object_list_index);
void unit_scripting_magic_melee_attack();
bool unit_start_user_animation(long unit_index, long animation_graph_index, long animation_name_id, bool interpolate);
bool unit_start_user_animation_relative(long unit_index, long animation_graph_index, long animation_name_id, bool interpolate, long relative_object_index);
void unit_scripting_set_current_vitality(long unit_index, float body_vitality, float shield_vitality);

// March unit_scripting.obj: whether the unit is running a custom (scripted) animation action.
static __forceinline bool unit_is_playing_custom_animation(long unit_index)
{
    bool playing = false;
    if (unit_index != -1)
        playing = action_executing(unit_index, _action_custom_animation);
    return playing;
}

#endif // UNITS_UNIT_SCRIPTING_H
