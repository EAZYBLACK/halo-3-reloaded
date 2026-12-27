#ifndef AI_ACTOR_STIMULUS_H
#define AI_ACTOR_STIMULUS_H

#include "ai/behavior_stimulus_types.h"

// Functions defined in tu/ailibxbox/actor_stimulus.cpp.

union real_vector3d;

void actor_stimulus_allegiance_update(long actor_index, long prop_ref_index);
void actor_stimuli_update(long actor_index);
void actor_stimulus_prop_acknowledged(long actor_index, long prop_ref_index, bool first_acknowledgement);
void actor_stimulus_tracking_or_locking(long actor_index, long tracking_object_index, short flags);
void actor_stimulus_switched_danger_zone(long actor_index, long object_index);
void actor_stimulus_damage(long actor_index, short, long damage_aftermath_flags, long prop_index, float, const real_vector3d *damage_velocity);
void actor_stimulus_heard_shooting(long actor_index, long prop_ref_index, long actor_source_index);
void actor_stimulus_prop_just_killed(long actor_index, long prop_ref_index, long actor_source_index);
void actor_stimulus_vehicle_eviction(long actor_index, long player_index);
void prop_orphan(long actor_index, long orphan_prop_index, bool force_update);
void actor_stimulus_prop_sighted(long actor_index, long prop_ref_index, unsigned char initial);
void actor_stimulus_friend_body_sighted(long actor_index, long prop_ref_index);
bool stimulus_register(long actor_index, e_behavior_stimulus stimulus_type, short ticks, short desire);

#endif // AI_ACTOR_STIMULUS_H
