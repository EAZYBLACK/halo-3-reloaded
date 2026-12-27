// blamlibxbox/cinematics.obj: from the records 0x8b4d8 0x119858 0x1349a8 0x18fef0 0x1909c0 0x191118 0x1b7030 0x1d6ec8 0x1d74b8 0x23f350 0x23f360 0x23f448 0x23f4d0 0x23f4f0 0x23f5e0 0x23f728 0x23f818 0x23f8c0 0x23f9f8 0x23faa8 0x23fe10 0x23ff48 0x23ffd8 0x23ffe8 0x240050 0x2400c8 0x2401d8 0x2402a0 0x2403e8 0x240830 0x2408e0 0x240a28 0x240b88 0x240c08 0x240cf8 0x240dc8 0x240ea0 0x240fe8 0x241058 0x2411e8 0x241478 0x2415e8 0x241688 0x2416c0 0x241760 0x241798 0x301498 0x3332f0 0x448150 0x451878 0x4549e8 0x454b58 0x487830 0x708148 0x708158 0x70bd00 0x70bd18
#define _PPC_
#include "game/weapon_set_types.h"
#include "sound/sound_pause_state_types.h"
#include "cseries/string_literal_pool.h"
#include "camera/cinematics_main_requests.h"
#include "rasterizer/rasterizer_device_state.h"
#include "objects/object_name_list.h"
#include "camera/cinematics_dependencies.h"
#include "game/game_allegiance_data.h"
#include "scenario/scenario_runtime_symbols.h"
#include "rasterizer/rasterizer.h"
#include "sound/game_sound_globals.h"
#include "interface/chud/chud_manager.h"
#include "objects/object_runtime_globals_types.h"
#include "render/render_texture_camera_globals.h"
#include "multithreading/thread_tls.h"
#include "memory/gameplay_tls_globals.h"
#include "camera/cinematic_scene_types.h"
#include "camera/cinematic_types.h"
#include "game/game_globals.h"
#include "cutscene/cinematic_globals_types.h"
#include "text/font_id_types.h"
#include "math/matrix_math_types.h"
#include "game/game_globals_storage.h"
#include "tag_files/tag_groups.h"
#include "tag_files/string_ids.h"
#include "objects/object_iterator.h"
#include "objects/object_placement.h"
#include "objects/object_datum.h"
#include "interface/chud/chud_globals_definitions.h"
#include <windef.h>
#include <winbase.h>
#include <d3d9.h>
#include "cseries/cseries.h"
#include <string.h>
#include <math.h>
#include "game/game_time_types.h"
#include "cache/restricted_memory_regions.h"
#include "game/game.h"
#include "game/players.h"
#include "objects/objects.h"
#include "scenario/scenario.h"
#include "units/units.h"
#include "cutscene/cinematics.h"
#include "game/game_system_types.h"
#include "effects/player_effects.h"
#include "sound/sound_manager_types.h"
#include "math/real_math_types.h"
#include "game/player_identifier_types.h"
#include "cseries/language.h"
#include "scenario/scenario_tag.h"
#include "scenario/scenario_cinematic_reference_types.h"
#include "cache/restricted_memory.h"
#include "game/game_time.h"
#include "interface/interface_constants.h"
#include "rasterizer/rasterizer_main.h"
#include "sound/sound_manager.h"
#include "text/draw_string.h"
#include "interface/chud/chud.h"
#include "interface/user_interface.h"
#include "objects/lights.h"
#include "objects/light_cinematic_types.h"
#include "sound/sound_classes.h"
#include "sound/sound_class_definitions.h"
#include "sound/sound_classes_types.h"
#include "sound/sound_globals_reference_types.h"
#include "text/font_cache_lock.h"
#include "main/loading.h"
#include "sound/game_sound_definitions.h"
#include "interface/controller_types.h"
#include "rasterizer/rasterizer_video_mode_types.h"
#include "objects/object_marker_globals_types.h"
#include "interface/chud/cortana_globals_types.h"
#include "cutscene/cinematic_title_types.h"
#include "rasterizer/rasterizer_globals.h"
#include "rasterizer/rasterizer_viewport_state.h"
#include "rasterizer/rasterizer_render_globals_types.h"
#include "game/player_mapping_types.h"
#include "math/real_math_globals.h"
#include "rasterizer/rasterizer_dx9_dynamic_geometry.h"
#include "game/game_time_inline.h"
#include "cutscene/cinematic_new_globals_types.h"
#include "physics/havok_monitor_storage.h"
#include "camera/camera_script_globals_types.h"
#include "sound/sound_pause.h"
#include "objects/object_lifecycle.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_regions_inline.h"
#include "cache/restricted_memory_registration.h"
#include "camera/camera_scripting.h"
#include <stdlib.h>
#include "objects/object_broadphase_globals.h"
#include <ppcintrinsics.h>
#include <vectorintrinsics.h>
#include "math/xenon_matrix_types.h"
#include "interface/chud/chud_user_data_types.h"
#include "math/xm_scalar_sincos_constants.h"
#include "scenario/scenario_cutscene_title_types.h"
#include "text/font_cache_types.h"
#include "text/draw_string_types.h"
#include "interface/chud/chud_draw_string.h"
#include "interface/chud/chud_messaging_manager.h"
#include "memory/data_types.h"
#include "game/player_types.h"
#include "units/unit_types.h"
#include "items/weapon_definitions.h"
#include "units/unit_definitions.h"
#include "game/player_with_unit_iterator.h"
#include "scenario/scenario_starting_profile.h"
#include "text/string_list_strings.h"
#include "text/rasterizer_draw_string_types.h"
#include "objects/object_header_access.h"
#include "memory/data.h"
#include "units/unit_inventory_inline.h"
#include "game/game_simulation_types.h"
#include "main/game_preferences_setting_types.h"
#include "networking/session/network_session_interface_globals_types.h"

struct projectile_datum;
struct s_font_header;

struct presentation_parameters : D3DPRESENT_PARAMETERS {};
typedef char cinematic_presentation_size[(sizeof(void *) != 4 || ((sizeof(presentation_parameters) == 0x7c))) ? 1 : -1];

// @address 0x8e6895 g_cinematic_lightmap_shadow_enabled
// @address 0x12020c0 g_cinematic_light_globals
// @address 0x815390 g_object_marker_globals
extern "C" {
s_object_marker_globals g_object_marker_globals[2];
}
// @address 0x1201e9c cinematic_new_globals
// @address 0x1201eb8 cinematic_globals
__declspec(thread) s_cinematic_new_globals_definition *cinematic_new_globals;
__declspec(thread) s_cinematic_globals_definition *cinematic_globals;
extern "C" {
__declspec(thread) s_cinematic_light_globals *g_cinematic_light_globals;
}
// @address 0x8e66f0 g_rasterizer_device
// @address 0x96afd8 main_globals
// @address 0x10a0 k_font_cache_vtable
// @address 0x258e8 k_observer_default_aspect_ratio
// @address 0x76b940 g_havok_globals
// @address 0x75042c g_aspect_ratio_scale
extern "C" {
real_vector2d g_aspect_ratio_scale = { 1.0f, 1.0f };
}
// @address 0x83f590 g_rasterizer_last_rectangles
extern "C" {
s_rasterizer_last_rectangles g_rasterizer_last_rectangles;
}
// @address 0x150258 g_controller_globals
// @address 0x75a248 ?render_globals@c_rasterizer@@2Us_rasterizer_render_globals@@A
// @address 0x8c3f30 g_active_cinematic_zone_mask
extern "C" {
unsigned int g_active_cinematic_zone_mask;
}
// @flags /TP /O2 /Oc
// @address 0x19fb38 ?draw_quad@@YAXPATrectangle2d@@K@Z
// @address 0x1e6d20 ?__tls_set_g_game_time_globals_allocator@@YAXPAX@Z
// @address 0x2505a8 ?cinematic_set_title_delayed@@YAXFM@Z
// @address 0x2509c0 ?cinematic_move_attached_objects@@YAXJJJJ@Z
// @address 0x251b98 ?cinematic_destroy@@YAXXZ
// @address 0x252198 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_cinematic_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
// @address 0x252270 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_cinematic_new_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
// @address 0x252348 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_cinematic_light_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
// @address 0x46b970 ?XMMatrixLookToLH@@YA?AU_XMMATRIX@@U__vector4@@00@Z
// @address 0x250d88 cinematic_get_letterbox_coverage
// @address 0x1a0df8 ?cinematic_clear_letterbox_bars@@YAX_N@Z
typedef unsigned int uint;

struct s_cinematics_wchar_string { wchar_t characters[256]; };


// @address 0x7a3234 g_cinematic_light_globals_allocator

// 0x23f4f0




// 0x8b4d8
bool cinematic_in_progress()
{
    bool result = false;
    if (cinematic_globals) {
        result = cinematic_globals->cinematic_in_progress;
    }
    return result;
}


void draw_quad(union rectangle2d *rect, unsigned long color)
{
    if (color & 0xff000000) {
        point2d points[4];
        points[0].x = rect->x0;
        points[0].y = rect->y0;
        points[1].x = rect->x1;
        points[1].y = rect->y0;
        points[2].x = rect->x1;
        points[2].y = rect->y1;
        points[3].x = rect->x0;
        points[3].y = rect->y1;
        rasterizer_quad_screenspace(points, color, NULL, 0, false);
    }
}

void __tls_set_g_game_time_globals_allocator(void *new_address)
{
    game_time_globals = (game_time_globals_definition *)new_address;
}

// @address 0x24ff00 __tls_set_g_cinematic_light_globals_allocator
void __tls_set_g_cinematic_light_globals_allocator(void *new_address)
{
    g_cinematic_light_globals = static_cast<s_cinematic_light_globals *>(new_address);
}

// @address 0x24ff10 cinematic_initialize
extern "C" void cinematic_initialize(void)
{
    cinematic_globals = (s_cinematic_globals_definition *)g_cinematic_globals_allocator.reserve_memory("cinematic globals", 0,
        sizeof(s_cinematic_globals_definition), 0);
    memset(cinematic_globals, 0, sizeof(*cinematic_globals));
    cinematic_new_globals = (s_cinematic_new_globals_definition *)g_cinematic_new_globals_allocator.reserve_memory("cinematic new globals", 0,
        sizeof(s_cinematic_new_globals_definition), 0);
    memset(cinematic_new_globals, 0, sizeof(*cinematic_new_globals));
    g_cinematic_light_globals = static_cast<s_cinematic_light_globals *>(
        g_cinematic_light_globals_allocator.reserve_memory("cinematic light globals", 0, sizeof(s_cinematic_light_globals), 0));
    memset(g_cinematic_light_globals, 0, sizeof(s_cinematic_light_globals));
    cinematic_new_globals->cinematic_tag_index = -1;
    cinematic_new_globals->scene_tag_index = -1;
}

// @address 0x233de8 ?cinematic_dispose@@YAXXZ
void cinematic_dispose()
{
}

// @address 0x24fff8 ?cinematic_initialize_for_new_map@@YAXXZ
void cinematic_initialize_for_new_map()
{
    s_cinematic_globals_definition *globals = cinematic_globals;
    memset(globals, 0, sizeof(*globals));
    s_cinematic_new_globals_definition *new_globals = cinematic_new_globals;
    memset(new_globals, 0, sizeof(*new_globals));
    memset(g_cinematic_light_globals, 0, sizeof(s_cinematic_light_globals));
    for (long i = 0; i < 6; ++i) {
        ((long *)globals->active_titles)[i] = -1;
    }
    new_globals->cinematic_tag_index = -1;
    new_globals->scene_tag_index = -1;
}

