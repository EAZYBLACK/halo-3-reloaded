#ifndef ITEMS_PROJECTILE_FLAGS_H
#define ITEMS_PROJECTILE_FLAGS_H
// Projectile state flags; the perception-attached flag uses
// bit 3; preserve that separate spelling until its storage offset is reconciled.
enum e_projectile_flags
{
    _projectile_has_nonzero_angular_velocity_bit = 0,
    _projectile_tracer_bit = 1,
    _projectile_collided_once_on_floor_bit = 2,
    _projectile_attached_bit = 3,
    _projectile_stopped_after_collision_bit = 4,
    _projectile_counting_down_bit = 5,
    _projectile_already_super_exploded_bit = 6,
    _projectile_will_super_explode_bit = 7,
    _projectile_disable_deceleration_bit = 8,
    _projectile_has_created_material_detonation_effect_bit = 9,
    _projectile_boarding_bit = 10,
    _projectile_collided_once_anywhere_bit = 11,
    _projectile_detonated_bit = 12,
    _projectile_collided_with_simulation_object_bit = 13,
    _projectile_at_rest_on_early_mover_object_bit = 14,
    _projectile_super_combine_check_complete_bit = 15,
    _projectile_super_combine_on_detonation_bit = 16,
    _projectile_super_combine_from_networking_bit = 17,
    _projectile_ran_first_translate_bit = 18,
    _projectile_do_not_delete_bit = 19,
    _projectile_brute_grenade_oriented_bit = 20,
    _projectile_collided_with_invalid_material_bit = 21
};
#endif
