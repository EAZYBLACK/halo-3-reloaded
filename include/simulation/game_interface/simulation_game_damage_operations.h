#ifndef SIMULATION_GAME_INTERFACE_SIMULATION_GAME_DAMAGE_OPERATIONS_H
#define SIMULATION_GAME_INTERFACE_SIMULATION_GAME_DAMAGE_OPERATIONS_H

struct s_damage_owner;
union real_point3d;
struct s_location;
extern "C" void object_deplete_shield(long object_index, bool depleted, const s_damage_owner *owner);
extern "C" void distributed_client_breakable_surface_damage_effect(long structure_bsp_index, long instanced_geometry_instance_index, long seed_surface_index, const real_point3d *epicenter,
    const s_location *location);

#endif