// 0x23f4d0
void cinematic_dispose_from_old_map()
{
    cinematic_globals->cinematic_in_progress = false;
    cinematic_globals->cinematic_is_outro = false;
}

// @address 0x2500a0 cinematic_prepare_for_non_bsp_zone_set_switch
extern "C" void cinematic_prepare_for_non_bsp_zone_set_switch(const s_game_non_bsp_zone_set *old_non_bsp_zone_set, const s_game_non_bsp_zone_set *new_non_bsp_zone_set,
    c_scenario_resource_registry *active_tags_registry)
{
    long cinematic_tag_index = cinematic_new_globals->cinematic_tag_index;
    if (cinematic_tag_index != -1) {
        bool active = false;
        long cinematic_index = 0;
        scenario *cinematics = global_scenario;
        if (cinematics->cinematics.count > 0) {
            do {
                if (((s_scenario_cinematic_reference *)cinematics->cinematics.address)[cinematic_index].cinematic.index == cinematic_tag_index &&
                    (new_non_bsp_zone_set->cinematic_zone_mask & (1u << cinematic_index)) != 0) {
                    active = true;
                }
                ++cinematic_index;
            } while (cinematic_index < cinematics->cinematics.count);
        }
        if (!active) {
            s_havok_globals *havok = &g_havok_globals;
            havok->can_modify_state += 1;
            cinematic_stop();
            havok->can_modify_state -= 1;
        }
    }
    if ((old_non_bsp_zone_set->cinematic_zone_mask | new_non_bsp_zone_set->cinematic_zone_mask) != new_non_bsp_zone_set->cinematic_zone_mask && g_cortana_globals->cortana_effect_index != -1) {
        chud_stop_screen_effect();
    }
}

// 0x23f728
// @address 0x2502d8 cinematic_stop
// 0x23f5e0
// @address 0x250190 cinematic_start
static __forceinline void cinematics1_object_set_custom_animations_prevent_lipsync_head_movement(bool enable)
{
    object_globals->custom_animations_prevent_lipsync_head_movement = enable;
}
static __forceinline void cinematics1_object_set_custom_animations_hold_on_last_frame(bool enable)
{
    object_globals->custom_animations_hold_on_last_frame = enable;
}
static __forceinline void cinematics1_player_input_enable(bool enable) { players_globals->input_inhibited = !enable; }
static __forceinline void cinematics1_ai_globals_dialogue_enable(bool enable) { ai_globals->dialogue_enabled = enable; }
static __forceinline bool cinematics1_game_is_playback()
{
    bool result = false;
    if (game_globals->options.game_simulation == _game_simulation_distributed_client) {
        result = true;
    }
    return result;
}
static __forceinline void cinematics1_projectiles_delete_all()
{
    if (!cinematics1_game_is_playback()) {
        c_object_iterator<projectile_datum> iterator;
        iterator.begin(_object_mask_projectile, 0);
        while (iterator.next()) {
            object_delete(iterator.get_index());
        }
    }
}
static __forceinline void cinematics1_game_pvs_enable_scripted_camera_pvs() { game_globals->pvs_use_scripted_camera = true; }
static __forceinline void cinematics1_hs_disable_cinematic_lightmap_shadow() { g_cinematic_lightmap_shadow_enabled = false; }
static __forceinline void cinematics1_scripting_game_sound_enable_ambience_details(bool enable)
{
    g_game_sound_globals->global_environment_parameters.ambience_details_enabled = enable;
}
extern "C" void cinematic_start(void)
{
    cinematics1_object_set_custom_animations_prevent_lipsync_head_movement(true);
    cinematics1_object_set_custom_animations_hold_on_last_frame(true);
    cinematics1_player_input_enable(false);
    cinematics1_ai_globals_dialogue_enable(false);
    cinematic_globals->cinematic_in_progress = true;
    cinematic_globals->cinematic_fade_out_in_progress = false;
    cinematics1_projectiles_delete_all();
    cinematics1_game_pvs_enable_scripted_camera_pvs();
    cinematics1_hs_disable_cinematic_lightmap_shadow();
    cinematics1_scripting_game_sound_enable_ambience_details(true);
    if (!game_is_playback()) {
        XNotifyDelayUI(0x7fffffff);
    }
    user_interface_update_toast_position();
    g_camera_script_globals->internal_cinematic.cinematic_scene_tag_index = -1;
    g_camera_script_globals->internal_cinematic.total_cinematic_ticks = 0;
    g_camera_script_globals->mode = _camera_script_mode_cinematic;
    g_camera_script_globals->first_update = true;
    g_camera_script_globals->internal_cinematic.texture_camera_enabled = false;
    g_camera_script_globals->internal_cinematic.render_main_camera_to_texture_camera = false;
}
extern "C" void cinematic_stop(void)
{
    s_cinematic_globals_definition *cinematic = cinematic_globals;
    object_globals->custom_animations_prevent_lipsync_head_movement = false;
    object_globals->custom_animations_hold_on_last_frame = false;
    game_globals->pvs_use_scripted_camera = false;
    players_globals->input_inhibited = false;
    ai_globals->dialogue_enabled = true;
    if (cinematic->cinematic_in_progress) {
        scripted_player_effect_screen_fade_out(0.0f, 0.0f, 0.0f, 0);
    }
    cinematic->cinematic_in_progress = false;
    cinematic->cinematic_fade_out_in_progress = false;
    s_scripted_camera_globals *director = g_camera_script_globals;
    memset(&director->field_of_view_time_elapsed, 0, 4 * sizeof(float));
    director->mode = _camera_script_mode_point;
    director->first_update = true;
    g_render_texture_camera_globals->active = false;
    g_render_texture_camera_globals->bink_is_active = false;
    cinematic_destroy();
    g_cinematic_lightmap_shadow_enabled = 0;
    user_interface_update_toast_position();
    XNotifyDelayUI(0);
}

enum e_sound_pause_state;

// @address 0x2503c8 cinematic_game_pause_handler
extern "C" void cinematic_game_pause_handler(unsigned char currently_paused)
{
    unsigned char cinematic_running;
    if (currently_paused != 0) {
        cinematic_running = 0;
        if (!((cinematic_globals == 0))) {
            cinematic_running = cinematic_globals->cinematic_in_progress;
        }
        if (cinematic_running == 0)
            return;
        XNotifyDelayUI(0);
        if (g_sound_manager_globals->paused == 1)
            return;
        sound_pause(_sound_pause_state_pausing, true);
        return;
    }
    if (!(((unsigned int)g_sound_manager_globals->paused == 0))) {
        sound_pause(_sound_pause_state_resuming, false);
    }
    return;
}

void cinematic_set_title_delayed(short title_index, float delay_seconds)
{
    short slot;
    for (slot = 0; slot < 4; ++slot) {
        if (cinematic_globals->active_titles[slot].title_index == -1) break;
    }
    if (slot < 4) {
        cinematic_globals->active_titles[slot].title_index = title_index;
        cinematic_globals->active_titles[slot].title_timer = (short)-game_seconds_to_ticks_round(delay_seconds);
    }
}

// The per-thread object marker pass state objects.cpp keeps while marker lookups run.


static __forceinline s_object_marker_globals *cinematics_get_object_marker_globals()
{
    return &g_object_marker_globals[g_registered_thread_index - 1];
}
static __forceinline void cinematics_object_marker_begin()
{
    s_object_marker_globals *globals = cinematics_get_object_marker_globals();
    globals->marker_magic_number = globals->marker_magic_number + 1;
    globals->object_marker_initialized = true;
}
static __forceinline bool cinematics_object_mark(long object_index)
{
    s_object_marker_globals *globals = cinematics_get_object_marker_globals();
    long absolute_index = (unsigned short)object_index;
    long *slot = &globals->marks[absolute_index];
    long previous_mark = *slot;
    long mark = globals->marker_magic_number;
    *slot = mark;
    return previous_mark != mark;
}
static __forceinline void cinematics_object_marker_end()
{
    cinematics_get_object_marker_globals()->object_marker_initialized = false;
}

// 0x23fe10
void cinematic_move_attached_objects(long parent_object_index, long from_marker_label, long to_marker_label, long child_marker_label)
{
    object_marker marker;
    if (parent_object_index != -1 && internal_object_get_markers_by_string_id(parent_object_index, from_marker_label, &marker, 1, false) == 1) {
        object_datum *parent = (object_datum *)object_get(parent_object_index);
        long child_index = parent->first_child_object_index;
        cinematics_object_marker_begin();
        if (child_index != -1) {
            short marker_node_index = marker.node_index;
            do {
                object_datum *child = (object_datum *)((object_header_datum *)object_header_data->data)[(unsigned short)child_index].datum;
                long next_child_index = child->next_object_index;
                if (cinematics_object_mark(child_index) && child->parent_node_index == marker_node_index) {
                    object_detach(child_index);
                    object_attach_to_marker(parent_object_index, to_marker_label, child_index, child_marker_label);
                }
                child_index = next_child_index;
            } while (child_index != -1);
        }
        cinematics_object_marker_end();
    }
}

// @address 0x250af8 predict_shot_dialogue_by_frame
extern "C" void predict_shot_dialogue_by_frame(s_cinematic_scene *scene, int target_shot_index, int first_tick, int last_tick)
{
    if (scene != 0 && target_shot_index >= 0 && target_shot_index < scene->shots.count) {
        s_scene_shot *shot = &((s_scene_shot *)scene->shots.address)[target_shot_index];
        int sound_index = 0;
        if (0 < shot->dialogue_count) {
            do {
                s_scene_shot_dialogue *sound = &shot->dialogue[sound_index];
                int sound_frame = sound->frame;
                if (sound_frame >= first_tick && sound_frame < last_tick)
                    scripted_sound_predict(sound->dialogue.index);
                sound_index = sound_index + 1;
            } while (sound_index < shot->dialogue_count);
        }
    }
}

// @address 0x250b88 predict_shot_dialogue
extern "C" void predict_shot_dialogue(s_cinematic_scene *scene, long shot_index, long end_frame, void *unused)
{
    predict_shot_dialogue_by_frame(scene, shot_index, 0, end_frame);
}

// @address 0x250b98 cinematic_get_fade_amount
float cinematic_get_fade_amount(void)
{
    float fraction = (float)(game_time_globals->time - cinematic_globals->cinematic_fade_out_start_time) * 0.1f;
    if (fraction <= 0.0f) {
        return 0.0f;
    }
    if (fraction >= 1.0f) {
        return 1.0f;
    }
    return fraction;
}

// @address 0x250c00 cinematic_reverts_when_skipped
bool cinematic_reverts_when_skipped(void)
{
    bool result = false;
    bool in_progress = false;
    if (cinematic_globals) {
        in_progress = cinematic_globals->cinematic_in_progress;
    }
    if (in_progress) {
        if (cinematic_new_globals) {
            long scene_index = cinematic_new_globals->cinematic_tag_index;
            if (scene_index != -1) {
                result = ((s_cinematic_scene *)tag_get('cisc', scene_index))->type != 2;
            }
        }
    }
    return result;
}

// @address 0x2513e0 hs_subtitle
void hs_subtitle(long subtitle_id, float duration)
{
    bool found = false;
    if (global_scenario) {
        long string_list_index = ((scenario *)global_scenario)->subtitles.index;
        s_cinematics_wchar_string string;
        string.characters[0] = 0;
        string_list_get_normal_string_by_language(string_list_index, subtitle_id, get_current_language(), &string);
        if (string.characters[0]) {
            found = true;
        }
    }
    if (found) {
        cinematic_globals->subtitle.string = subtitle_id;
        cinematic_globals->subtitle.total_duration = duration + 1.5f;
        cinematic_globals->subtitle.current_duration = duration + 1.5f;
    }
}


