#ifndef AI_COMBAT_RANGE_H
#define AI_COMBAT_RANGE_H

#include "math/real_math_types.h"

class c_combat_range {
public:
    __forceinline c_combat_range();
    __forceinline void add_actors_from_task(short objective_index, short task_index);
    __forceinline void add_actors_from_squad_task(long squad_index);
    __forceinline void set_custom_weapon_range(float minimum, float maximum, float firing_max);
    __forceinline void set_target_danger_radius(float radius);
    __forceinline void set_target(real_point3d *target_point);
    __forceinline void set_target(real_point3d *target_point, float danger_radius);
    void add_actor(long actor_index);
    bool place_actor(long actor_index);
    bool set_constraints_from_task(short objective_index, short task_index);
    __forceinline bool set_target_from_actor(long actor_index);

    __forceinline bool set_weapon_range_from_actor(long actor_index);

    __forceinline void set_constraints_from_actor(long actor_index);

    __forceinline void get_constraints(short standing, float *constraints_min_out, float *constraints_max_out);


    __forceinline void set_constraints(float constraints_min, float constraints_max);

    __forceinline void set_leader_constraints(float leader_constraints_min, float leader_constraints_max);

    float m_weapon_range_min;
    float m_weapon_range_max;
    float m_firing_range_max;
    bool m_weapon_range_valid;
    float m_target_danger_radius;
    bool m_target_danger_valid;
    real_point3d m_target_point;
    bool m_target_valid;
    float m_constraints_min;
    float m_constraints_max;
    bool m_constraints_valid;
    float m_leader_constraints_min;
    float m_leader_constraints_max;
    bool m_leader_constraints_valid;
    short m_follower_count;
    float m_max_leader_dist;
    float m_follower_min_range;
    float m_follower_max_range;
    long m_leader_index;
    float m_range_max_outer;
    float m_range_max_inner;
    float m_range_ideal;
    float m_range_min_inner;
    float m_range_min_outer;
    float m_range_max_firing;
};

// Functions defined in tu/ailibxbox/combat_range.cpp that other units call.

extern "C" bool combat_range_get_actor_weapon_bounds(long actor_index, float *range_min, float *range_max, float *firing_range_max);

#endif // AI_COMBAT_RANGE_H
