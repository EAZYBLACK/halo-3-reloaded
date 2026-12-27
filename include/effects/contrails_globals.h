#ifndef EFFECTS_CONTRAILS_GLOBALS_H
#define EFFECTS_CONTRAILS_GLOBALS_H

#include "effects/contrail_profile.h"
#include "effects/contrail_profile_data.h"

#include "cache/restricted_memory_regions.h"
#include "effects/contrails.h"
#include "math/real_math_types.h"

class c_contrail;

extern "C" void contrail_extend(c_contrail *contrail, unsigned long priority, c_contrail_states *contrail_states, bool temporary,
    const real_point3d *direction, float extend_by);

// Address tags stay in contrails.cpp.
extern "C" {
}

extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_system_allocator> g_contrail_system_allocator;
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_location_allocator> g_contrail_location_allocator;
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_allocator> g_contrail_allocator;
extern t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_profile_allocator> g_contrail_profile_allocator;

extern "C" {
extern bool g_contrail_profile_last_allocation_succeeded;
extern bool g_contrail_last_allocation_succeeded[3];
extern bool g_contrail_system_last_allocation_succeeded[3];
extern bool g_contrail_location_last_allocation_succeeded[3];
}

#endif // EFFECTS_CONTRAILS_GLOBALS_H