// @address 0x2515d8 ?cinematic_object_create_from_cinematic_scene@@YAXPBD@Z
void cinematic_object_create_from_cinematic_scene(const char *object_name)
{
    if (cinematic_new_globals->scene_tag_index != -1)
    {
        s_cinematic_scene *scene = (s_cinematic_scene *)tag_get('cisc', cinematic_new_globals->scene_tag_index);
        long scene_object_index = -1;
        for (long i = 0; i < scene->objects.count; i++)
        {
            s_scene_object *scene_object = (s_scene_object *)tag_block_get_element_with_size(
                &scene->objects, i, sizeof(s_scene_object));
            if (strcmp(scene_object->name, object_name) == 0)
                scene_object_index = i;
        }
        if (scene_object_index != -1)
        {
            s_scene_object *scene_object = (s_scene_object *)tag_block_get_element_with_size(
                &scene->objects, scene_object_index, sizeof(s_scene_object));
            long object_definition_index = scene_object->tag_type.index;
            s_tag_block *attachments = &scene_object->attachments;
            long object_index = cinematic_object_create(object_name, scene_object->variant_name, object_definition_index,
                (e_scene_object_type)scene_object->tag_type.group_tag);
            if (object_index != -1)
            {
                for (long i = 0; i < attachments->count; i++)
                {
                    s_scene_object_attachment *attachment =
                        (s_scene_object_attachment *)tag_block_get_element_with_size(
                            attachments, i, sizeof(s_scene_object_attachment));
                    long child_object_index = cinematic_object_create(attachment->attachment_name, 0,
                        attachment->attachment_type.index, _scene_object_type_unit);
                    if (child_object_index != -1)
                    {
                        object_attach_to_marker(cinematic_new_globals->object[object_index].object_index, attachment->parent_marker_name,
                            cinematic_new_globals->object[child_object_index].object_index, attachment->attachment_marker_name);
                    }
                }
            }
        }
    }
}

// @address 0x251738 cinematic_object_get
long cinematic_object_get(const char *object_name)
{
    long result = -1;
    for (long index = 0; index < cinematic_new_globals->object_count; ++index) {
        if (result != -1) {
            break;
        }
        if (strcmp(object_name, cinematic_new_globals->object[index].object_name) == 0) {
            result = cinematic_new_globals->object[index].object_index;
        }
    }
    return result;
}

// @address 0x2517b8 cinematic_object_try_and_get_by_index
extern "C" long cinematic_object_try_and_get_by_index(long cinematic_object_index)
{
    long result = -1;
    long scene_index = cinematic_new_globals->scene_tag_index;
    if (scene_index != -1) {
        s_cinematic_scene *list = (s_cinematic_scene *)tag_get('cisc', scene_index);
        if (cinematic_object_index >= 0 && cinematic_object_index < list->objects.count) {
            s_scene_object *entry = &((s_scene_object *)list->objects.address)[cinematic_object_index];
            if ((entry->flags & FLAG(_scene_object_flags_not_created_dynamically)) != 0) {
                short name_index = scenario_object_name_index_from_string((scenario *)global_scenario, entry->name);
                if (name_index >= 0 && name_index < 0x800)
                    return ((long *)g_object_name_list)[name_index];
                return -1;
            }
            result = cinematic_object_get(entry->name);
        }
    }
    return result;
}

// @address 0x2518a8 cinematic_object_get_unit
long cinematic_object_get_unit(const char *object_name)
{
    long result = -1;
    for (long index = 0; index < cinematic_new_globals->object_count; ++index) {
        if (result != -1) {
            break;
        }
        if (strcmp(object_name, cinematic_new_globals->object[index].object_name) == 0) {
            long object_index = cinematic_new_globals->object[index].object_index;
            if (object_index != -1 && ((1 << object_get(object_index)->type) & _object_mask_unit) != 0) {
                result = object_index;
            }
        }
    }
    return result;
}

// @address 0x251978 cinematic_object_get_scenery
long cinematic_object_get_scenery(const char *object_name)
{
    long result = -1;
    for (long index = 0; index < cinematic_new_globals->object_count; ++index) {
        if (result != -1) {
            break;
        }
        if (strcmp(object_name, cinematic_new_globals->object[index].object_name) == 0) {
            long object_index = cinematic_new_globals->object[index].object_index;
            if (object_index != -1) {
                long t = object_get(object_index)->type;
                if (((1 << t) & (1 << _object_type_scenery)) || ((1 << t) & (1 << _object_type_effect_scenery))) {
                    result = object_index;
                }
            }
        }
    }
    return result;
}


// @address 0x251a50 ?cinematic_object_destroy_internal@@YAXJ@Z
void cinematic_object_destroy_internal(long index)
{
    long object_index = cinematic_new_globals->object[index].object_index;
    if (object_index != -1) {
        if (object_try_and_get_and_verify_type(object_index, (unsigned long)-1) != 0) {
            object_delete_immediately(object_index);
        }
        cinematic_new_globals->object[index].object_index = -1;
    }
    char *name = cinematic_new_globals->object[index].object_name;
    strncpy(name, "", 32);
    name[31] = 0;
}

// 0x240fe8
void cinematic_destroy()
{
    cinematic_lights_destroy();
    for (long index = 0; index < cinematic_new_globals->object_count; ++index) {
        ::cinematic_object_destroy_internal(index);
    }
    cinematic_new_globals->object_count = 0;
    cinematic_new_globals->cinematic_tag_index = -1;
    cinematic_new_globals->scene_tag_index = -1;
    cinematic_new_globals->shot_index = 0;
}

// @address 0x251d98 cinematic_reset
extern "C" void cinematic_reset(void)
{
    cinematic_new_globals->clip_count = 0;
    for (long group_index = 0; group_index < 32; ++group_index) {
        cinematic_new_globals->clip[group_index].clip_object_count = 0;
        for (long slot = 0; slot < 24; ++slot) {
            cinematic_new_globals->clip[group_index].clip_object_indices[slot] = -1;
        }
    }
    if (cinematic_new_globals->scene_tag_index != -1) {
        s_cinematic_scene *scene_list = (s_cinematic_scene *)tag_get('cisc', cinematic_new_globals->scene_tag_index);
        if (scene_list && scene_list->objects.count > 0) {
            for (long index = 0; index < scene_list->objects.count; ++index) {
                long object_index = cinematic_object_try_and_get_by_index(index);
                if (object_index != -1) {
                    object_get(object_index)->flags &= ~FLAG(_object_clip_plane_bit);
                }
            }
        }
    }
}

// @address 0x252028 iterate_future_shots
extern "C" void iterate_future_shots(long ticks, cinematics_shot_proc_t shot_proc, void *user_data)
{
    long cinematic_tag_index = cinematic_new_globals->cinematic_tag_index;
    if (cinematic_tag_index == -1) {
        return;
    }
    long scene_tag_index = cinematic_new_globals->scene_tag_index;
    if (scene_tag_index == -1) {
        return;
    }
    long current_shot = cinematic_new_globals->shot_index;
    s_cinematic *cinematic = (s_cinematic *)global_tag_instances[(unsigned short)cinematic_tag_index].definition;
    if (current_shot < 0 || current_shot >= ((s_cinematic_scene *)tag_get('cisc', scene_tag_index))->shots.count) {
        return;
    }
    long first_shot = current_shot + 1;
    long remaining = ticks;
    long found_scene_index = -1;
    s_cinematic *scene_list = (s_cinematic *)tag_get('cine', cinematic_tag_index);
    for (long index = 0; index < scene_list->scenes.count; ++index) {
        if (((s_cinematic_scene_reference *)scene_list->scenes.address)[index].scene_reference.index == scene_tag_index) {
            found_scene_index = index;
        }
    }
    for (long scene_index = found_scene_index; remaining > 0; ++scene_index, first_shot = 0) {
        if (scene_index < 0 || scene_index >= cinematic->scenes.count) {
            return;
        }
        s_cinematic_scene *scene = 
            (s_cinematic_scene *)tag_get('cisc', ((s_cinematic_scene_reference *)cinematic->scenes.address)[scene_index].scene_reference.index);
        for (long shot_index = first_shot; shot_index >= 0 && shot_index < scene->shots.count; ++shot_index) {
            s_scene_shot *shot = &((s_scene_shot *)scene->shots.address)[shot_index];
            shot_proc(scene, shot_index, remaining, user_data);
            remaining -= shot->frame_count;
        }
    }
}

// 0x2415e8
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x252198: alignment_bits==0 assumption folds the forwarded argument to li r7,0
    __assume(alignment_bits == 0);
    m_member_index = restricted_region_register_member(k_game_state_shared_region, name, type, size, alignment_bits,
        __tls_set_g_cinematic_globals_allocator, 0, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}

// @address 0x252238 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_cinematic_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_globals_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x2416c0
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_new_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x252270: alignment_bits==0 assumption folds the forwarded argument to li r7,0
    __assume(alignment_bits == 0);
    m_member_index = restricted_region_register_member(k_game_state_shared_region, name, type, size, alignment_bits,
        __tls_set_g_cinematic_new_globals_allocator, 0, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}

// @address 0x252310 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_cinematic_new_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_new_globals_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x241798
template<> void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_light_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x252348: alignment_bits==0 assumption folds the forwarded argument to li r7,0
    __assume(alignment_bits == 0);
    long member = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size, alignment_bits,
        __tls_set_g_cinematic_light_globals_allocator, 0, 0);
    g_cinematic_light_globals = static_cast<s_cinematic_light_globals *>(restricted_region_get_member_address(k_game_state_shared_region, member));
    m_member_index = member;
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}


static __forceinline bool cinematics_structure_active(long index)
{
    if (index == -1 || (unsigned long)index > 1000) return true;
    return index < 32 && ((1UL << index) & g_active_cinematic_zone_mask) != 0;
}

// @address 0x317340 cinematic_scripting_create_cinematic_object
extern "C" void cinematic_scripting_create_cinematic_object(long cinematic_index, long scene_index, long scene_object_index)
{
    s_cinematic_scene *scene = scripted_camera_get_scene(cinematic_index, scene_index);
    if (scene && cinematics_structure_active(cinematic_index) &&
        scene_object_index >= 0 && scene_object_index < scene->objects.count) {
        s_scene_object *entry = &((s_scene_object *)scene->objects.address)[scene_object_index];
        if (entry != 0) {
            cinematic_object_create_from_cinematic_scene(entry->name);
            long object_index = cinematic_object_get(entry->name);
            if (object_index != -1) {
                object_set_hidden(object_index, false);
                object_set_always_active(object_index, true);
                object_get(object_index)->flags |= FLAG(_object_cinematic_visibility_bit);
            }
        }
    }
}

// Rotate a 16-bit flag into the low bit for extraction.
#define TEST_BIT16(flags, bit) (_rotl((flags), 32 - (bit)) & 1)

bool c_controller_interface::in_use() const
{
    return is_signed_in_to_machine() || TEST_BIT16(m_state_flags, _temporary_bit);
}

