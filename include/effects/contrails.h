#ifndef EFFECTS_CONTRAILS_H
#define EFFECTS_CONTRAILS_H
#include "cache/restricted_memory_region_types.h"

// Functions defined in tu/blamlibxbox/contrails.cpp.

void __tls_set_g_effect_lightprobe_slot_data_allocator(void *new_address);
void __tls_set_g_beam_location_allocator(void *new_address);
void __tls_set_g_particle_emitter_gpu_data_array_allocator(void *object);

template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_emitter_gpu_data_array_allocator> g_particle_emitter_gpu_allocator;

class c_contrail_location;
class c_contrail_states;
struct real_matrix4x3;

extern "C" void contrail_system_initialize_for_game();
struct s_game_non_bsp_zone_set;
class c_scenario_resource_registry;
extern "C" void contrail_system_prepare_for_non_bsp_zone_set_switch(const s_game_non_bsp_zone_set *old_non_bsp_zone_set, const s_game_non_bsp_zone_set *new_non_bsp_zone_set,
    c_scenario_resource_registry *pending_zone_registry);
extern "C" void contrail_location_move_to(c_contrail_location *location, float delta_time, const real_matrix4x3 *matrix);
extern "C" void contrail_location_pulse(c_contrail_location *location, float delta_time, bool force_profile, c_contrail_states *contrail_states);
extern "C" void light_volume_systems_frame_advance_all(float delta_time);

class c_light_volume;
class c_light_volume_states;
class c_light_volume_system;

extern "C" void light_volume_frame_advance(c_light_volume *light_volume, float delta_time, c_light_volume_states *light_volume_states);
extern "C" void contrail_system_destroy(long datum_index);
void __tls_set_g_contrail_allocator(void *new_address);
void __tls_set_g_tracking_data_allocator(void *new_address);
extern "C" void contrail_gpu_initialize_for_game(void);
extern "C" void light_volume_system_frame_advance(c_light_volume_system *system, float delta_time);

#endif // EFFECTS_CONTRAILS_H
