#ifndef PHYSICS_HAVOK_GROUP_TYPES_H
#define PHYSICS_HAVOK_GROUP_TYPES_H

enum e_havok_group
{
    _havok_group_default = 0,
    _havok_group_environment,
    _havok_group_only_collide_with_environment,
    _havok_group_crates,
    _havok_group_small_crates,
    _havok_group_super_collidable_crates,
    _havok_group_item,
    _havok_group_collidable_item,
    _havok_group_gravity_lift,
    _havok_group_machines,
    _havok_group_early_mover_machines,
    _havok_group_bipeds,
    _havok_group_dead_bipeds,
    _havok_group_super_collidable_ragdoll_bipeds,
    _havok_group_ragdoll_bipeds,
    _havok_group_vehicles,
    _havok_group_huge_vehicles,
    _havok_group_expensive_plant,
    _havok_group_small_expensive_plant,
    _havok_group_proxy,
    _havok_group_vehicle_friction_points,
    _havok_group_creatures,
    _havok_group_projectiles,
    _havok_group_behemoth,
    _havok_group_dynamic_scenery
};

#endif // PHYSICS_HAVOK_GROUP_TYPES_H