static __forceinline int cinematics_subtitle_range_0(int x)
{
    if ((x < 0)) return 1;
    if ((x >= 12)) return 1;
    return 0;
}
// @address 0x250c78 ?subtitle_should_render@@YA_NXZ
bool subtitle_should_render(void)
{
    int raw_scenario_language;
    c_controller_interface *controller_entry;
    int subtitle_setting;
    int cached_language;
    bool should_render;
    unsigned char controller_in_use;
    int next_controller_slot;
    int scenario_language;
    int controller_slot;
    should_render = false;
    cached_language = get_current_language();
    scenario_language = _language_english;
    if (!((global_scenario == 0))) {
        raw_scenario_language = global_game_globals->language;
        if (!cinematics_subtitle_range_0(raw_scenario_language))
            scenario_language = raw_scenario_language;
    }
    controller_slot = 0;
    do {
        if (should_render)
            break;
        controller_entry = &g_controller_globals.controller[controller_slot];
        controller_in_use = controller_entry->is_signed_in_to_machine() || TEST_BIT16((unsigned short)controller_entry->m_state_flags, _temporary_bit);
        if (!((((unsigned char)controller_in_use) == 0))) {
            subtitle_setting = global_preferences_get_subtitle_setting(&controller_entry->m_player_profile);
            if (!(((unsigned int)subtitle_setting < 1))) {
                if ((unsigned int)subtitle_setting == _subtitle_setting_enabled)
                    should_render = true;
            } else {
                should_render = ((scenario_language - cached_language) != 0);
            }
        }
        next_controller_slot = -1;
        if (!(((unsigned int)controller_slot > 2))) {
            next_controller_slot = (controller_slot + 1);
        }
        controller_slot = next_controller_slot;
    } while (next_controller_slot != -1);
    return should_render;
}


// @address 0x252250 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_cinematic_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_globals_allocator>::deallocate(void *allocation)
{
    cinematic_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

// @address 0x252328 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_cinematic_new_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_new_globals_allocator>::deallocate(void *allocation)
{
    int value = m_member_index;
    cinematic_new_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, value);
}

extern "C" {
// @address 0x7a321c g_cinematic_globals_allocator
// @address 0x71e310 ??__Eg_cinematic_globals_allocator@@YAXXZ
// @address 0x721ed0 ??__Fg_cinematic_globals_allocator@@YAXXZ
t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_globals_allocator> g_cinematic_globals_allocator;
// @address 0x7a3228 g_cinematic_new_globals_allocator
// @address 0x71e320 ??__Eg_cinematic_new_globals_allocator@@YAXXZ
// @address 0x721ee8 ??__Fg_cinematic_new_globals_allocator@@YAXXZ
t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_cinematic_new_globals_allocator> g_cinematic_new_globals_allocator;
}

static __forceinline long rasterizer_presentation_interval_to_d3d(long interval)
{
    long result = D3DPRESENT_INTERVAL_DEFAULT;
    switch (interval)
    {
    case _presentation_interval_one:
        result = D3DPRESENT_INTERVAL_ONE;
        break;
    case _presentation_interval_two:
        result = D3DPRESENT_INTERVAL_TWO;
        break;
    case _presentation_interval_three:
        result = D3DPRESENT_INTERVAL_THREE;
        break;
    case _presentation_interval_four:
        result = D3DPRESENT_INTERVAL_FOUR;
        break;
    case _presentation_interval_immediate:
        result = D3DPRESENT_INTERVAL_IMMEDIATE;
        break;
    default:
        result = D3DPRESENT_INTERVAL_DEFAULT;
    }
    return result;
}
static __forceinline long rasterizer_get_d3d_presentation_interval()
{
    return rasterizer_presentation_interval_to_d3d(rasterizer_globals.presentation_interval);
}

// 0x2401d8
extern "C" float cinematic_get_letterbox_coverage(void)
{
    short width;
    short height;
    if (rasterizer_get_is_widescreen()->fIsWideScreen != 0) {
        width = (short)c_rasterizer::render_globals.k_render_resolution_x;
        height = (short)c_rasterizer::render_globals.k_render_resolution_y;
    } else {
        width = 640;
        height = 480;
    }
    struct { float ratio; float fraction; } aspect;
    aspect.ratio = (float)width / (float)height;
    aspect.fraction = 1.0f - aspect.ratio * 0.42553192f;
    if (!(aspect.fraction > 0.0f)) {
        aspect.fraction = 0.0f;
    }
    float scaled = aspect.fraction * 0.5f;
    return scaled * cinematic_globals->letter_box_amount;
}


// @address 0x45ed28 get_presentation_parameters
extern "C" void get_presentation_parameters(presentation_parameters *parameters) {
 memset(parameters,0,sizeof(*parameters));
 parameters->BackBufferWidth=c_rasterizer::render_globals.k_render_resolution_x;
 parameters->BackBufferHeight=c_rasterizer::render_globals.k_render_resolution_y;
 D3DFORMAT back_buffer_format=(D3DFORMAT)0x28280136;
 D3DFORMAT front_buffer_format=(D3DFORMAT)0x28280136;
 parameters->BackBufferFormat=back_buffer_format;
 parameters->BackBufferCount=1;
 parameters->MultiSampleType=(D3DMULTISAMPLE_TYPE)0;
 parameters->SwapEffect=(D3DSWAPEFFECT)1;
 parameters->EnableAutoDepthStencil=0;
 parameters->PresentationInterval=rasterizer_get_d3d_presentation_interval();
 parameters->DisableAutoBackBuffer=1;
 parameters->DisableAutoFrontBuffer=1;
 parameters->FrontBufferFormat=front_buffer_format;
 parameters->FrontBufferColorSpace=(D3DCOLORSPACE)0;
 parameters->RingBufferParameters.PrimarySize=0x8000;
 parameters->RingBufferParameters.SecondarySize=0x380000;
 rectangle2d bounds;
 c_rasterizer::get_display_pixel_bounds(&bounds);
 if(!rasterizer_get_is_widescreen()->fIsWideScreen) parameters->Flags |=1;
 parameters->VideoScalerParameters.ScaledOutputWidth=bounds.x1;
 parameters->VideoScalerParameters.ScaledOutputHeight=bounds.y1;
 parameters->VideoScalerParameters.ScalerSourceRect.y1=0;
 parameters->VideoScalerParameters.ScalerSourceRect.x1=0;
 parameters->VideoScalerParameters.ScalerSourceRect.x2=c_rasterizer::render_globals.k_render_resolution_x;
 parameters->VideoScalerParameters.ScalerSourceRect.y2=c_rasterizer::render_globals.k_render_resolution_y;
}

// 0x191118
void cinematic_clear_letterbox_bars(bool render_to_dark_target)
{
    rectangle2d top_bar;
    rectangle2d bottom_bar;
    {
        rectangle2d bounds;
        get_cinematic_bounds(&bounds, &top_bar, &bottom_bar);
    }
    calculate_aspect_ratio_scaling();
    real_point2d scale;
    memcpy(&scale, &g_aspect_ratio_scale, sizeof(scale));
    interface_scale_rectangle2d_for_xenon_scaler(&top_bar, &scale);
    interface_scale_rectangle2d_for_xenon_scaler(&bottom_bar, &scale);
    unsigned long clear_channels = 1;
    if (render_to_dark_target) {
        clear_channels = 3;
    }
    if (top_bar.x1 - top_bar.x0 > 0 && top_bar.y1 - top_bar.y0 > 0) {
        c_rasterizer::set_viewport(top_bar, 0.0f, 1.0f);
        c_rasterizer::set_scissor_rect(&top_bar);
        c_rasterizer::clear(clear_channels, 0, 1.0f, 0);
    }
    if (bottom_bar.x1 - bottom_bar.x0 > 0 && bottom_bar.y1 - bottom_bar.y0 > 0) {
        c_rasterizer::set_viewport(bottom_bar, 0.0f, 1.0f);
        c_rasterizer::set_scissor_rect(&bottom_bar);
        c_rasterizer::clear(clear_channels, 0, 1.0f, 0);
    }
    c_rasterizer::set_viewport(g_rasterizer_last_rectangles.viewport, 0.0f, 1.0f);
    c_rasterizer::set_scissor_rect(&g_rasterizer_last_rectangles.scissor);
}

// The SDK's out-of-line XMMatrixLookToLH (xboxmath's xmmatrix.inl, VMX128 implementation).

static __forceinline XMVECTOR cinematics_vector_set(float x, float y, float z, float w)
{
    XMVECTOR XYZW, ZW, Y, W;
    XYZW = __lvlx(&x, 0);
    Y = __lvlx(&y, 0);
    ZW = __lvlx(&z, 0);
    W = __lvlx(&w, 0);
    XYZW = __vrlimi(XYZW, Y, 4, 3);
    ZW = __vrlimi(ZW, W, 4, 3);
    XYZW = __vrlimi(XYZW, ZW, 3, 2);
    return XYZW;
}

static __forceinline XMMATRIX cinematics_matrix_identity()
{
    XMVECTOR ZO = __vspltisw(0);
    XMMATRIX M;
    ZO = __vupkd3d(ZO, VPACK_NORMSHORT2);
    M.r[0] = __vpermwi(ZO, 0xEA);
    M.r[1] = __vpermwi(ZO, 0xBA);
    M.r[2] = __vpermwi(ZO, 0xAE);
    M.r[3] = __vpermwi(ZO, 0xAB);
    return M;
}

static __forceinline XMMATRIX cinematics_matrix_multiply(XMMATRIX M1, XMMATRIX M2)
{
    XMVECTOR M00, M01, M02, M03, M10, M11, M12, M13;
    XMVECTOR M20, M21, M22, M23, M30, M31, M32, M33;
    XMVECTOR M00M02, M01M03, M10M12, M11M13;
    XMVECTOR M20M22, M21M23, M30M32, M31M33;
    XMMATRIX M2T, P, Result;
    P.r[0] = __vmrghw(M2.r[0], M2.r[2]);
    P.r[1] = __vmrghw(M2.r[1], M2.r[3]);
    P.r[2] = __vmrglw(M2.r[0], M2.r[2]);
    P.r[3] = __vmrglw(M2.r[1], M2.r[3]);
    M2T.r[0] = __vmrghw(P.r[0], P.r[1]);
    M2T.r[2] = __vmrghw(P.r[2], P.r[3]);
    M2T.r[1] = __vmrglw(P.r[0], P.r[1]);
    M2T.r[3] = __vmrglw(P.r[2], P.r[3]);
    M00 = __vmsum4fp(M1.r[0], M2T.r[0]);
    M02 = __vmsum4fp(M1.r[0], M2T.r[2]);
    M01 = __vmsum4fp(M1.r[0], M2T.r[1]);
    M03 = __vmsum4fp(M1.r[0], M2T.r[3]);
    M10 = __vmsum4fp(M1.r[1], M2T.r[0]);
    M12 = __vmsum4fp(M1.r[1], M2T.r[2]);
    M11 = __vmsum4fp(M1.r[1], M2T.r[1]);
    M13 = __vmsum4fp(M1.r[1], M2T.r[3]);
    M20 = __vmsum4fp(M1.r[2], M2T.r[0]);
    M22 = __vmsum4fp(M1.r[2], M2T.r[2]);
    M21 = __vmsum4fp(M1.r[2], M2T.r[1]);
    M23 = __vmsum4fp(M1.r[2], M2T.r[3]);
    M30 = __vmsum4fp(M1.r[3], M2T.r[0]);
    M32 = __vmsum4fp(M1.r[3], M2T.r[2]);
    M31 = __vmsum4fp(M1.r[3], M2T.r[1]);
    M33 = __vmsum4fp(M1.r[3], M2T.r[3]);
    M00M02 = __vmrghw(M00, M02);
    M01M03 = __vmrghw(M01, M03);
    M10M12 = __vmrghw(M10, M12);
    M11M13 = __vmrghw(M11, M13);
    M20M22 = __vmrghw(M20, M22);
    M21M23 = __vmrghw(M21, M23);
    M30M32 = __vmrghw(M30, M32);
    M31M33 = __vmrghw(M31, M33);
    Result.r[0] = __vmrghw(M00M02, M01M03);
    Result.r[1] = __vmrghw(M10M12, M11M13);
    Result.r[2] = __vmrghw(M20M22, M21M23);
    Result.r[3] = __vmrghw(M30M32, M31M33);
    return Result;
}

