#ifndef PHYSICS_BREAKABLE_SURFACES_H
#define PHYSICS_BREAKABLE_SURFACES_H

// Functions defined in tu/blamlibxbox/breakable_surfaces.cpp.

struct s_breakable_surface_set;
struct s_damage_data;

long breakable_surface_get_surface_set_count(long structure_bsp_index, long instanced_geometry_instance_index);
struct s_breakable_surface_set * breakable_surface_get_first_set(long structure_bsp_index, long instanced_geometry_instance_index);
void breakable_surfaces_reset(void);
bool breakable_surface_extant(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index, long breakable_surface_index);
void breakable_surface_render_cracks(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index);
void breakable_surface_damage(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index, long breakable_surface_index, const s_damage_data *damage_data, long seed_surface_index);

union real_point3d;
struct s_location;

extern "C" void breakable_surface_damage_area_of_effect(const s_location *location, const real_point3d *epicenter, float radius);
extern "C" bool scenario_soft_ceilings_object_is_on_kill_surface(long object_index);
extern "C" void breakable_surfaces_update(void);

union real_vector3d;

extern "C" void breakable_surface_particle_initialize(long breakable_surface_event_index, real_point3d *position, real_vector3d *velocity);

struct real_matrix4x3;
struct s_breakable_surface_hash;
struct collision_bsp;

void __tls_set_g_breakable_surface_globals_allocator(void *new_address);
extern "C" void breakable_surfaces_dispose(void);
extern "C" void breakable_surfaces_initialize_for_new_map(void);
extern "C" void breakable_surfaces_dispose_from_old_map(void);
extern "C" unsigned char breakable_surface_valid(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index, long breakable_surface_index, long surface_index);
extern "C" void breakable_surface_flags_internal_set(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index, long breakable_surface_index, long surface_value);
extern "C" void breakable_surfaces_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask);
extern "C" unsigned char is_surfaces_shortest_edge(collision_bsp *bsp, long surface_index, long test_edge_index);
extern "C" long breakle_surface_impact_decal_allocate(void);
extern "C" real_matrix4x3 *breakable_surface_get_collision_bsp(long structure_bsp_index, long instanced_geometry_instance_index, const void **transform);
extern "C" void breakable_surface_break(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index, long breakable_surface_index, long seed_surface_index,
    const real_point3d *damage_epicenter, const s_location *damage_location, const real_vector3d *impact_vector);
extern "C" float get_surface_area(collision_bsp *bsp, long collision_surface_index, float scale);
extern "C" bool additive_hash_add_element(s_breakable_surface_hash *hash, long first_hash, long second_hash, unsigned short key, long value);
extern "C" void breakable_surface_create_impact_decal(const real_point3d *point, long structure_bsp_index, long instance_geometry_index, long surface_index);
void breakable_surface_break_unsupported_surfaces(long structure_bsp_index, long instance_geometry_index, long breakable_surface_set_index, long seed_surface_index, collision_bsp *bsp,
    const unsigned long *supported_surface_bitvector, const real_point3d *damage_epicenter, const s_location *damage_location);
extern "C" void breakable_surface_break_unsupported_surfaces(long structure_bsp_index, long instanced_geometry_instance_index, long seed_surface_index,
    const real_point3d *damage_epicenter, const s_location *damage_location);
extern "C" void breakable_surfaces_update_support(void);

union real_rectangle3d;
struct s_breakable_surfaces_list;

extern "C" void breakable_surface_surface_list_calculate(s_breakable_surfaces_list *surfaces, real_rectangle3d *bounds, long seed_surface_index, long breakable_surface_set_index,
    const unsigned long *broken_surfaces_flags, float *area, float transform_scale, collision_bsp *bsp);


// Shared declarations used by breakable_surfaces.cpp.
void __tls_set_g_breakable_surface_set_broken_event_allocator(void *new_address);

void breakable_surfaces_initialize(void);
void breakable_surfaces_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask);

#endif // PHYSICS_BREAKABLE_SURFACES_H
