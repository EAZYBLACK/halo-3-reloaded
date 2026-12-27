// objectslibxbox/creature_flying_motor_program.obj: from the records 0x392f98 0x393038 0x3932c8
// @flags /TP /O2 /Oc
#include "tag_files/string_ids.h"
#include "units/motor_enums.h"
#include "animations/animation_state_change_settings.h"
#include "physics/character_physics_output.h"
#include "physics/character_physics_input.h"
#include <new>
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "motor/motor_animation.h"
#include "physics/character_physics_utilities.h"
#include "physics/character_physics_component.h"

#include "units/motor_request.h"
#include "creatures/creature_datum.h"
#include "creatures/creature_definitions.h"
#include "physics/character_physics_mode_flying.h"
#include "animations/animation_manager.h"
#include "animations/animation_control_data.h"
#include "motor/motor_system_creature.h"
#include "physics/character_physics_definition_types.h"
#include "physics/character_physics_mode_dead.h"
#include "physics/character_physics_mode_ground_datum.h"





static __forceinline creature_datum *creature_flying_motor_program_get(long object_index)
{
	return OBJECT_GET(object_index, creature_datum, _object_mask_creature);
}

// @address 0x3a8eb8 ?creature_flying_activate@@YA_NJ@Z
bool creature_flying_activate(long creature_index)
{
	creature_datum *creature = creature_flying_motor_program_get(creature_index);
	creature->creature.physics.set_mode(c_character_physics_component::_mode_flying);
	motor_task_set_mode_and_state(creature_index, _motor_task_default, _action_none, _string_id_global__default, _string_id_global__default, 0.0f, _motor_resource_mask_state, FLAG(_allow_default_state), k_animation_playback_looping_flags, false);
	creature->creature.flags |= 1 << _creature_airborne_bit;
	return true;
}

// @address 0x3a91e8 ?creature_flying_move@@YA?AW4e_motor_program@@JPAVc_motor_request@@@Z
e_motor_program creature_flying_move(long creature_index, c_motor_request *request_ref)
{
	int move_output[6];

	motor_system_creature_move(creature_index, (s_character_physics_move_output_datum *)move_output);
	return _motor_program_none;
}



// @address 0x3a8f58 ?creature_flying_update@@YA_NJPAUs_animation_control_data@@@Z
bool creature_flying_update(long creature_index, s_animation_control_data *animation_control_data)
{
	s_animation_control_data control;
	control.set_defaults();
	bool result = false;
	creature_datum *creature = creature_flying_motor_program_get(creature_index);
	_creature_definition *definition = TAG_GET('crea', _creature_definition, creature->object.definition_index);
	bool dead = (creature->object.damage_flags >> _object_dead_bit) & 1;
	if (dead && creature->creature.physics.m_mode != c_character_physics_component::_mode_dead)
		creature->creature.physics.set_mode(c_character_physics_component::_mode_dead);
	if (creature->object.havok_component_index != NONE)
	{
		control.mode_desired = _string_id_global__current;
		control.state_desired = _string_id_global__current;
		creature_datum *object = creature_flying_motor_program_get(creature_index);
		bool control_valid = false;
		bool object_dead = (object->object.damage_flags >> _object_dead_bit) & 1;
		c_animation_manager *animation = (c_animation_manager *)object_header_block_get(object, &object->object.animation);
		if (!object_dead)
		{
			unsigned short flags = object->creature.control_data.control_flags;
			control.mode_desired = object->creature.control_data.animation_mode;
			control.state_desired = object->creature.control_data.animation_state;
			if (flags & 1)
			{
				object->creature.flags |= FLAG(_creature_action_playing_bit);
			}
			else
			{
				bool marker_active = (object->creature.flags >> _creature_action_playing_bit) & 1;
				if (marker_active && (flags & 4) == 0)
					control.state_desired = animation->m_goal_settings.state;
			}
			control_valid = true;
		}
		result = control_valid;
		if (creature->object.parent_object_index == NONE && !dead)
		{
			character_physics_flying_update_turning(creature_index, &definition->physics.flying, &creature->creature.control_data.forward,
				&creature->creature.control_data.throttle, 0.9f, &creature->creature.bank);
		}
		s_character_physics_update_input_datum input;
		s_character_physics_update_output_datum output;
		if (motor_system_creature_physics_update(creature_index, &input, &output))
		{
			c_character_physics_component *physics = &creature->creature.physics;
			creature->object.forward = output.forward;
			creature->object.up = output.up;
			switch (physics->m_mode)
			{
			case c_character_physics_component::_mode_ground:
				physics->get_mode_ground()->snap_facing(&creature->object.forward, &creature->object.up, &input);
				break;
			case c_character_physics_component::_mode_flying:
				physics->get_mode_flying()->snap_facing(&creature->object.forward, &creature->object.up, &input);
				break;
			case c_character_physics_component::_mode_dead:
				physics->get_mode_dead()->snap_facing(&creature->object.forward, &creature->object.up, &input);
				break;
			case c_character_physics_component::_mode_posture:
			case c_character_physics_component::_mode_climbing:
			case c_character_physics_component::_mode_melee:
				break;
			default:
				// match: 0x3a8f58: unreachable hint omits dead branch check
				__assume(0);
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
		motor_animation_build_state_change_settings_from_control_data(creature_index, &control, &requested, &settings);
		result = (0 != motor_task_execute_state_change_settings(creature_index, _motor_task_default, _action_none, &settings, _motor_resource_mask_state, control.state_is_urgent)) | result;
	}
	return result;
}