static __forceinline XMMATRIX cinematics_matrix_transpose(XMMATRIX M)
{
    XMMATRIX P, MT;
    P.r[0] = __vmrghw(M.r[0], M.r[2]);
    P.r[1] = __vmrghw(M.r[1], M.r[3]);
    P.r[2] = __vmrglw(M.r[0], M.r[2]);
    P.r[3] = __vmrglw(M.r[1], M.r[3]);
    MT.r[0] = __vmrghw(P.r[0], P.r[1]);
    MT.r[1] = __vmrglw(P.r[0], P.r[1]);
    MT.r[2] = __vmrghw(P.r[2], P.r[3]);
    MT.r[3] = __vmrglw(P.r[2], P.r[3]);
    return MT;
}
// @address 0x258ec k_widescreen_aspect_ratio
// @address 0x59714 k_cinematics_perspective_m22
// @address 0x59710 k_cinematics_perspective_m32
#if !defined(_XBOX) || defined(__clang__)
const float k_widescreen_aspect_ratio = 1.77777779f;
const float k_cinematics_perspective_m22 = 1.00010002f;
const float k_cinematics_perspective_m32 = -0.010001f;
#endif

static __forceinline XMMATRIX cinematics_matrix_perspective(float angle, float aspect)
{
    float SinFov, CosFov, Height, Width;
    XMVECTOR ZO = __vspltisw(0), V;
    XMMATRIX M;
    ZO = __vupkd3d(ZO, VPACK_NORMSHORT2);
    M.r[0] = __vspltisw(0);
    M.r[1] = __vspltisw(0);
    M.r[3] = __vspltisw(0);
    M.r[2] = __vpermwi(ZO, 0xAB);
    XMScalarSinCos(&SinFov, &CosFov, 0.5f * angle);
    Height = CosFov / SinFov;
    Width = Height / aspect;
    V.v[0] = Width;
    V.v[1] = Height;
    V.v[2] = k_cinematics_perspective_m22;
    V.v[3] = k_cinematics_perspective_m32;
    M.r[0] = __vrlimi(M.r[0], V, 8, 0);
    M.r[1] = __vrlimi(M.r[1], V, 4, 0);
    M.r[2] = __vrlimi(M.r[2], V, 2, 0);
    M.r[3] = __vrlimi(M.r[3], V, 2, 1);
    return M;
}


static __forceinline XMMATRIX cinematics_matrix_look_at(XMVECTOR EyePosition, XMVECTOR FocusPosition, XMVECTOR UpDirection)
{
    XMVECTOR EyeDirection;
    XMMATRIX M;
    EyeDirection = __vsubfp(FocusPosition, EyePosition);
    M = XMMatrixLookToLH(EyePosition, EyeDirection, UpDirection);
    return M;
}

// @address 0x468690 chud_draw_loading_setup_view
extern "C" void chud_draw_loading_setup_view(void *, const real_vector3d *position, const real_vector3d *focus)
{
    XMVECTOR eye = cinematics_vector_set(position->i, position->j, position->k, 0.0f);
    XMVECTOR at = cinematics_vector_set(focus->i, focus->j, focus->k, 0.0f);
    XMVECTOR up = cinematics_vector_set(0.0f, 1.0f, 0.0f, 0.0f);
    XMMATRIX world = cinematics_matrix_identity();
    XMMATRIX view = cinematics_matrix_look_at(eye, at, up);
#if !defined(_XBOX) || defined(__clang__)
    // PC (port/GAME-CHANGES.md, "Custom resolutions"): the loading screen's projection has the display's aspect ratio
    // (rasterizer_get_aspect_ratio: 16:9 or 4:3 on the 360, as inlined here; a custom resolution's own), so
    // the ring is not stretched on 21:9. chud_loading_compute_projection_corners matches it.
    float aspect = rasterizer_get_aspect_ratio();
#else
    float aspect = rasterizer_get_is_widescreen()->fIsWideScreen ? k_widescreen_aspect_ratio : k_observer_default_aspect_ratio;
#endif
    XMMATRIX projection = cinematics_matrix_perspective(1.0471976f, aspect);
    XMMATRIX world_view = cinematics_matrix_multiply(world, view);
    XMMATRIX world_view_projection = cinematics_matrix_multiply(world_view, projection);
    XMMATRIX constants = cinematics_matrix_transpose(world_view_projection);
    g_rasterizer_device->SetVertexShaderConstantF(4, &constants.m[0][0], 4);
    g_rasterizer_device->SetVertexShaderConstantF(10, eye.v, 1);
}

// 0x454b58
XMMATRIX XMMatrixLookToLH(XMVECTOR EyePosition, XMVECTOR EyeDirection, XMVECTOR UpDirection)
{

    XMVECTOR NegEyePosition;
    XMVECTOR R0, R1, R2;
    XMVECTOR ZO;
    XMMATRIX P;
    XMVECTOR D;
    XMVECTOR RcpLength;
    XMVECTOR OneHalfLengthSq;
    XMVECTOR Scale;
    XMVECTOR H, HS;
    XMVECTOR CrossV1, CrossV2;
    XMVECTOR CrossR2A, CrossR2B;
    XMVECTOR SignMask;
    XMMATRIX M;

    ZO = __vspltisw(0);

    H = __vspltisw(1);
    D = __vmsum3fp(EyeDirection, EyeDirection);
    H = __vcfsx(H, 1);
    RcpLength = __vrsqrtefp(D);
    OneHalfLengthSq = __vmulfp(D, H);
    Scale = __vmulfp(RcpLength, RcpLength);
    HS = H;
    HS = __vnmsubfp(OneHalfLengthSq, Scale, HS);
    HS = __vmaddfp(RcpLength, HS, RcpLength);

    R2 = __vmulfp(EyeDirection, HS);

    CrossV1 = __vpermwi(UpDirection, 0x63);
    CrossR2A = __vpermwi(R2, 0x87);
    R0 = __vmulfp(CrossV1, CrossR2A);
    CrossV1 = __vpermwi(UpDirection, 0x87);
    CrossR2B = __vpermwi(R2, 0x63);
    R0 = __vnmsubfp(CrossV1, CrossR2B, R0);

    D = __vmsum3fp(R0, R0);
    RcpLength = __vrsqrtefp(D);
    OneHalfLengthSq = __vmulfp(D, H);
    Scale = __vmulfp(RcpLength, RcpLength);
    H = __vnmsubfp(OneHalfLengthSq, Scale, H);
    H = __vmaddfp(RcpLength, H, RcpLength);
    SignMask = __vspltisw(-1);
    R0 = __vmulfp(R0, H);

    SignMask = __vslw(SignMask, SignMask);
    NegEyePosition = __vxor(EyePosition, SignMask);

    CrossV2 = __vpermwi(R0, 0x87);
    R1 = __vmulfp(CrossR2B, CrossV2);
    CrossV2 = __vpermwi(R0, 0x63);
    R1 = __vnmsubfp(CrossR2A, CrossV2, R1);

    M.r[0] = __vmsum3fp(R0, NegEyePosition);
    M.r[1] = __vmsum3fp(R1, NegEyePosition);
    M.r[2] = __vmsum3fp(R2, NegEyePosition);

    ZO = __vupkd3d(ZO, VPACK_NORMSHORT2);

    M.r[0] = __vrlimi(M.r[0], R0, 0xE, 0);
    M.r[1] = __vrlimi(M.r[1], R1, 0xE, 0);
    M.r[2] = __vrlimi(M.r[2], R2, 0xE, 0);
    M.r[3] = __vpermwi(ZO, 0xAB);

    P.r[0] = __vmrghw(M.r[0], M.r[2]);
    P.r[1] = __vmrghw(M.r[1], M.r[3]);
    P.r[2] = __vmrglw(M.r[0], M.r[2]);
    P.r[3] = __vmrglw(M.r[1], M.r[3]);

    M.r[0] = __vmrghw(P.r[0], P.r[1]);
    M.r[1] = __vmrglw(P.r[0], P.r[1]);
    M.r[2] = __vmrghw(P.r[2], P.r[3]);
    M.r[3] = __vmrglw(P.r[2], P.r[3]);

    return M;

}

static __forceinline long cinematics_first_active_user()
{
    long result = -1;
    for (long user_index = 0; user_index < 4; ++user_index) {
        if (player_mapping_globals->output_user_player_mapping[user_index] != -1) {
            result = user_index;
            break;
        }
    }
    return result;
}

// @address 0x49eb00 cinematic_reset_scene_and_show_chud
extern "C" void cinematic_reset_scene_and_show_chud(void)
{
    // match: 0x49eb00: pointer __restrict qualifier prevents alias reload
    s_cinematic_new_globals_definition * __restrict globals = cinematic_new_globals;
    globals->scene_tag_index = -1;
    globals->shot_index = 0;
    for (long user_index = cinematics_first_active_user(); user_index != -1; user_index = players_next_active_user(user_index)) {
        c_chud_manager::x_persistent_user_data[user_index].m_flags[2] = true;
    }
}

// @address 0x250470 cinematic_can_be_skipped

extern "C" bool cinematic_can_be_skipped(void)
{
    s_cinematic_globals_definition *cinematic = cinematic_globals;
    bool result = cinematic->cinematic_skip_in_progress;
    if (result && cinematic->cinematic_is_outro) {
        bool other_users = false;
        bool simulation_active = false;
        if ((unsigned long)((signed char)game_globals->options.game_simulation - 2) <= 3) {
            simulation_active = true;
        }
        if (simulation_active) {
            players_global_data *input = players_globals;
            if (input->local_machine_index != -1 && (input->machine_valid_mask & ~(1u << input->local_machine_index)) != 0) {
                other_users = true;
            }
        }
        if (other_users) {
            result = !((global_scenario->flags >> _scenario_dont_use_campaign_sharing_bit) & 1);
        } else {
            char path[256];
            bool loading = false;
            get_next_scenario_path(path, 256);
            if (path[0] != 0) {
                long status = main_load_map_status_with_insertion_point(-1, path);
                if (status <= _map_load_status_loading) {
                    loading = true;
                } else {
                    loading = status == _map_load_status_failed_to_load;
                }
            }
            result = !loading;
        }
    }
    return result;
}
// @address 0x46b800 ?XMScalarSinCos@@YAXPAM0M@Z

