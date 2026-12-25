#ifndef PHYSICS_COLLISION_TEST_FLAGS_H
#define PHYSICS_COLLISION_TEST_FLAGS_H

#include <stddef.h>

// Collision test flags pair a collision mask with an object-type mask.
// March has no s_collision_test_flags or e_collision_test_flag instantiation.
struct s_collision_test_flags {
    unsigned long collision_flags;
    unsigned long object_flags;
};

static inline s_collision_test_flags collision_test_flags_new(unsigned long collision_flags, unsigned long object_flags)
{
    s_collision_test_flags result = { collision_flags, object_flags };
    return result;
}

typedef char collision_flags_size[(sizeof(s_collision_test_flags) == 8) ? 1 : -1];
typedef char collision_flags_object_offset[(offsetof(s_collision_test_flags, object_flags) == 4) ? 1 : -1];

// Named flag sets defined (with their startup initializers) in collisions.cpp and real_math.cpp.
extern s_collision_test_flags _collision_test_objects_all_types_flags;
extern s_collision_test_flags _collision_test_for_projectiles_flags;
extern s_collision_test_flags _collision_test_for_projectiles_fat_flags;
extern s_collision_test_flags _collision_test_for_melee_obstruction_flags;
extern s_collision_test_flags _collision_test_for_line_of_sight_obstruction_flags;
extern s_collision_test_flags _collision_test_for_damage_obstruction_flags;
extern s_collision_test_flags _collision_test_for_damage_flags;
extern s_collision_test_flags _collision_test_for_unit_access_obstruction_flags;
extern s_collision_test_flags _collision_test_for_biped_sight_position_offset_flags;
extern s_collision_test_flags _collision_test_unit_enter_seat_flags;
extern s_collision_test_flags _collision_test_footstep_effect_flags;
extern s_collision_test_flags _collision_test_fix_position_flags;
extern s_collision_test_flags k_movement_collision_flags;
extern s_collision_test_flags k_perception_collision_flags;
extern s_collision_test_flags k_collision_test_none;
extern s_collision_test_flags _collision_test_structure_geometry_flags;
extern s_collision_test_flags _collision_test_pathfinding_flags;
extern s_collision_test_flags _collision_test_environment_flags;
extern s_collision_test_flags _collision_test_for_vehicles_flags;

#endif // PHYSICS_COLLISION_TEST_FLAGS_H
