#ifndef CACHE_RESTRICTED_MEMORY_REGIONS_EXTERNS_H
#define CACHE_RESTRICTED_MEMORY_REGIONS_EXTERNS_H
#include "render/scripted_exposure.h"
#include "render/render_player_view_globals.h"
#include "render/render_game_state.h"

// Region alias flags occupy the five TLS bytes immediately after the base table.
// Per-region alias flags (TLS 0x831df644), owned by restricted_memory_regions.cpp:
// March 2007 debug name and type (restricted_region_add_alias stores a byte per region).
extern __declspec(thread) bool g_restricted_alias[];

// These region allocations publish their address through shared TLS slots.
static __forceinline void *restricted_camera_fx_address() { return scripted_exposure_game_globals; }

static __forceinline void render_game_globals_set_address(void *address) { render_game_globals = (s_render_game_state *)address; }
static __forceinline void restricted_camera_fx_set_address(void *address) { scripted_exposure_game_globals = (s_scripted_exposure *)address; }

#include "cache/restricted_memory_regions.h"
typedef t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_render_game_globals_allocator> render_game_globals_allocation_manager;

#endif // CACHE_RESTRICTED_MEMORY_REGIONS_EXTERNS_H
