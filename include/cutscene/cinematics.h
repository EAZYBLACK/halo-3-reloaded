#ifndef CUTSCENE_CINEMATICS_H
#define CUTSCENE_CINEMATICS_H

#include "cseries/cseries_types.h"
#include "cache/restricted_memory_regions.h"
#include "cutscene/cinematic_globals_types.h"

// Functions defined in tu/blamlibxbox/cinematics.cpp.

union rectangle2d;

struct s_cinematic_scene;
typedef void (*cinematics_shot_proc_t)(s_cinematic_scene *scene, long shot_index, long ticks, void *user_data);
extern "C" void iterate_future_shots(long ticks, cinematics_shot_proc_t shot_proc, void *user_data);

bool cinematic_in_progress();

// Local inline body for inlined call sites, named apart from the out-of-line function above:
// this build emits bl for cross-unit calls, so inlined sites need this copy.
static __forceinline bool inl_cinematic_in_progress()
{
    bool result = false;
    if (cinematic_globals)
        result = cinematic_globals->cinematic_in_progress;
    return result;
}
void draw_quad(union rectangle2d *rect, unsigned long color);
void __tls_set_g_cinematic_globals_allocator(void *new_address);
void cinematic_set_title_delayed(short title_index, float delay_seconds);
void cinematic_move_attached_objects(long parent_object_index, long from_marker_label, long to_marker_label, long child_marker_label);
void cinematic_object_create_from_cinematic_scene(const char *object_name);
void cinematic_object_destroy_internal(long index);
void cinematic_destroy();
void cinematic_clear_letterbox_bars(bool render_to_dark_target);
void cinematic_create_and_attach_players_weapon(long owner_object_index, long parent_marker_label, long child_marker_label);

struct presentation_parameters;
union real_vector3d;

struct s_game_non_bsp_zone_set;
class c_scenario_resource_registry;
extern "C" void cinematic_initialize(void);
void cinematic_dispose();
void cinematic_initialize_for_new_map();
void cinematic_dispose_from_old_map();
extern "C" void cinematic_prepare_for_non_bsp_zone_set_switch(const s_game_non_bsp_zone_set *old_non_bsp_zone_set, const s_game_non_bsp_zone_set *new_non_bsp_zone_set,
    c_scenario_resource_registry *active_tags_registry);
extern "C" void cinematic_start(void);
extern "C" void cinematic_stop(void);
extern "C" void cinematic_game_pause_handler(unsigned char currently_paused);
extern "C" long cinematic_object_try_and_get_by_index(long cinematic_object_index);
extern "C" void cinematic_reset(void);
extern "C" void cinematic_scripting_create_cinematic_object(long cinematic_index, long scene_index, long scene_object_index);
extern "C" void get_presentation_parameters(presentation_parameters *parameters);
extern "C" void chud_draw_loading_setup_view(void *, const real_vector3d *position, const real_vector3d *focus);
extern "C" void cinematic_reset_scene_and_show_chud(void);
extern "C" bool cinematic_can_be_skipped(void);
extern "C" void cinematic_clips_initialize_for_shot(long shot_index);
extern "C" void cinematic_update(void);
extern "C" void get_cinematic_bounds(rectangle2d *bounds, rectangle2d *upper_bound, rectangle2d *lower_bound);
extern "C" void cinematic_render(bool letterbox, bool render_titles);
extern "C" void predict_shot_dialogue_by_frame(s_cinematic_scene *scene, int target_shot_index, int first_tick, int last_tick);
extern "C" void predict_shot_dialogue(s_cinematic_scene *scene, long shot_index, long end_frame, void *unused);
extern "C" float cinematic_get_fade_amount(void);
extern "C" bool cinematic_reverts_when_skipped(void);
extern "C" void hs_subtitle(string_id subtitle_id, float duration);
extern "C" long cinematic_object_get(const char *object_name);
extern "C" long cinematic_object_get_unit(const char *object_name);
extern "C" long cinematic_object_get_scenery(const char *object_name);


// Shared declarations used by cinematics.cpp.
template<long, void (*)(void *), void (*)(void *), void (*)(void *)>
class t_restricted_allocation_manager;
enum e_scene_object_type;
long cinematic_object_create(const char *object_name, long variant_name, long object_definition_index, e_scene_object_type group_tag);
void __tls_set_g_cinematic_light_globals_allocator(void *new_address);
void __tls_set_g_cinematic_new_globals_allocator(void *new_address);
extern "C" t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_globals_allocator> g_cinematic_globals_allocator;
extern "C" t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_new_globals_allocator> g_cinematic_new_globals_allocator;
extern "C" t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_light_globals_allocator> g_cinematic_light_globals_allocator;
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_globals_allocator>::reserve_memory(const char *name, const char *type, unsigned int size, long alignment_bits);
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_new_globals_allocator>::reserve_memory(const char *name, const char *type, unsigned int size, long alignment_bits);
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_light_globals_allocator>::reserve_memory(const char *name, const char *type, unsigned int size, long alignment_bits);
extern "C" const float k_widescreen_aspect_ratio;
extern "C" const float k_cinematics_perspective_m22;
extern "C" const float k_cinematics_perspective_m32;

#endif // CUTSCENE_CINEMATICS_H
