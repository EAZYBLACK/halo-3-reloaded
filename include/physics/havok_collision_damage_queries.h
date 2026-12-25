#ifndef PHYSICS_HAVOK_COLLISION_DAMAGE_QUERIES_H
#define PHYSICS_HAVOK_COLLISION_DAMAGE_QUERIES_H

struct s_collision_damage_definition;
union real_point3d;
class c_global_material_type;

bool havok_collision_damage_apply_absolute_damage(const s_collision_damage_definition *collision_damage_a, const real_point3d *origin,
    long object_index_a, float object_velocity_magnitude_a, c_global_material_type material_type_b, float environment_acceleration_maximum, float object_acceleration_maximum, bool received_game_damage,
    long game_damage_owner_object_index);

#endif // PHYSICS_HAVOK_COLLISION_DAMAGE_QUERIES_H
