#ifndef AI_AI_FLOCKS_H
#define AI_AI_FLOCKS_H

// Functions defined in tu/ailibxbox/ai_flocks.cpp.

#include "math/real_math_types.h"

// Perlin-noise wander state (perlin_state_update): flock boids and swarm creatures (swarm_creature_state::perlin).
struct s_perlin_state {
    short random_offset_total_ticks;
    short random_offset_ticks;
    real_point3d random_offset;
    real_point3d previous_random_offset;
};

void perlin_state_update(s_perlin_state *perlin, float offset_scale, float offset_period_min, float offset_period_max, bool ground_based, real_point3d *offset_ref);
void flocks_handle_weapon_detonation(real_point3d *position);
void flock_handle_creature_delete(long creature_index);
long flock_get_by_name(long flock_name);
extern "C" void flocks_dispose_from_old_structure_bsp(long deactivating_structure_bsp_mask);
extern "C" void flocks_dispose_from_bsp_mask(unsigned long mask);
extern "C" void flock_handle_creature_death(long creature_index);
extern "C" void flocks_dispose_from_old_map();
extern "C" void flock_unperch(long flock_index);
extern "C" void flocks_update(void);

struct creature_datum;
struct flock_boid_iterator {
    long next_boid_index;
    long boid_index;
};

creature_datum *flock_boid_iterator_next(flock_boid_iterator *iterator);
bool flock_volume_test_point(long flock_index, real_point3d *position, float radius);
extern "C" bool flock_place(long flock_instance_index);
extern "C" void flock_update_targets(long flock_index);
extern "C" void boid_update_target(long flock_index, long creature_index);
void boid_update(long flock_index, long creature_index);

struct s_flock_instance;

void boundary_force_bounding_volume(s_flock_instance *instance, real_point3d *point, float *strength, real_vector3d *force, bool horizontal_only, bool *moved);

#endif // AI_AI_FLOCKS_H
