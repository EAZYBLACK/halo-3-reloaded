#ifndef EFFECTS_LIGHT_VOLUME_ALLOCATOR_GLOBALS_H
#define EFFECTS_LIGHT_VOLUME_ALLOCATOR_GLOBALS_H

#include "cache/restricted_memory_regions.h"
#include "effects/beams.h"
#include "effects/light_volume_allocators.h"


typedef t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_light_volume_location_allocator> t_light_volume_location_allocator;
extern t_light_volume_location_allocator g_light_volume_location_allocator;

typedef t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_light_volume_allocator> t_light_volume_allocator;
extern t_light_volume_allocator g_light_volume_allocator;

typedef t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_beam_system_allocator> t_beam_system_allocator;
extern t_beam_system_allocator g_beam_system_allocator;

typedef t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_beam_location_allocator> t_beam_location_allocator;
extern t_beam_location_allocator g_beam_location_allocator;

typedef t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_beam_allocator> t_beam_allocator;
extern t_beam_allocator g_beam_allocator;

#endif // EFFECTS_LIGHT_VOLUME_ALLOCATOR_GLOBALS_H
