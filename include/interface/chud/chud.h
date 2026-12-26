#include "main/game_tick_time_samples.h"
#include "effects/effect_runtime_storage.h"
#ifndef INTERFACE_CHUD_CHUD_H
#define INTERFACE_CHUD_CHUD_H

struct s_chud_globals_definition;
extern s_chud_globals_definition *chud_globals;
extern "C" bool chud_contain_turbulence;

// Functions defined in tu/interfacelibxbox/chud.cpp.

void chud_set_player_training_text(long user_index, wchar_t *text);
long chud_compute_unit_backpack_weapon_index(long unit_index);
void __tls_set_g_chud_persistent_user_data_allocator(void *new_address);
void __tls_set_g_beam_row_gpu_allocator(void *object);
void chud_motion_sensor_invalidate(long user_index);
void chud_draw_screen(long user_index);

union real_point3d;
struct s_chud_curvature_info;
typedef s_chud_curvature_info chud_table_entry;
union real_euler_angles2d;
union real_vector3d;

extern "C" long chud_get_active_skin_index(long user_index);
extern "C" chud_table_entry *chud_compute_curvature_info(long user_index, long current_resolution);
extern "C" float chud_get_scoreboard_fade(long user_index);
extern "C" long chud_get_current_resolution(long user_index);
extern "C" void chud_apply_distortion(int width, int height);
extern "C" void chud_picked_up_ammunition(long user_index, long weapon_definition_index, short count);
extern "C" void chud_picked_up_grenade(long user_index, long grenade_definition_index);
extern "C" void chud_set_campaign_objective(const wchar_t *text, float up_time_seconds);
extern "C" void chud_texture_cam_set(bool value);
extern "C" void chud_stop_screen_effect(void);
extern "C" void cortana_effect_play(long activation_name);
extern "C" void chud_point_tracker_clamp_target_vector_to_cone(const real_vector3d *target_vector, const real_vector3d *cone_vector, const real_euler_angles2d *cone_center_angles,
    float cone_angle, real_vector3d *out_vector, float *behind_us_yaw_sign);
extern "C" float cortana_effect_get_fov_scale(void);
extern "C" float chud_get_cinematic_fade(void);
extern "C" void chud_draw_turbulence(long user_index);
extern "C" unsigned char chud_draw_begin(long user_index, float global_hud_alpha, bool setup_cortana_effect, bool drawing_saved_film);

class c_chud_cortana_effect;
class c_chud_persistent_user_data;
class c_chud_update_user_data;
struct s_campaign_metagame_interface_state;
struct s_saved_film_hud_interface_state;
struct s_chud_widget_base;
struct s_chud_widget_collection;

extern "C" long chud_get_active_skin_type(long user_index);
void chud_get_widget_collection_and_definition(long chud_definition_index, long collection_index, long widget_index, s_chud_widget_collection **widget_collection,
    s_chud_widget_base **widget_definition, bool *is_text_widget);
extern "C" bool chud_compute_curve_value_3d(void *curve, unsigned long frame, bool smooth, real_point3d *out);
extern "C" void chud_get_saved_film_progress(s_saved_film_hud_interface_state *progress);
extern "C" void chud_persistent_user_data_initialize(c_chud_persistent_user_data *data, long user_index);
extern "C" bool campaign_metagame_get_hud_interface_state(long user_index, s_campaign_metagame_interface_state *state_data);
extern "C" bool chud_should_draw_motion_sensor(long user_index);
extern "C" void chud_cortana_effect_begin_frame(c_chud_cortana_effect *effect, long user_index);

struct s_cortana_effect_3d;
union real_point2d;

extern "C" void chud_compute_follower_value_2d(s_cortana_effect_3d *follower, unsigned long frame, real_point2d *position, real_point3d *offset,
    real_point3d *secondary);

class c_chud_state_allocator;
struct s_tentacle_config;

extern "C" c_chud_state_allocator g_cortana_globals_allocator;
extern "C" s_tentacle_config g_tentacle_config;
extern bool chud_cortana_debug;
extern "C" bool chud_debug_metagame;
extern "C" long g_chud_debug_medal_counter;
extern "C" real_point2d g_chud_projection_normalized_scale;
extern "C" real_point2d g_chud_projection_top_center;
extern "C" real_point2d g_chud_projection_bottom_right;
extern "C" real_point2d g_chud_projection_top_left;

extern "C" float g_chud_turn_yaw_wrap;
extern "C" float g_chud_turn_yaw_limit;
// Suppresses network-status collection and forces its authority indicator.
extern "C" bool g_chud_network_status_override;

unsigned long chud_globals_definition_get_skin_color(const s_chud_globals_definition *definition, long skin_index, long color_index);

// Restricted-memory allocators owned by chud.cpp.
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
void __tls_set_g_user_widget_allocator_0(void *new_address);
void __tls_set_g_user_widget_allocator_1(void *new_address);
void __tls_set_g_user_widget_allocator_2(void *new_address);
void __tls_set_g_user_widget_allocator_3(void *new_address);
void __tls_set_g_chud_persistent_global_data_allocator(void *new_address);
#include "cache/restricted_memory_regions.h"

enum
{
    _chud_window_state_720p_fullscreen = 0,
    _chud_window_state_720p_halfscreen,
    _chud_window_state_480p_fullscreen,
    _chud_window_state_480i_fullscreen,
    _chud_window_state_720p_quarterscreen,
    _chud_window_state_480_halfscreen,
    _chud_window_state_480p_quarterscreen,
    _chud_window_state_480i_quarterscreen,
    k_chud_window_state_count
};

enum e_chud_skin_type
{
    _chud_skin_type_default = 0,
    _chud_skin_type_dervish,
    _chud_skin_type_monitor,
    _chud_skin_type_multiplayer_ffa,
    _chud_skin_type_multiplayer_red_team,
    _chud_skin_type_multiplayer_blue_team,
    k_chud_skin_type_count
};
// Specialization is owned by chud.cpp; declare it before allocator users.
template<>
void t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_0>::deallocate(void *allocation);

extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_0> g_user_widget_allocator_0;
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_1> g_user_widget_allocator_1;
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_2> g_user_widget_allocator_2;
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_3> g_user_widget_allocator_3;
extern t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_chud_persistent_user_data_allocator> g_chud_persistent_user_data_allocator;
typedef t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_chud_persistent_global_data_allocator> t_chud_persistent_global_data_allocator;
extern t_chud_persistent_global_data_allocator g_chud_persistent_global_data_allocator;
template<>
void *t_chud_persistent_global_data_allocator::reserve_memory(const char *name, const char *type, unsigned int size, long alignment_bits);

extern "C" {
extern __declspec(thread) s_game_tick_time_samples *g_main_gamestate_timing_data;
}

extern "C" void chud_initialize(void);
void chud_dispose(void);
void chud_initialize_for_new_map(void);
void chud_dispose_from_old_map(void);

#endif // INTERFACE_CHUD_CHUD_H
