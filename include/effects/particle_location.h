#ifndef EFFECTS_PARTICLE_LOCATION_H
#define EFFECTS_PARTICLE_LOCATION_H
#include "cache/restricted_memory_region_types.h"

// Functions defined in tu/blamlibxbox/particle_location.cpp that other units call.

extern "C" void particle_location_destroy(unsigned long location_index);
extern "C" bool g_particle_location_last_allocation_succeeded[];

void __tls_set_g_particle_location_data_array_allocator(void *new_address);

template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_location_data_array_allocator> g_particle_location_data_array_allocator;

struct s_particle_location_datum;
class c_particle_state_list;

extern "C" int particle_location_pulse(s_particle_location_datum *location, float delta_time, c_particle_state_list *particle_states);
extern "C" long particle_location_create(unsigned char priority, long parent_system_index, unsigned long random_seed);

#endif // EFFECTS_PARTICLE_LOCATION_H
