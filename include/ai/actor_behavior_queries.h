#ifndef AI_ACTOR_BEHAVIOR_QUERIES_H
#define AI_ACTOR_BEHAVIOR_QUERIES_H

struct firing_position;
union real_vector3d;

extern "C" short actor_get_available_firing_positions(long actor_index, firing_position *fp_array, long max_firing_positions, void *evaluation_context);
extern "C" bool actor_move_try_evasion_vector(
    long actor_index, real_vector3d *evasion_vector, float evade_distance, float maximum_ledge_height, bool *evasion_is_ledge_reference, float *collision_t);

#endif
