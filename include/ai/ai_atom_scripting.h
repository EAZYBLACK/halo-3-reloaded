#ifndef AI_AI_ATOM_SCRIPTING_H
#define AI_AI_ATOM_SCRIPTING_H

// Functions defined in tu/ailibxbox/ai_atom_scripting.cpp.

class c_ai_direction;

void cs_approach(long actor_index, long cs_index, bool blocking, long object_index, float distance, float max_distance, float follow_distance);
void cs_action_internal(long actor_index, long cs_index, bool blocking, const c_ai_direction *direction, short action_index);
void cs_look_player(long actor_index, long cs_index, bool look);
void cs_aim(long actor_index, long cs_index, bool aim, long target_index);
void cs_aim_player(long actor_index, long cs_index, bool aim);
void cs_aim_object(long actor_index, long cs_index, bool aim, long object_index);
void cs_face_object(long actor_index, long cs_index, bool face, long object_index);
void cs_face_player(long actor_index, long cs_index, bool face);
void cs_shoot_at_target2(long actor_index, long cs_index, bool shoot, long object_index);
void cs_shoot_at_point(long actor_index, long cs_index, bool shoot, long point_ref);
extern "C" void cs_action(long actor_index, long cs_index, bool blocking, long point_ref, short action_index);
void cs_vehicle_speed_instantaneous(long actor_index, long cs_index, float speed);
void cs_posture_exit(long actor_index, long cs_index);
void cs_teleport(long actor_index, long cs_index, long point1, long point2);
void cs_stop_custom_animation(long actor_index, long cs_index);
void cs_melee_direction(long actor_index, long cs_index, bool blocking, long unit_melee_direction);
void cs_player_melee(long actor_index, long script_index, long type);
void cs_smash_direction(long actor_index, long cs_index, bool blocking, long unit_smash_direction);
void cs_move_in_direction(long script_index, bool blocking, float angle, float parameter, float direction);
void cs_start_custom_animation_internal(long actor_index, long cs_index, bool blocking, bool looping,
	long animation_graph_index, long animation_name_id, bool interpolate, long point_ref, bool animate_to_death);
float ai_scripting_play_sound_internal(long actor_index, long cs_index, bool blocking,
	long sound_definition_index, long sound_effect_id, float blocking_fraction, float sound_scale);
void cs_posture_set(long actor_index, long cs_index, long posture_name, bool immediate);
extern "C" void cs_pause(long actor_index, bool active, float seconds);
extern "C" void cs_face(long actor_index, long cs_index, bool face, long target_index);
extern "C" void cs_action_at_player(long actor_index, long cs_index, bool blocking, short action_index);
long cs_find_player_unit(long actor_index);
extern "C" bool cs_running_atom_internal(long ai_index, short atom_mask);
extern "C" void cs_go_to_nearest(long actor_index, long cs_index, bool blocking, long point_ref);

#endif // AI_AI_ATOM_SCRIPTING_H
