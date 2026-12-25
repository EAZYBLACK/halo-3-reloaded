#ifndef RENDER_RENDER_OBJECTS_H
#define RENDER_RENDER_OBJECTS_H

#include "objects/object_reference_types.h"
#include "math/real_math_types.h"

// Functions defined in tu/graphicslibxbox/render_objects.cpp.

void __tls_set_g_render_object_globals_allocator(void *allocator);
void render_objects_reset_render_state(long unused);

template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<4, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_render_object_globals_allocator> g_render_object_globals_allocator;

struct render_lighting;

extern "C" bool object_get_render_model_instance_bitfield_visible(long object_index, void **out_address);
extern "C" void render_objects_set_hiz_stencil_state(void *memory);
class c_player_view;
extern "C" void render_objects_render_transparent_pass(c_player_view *view);
extern "C" long lighting_interface_setup_object_lighting_for_entry_point(const render_lighting *lighting, long result, long type);


extern "C" float render_objects_compute_falloff_weight(float p0, float p1, float p2, float p3);

union real_point3d;
struct s_object_render_context;

extern "C" void atmosphere_fog_interface_compute_cluster_weights(s_cluster_reference cluster_reference, const real_point3d *point);

// Set while the hierarchical-Z stencil pass is in use: render_albedo, player_view_render_opaque_objects and the
// transparency pass set the hi-z stencil state only then.
extern "C" bool g_render_hiz_stencil_enabled;

#include "effects/screen_effect_settings.h"

extern "C" void *render_objects_get_cluster_element(s_cluster_reference reference, const char **out_name);


#endif // RENDER_RENDER_OBJECTS_H
