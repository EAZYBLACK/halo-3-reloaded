#ifndef GAME_PLAYER_CONTROL_H
#define GAME_PLAYER_CONTROL_H
#include "cache/restricted_memory_region_types.h"

// Functions defined in tu/blamlibxbox/player_control.cpp.

struct player_action;

float player_control_get_target_autoaim_level(long output_user_index);
short player_control_get_zoom_level(long output_user_index);
void __tls_set_g_player_control_globals_deterministic_allocator(void *new_address);
void __tls_set_g_player_control_globals_allocator(void *new_address);
void player_control_set_external_action(long output_user_index, const player_action *action);
void player_control_update(float world_seconds_elapsed, float game_seconds_elapsed);
void player_control_modify_desired_angles(long user_index, float delta_yaw, float delta_pitch, float world_seconds_elapsed, float game_seconds_elapsed);

struct s_player_control_state;

extern "C" bool player_control_machinima_available(void);
extern "C" bool player_control_get_machinima_camera_use_old_controls(void);
extern "C" void player_control_input_set_unit_index(long input_user_index, long unit_index);
extern "C" float player0_get_looking_pitch(void);
extern "C" void player_control_scale_all_input(float target_scale, float transition_seconds);
extern "C" void player_control_lock_gaze(long input_user_index, long point_ref, float max_velocity);
extern "C" void player_control_copy_state_from_unit(long unit_index, s_player_control_state *action);
extern "C" void player_control_propagate_output(long input_user_index);
float evaluate_piecewise_linear_function(short sample_count, float samples[], float input);
extern "C" void player_control_state_clear(s_player_control_state *action);
extern "C" void player_control_register_globals_tls_callback(void);
extern "C" void player_control_register_deterministic_tls_callback(void);
extern "C" void player_control_update_player(long player_index, long input_user_index, long input_controller_index,
	float world_seconds_elapsed, float game_seconds_elapsed);

template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
	&__tls_set_g_player_control_globals_allocator> t_player_control_globals_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
	&__tls_set_g_player_control_globals_deterministic_allocator> t_player_control_globals_deterministic_allocator;
extern t_player_control_globals_allocator g_player_control_globals_allocator;
extern t_player_control_globals_deterministic_allocator g_player_control_globals_deterministic_allocator;
extern "C" {
extern const char k_player_control_globals_allocation_name[];
extern const char k_player_control_deterministic_allocation_name[];
}

void player_control_initialize();
void player_control_initialize_for_new_map();

void player_control_dispose(void);
void player_control_dispose_from_old_map(void);
#endif // GAME_PLAYER_CONTROL_H
