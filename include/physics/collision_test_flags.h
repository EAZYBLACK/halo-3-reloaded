#ifndef PHYSICS_COLLISION_TEST_FLAGS_H
#define PHYSICS_COLLISION_TEST_FLAGS_H

#include <stddef.h>

// bits of s_collision_test_flags::object_flags
enum e_collision_test_objects_flag
{
    _collision_test_objects_bit = 0,
    _collision_test_objects_first_type_bit,
    _collision_test_objects_vehicles_bit,
    _collision_test_objects_weapons_bit,
    _collision_test_objects_equipment_bit,
    _collision_test_objects_terminals_bit,
    _collision_test_objects_projectiles_bit,
    _collision_test_objects_scenery_bit,
    _collision_test_objects_machines_bit,
    _collision_test_objects_controls_bit,
    _collision_test_objects_sound_scenery_bit,
    _collision_test_objects_crates_bit,
    _collision_test_objects_creatures_bit,
    _collision_test_objects_giants_bit,
    _collision_test_objects_effect_scenery_bit
};

// bits of s_collision_test_flags::collision_flags
enum e_collision_test_flag
{
    _collision_test_structure_bit = 0,
    _collision_test_media_bit,
    _collision_test_soft_ceilings_bit,
    _collision_test_instanced_geometry_bit,
    _collision_test_render_only_bsps_bit,
    _collision_test_ignore_child_objects_bit,
    _collision_test_ignore_nonpathfindable_objects_bit,
    _collision_test_ignore_non_flight_blocking_bit,
    _collision_test_ignore_cinematic_objects_bit,
    _collision_test_ignore_dead_bipeds_bit,
    _collision_test_ignore_geometry_that_ignores_aoe_bit,
    _collision_test_front_facing_surfaces_bit,
    _collision_test_back_facing_surfaces_bit,
    _collision_test_ignore_two_sided_surfaces_bit,
    _collision_test_ignore_invisible_surfaces_bit,
    _collision_test_ignore_breakable_surfaces_bit,
    _collision_test_allow_early_out_bit,
    _collision_test_try_to_keep_location_valid_bit,
    _collision_test_ignore_non_prt_objects_bit,
    _collision_test_ignore_non_collision_model_physics_bit,
    _collision_test_ignore_non_camera_camera_collision_bit,
    _collision_test_ignore_invisible_to_projectile_aiming_bit
};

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
