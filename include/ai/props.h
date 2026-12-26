#ifndef AI_PROPS_H
#define AI_PROPS_H

#include "ai/clump_importance_types.h"
#include "ai/prop_stimulus_types.h"

enum
{
    _perception_modality_none = 0,
    _perception_modality_intuition,
    _perception_modality_sight,
    _perception_modality_sound,
    _perception_modality_speech,
    _perception_modality_bump,
    k_perception_modality_count
};

extern e_clump_importance g_stimulus_clump_importance[];

// Functions defined in tu/ailibxbox/props.cpp.

struct actor_position_data;
struct prop_ref_datum;
struct prop_state;
struct prop_view;
union real_point3d;
struct s_location;

bool prop_should_refresh_status(prop_ref_datum *prop_ref);
prop_state *prop_state_get(const prop_ref_datum *prop_ref);
bool allow_orphanhood(prop_ref_datum *prop_ref);
prop_view *prop_view_get(long prop_ref_index);
short prop_get_visibility(long actor_index, long prop_ref_index, bool player, short line_of_sight, actor_position_data *sense_position,
    actor_position_data *target_data, bool *out_of_range);
bool pref_unreachable(long prop_ref_index);
long prop_get_target_object_index(long prop_ref_index);
bool pref_unassailable(long prop_ref_index);
float prop_track_weight(long prop_ref_index);
bool pref_inspected_orphan(prop_ref_datum *prop_ref);
void prop_remove_tracking(long actor_index, long prop_ref_index);
void prop_state_new(prop_state *state);
void __tls_set_g_effect_data_allocator(void *new_address);
void prop_ref_reset_search(long prop_ref_index, bool update_dialogue_flags);
void actor_prop_abandon_search(long actor_index, long prop_ref_index, short reason);
long prop_ref_get_acknowledged_by_object_index(long actor_index, long object_index);
void prop_unacknowledge(long actor_index, long prop_ref_index);
short prop_get_audibility(long actor_index, long object_index, actor_position_data *sense_position, real_point3d *body_position, s_location *body_location, short line_of_sight);
bool prop_state_refresh(prop_state *state, long object_index, short stimulus, actor_position_data *position_data);
bool prop_acknowledge(long actor_index, long prop_ref_index, bool immediate);
void actor_stimulus_acknowledged_danger_zone(long actor_index, long prop_ref_index, bool new_prop);
long prop_ref_get_by_object_index(long actor_index, long object_index, bool acquire, e_clump_importance clump_importance);
bool prop_perceive(long actor_index, long object_index, short modality, e_prop_stimulus stimulus, short stimulus_decay_ticks,
    long current_prop_index, long friend_actor_index, long friend_prop_index);

union real_vector3d;

extern "C" void *prop_state_get_by_index(int owner_index);
extern "C" void prop_view_new(prop_view *view);
extern "C" bool prop_get_battle_vector(long prop_ref_index, real_vector3d *battle_vector_ref, bool *is_player_ref);
extern "C" bool tracking_data_cleanup(long actor_index, float tracking_weight);
extern "C" void actor_prop_update_new_position(long actor_index, long prop_ref_index, bool reset_search);
extern "C" void ai_handle_grenade_release(long unit_index, long grenade_object_index);
void __tls_set_g_hs_thread_deterministic_data_allocator(void *new_address);
void __tls_set_g_prop_ref_data_allocator(void *new_address);

struct boid_state;
struct s_flock_instance;
struct flock_datum;
struct flock_definition;

extern "C" void accumulate_danger_vector(flock_datum *flock, s_flock_instance *flock_instance, flock_definition *properties, boid_state *actor,
    const real_point3d *position, float *danger_total_ref, real_vector3d *normal_ref, bool ground_based, float *danger_throttle_scale);

#endif // AI_PROPS_H
