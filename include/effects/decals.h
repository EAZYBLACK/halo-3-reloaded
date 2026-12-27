#ifndef EFFECTS_DECALS_H
#define EFFECTS_DECALS_H


struct s_render_geometry;

void render_mesh_part_no_material(const s_render_geometry *geometry, long mesh_index, long part_index, unsigned long *subpart_bitvector);


// Functions defined in tu/blamlibxbox/decals.cpp.

void __tls_set_g_contrail_location_allocator(void *new_address);
void __tls_set_g_leaf_system_data_allocator(void *new_address);

union real_point3d;
union real_vector3d;
struct s_cluster_reference;
struct s_decals_cluster_request;

extern "C" void decal_system_remove_cluster_from_pvs(const s_cluster_reference *cluster_ref);
extern "C" void decals_add_visible_system_decals(const s_decals_cluster_request *request);
extern "C" long decal_system_create_at_index(unsigned char priority, long datum_index, long definition_index, long ignore_object_index, bool preplaced,
    const real_point3d *origin, const real_vector3d *projection_forward, const real_vector3d *projection_up);

class c_decal;
class c_decal_system;
void __tls_set_g_decal_counts_allocator(void *new_address);
#include "cache/restricted_memory_regions.h"
#include "effects/decal_system_types.h"
typedef t_restricted_allocation_manager<k_global_render_data_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_decal_counts_allocator> s_decals_restricted_allocation;
extern s_decals_restricted_allocation g_decal_counts_allocator;
extern "C" void *decals_reserve_counts_memory(s_decals_restricted_allocation *allocation, const char *name, const char *type, unsigned int size);
void __tls_set_g_decal_array_allocator(void *new_address);
extern "C" void decal_destroy(long datum_index);
extern "C" void decals_add_decal_to_render_list(const c_decal *decal);



#endif // EFFECTS_DECALS_H