// @address 0xe40 k_xmscalar_sincos_sin2_coeffs
// @address 0xe80 k_xmscalar_sincos_cos2_coeffs
// @address 0xed0 k_xmscalar_sincos_cos1_coeffs
// @address 0xf10 k_xmscalar_sincos_sin0_coeffs
// @address 0xf20 k_xmscalar_sincos_cos0_coeffs
// @address 0xf30 k_xmscalar_sincos_sin1_coeffs
#if !defined(_XBOX) || defined(__clang__)
const XMVECTOR k_xmscalar_sincos_sin2_coeffs = { 2.81145736e-15f, -8.22063508e-18f, 1.95729415e-20f, -3.8681703e-23f };
const XMVECTOR k_xmscalar_sincos_cos2_coeffs = { 4.77947726e-14f, -1.56192068e-16f, 4.11031759e-19f, -8.89679096e-22f };
const XMVECTOR k_xmscalar_sincos_cos1_coeffs = { 2.48015876e-05f, -2.755732e-07f, 2.08767581e-09f, -1.14707454e-11f };
const XMVECTOR k_xmscalar_sincos_sin0_coeffs = { 1.0f, -0.166666672f, 0.00833333377f, -0.000198412701f };
const XMVECTOR k_xmscalar_sincos_cos0_coeffs = { 1.0f, -0.5f, 0.0416666679f, -0.00138888892f };
const XMVECTOR k_xmscalar_sincos_sin1_coeffs = { 2.75573188e-06f, -2.50521079e-08f, 1.60590444e-10f, -7.64716361e-13f };
#endif
static const float k_sincos_one = 1.0f;
void XMScalarSinCos(float *pSin, float *pCos, float Value)
{
    union { float f; unsigned long u; } half_turn;
    half_turn.f = Value;
    half_turn.u = (half_turn.u & 0x80000000) | 0x40490fdb;

    float quotient = (float)(long)((half_turn.f + Value) * 0.159154943f); // XM_1DIV2PI (XDK xboxmath.h)
    float y = Value - 6.2831855f * quotient;
    __declspec(align(16)) float powers[4];
    powers[0] = k_sincos_one;
    powers[1] = y;
    powers[2] = y * y;
    powers[3] = y * y * y;
    XMVECTOR V0123 = *(XMVECTOR *)powers;
    XMVECTOR V0246 = __vmulfp(V0123, V0123);
    XMVECTOR V1357 = __vmulfp(V0246, __vspltw(V0123, 1));
    XMVECTOR V8 = __vmulfp(__vspltw(V0246, 3), __vspltw(V0123, 2));
    XMVECTOR V8101214 = __vmulfp(V0246, V8);
    XMVECTOR V9111315 = __vmulfp(V1357, V8);
    XMVECTOR V16182022 = __vmulfp(V8101214, V8);
    XMVECTOR V17192123 = __vmulfp(V9111315, V8);
    XMVECTOR c1 = __vmsum4fp(V8101214, k_xmscalar_sincos_cos1_coeffs);
    XMVECTOR c2 = __vmsum4fp(V16182022, k_xmscalar_sincos_cos2_coeffs);
    XMVECTOR s1 = __vmsum4fp(V9111315, k_xmscalar_sincos_sin1_coeffs);
    XMVECTOR s2 = __vmsum4fp(V17192123, k_xmscalar_sincos_sin2_coeffs);
    XMVECTOR c0 = __vmsum4fp(V0246, k_xmscalar_sincos_cos0_coeffs);
    XMVECTOR s0 = __vmsum4fp(V1357, k_xmscalar_sincos_sin0_coeffs);
    float cos0 = c0.x;
    float cos1 = c1.x;
    float cos2 = c2.x;
    float sin0 = s0.x;
    float sin1 = s1.x;
    float sin2 = s2.x;
    *pCos = (cos2 + cos1) + cos0;
    *pSin = (sin2 + sin1) + sin0;
}


// @address 0x251c08 cinematic_clips_initialize_for_shot
extern "C" void cinematic_clips_initialize_for_shot(long shot_index)
{
    cinematic_reset();
    s_cinematic_new_globals_definition *new_globals = cinematic_new_globals;
    if (new_globals->scene_tag_index == -1) {
        return;
    }
    s_cinematic_scene *scene_list = (s_cinematic_scene *)tag_get('cisc', new_globals->scene_tag_index);
    if (scene_list == 0) {
        return;
    }
    if (shot_index < 0 || shot_index >= scene_list->shots.count) {
        return;
    }
    s_scene_shot *scene =
        &((s_scene_shot *)((s_cinematic_scene *)tag_get('cisc', new_globals->scene_tag_index))->shots.address)[shot_index];
    long time = game_time_globals->time;
    for (long group_index = 0; group_index < scene->clip_count; ++group_index) {
        s_cinematics_group_source *source = &scene->clip[group_index];
        s_cinematic_clip_global *group = &new_globals->clip[group_index];
        group->plane_center = source->start;
        group->plane_direction = source->end;
        group->game_start = source->frame0 + time;
        group->game_end = source->frame1 + time;
        group->clip_object_count = source->count;
        for (long slot = 0; slot < source->count; ++slot) {
            long object_index = source->object_indices[slot];
            if (object_index != -1) {
                long mapped = cinematic_object_try_and_get_by_index(object_index);
                if (mapped != -1) {
                    group->clip_object_indices[slot] = mapped;
                    object_get(mapped)->flags |= FLAG(_object_clip_plane_bit);
                }
            }
        }
    }
    new_globals->clip_count = scene->clip_count;
}


// @address 0x129720 cinematic_update
extern "C" void cinematic_update(void)
{
    bool subtitle_done = false;
    if (cinematic_globals->subtitle.string != 0) {
        cinematic_globals->subtitle.current_duration -= game_time_globals->tick_length;
        if (!(cinematic_globals->subtitle.current_duration > 0.0f)) {
            subtitle_done = true;
        }
    }
    if (subtitle_done) {
        cinematic_globals->subtitle.string = 0;
        cinematic_globals->subtitle.total_duration_bits = 0;
        cinematic_globals->subtitle.current_duration_bits = 0;
    }
    float gain = 1.0f;
    long start_frame;
    if (cinematic_globals) {
        // match: 0x129720: pointer __restrict qualifier prevents alias reload
        struct scenario *__restrict scenario = global_scenario;
        if (cinematic_globals->letter_box || cinematic_globals->letter_box_amount > 0.0f) {
            float fraction;
            if (cinematic_globals->letter_box) {
                fraction = cinematic_globals->letter_box_amount + game_time_globals->tick_length;
                cinematic_globals->letter_box_amount = fraction;
                if (fraction > 1.0f) {
                    fraction = 1.0f;
                }
            } else {
                fraction = cinematic_globals->letter_box_amount - game_time_globals->tick_length;
                cinematic_globals->letter_box_amount = fraction;
                if (!(fraction > 0.0f)) {
                    fraction = 0.0f;
                }
            }
            cinematic_globals->letter_box_amount = fraction;
        }
        for (long index = 0; index < 4; ++index) {
            s_cinematic_title_datum *title = &cinematic_globals->active_titles[index];
            if (title->title_index >= 0 && title->title_index < scenario->cutscene_chapter_titles.count) {
                title->title_timer = (short)(title->title_timer + 1);
                s_scenario_cutscene_title *definition = &((s_scenario_cutscene_title *)scenario->cutscene_chapter_titles.address)[title->title_index];
                if (!(game_time_globals->tick_length * (float)(__int64)title->title_timer < definition->fade_out_time + definition->up_time)) {
                    title->title_index = -1;
                    title->title_timer = -1;
                }
            }
        }
    }
    bool in_progress = false;
    if (cinematic_globals) {
        in_progress = cinematic_globals->cinematic_in_progress;
    }
    if (in_progress && cinematic_new_globals->cinematic_tag_index != -1) {
        long scene_tag_index = cinematic_new_globals->scene_tag_index;
        if (scene_tag_index != -1) {
            long shot_index = cinematic_new_globals->shot_index;
            s_cinematic_scene *definition = (s_cinematic_scene *)tag_get('cisc', scene_tag_index);
            s_scene_shot *shot = &((s_scene_shot *)definition->shots.address)[shot_index];
            long frame;
            if (g_camera_script_globals->mode == _camera_script_mode_cinematic) {
                frame = g_camera_script_globals->internal_cinematic.frame_index;
            } else {
                frame = start_frame;
            }
            long remaining = frame - shot->frames_count + 15;
            predict_shot_dialogue_by_frame(definition, shot_index, frame, frame + 15);
            if (remaining > 0) {
                iterate_future_shots(remaining, predict_shot_dialogue, 0);
            }
        }
    }
    if (cinematic_globals->cinematic_fade_out_in_progress) {
        if (game_time_globals->time > cinematic_globals->cinematic_fade_out_stop_time) {
            volatile unsigned char &switch_zone_set = main_globals.switch_zone_set;
            switch_zone_set = 0;
            main_globals.save_map = 0;
            main_globals.skip_cinematic = 1;
        }
        gain -= cinematic_get_fade_amount();
    }
    s_game_globals *game_globals = global_game_globals;
    for (short class_index = 0; class_index < NUMBER_OF_SOUND_CLASSES; ++class_index) {
        if (sound_class_is_valid(class_index)) {
            s_sound_globals_definition *options = game_globals->sound_globals.count() != 0 ? game_globals->sound_globals.begin() : 0;
            sound_classes *classes =
                (sound_classes *)tag_get('sncl', options->sound_classes_reference.index);
            if (!(classes->classes[class_index].external_flags & FLAG(_sound_class_plays_during_pause_bit))) {
                sound_class_set_gain_by_index(class_index, real_gain_to_decibels(gain), 0.0f, _sound_class_gain_modifier_skip_cinematic);
                game_globals = global_game_globals;
            }
        }
    }
}

extern "C"
{


}


static __forceinline long cinematic_render_seconds_to_ticks(float seconds)
{
    float ticks = seconds * (float)game_time_globals->tick_rate;
    return (long)(ticks + 0.5f);
}

static __forceinline long cinematic_render_layout_value(long user_index)
{
    s_chud_curvature_info *entry = chud_compute_curvature_info(user_index, chud_get_current_resolution(user_index));
    return entry->delta_message_count;
}

// @address 0x144918 chud_messaging_manager_update_messages
extern "C" void chud_messaging_manager_update_messages(c_chud_messaging_manager *data, long user_index)
{
    long found_index = -1;
    for (long index = 0; index < 5; index++)
    {
        s_normal_message *cursor = &data->m_normal_messages[index];
        if (cursor->valid != 0 && cursor->precached == 0)
        {
            c_chud_draw_string draw;
            c_font_cache_base cache;
            if (draw.precache_wchar_string_for_font(&cache, cursor->text, _full_screen_hud_message_font))
                found_index = index;
        }
    }
    if (found_index != -1)
    {
        for (long index = 0; index < 5; index++)
        {
            s_normal_message *entry = &data->m_normal_messages[index];
            if (entry->valid != 0 && entry->precached != 0)
                entry->desired_line_index += 1.0f;
        }
        s_normal_message *selected = &data->m_normal_messages[found_index];
        selected->precached = 1;
        selected->precached_time = game_time_globals->time;
    }
    float tick_rate = 1.0f / ((float)game_time_globals->tick_rate * 0.25f);
    float max_value = (float)(cinematic_render_layout_value(user_index) + 3) + 1.0f;
    float whole = (float)(cinematic_render_layout_value(user_index) + 2);
    for (long index = 0; index < 5; index++)
    {
        s_normal_message *entry = &data->m_normal_messages[index];
        if (entry->valid != 0 && entry->precached != 0)
        {
            float current = entry->current_line_index;
            float limit = entry->desired_line_index;
            if (current < limit)
            {
                float value = current + tick_rate;
                if (value > limit)
                    value = limit;
                entry->current_line_index = value;
                if (value > max_value)
                    value = max_value;
                entry->current_line_index = value;
            }
            float position = entry->current_line_index;
            float whole_value = (float)floor((double)position);
            float fraction = entry->current_line_index - whole_value;
            entry->vertical_offset = (float)pow((double)fraction, 0.5) + whole_value;
            if (whole_value == whole)
                entry->alpha = 1.0f - fraction;
            else if (whole_value > whole)
                entry->alpha = 0.0f;
            else
                entry->alpha = 1.0f;
            long elapsed = game_time_globals->time - entry->precached_time;
            float fade = (float)elapsed / (float)cinematic_render_seconds_to_ticks(0.15f);
            fade = MIN(fade, 1.0f);
            entry->scale = fade * 0.8f + 0.2f;
            float eased = (float)pow((double)fade, 0.5) * 0.8f + 0.2f;
            float scaled = eased * entry->alpha;
            entry->alpha = scaled;
            float ramp = (float)(elapsed - cinematic_render_seconds_to_ticks(3.5f)) / ((float)game_time_globals->tick_rate * 1.5f);
            ramp = PIN(ramp, 0.0f, 1.0f);
            float dimmed = (1.0f - ramp) * scaled;
            entry->alpha = dimmed;
            float tail = (float)(game_time_globals->time - entry->precached_time) / (float)cinematic_render_seconds_to_ticks(0.5f);
            tail = MIN(tail, 1.0f);
            entry->flash = 1.0f - tail;
            if (dimmed < 0.0001f)
                entry->valid = 0;
        }
    }
}



