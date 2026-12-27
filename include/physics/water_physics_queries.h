#ifndef PHYSICS_WATER_PHYSICS_QUERIES_H
#define PHYSICS_WATER_PHYSICS_QUERIES_H

class phys_bvh_bytecode;
class phys_sphere;
class phys_bvh_primitive_info;
template<class T> class phys_array;

extern "C" void phys_bvh_sphere_vm_query_sphere(const phys_bvh_bytecode *code, const phys_sphere &sphere, phys_array<phys_bvh_primitive_info> *hits);
// PC port: tu/objectslibxbox/objects.cpp defines this returning bool (1-byte %al on i686);
// declaring it long left upper 24 bits of %eax dirty with object_index, breaking water physics.
extern "C" bool water_physics_object_material_physics_drag_class_get(long object_index);

#include "game/game_time_types.h"
#include "cache/restricted_address.h"
#include "objects/object_header_data.h"
#include "physics/impact.h"
#include "physics/physics_constants_globals.h"

enum e_material_physics_drag_class
{
    _material_physics_drag_default = 0,
    _material_physics_drag_unit,
    k_material_physics_drag_count
};
struct s_data_array;
extern "C" {
extern __declspec(thread) s_data_array *g_impact_data;
extern __declspec(thread) s_data_array *g_impact_array_data;
}


extern "C" {
#ifdef HALO3_64BIT
int material_effect_create_effects(long *, const real_point3d *, const real_vector3d *, const real_vector3d *, const long *, const void *);
#else
int material_effect_create_effects(long *, const real_point3d *, const real_vector3d *, const real_vector3d *, const long *, long);
#endif
void impact_initialize_contact_description(c_impact::s_contact_description *, long, bool, long, long, c_global_material_type,
    long, long, c_global_material_type, const real_point3d *, const real_vector3d *, long, const void *);
long impact_new(const c_impact::s_contact_description *, long);
}

#endif // PHYSICS_WATER_PHYSICS_QUERIES_H
