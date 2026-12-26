#ifndef GPU_PARTICLE_LIGHT_VOLUME_ALLOCATORS_H
#define GPU_PARTICLE_LIGHT_VOLUME_ALLOCATORS_H

#include "cache/restricted_memory_regions.h"

void __tls_set_g_light_volume_gpu_allocator(void *object);
void __tls_set_g_light_volume_row_gpu_allocator(void *address);
void __tls_set_g_beam_gpu_allocator(void *object);
void __tls_set_g_beam_row_gpu_allocator(void *object);

extern "C" {
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_light_volume_gpu_allocator> g_light_volume_gpu_main_allocator;
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_light_volume_row_gpu_allocator> g_light_volume_gpu_row_allocator;
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_beam_gpu_allocator> g_beam_gpu_allocator;
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_beam_row_gpu_allocator> g_beam_gpu_row_allocator;
}

#endif // GPU_PARTICLE_LIGHT_VOLUME_ALLOCATORS_H
