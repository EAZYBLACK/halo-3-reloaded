#ifndef RENDER_RENDER_WATER_ALLOCATORS_H
#define RENDER_RENDER_WATER_ALLOCATORS_H

#include "cache/restricted_memory_region_types.h"
#include "cache/restricted_memory.h"
#include "render/render_water.h"

typedef t_restricted_allocation_manager<k_game_state_shared_region,
    static_cast<void (*)(void *)>(0),
    static_cast<void (*)(void *)>(0),
    &__tls_set_g_water_interaction_event_allocator> water_allocation_manager;
extern water_allocation_manager g_water_interaction_event_allocator;

#endif
