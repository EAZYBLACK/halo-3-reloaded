#ifndef RENDER_RENDER_OBJECTS_STATIC_LIGHTING_H
#define RENDER_RENDER_OBJECTS_STATIC_LIGHTING_H

#include "cache/restricted_memory_region_types.h"
#include "effects/transparent_sort_layer_types.h"
#include "math/real_math_trigonometry.h"
#include "render/render_transparents.h"

// Functions defined in tu/graphicslibxbox/render_objects_static_lighting.cpp.

union real_point3d;
struct render_lighting;
struct s_lod_transparency;

void interpolate_scalar(float *value, float target, float rate);
bool render_object_is_first_person(long user_index, long object_index);
long object_get_cached_render_state(long object_index);
void render_object_update_change_colors(long object_index, bool force_update);
void render_object_invalidate_render_state(long object_index);
void __tls_set_g_cached_object_render_states_allocator(void *new_address);

template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cached_object_render_states_allocator> g_cached_object_render_states_allocator;
render_lighting *object_update_cached_render_lighting(long object_index, float level_of_detail_pixels);
void render_object_calculate_lod_transparency(long object_index, const real_point3d *object_center, float, long object_type,
    bool dead_biped, bool potentially_has_shadow, s_lod_transparency *out_transparency);
extern "C" const render_lighting *object_get_cached_render_lighting(long object_index);



struct s_geometry_sample;

extern "C" void cinematic_sh_lighting_interface_apply_cinematic_lighting(long object_index, render_lighting *lighting);
extern "C" bool lights_prepare_for_object_static_new(long object_index, bool does_not_have_valid_sample, s_geometry_sample *lighting_sample, long has_valid_lighting_before);
extern "C" void object_refresh_lighting(long render_state_index, long object_index, float level_of_detail_pixels);
extern "C" void visibility_render_objects_compute_lod_transparency(long object_index, float distance, unsigned char *desired_transparency);

// Data defined in tu/graphicslibxbox/render_objects_static_lighting.cpp that other units use.

struct s_render_object_first_person_globals;

extern s_render_object_first_person_globals render_object_globals;

struct real_plane3d;

// match: 0x1729c8: noalias keeps the 0x980 frame, r14/r15 global coloring and __savefpr_22 spills in submit_visibility

extern "C" render_lighting g_fallback_render_lighting;

extern "C" float g_render_object_time_fade_scale;

#endif // RENDER_RENDER_OBJECTS_STATIC_LIGHTING_H
