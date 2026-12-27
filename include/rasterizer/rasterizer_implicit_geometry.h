#ifndef RASTERIZER_RASTERIZER_IMPLICIT_GEOMETRY_H
#define RASTERIZER_RASTERIZER_IMPLICIT_GEOMETRY_H
#include "cache/restricted_memory_region_types.h"

enum
{
    _implicit_type_cylinder = 0,
    _implicit_type_sphere,
    _implicit_type_box,
    k_implicit_type_count,
    k_implicit_geometry_box_sides,
    k_implicit_geometry_sphere_bands = 32
};

// Functions defined in tu/graphicslibxbox/rasterizer_implicit_geometry.cpp that other units call.

void initialize_circle_strip();
void __tls_set_g_rasterizer_implicit_geometry_data_allocator(void *new_address);
extern "C" void rasterizer_implicit_object_render_callback(const void *user_data, long user);
extern "C" void *submit_implicit_object(int object_index, const void *color, const void *transform);

template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_rasterizer_implicit_geometry_data_allocator> t_implicit_geometry_allocation_manager;
extern t_implicit_geometry_allocation_manager g_rasterizer_implicit_geometry_data_allocator;

extern "C" {
extern __declspec(thread) void *g_rasterizer_implicit_geometry_globals;
}
#endif
