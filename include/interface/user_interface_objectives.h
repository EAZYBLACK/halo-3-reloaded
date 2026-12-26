#ifndef INTERFACE_USER_INTERFACE_OBJECTIVES_H
#define INTERFACE_USER_INTERFACE_OBJECTIVES_H
#include "cache/restricted_memory_region_types.h"

// Functions defined in tu/interfacelibxbox/user_interface_objectives.cpp.

template<long k_maximum_count> class c_static_wchar_string;
void user_interface_build_primary_objectives_text(c_static_wchar_string<256> *objective_text);
void user_interface_build_secondary_objectives_text(c_static_wchar_string<256> *objective_text);

void __tls_set_g_player_control_globals_deterministic_allocator(void *new_address);
void __tls_set_g_objectives_allocator(void *new_address);
long primary_objectives_string_id_from_index(long index);
long secondary_objectives_string_id_from_index(long index);

// Named allocator object defined in user_interface_objectives.cpp.
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_objectives_allocator> g_objectives_allocator;

// values of s_current_objective_state::primary_objective_states, s_current_objective_state::secondary_objective_states
enum e_objective_state
{
    _objective_state_hidden = 0,
    _objective_state_unavailable,
    _objective_state_shown,
    _objective_state_completed,
    k_objective_state_count
};

// How far along each campaign objective is, for the list in the pause menu (0 hidden, 1 unavailable, 2 shown, 3 done).
struct s_current_objective_state
{
    signed char primary_objective_states[10];
    signed char secondary_objective_states[10];
};
extern "C" __declspec(thread) s_current_objective_state *g_objectives;
extern "C" const wchar_t k_objectives_line_break[];
#endif // INTERFACE_USER_INTERFACE_OBJECTIVES_H
