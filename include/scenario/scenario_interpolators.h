#ifndef SCENARIO_SCENARIO_INTERPOLATORS_H
#define SCENARIO_SCENARIO_INTERPOLATORS_H
#include "cache/restricted_memory_region_types.h"

// Functions defined in tu/blamlibxbox/scenario_interpolators.cpp.

struct s_scenario_interpolator_state;

float scenario_interpolator_time_fraction_smooth(float time_fraction);
void scenario_interpolators_frame_update(float delta);
s_scenario_interpolator_state *scenario_get_interpolator_state(long name_id, long *out_index);
float scenario_interpolator_evaluate_at(long interpolator_index, float value_in);
long hs_interpolator_start(long name_id, float final_value, float time_to_reach_final_value);
float hs_interpolator_get_current_value(long name_id, bool use_function);
float hs_interpolator_evaluate_at_time_fraction(long name_id, float time_fraction_in, bool use_function);
float hs_interpolator_evaluate_at_time(long name_id, float time_in, bool use_function);
float hs_interpolator_evaluate_at_time_delta(long name_id, float time_delta, bool use_function);
void __tls_set_g_scenario_interpolator_globals_allocator(void *new_address);
void scenario_interpolators_initialize(void);
void scenario_interpolators_dispose(void);
void scenario_interpolators_initialize_for_new_map(void);

// Named allocator objects owned by this unit.
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
extern t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_scenario_interpolator_globals_allocator> g_scenario_interpolator_globals_allocator;

void scenario_interpolators_dispose_from_old_map(void);

#endif // SCENARIO_SCENARIO_INTERPOLATORS_H
