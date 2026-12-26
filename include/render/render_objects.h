#ifndef RENDER_RENDER_OBJECTS_H
#define RENDER_RENDER_OBJECTS_H

#include "cache/restricted_memory_region_types.h"
#include "objects/object_reference_types.h"
#include "math/real_math_types.h"
#include "sky_atm/atmosphere_fog_interface.h"

// Functions defined in tu/graphicslibxbox/render_objects.cpp.

void __tls_set_g_render_object_globals_allocator(void *new_address);
void render_objects_reset_render_state(long game_state_proc_flags);

template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_global_render_data_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_render_object_globals_allocator> g_render_object_globals_allocator;

struct render_lighting;

extern "C" bool object_get_render_model_instance_bitfield_visible(long object_index, void **instance_bitfield);
extern "C" void render_objects_set_hiz_stencil_state(void *memory);
class c_player_view;
extern "C" void render_objects_render_transparent_pass(c_player_view *view);
extern "C" long lighting_interface_setup_object_lighting_for_entry_point(const render_lighting *lighting, long result, long type);


extern "C" float render_objects_compute_falloff_weight(float p0, float p1, float p2, float p3);

union real_point3d;
struct s_object_render_context;

extern "C" void atmosphere_fog_interface_compute_cluster_weights(s_cluster_reference starting_cluster_reference, const real_point3d *eye_point);

// Set while the hierarchical-Z stencil pass is in use: render_albedo, c_object_renderer::render_static_lighting and the
// transparency pass set the hi-z stencil state only then.
extern "C" bool use_command_buffers;

#include "effects/screen_effect_settings.h"



#endif // RENDER_RENDER_OBJECTS_H