static __forceinline unit_datum *cinematics_weapon_unit_get(long object_index)
{
    return (unit_datum *)object_get(object_index);
}
static __forceinline bool cinematics_weapon_unit_is_dead(const unit_datum *unit)
{
    return ((unit->object.damage_flags >> _object_dead_bit) & 1) != 0;
}

// @address 0x250658 ?cinematic_create_and_attach_players_weapon@@YAXJJJ@Z
void cinematic_create_and_attach_players_weapon(long owner_object_index, long parent_marker_label, long child_marker_label)
{
    if (owner_object_index == -1)
        return;
    c_static_stack<long, 4> weapons;
    long first_unit_index = -1;
    {
        c_player_with_unit_iterator players;
        players.begin();
        while (players.next()) {
            long unit_index = players.datum->unit_index;
            if (unit_index != -1 && !cinematics_weapon_unit_is_dead(cinematics_weapon_unit_get(unit_index))) {
                first_unit_index = unit_index;
                break;
            }
        }
    }
    if (first_unit_index != -1) {
        long unit_index = first_unit_index;
        long inventory[3];
        unit_datum *unit = cinematics_weapon_unit_get(unit_index);
        inventory[0] = unit_inventory_get_weapon_or_none(unit_index, unit->unit.current_weapon_indices[_unit_weapon_set_primary]);
        inventory[1] = unit_inventory_get_weapon_or_none(unit_index, unit->unit.current_weapon_indices[_unit_weapon_set_secondary]);
        inventory[2] = unit_get_current_backpack_weapon(unit_index);
        const long *inventory_weapon = inventory;
        unsigned long remaining = 3;
        do {
            if (*inventory_weapon != -1)
                weapons.push_back(cinematics_weapon_unit_get(*inventory_weapon)->object.definition_index);
            ++inventory_weapon;
        } while (--remaining != 0);
    }
    if (weapons.count() == 0) {
        const scenario *scenario_definition = global_scenario;
        if (scenario_definition->starting_profiles.count > 0) {
            const scenario_starting_profile *profile = (const scenario_starting_profile *)scenario_definition->starting_profiles.address;
            if (profile->starting_weapons[0].weapon.index != -1)
                weapons.push_back(profile->starting_weapons[0].weapon.index);
            if (profile->starting_weapons[1].weapon.index != -1)
                weapons.push_back(profile->starting_weapons[1].weapon.index);
        }
        if (weapons.count() == 0) {
            const object_header_datum *header = object_header_get(owner_object_index);
            if (header->type == _object_type_biped) {
                const unit_definition *definition =
                    (const unit_definition *)
                        tag_get('unit', ((unit_datum *)header->datum)->object.definition_index);
                for (long i = 0; i < definition->initial_weapons.count; ++i) {
                    long weapon = ((const s_tag_reference *)definition->initial_weapons.address)[i].index;
                    if (weapon != -1)
                        weapons.push_back(weapon);
                }
            }
        }
    }
    long selected_weapon = -1;
    long best_priority = 0x7fffffff;
    long weapon = -1;
    for (long i = 0; i < weapons.count(); i++) {
        long current_weapon = weapons[i];
        const weapon_definition *definition = (const weapon_definition *)tag_get('weap', current_weapon);
        long priority;
        switch (definition->weapon_class_name) {
        case _string_id_global__rifle: priority = 0; break;
        case _string_id_global__melee:
        case _string_id_global__sword: priority = 2; break;
        case _string_id_global__missile:
        case _string_id_global__support: priority = 3; break;
        case _string_id_global__pistol: priority = 1; break;
        default: priority = 4; break;
        }
        if (priority == 0) {
            weapon = current_weapon;
            break;
        }
        if (selected_weapon == -1 || priority < best_priority) {
            best_priority = priority;
            selected_weapon = current_weapon;
        }
    }
    if (weapon == -1)
        weapon = selected_weapon;
    if (weapon != -1) {
        object_placement_data placement;
        object_placement_data_new(&placement, weapon, owner_object_index, 0);
        long new_weapon = object_new(&placement);
        if (new_weapon != -1) {
            object_attach_to_marker(owner_object_index, parent_marker_label, new_weapon, child_marker_label);
            object_set_scale(new_weapon, 1.0f, 0.0f, true);
        }
    }
}

// @address 0x250e50 get_cinematic_bounds
extern "C" void get_cinematic_bounds(rectangle2d *bounds, rectangle2d *upper_bound, rectangle2d *lower_bound)
{
    rectangle2d fullscreen_bounds;
    if (rasterizer_get_is_widescreen()->fIsWideScreen != 0)
    {
        fullscreen_bounds.y0 = 0;
        fullscreen_bounds.x0 = 0;
        fullscreen_bounds.x1 = (short)c_rasterizer::render_globals.k_render_resolution_x;
        fullscreen_bounds.y1 = (short)c_rasterizer::render_globals.k_render_resolution_y;
    }
    else
    {
        fullscreen_bounds.y0 = 0;
        fullscreen_bounds.x0 = 0;
        fullscreen_bounds.x1 = 640;
        fullscreen_bounds.y1 = 480;
    }
    float coverage = cinematic_get_letterbox_coverage();
    float height_real = (float)(fullscreen_bounds.y1 - fullscreen_bounds.y0);
    bounds->x0 = 0;
    upper_bound->x0 = 0;
    upper_bound->y0 = 0;
    lower_bound->x0 = 0;
    short right = (short)(long)((float)fullscreen_bounds.x1 + 0.5f);
    bounds->x1 = right;
    upper_bound->x1 = right;
    lower_bound->x1 = right;
    float bar_height = (float)fullscreen_bounds.y0 + height_real * coverage;
    float bar_height_2 = (float)fullscreen_bounds.x0 + height_real * coverage;
    if (fullscreen_bounds.y0 != 0)
    {
        bounds->x0 = (short)(long)(bar_height + bar_height_2);
    }
    float top_bound = (float)fullscreen_bounds.y0 + bar_height;
    float top_bar_bound = (float)fullscreen_bounds.x0 + bar_height_2;
    bounds->y0 = (short)(long)(((float)fullscreen_bounds.y0 + 1.0f) * top_bound + 0.5f);
    bounds->y1 = (short)(long)((float)fullscreen_bounds.y0 + (float)fullscreen_bounds.y1 - bar_height + 0.5f);
    upper_bound->y1 = (short)(long)(((float)fullscreen_bounds.x0 + 1.0f) * top_bar_bound + 0.5f);
    lower_bound->y0 = (short)(long)((float)fullscreen_bounds.y1 - bar_height + 0.5f);
    lower_bound->y1 = (short)(long)((float)fullscreen_bounds.y1 + 0.5f);
}




static const float k_cinematics_subtitle_fade_time = 1.5f;

static __forceinline long cinematics_subtitle_bound(short value)
{
    // match: 0x250f98: zero-bit rotate keeps rotlwi+extsh lowering for the bound conversion
    return (short)_rotl(value, 0);
}

static inline long cinematics_subtitle_top(unsigned short value)
{
    // match: 0x250f98: zero-bit rotate keeps rotlwi+extsh lowering for the top conversion
    return (short)_rotl(value, 0);
}

static __forceinline float cinematics_subtitle_alpha(const s_subtitle *subtitle)
{
    float alpha = 1.0f;
    if (subtitle->current_duration <= k_cinematics_subtitle_fade_time)
    {
        alpha = powf(subtitle->current_duration / 1.5f, 1.9f);
    }
    return alpha;
}

// @address 0x250f98
void subtitle_render()
{
    if (subtitle_should_render())
    {
        const scenario *scenario = global_scenario;
        if (scenario && scenario->subtitles.index != -1)
        {
            c_rasterizer_draw_string draw_storage;
            c_draw_string &draw = draw_storage;
            c_font_cache_base cache;
            draw.m_font_id = _subtitle_font;
            draw.m_styled_font_header = font_get_header(_subtitle_font);
            draw.m_justification = _text_justification_center;
            draw.m_flags.set(c_draw_string::_draw_text_wrap_horizontally_bit, true);
            const s_subtitle *subtitle = &cinematic_globals->subtitle;
            rectangle2d title_safe_bounds;
            if (rasterizer_get_is_widescreen()->fIsWideScreen)
                c_rasterizer::get_fullscreen_render_title_safe_pixel_bounds(&title_safe_bounds);
            else if (rasterizer_get_is_widescreen()->fIsHiDef)
            {
                title_safe_bounds.x0 = 32;
                title_safe_bounds.y0 = 24;
                title_safe_bounds.x1 = 608;
                title_safe_bounds.y1 = 456;
            }
            else
            {
                title_safe_bounds.x0 = 48;
                title_safe_bounds.y0 = 36;
                title_safe_bounds.x1 = 592;
                title_safe_bounds.y1 = 444;
            }
            rectangle2d bounds, top_bar, subtitle_bounds;
            get_cinematic_bounds(&bounds, &top_bar, &subtitle_bounds);
            subtitle_bounds.y0 += 4;
            if (subtitle_bounds.x0 <= cinematics_subtitle_bound(title_safe_bounds.x0))
                subtitle_bounds.x0 = title_safe_bounds.x0;
            if (subtitle_bounds.x1 > cinematics_subtitle_bound(title_safe_bounds.x1))
                subtitle_bounds.x1 = title_safe_bounds.x1;
            long minimum_y = title_safe_bounds.y0;
            if (cinematics_subtitle_top(subtitle_bounds.y0) <= minimum_y)
                subtitle_bounds.y0 = title_safe_bounds.y0;
            if (subtitle_bounds.y1 > cinematics_subtitle_bound(title_safe_bounds.y1))
                subtitle_bounds.y1 = title_safe_bounds.y1;
            if (subtitle->string)
            {
                c_static_wchar_string<256> text;
                c_static_wchar_string<1024> full_text;
                string_list_get_interface_string(scenario->subtitles.index, subtitle->string, &full_text);
                long line_count = 0;
                long length = full_text.length();
                if (length - 1 > 0)
                {
                    long remaining = length - 1;
                    long index = 0;
                    do
                    {
                        if (full_text.get_string()[index] == L'|' && full_text.get_string()[index + 1] == L'n')
                            ++line_count;
                        ++index;
                    } while ((unsigned long)--remaining != 0);
                }
                float line;
                if (subtitle->total_duration < 1.5001f)
                    line = (float)line_count;
                else
                    line =
                        (subtitle->total_duration - subtitle->current_duration) * (float)(line_count + 1) /
                        (subtitle->total_duration - k_cinematics_subtitle_fade_time);
                long current_line = 0;
                long string_index = 0;
                long character_index = 0;
                wchar_t line_text[256];
                long desired_line = (long)line;
                while (current_line <= desired_line)
                {
                    line_text[character_index] = full_text.get_string()[string_index];
                    ++string_index;
                    ++character_index;
                    if (string_index >= length || character_index + 1 >= NUMBEROF(line_text))
                    {
                        line_text[character_index] = 0;
                        current_line = desired_line + 1;
                    }
                    else if (string_index + 1 < length && full_text.get_string()[string_index] == L'|' && full_text.get_string()[string_index + 1] == L'n')
                    {
                        line_text[character_index] = 0;
                        ++current_line;
                        character_index = 0;
                        string_index += 2;
                    }
                }
                text.set(line_text);
                bool precached = draw.precache_wchar_string_for_font(&cache, text.get_string(), draw.m_font_id);
                if (precached)
                {
                    draw.set_bounds(&subtitle_bounds);
                    rectangle2d text_bounds, cursor_bounds;
                    draw.compute_wchar_string_bounds(&cache, text.get_string(), &text_bounds, &cursor_bounds);
                }
                if (precached)
                {
                    real_argb_color color;
                    color.red = 0.7607843f;
                    color.green = 0.92941177f;
                    color.blue = 1.0f;
                    color.alpha = cinematics_subtitle_alpha(subtitle);
                    real_argb_color shadow_color;
                    shadow_color.red = 0.0f;
                    shadow_color.green = 0.0f;
                    shadow_color.blue = 0.0f;
                    shadow_color.alpha = cinematics_subtitle_alpha(subtitle);
                    draw.set_color_deprecated(&color, false);
                    draw.set_shadow_color(&shadow_color);
                    draw.set_bounds(&subtitle_bounds);
                    draw.c_draw_string::draw(&cache, text.get_string());
                }
            }
        }
    }
}


