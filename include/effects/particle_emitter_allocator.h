#ifndef EFFECTS_PARTICLE_EMITTER_ALLOCATOR_H
#define EFFECTS_PARTICLE_EMITTER_ALLOCATOR_H
#include "cache/restricted_memory_regions.h"

void __tls_set_g_particle_emitter_data_array_allocator(void *new_address);
template<> void t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_emitter_data_array_allocator>::deallocate(void *allocation);

typedef t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_emitter_data_array_allocator> c_particle_emitter_allocation_manager;
extern c_particle_emitter_allocation_manager g_particle_emitter_allocator;

#endif
