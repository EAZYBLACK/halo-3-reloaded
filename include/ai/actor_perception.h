#ifndef AI_ACTOR_PERCEPTION_H
#define AI_ACTOR_PERCEPTION_H

#include "ai/perception_mode_types.h"
#include "ai/prop_stimulus_types.h"
#include "ai/actor_datum.h"
#include "ai/props.h"
#include "ai/prop_view.h"

// values of prop_state::posture
enum e_ai_posture
{
    _ai_posture_none = 0,
    _ai_posture_corner_cover_left,
    _ai_posture_corner_cover_right,
    _ai_posture_corner_open_left,
    _ai_posture_corner_open_right,
    _ai_posture_bunker_cover,
    _ai_posture_bunker_open,
    _ai_posture_act_combat,
    _ai_posture_act_backup_left,
    _ai_posture_act_backup_right,
    _ai_posture_act_asleep_1,
    _ai_posture_act_guard_1,
    _ai_posture_act_guard_2,
    _ai_posture_act_guard_3,
    _ai_posture_act_guard_4,
    _ai_posture_act_guard_crouch,
    _ai_posture_act_guard_crouch_1,
    _ai_posture_act_guard_wall_1,
    _ai_posture_act_typing,
    _ai_posture_act_kneel_1,
    _ai_posture_act_kneel_2,
    _ai_posture_act_gaze_1,
    _ai_posture_act_gaze_2,
    _ai_posture_act_poke_1,
    _ai_posture_act_sniff_1,
    _ai_posture_act_track_1,
    _ai_posture_act_watch_1,
    _ai_posture_act_examine_1,
    _ai_posture_asleep,
    _ai_posture_act_smoking,
    _ai_posture_act_cards,
    _ai_posture_act_cower_1,
    _ai_posture_act_cower_2,
    _ai_posture_act_tai_chi,
    _ai_posture_act_pee_1,
    _ai_posture_act_doze_sit_1,
    _ai_posture_act_doze_stand_1,
    _ai_posture_act_eat_1,
    _ai_posture_act_cheering_1,
    _ai_posture_act_cheering_2,
    _ai_posture_act_cheering_3,
    _ai_posture_act_cheering_4,
    _ai_posture_act_cheering_5,
    _ai_posture_act_injured_ankle,
    _ai_posture_act_injured_sit_wall,
    _ai_posture_act_injured_shoulder,
    _ai_posture_act_injured_gut,
    _ai_posture_act_laser,
    _ai_posture_act_laser1,
    _ai_posture_act_laser2,
    _ai_posture_act_laser3,
    _ai_posture_act_laser4,
    _ai_posture_act_laser5,
    _ai_posture_act_medic,
    _ai_posture_act_work,
    _ai_posture_act_work_stand,
    _ai_posture_act_captured_sit_wall,
    _ai_posture_act_captured_cuffed_wall,
    _ai_posture_act_captured_kneel,
    _ai_posture_act_bugger_lunch,
    k_ai_posture_count
};

// Functions defined in tu/ailibxbox/actor_perception.cpp.

struct actor_datum;
struct actor_position_data;
union real_point3d;
struct s_location;

void actor_perception_find_target_data(long object_index, struct actor_position_data * target_data);
short actor_visibility_at_point(long actor_index, actor_position_data *sense_position, const real_point3d *position,
	const real_point3d *secondary_position, short line_of_sight, bool use_frustum, bool store_debugging_information, bool *out_of_range);
void actor_perception_unreachable(long actor_index, long prop_ref_index, bool unreachable, bool recompute_salience);
bool actor_perception_danger_zone_interesting(long actor_index, long object_index, float distance, short danger_type);
short target_get_prop_class(actor_datum *actor);
// Local inline body for inlined call sites, named apart from the out-of-line function above:
// this build emits bl for cross-unit calls, so inlined sites need this copy (was duplicated in
// actor_perception.cpp and actors.cpp).
static __forceinline short inl_target_get_prop_class(actor_datum *actor)
{
	if (actor->target_prop_index != -1) {
		prop_view *target_view = prop_view_get(actor->target_prop_index);
		if (target_view)
			return target_view->prop_class;
	}
	return _prop_class_none;
}
short actor_audibility_at_point(long actor_index, actor_position_data *sense_position, const real_point3d *position,
	const s_location *location, short sound_volume, float perception_factor, short line_of_sight);
void actor_perception_forget_recent_damage(long actor_index);
bool actor_is_majorly_scary(long actor_index);
bool unit_has_scary_weapon(long unit_index);
bool actor_perception_find_sense_position(long actor_index, const real_point3d *position, actor_position_data *sense_position);
void actor_perception_set_target(long actor_index, long best_target_prop_index);
float actor_get_inherent_scariness(long object_index);
void actor_perception_unassailable(long actor_index, long prop_ref_index, bool unassailable, bool recompute_salience);
void actor_prop_state_refresh(long actor_index, long prop_ref_index, actor_position_data *sense_position, actor_position_data *target_data, bool forced_position_update);
void actor_perception_update(long actor_index);
void actor_compute_prop_salience(long actor_index, long prop_ref_index, e_prop_stimulus stimulus);

struct c_game_audibility;
union real_vector3d;

extern "C" void actor_perception_initialize_audibility_table(c_game_audibility *table, long scenario_index, long zone_set_index);
extern "C" short actor_perception_aiming_vector_test_blockage(const real_point3d *source_position, const real_vector3d *source_vector,
	const real_point3d *friend_position, long object_index, real_vector3d *friend_direction_to_aiming_vector, float *distance_to_friend_ref);
bool squad_ancestor_of_squad_group(unsigned int squad_index, int squad_group_index);
extern "C" void actor_situation_update(long actor_index);
void actor_visibility_test_frustum(long actor_index, real_vector3d *relative_position, real_vector3d *forward, real_vector3d *left,
	real_vector3d *up, float vision_distance, float perception_factor, float *full_vision_distance, float *partial_vision_distance);
bool actor_perception_assess_suicide_danger(long actor_index, long prop_ref_index);
void actor_combat_status_update(long actor_index);
void actor_player_prop_state_refresh(long actor_index, long prop_ref_index);
e_perception_mode actor_get_perception_mode(long actor_index);

#endif // AI_ACTOR_PERCEPTION_H