static __forceinline const scenario *cinematics_title_scenario_get() { return global_scenario; }


static __forceinline void cinematic_fullscreen_pixel_bounds(rectangle2d *bounds)
{
    if (rasterizer_get_is_widescreen()->fIsWideScreen)
    {
        bounds->y0 = 0;
        bounds->x0 = 0;
        bounds->x1 = (short)c_rasterizer::render_globals.k_render_resolution_x;
        bounds->y1 = (short)c_rasterizer::render_globals.k_render_resolution_y;
    }
    else
    {
        bounds->y0 = 0;
        bounds->x0 = 0;
        bounds->x1 = 640;
        bounds->y1 = 480;
    }
}

static const float k_cinematic_title_color_epsilon = 0.0001f;

static __forceinline void cinematics_pixel32_to_real_rgb_color(unsigned long pixel, real_rgb_color *color)
{
    const float scale = 1.0f / 255.0f;
    color->red = (float)((pixel >> 16) & 255) * scale;
    color->green = (float)((pixel >> 8) & 255) * scale;
    color->blue = (float)(pixel & 255) * scale;
}

static __forceinline rectangle2d *cinematics_inset_rectangle(rectangle2d *bounds, short x, short y)
{
    bounds->x0 += x;
    bounds->x1 -= x;
    bounds->y0 += y;
    bounds->y1 -= y;
    return bounds;
}

static __forceinline void cinematics_pin_title_bounds(rectangle2d *bounds, const rectangle2d *safe_bounds)
{
    bounds->x0 = PIN(bounds->x0, safe_bounds->x0, safe_bounds->x1);
    bounds->x1 = PIN(bounds->x1, safe_bounds->x0, safe_bounds->x1);
    bounds->y0 = PIN(bounds->y0, safe_bounds->y0, safe_bounds->y1);
    bounds->y1 = PIN(bounds->y1, safe_bounds->y0, safe_bounds->y1);
}

static __forceinline void cinematics_fix_degenerate_title_bounds(rectangle2d *bounds, const rectangle2d *safe_bounds)
{
    if (bounds->x1 == bounds->x0 || bounds->y1 == bounds->y0)
    {
        rectangle2d screen_bounds;
        cinematic_fullscreen_pixel_bounds(&screen_bounds);
        bounds->x0 = 40;
        bounds->x1 = screen_bounds.x1 - 40;
        bounds->y0 = screen_bounds.y1 - 75;
        bounds->y1 = screen_bounds.y1 - 25;
        cinematics_pin_title_bounds(bounds, safe_bounds);
    }
}

// @address 0x1a06a0 cinematic_render
extern "C" void cinematic_render(bool letterbox, bool render_titles)
{
    if (cinematic_globals)
    {
        if (cinematic_globals->letter_box_amount > 0.0f)
        {
            rectangle2d bounds, top_bar, bottom_bar;
            get_cinematic_bounds(&bounds, &top_bar, &bottom_bar);
            draw_quad(&top_bar, 0xff000000);
            draw_quad(&bottom_bar, 0xff000000);
        }
        if (render_titles)
        {
            for (long title_index = 0; title_index < 4; title_index++)
            {
                const s_cinematic_title_datum *title = &cinematic_globals->active_titles[title_index];
                if (title->title_index != -1)
                {
                    long string_list_index = cinematics_title_scenario_get()->chapter_title_text.index;
                    const s_scenario_cutscene_title *definition =
                        &((const s_scenario_cutscene_title *)cinematics_title_scenario_get()->cutscene_chapter_titles.address)[title->title_index];
                    if (string_list_index != -1)
                    {
                        c_rasterizer_draw_string draw_storage;
                        c_draw_string &draw = draw_storage;
                        c_static_wchar_string<256> text;
                        c_font_cache_base cache;
                        string_list_get_normal_string(string_list_index, definition->name, &text);
                        draw.set_font((e_font_id)definition->font_type);
                        if (draw.precache_wchar_string_for_font(&cache, text.get_string(), draw.m_font_id))
                        {
                            rectangle2d bounds = definition->bounds;
                            rectangle2d safe_bounds;
                            cinematic_fullscreen_pixel_bounds(&safe_bounds);
#if !defined(_XBOX) || defined(__clang__)
                            // c_draw_string already scales glyphs by m_display_scale (render_height / 640), so keep
                            // m_scale at 1.0 and scale the 1152x640 layout bounds into target pixel coordinates.
                            if (rasterizer_get_is_widescreen()->fIsWideScreen && safe_bounds.y1 > 0 && safe_bounds.x1 > 0)
                            {
                                const float title_scale = (float)safe_bounds.y1 / 640.0f;
                                const float frame_w = 1152.0f * title_scale;
                                const float frame_x0 = ((float)safe_bounds.x1 - frame_w) * 0.5f;
                                const float scale_x = frame_w / 1152.0f;
                                if (bounds.x1 != bounds.x0 && bounds.y1 != bounds.y0)
                                {
                                    bounds.x0 = (short)(long)(frame_x0 + (float)bounds.x0 * scale_x);
                                    bounds.x1 = (short)(long)(frame_x0 + (float)bounds.x1 * scale_x + 0.5f);
                                    bounds.y0 = (short)(long)((float)bounds.y0 * title_scale);
                                    bounds.y1 = (short)(long)((float)bounds.y1 * title_scale + 0.5f);
                                }
                                else
                                {
                                    bounds.x0 = (short)(long)(frame_x0 + 40.0f * scale_x);
                                    bounds.x1 = (short)(long)(frame_x0 + (1152.0f - 40.0f) * scale_x + 0.5f);
                                    bounds.y0 = (short)(long)((640.0f - 75.0f) * title_scale);
                                    bounds.y1 = (short)(long)((640.0f - 25.0f) * title_scale + 0.5f);
                                }
                            }
#endif
                            cinematics_inset_rectangle(&safe_bounds,
                                (short)(long)((float)safe_bounds.x1 * 0.075f),
                                (short)(long)((float)safe_bounds.y1 * 0.05f));
                            cinematics_pin_title_bounds(&bounds, &safe_bounds);
                            cinematics_fix_degenerate_title_bounds(&bounds, &safe_bounds);

                            float seconds = (float)title->title_timer * game_time_globals->tick_length;
                            float alpha = 1.0f;
                            if (seconds < definition->fade_in_time)
                                alpha = seconds / definition->fade_in_time;
                            else if (seconds > definition->up_time)
                                alpha = 1.0f - (seconds - definition->up_time) / definition->fade_out_time;
                            alpha = PIN(alpha, 0.0f, 1.0f);

                            real_argb_color color;
                            cinematics_pixel32_to_real_rgb_color(definition->foreground_color, &color.rgb);
                            if (fabsf(color.red - 1.0f) < k_cinematic_title_color_epsilon &&
                                fabsf(color.green - 1.0f) < k_cinematic_title_color_epsilon &&
                                fabsf(color.blue - 1.0f) < k_cinematic_title_color_epsilon)
                            {
                                if (color.red > 0.8f)
                                    color.red = 0.8f;
                                if (color.green > 0.8f)
                                    color.green = 0.8f;
                                if (color.blue > 0.8f)
                                    color.blue = 0.8f;
                            }
                            real_argb_color shadow_color;
                            cinematics_pixel32_to_real_rgb_color(definition->shadow_color, &shadow_color.rgb);
                            color.alpha = alpha;
                            shadow_color.alpha = alpha;

                            switch (definition->vertical_justification)
                            {
                            case _text_vertical_justification_top:
                                draw.m_flags.set_unsafe(draw.m_flags.get_unsafe() & ~(FLAG(c_draw_string::_draw_text_center_vertically_bit) | FLAG(c_draw_string::_draw_text_align_bottom_vertically_bit)));
                                break;
                            case _text_vertical_justification_center:
                                draw.m_flags.set(c_draw_string::_draw_text_center_vertically_bit, true);
                                break;
                            case _text_vertical_justification_default:
                            case _text_vertical_justification_bottom:
                                draw.m_flags.set(c_draw_string::_draw_text_align_bottom_vertically_bit, true);
                                break;
                            }
                            draw.m_justification = (e_text_justification)definition->justification;
                            draw.m_flags.set(c_draw_string::_draw_text_wrap_horizontally_bit, true);
                            draw.set_color_deprecated(&color, false);
                            draw.set_shadow_color(&shadow_color);
                            draw.set_bounds(&bounds);
                            draw.c_draw_string::draw(&cache, text.get_string());
                        }
                    }
                }
            }
        }
    }
    if (cinematic_globals->cinematic_fade_out_in_progress)
    {
        float fade = cinematic_get_fade_amount();
        rectangle2d bounds;
        cinematic_fullscreen_pixel_bounds(&bounds);
        draw_quad(&bounds, (long)(fade * 255.0f) << 24);
    }
    subtitle_render();
}


// @address 0x251490 ?cinematic_object_create@@YAJPBDJJW4e_scene_object_type@@@Z
long cinematic_object_create(const char *object_name, long variant_name, long object_definition_index, e_scene_object_type group_tag)
{
    long index = -1;
    if (object_name != 0 && cinematic_object_get(object_name) == -1)
    {
        s_cinematic_new_globals_definition *globals = cinematic_new_globals;
        index = 0;
        while (globals->object[index].object_index != -1 && index < globals->object_count)
            ++index;
        if (index >= globals->object_count)
        {
            globals->object_count = index + 1;
            if (globals->object_count > 100)
                index = -1;
        }
        if (index != -1)
        {
            object_placement_data placement;
            object_placement_data_new(&placement, object_definition_index, -1, 0);
            placement.position = *global_origin3d;
            placement.variant_name = variant_name;
            s_cinematic_object *entry = &globals->object[index];
            // match: 0x251490: value range assumption guides branch lowering
            __assume(entry != 0);
            entry->object_index = object_new(&placement);
            csstrnzcpy(cinematic_new_globals->object[index].object_name, object_name, 32);
            cinematic_new_globals->object[index].group_tag = group_tag;
            if (cinematic_new_globals->object[index].object_index == -1)
                index = -1;
        }
    }
    else
    {
        index = -1;
    }
    return index;
}
