#ifndef AI_AI_ORDERS_H
#define AI_AI_ORDERS_H
#include "cache/restricted_memory_region_types.h"

// Which of the two decoded movie pictures the renderer should draw, and the movie frame it holds.
struct s_bink_shared_game_state
{
    long texture_index_to_render;
    long last_updated_frame;
};
extern "C" { extern __declspec(thread) s_bink_shared_game_state *bink_game_state; }

// Functions defined in tu/ailibxbox/ai_orders.cpp.

void __tls_set_g_bink_globals_allocator(void *new_address);

template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_update_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0), &__tls_set_g_bink_globals_allocator> g_bink_globals_allocator;

#endif // AI_AI_ORDERS_H
