// interfacelibxbox/chud_draw.obj: from the records 0x167510 0x16a978 0x185ac8 0x186c08 0x186e58 0x187098 0x1872a8 0x1874c8 0x189420 0x18b750 0x18b848 0x18b9c8 0x18bc20 0x18be78 0x18c068 0x18c630 0x18cb60 0x18cf40 0x18d280 0x18d498 0x18de28 0x191e70 0x451c20 0x4544f0 0x472128 0x488460 0x491af8 0x49b6d0 0x49b830 0x49b908 0x49ba60 0x49c320 0x49c6e8 0x49c9d8 0x49cc80 0x49cec8 0x49d168 0x49d440 0x49d4b0 0x49d718 0x49d7a8 0x49dad8 0x49dd28 0x49e000 0x49e138 0x49ec38 0x49ed78 0x49f130 0x49f1b8 0x49f2b0 0x49f880 0x49fbe0 0x49fd48 0x49fec8 0x4a0190 0x4a02d8 0x4a0668 0x4a07d0 0x4a0958
// @address 0x8e66f0 g_rasterizer_device
// @address 0x1201e80 game_globals
// @address 0x1201f0c g_director_globals
// @address 0x10a0 k_font_cache_vtable
// @address 0x15d620 D3DDevice_SetPixelShader
// @address 0x1201edc x_persistent_user_data
// @address 0x83f624 g_rasterizer_alpha_blend_mode
// @address 0x12020cc g_observer_globals
// @address 0x8e6738 ?x_current_player_view@c_player_view@@1PAV1@A
// @address 0x7e6bf8 g_rasterizer_sampler_filter_modes
// @address 0x1a5df8 rasterizer_device_set_sampler_filter_modes
// @address 0x258e8 k_observer_default_aspect_ratio
// @address 0x5bb6b8 D3DDevice_SetRenderState_PointSpriteEnable
// @flags /TP /O2 /Oc
#include "game/player_control_globals.h"
#include "game/game_allegiance_data.h"
#include "cseries/cseries_unicode.h"
#include "bitmaps/bitmap_group.h"
#include "memory/tls_data_arrays.h"
#include "text/font_id_types.h"
#include "rasterizer/render_target_types.h"
#include "math/random_math.h"
#include "math/random_math_range.h"
#include "memory/static_arrays.h"
#include "memory/data_types.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include "math/real_math_types.h"
#include "math/matrix_math_types.h"
#include "game/game_globals_storage.h"
#include "memory/tls_globals.h"
#include "objects/object_datum.h"
#include "game/game.h"
#include "interface/user_interface.h"
#include "objects/objects.h"
#include "sound/game_sound.h"
#include "interface/chud/chud_definitions.h"
#include "interface/chud/chud_draw.h"
#include "interface/chud/chud_messaging.h"
#include "rasterizer/rasterizer_main.h"
#include "rasterizer/rasterizer_states.h"
#include "interface/user_interface_shared_globals.h"
#include "render/render_camera_types.h"
#include "rasterizer/rasterizer_video_mode_types.h"
#include "rasterizer/rasterizer_main_globals.h"
#include "bitmaps/bitmap_data.h"
#include "math/function_definitions.h"
#include "cseries/cseries.h"
#include "effects/player_effects.h"
#include "interface/chud/chud_draw_externs.h"
#include "interface/chud/chud_draw_types.h"
#include <math.h>
#define XVIDEO_MODE XDK_VIDEO_MODE
#include <xtl.h>
#undef XVIDEO_MODE
#include "interface/chud/chud_cortana_definition_types.h"
#include "interface/chud/utf32_types.h"
#include "interface/chud/chud_navpoints.h"
#include "rasterizer/rasterizer_dynamic_render_targets.h"
#include "cutscene/cinematics.h"
#include "game/game_time.h"
#include "interface/chud/chud.h"
#include "main/main_render.h"
#include "rasterizer/xenon/rasterizer_xenon_main.h"
#include "render/render_cameras.h"
#include "objects/emblems.h"
#include "text/draw_string.h"
#include <string.h>
#include "math/matrix_math.h"
#include "bitmaps/bitmap_group_definitions.h"
#include "rasterizer/rasterizer_vertex_definitions.h"
#include "render_methods/render_method_definitions.h"
#include "interface/chud/chud_globals_definitions.h"
#include "interface/chud_draw_globals.h"
#include "units/unit_types.h"
#include "items/weapon_definitions.h"
#include "interface/chud/chud_directional_damage.h"
#include "cutscene/cinematic_globals_types.h"
#include "interface/chud/chud_user_data_types.h"
#include "tag_files/tag_groups.h"
#include "rasterizer/rasterizer_shader_definitions.h"
#include "rasterizer/rasterizer_textures_cache.h"
#include "rasterizer/rasterizer.h"
#include "text/font_character_types.h"
#include "interface/chud/chud_draw_string.h"
#include "text/font_cache_types.h"
#include "game/game_engine_string_types.h"
#include "objects/emblem_info.h"
#include "rasterizer/rasterizer_dynamic_render_target_types.h"
#include "render/views/player_view_types.h"
#include "camera/observer_globals_types.h"
#include "interface/chud/chud_motion_sensor.h"
#if !defined(_XBOX) || defined(__clang__)
#include "networking/text_chat.h"
#include "../../port/sdk/runtime/port_config.h"
#endif
#include "cseries/crt_xdk.h"
#include "rasterizer/rasterizer_resource_definitions.h"
#include "sound/game_sound_types.h"
#include "sound/game_looping_sound_data.h"
#include "game/player_control_types.h"
#include "main/main_render_loading_types.h"
#include "rasterizer/rasterizer_vertex_screen_types.h"
#include "math/real_math.h"
#include "objects/object_header_access.h"
#include "memory/datum_index.h"
#include "tag_files/string_ids.h"
#include "game/director_perspective_types.h"
#include "game/game_skulls.h"
#include "interface/chud/chud_external_input_types.h"
#if !defined(_XBOX) || defined(__clang__)
#include "rasterizer/rasterizer_text_glyph_cache_types.h"
#include "text/draw_string_globals.h"
#include "../../port/probe/extra/hd_text_atlas.h"
#include "camera/camera_crosshair_setting.h"
#include "game/game_globals.h"
#include "game/player_control_constants.h"
#endif

class c_rasterizer_texture_ref;
struct s_widget_geometry;
struct s_chud_aux_animation_data;
class c_chud_navpoint_manager;
struct s_chud_globals_definition;
class c_font_cache_base;
struct s_font_header;
struct D3DPixelShader;
struct D3DVertexShader;
struct s_entry;
struct s_widget_geometry;


struct s_chud_keyframe_scalar
{
    unsigned long time_offset_ms;
    float data;
    static __forceinline void initialize_result(float *result) { *result = 1.0f; }
    static __forceinline void lerp(const float *a, const float *b, float fraction, float *result) { *result = *a + (*b - *a) * fraction; }
};

struct s_chud_keyframe_scalar_zero
{
    unsigned long time_offset_ms;
    float data;
    static __forceinline void initialize_result(float *result) { *result = 0.0f; }
    static __forceinline void lerp(const float *a, const float *b, float fraction, float *result) { *result = *a + (*b - *a) * fraction; }
};

struct s_chud_keyframe_rotation
{
    unsigned long time_offset_ms;
    real_euler_angles3d data;
    static __forceinline void initialize_result(real_euler_angles3d *result) { result->yaw = 0.0f; result->pitch = 0.0f; result->roll = 0.0f; }
    static __forceinline void lerp(const real_euler_angles3d *a, const real_euler_angles3d *b, float fraction, real_euler_angles3d *result)
    {
        for (long i = 0; i < 3; i++)
            result->n[i] = a->n[i] + (b->n[i] - a->n[i]) * fraction;
    }
};

struct s_chud_keyframe_scale
{
    unsigned long time_offset_ms;
    real_vector2d data;
    static __forceinline void initialize_result(real_vector2d *result) { result->i = 1.0f; result->j = 1.0f; }
    static __forceinline void lerp(const real_vector2d *a, const real_vector2d *b, float fraction, real_vector2d *result)
    {
        for (long i = 0; i < 2; i++)
            result->n[i] = a->n[i] + (b->n[i] - a->n[i]) * fraction;
    }
};

struct s_chud_keyframe_texture
{
    unsigned long time_offset_ms;
    real_vector4d data;
    static __forceinline void initialize_result(real_vector4d *result) { result->i = 1.0f; result->j = 1.0f; result->k = 0.0f; result->l = 0.0f; }
    static __forceinline void lerp(const real_vector4d *a, const real_vector4d *b, float fraction, real_vector4d *result)
    {
        chud_animation_interpolate_reals(a->n, b->n, fraction, result->n, 4);
    }
};

struct s_chud_animation
{
    s_tag_block keyframe_block;              // count, address, definition
    c_function_definition default_transition_function;
};

struct s_chud_draw_widget_data
{
    long user_index;
    s_chud_runtime_widget_datum *widget;
    void *widget_definition;
    s_chud_widget_text *widget_collection;
    s_chud_widget_text *widget_base;
};

struct s_widget_geometry_vertex_fancy
{
    real_point3d position;
    unsigned long color;
    real_point2d texcoord;
};

struct s_widget_geometry_quad_fancy
{
    s_widget_geometry_vertex_fancy corners[4];
};

struct s_chud_loading_screen
{
    long initialized;
    D3DVertexDeclaration *declarations[3];
    D3DTexture *textures[4];
    D3DVertexBuffer *buffers[4];
    D3DTexture *emblems[2];
    D3DTexture *detail_texture;
    float profile[64];
    float samples[32][64];
    float padding;
    float coefficients[32 * 12];
};

struct s_chud_loading_vertex
{
    real_point3d position;
    real_point2d texcoord;
};

// @address 0x4b52f8 ?chud_text_widget_compute_geometry@@YA_NPAUs_chud_draw_widget_data@@PAUs_widget_geometry@@PAUs_chud_render_data@@@Z
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z
// @address 0xfa350 ?evaluate_scalar@c_function_definition@@QBAMMM@Z
// @address 0x177580 ?set_constants@c_curved_hud_test@@QAAXJ@Z
// @address 0x195b40 ?something_to_draw@c_chud_directional_damage@@QAA_NJ@Z
// @address 0x4b7e10 ??$chud_apply_widget_animation_definition_template@Treal_euler_angles3d@@Us_chud_keyframe_rotation@@@@YAXPAUs_chud_animation@@MMMPATreal_euler_angles3d@@@Z
// @address 0x196c80 ??$chud_apply_widget_animation_definition_template@Treal_vector2d@@Us_chud_keyframe_scale@@@@YAXPAUs_chud_animation@@MMMPATreal_vector2d@@@Z
// @address 0x196ec0 ??$chud_apply_widget_animation_definition_template@MUs_chud_keyframe_scalar@@@@YAXPAUs_chud_animation@@MMMPAM@Z
// @address 0x1970d0 ??$chud_apply_widget_animation_definition_template@MUs_chud_keyframe_scalar_zero@@@@YAXPAUs_chud_animation@@MMMPAM@Z
// @address 0x1972f0 ??$chud_apply_widget_animation_definition_template@Treal_vector4d@@Us_chud_keyframe_texture@@@@YAXPAUs_chud_animation@@MMMPATreal_vector4d@@@Z
// @address 0x199248 ??0c_chud_draw_string@@QAA@XZ
// @address 0x1992c0 ??0c_draw_string@@QAA@XZ
// @address 0x199f40 ?predict_character@c_chud_draw_string@@UAA_NPAVc_font_cache_base@@W4e_font_id@@Uutf32@@@Z
// @address 0x19acc8 ?precache_character@c_chud_draw_string@@UAA_NPAVc_font_cache_base@@W4e_font_id@@Uutf32@@PAPBUs_font_character@@@Z
// @address 0x19b380 ?draw_character@c_chud_draw_string@@EAAXPAVc_font_cache_base@@Uutf32@@KKMMMMMM@Z
// @address 0x481d00 ??1c_chud_draw_string@@UAA@XZ
// @address 0x2a1960 ?draw@c_draw_string@@UAA_NPAVc_font_cache_base@@PBD@Z
// @address 0x19a348 ?draw@c_draw_string@@UAA_NPAVc_font_cache_base@@PBUutf32@@@Z
// @address 0x19b228 ?draw@c_draw_string@@UAA_NPAVc_font_cache_base@@PB_W@Z
// @address 0x19b578 ?chud_widget_geometry_add_character@@YAXPAUs_widget_geometry@@PBTreal_rectangle2d@@1M@Z
// @address 0x19b670 render_camera_view_to_screen
// @address 0x19b7f0 ?inverse_transform@c_curved_hud_test@@QAAXPATreal_point2d@@PAM1@Z
// @address 0x19be90 ?blip_build_geometry@c_chud_motion_sensor@@AAAXPAUs_widget_geometry_quad_fancy@@PAUs_motion_sensor_blip@1@KMMPATreal_point2d@@M@Z
// @address 0x19c988 chud_point_tracker_prepare_for_draw
// @address 0x19cd68 ?get_managed_navpoint_arrow_color@c_chud_navpoint_manager@@CAKPAUs_managed_navpoint@1@@Z
// @address 0x1a56f0 ?get_managed_navpoint_text_color@c_chud_navpoint_manager@@CAKPAUs_managed_navpoint@1@@Z
// @address 0x1a1b50 ?chud_draw_set_shaders@@YAXJ@Z
// @address 0x4890a0 ?chud_should_draw_screen_normal@@YA_NJ@Z
// @address 0x4b29c8 game_playback_should_display_crosshair
// @address 0x4b3cd0 ?chud_apply_widget_animation_definition@@YAXMPAUs_chud_animation_definition@@PAUreal_matrix4x3@@PAUs_widget_geometry@@PAUs_chud_aux_animation_data@@@Z
// @address 0x4b41c0 ?chud_apply_render_data@@YA_NPAUs_chud_render_data@@_N@Z
// @address 0x15d188 ?set_vertex_shader@c_rasterizer@@SA_NPBVc_rasterizer_vertex_shader@@W4e_vertex_type@@W4e_transfer_vector_vertex_types@@W4e_entry_point@@@Z
// @address 0x15d528 ?set_pixel_shader@c_rasterizer@@SA_NPBVc_rasterizer_pixel_shader@@W4e_entry_point@@@Z
// @address 0x4b4738 ?chud_render_data_fetch_scalar_output@@YAMFPBUs_chud_widget_render_data@@PBUs_chud_runtime_widget_datum@@@Z
// @address 0x4b47a8 ?chud_bitmap_widget_compute_bitmap_info@@YA_NJJJPAUs_chud_bitmap_info@@@Z
// @address 0x4b4a10 ?chud_compute_geometry_common@@YAXPAUs_chud_widget_placement_data@@PAUs_widget_geometry@@@Z
// @address 0x4b4aa0 ?chud_widget_build_quads_from_bounds@@YAXPATreal_rectangle2d@@00PAUs_widget_geometry@@MM_N@Z
// @address 0x4b6428 ?chud_expand_pixel32@@YAXKPATreal_vector4d@@@Z
// @address 0x4b64b0 ?chud_build_custom_render_data@@YAXPAUs_chud_render_data@@J@Z
// @address 0x4b6b78 ?set_constants@c_chud_cortana_effect@@QAAXMMM@Z
// @address 0x4b6ed8 ?update_noise@c_chud_cortana_effect@@QAAXM@Z
// @address 0x4b7488 chud_cortana_effect_new_random_basis
// @address 0x4b7960 ?chud_build_geometry_from_navpoint@@YAMJJJMMPAUs_widget_geometry@@@Z
// @address 0x4b7c50 chud_get_crosshair_screen_position


STATIC_ASSERT(sizeof(s_chud_runtime_widget_datum) == 0x18, chud_runtime_widget_size);
STATIC_ASSERT(offsetof(s_chud_runtime_widget_datum, next_drawn_widget_index) == 0xc, chud_runtime_widget_next_offset);

// @address 0x757504 g_screenspace_scale_x
// @address 0x757508 g_screenspace_scale_y
// @address 0x8e688c g_screenspace_offset_x
// @address 0x8e6890 g_screenspace_offset_y

// @address 0x8b9318 g_chud_draw_globals
s_chud_draw_globals g_chud_draw_globals;

typedef c_chud_navpoint_manager::s_managed_navpoint s_managed_navpoint;

static __forceinline unsigned long chud_draw_get_skin_color(long skin_index, long color_index)
{
    unsigned long color = 0;
    skin_index = MIN(MAX(skin_index, 0), chud_globals->row_count - 1);
    color_index = MIN(MAX(color_index, 0), 27);
    if (chud_globals->row_count > 0)
        color = chud_globals->skins[skin_index].chud_skin_colors[color_index];
    return color;
}


static __forceinline void chud_draw_compute_geometry_common_internal(
    s_widget_geometry *geometry, float x_scale, float y_scale, float a, float b, float c, float d)
{
    set_real_point3d(&geometry->widget_origin,
        geometry->x0 + x_scale * (geometry->x1 - geometry->x0),
        geometry->y0 + y_scale * (geometry->y1 - geometry->y0),
        0.0f);
    geometry->widget_scale.i = c;
    geometry->widget_scale.j = d;
    geometry->origin_offset.x = a;
    geometry->origin_offset.y = b;
    geometry->origin_offset.z = 0.0f;
    geometry->widget_orientation.yaw = 0.0f;
    geometry->widget_orientation.pitch = 0.0f;
    geometry->widget_orientation.roll = 0.0f;
}
static __forceinline bool chud_draw_game_skull_is_active_secondary(long skull)
{
    unsigned long skulls = game_globals->options.game_mode == _game_mode_campaign ? game_globals->options.campaign_active_secondary_skulls : 0;
    bool result = false;
    if (skull >= 0 && skull < k_campaign_skull_secondary_count)
        result = ((1 << skull) & skulls) != 0;
    return result;
}
template <typename t_keyframe>
static __forceinline t_keyframe *chud_draw_animation_keyframe_get(s_chud_animation *animation, long index)
{
    return (t_keyframe *)tag_block_get_element_with_size(&animation->keyframe_block, index, sizeof(t_keyframe));
}

bool c_chud_directional_damage::something_to_draw(long user_index)
{
    bool result = false;
    if (g_director_globals->director_info[user_index].perspective == _director_perspective_first_person)
    {
        long time = game_time_globals->time;
        for (long slot = 0; slot < 4; slot++)
        {
            if (m_instances[slot].end_time > time)
            {
                result = true;
                break;
            }
        }
    }
    return result;
}

// 0x187098, 0x1872a8
template <typename t_value, typename t_keyframe>
void chud_apply_widget_animation_definition_template(s_chud_animation *animation, float time_ms, float input, float scale, t_value *result)
{
    t_keyframe::initialize_result(result);
    if (animation)
    {
        float function_value = animation->default_transition_function.evaluate_scalar(input, 1.0f);
        float time = function_value * scale;
        long index;
        for (index = animation->keyframe_block.count - 2; index >= 0; index--)
        {
            t_keyframe *keyframe = chud_draw_animation_keyframe_get<t_keyframe>(animation, index);
            if (!((float)keyframe->time_offset_ms > time_ms) || index == 0)
                break;
        }
        t_keyframe *begin_keyframe = chud_draw_animation_keyframe_get<t_keyframe>(animation, index);
        t_keyframe *end_keyframe = chud_draw_animation_keyframe_get<t_keyframe>(animation, index + 1);
        float fraction = (time - (float)begin_keyframe->time_offset_ms) / (float)(unsigned long)(end_keyframe->time_offset_ms - begin_keyframe->time_offset_ms);
        fraction = MIN(MAX(fraction, 0.0f), 1.0f);
        t_keyframe::lerp(&begin_keyframe->data, &end_keyframe->data, fraction, result);
    }
}
template void chud_apply_widget_animation_definition_template<float, s_chud_keyframe_scalar>(s_chud_animation *, float, float, float, float *);
template void chud_apply_widget_animation_definition_template<float, s_chud_keyframe_scalar_zero>(s_chud_animation *, float, float, float, float *);
template void chud_apply_widget_animation_definition_template<real_euler_angles3d, s_chud_keyframe_rotation>(
    s_chud_animation *, float, float, float, real_euler_angles3d *);
template void chud_apply_widget_animation_definition_template<real_vector2d, s_chud_keyframe_scale>(s_chud_animation *, float, float, float, real_vector2d *);
template void chud_apply_widget_animation_definition_template<real_vector4d, s_chud_keyframe_texture>(s_chud_animation *, float, float, float, real_vector4d *);


// 0x189420

// @address 0x1994b0 ?font_get_header@@YAPBUs_font_header@@J@Z

// @address 0x1996c8 ?set_bounds@c_draw_string@@QAAXPBTrectangle2d@@@Z
// @address 0x199838 ?precache_wchar_string_for_font@c_draw_string@@QAA_NPAVc_font_cache_base@@PB_WW4e_font_id@@@Z
// @address 0x19a178 ?compute_wchar_string_bounds@c_draw_string@@QAA_NPAVc_font_cache_base@@PB_WPATrectangle2d@@2@Z

// @address 0x199788 ??0c_font_cache_base@@QAA@XZ
c_chud_draw_string::c_chud_draw_string() :
    m_widget_geometry(0),
    m_character_scale(1.0f)
{
    set_display_resolution_scale_adjustment(1.0f);
    set_real_rectangle2d(&m_pixel_clip, 0.0f, 1000.0f, 0.0f, 1000.0f);
}

void chud_widget_geometry_add_character(s_widget_geometry *geometry, const real_rectangle2d *src_rectangle, const real_rectangle2d *dest_rectangle, float character_scale)
{
    if (geometry->quad_count < 96)
    {
        const float uv_scale = 0.001953125f;
        s_widget_geometry_quad_simple *character = &geometry->quads[geometry->quad_count];
        geometry->quad_count++;

        float half_width = 0.5f * (dest_rectangle->x1 - dest_rectangle->x0);
        float half_height = 0.5f * (dest_rectangle->y1 - dest_rectangle->y0);
        float center_x = dest_rectangle->x0 + half_width;
        float center_y = dest_rectangle->y0 + half_height;

        set_real_point2d(&character->corners[0].position, center_x - character_scale * half_width, center_y - character_scale * half_height);
        set_real_point2d(&character->corners[1].position, center_x + character_scale * half_width, center_y - character_scale * half_height);
        set_real_point2d(&character->corners[2].position, center_x + character_scale * half_width, center_y + character_scale * half_height);
        set_real_point2d(&character->corners[3].position, center_x - character_scale * half_width, center_y + character_scale * half_height);

        set_real_point2d(&character->corners[0].texcoord, uv_scale * src_rectangle->x0, uv_scale * src_rectangle->y0);
        set_real_point2d(&character->corners[1].texcoord, uv_scale * src_rectangle->x1, uv_scale * src_rectangle->y0);
        set_real_point2d(&character->corners[2].texcoord, uv_scale * src_rectangle->x1, uv_scale * src_rectangle->y1);
        set_real_point2d(&character->corners[3].texcoord, uv_scale * src_rectangle->x0, uv_scale * src_rectangle->y1);
    }
}

// @address 0x4a8d70 chud_get_string_width
extern "C" float chud_get_string_width(long, const wchar_t *string)
{
    c_chud_draw_string draw;
    c_font_cache_base cache;
    rectangle2d bounds;
    float width = 0.0f;
    bounds.x1 = 1000;
    bounds.x0 = 0;
    bounds.y0 = 0;
    bounds.y1 = 1000;

    draw.m_font_id = _full_screen_hud_message_font;
    draw.m_styled_font_header = font_get_header(_full_screen_hud_message_font);
    draw.m_style = _text_style_plain;
    draw.m_justification = _text_justification_left;
    draw.set_bounds(&bounds);

    if (string != 0 && string[0] != 0 && draw.precache_wchar_string_for_font(&cache, string, _full_screen_hud_message_font))
    {
        rectangle2d cursor_bounds;
        draw.compute_wchar_string_bounds(&cache, string, &bounds, &cursor_bounds);
        width = (float)(bounds.x1 - bounds.x0);
    }

    return width;
}


static __forceinline bool chud_draw_real_is_finite(float value)
{
    union { float value; long bits; } representation;
    representation.value = value;
    return (representation.bits & 0x7f800000) != 0x7f800000;
}

// 0x18b848
extern "C" bool render_camera_view_to_screen(const render_camera *camera, const render_projection *projection,
    const rectangle2d *render_pixel_bounds, const float view_point[3], real_point2d *screen_point)
{
    bool result = false;
    if (!render_pixel_bounds)
        render_pixel_bounds = &camera->display_pixel_bounds;
    if (chud_draw_real_is_finite(view_point[2]) && !(view_point[2] >= 0.0f))
    {
        float width = (float)(render_pixel_bounds->x1 - render_pixel_bounds->x0);
        float height = (float)(render_pixel_bounds->y1 - render_pixel_bounds->y0);
        float inverse_depth = -1.0f / view_point[2];
        screen_point->x = (projection->projection_matrix[0][0] * view_point[0] + projection->projection_matrix[2][0] * view_point[2]) * inverse_depth;
        screen_point->y = -(projection->projection_matrix[1][1] * view_point[1] + projection->projection_matrix[2][1] * view_point[2]) * inverse_depth;
        if (!(screen_point->x < -1.0f) && !(screen_point->x > 1.0f) && !(screen_point->y < -1.0f) && !(screen_point->y > 1.0f))
            result = true;
        float x = screen_point->x;
        float y = screen_point->y;
        x = (x + 1.0f) * 0.5f;
        y = (y + 1.0f) * 0.5f;
        screen_point->x = x * width + (float)render_pixel_bounds->x0;
        screen_point->y = y * height + (float)render_pixel_bounds->y0;
    }
    else
        set_real_point2d(screen_point, 0.0f, 0.0f);
    return result;
}

// @address 0xab0e0 ?normalize3d@@YAMPATreal_vector3d@@@Z
// @address 0xcb098 ?angle_between_vectors3d@@YAMPBTreal_vector3d@@0@Z
static __forceinline float chud_draw_noise_period()
{
    return 1.0f;
}
template <typename t_type>
static __forceinline const t_type &chud_draw_max(const t_type &a, const t_type &b)
{
    return a < b ? b : a;
}

const float chud_draw_anchor_basis_scale = 1.0f;

// @address 0x4b2c00 ?chud_compute_anchor_basis_from_tracker@@YA_NPAVc_chud_point_tracker@@PAUreal_matrix4x3@@_N@Z
bool chud_compute_anchor_basis_from_tracker(c_chud_point_tracker *tracker, real_matrix4x3 *anchor_basis, bool rotate_if_offscreen)
{
    bool result = true;
    real_vector3d forward = (*global_identity4x3).forward;
    real_vector3d up = (*global_identity4x3).up;
    real_vector3d left = (*global_identity4x3).left;
    real_point2d point;
    tracker->get_position_virtual(&point);
    real_point3d position;
    set_real_point3d(&position, point.x, point.y, 0.0f);
    if (tracker->get_offscreen_amount() > 0.0f) {
        set_real_vector3d(&left, point.x - g_chud_draw_globals.virtual_width * 0.5f, point.y - g_chud_draw_globals.virtual_height * 0.5f, 0.0f);
        normalize3d(&left);
        const real_vector3d global_up = { 0.0f, 0.0f, 1.0f };
        cross_product3d(&left, &global_up, &forward);
    }
    if (result) {
        anchor_basis->scale = chud_draw_anchor_basis_scale;
        anchor_basis->forward = forward;
        anchor_basis->left = left;
        anchor_basis->up = up;
        anchor_basis->position = position;
    }
    return result;
}
// 0x18b9c8
void c_curved_hud_test::inverse_transform(real_point2d *source, float *x, float *y)
{
    real_point2d normalized = *source;
    normalized.x = (normalized.x - (m_screen_offset.x + m_screen_half_scale.i)) / m_screen_half_scale.i;
    normalized.y = (normalized.y - (m_screen_offset.y + m_screen_half_scale.j)) / m_screen_half_scale.j;
    real_vector3d direction;
    set_real_vector3d(&direction, normalized.x / m_scale.i, normalized.y / m_scale.j, 1.0f);
    real_vector3d origin;
    set_real_vector3d(&origin, 0.0f, 0.0f, -m_offset_z);
    float a = dot_product3d(&direction, &direction);
    float b = 2.0f * direction.k * origin.k;
    float c = origin.k * origin.k - 1.0f;
    float discriminant = b * b - 4.0f * a * c;
    if (!(discriminant <= 0.0f))
    {
        float far_distance = (-b + sqrtf(discriminant)) / (2.0f * a);
        float near_distance = (-b - sqrtf(discriminant)) / (2.0f * a);
        float distance = MAX(far_distance, near_distance);
        real_vector3d intersection;
        point_from_line3d(&origin, &direction, distance, &intersection);
        normalize3d(&intersection);
        real_vector3d horizontal_center, horizontal_edge, horizontal_point, horizontal_cross;
        set_real_vector3d(&horizontal_center, m_basis[0].i, 0.0f, m_basis[0].k);
        set_real_vector3d(&horizontal_edge, m_basis[1].i, 0.0f, m_basis[1].k);
        set_real_vector3d(&horizontal_point, intersection.i, 0.0f, intersection.k);
        cross_product3d(&horizontal_point, &horizontal_center, &horizontal_cross);
        float horizontal_sign = horizontal_cross.j > 0.0f ? -1.0f : 1.0f;
        float horizontal_angle = angle_between_vectors3d(&horizontal_center, &horizontal_edge);
        *x = horizontal_sign * angle_between_vectors3d(&horizontal_center, &horizontal_point) / chud_draw_max(horizontal_angle, 0.0001f);
        real_vector3d vertical_center, vertical_edge, vertical_point, vertical_cross;
        set_real_vector3d(&vertical_center, 0.0f, m_basis[0].j, m_basis[0].k);
        set_real_vector3d(&vertical_edge, 0.0f, m_basis[3].j, m_basis[3].k);
        set_real_vector3d(&vertical_point, 0.0f, intersection.j, intersection.k);
        cross_product3d(&vertical_point, &vertical_center, &vertical_cross);
        float vertical_sign = vertical_cross.i > 0.0f ? -1.0f : 1.0f;
        float vertical_angle = angle_between_vectors3d(&vertical_center, &vertical_edge);
        *y = vertical_sign * angle_between_vectors3d(&vertical_center, &vertical_point) / chud_draw_max(vertical_angle, 0.0001f);
    }
    else
    {
        *x = 0.0f;
        *y = 0.0f;
    }
}

enum
{
    _chud_skin_color_primary_background = 0,
    _chud_skin_color_secondary_background,
    _chud_skin_color_highlight,
    _chud_skin_color_flash,
    _chud_skin_color_crosshair_normal,
    _chud_skin_color_crosshair_enemy,
    _chud_skin_color_crosshair_friendly,
    _chud_skin_color_blip_base,
    _chud_skin_color_blip_self,
    _chud_skin_color_blip_enemy,
    _chud_skin_color_blip_neutral,
    _chud_skin_color_blip_friend,
    _chud_skin_color_blip_ping,
    _chud_skin_color_blip_custom_onscreen,
    _chud_skin_color_blip_custom_offscreen,
    _chud_skin_color_navpoint_normal,
    _chud_skin_color_navpoint_neutral,
    _chud_skin_color_navpoint_enemy,
    _chud_skin_color_navpoint_dead,
    _chud_skin_color_message_flash_self,
    _chud_skin_color_message_flash_friendly,
    _chud_skin_color_message_flash_enemy,
    _chud_skin_color_message_flash_neutral,
    _chud_skin_color_invincible_shield_color,
    _chud_skin_color_navpoint_standing_by,
    _chud_skin_color_navpoint_firing,
    _chud_skin_color_navpoint_taking_damage,
    _chud_skin_color_navpoint_speaking,
    k_chud_skin_color_count
};

// 0x18cf40
unsigned long c_chud_navpoint_manager::get_managed_navpoint_arrow_color(s_managed_navpoint *managed_navpoint)
{
    unsigned long color = 0;

    switch (managed_navpoint->color_type)
    {
    case _chud_navpoint_color_type_normal:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_normal);
        break;
    case _chud_navpoint_color_type_neutral:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_neutral);
        break;
    case _chud_navpoint_color_type_enemy:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_enemy);
        break;
    case _chud_navpoint_color_type_dead:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_dead);
        break;
    default:
        break;
    }

    switch (managed_navpoint->flash_type)
    {
    case 1:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_standing_by);
        break;
    case 2:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_firing);
        break;
    case 3:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_taking_damage);
        break;
    case 4:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_speaking);
        break;
    default:
        break;
    }

    return color;
}

// 0x18d280
unsigned long c_chud_navpoint_manager::get_managed_navpoint_text_color(s_managed_navpoint *managed_navpoint)
{
    unsigned long color = 0;

    switch (managed_navpoint->color_type)
    {
    case _chud_navpoint_color_type_normal:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_normal);
        break;
    case _chud_navpoint_color_type_neutral:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_neutral);
        break;
    case _chud_navpoint_color_type_enemy:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_enemy);
        break;
    case _chud_navpoint_color_type_dead:
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_dead);
        break;
    default:
        break;
    }

    if (managed_navpoint->flash_type == 4)
        color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_navpoint_speaking);

    return color;
}

extern "C" {
// @address 0x858480 g_rasterizer_shared_shader_cache


}

// 0x191e70
void chud_draw_set_shaders(long shader_index)
{
    D3DDevice_SetPixelShader(g_rasterizer_device, (D3DPixelShader *)g_rasterizer_shared_shader_cache.pixel_shaders[shader_index]);
    D3DDevice_SetVertexShader(g_rasterizer_device, g_rasterizer_shared_shader_cache.vertex_shaders[shader_index]);
}

// 0x472128
bool chud_should_draw_screen_normal(long user_index)
{
    bool result = true;

    if (user_index == NONE)
        result = false;
    else if (!g_director_globals->directors[user_index].get_director()->should_draw_hud())
        result = false;
    else if (inl_cinematic_in_progress())
        result = false;
    else if (chud_draw_game_skull_is_active_secondary(_campaign_skull_secondary_blind))
        result = false;

    return result;
}


static __forceinline long chud_draw_unit_weapon_object(const unit_datum *unit, short weapon)
{
    long result = -1;
    if (weapon != -1)
        result = unit->unit.weapon_object_indices[weapon];
    return result;
}

extern "C" long game_playback_should_display_crosshair(long user_index)
{
    c_director *entry = g_director_globals->directors[user_index].get_director();
    long result = 1;
    if (entry->get_camera()->get_type() == _camera_mode_following)
    {
        long object_index = entry->get_camera()->get_target();
        if (object_index != -1 && object_try_and_get_and_verify_type(object_index, _object_mask_unit) != 0)
        {
            long last_index;
            long parent_index = object_index;
            do
            {
                last_index = parent_index;
                parent_index = object_get(parent_index)->parent_object_index;
            } while (parent_index != -1);
            if (last_index == object_index)
                result = 0;
            unit_datum *unit = (unit_datum *)object_get(object_index);
            short seat = unit->unit.current_weapon_index;
            if (seat != -1 && unit->unit.weapon_object_indices[seat] != -1)
            {
                long seat_object_index = chud_draw_unit_weapon_object(unit, unit->unit.current_weapon_index);
                object_datum *seat_object = object_get(seat_object_index);
                weapon_definition *definition =
                    (weapon_definition *)tag_get('weap', seat_object->definition_index);
                if ((bool)((definition->flags >> _weapon_support_bit) & 1))
                    return 1;
            }
        }
    }
    else if (entry->get_camera()->get_type() != _camera_mode_first_person)
    {
        return 0;
    }
    return result;
}


// 0x49cec8
bool chud_apply_render_data(s_chud_render_data *render_data, bool fancy)
{
    bool result = false;
    if (render_data->pixel_shader_tag_index != NONE && render_data->vertex_shader_tag_index != NONE)
    {
        c_rasterizer::set_vertex_shader(static_cast<const c_rasterizer_vertex_shader *>(tag_get('vtsh', render_data->vertex_shader_tag_index)),
            fancy ? _vertex_type_chud_fancy : _vertex_type_chud_simple, _transfer_vertex_none, _entry_point_default);
        c_rasterizer::set_pixel_shader(
        static_cast<const c_rasterizer_pixel_shader *>(tag_get('pixl', render_data->pixel_shader_tag_index)),
        _entry_point_default);
        g_rasterizer_device->SetVertexShaderConstantF(32, (const float *)&render_data->texture_transform, 1);
        g_rasterizer_device->SetPixelShaderConstantF(24, (const float *)&render_data->chud_color_outputs[0], 1);
        g_rasterizer_device->SetPixelShaderConstantF(25, (const float *)&render_data->chud_color_outputs[1], 1);
        g_rasterizer_device->SetPixelShaderConstantF(26, (const float *)&render_data->chud_color_outputs[2], 1);
        g_rasterizer_device->SetPixelShaderConstantF(27, (const float *)&render_data->chud_color_outputs[3], 1);
        g_rasterizer_device->SetPixelShaderConstantF(28, (const float *)&render_data->chud_color_outputs[4], 1);
        g_rasterizer_device->SetPixelShaderConstantF(29, (const float *)&render_data->chud_color_outputs[5], 1);
        g_rasterizer_device->SetPixelShaderConstantF(30, (const float *)&render_data->chud_scalar_output_abcd, 1);
        g_rasterizer_device->SetPixelShaderConstantF(31, (const float *)&render_data->chud_scalar_output_ef, 1);
        result = render_data->chud_scalar_output_ef.l > 0.0f;
    }
    return result;
}

// 0x49d440
float chud_render_data_fetch_scalar_output(short scalar_output_type, const s_chud_widget_render_data *render_data, const s_chud_runtime_widget_datum *widget)
{
    float result = 0.0f;

    switch (scalar_output_type)
    {
    case _widget_render_scalar_output_external0:
    case _widget_render_scalar_output_external1:
        result = widget->input_values[scalar_output_type];
        break;
    case _widget_render_scalar_output_custom0:
    case _widget_render_scalar_output_custom1:
    case _widget_render_scalar_output_custom2:
    case _widget_render_scalar_output_custom3:
        result = render_data->custom_scalars[scalar_output_type - 2];
        break;
    case _widget_render_scalar_output_animation_flash:
    case _widget_render_scalar_output_animation1:
        result = 0.0f;
        break;
    default:
        break;
    }

    return result;
}

// 0x49d4b0
bool chud_bitmap_widget_compute_bitmap_info(long bitmap_group_index, long sequence_index, long sprite_index, s_chud_bitmap_info *bitmap_info)
{
    bool result = false;

    bitmap_info->bitmap_group_index = NONE;
    bitmap_info->bitmap_index = NONE;
    bitmap_info->bitmap_width = 1;
    bitmap_info->bitmap_height = 1;
    set_real_rectangle2d(&bitmap_info->bitmap_sampled_bounds, 0.0f, 1.0f, 0.0f, 1.0f);
    bitmap_info->sampled_width = 1.0f;
    bitmap_info->sampled_height = 1.0f;

    if (bitmap_group_index != NONE)
    {
        bitmap_group *group = (bitmap_group *)tag_get('bitm', bitmap_group_index);
        long bitmap_index = 0;
        long sprite_spacing = 0;
        real_rectangle2d bounds;
        set_real_rectangle2d(&bounds, 0.0f, 1.0f, 0.0f, 1.0f);

        if (sequence_index < group->sequences.count)
        {
            bitmap_group_sequence *sequence = (bitmap_group_sequence *)tag_block_get_element_with_size(
                &group->sequences, sequence_index, sizeof(bitmap_group_sequence));
            bitmap_index = MIN(MAX(sequence->first_bitmap_index, 0), group->bitmaps.count - 1);
            if (sequence->sprites.count > 0)
            {
                bitmap_group_sprite *sprite = (bitmap_group_sprite *)tag_block_get_element_with_size(&sequence->sprites, sprite_index, sizeof(bitmap_group_sprite));
                bounds = sprite->bounds;
                bitmap_index = sprite->bitmap_index;
                sprite_spacing = group->sprite_spacing;
            }
        }

        bitmap_data *bitmap = (bitmap_data *)tag_block_get_element_with_size(&group->bitmaps, bitmap_index, sizeof(bitmap_data));
        bitmap_info->bitmap_group_index = bitmap_group_index;
        bitmap_info->bitmap_index = bitmap_index;
        bitmap_info->bitmap_width = bitmap->width;
        bitmap_info->bitmap_height = bitmap->height;

        if (sprite_spacing)
        {
            float x_spacing = (float)sprite_spacing / (float)bitmap_info->bitmap_width;
            float y_spacing = (float)sprite_spacing / (float)bitmap_info->bitmap_height;
            bounds.x0 += x_spacing;
            bounds.x1 -= x_spacing;
            bounds.y0 += y_spacing;
            bounds.y1 -= y_spacing;
        }

        bitmap_info->bitmap_sampled_bounds = bounds;
        bitmap_info->sampled_width = (float)bitmap->width * (bounds.x1 - bounds.x0);
        bitmap_info->sampled_height = (float)bitmap->height * (bounds.y1 - bounds.y0);
        result = true;
    }

    return result;
}

static __forceinline s_chud_animation *chud_draw_animation_get(const s_tag_block *block)
{
    return (s_chud_animation *)(block->count ? block->address : 0);
}
void chud_apply_widget_animation_definition(float timer_msec, struct s_chud_animation_definition *animation_definition,
    // match: 0x4b3cd0: without __restrict the aux_animation_data loads at +0x40 and +0x4c move after the store that precedes each
    struct real_matrix4x3 *anchor_basis, struct s_widget_geometry *widget_geometry, struct s_chud_aux_animation_data *__restrict aux_animation_data)
{
    float period = (float)animation_definition->get_period_msec();
    float fraction = timer_msec / period;
    fraction = ((fraction > 0.0f ? fraction : 0.0f) < 1.0f ? (fraction > 0.0f ? fraction : 0.0f) : 1.0f);
    {
        real_euler_angles3d rotation;
        chud_apply_widget_animation_definition_template<real_euler_angles3d, s_chud_keyframe_rotation>(
            chud_draw_animation_get(&animation_definition->rotation), timer_msec, fraction, period, &rotation);
        widget_geometry->widget_orientation = rotation;
    }
    {
        real_vector2d scale;
        chud_apply_widget_animation_definition_template<real_vector2d, s_chud_keyframe_scale>(
            chud_draw_animation_get(&animation_definition->scale), timer_msec, fraction, period, &scale);
        widget_geometry->widget_scale.i *= scale.i;
        widget_geometry->widget_scale.j *= scale.j;
    }
    {
        union { real_point3d point; real_euler_angles3d angles; } position;
        chud_apply_widget_animation_definition_template<real_euler_angles3d, s_chud_keyframe_rotation>(
            chud_draw_animation_get(&animation_definition->position), timer_msec, fraction, period, &position.angles);
        float xscale = g_chud_draw_globals.virtual_width / 1280.0f;
        float yscale = g_chud_draw_globals.virtual_height / 720.0f;
        if (animation_definition->flags & 8)
        {
            xscale = 1.0f;
            yscale = 1.0f;
        }
        position.point.x *= xscale;
        position.point.y *= yscale;
        position.point.z *= xscale > yscale ? xscale : yscale;
        if (widget_geometry->widget_scale.i > 0.0001f)
            position.point.x /= widget_geometry->widget_scale.i;
        if (widget_geometry->widget_scale.j > 0.0001f)
            position.point.y /= widget_geometry->widget_scale.j;
        widget_geometry->widget_origin.x += position.point.x;
        widget_geometry->widget_origin.y += position.point.y;
        widget_geometry->widget_origin.z += position.point.z;
    }
    {
        float scalar;
        chud_apply_widget_animation_definition_template<float, s_chud_keyframe_scalar>(
            chud_draw_animation_get(&animation_definition->scalar), timer_msec, fraction, period, &scalar);
        aux_animation_data->alpha_value = scalar;
    }
    {
        float scalar;
        chud_apply_widget_animation_definition_template<float, s_chud_keyframe_scalar_zero>(
            chud_draw_animation_get(&animation_definition->scalar_zero), timer_msec, fraction, period, &scalar);
        aux_animation_data->flash_value = scalar;
    }
    {
        real_vector4d texture;
        chud_apply_widget_animation_definition_template<real_vector4d, s_chud_keyframe_texture>(
            chud_draw_animation_get(&animation_definition->texture), timer_msec, fraction, period, &texture);
        aux_animation_data->texture_animation_value = texture;
    }
}

void chud_compute_geometry_common(s_chud_widget_placement_data *placement_data, s_widget_geometry *result_geometry)
{
    chud_draw_compute_geometry_common_internal(result_geometry,
        0.5f * (placement_data->anchor_x + 1.0f),
        0.5f * (placement_data->anchor_y + 1.0f),
        placement_data->origin_offset.x, placement_data->origin_offset.y, placement_data->widget_scale.i, placement_data->widget_scale.j);
}

// 0x49d7a8
void chud_widget_build_quads_from_bounds(real_rectangle2d *actual_geometry_bounds, real_rectangle2d *extended_geometry_bounds, real_rectangle2d *texture_bounds,
    s_widget_geometry *result_geometry, float scale_x, float scale_y, bool extension_hack)
{
    result_geometry->quad_count = 0;
    result_geometry->bounds = *actual_geometry_bounds;
    result_geometry->texture_sample_bounds = *texture_bounds;
    long width = (long)(extended_geometry_bounds->x1 - extended_geometry_bounds->x0);
    long height = (long)(extended_geometry_bounds->y1 - extended_geometry_bounds->y0);
    long columns = (long)MIN(MAX((float)width * scale_x * 0.05f, 1.0f), 12.0f);
    long rows = (long)MIN(MAX((float)height * scale_y * 0.05f, 1.0f), 8.0f);
    if (columns * rows <= 96)
    {
        float inverse_columns = 1.0f / (float)columns;
        float inverse_rows = 1.0f / (float)rows;
        long quad_index = 0;
        result_geometry->quad_count = columns * rows;
        float x = extended_geometry_bounds->x0;
        float y = extended_geometry_bounds->y0;
        float width = extended_geometry_bounds->x1 - extended_geometry_bounds->x0;
        float height = extended_geometry_bounds->y1 - extended_geometry_bounds->y0;
        float u = texture_bounds->x0;
        float v = texture_bounds->y0;
        float texture_width = texture_bounds->x1 - texture_bounds->x0;
        float texture_height = texture_bounds->y1 - texture_bounds->y0;
        for (long row = 0; row < rows; row++)
        {
            float y0 = (float)row * inverse_rows;
            float y1 = (float)(row + 1) * inverse_rows;
            if (extension_hack && row == rows - 1)
                y1 += 10.0f;
            for (long column = 0; column < columns; column++)
            {
                float x0 = (float)column * inverse_columns;
                float x1 = (float)(column + 1) * inverse_columns;
                if (extension_hack && column == columns - 1)
                    x1 += 10.0f;
                set_real_point2d(&result_geometry->quads[quad_index].corners[0].position, x + x0 * width, y + y0 * height);
                set_real_point2d(&result_geometry->quads[quad_index].corners[1].position, x + x1 * width, y + y0 * height);
                set_real_point2d(&result_geometry->quads[quad_index].corners[2].position, x + x1 * width, y + y1 * height);
                set_real_point2d(&result_geometry->quads[quad_index].corners[3].position, x + x0 * width, y + y1 * height);
                set_real_point2d(&result_geometry->quads[quad_index].corners[0].texcoord, u + x0 * texture_width, v + y0 * texture_height);
                set_real_point2d(&result_geometry->quads[quad_index].corners[1].texcoord, u + x1 * texture_width, v + y0 * texture_height);
                set_real_point2d(&result_geometry->quads[quad_index].corners[2].texcoord, u + x1 * texture_width, v + y1 * texture_height);
                set_real_point2d(&result_geometry->quads[quad_index].corners[3].texcoord, u + x0 * texture_width, v + y1 * texture_height);
                quad_index++;
            }
        }
    }
}


// @address 0x4b5430 ?chud_text_widget_compute_string@@YA_NPAUs_chud_draw_widget_data@@PAUs_chud_render_data@@PAV?$c_static_wchar_string@$0BAA@@@@Z
// @address 0x144378 ?chud_get_string@@YAXJJPAV?$c_static_wchar_string@$0BAA@@@@Z
// @address 0x197538 ?print@?$c_static_wchar_string@$0BAA@@@QAAPB_WPB_WZZ
// @address 0x1a80d8 ?append_print@?$c_static_wchar_string@$0BAA@@@QAAPB_WPB_WZZ
// @address 0x1cfcc8 ?set@?$c_static_wchar_string@$0BAA@@@QAAXPB_W@Z


// @address 0x4b4dd0 ?chud_bitmap_widget_compute_geometry@@YA_NPAUs_chud_draw_widget_data@@PAUs_widget_geometry@@@Z
bool chud_bitmap_widget_compute_geometry(s_chud_draw_widget_data *draw_widget_data, s_widget_geometry *result_geometry)
{
    s_chud_widget_bitmap *widget = (s_chud_widget_bitmap *)draw_widget_data->widget_base;
    bool result = false;
    s_chud_widget_placement_data *placement = widget->base.placement_data.count
        ? (s_chud_widget_placement_data *)tag_block_get_element_with_size(&widget->base.placement_data, 0, sizeof(s_chud_widget_placement_data)) : 0;
    long sequence_offset = 0;
    if (widget->flags & (1 << _chud_widget_bitmap_auto_permute_bit))
        sequence_offset = g_chud_draw_globals.user_skin_index;
    s_chud_bitmap_info bitmap_info;
    if (chud_bitmap_widget_compute_bitmap_info(widget->bitmap_reference.index, widget->fullscreen_sequence_index + sequence_offset, 0, &bitmap_info) && placement)
    {
        float margin = 0.0f;
        float x_scale = 1.0f;
        float y_scale = 1.0f;
        {
            s_entry *bitmap;
            ::bitmap_group_get_xenon_hardware_format(bitmap_info.bitmap_group_index, bitmap_info.bitmap_index,
                (c_rasterizer_texture_ref *)&result_geometry->texture_reference, (bitmap_data const **)&bitmap, (__int64 *)(0));
        }
        result_geometry->texture_address_mode = (widget->flags & (1 << _chud_widget_bitmap_use_wrap_addressing_bit)) ? c_rasterizer::_sampler_address_wrap : c_rasterizer::_sampler_address_border;
        if (widget->flags & (1 << _chud_widget_bitmap_extend_bit))
        {
            float width = g_chud_draw_globals.virtual_width / (placement->widget_scale.i < 0.01f ? 0.01f : placement->widget_scale.i) * 0.75f;
            float height = g_chud_draw_globals.virtual_height / (placement->widget_scale.j < 0.01f ? 0.01f : placement->widget_scale.j) * 0.75f;
            x_scale = width / bitmap_info.sampled_width;
            y_scale = height / bitmap_info.sampled_height;
        }
        else
        {
            margin = 2.0f;
            float x_margin = 2.0f / (float)bitmap_info.bitmap_width;
            float y_margin = 2.0f / (float)bitmap_info.bitmap_height;
            bitmap_info.bitmap_sampled_bounds.x0 -= x_margin;
            bitmap_info.bitmap_sampled_bounds.x1 += x_margin;
            bitmap_info.bitmap_sampled_bounds.y0 -= y_margin;
            bitmap_info.bitmap_sampled_bounds.y1 += y_margin;
        }
        real_rectangle2d bounds;
        set_real_rectangle2d(&bounds, 0.0f, bitmap_info.sampled_width * x_scale, 0.0f, bitmap_info.sampled_height * y_scale);
        real_rectangle2d position_bounds;
        set_real_rectangle2d(
            &position_bounds, -margin, bitmap_info.sampled_width *x_scale + margin, -margin, bitmap_info.sampled_height *y_scale + margin);
        real_rectangle2d texture_bounds;
        set_real_rectangle2d(
            &texture_bounds, bitmap_info.bitmap_sampled_bounds.x0, bitmap_info.bitmap_sampled_bounds.x1 *x_scale, bitmap_info.bitmap_sampled_bounds.y0, bitmap_info.bitmap_sampled_bounds.y1 *y_scale);
        chud_widget_build_quads_from_bounds(
            &bounds, &position_bounds, &texture_bounds, result_geometry, placement->widget_scale.i, placement->widget_scale.j, (widget->flags & (1 << _chud_widget_bitmap_extend_bit)) != 0);
        chud_compute_geometry_common(placement, result_geometry);
        result = true;
    }
    return result;
}
static __forceinline long chud_draw_round(float value)
{
    return (long)((value > 0.0f ? 0.5f : -0.5f) + value);
}

static __forceinline float chud_draw_text_scalar(long string_id, s_chud_render_data *render)
{
        float result = 0.0f;
        switch (string_id)
        {
        case _string_id_global__chud_out_a: result = render->chud_scalar_output_abcd.i; break;
        case _string_id_global__chud_out_b: result = render->chud_scalar_output_abcd.j; break;
        case _string_id_global__chud_out_c: result = render->chud_scalar_output_abcd.k; break;
        case _string_id_global__chud_out_d: result = render->chud_scalar_output_abcd.l; break;
        case _string_id_global__chud_out_e: result = render->chud_scalar_output_ef.i; break;
        case _string_id_global__chud_out_f: result = render->chud_scalar_output_ef.j; break;
        }
    return result;
}

bool chud_text_widget_compute_string(s_chud_draw_widget_data *draw_widget_data, s_chud_render_data *render_data, c_static_wchar_string<256> *parsed_text)
{
    bool result = false;
    s_chud_widget_text *widget = draw_widget_data->widget_base;
    if (widget->flags & FLAG(_chud_widget_text_string_is_number_bit))
    {
        c_static_wchar_string<256> number;
        wchar_t prefix[8];
        wchar_t suffix[8];
        memset(prefix, 0, sizeof(prefix));
        memset(suffix, 0, sizeof(suffix));
        long prefix_length = 0;
        long suffix_length = 0;
        if (widget->flags & (1 << _chud_widget_text_postfix_meters_bit)) suffix[suffix_length++] = L'm';
        if (widget->flags & (1 << _chud_widget_text_postfix_x_bit)) suffix[suffix_length++] = L'x';
        if (widget->flags & (1 << _chud_widget_text_brackets_bit))
        {
            prefix[prefix_length++] = L'[';
            suffix[suffix_length++] = L']';
        }
        if (widget->flags & (1 << _chud_widget_text_kudos_bit)) prefix[prefix_length++] = L'+';
        if (widget->flags & (1 << _chud_widget_text_negative_kudos_bit)) prefix[prefix_length++] = L'-';
        float value = chud_draw_text_scalar(widget->input_string, render_data);
        long precision = 0;
        if (widget->flags & (1 << _chud_widget_text_decimal_2_digits_bit)) precision = 2;
        else if (widget->flags & (1 << _chud_widget_text_decimal_3_digits_bit)) precision = 3;
        else if (widget->flags & (1 << _chud_widget_text_decimal_5_digits_bit)) precision = 5;
        if (value == 3.402823466e38f)
        {
            parsed_text->print(L"\xe065");
        }
        else if (widget->flags & (1 << _chud_widget_text_budget_format_bit))
        {
            c_static_wchar_string_1024 label;
            label.string[0] = 0;
            const s_user_interface_shared_globals *globals = ::user_interface_shared_tag_globals_try_and_get();
            if (globals && globals->ui_string_list.index != -1)
                string_list_get_interface_string(globals->ui_string_list.index, _string_id_global__halo_currency, &label);
            parsed_text->print(L"%s%d", label.string, (long)(float)floor(value));
        }
        else if (widget->flags & (1 << _chud_widget_text_hh_mm_ss_time_format_bit))
        {
            long hours = (long)floorf(value * (1.0f / 3600.0f));
            long minutes = (long)(float)floor((value - (float)hours * 3600.0f) * (1.0f / 60.0f));
            long seconds = (long)(value - (float)hours * 3600.0f - (float)minutes * 60.0f);
            if (hours)
                parsed_text->print(L"%02d:%02d:%02d", hours, minutes, seconds);
            else
                parsed_text->print(L"%02d:%02d", minutes, seconds);
        }
        else if (widget->flags & (1 << _chud_widget_text_time_format_bit))
        {
            long seconds = (long)(float)floor(value);
            long fraction = (long)(float)floor((value - (float)seconds) * 60.0f);
            const wchar_t *padding = fraction <= 9 ? L"0" : L"";
            parsed_text->print(L"%d:%s%d", seconds, padding, fraction);
        }
        else if (widget->flags & (1 << _chud_widget_text_superhuge_number_bit))
        {
            long rounded = chud_draw_round(value);
bool negative;
if (rounded < 0) negative = true;
else negative = false;
            long absolute = abs(rounded);
            number.print(L"%d", absolute);
            parsed_text->print(negative ? L"-" : L"");
            parsed_text->append_print(L"%d", absolute);
        }
        else
        {
            switch (precision)
            {
            case 0:
                {
                    long rounded = chud_draw_round(value);
                    if (widget->flags & FLAG(_chud_widget_text_force_2_digit_number_bit))
                    {
                        long clamped = (rounded > -99 ? rounded : -99) < 99 ? (rounded > -99 ? rounded : -99) : 99;
                        if (clamped < 10) number.print(L"0%d", clamped);
                        else number.print(L"%d", clamped);
                    }
                    else if (widget->flags & FLAG(_chud_widget_text_force_3_digit_number_bit))
                    {
                        long clamped = (rounded > -999 ? rounded : -999) < 999 ? (rounded > -999 ? rounded : -999) : 999;
                        if (clamped < 10) number.print(L"00%d", clamped);
                        else if (clamped < 100) number.print(L"0%d", clamped);
                        else number.print(L"%d", clamped);
                    }
                    else number.print(L"%d", rounded);
                }
                break;
            case 2: number.print(L"%.2f", value); break;
            case 3: number.print(L"%.3f", value); break;
            case 5: number.print(L"%.5f", value); break;
            }
            parsed_text->print(L"%s%s%s", prefix, number.get_string(), suffix);
        }
        result = true;
    }
    else
    {
        s_chud_shared_persistent_user_data *persistent = &c_chud_manager::x_persistent_user_data[draw_widget_data->user_index].m_shared_data;
        switch (widget->input_string)
        {
        case _string_id_global__chud_variant_name: parsed_text->set(persistent->scoreboard_variant_name); break;
        case _string_id_global__chud_talking_player_name: parsed_text->set(persistent->scoreboard_talking_player_name); break;
        case _string_id_global__chud_arming_meter_name: parsed_text->set(persistent->scoreboard_arming_meter_name); break;
        case _string_id_global__chud_time_left: parsed_text->set(persistent->scoreboard_time_left); break;
        case _string_id_global__chud_training_text: parsed_text->set(persistent->player_training_text); break;
        case _string_id_global__chud_campaign_objective_text: parsed_text->set(persistent->campaign_objective_text); break;
        default: chud_get_string(draw_widget_data->user_index, widget->input_string, parsed_text); break;
        }
        result = true;
    }
    return result;
}

void chud_expand_pixel32(unsigned long pixel, real_vector4d *color)
{
    const float scale = 0.003921569f;

    color->i = (float)((pixel >> 16) & 0xff) * scale;
    color->j = (float)((pixel >> 8) & 0xff) * scale;
    color->k = (float)(pixel & 0xff) * scale;
    color->l = (float)(pixel >> 24) * scale;
}



// @address 0x49f730 ?cortana_effect_render_cortana_buffer@@YAXXZ
void cortana_effect_render_cortana_buffer()
{
    c_rasterizer::set_render_target(0, c_rasterizer::_surface_albedo);
    if (g_rasterizer_alpha_blend_mode != c_rasterizer::_alpha_blend_additive)
    {
        D3DDevice *device = g_rasterizer_device;
        g_rasterizer_alpha_blend_mode = c_rasterizer::_alpha_blend_additive;
        D3DDevice_SetRenderState_AlphaBlendEnable(device, 1);
        D3DDevice_SetRenderState_BlendOp(device, 0);
        D3DDevice_SetRenderState_SrcBlend(device, 1);
        D3DDevice_SetRenderState_DestBlend(device, 1);
    }
    s_dynamic_render_target *target = c_dynamic_render_targets::get_target_from_target_type(_dynamic_render_target_type_texture_camera);
    c_rasterizer::clear(c_rasterizer::_clear_target, 0, 1.0f, 0);
    if (target)
    {
        float width = g_chud_draw_globals.virtual_width;
        float height = g_chud_draw_globals.virtual_height;
        real_point3d position = *global_origin3d;
        real_vector3d up = *global_up3d;
        real_vector3d left = *global_left3d;
        float radius = (width > height ? height : width) * 1.17f;
        set_real_point3d(&position, width * 0.5f, height * 0.5f, 0.0f);
        real_rectangle2d texture_rect;
        set_real_rectangle2d(&texture_rect, -0.39999998f, 1.4f, -0.39999998f, 1.4f);
        real_rectangle2d rect;
        set_real_rectangle2d(&rect, -radius, radius, -radius, radius);
        cortana_effect_draw_quad(&rect, &position, &up, &left, &texture_rect, set_texture_proc_render_cortana, _chud_shader_type_cortana_screen);
    }
}

static __forceinline real_vector4d *chud_draw_set_real_vector4d(real_vector4d *vector, float i, float j, float k, float l)
{
    vector->i = i;
    vector->j = j;
    vector->k = k;
    vector->l = l;
    return vector;
}

void c_curved_hud_test::set_constants(long)
{
    g_rasterizer_device->SetVertexShaderConstantF(24, (const float *)&m_basis[0], 1);
    g_rasterizer_device->SetVertexShaderConstantF(25, (const float *)&m_basis[1], 1);
    g_rasterizer_device->SetVertexShaderConstantF(26, (const float *)&m_basis[2], 1);
    g_rasterizer_device->SetVertexShaderConstantF(27, (const float *)&m_basis[3], 1);
    real_vector4d origin_scale;
    chud_draw_set_real_vector4d(&origin_scale, m_screen_offset.x, m_screen_half_scale.i, m_screen_offset.y, m_screen_half_scale.j);
    real_vector4d distance_projection;
    chud_draw_set_real_vector4d(&distance_projection, m_scale.i, m_scale.j, m_offset_z, m_z_value_scale);
    g_rasterizer_device->SetVertexShaderConstantF(28, (const float *)&origin_scale, 1);
    g_rasterizer_device->SetVertexShaderConstantF(29, (const float *)&distance_projection, 1);
    s_chud_draw_globals *globals = &g_chud_draw_globals;
    real_vector4d viewport;
    chud_draw_set_real_vector4d(&viewport,
        (float)(int)(globals->right - globals->left),
        (float)(int)(globals->bottom - globals->top),
        globals->virtual_width, globals->virtual_height);
    g_rasterizer_device->SetVertexShaderConstantF(23, (const float *)&viewport, 1);
    real_vector4d screenspace;
    chud_draw_set_real_vector4d(&screenspace, g_screenspace_scale_x, g_screenspace_scale_y, g_screenspace_offset_x, g_screenspace_offset_y);
    g_rasterizer_device->SetVertexShaderConstantF(31, (const float *)&screenspace, 1);
}

void chud_build_custom_render_data(s_chud_render_data *render_data, long chud_shader_index)
{
    memset(render_data, 0, sizeof(*render_data));
    s_tag_reference *vertex_shader = NULL;
    if (chud_shader_index >= 0)
    {
        if (chud_shader_index < chud_globals->shader_count)
            vertex_shader = &(chud_globals->shaders)[chud_shader_index].vertex_shader;
    }
    s_tag_reference *pixel_shader = NULL;
    if (chud_shader_index >= 0)
    {
        if (chud_shader_index < chud_globals->shader_count)
            pixel_shader = &(chud_globals->shaders)[chud_shader_index].pixel_shader;
    }
    render_data->vertex_shader_tag_index = vertex_shader ? vertex_shader->index : -1;
    render_data->pixel_shader_tag_index = pixel_shader ? pixel_shader->index : -1;
    render_data->chud_scalar_output_ef.l = g_chud_draw_globals.global_alpha;
    chud_draw_set_real_vector4d(&render_data->texture_transform, 1.0f, 1.0f, 0.0f, 0.0f);
}

// 0x49f880
void c_chud_cortana_effect::set_constants(float effect_blend, float suck_virtual_x, float suck_virtual_y)
{
    real_vector4d vertex_constant2;
    chud_draw_set_real_vector4d(&vertex_constant2,
        m_current_power * (m_vertex_bounds[0].lower + effect_blend * (m_vertex_bounds[0].upper - m_vertex_bounds[0].lower)),
        m_current_power * (m_vertex_bounds[1].lower + effect_blend * (m_vertex_bounds[1].upper - m_vertex_bounds[1].lower)),
        m_current_power * (m_vertex_bounds[3].lower + effect_blend * (m_vertex_bounds[3].upper - m_vertex_bounds[3].lower)),
        m_current_power * (m_vertex_bounds[4].lower + effect_blend * (m_vertex_bounds[4].upper - m_vertex_bounds[4].lower)));

    real_vector4d vertex_constant0;
    chud_draw_set_real_vector4d(&vertex_constant0, m_vertex_constant0.i, m_vertex_constant0.j, m_vertex_constant0.k, m_vertex_constant0.l);
    real_vector4d vertex_constant1;
    chud_draw_set_real_vector4d(&vertex_constant1, m_vertex_constant1.position.x, m_vertex_constant1.position.y,
        m_vertex_constant1.vec0.i, m_vertex_constant1.vec0.j);
    real_vector4d vertex_constant3;
    chud_draw_set_real_vector4d(&vertex_constant3, m_vertex_constant3.i, m_vertex_constant3.j, m_vertex_constant3.k, m_vertex_constant3.l);
    real_vector4d vertex_constant4;
    chud_draw_set_real_vector4d(&vertex_constant4, m_vertex_constant4.position.x, m_vertex_constant4.position.y,
        m_vertex_constant4.vec0.i, m_vertex_constant4.vec0.j);

    g_rasterizer_device->SetVertexShaderConstantF(35, (const float *)&vertex_constant0, 1);
    g_rasterizer_device->SetVertexShaderConstantF(36, (const float *)&vertex_constant1, 1);
    g_rasterizer_device->SetVertexShaderConstantF(37, (const float *)&vertex_constant2, 1);
    g_rasterizer_device->SetVertexShaderConstantF(38, (const float *)&vertex_constant3, 1);
    g_rasterizer_device->SetVertexShaderConstantF(39, (const float *)&vertex_constant4, 1);

    real_vector4d pixel_constant0;
    chud_draw_set_real_vector4d(&pixel_constant0, suck_virtual_x, 1.0f - suck_virtual_y, m_noise_a_theta, m_noise_b_theta);
    real_vector4d pixel_constant1;
    chud_draw_set_real_vector4d(&pixel_constant1,
        m_current_power * (m_pixel_bounds[0].lower + effect_blend * (m_pixel_bounds[0].upper - m_pixel_bounds[0].lower)),
        m_current_power * (m_pixel_bounds[1].lower + effect_blend * (m_pixel_bounds[1].upper - m_pixel_bounds[1].lower)),
        m_current_power * (m_pixel_bounds[2].lower + effect_blend * (m_pixel_bounds[2].upper - m_pixel_bounds[2].lower)),
        m_current_power * (m_pixel_bounds[3].lower + effect_blend * (m_pixel_bounds[3].upper - m_pixel_bounds[3].lower)));
    real_vector4d pixel_constant2;
    chud_draw_set_real_vector4d(&pixel_constant2,
        m_current_power * (m_pixel_bounds[4].lower + effect_blend * (m_pixel_bounds[4].upper - m_pixel_bounds[4].lower)),
        m_current_power * (m_pixel_bounds[5].lower + effect_blend * (m_pixel_bounds[5].upper - m_pixel_bounds[5].lower)),
        m_cortana_distance_t, 0.0f);

    g_rasterizer_device->SetPixelShaderConstantF(38, (const float *)&pixel_constant0, 1);
    g_rasterizer_device->SetPixelShaderConstantF(39, (const float *)&pixel_constant1, 1);
    g_rasterizer_device->SetPixelShaderConstantF(40, (const float *)&pixel_constant2, 1);
}


void c_chud_cortana_effect::update_noise(float effect_blend)
{
    if (!game_time_get_paused())
    {
        float noise = m_noise_bounds.lower + effect_blend * (m_noise_bounds.upper - m_noise_bounds.lower);
        float vertex_noise = m_vertex_bounds[2].lower + effect_blend * (m_vertex_bounds[2].upper - m_vertex_bounds[2].lower);
        m_noise_a_theta = m_noise_a_theta + noise / (float)game_tick_rate();
        m_noise_b_theta = m_noise_b_theta + vertex_noise / (float)game_tick_rate();
    }
    if (m_noise_a_theta > chud_draw_noise_period())
    {
        memcpy(&m_vertex_constant0, &m_vertex_constant1, sizeof(m_vertex_constant0));
        chud_cortana_effect_new_random_basis(&m_vertex_constant1);
        float value = m_noise_a_theta;
        m_noise_a_theta = (float)fmod((double)value, 1.0);
    }
    if (m_noise_b_theta > chud_draw_noise_period())
    {
        memcpy(&m_vertex_constant3, &m_vertex_constant4, sizeof(m_vertex_constant3));
        chud_cortana_effect_new_random_basis(&m_vertex_constant4);
        float value = m_noise_b_theta;
        m_noise_b_theta = (float)fmod((double)value, 1.0);
    }
}

// @address 0x4b7040 cortana_effect_draw_quad
void cortana_effect_draw_quad(real_rectangle2d *origin_relative_bounds, const real_point3d *in_origin, const real_vector3d *in_up,
    const real_vector3d *in_left, real_rectangle2d *texture_bounds, void (*set_texture_proc)(), long chud_global_shader_index)
{
    s_widget_geometry geometry;
    geometry.texture_reference = -1;
    real_matrix4x3 basis;
    basis.position = *in_origin;
    basis.scale = 1.0f;
    basis.forward = (*global_identity4x3).forward;
    basis.left = (*global_identity4x3).left;
    basis.up = (*global_identity4x3).up;
    s_chud_render_data render_data;
    chud_build_custom_render_data(&render_data, chud_global_shader_index);
    render_data.chud_color_outputs[0].i = 0.0f;
    render_data.chud_color_outputs[0].j = 0.3f;
    render_data.chud_color_outputs[0].k = 0.6f;
    render_data.chud_color_outputs[0].l = 0.9f;
    chud_widget_build_quads_from_bounds(origin_relative_bounds, origin_relative_bounds, texture_bounds, &geometry, 1.0f, 1.0f, false);
    geometry.widget_origin.x = 0.0f;
    geometry.widget_origin.y = 0.0f;
    geometry.widget_origin.z = 0.0f;
    geometry.widget_scale.i = 1.0f;
    geometry.texture_reference = -1;
    geometry.widget_scale.j = 1.0f;
    geometry.origin_offset.x = 0.0f;
    geometry.texture_address_mode = c_rasterizer::_sampler_address_border;
    geometry.origin_offset.y = 0.0f;
    geometry.origin_offset.z = 0.0f;
    geometry.widget_orientation.yaw = 0.0f;
    geometry.widget_orientation.pitch = 0.0f;
    geometry.widget_orientation.roll = 0.0f;
    if (chud_apply_render_data(&render_data, false)) {
        set_texture_proc();
        chud_draw_widget_geometry(&geometry, &basis, false, false);
    }
}

// @rdata 0x82022574
static const float chud_draw_strip_red = 0.3f;
// @rdata 0x82022570
static const float chud_draw_strip_green = 0.6f;
// @rdata 0x8202681c
static const float chud_draw_strip_blue = 0.9f;
static __forceinline real_vector3d *chud_draw_strip_negate(const real_vector3d *vector, real_vector3d *result)
{
    result->i = -vector->i;
    result->j = -vector->j;
    result->k = -vector->k;
    return result;
}
static __forceinline real_vector3d *chud_draw_strip_cross(const real_vector3d *a, const real_vector3d *b, float bi, real_vector3d *result)
{
    result->i = a->j * b->k - a->k * b->j;
    result->j = a->k * bi - a->i * b->k;
    result->k = a->i * b->j - a->j * bi;
    return result;
}
// @address 0x4b71c0 cortana_effect_draw_tentacle_geometry
extern "C" void cortana_effect_draw_tentacle_geometry(long tentacle_index, long, float offset, float scale, s_widget_geometry *geometry)
{
    real_matrix4x3 basis;
    float dist;
    {
    real_vector3d forward;
    real_vector3d left;
    real_vector3d up;
    real_point3d position;
    forward = (*global_identity4x3).forward;
    up = (*global_identity4x3).up;
    left = (*global_identity4x3).left;
    float angle = (float)tentacle_index * 0.12566371f;
    float sx = (float)sin((double)angle);
    float half_width = g_chud_draw_globals.virtual_width * 0.5f;
    sx *= half_width;
    float hcos = (float)cos((double)angle);
    half_width = g_chud_draw_globals.virtual_width * 0.5f;
    float x = sx + half_width;
    float half_height = g_chud_draw_globals.virtual_height * 0.5f;
    hcos *= half_height;
    float y = hcos + half_height;
    set_real_point3d(&position, x, y, 0.0f);
    set_real_vector3d(&left, x - half_width, y - half_height, 0.0f);
    dist = sqrtf(hcos * hcos + sx * sx);
    normalize3d(&left);
    chud_draw_strip_negate(&left, &left);
    basis.scale = 1.0f;
    basis.left = left;
    basis.up = up;
    chud_draw_strip_cross(&left, &up, up.i, &forward);
    basis.forward = forward;
    basis.position = position;
    }
    s_chud_render_data render_data;
    chud_build_custom_render_data(&render_data, _chud_shader_type_medal);
    {
    float v = dist * scale * 0.45f;
    render_data.chud_color_outputs[0].i = 0.0f;
    geometry->widget_origin.x = 0.0f;
    geometry->widget_origin.y = 0.0f;
    geometry->widget_origin.z = 0.0f;
    geometry->origin_offset.x = 0.0f;
    geometry->origin_offset.z = 0.0f;
    geometry->widget_orientation.yaw = 0.0f;
    geometry->widget_orientation.pitch = 0.0f;
    geometry->texture_reference = -1;
    render_data.chud_color_outputs[0].j = chud_draw_strip_red;
    render_data.chud_color_outputs[0].k = chud_draw_strip_green;
    render_data.chud_color_outputs[0].l = chud_draw_strip_blue;
    geometry->texture_address_mode = c_rasterizer::_sampler_address_clamp;
    geometry->widget_orientation.roll = 0.0f;
    geometry->widget_scale.i = v;
    geometry->widget_scale.j = v;
    geometry->origin_offset.y = (float)((1.0 - offset) * -dist);
    const bitmap_data *bitmap_entry;
    ::bitmap_group_get_xenon_hardware_format(chud_globals->cinematic_strip_resource.index, 0,
        (::c_rasterizer_texture_ref *)&geometry->texture_reference, (::bitmap_data const **)&bitmap_entry, (__int64 *)0);
    geometry->texture_address_mode = c_rasterizer::_sampler_address_clamp;
    if (chud_apply_render_data(&render_data, false))
        chud_draw_widget_geometry(geometry, &basis, false, false);
    }
}

void chud_cortana_effect_new_random_basis(s_chud_cortana_effect_basis *basis)
{
    basis->position.x = _real_random_range(get_local_random_seed_address(), 0.0f, 1.0f);
    basis->position.y = _real_random_range(get_local_random_seed_address(), 0.0f, 1.0f);
    do
    {
        basis->vec0.i = _real_random_range(get_local_random_seed_address(), 0.0f, 1.0f);
        basis->vec0.j = _real_random_range(get_local_random_seed_address(), 0.0f, 1.0f);
    }
    while (normalize2d(&basis->vec0) == 0.0f);
    basis->vec0.i *= 0.2f;
    basis->vec0.j *= 0.2f;
}
float chud_build_geometry_from_navpoint(
    long user_index, long sequence_index, long sprite_index, float origin_offset, float scale, struct s_widget_geometry *widget_geometry)
{
    s_chud_skin_info *definition = &(chud_globals->skins)[chud_get_active_skin_index(user_index)];
    s_chud_bitmap_info bitmap_info;
    chud_bitmap_widget_compute_bitmap_info(definition->navpoints_reference.index, sequence_index, sprite_index, &bitmap_info);
    real_rectangle2d bounds;
    set_real_rectangle2d(&bounds, -bitmap_info.sampled_width * 0.5f, bitmap_info.sampled_width * 0.5f, 0.0f, bitmap_info.sampled_height);
    real_rectangle2d texture_bounds = bitmap_info.bitmap_sampled_bounds;
    chud_widget_build_quads_from_bounds(&bounds, &bounds, &texture_bounds, widget_geometry, 1.0f, 1.0f, false);
    chud_draw_compute_geometry_common_internal(widget_geometry, 0.5f, 1.0f, 0.0f, origin_offset, scale, scale);
    widget_geometry->texture_reference = -1;
    if (definition->damage_arrow_reference.index != -1)
    {
        const ::bitmap_data *bitmap_data;
        ::bitmap_group_get_xenon_hardware_format(definition->navpoints_reference.index, 0, (c_rasterizer_texture_ref *)&widget_geometry->texture_reference,
            &bitmap_data, 0);
        widget_geometry->texture_address_mode = c_rasterizer::_sampler_address_border;
    }
    return bitmap_info.sampled_height * scale;
}

extern "C" void chud_get_crosshair_screen_position(long user_index, real_point2d *screen_point)
{
    real_point2d viewport_point;
    real_point3d point;
    point.x = 0.0f;
    s_observer_globals *observer_globals = g_observer_globals;
    c_player_view *view = c_player_view::get_global_player_view();
    point.z = -1.0f;
    // match: 0x4b7c50: without __restrict the window_pixel_bounds halfword loads at 0x34/0x36 swap order and the two subtracts swap operands
    render_camera * __restrict camera = &view->rasterizer_camera;
    rectangle2d *bounds = &camera->window_pixel_bounds;
    point.y = -observer_globals->observers[user_index].result.magic_crosshair_offset;
    render_camera_view_to_screen(camera, &view->rasterizer_projection, bounds, point.n, &viewport_point);
    float fv1;
    float fv2;
    if (camera->enlarge_view)
    {
        float y_scale = camera->enlarge_size.y;
        float x_scale = camera->enlarge_size.x;
        float half = 0.5f;
        float width = (float)(camera->window_pixel_bounds.x1 - camera->window_pixel_bounds.x0);
        float height = (float)(camera->window_pixel_bounds.y1 - bounds->y0);
        fv1 = (viewport_point.x - ((half - camera->enlarge_center.x / x_scale * half) * width)) * x_scale + (width * half);
        fv2 = (viewport_point.y - (((camera->enlarge_center.y / y_scale + 1.0f) * half) * height)) * y_scale + (height * half);
    }
    else
    {
        fv2 = viewport_point.y;
        fv1 = viewport_point.x;
    }
    short x0 = camera->window_pixel_bounds.x0;
    short y0 = camera->window_pixel_bounds.y0;
    short x1 = camera->window_pixel_bounds.x1;
    short y1 = camera->window_pixel_bounds.y1;
    screen_point->x = (fv1 - (float)x0) / (float)(x1 - x0);
    screen_point->y = (fv2 - (float)y0) / (float)(y1 - y0);
}



static __forceinline long chud_draw_font_to_font_id(short font)
{
    long result = -1;
    switch (font)
    {
    case _chud_widget_text_font_full_screen_hud_message: result = _full_screen_hud_message_font; break;
    case _chud_widget_text_font_split_screen_hud_message: result = _split_screen_hud_message_font; break;
    case _chud_widget_text_font_terminal: result = _terminal_font; break;
    case _chud_widget_text_font_body_text: result = _body_text_font; break;
    case _chud_widget_text_font_title: result = _title_font; break;
    case _chud_widget_text_font_super_large: result = _super_large_font; break;
    case _chud_widget_text_font_large_body_text: result = _large_body_text_font; break;
    case _chud_widget_text_font_english_body_text: result = _english_body_text_font; break;
    case _chud_widget_text_font_hud_number: result = _hud_number_font; break;
    case _chud_widget_text_font_subtitle: result = _subtitle_font; break;
    case _chud_widget_text_font_main_menu: result = _main_menu_font; break;
    // match: 0x4b52f8: __assume(0) drops the cmplwi r11,10 / bgtlr range check (and its li r3,-1) ahead of the jump table
    default: __assume(0);
    }
    return result;
}

bool chud_text_widget_compute_geometry(s_chud_draw_widget_data *draw_widget_data, s_widget_geometry *result_geometry, s_chud_render_data *render_data)
{
    s_chud_widget_text *widget = draw_widget_data->widget_base;
    s_chud_widget_placement_data *placement =
        widget->base.placement_data.count
            ? (s_chud_widget_placement_data *)tag_block_get_element_with_size(
                &widget->base.placement_data, 0, sizeof(s_chud_widget_placement_data))
            : 0;
    bool result = false;
    if (placement)
    {
        c_static_wchar_string<256> string;
        if (chud_text_widget_compute_string(draw_widget_data, render_data, &string))
        {
            long font = chud_draw_font_to_font_id(widget->font_type);
            if (chud_build_text_geometry(result_geometry, string.get_string(), font, false, 1.0f, 0))
            {
                chud_compute_geometry_common(placement, result_geometry);
                result = true;
            }
        }
    }
    return result;
}

static __forceinline void chud_draw_blip_shape_get_bounds(s_chud_globals_definition *table, unsigned char shape, real_rectangle2d *bounds)
{
    if (chud_globals != 0 && table->blip_texture_reference.index != -1)
    {
        bitmap_group *definition = (bitmap_group *)tag_get('blip', table->blip_texture_reference.index);
        bitmap_group_sequence *blip_shape = (bitmap_group_sequence *)tag_block_get_element_with_size(&definition->sequences, shape, sizeof(bitmap_group_sequence));
        bitmap_group_sprite *shape_bounds = (bitmap_group_sprite *)tag_block_get_element_with_size(&blip_shape->sprites, 0, sizeof(bitmap_group_sprite));
        *bounds = shape_bounds->bounds;
    }
    else
    {
        set_real_rectangle2d(bounds, 0.0f, 1.0f, 0.0f, 1.0f);
    }
}
static __forceinline unsigned long chud_draw_blip_skin_color(s_chud_globals_definition *table, long skin_index, long color_index)
{
    unsigned long color = 0;
    skin_index = MIN(MAX(skin_index, 0), table->row_count - 1);
    color_index = MIN(MAX(color_index, 0), 27);
    if (table->row_count > 0)
        color = table->skins[skin_index].chud_skin_colors[color_index];
    return color;
}
// 0x18be78
// @address 0x19bca0 ?history_build_geometry@c_chud_motion_sensor@@AAAJJMPAUs_widget_geometry_quad_fancy@@J@Z
long c_chud_motion_sensor::history_build_geometry(long history_index, float age_t, s_widget_geometry_quad_fancy *quads, long)
{
    s_motion_sensor_history *history = &m_histories[history_index];
    long drawn = 0;
    const s_chud_curvature_info *view_scale = g_chud_draw_globals.current_curvature_info;
    const float blip_scale = view_scale->sensor_radius;
    const float blip_forward_scale = view_scale->blip_radius;
    real_point2d position = g_chud_draw_globals.current_sensor_origin;

    float rfT0 = chud_globals->alpha_power;
    unsigned long alpha_normal = (unsigned long)((float)pow((double)age_t, (double)rfT0) * 255.0f);
    unsigned long alpha_fade = (unsigned long)((float)pow((double)age_t, 0.5) * 255.0f);

    float rfT1 = chud_globals->size_power;
    float fade_inv = (float)pow((double)age_t, (double)rfT1);
    float fade_mid = 1.0f - fade_inv;
    float forward_x_normal = (float)((double)(chud_globals->max_age_size * fade_mid) + (double)fade_inv);
    float forward_x_fade = (float)((double)(fade_mid * 3.0f) + (double)fade_inv);

    float forward_scale = 1.0f;
    float range_scale = m_radar_distance * 3.0479999f;
    if (fabs(range_scale - 10.0f) < 1.0f)
        forward_scale = 2.0f;
    if (fabs(range_scale - 75.0f) < 1.0f)
        forward_scale = 0.5f;
    if (fabs(range_scale - 150.0f) < 1.0f)
        forward_scale = 0.33f;

    for (long i = 0; i < history->blip_count; i++)
    {
        if (drawn < 100)
        {
            s_motion_sensor_blip *blip = &history->blips[i];
            ++drawn;
            s_widget_geometry_quad_fancy *current_quad = quads++;
            blip_build_geometry(current_quad, blip,
                blip->blip_type == _blip_type_ping ? alpha_fade : alpha_normal,
                blip->blip_type == _blip_type_ping ? forward_x_fade : forward_x_normal,
                forward_scale * blip_forward_scale,
                &position, blip_scale);
        }
    }
    return drawn;
}

// 0x18c068
void c_chud_motion_sensor::blip_build_geometry(s_widget_geometry_quad_fancy *quad, s_motion_sensor_blip *blip, unsigned long age_alpha,
    float age_size_scale, float blip_radius, real_point2d *sensor_center, float sensor_radius)
{
    float radius = chud_globals->blip_radius_scales[blip->blip_size] * age_size_scale * blip_radius;
    s_chud_globals_definition *table = chud_globals;

    real_rectangle2d bounds;
    chud_draw_blip_shape_get_bounds(table, blip->blip_shape, &bounds);

    if (blip->blip_type == _blip_type_custom_offscreen)
    {
        real_vector3d direction;
        real_vector3d perpendicular;
        const real_vector3d up = { 0.0f, 0.0f, 1.0f };
        set_real_vector3d(&direction, blip->x, blip->y, 0.0f);
        cross_product3d(&direction, &up, &perpendicular);
        set_real_point3d(&quad->corners[1].position, sensor_center->x + blip->x * sensor_radius, sensor_center->y + blip->y * sensor_radius, 0.0f);
        point_from_line3d(&quad->corners[1].position, &perpendicular, -radius, &quad->corners[1].position);
        point_from_line3d(&quad->corners[1].position, &direction, radius * 2.0f, &quad->corners[2].position);
        point_from_line3d(&quad->corners[2].position, &perpendicular, radius * 2.0f, &quad->corners[3].position);
        point_from_line3d(&quad->corners[3].position, &direction, radius * -2.0f, &quad->corners[0].position);
    }
    else
    {
        // match: 0x19be90: without __restrict the center->x/y loads from 0(r5)/4(r5) move and the vertex floats reallocate (fr12 becomes fr13)
        real_point2d *__restrict center = sensor_center;
        set_real_point3d(&quad->corners[0].position, center->x + blip->x * sensor_radius - radius, center->y + blip->y * sensor_radius - radius, 0.0f);
        set_real_point3d(&quad->corners[1].position, center->x + blip->x * sensor_radius + radius, center->y + blip->y * sensor_radius - radius, 0.0f);
        set_real_point3d(&quad->corners[2].position, center->x + blip->x * sensor_radius + radius, center->y + blip->y * sensor_radius + radius, 0.0f);
        set_real_point3d(&quad->corners[3].position, center->x + blip->x * sensor_radius - radius, center->y + blip->y * sensor_radius + radius, 0.0f);
    }

    set_real_point2d(&quad->corners[0].texcoord, bounds.x0, bounds.y0);
    set_real_point2d(&quad->corners[1].texcoord, bounds.x1, bounds.y0);
    set_real_point2d(&quad->corners[2].texcoord, bounds.x1, bounds.y1);
    set_real_point2d(&quad->corners[3].texcoord, bounds.x0, bounds.y1);

    unsigned long color;
    switch (blip->blip_type)
    {
    case _blip_type_none: color = chud_draw_blip_skin_color(table, g_chud_draw_globals.user_skin_index, _chud_skin_color_blip_base); break;
    case _blip_type_self: color = chud_draw_blip_skin_color(table, g_chud_draw_globals.user_skin_index, _chud_skin_color_blip_self); break;
    case _blip_type_neutral: color = chud_draw_blip_skin_color(table, g_chud_draw_globals.user_skin_index, _chud_skin_color_blip_neutral); break;
    case _blip_type_friend: color = chud_draw_blip_skin_color(table, g_chud_draw_globals.user_skin_index, _chud_skin_color_blip_friend); break;
    case _blip_type_enemy: color = chud_draw_blip_skin_color(table, g_chud_draw_globals.user_skin_index, _chud_skin_color_blip_enemy); break;
    case _blip_type_ping: color = chud_draw_blip_skin_color(table, g_chud_draw_globals.user_skin_index, _chud_skin_color_blip_ping); break;
    case _blip_type_custom_onscreen: color = chud_draw_blip_skin_color(table, g_chud_draw_globals.user_skin_index, _chud_skin_color_blip_custom_onscreen); break;
    case _blip_type_custom_offscreen: color = chud_draw_blip_skin_color(table, g_chud_draw_globals.user_skin_index, _chud_skin_color_blip_custom_offscreen); break;
    default: break;
    }
    color |= age_alpha << 24;
    quad->corners[0].color = color;
    quad->corners[1].color = color;
    quad->corners[2].color = color;
    quad->corners[3].color = color;
}

static __forceinline s_chud_skin_info *chud_draw_get_medal_skin(long user_index)
{
    return &(chud_globals->skins)[chud_get_active_skin_index(user_index)];
}
// @address 0x4b7ac8 chud_build_geometry_from_medal
extern "C" void chud_build_geometry_from_medal(long user_index, long sequence_index, s_widget_geometry *widget_geometry)
{
    s_chud_skin_info *definition = chud_draw_get_medal_skin(user_index);
    s_chud_globals_definition *globals = chud_globals;
    game_globals_storage *game = game_globals;
    const ::bitmap_data *bitmap_data;
    s_chud_bitmap_info info;
    if (game->options.game_mode == _game_mode_campaign)
        chud_bitmap_widget_compute_bitmap_info(globals->metagame_medals.index, sequence_index, 0, &info);
    else
        chud_bitmap_widget_compute_bitmap_info(definition->medals_bitmap_reference.index, sequence_index, 0, &info);
    real_rectangle2d bounds;
    set_real_rectangle2d(&bounds, 0.0f, info.sampled_width, 0.0f, info.sampled_height);
    real_rectangle2d texture_bounds = info.bitmap_sampled_bounds;
    chud_widget_build_quads_from_bounds(&bounds, &bounds, &texture_bounds, widget_geometry, 1.0f, 1.0f, false);
    widget_geometry->widget_origin.z = 0.0f;
    widget_geometry->widget_scale.i = 1.0f;
    widget_geometry->widget_scale.j = 0.5f;
    widget_geometry->origin_offset.x = 0.0f;
    widget_geometry->origin_offset.y = 0.0f;
    widget_geometry->origin_offset.z = 0.0f;
    widget_geometry->widget_orientation.yaw = 0.0f;
    widget_geometry->widget_orientation.pitch = 0.0f;
    widget_geometry->widget_orientation.roll = 0.0f;
    widget_geometry->texture_reference = -1;
    widget_geometry->texture_address_mode = c_rasterizer::_sampler_address_border;
    widget_geometry->widget_origin.x = (widget_geometry->x1 - widget_geometry->x0) * 0.5f + widget_geometry->x0;
    widget_geometry->widget_origin.y = (widget_geometry->y1 - widget_geometry->y0) * 0.5f + widget_geometry->y0;
    if (game->options.game_mode == _game_mode_campaign)
        ::bitmap_group_get_xenon_hardware_format(globals->metagame_medals.index, 0,
            (c_rasterizer_texture_ref *)&widget_geometry->texture_reference, &bitmap_data, 0);
    else
        ::bitmap_group_get_xenon_hardware_format(definition->medals_bitmap_reference.index, 0,
            (c_rasterizer_texture_ref *)&widget_geometry->texture_reference, &bitmap_data, 0);
}

enum
{
    _chud_animation_type_position = 0,
    _chud_animation_type_rotation,
    _chud_animation_type_scale,
    _chud_animation_type_color,
    _chud_animation_type_alpha,
    _chud_animation_type_flash,
    _chud_animation_type_texture,
    k_chud_animation_type_count
};

// @address 0x4b39e0 ?chud_apply_widget_animation@@YAXPAUs_chud_draw_widget_data@@PAUreal_matrix4x3@@PAUs_widget_geometry@@PAUs_chud_render_data@@@Z
void chud_apply_widget_animation(s_chud_draw_widget_data *draw_widget_data, real_matrix4x3 *anchor_basis, s_widget_geometry *widget_geometry, s_chud_render_data *render_data)
{
    if (draw_widget_data->widget_base->base.animation_data.count && draw_widget_data->widget_base->base.animation_data.address)
    {
        s_chud_runtime_widget_datum *runtime = draw_widget_data->widget;
        long animation_index;
        switch (runtime->widget_state)
        {
        case _widget_state_initializing: animation_index = _chud_widget_animation_type_initializing; break;
        case _widget_state_active: animation_index = _chud_widget_animation_type_active; break;
        case _widget_state_flashing: animation_index = _chud_widget_animation_type_flashing; break;
        case _widget_state_readying: animation_index = _chud_widget_animation_type_readying; break;
        case _widget_state_unreadying: animation_index = _chud_widget_animation_type_unreadying; break;
        case _widget_state_impulse: animation_index = _chud_widget_animation_type_impulse; break;
        // match: 0x4b39e0: unreachable hint omits dead branch check
        default: __assume(0);
        }
        s_chud_widget_animation_block *reference = &static_cast<s_chud_widget_animation_block *>(draw_widget_data->widget_base->base.animation_data.address)[animation_index];
        if (reference->animation_tag.index != NONE)
        {
            s_chud_aux_animation_data aux;
            aux.alpha_value = 1.0f;
            aux.flash_value = 0.0f;
            s_chud_animation_definition *definition = static_cast<s_chud_animation_definition *>(
                global_tag_instances[datum_index_to_absolute_index(reference->animation_tag.index)].definition);
            float period = (float)definition->get_period_msec();
            float time = 0.0f;
            switch ((unsigned long)reference->input_type)
            {
            case _chud_widget_animation_input_type_time: time = (float)runtime->state_timer_msec; break;
            case _chud_widget_animation_input_type_external_input_1: time = runtime->input_values[0] * 1000.0f; break;
            case _chud_widget_animation_input_type_external_input_2: time = runtime->input_values[1] * 1000.0f; break;
            }
            if (!(period > 0.0f))
                time = 0.0f;
            else if (definition->flags & 2)
                time = (float)fmod(time, period);
            else if (definition->flags & 4)
            {
                float cycle = period * 2.0f;
                time = (float)fmod(time, cycle);
                if (!(time < period))
                    time = cycle - time;
            }
            if (reference->flags & 1)
            {
                if (!(time <= period))
                    time = period;
                time = period - time;
            }
            if (!(time >= 0.0f))
                time = 0.0f;
            ::chud_apply_widget_animation_definition(time, definition, anchor_basis,
                (s_widget_geometry *)widget_geometry, &aux);
            if (render_data)
            {
                if (aux.flash_value != 0.0f && draw_widget_data->widget_base->base.render_data.count && draw_widget_data->widget_base->base.render_data.address)
                {
                    s_chud_widget_render_data *widget_render = static_cast<s_chud_widget_render_data *>(draw_widget_data->widget_base->base.render_data.address);
                    for (long index = 0; index < 6; ++index)
                    {
                        if (widget_render->scalar_outputs[index] == _widget_render_scalar_output_animation_flash)
                        {
                            switch (index)
                            {
                            case _chud_animation_type_position:
                            case _chud_animation_type_rotation:
                            case _chud_animation_type_scale:
                            case _chud_animation_type_color: render_data->chud_scalar_output_abcd.n[index] = aux.flash_value; break;
                            case _chud_animation_type_alpha:
                            case _chud_animation_type_flash: render_data->chud_scalar_output_ef.n[index - 4] = aux.flash_value; break;
                            }
                        }
                    }
                }
                render_data->texture_transform = aux.texture_animation_value;
                if (aux.alpha_value != 1.0f)
                    render_data->chud_scalar_output_ef.l *= aux.alpha_value;
            }
        }
    }
}

// ---- 0x49ec38 chud_geometry_build_transform ----


// @address 0x4b5f30 ?chud_geometry_build_transform@@YAXPAUs_widget_geometry@@PAUreal_matrix4x3@@@Z
void chud_geometry_build_transform(s_widget_geometry *geometry, real_matrix4x3 *widget_transform)
{
    real_matrix3x3 rotation;
    matrix3x3_from_angles(&rotation, geometry->widget_orientation.yaw, geometry->widget_orientation.pitch, geometry->widget_orientation.roll);
    widget_transform->forward = (*global_identity4x3).forward;
    widget_transform->left = (*global_identity4x3).left;
    widget_transform->up = (*global_identity4x3).up;
    widget_transform->position = geometry->origin_offset;
    widget_transform->scale = 1.0f;
    scale_vector3d(&widget_transform->forward, geometry->widget_scale.i, &widget_transform->forward);
    scale_vector3d(&widget_transform->left, geometry->widget_scale.j, &widget_transform->left);
    matrix3x3_transform_vector(&rotation, &widget_transform->forward, &widget_transform->forward);
    matrix3x3_transform_vector(&rotation, &widget_transform->left, &widget_transform->left);
    matrix3x3_transform_vector(&rotation, &widget_transform->up, &widget_transform->up);
}

#if !defined(_XBOX) || defined(__clang__)

// Keep the character identity with the queued quad, even when a widget is copied.
// Corners 0 and 2 carry the clipped local rectangle. The redundant UV at corner 1
// carries a negative font ID and the codepoint until we know the final screen scale.
// Bitmap fallback UVs are nonnegative. Never submit the encoded corner to the GPU.
void port_hud_queue_character(s_widget_geometry *geometry, long font, unsigned long character,
    const real_rectangle2d *texels, const real_rectangle2d *position, float scale)
{
    const long index = geometry->quad_count;
    chud_widget_geometry_add_character(geometry, texels, position, scale);
    if (geometry->quad_count > index)
        set_real_point2d(&geometry->quads[index].corners[1].texcoord, -(float)(font + 1), (float)character);
}

static void chud_draw_hd_characters(D3DDevice *device, const s_widget_geometry *geometry, float screen_scale)
{
    s_widget_geometry_quad_simple quads[96];
    D3DTexture *textures[96];
    for (long i = 0; i < geometry->quad_count; ++i) {
        quads[i] = geometry->quads[i];
        textures[i] = 0;
        s_widget_geometry_vertex_simple *vertices = quads[i].corners;
        if (vertices[1].texcoord.x >= 0.0f)
            continue;
        const long font = -(long)vertices[1].texcoord.x - 1;
        const long character = (long)vertices[1].texcoord.y;
        const real_rectangle2d texels = {
            vertices[0].texcoord.x * 512.0f, vertices[2].texcoord.x * 512.0f,
            vertices[0].texcoord.y * 512.0f, vertices[2].texcoord.y * 512.0f
        };
        real_rectangle2d position = { vertices[0].position.x, vertices[2].position.x,
                                      vertices[0].position.y, vertices[2].position.y };
        real_rectangle2d uv;
        if (screen_scale > 0.0f)
            textures[i] = port_hd_place_glyph(font, character, screen_scale, screen_scale, false, &position, &texels, &uv);
        if (!textures[i]) {
            // Atlas rollover, an unavailable device or an unsupported output size.
            c_font_cache_base cache;
            long index;
            utf32 code = { character };
            if (!hardware_cache_load_character(&cache, (e_font_id)font, code, true, 0, &index)) {
                quads[i] = {};
                continue;
            }
            uv = texels;
            port_text_bitmap_texels(font, character, index, &uv);
            uv.x0 /= 512.0f;
            uv.x1 /= 512.0f;
            uv.y0 /= 512.0f;
            uv.y1 /= 512.0f;
        } else {
            vertices[0].position.x = vertices[3].position.x = position.x0;
            vertices[1].position.x = vertices[2].position.x = position.x1;
            vertices[0].position.y = vertices[1].position.y = position.y0;
            vertices[2].position.y = vertices[3].position.y = position.y1;
        }
        vertices[0].texcoord.x = vertices[3].texcoord.x = uv.x0;
        vertices[1].texcoord.x = vertices[2].texcoord.x = uv.x1;
        vertices[0].texcoord.y = vertices[1].texcoord.y = uv.y0;
        vertices[2].texcoord.y = vertices[3].texcoord.y = uv.y1;
    }
    const c_rasterizer_texture_ref retail(geometry->texture_reference);
    for (long first = 0; first < geometry->quad_count;) {
        long end = first + 1;
        while (end < geometry->quad_count && textures[end] == textures[first])
            ++end;
        c_rasterizer::set_sampler_texture(0, textures[first] ? c_rasterizer_texture_ref(textures[first]) : retail);
        D3DDevice_DrawVerticesUP(device, D3DPT_QUADLIST, (end - first) * 4, &quads[first], sizeof(s_widget_geometry_vertex_simple));
        first = end;
    }
    c_rasterizer::set_sampler_texture(0, retail);
}
#endif

// @address 0x4b6070 ?chud_draw_widget_geometry@@YAXPAUs_widget_geometry@@PAUreal_matrix4x3@@_N2@Z
void chud_draw_widget_geometry(s_widget_geometry *widget_geometry, real_matrix4x3 *anchor_basis, bool p2, bool p3)
{
    real_matrix4x3 matrix;
    chud_geometry_build_transform(widget_geometry, &matrix);
    matrix4x3_multiply(anchor_basis, &matrix, &matrix);
    D3DVertexDeclaration *declaration = rasterizer_get_vertex_declaration(_vertex_type_chud_simple, _transfer_vertex_none, _entry_point_default);
    D3DDevice_SetVertexDeclaration(g_rasterizer_device, declaration);
    D3DDevice *device = g_rasterizer_device;
    real_vector4d texture_constant;
    bool has_texture = ((c_rasterizer_texture_ref *)&widget_geometry->texture_reference)->valid();
    if (has_texture) {
        c_rasterizer::set_sampler_texture(0, c_rasterizer_texture_ref(widget_geometry->texture_reference));
        long address_mode;
        if (!p2 && !p3)
            address_mode = widget_geometry->texture_address_mode;
        else
            address_mode = c_rasterizer::_sampler_address_clamp;
        c_rasterizer::set_sampler_address_mode(0, (c_rasterizer::e_sampler_address_mode)(address_mode),
            (c_rasterizer::e_sampler_address_mode)(address_mode), (c_rasterizer::e_sampler_address_mode)(address_mode));
        if (g_rasterizer_sampler_filter_modes[0] != c_rasterizer::_sampler_filter_point) {
            g_rasterizer_sampler_filter_modes[0] = c_rasterizer::_sampler_filter_point;
            rasterizer_device_set_sampler_filter_modes(g_rasterizer_device, 0, c_rasterizer::_sampler_filter_point, c_rasterizer::_sampler_filter_point);
        }
    }
    real_vector4d position_constant;
    position_constant.i = widget_geometry->widget_origin.x;
    position_constant.j = widget_geometry->widget_origin.y;
    position_constant.k = -widget_geometry->widget_origin.z;
    position_constant.l = 0.0f;
    texture_constant.i = widget_geometry->texture_sample_bounds.x0;
    texture_constant.j = widget_geometry->texture_sample_bounds.x1;
    texture_constant.k = widget_geometry->texture_sample_bounds.y0;
    texture_constant.l = widget_geometry->texture_sample_bounds.y1;
    real_vector4d transform[3];
    transform[0].i = matrix.forward.i;
    transform[0].j = matrix.left.i;
    transform[0].k = matrix.up.i;
    transform[0].l = matrix.position.x;
    transform[1].i = matrix.forward.j;
    transform[1].j = matrix.left.j;
    transform[1].k = matrix.up.j;
    transform[1].l = matrix.position.y;
    transform[2].i = matrix.forward.k;
    transform[2].j = matrix.left.k;
    transform[2].k = matrix.up.k;
    transform[2].l = matrix.position.z;
    g_rasterizer_device->SetVertexShaderConstantF(19, (const float *)&position_constant, 1);
    g_rasterizer_device->SetVertexShaderConstantF(20, (const float *)transform, 3);
    g_rasterizer_device->SetPixelShaderConstantF(32, (const float *)&texture_constant, 1);
    normalize3d(&transform[0].xyz);
    normalize3d(&transform[1].xyz);
    normalize3d(&transform[2].xyz);
    g_rasterizer_device->SetPixelShaderConstantF(50, (const float *)transform, 3);
#if !defined(_XBOX) || defined(__clang__)
    bool hd_text = has_texture && hardware_character_cache_globals.initialized &&
        widget_geometry->texture_reference == hardware_character_cache_globals.hardware_format &&
        widget_geometry->quad_count > 0 && widget_geometry->quad_count <= 96;
    float screen_scale = hd_text && g_chud_draw_globals.virtual_height > 0.0f && port_ui_hd_text_prepare_atlas() ? magnitude3d(&matrix.left) *
        (g_chud_draw_globals.displayed_window_bounds.y1 - g_chud_draw_globals.displayed_window_bounds.y0) /
        g_chud_draw_globals.virtual_height : 0.0f;
#endif
    long outer_count = (p3 != 0) + 1;
    long inner_count = (p2 != 0) + 1;
    for (long i = 0; i < outer_count; i++) {
        for (long j = 0; j < inner_count; j++) {
            float y_sign = i != 0 ? -1.0f : 1.0f;
            float x_sign = j != 0 ? -1.0f : 1.0f;
            real_vector4d constants;
            constants.i = x_sign;
            constants.j = y_sign;
            constants.k = 0.0f;
            constants.l = 0.0f;
            g_rasterizer_device->SetVertexShaderConstantF(30, (const float *)&constants, 1);
            g_rasterizer_device->SetPixelShaderConstantF(53, (const float *)&constants, 1);
            D3DDevice_SetIndices(device, 0);
#if !defined(_XBOX) || defined(__clang__)
            if (hd_text)
                chud_draw_hd_characters(device, widget_geometry, screen_scale);
            else
#endif
            if (widget_geometry->quad_count > 0)
                D3DDevice_DrawVerticesUP(device, D3DPT_QUADLIST, widget_geometry->quad_count << 2, widget_geometry->quads, 16);
        }
    }
}

// @address 0x19ba48 ?draw@c_chud_motion_sensor@@QAAXXZ
void c_chud_motion_sensor::draw()
{
    s_chud_render_data render;
    chud_build_custom_render_data(&render, _chud_shader_type_sensor);
    D3DDevice_SetVertexDeclaration(
        g_rasterizer_device, rasterizer_get_vertex_declaration(_vertex_type_chud_fancy, _transfer_vertex_none, _entry_point_default));
    if (chud_apply_render_data(&render, true))
    {
        D3DDevice *device = g_rasterizer_device;
        D3DDevice_SetIndices(device, 0);
        {
            c_rasterizer_texture_ref texture(NONE);
            s_entry *entry;
            ::bitmap_group_get_xenon_hardware_format(
                chud_globals->blip_texture_reference.index, 0, &texture, (bitmap_data const **)&entry, (__int64 *)(0));
            c_rasterizer::set_sampler_texture(0, texture);
        }
        c_rasterizer::set_sampler_address_mode(
            0, c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
        if (g_rasterizer_sampler_filter_modes[0] != c_rasterizer::_sampler_filter_bilinear)
        {
            g_rasterizer_sampler_filter_modes[0] = c_rasterizer::_sampler_filter_bilinear;
            rasterizer_device_set_sampler_filter_modes(g_rasterizer_device, 0, c_rasterizer::_sampler_filter_bilinear, c_rasterizer::_sampler_filter_bilinear);
        }
        s_widget_geometry_quad_fancy history_quads[100];
        for (long i = 0; i < 10; ++i)
        {
            float fraction = (float)(i + 1) * 0.1f;
            long index = (m_recent_history_index + i + 1) % 10;
            long count = history_build_geometry(index, fraction, history_quads, 100);
            if (count > 0)
                D3DDevice_DrawVerticesUP(device, D3DPT_QUADLIST, count << 2, history_quads, 24);
        }
        if (m_custom_blip_count > 0)
        {
            s_widget_geometry_quad_fancy quads[20];
            real_point2d position = g_chud_draw_globals.current_sensor_origin;
            float scale = g_chud_draw_globals.current_curvature_info->sensor_radius;
            float forward_scale = g_chud_draw_globals.current_curvature_info->blip_radius;
            for (long i = 0; i < m_custom_blip_count; ++i)
                blip_build_geometry(&quads[i], &m_custom_blips[i], (long)(m_custom_blip_alphas[i] * 255.0f), 1.5f, forward_scale, &position, scale);
            if (m_custom_blip_count > 0)
                D3DDevice_DrawVerticesUP(device, D3DPT_QUADLIST, m_custom_blip_count << 2, quads, 24);
        }
    }
}

// @address 0x7e98dc g_chud_default_widget_init_needed
bool g_chud_default_widget_init_needed = true;
// @address 0x11bd5f0 g_chud_default_widget_render_data
s_chud_widget_render_data g_chud_default_widget_render_data;


static __forceinline bool chud_draw_bitmap_get_hardware_format(long group_index, long bitmap_index,
    c_rasterizer_texture_ref *texture)
{
    const bitmap_data *bitmap;
    return bitmap_group_get_xenon_hardware_format(group_index, bitmap_index, texture, &bitmap, 0) != 0;
}

// @address 0x4b3618 chud_draw_bitmap_widget
extern "C" void chud_draw_bitmap_widget(long user_index, s_chud_draw_widget_data *draw_widget_data, bool is_draw_turbulence)
{
    s_chud_widget_placement_data *placement = draw_widget_data->widget_base->base.placement_data.count
        ? (s_chud_widget_placement_data *)draw_widget_data->widget_base->base.placement_data.address : 0;
    if (!placement || (draw_widget_data->widget->flags & FLAG(s_chud_runtime_widget_datum::_widget_hidden_bit)))
        return;

    s_widget_geometry geometry;
    geometry.texture_reference = NONE;
    s_chud_render_data render;
    real_matrix4x3 basis;
    if (!chud_compute_render_data(draw_widget_data, &render, is_draw_turbulence))
        return;
    chud_compute_anchor_basis(user_index, draw_widget_data, placement->anchor, &basis);
    if (!chud_bitmap_widget_compute_geometry(draw_widget_data, &geometry))
        return;

    s_chud_widget_text *widget = draw_widget_data->widget_base;
    chud_apply_widget_animation(draw_widget_data, &basis, &geometry, &render);
    if (widget->flags & (1 << _chud_widget_text_brackets_bit))
        render.chud_scalar_output_ef.l *= render.chud_color_outputs[0].l;
    if (!chud_apply_render_data(&render, false))
        return;

    bool horizontal = (widget->flags & FLAG(_chud_widget_text_string_is_number_bit)) != 0;
    bool vertical = (widget->flags & FLAG(_chud_widget_text_force_2_digit_number_bit)) != 0;
    bool cortana = ((widget->flags >> _chud_widget_text_kudos_bit) & 1) != 0;
    bool use_emblem = (widget->flags & (FLAG(_chud_widget_text_decimal_3_digits_bit) | FLAG(_chud_widget_text_decimal_5_digits_bit) |
        FLAG(_chud_widget_text_superhuge_number_bit) | FLAG(_chud_widget_text_postfix_x_bit))) != 0;
    bool draw_geometry = true;
    if (cortana)
    {
        s_dynamic_render_target *target = c_dynamic_render_targets::chud_get_target(_dynamic_render_target_type_texture_camera);
        if (!target)
            draw_geometry = false;
        else
        {
            c_rasterizer::set_sampler_texture(1, target->accumulation_texture);
            c_rasterizer::set_sampler_address_mode(1, c_rasterizer::_sampler_address_clamp,
                c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
            chud_draw_set_sampler_filter_mode(1, c_rasterizer::_sampler_filter_point);
        }
    }
    if (use_emblem)
    {
        s_chud_globals_definition *globals = chud_globals;
        if (globals->metagame_emblems.index != NONE)
        {
            s_emblem_info *emblem = 0;
            draw_geometry = false;
            s_chud_shared_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[user_index].m_shared_data;
            if (widget->flags & (1 << _chud_widget_text_decimal_3_digits_bit)) emblem = &user->emblems[0];
            if (widget->flags & (1 << _chud_widget_text_decimal_5_digits_bit)) emblem = &user->emblems[1];
            if (widget->flags & (1 << _chud_widget_text_superhuge_number_bit)) emblem = &user->emblems[2];
            if (widget->flags & (1 << _chud_widget_text_postfix_x_bit)) emblem = &user->emblems[3];
            if (emblem)
            {
                c_rasterizer_texture_ref background(NONE);
                c_rasterizer_texture_ref foreground(NONE);
                bitmap_group *group = (bitmap_group *)global_tag_instances
                    [datum_index_to_absolute_index(globals->metagame_emblems.index)].definition;
                long background_index = emblem->background_emblem_index % group->bitmaps.count;
                long foreground_index = emblem->foreground_emblem_index % group->bitmaps.count;
                if (chud_draw_bitmap_get_hardware_format(globals->metagame_emblems.index, background_index, &background)
                    && chud_draw_bitmap_get_hardware_format(globals->metagame_emblems.index, foreground_index, &foreground)
                    && emblem_set_render_constants_from_user_interface(emblem))
                {
                    c_rasterizer::set_sampler_texture(0, background);
                    c_rasterizer::set_sampler_address_mode(0, c_rasterizer::_sampler_address_clamp,
                        c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
                    chud_draw_set_sampler_filter_mode(0, c_rasterizer::_sampler_filter_bilinear);
                    c_rasterizer::set_sampler_texture(1, foreground);
                    c_rasterizer::set_sampler_address_mode(1, c_rasterizer::_sampler_address_clamp,
                        c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
                    chud_draw_set_sampler_filter_mode(1, c_rasterizer::_sampler_filter_bilinear);
                    geometry.texture_reference = NONE;
                    draw_geometry = true;
                }
            }
        }
    }
    if (draw_geometry)
        chud_draw_widget_geometry(&geometry, &basis, horizontal, vertical);
    if (cortana)
        c_rasterizer::set_sampler_texture(1, c_rasterizer_texture_ref(NONE));
}

// @address 0x4b3f78 chud_compute_render_data
extern "C" bool chud_compute_render_data(s_chud_draw_widget_data *draw_widget_data, s_chud_render_data *out_render_data, bool is_draw_turbulence)
{
    if (g_chud_default_widget_init_needed)
    {
        g_chud_default_widget_render_data.shader_type = _chud_shader_type_simple;
        g_chud_default_widget_render_data.external_inputs[0] = _widget_render_external_input_one;
        g_chud_default_widget_render_data.external_inputs[1] = _widget_render_external_input_one;
        g_chud_default_widget_render_data.color_outputs[0] = 14;
        g_chud_default_widget_render_data.color_outputs[1] = 15;
        g_chud_default_widget_render_data.color_outputs[2] = 16;
        g_chud_default_widget_render_data.color_outputs[3] = 17;
        g_chud_default_widget_render_data.scalar_outputs[0] = _widget_render_scalar_output_external0;
        g_chud_default_widget_render_data.scalar_outputs[1] = _widget_render_scalar_output_external0;
        g_chud_default_widget_render_data.scalar_outputs[2] = _widget_render_scalar_output_external0;
        g_chud_default_widget_render_data.scalar_outputs[3] = _widget_render_scalar_output_external0;
        g_chud_default_widget_render_data.scalar_outputs[4] = _widget_render_scalar_output_external0;
        g_chud_default_widget_render_data.scalar_outputs[5] = _widget_render_scalar_output_external0;
        g_chud_default_widget_init_needed = false;
    }

    s_chud_widget_text *widget = draw_widget_data->widget_base;
    s_chud_widget_render_data *widget_render = widget->base.render_data.count
        ? (s_chud_widget_render_data *)tag_block_get_element_with_size(&widget->base.render_data, 0, sizeof(s_chud_widget_render_data)) : NULL;
    if (!widget_render)
        widget_render = &g_chud_default_widget_render_data;

    bool result;
    if ((widget_render->shader_type != _chud_shader_type_turbulence) ^ is_draw_turbulence)
    {

    for (long i = 0; i < 6; i++)
        chud_render_data_fetch_color_output(draw_widget_data->user_index, widget_render->color_outputs[i], widget_render, &out_render_data->chud_color_outputs[i]);

    chud_draw_set_real_vector4d(&out_render_data->chud_scalar_output_abcd,
        chud_render_data_fetch_scalar_output(widget_render->scalar_outputs[0], widget_render, draw_widget_data->widget),
        chud_render_data_fetch_scalar_output(widget_render->scalar_outputs[1], widget_render, draw_widget_data->widget),
        chud_render_data_fetch_scalar_output(widget_render->scalar_outputs[2], widget_render, draw_widget_data->widget),
        chud_render_data_fetch_scalar_output(widget_render->scalar_outputs[3], widget_render, draw_widget_data->widget));
    chud_draw_set_real_vector4d(&out_render_data->chud_scalar_output_ef,
        chud_render_data_fetch_scalar_output(widget_render->scalar_outputs[4], widget_render, draw_widget_data->widget),
        chud_render_data_fetch_scalar_output(widget_render->scalar_outputs[5], widget_render, draw_widget_data->widget),
        0.0f,
        g_chud_draw_globals.global_alpha);

    long shader_index = widget_render->shader_type;
    s_tag_reference *vertex_shader = NULL;
    if (shader_index >= 0)
    {
        if (shader_index < chud_globals->shader_count)
            vertex_shader = &(chud_globals->shaders)[shader_index].vertex_shader;
    }
    s_tag_reference *pixel_shader = NULL;
    if (shader_index >= 0)
    {
        if (shader_index < chud_globals->shader_count)
            pixel_shader = &(chud_globals->shaders)[shader_index].pixel_shader;
    }
    out_render_data->vertex_shader_tag_index = vertex_shader ? vertex_shader->index : -1;
    out_render_data->pixel_shader_tag_index = pixel_shader ? pixel_shader->index : -1;
    chud_draw_set_real_vector4d(&out_render_data->texture_transform, 1.0f, 1.0f, 0.0f, 0.0f);

        result = true;
        if (is_draw_turbulence)
            chud_contain_turbulence = true;
    }
    else
    {
        result = false;
    }
    return result;
}
// @address 0x4b5020 chud_draw_text_widget
extern "C" void chud_draw_text_widget(int user_index, s_chud_draw_widget_data *draw_widget_data, bool is_draw_turbulence)
{
    s_widget_geometry geometry;
    s_chud_render_data render;
    real_matrix4x3 anchor;

    s_chud_widget_text *widget = draw_widget_data->widget_base;
    if (widget->base.placement_data.count != 0)
    {
        void *element = widget->base.placement_data.address;
        if (element != 0 && !(draw_widget_data->widget->flags & FLAG(s_chud_runtime_widget_datum::_widget_hidden_bit)))
        {
            geometry.texture_reference = -1;
            if (chud_compute_render_data(draw_widget_data, &render, is_draw_turbulence) != 0)
            {
                chud_compute_anchor_basis(user_index, draw_widget_data, *(unsigned short *)element, &anchor);
                if (chud_text_widget_compute_geometry(draw_widget_data, &geometry, &render))
                {
                    chud_apply_widget_animation(draw_widget_data, &anchor, &geometry, &render);
                    if (chud_apply_render_data(&render, false))
                    {
                        chud_draw_widget_geometry(&geometry, &anchor, false, false);
                    }
                }
            }
        }
    }
}

// match: 0x4b65a8: keep the prior direct TLS array read without an added operator-> inline layer, and OR the flag word
// directly: flags.set(1, true) reorders the direction/camera_forward float loads and swaps the fsubs/fmadds operands.
#define CHUD_DRAW_LOOPING_SOUND_STOP(sound_index) \
    if ((sound_index) != -1) \
        ((game_looping_sound_datum *)game_looping_sound_data.m_data->data)[(sound_index) & 0xffff].flags.m_storage |= 1 << _game_looping_sound_unattached_stop_bit
#define CHUD_DRAW_LOOPING_SOUND_SET_SCALE(sound_index, sound_scale) \
    if ((sound_index) != -1) \
        ((game_looping_sound_datum *)game_looping_sound_data.m_data->data)[(sound_index) & 0xffff].scale = (sound_scale)

// @address 0x4b65a8 ?compute_effect_config@c_chud_cortana_effect@@QAAXJ@Z
void c_chud_cortana_effect::compute_effect_config(long user_index)
{
    real_point3d camera_position = observer_get_camera(user_index)->position;
    real_vector3d camera_forward = observer_get_camera(user_index)->forward;
    real_vector3d direction;
    vector_from_points3d(&camera_position, &m_effect_origin, &direction);
    normalize3d(&direction);
    real_vector3d displacement;
    vector_from_points3d(&camera_position, &m_effect_origin, &displacement);
    float distance = sqrtf(magnitude_squared3d(&displacement));
    float facing = MAX(0.0f, dot_product3d(&direction, &camera_forward));
    s_chud_cortana_definition *definition = (s_chud_cortana_definition *)tag_block_get_element_with_size(
        &chud_globals->cortana_configs, 0, sizeof(s_chud_cortana_definition));
    long index = 0;
    if (definition->suck_definitions.count - 1 > 0)
    {
        do
        {
            s_chud_cortana_suck_definition *suck = (s_chud_cortana_suck_definition *)tag_block_get_element_with_size(
                &definition->suck_definitions, index, sizeof(s_chud_cortana_suck_definition));
            if (suck->maximum_distance < distance)
                break;
            index++;
        } while (index < definition->suck_definitions.count - 1);
    }
    long high_index = index;
    long low_index = MAX(0, index - 1);
    s_chud_cortana_suck_definition *high = (s_chud_cortana_suck_definition *)tag_block_get_element_with_size(
        &definition->suck_definitions, high_index, sizeof(s_chud_cortana_suck_definition));
    s_chud_cortana_suck_definition *low = (s_chud_cortana_suck_definition *)tag_block_get_element_with_size(
        &definition->suck_definitions, low_index, sizeof(s_chud_cortana_suck_definition));
    float blend = 0.5f;
    if (index != 0)
    {
        blend = (distance - high->maximum_distance) / (low->maximum_distance - high->maximum_distance);
        blend = MIN(MAX(blend, 0.0f), 1.0f);
    }
    long count = 24;
    float *high_a = high->near_config;
    float *high_b = high->far_config;
    float *low_a = low->near_config;
    float *low_b = low->far_config;
    float *bounds = &m_noise_bounds.lower;
    long i = 0;
    do
    {
        float high_value = high_b[i] + facing * (high_a[i] - high_b[i]);
        float low_value = low_b[i] + facing * (low_a[i] - low_b[i]);
        bounds[i] = high_value + blend * (low_value - high_value);
        i++;
    } while (i < count);
    if (m_near_config_flags != 0 && m_near_config_flags < (1 << high_index))
    {
        if ((1 << low_index) == m_near_config_flags)
        {
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sound_handles_far[0]);
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sound_handles_far[1]);
            m_sound_handles_far[0] = m_sounds[0];
            m_sound_handles_far[1] = m_sounds[1];
            m_far_config_flags = 1 << low_index;
            m_near_config_flags = 0;
        }
        else
        {
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sound_handles_far[0]);
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sound_handles_far[1]);
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sounds[0]);
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sounds[1]);
            m_near_config_flags = 0;
            m_far_config_flags = 0;
        }
    }
    else if (m_far_config_flags != 0 && m_far_config_flags > (1 << low_index))
    {
        if ((1 << high_index) == m_far_config_flags)
        {
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sounds[0]);
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sounds[1]);
            m_sounds[0] = m_sound_handles_far[0];
            m_sounds[1] = m_sound_handles_far[1];
            m_near_config_flags = 1 << high_index;
            m_far_config_flags = 0;
        }
        else
        {
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sound_handles_far[0]);
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sound_handles_far[1]);
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sounds[0]);
            CHUD_DRAW_LOOPING_SOUND_STOP(m_sounds[1]);
            m_near_config_flags = 0;
            m_far_config_flags = 0;
        }
    }
    if (m_near_config_flags == 0)
    {
        m_sounds[0] = unattached_looping_sound_start(high->near_sound.index, -1, 1.0f);
        m_sounds[1] = unattached_looping_sound_start(high->far_sound.index, -1, 1.0f);
        m_near_config_flags = 1 << high_index;
    }
    if (m_far_config_flags == 0)
    {
        m_sound_handles_far[0] = unattached_looping_sound_start(low->near_sound.index, -1, 1.0f);
        m_sound_handles_far[1] = unattached_looping_sound_start(low->far_sound.index, -1, 1.0f);
        m_far_config_flags = 1 << low_index;
    }
    float scale0 = (1.0f - blend) * facing;
    float scale1 = (1.0f - blend) * (1.0f - facing);
    float scale2 = blend * facing;
    float scale3 = blend * (1.0f - facing);
    CHUD_DRAW_LOOPING_SOUND_SET_SCALE(m_sounds[0], scale0);
    CHUD_DRAW_LOOPING_SOUND_SET_SCALE(m_sounds[1], scale1);
    CHUD_DRAW_LOOPING_SOUND_SET_SCALE(m_sound_handles_far[0], scale2);
    CHUD_DRAW_LOOPING_SOUND_SET_SCALE(m_sound_handles_far[1], scale3);
    m_effect_blend = 0.0f;
    if (m_sounds[0] != -1)
    {
        float amplitude = unattached_looping_sound_get_amplitude(m_sounds[0]);
        m_effect_blend += amplitude * scale0;
    }
    if (m_sounds[1] != -1)
    {
        float amplitude = unattached_looping_sound_get_amplitude(m_sounds[1]);
        m_effect_blend += amplitude * scale1;
    }
    if (m_sound_handles_far[0] != -1)
    {
        float amplitude = unattached_looping_sound_get_amplitude(m_sound_handles_far[0]);
        m_effect_blend += amplitude * scale2;
    }
    if (m_sound_handles_far[1] != -1)
    {
        float amplitude = unattached_looping_sound_get_amplitude(m_sound_handles_far[1]);
        m_effect_blend += amplitude * scale3;
    }
}

static __forceinline void chud_draw_expand_argb_color(const real_argb_color *color, real_vector4d *result)
{
    chud_draw_set_real_vector4d(result, color->red, color->green, color->blue, color->alpha);
}
static __forceinline unsigned long chud_draw_damage_skin_color(const s_chud_globals_definition *table, long skin_index)
{
    unsigned long color = 0;
    skin_index = MIN(MAX(skin_index, 0), table->row_count - 1);
    if (table->row_count > 0)
        color = table->skins[skin_index].chud_skin_colors[23];
    return color;
}
// @address 0x4b4460 chud_render_data_fetch_color_output
extern "C" void chud_render_data_fetch_color_output(long user_index, short color_output_type, s_chud_widget_render_data *render_data, real_vector4d *result)
{
    s_chud_shared_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[user_index].m_shared_data;
    short index = color_output_type;
    s_chud_globals_definition *table = chud_globals;
    s_chud_draw_globals *draw_globals = &g_chud_draw_globals;
    if (index >= k_widget_render_color_output_explicit_count && index < k_widget_render_color_output_count)
    {
        unsigned long color = chud_globals_definition_get_skin_color((const s_chud_globals_definition *)table, draw_globals->user_skin_index, index - 14);
        chud_expand_pixel32(color, result);
    }
    else
    {
        switch (index)
        {
        case _widget_render_color_output_custom0: chud_expand_pixel32(render_data->custom_colors[0], result); break;
        case _widget_render_color_output_custom1: chud_expand_pixel32(render_data->custom_colors[1], result); break;
        case _widget_render_color_output_custom2: chud_expand_pixel32(render_data->custom_colors[2], result); break;
        case _widget_render_color_output_custom3: chud_expand_pixel32(render_data->custom_colors[3], result); break;
        case _widget_render_color_output_animation0: chud_expand_pixel32(0, result); break;
        case _widget_render_color_output_animation1: chud_expand_pixel32(0, result); break;
        case _widget_render_color_output_sb_friendly: chud_expand_pixel32(user->scoreboard_friendly_color, result); break;
        case _widget_render_color_output_sb_enemy: chud_expand_pixel32(user->scoreboard_enemy_color, result); break;
        case _widget_render_color_output_arming_meter: chud_expand_pixel32(user->arming_meter_color, result); break;
        case _widget_render_color_output_metagame_p1: chud_draw_expand_argb_color(&user->player_colors[0], result); break;
        case _widget_render_color_output_metagame_p2: chud_draw_expand_argb_color(&user->player_colors[1], result); break;
        case _widget_render_color_output_metagame_p3: chud_draw_expand_argb_color(&user->player_colors[2], result); break;
        case _widget_render_color_output_metagame_p4: chud_draw_expand_argb_color(&user->player_colors[3], result); break;
        }
    }
    if (user->invincible_theta > 0.0f)
    {
        if (MAX(result->i, MAX(result->j, result->k)) > 0.0f &&
            (render_data->external_inputs[0] == _widget_render_external_input_shield_amount || render_data->external_inputs[0] == _widget_render_external_input_shield_amount_2 || render_data->external_inputs[0] == _widget_render_external_input_shield_amount_3 || render_data->external_inputs[0] == _widget_render_external_input_shield_amount_4))
        {
            real_vector4d color;
            chud_expand_pixel32(chud_draw_damage_skin_color((const s_chud_globals_definition *)chud_globals, draw_globals->user_skin_index), &color);
            result->i = (1.0f - user->invincible_theta) * result->i + user->invincible_theta * color.i;
            result->j = (1.0f - user->invincible_theta) * result->j + user->invincible_theta * color.j;
            result->k = (1.0f - user->invincible_theta) * result->k + user->invincible_theta * color.k;
        }
    }
}


// @address 0x4b2b28 chud_compute_parent_transform
extern "C" unsigned char chud_compute_parent_transform(long user_index, s_chud_draw_widget_data *draw_widget_data, real_matrix4x3 *parent_transform)
{
    bool result = false;
    s_chud_widget_text *parent = draw_widget_data->widget_collection;
    if (parent->base.placement_data.count)
    {
        s_chud_widget_placement_data *placement = (s_chud_widget_placement_data *)parent->base.placement_data.address;
        if (placement)
        {
            real_matrix4x3 basis;
            s_widget_geometry geometry;
            if (chud_compute_anchor_basis(user_index, draw_widget_data, placement->anchor, &basis))
            {
                geometry.x0 = 0.0f;
                geometry.x1 = 0.0f;
                geometry.y0 = 0.0f;
                geometry.y1 = 0.0f;
                geometry.texture_reference = NONE;
                chud_compute_geometry_common(placement, &geometry);
                s_chud_widget_text *widget = draw_widget_data->widget_base;
                draw_widget_data->widget_base = draw_widget_data->widget_collection;
                chud_apply_widget_animation(draw_widget_data, &basis, &geometry, 0);
                draw_widget_data->widget_base = widget;
                chud_geometry_build_transform(&geometry, parent_transform);
                matrix4x3_multiply(&basis, parent_transform, parent_transform);
                result = true;
            }
        }
    }
    return result;
}

#if !defined(_XBOX) || defined(__clang__)
extern "C" bool chud_user_zoomed_with_binoculars(long user_index); // chud.cpp
#endif

// Where the crosshair and reticle anchors sit: the aim point, direction_error below the view's center.
// PC: with Crosshair Position Centered the aim point is the center. The binoculars' frame (no reticle of its own) is
// anchored to the crosshair but was laid out for Halo 3's lowered aim point: following the centered one it rose and
// left the bottom of the screen uncovered (issue #29). While zoomed with the binoculars it stays where Halo 3 draws
// it, at the aim point the lowered crosshair would have: tan(half the vertical view) * crosshair_location.y
// (observer_result_compute_parameters). Reticles and everything else follow the centered aim point.
static __forceinline float chud_anchor_direction_error(s_observer_globals *observer, long user_index, long anchor)
{
#if !defined(_XBOX) || defined(__clang__)
    if (anchor == _chud_widget_anchor_crosshair && port_config_centered_crosshair() &&
        chud_user_zoomed_with_binoculars(user_index))
        return (float)tan(0.5f * observer->observers[user_index].result.vertical_field_of_view) *
            global_game_globals->player_control[0].crosshair_location.y;
#else
    (void)anchor;
#endif
    return observer->observers[user_index].result.magic_crosshair_offset;
}

// @address 0x4b2d58 chud_compute_anchor_basis
extern "C" unsigned char chud_compute_anchor_basis(long user_index, s_chud_draw_widget_data *draw_widget_data, long anchor_type, real_matrix4x3 *basis)
{
    bool result = true;
    bool use_widget_transform = false;
    c_player_view *view = c_player_view::get_global_player_view();
    render_camera *camera = &view->rasterizer_camera;
    render_projection *projection = &view->rasterizer_projection;
    real_vector3d forward = (*global_identity4x3).forward;
    real_vector3d up = (*global_identity4x3).up;
    real_vector3d left = (*global_identity4x3).left;
    s_chud_skin_info *row = &(chud_globals->skins)[chud_get_active_skin_index(user_index)];
    real_point3d anchor_point;
    real_matrix4x3 widget_transform;
    switch (anchor_type)
    {
    case _chud_widget_anchor_top_left:
        anchor_point.x = 0.0f;
        anchor_point.y = 0.0f;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_grenade_human:
    case _chud_widget_anchor_grenade_plasma:
    case _chud_widget_anchor_grenade_brute:
    case _chud_widget_anchor_grenade_fire:
    {
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[draw_widget_data->user_index];
        long index = anchor_type - _chud_widget_anchor_grenade_human;
        if (user->m_shared_data.firebomb_before_spike != 0 && anchor_type == _chud_widget_anchor_grenade_fire)
            index -= 1;
        anchor_point.y = 0.0f;
        anchor_point.z = 0.0f;
        anchor_point.x = row->grenade_anchor_offset * (float)index;
        break;
    }
    case _chud_widget_anchor_top_right:
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.y = 0.0f;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_bottom_right:
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.y = g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_bottom_left:
        anchor_point.x = 0.0f;
        anchor_point.y = g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_weapon_target:
    {
        s_chud_shared_persistent_user_data *update = &c_chud_manager::x_persistent_user_data[draw_widget_data->user_index].m_shared_data;
        if (update->lockable_target_available != 0 && chud_compute_anchor_basis_from_tracker(&update->lockable_target_tracker, basis, true))
        {
            anchor_point = basis->position;
            break;
        }
    }
    case _chud_widget_anchor_crosshair:
    case _chud_widget_anchor_directional_damage:
    {
        s_observer_globals *observer = g_observer_globals;
        rectangle2d *bounds = &camera->window_pixel_bounds;
        real_point2d viewport_point;
        real_point3d project_point;
        project_point.x = 0.0f;
        project_point.y = -chud_anchor_direction_error(observer, draw_widget_data->user_index, anchor_type);
        project_point.z = -1.0f;
        render_camera_view_to_screen(camera, projection, bounds, project_point.n, &viewport_point);
        float x;
        float y;
        if (camera->enlarge_view)
        {
            float width = (float)(camera->window_pixel_bounds.x1 - camera->window_pixel_bounds.x0);
            float height = (float)(camera->window_pixel_bounds.y1 - bounds->y0);
            x = (viewport_point.x - (0.5f - camera->enlarge_center.x / camera->enlarge_size.x * 0.5f) * width) * camera->enlarge_size.x + width * 0.5f;
            y = (viewport_point.y - ((camera->enlarge_center.y / camera->enlarge_size.y + 1.0f) * 0.5f) * height) * camera->enlarge_size.y + height * 0.5f;
        }
        else
        {
            y = viewport_point.y;
            x = viewport_point.x;
        }
        short x0 = camera->window_pixel_bounds.x0;
        short y0 = bounds->y0;
        real_point2d curve_point;
        curve_point.y = y - (float)y0;
        curve_point.x = x - (float)x0;
        c_curved_hud_test curved_test;
        float curved_x;
        float curved_y;
        curved_test.inverse_transform(&curve_point, &curved_x, &curved_y);
        anchor_point.x = curved_x * g_chud_draw_globals.virtual_width;
        anchor_point.y = (1.0f - curved_y) * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    }
    case _chud_widget_anchor_top_center:
        anchor_point.x = g_chud_draw_globals.virtual_width * 0.5f;
        anchor_point.y = 0.0f;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_top_center_savedfilm:
        anchor_point.x = g_chud_draw_globals.saved_film_bar_position.i;
        anchor_point.y = g_chud_draw_globals.saved_film_bar_position.j;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_bottom_center:
        anchor_point.x = g_chud_draw_globals.virtual_width * 0.5f;
        anchor_point.y = g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_parent:
    {
        anchor_point.x = 0.0f;
        anchor_point.y = 0.0f;
        anchor_point.z = 0.0f;
        if (chud_compute_parent_transform(user_index, draw_widget_data, &widget_transform))
            use_widget_transform = 1;
        break;
    }
    case _chud_widget_anchor_center:
        anchor_point.x = g_chud_draw_globals.virtual_width * 0.5f;
        anchor_point.y = g_chud_draw_globals.virtual_height * 0.5f;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_backpack_weapon:
    {
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[draw_widget_data->user_index];
        anchor_point.x = user->m_shared_data.backpack_horizontal_offset;
        anchor_point.y = user->m_shared_data.backpack_and_equipment_vertical_offset;
        anchor_point.z = 0.0f;
        break;
    }
    case _chud_widget_anchor_equipment:
    {
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[draw_widget_data->user_index];
        anchor_point.x = 0.0f;
        anchor_point.y = user->m_shared_data.backpack_and_equipment_vertical_offset;
        anchor_point.z = 0.0f;
        break;
    }
    case _chud_widget_anchor_scoreboard_friendly:
    case _chud_widget_anchor_scoreboard_friendly_score_offset:
    {
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[draw_widget_data->user_index];
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.y = g_chud_draw_globals.virtual_height - user->m_shared_data.scoreboard_player_leading_fraction * row->scoreboard_spacing;
        anchor_point.z = 0.0f;
        if (anchor_type == _chud_widget_anchor_scoreboard_friendly_score_offset)
            anchor_point.x = g_chud_draw_globals.virtual_width - (float)user->m_shared_data.scoreboard_scores_max_width;
        break;
    }
    case _chud_widget_anchor_scoreboard_enemy:
    case _chud_widget_anchor_scoreboard_enemy_score_offset:
    {
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[draw_widget_data->user_index];
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.y = g_chud_draw_globals.virtual_height - (1.0f - user->m_shared_data.scoreboard_player_leading_fraction) * row->scoreboard_spacing;
        anchor_point.z = 0.0f;
        if (anchor_type == _chud_widget_anchor_scoreboard_enemy_score_offset)
            anchor_point.x = g_chud_draw_globals.virtual_width - (float)user->m_shared_data.scoreboard_scores_max_width;
        break;
    }
    case _chud_widget_anchor_messages:
        anchor_point.x = 0.0f;
        anchor_point.y = g_chud_draw_globals.current_curvature_info->message_anchor_vertical_offset * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_state_message_right:
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.y = g_chud_draw_globals.current_curvature_info->state_message_vertical_offset * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_state_message_left:
        anchor_point.x = 0.0f;
        anchor_point.y = g_chud_draw_globals.current_curvature_info->state_message_vertical_offset * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_state_message_bottom_state:
        anchor_point.x = (float)(g_chud_draw_globals.virtual_width * 0.5);
        anchor_point.y = g_chud_draw_globals.current_curvature_info->bottom_state_vertical_offset * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_state_message_bottom_primary:
        anchor_point.x = (float)(g_chud_draw_globals.virtual_width * 0.5);
        anchor_point.y = g_chud_draw_globals.current_curvature_info->bottom_primary_vertical_offset * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_metagame_bar:
    case _chud_widget_anchor_metagame_p1:
    case _chud_widget_anchor_metagame_p2:
    case _chud_widget_anchor_metagame_p3:
    case _chud_widget_anchor_metagame_p4:
    {
        float base_offset = chud_globals->metagame_sb_primary_height;
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[g_chud_draw_globals.user_index];
        long medal_index = user->m_shared_data.player_count;
        float spacing = chud_globals->metagame_sb_other_height;
        if (medal_index < 0)
            medal_index = 0;
        float scaled = (float)medal_index * spacing;
        float offset = 0.0f;
        switch (anchor_type)
        {
        case _chud_widget_anchor_metagame_bar: offset = scaled + base_offset; break;
        case _chud_widget_anchor_metagame_p1: offset = scaled; break;
        case _chud_widget_anchor_metagame_p2: offset = scaled - (double)spacing; break;
        case _chud_widget_anchor_metagame_p3: offset = scaled - spacing * 2.0; break;
        case _chud_widget_anchor_metagame_p4: offset = scaled - spacing * 3.0; break;
        }
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.z = 0.0f;
        anchor_point.y = g_chud_draw_globals.virtual_height - offset;
        break;
    }
    default:
        result = 0;
        break;
    }
    if (result)
    {
        basis->scale = 1.0f;
        basis->forward = forward;
        basis->left = left;
        basis->up = up;
        basis->position = anchor_point;
        if (use_widget_transform)
            matrix4x3_multiply(&widget_transform, basis, basis);
    }
    return result;
}

// @address 0xfd3f0 ?matrix4x3_transform_vector@@YAPATreal_vector3d@@PBUreal_matrix4x3@@PBT1@PAT1@@Z

static __forceinline real_euler_angles2d *chud_draw_view_reference_get(long view_index)
{
    if (view_index != -1)
        return &player_control_globals->output_state[view_index].output.desired_angles;
    return 0;
}

static __forceinline void chud_draw_screen_point_to_virtual(real_point2d *point, short x0, short y0)
{
    point->x -= (float)x0;
    point->y -= (float)y0;
    point->x = (point->x - g_screenspace_offset_x) / g_screenspace_scale_x;
    point->y = (point->y - g_screenspace_offset_y) / g_screenspace_scale_y;
}

// 0x18cb60
extern "C" void chud_point_tracker_prepare_for_draw(c_chud_point_tracker *tracker, float circular_clamp)
{
    if (!tracker->m_active)
        return;
    c_player_view *view = c_player_view::get_global_player_view();
    render_camera *camera = &view->rasterizer_camera;
    render_projection *projection = &view->rasterizer_projection;
    real_euler_angles2d *reference = chud_draw_view_reference_get(view->user_index);
    float camera_x = camera->position.x;
    float camera_y = camera->position.y;
    float camera_z = camera->position.z;
    float dx = tracker->m_position.x - camera_x;
    float dy = tracker->m_position.y - camera_y;
    float dz = tracker->m_position.z - camera_z;
    real_vector3d direction = { dx, dy, dz };
    real_vector3d adjusted;
    const real_vector3d *forward = &camera->forward;
    chud_point_tracker_clamp_target_vector_to_cone(&direction, forward, (const real_euler_angles2d *)reference, 1.3089969f, &adjusted, &tracker->m_behind_camera_yaw_sign);
    matrix4x3_transform_vector(&projection->world_to_view, &adjusted, &direction);
    if (direction.k > camera->z_near)
        direction.k = camera->z_near;
    bool behind = forward->j * dy + forward->k * dz + forward->i * dx < 0.0f;
    tracker->m_behind_camera = behind;
    rectangle2d bounds = camera->window_pixel_bounds;
    real_point2d screen;
    screen.x = screen.y = 0.0f;
    if (circular_clamp > 0.0f)
    {
        short x0 = bounds.x0;
        short y0 = bounds.y0;
        long half_width = (bounds.x1 - x0) / 2;
        long half_height = (bounds.y1 - y0) / 2;
        render_camera_view_to_screen(camera, projection, &bounds, direction.n, &screen);
        float center_y = (float)half_height;
        float center_x = (float)half_width;
        float origin_x = (float)x0;
        float origin_y = (float)y0;
        // match: 0x19c988: without this the fmuls before the origin subtract swaps its operands (fmuls fr0,fr12,fr0 becomes fmuls fr0,fr0,fr12)
        __assume(origin_x == origin_x);
        screen.x -= origin_x;
        screen.y -= origin_y;
        screen.x = (screen.x - g_screenspace_offset_x) / g_screenspace_scale_x;
        screen.y = (screen.y - g_screenspace_offset_y) / g_screenspace_scale_y;
        float offset_x = screen.x - center_x;
        float offset_y = screen.y - center_y;
        float ny = offset_y / center_y;
        float nx = offset_x / center_x;
        float sum_sq = nx * nx + ny * ny;
        float distance = sqrtf(sum_sq);
        if (distance > circular_clamp || tracker->m_behind_camera)
        {
            tracker->m_offscreen_amount = distance - circular_clamp;
            tracker->m_offscreen_amount = tracker->m_offscreen_amount > 0.0001f ? tracker->m_offscreen_amount : 0.0001f;
            screen.x = offset_x;
            screen.y = offset_y;
            if (distance > 0.0f)
            {
                float scale = circular_clamp / distance;
                screen.x *= scale;
                screen.y *= scale;
                float clamped_x = (float)half_width + screen.x;
                float clamped_y = (float)half_height + screen.y;
                // match: 0x19c988: without this the fmuls before the origin subtract swaps its operands (fmuls fr0,fr12,fr0 becomes fmuls fr0,fr0,fr12)
                __assume(clamped_x == clamped_x);
                // match: 0x19c988: without this the same fmuls swaps its operands; without both clamp assumes the clamp result moves from fr31 to fr28
                __assume(clamped_y == clamped_y);
                screen.x = clamped_x;
                screen.y = clamped_y;
            }
            else
            {
                tracker->m_offscreen_amount = 0.0f;
            }
        }
        else
        {
            tracker->m_offscreen_amount = 0.0f;
        }
    }
    else
    {
        if (behind || !render_camera_view_to_screen(camera, projection, &bounds, direction.n, &screen))
            tracker->m_offscreen_amount = 1.0f;
        else
            tracker->m_offscreen_amount = 0.0f;
        chud_draw_screen_point_to_virtual(&screen, bounds.x0, bounds.y0);
    }
    tracker->m_position_screenspace = screen;
    s_chud_draw_globals *draw_globals = &g_chud_draw_globals;
    if (draw_globals->virtual_width > 0.0f && draw_globals->virtual_height > 0.0f)
    {
        c_curved_hud_test curved_test;
        curved_test.inverse_transform(&tracker->m_position_screenspace, &tracker->m_position_virtual.x, &tracker->m_position_virtual.y);
        tracker->m_position_virtual.x = tracker->m_position_virtual.x * draw_globals->virtual_width;
        tracker->m_position_virtual.y = (1.0f - tracker->m_position_virtual.y) * draw_globals->virtual_height;
    }
    else
    {
        tracker->m_position_virtual = screen;
    }
}


static __forceinline float chud_draw_curve_average(const real_point2d *curve, float near_x, float far_x)
{
    return (rasterizer_main_evaluate_curve(curve, near_x) + rasterizer_main_evaluate_curve(curve, far_x)) * 0.5f;
}


// @address 0x258ec k_widescreen_aspect_ratio
static __forceinline float chud_draw_aspect_ratio()
{
#if !defined(_XBOX) || defined(__clang__)
    // PC (port/GAME-CHANGES.md, "Custom resolutions"): the display's (as chud_draw_loading_setup_view's projection)
    return rasterizer_get_aspect_ratio();
#else
    if (rasterizer_get_is_widescreen()->fIsWideScreen != 0)
        return k_widescreen_aspect_ratio;
    return k_observer_default_aspect_ratio;
#endif
}

static const real_vector3d k_chud_draw_projection_up = { 0.0f, 1.0f, 0.0f };

// @address 0x46b308 chud_loading_compute_projection_corners
extern "C" void chud_loading_compute_projection_corners(const s_main_render_camera_curves *curves, real_point3d *bottom_left,
    real_point3d *bottom_right, real_point3d *top_right, real_point3d *top_left)
{
    float angle = chud_draw_curve_average(curves->position_angle, -0.1f, 0.1f);
    float distance = chud_draw_curve_average(curves->position_radius, -0.1f, 0.1f);
    float near_height = rasterizer_main_evaluate_curve(curves->position_height, -0.1f);
    float far_height = rasterizer_main_evaluate_curve(curves->position_height, 0.1f);
    real_point3d eye;
    set_real_point3d(&eye, (float)cos(angle) * distance, (far_height + near_height) * 0.5f, (float)sin(angle) * distance);

    angle = chud_draw_curve_average(curves->direction_angle, -0.1f, 0.1f);
    distance = chud_draw_curve_average(curves->direction_radius, -0.1f, 0.1f);
    near_height = rasterizer_main_evaluate_curve(curves->direction_height, -0.1f);
    far_height = rasterizer_main_evaluate_curve(curves->direction_height, 0.1f);
    real_point3d target;
    set_real_point3d(&target, (float)cos(angle) * distance, (far_height + near_height) * 0.5f, (float)sin(angle) * distance);

    real_vector3d forward;
    vector_from_points3d(&eye, &target, &forward);
    normalize3d(&forward);
    real_vector3d right;
    real_vector3d up_axis = k_chud_draw_projection_up;
    cross_product3d(&forward, &up_axis, &right);
    normalize3d(&right);
    real_vector3d up;
    cross_product3d(&right, &forward, &up);

    float half_height = (float)tan(0.52359879f);
    float aspect_ratio = chud_draw_aspect_ratio();
    float half_width = -(aspect_ratio * half_height);

    real_point3d center;
    point_from_line3d(&eye, &forward, 1.0f, &center);
    real_point3d bottom;
    real_point3d top;
    point_from_line3d(&center, &up, -half_height, &bottom);
    point_from_line3d(&center, &up, half_height, &top);
    point_from_line3d(&bottom, &right, -half_width, bottom_left);
    point_from_line3d(&bottom, &right, half_width, bottom_right);
    point_from_line3d(&top, &right, half_width, top_right);
    point_from_line3d(&top, &right, -half_width, top_left);
}

static __forceinline real_vector4d *chud_draw_loading_vector(real_vector4d *v, float i, float j, float k, float l)
{
    v->i = i; v->j = j; v->k = k; v->l = l;
    return v;
}
static __forceinline void s_chud_loading_vertex_bool(long start, long count, const BOOL *values)
{
    c_rasterizer::get_device()->SetVertexShaderConstantB(start, values, count);
}
static __forceinline void s_chud_loading_vertex_constant(const long &start, long count, const real_vector4d *values)
{
    D3DDevice &device = *c_rasterizer::get_device();
    device.SetVertexShaderConstantF(start, values->n, count);
}
static __forceinline void chud_draw_loading_pixel_constant(long start, long count, const real_vector4d *values)
{
    c_rasterizer::get_device()->SetPixelShaderConstantF(start, (const float *)values, count);
}
static __forceinline void chud_draw_loading_coefficient_constant(D3DDevice *const &first_device, const long &start, long count, const real_vector4d *values)
{
    D3DDevice &device = *c_rasterizer::get_device();
    if (D3DISINTCONST(count) && count == 1)
    {
        first_device->m_Constants.VertexShaderF[(UINT)start].x = values->n[0];
        device.m_Constants.VertexShaderF[(UINT)start].y = values->n[1];
        device.m_Constants.VertexShaderF[(UINT)start].z = values->n[2];
        device.m_Constants.VertexShaderF[(UINT)start].w = values->n[3];
        D3DTagCollection_Set(&first_device->m_Pending, D3DTag_Index(D3DTAG_VERTEXSHADERCONSTANTS), D3DTag_ShaderConstantMask(start, count));
    }
    else
    {
        D3DDevice_SetVertexShaderConstantFN(first_device, start, values->n, count, D3DTag_ShaderConstantMask(start, count));
    }
}
static __forceinline void chud_draw_loading_pixel_bool(long start, long count, const BOOL *values)
{
    c_rasterizer::get_device()->SetPixelShaderConstantB(start, values, count);
}
static inline float chud_draw_loading_profile(const s_chud_loading_screen *screen, long index)
{
    return screen->profile[index];
}
static inline const float *chud_draw_loading_samples(const s_chud_loading_screen *screen, long index)
{
    return screen->samples[index];
}
static __forceinline void chud_draw_loading_inverse_sine(double angle, float *inverse)
{
    *inverse = 1.0f / (float)sin(angle);
}
static __forceinline void chud_draw_loading_blend(long mode)
{
    if (g_rasterizer_alpha_blend_mode != mode)
    {
        g_rasterizer_alpha_blend_mode = mode;
        rasterizer_set_alpha_blend_mode(c_rasterizer::get_device(), mode);
    }
}

enum e_global_shader_type
{
    _global_shader_screen_copy = 0,
    _global_shader_yuv_to_rgb,
    _global_shader_loading_screen,
    _global_shader_loading_screen_lines,
    _global_shader_loading_screen_points,
    _global_shader_loading_screen_composite,
    _global_shader_loading_screen_background,
    _global_shader_pure_copy,
    _global_shader_au2_playlist_rating,
    _global_shader_au2_rank_tray,
    k_number_of_global_shaders
};

// @address 0x468a38 chud_loading_draw_screen
extern "C" void chud_loading_draw_screen(s_chud_loading_screen *loading_screen, float field_of_view, float near_plane, float far_plane,
    float progress, const real_vector3d *position, const real_vector3d *direction)
{
    real_vector4d vertex_samples[65];
    real_vector4d pixel_samples[65];
    chud_draw_loading_setup_view(loading_screen, position, direction);
    D3DDevice_SetRenderState_CullMode(c_rasterizer::get_device(), D3DCULL_NONE);
    if (g_rasterizer_alpha_blend_mode != c_rasterizer::_alpha_blend_additive)
    {
        g_rasterizer_alpha_blend_mode = c_rasterizer::_alpha_blend_additive;
        D3DDevice *device = c_rasterizer::get_device();
        D3DDevice_SetRenderState_AlphaBlendEnable(device, 1);
        D3DDevice_SetRenderState_BlendOp(device, 0);
        D3DDevice_SetRenderState_SrcBlend(device, 1);
        D3DDevice_SetRenderState_DestBlend(device, 1);
    }
    c_rasterizer::set_z_buffer_mode(c_rasterizer::_z_buffer_mode_off);
    real_vector4d pixel_parameters;
    real_vector4d screen_parameters;
    real_vector4d geometry_parameters;
    chud_draw_loading_vector(&pixel_parameters, 1.0f / 64.0f, 1.0f / 32.0f, 0.25f, field_of_view);
    float segment_fraction = 1.0f / 32.0f;
    chud_draw_loading_vector(&screen_parameters, 64.0f, 32.0f, 4.0f, 0.0f);
    chud_draw_loading_pixel_constant(10, 1, &pixel_parameters);
    chud_draw_loading_pixel_constant(11, 1, &screen_parameters);
    c_rasterizer::set_gprs_allocation(c_rasterizer::_gpr_default);
    D3DDevice_SetVertexDeclaration(c_rasterizer::get_device(), loading_screen->declarations[0]);
    chud_draw_set_shaders(_global_shader_loading_screen_lines);
    D3DDevice_SetStreamSource(c_rasterizer::get_device(), 0, loading_screen->buffers[2], 0, 8, 1);
    int strips = 0;
    s_chud_loading_vertex_bool(4, 1, &strips);
    chud_draw_loading_pixel_bool(4, 1, &strips);
    long segment = 0;
    const float *coefficient_data = loading_screen->coefficients;
    const float *angle_data = loading_screen->profile;
    for (; segment < 32; ++segment, ++angle_data, coefficient_data += 12)
    {
        real_vector4d transform;
        real_vector4d dimensions;
        real_vector4d fade;
        const float *profile = angle_data;
        const float *const *profile_reference = &profile;
        const float angle = (float)segment * segment_fraction;
        chud_draw_loading_vector(&transform, angle * 6.2831855f, 0.19634955f, (*profile_reference)[0], (*profile_reference)[32]);
        chud_draw_loading_vector(&dimensions, 4.0f, 0.05000019f, 0.25f, 0.0f);
        s_chud_loading_vertex_constant(8, 1, &transform);
        s_chud_loading_vertex_constant(9, 1, &dimensions);
        chud_draw_loading_vector(&fade, 0.0f, 0.0f, progress, 0.0f);
        chud_draw_loading_pixel_constant(9, 1, &fade);
        const float *coefficient_value = coefficient_data;
        for (long coefficient = 0; coefficient < 6; ++coefficient_value, ++coefficient)
        {
            D3DDevice *coefficient_device = c_rasterizer::get_device();
            real_vector4d values;
            const float *coefficient_input = coefficient_value;
            const float *const *coefficient_reference = &coefficient_input;
            const float &slope = +(*coefficient_reference)[6];
            chud_draw_loading_vector(&values, (*coefficient_reference)[0], slope, 0.0f, 0.0f);
            chud_draw_loading_coefficient_constant(coefficient_device, 11 + coefficient, 1, &values);
        }
        D3DDevice_DrawVertices(c_rasterizer::get_device(), (D3DPRIMITIVETYPE)2, 0, 768);
    }
    D3DDevice_SetVertexDeclaration(c_rasterizer::get_device(), loading_screen->declarations[0]);
    chud_draw_set_shaders(_global_shader_loading_screen_lines);
    D3DDevice_SetStreamSource(c_rasterizer::get_device(), 0, loading_screen->buffers[3], 0, 8, 1);
    int rings = 1;
    s_chud_loading_vertex_bool(4, 1, &rings);
    chud_draw_loading_pixel_bool(4, 1, &rings);
    float heights[5] = {18.0f, 19.0f, 20.0f, 21.0f, 22.0f};
    float widths[5] = {3.1415927f, 2.5132742f, 1.8849556f, 1.2566371f, 0.62831855f};
    float distances[5] = {20.0f, 24.0f, 28.0f, 32.0f, 34.0f};
    float thicknesses[5] = {0.05f, 0.04f, 0.03f, 0.02f, 0.01f};
    for (long ring = 0; ring < 5; ++ring)
    {
        float width = widths[ring];
        double half_width = width * 0.5f;
        float height = heights[ring];
        float thickness = thicknesses[ring];
        float inverse_sine = 0.0f;
        float distance = distances[ring];
        float negative_half_width = width * -0.5f;
        thickness *= 0.4f;
        for (long segment = 0; segment < 48; ++segment)
        {
            real_vector4d transform;
            real_vector4d dimensions;
            chud_draw_loading_inverse_sine(half_width, &inverse_sine);
            const float angle = (float)segment * 0.020833334f;
            chud_draw_loading_vector(&transform, angle * 6.2831855f, 0.1308997f, negative_half_width, width);
            chud_draw_loading_vector(&dimensions, height, distance * inverse_sine, thickness, 0.0f);
            s_chud_loading_vertex_constant(8, 1, &transform);
            s_chud_loading_vertex_constant(9, 1, &dimensions);
            D3DDevice_DrawVertices(c_rasterizer::get_device(), (D3DPRIMITIVETYPE)2, 0, 1242);
        }
    }
    D3DDevice_SetVertexDeclaration(c_rasterizer::get_device(), loading_screen->declarations[1]);
    chud_draw_set_shaders(_global_shader_loading_screen_points);
    D3DDevice_SetStreamSource(c_rasterizer::get_device(), 0, loading_screen->buffers[1], 0, 20, 1);
    D3DDevice_SetRenderState_PointSpriteEnable(c_rasterizer::get_device(), 1);
    D3DDevice_SetTexture(c_rasterizer::get_device(), 0, loading_screen->textures[3], 0x80000000);
    c_rasterizer::set_sampler_filter_mode(0, c_rasterizer::_sampler_filter_bilinear);
    c_rasterizer::set_sampler_address_mode(0, c_rasterizer::_sampler_address_clamp,
        c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
    for (long segment = 0; segment < 32; ++segment)
    {
        const long &sector = +segment;
        real_vector4d transform;
        real_vector4d fade;
        const float angle = (float)segment * segment_fraction;
        chud_draw_loading_vector(&transform, angle * 6.2831855f, 0.19634955f,
            chud_draw_loading_profile(loading_screen, sector), chud_draw_loading_profile(loading_screen, sector + 32));
        chud_draw_loading_vector(&geometry_parameters, 4.0f, 0.05000019f, 0.25f, 0.0f);
        s_chud_loading_vertex_constant(8, 1, &transform);
        s_chud_loading_vertex_constant(9, 1, &geometry_parameters);
        chud_draw_loading_vector(&fade, 0.0f, 0.0f, progress, g_main_render_loading_globals.last_elapsed);
        s_chud_loading_vertex_constant(11, 1, &fade);
        const float *current = chud_draw_loading_samples(loading_screen, sector);
        const float *next;
        if (segment == 31)
            next = chud_draw_loading_samples(loading_screen, 0);
        else
            next = (loading_screen->samples + sector + 1)[0];
        for (long point = 0; point < 65; ++point)
            chud_draw_loading_vector(&vertex_samples[point], point == 64 ? *next : current[point], 0.0f, 0.0f, 0.0f);
        c_rasterizer::set_vertex_shader_constant(15, 65, vertex_samples);
        int alternate = 0;
        s_chud_loading_vertex_bool(4, 1, &alternate);
        chud_draw_loading_pixel_bool(4, 1, &alternate);
        D3DDevice_DrawVertices(c_rasterizer::get_device(), (D3DPRIMITIVETYPE)1, 0, 8192);
        alternate = 1;
        s_chud_loading_vertex_bool(4, 1, &alternate);
        chud_draw_loading_pixel_bool(4, 1, &alternate);
        D3DDevice_DrawVertices(c_rasterizer::get_device(), (D3DPRIMITIVETYPE)1, 0, 8192);
    }
    D3DDevice_SetRenderState_PointSpriteEnable(c_rasterizer::get_device(), 0);
    c_rasterizer::set_gprs_allocation(c_rasterizer::_gpr_max_to_pixel_shader);
    D3DDevice_SetVertexDeclaration(c_rasterizer::get_device(), loading_screen->declarations[0]);
    chud_draw_set_shaders(_global_shader_loading_screen);
    D3DDevice_SetStreamSource(c_rasterizer::get_device(), 0, loading_screen->buffers[0], 0, 8, 1);
    D3DDevice_SetTexture(c_rasterizer::get_device(), 0, loading_screen->textures[0], 0x80000000);
    c_rasterizer::set_sampler_filter_mode(0, c_rasterizer::_sampler_filter_point);
    c_rasterizer::set_sampler_address_mode(0, c_rasterizer::_sampler_address_wrap, c_rasterizer::_sampler_address_wrap, c_rasterizer::_sampler_address_wrap);
    D3DDevice_SetTexture(c_rasterizer::get_device(), 1, loading_screen->textures[1], 0x40000000);
    c_rasterizer::set_sampler_filter_mode(1, c_rasterizer::_sampler_filter_point);
    c_rasterizer::set_sampler_address_mode(1, c_rasterizer::_sampler_address_border,
        c_rasterizer::_sampler_address_border, c_rasterizer::_sampler_address_border);
    D3DDevice_SetTexture(c_rasterizer::get_device(), 2, loading_screen->textures[2], 0x20000000);
    c_rasterizer::set_sampler_filter_mode(2, c_rasterizer::_sampler_filter_bilinear);
    c_rasterizer::set_sampler_address_mode(2, c_rasterizer::_sampler_address_clamp,
        c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
    D3DDevice_SetTexture(c_rasterizer::get_device(), 3, loading_screen->detail_texture, 0x10000000);
    c_rasterizer::set_sampler_filter_mode(3, c_rasterizer::_sampler_filter_point);
    c_rasterizer::set_sampler_address_mode(3, c_rasterizer::_sampler_address_border,
        c_rasterizer::_sampler_address_border, c_rasterizer::_sampler_address_border);
    float scroll = 4.94686f;
    if (!main_render_test_loading_buttons())
        scroll = 0.0f;
    float scroll_step = scroll * segment_fraction;
    for (long segment = 0; segment < 32; ++segment)
    {
        const long &sector = +segment;
        float fraction = (float)segment * segment_fraction;
        const float *current = chud_draw_loading_samples(loading_screen, sector);
        const float *next;
        if (segment == 31)
            next = chud_draw_loading_samples(loading_screen, 0);
        else
            next = (loading_screen->samples + sector + 1)[0];
        for (long point = 0; point < 65; ++point)
            chud_draw_loading_vector(&pixel_samples[point], point == 64 ? *next : current[point], 0.0f, 0.0f, 0.0f);
        c_rasterizer::set_pixel_shader_constant(15, 65, pixel_samples);
        real_vector4d transform;
        real_vector4d dimensions;
        real_vector4d texture;
        real_vector4d fade;
        chud_draw_loading_vector(&transform, fraction * 6.2831855f, 0.19634955f,
            chud_draw_loading_profile(loading_screen, sector), chud_draw_loading_profile(loading_screen, sector + 32));
        chud_draw_loading_vector(&dimensions, 4.0f, 0.05000019f, 0.25f, 0.0f);
        chud_draw_loading_vector(&texture, fraction * scroll - 0.4830918f, scroll_step, 0.0f, 0.0f);
        s_chud_loading_vertex_constant(8, 1, &transform);
        s_chud_loading_vertex_constant(9, 1, &dimensions);
        s_chud_loading_vertex_constant(11, 1, &texture);
        chud_draw_loading_vector(&fade, 0.0f, 0.0f, progress, g_main_render_loading_globals.last_elapsed);
        chud_draw_loading_pixel_constant(9, 1, &fade);
        D3DDevice_DrawVertices(c_rasterizer::get_device(), (D3DPRIMITIVETYPE)13, 0, 9988);
    }
    float emblem_scale = rasterizer_get_is_widescreen()->fIsWideScreen ? 2.0f : 1.5f;
    real_point2d emblem_anchor, emblem_position;
    set_real_point2d(&emblem_anchor, 1.0f, 0.0f);
    set_real_point2d(&emblem_position, 0.85f, -0.55f);
    real_vector4d emblem_color;
    chud_draw_loading_vector(&emblem_color, near_plane, near_plane, near_plane, 1.0f);
    c_rasterizer::set_pixel_shader_constant(11, 1, &emblem_color);
    emblem_draw_screen_quad(loading_screen, &emblem_position, &emblem_anchor, loading_screen->emblems[1], emblem_scale * 2.0f);
    s_chud_loading_screen *emblem_screen = loading_screen;
    s_chud_loading_screen *const *emblem_screen_reference = &emblem_screen;
    real_point2d second_position, second_anchor;
    set_real_point2d(&second_position, 0.85f, -0.85f);
    set_real_point2d(&second_anchor, 1.0f, 0.0f);
    emblem_draw_screen_quad(loading_screen, &second_position, &second_anchor, (*emblem_screen_reference)->emblems[0], emblem_scale);
    c_rasterizer::resolve_surface(c_rasterizer::_surface_albedo, 0, 0, 0, 0);
    c_rasterizer::set_render_target(0, c_rasterizer::_surface_display);
    c_rasterizer::set_aliased_surface_as_texture(0, c_rasterizer::_surface_albedo);
    c_rasterizer::set_sampler_filter_mode(0, c_rasterizer::_sampler_filter_bilinear);
    c_rasterizer::set_sampler_address_mode(0, c_rasterizer::_sampler_address_clamp,
        c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
    D3DDevice_SetTexture(c_rasterizer::get_device(), 1, 0, 0x40000000);
    D3DDevice_SetTexture(c_rasterizer::get_device(), 2, 0, 0x20000000);
    chud_draw_set_shaders(_global_shader_loading_screen_composite);
    real_vector4d composite_color;
    chud_draw_loading_vector(&composite_color, 0.5875f, 0.65f, 0.8333333f, 1.0f);
    c_rasterizer::set_pixel_shader_constant(11, 1, &composite_color);
    chud_draw_loading_blend(c_rasterizer::_alpha_blend_opaque);
    D3DDevice_SetRenderState_CullMode(c_rasterizer::get_device(), D3DCULL_NONE);
    D3DDevice_SetVertexDeclaration(c_rasterizer::get_device(),
        rasterizer_get_vertex_declaration(_vertex_type_screen, _transfer_vertex_none, _entry_point_default));
    rasterizer_vertex_screen quad[4];
    quad[0].x = -1.0f; quad[0].y = -1.0f;
    quad[1].x = 1.0f; quad[1].y = -1.0f;
    quad[2].x = 1.0f; quad[2].y = 1.0f;
    quad[3].x = -1.0f; quad[3].y = 1.0f;
    quad[0].u = 0.0f; quad[0].v = 1.0f;
    quad[1].u = 1.0f; quad[1].v = 1.0f;
    quad[2].u = 1.0f; quad[2].v = 0.0f;
    quad[3].u = 0.0f; quad[3].v = 0.0f;
    int composite = 1;
    int projected = 0;
    chud_draw_loading_pixel_bool(4, 1, &composite);
    chud_draw_loading_pixel_bool(5, 1, &projected);
    rasterizer_draw_quads(quad, 1);
    if (!(far_plane <= 0.0f))
    {
        c_rasterizer::set_render_target(0, c_rasterizer::_surface_cortana_effect);
        c_rasterizer::set_aliased_surface_as_texture(0, c_rasterizer::_surface_cortana_effect);
        c_rasterizer::set_sampler_filter_mode(0, c_rasterizer::_sampler_filter_point);
        c_rasterizer::set_sampler_address_mode(0, c_rasterizer::_sampler_address_clamp,
            c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
        D3DDevice_SetTexture(c_rasterizer::get_device(), 1, 0, 0x40000000);
        D3DDevice_SetTexture(c_rasterizer::get_device(), 2, 0, 0x20000000);
        D3DDevice_SetVertexDeclaration(c_rasterizer::get_device(), loading_screen->declarations[2]);
        chud_draw_set_shaders(_global_shader_loading_screen_background);
        real_vector4d overlay_color;
        chud_draw_loading_vector(&overlay_color, far_plane, 0.45f, 0.8333333f, 1.0f);
        c_rasterizer::set_pixel_shader_constant(11, 1, &overlay_color);
        chud_draw_loading_blend(c_rasterizer::_alpha_blend_additive);
        D3DDevice_SetRenderState_CullMode(c_rasterizer::get_device(), D3DCULL_NONE);
        s_chud_loading_vertex overlay[4];
        chud_loading_compute_projection_corners(
            &g_main_render_loading_globals.camera_curves, &overlay[0].position, &overlay[1].position, &overlay[2].position, &overlay[3].position);
        set_real_point2d(&overlay[0].texcoord, 0.0f, 1.0f);
        set_real_point2d(&overlay[1].texcoord, 1.0f, 1.0f);
        set_real_point2d(&overlay[2].texcoord, 1.0f, 0.0f);
        set_real_point2d(&overlay[3].texcoord, 0.0f, 0.0f);
        int composite = 1;
        int projected = 1;
        chud_draw_loading_pixel_bool(4, 1, &composite);
        chud_draw_loading_pixel_bool(5, 1, &projected);
        D3DDevice_DrawVerticesUP(c_rasterizer::get_device(), (D3DPRIMITIVETYPE)13, 4, overlay, sizeof(overlay[0]));
    }
    c_rasterizer::set_render_target(0, c_rasterizer::_surface_display);
}

static __forceinline s_chud_widget_text *chud_draw_get_widget_by_index(
    s_chud_widget_collection *group, long widget_index, unsigned char &is_text_widget)
{
    s_chud_widget_text *result;
    if (widget_index < group->bitmap_widget_count)
    {
        result = (s_chud_widget_text *)&group->bitmap_widgets[widget_index];
        is_text_widget = 0;
    }
    else
    {
        result = &group->text_widgets[widget_index - group->bitmap_widget_count];
        is_text_widget = 1;
    }
    return result;
}

// @address 0x17a9f0 chud_draw_widget
extern "C" void chud_draw_widget(long user_index, s_chud_runtime_widget_datum *widget, long chud_definition_index, bool is_draw_turbulence)
{
    s_chud_draw_widget_data draw;
    draw.user_index = user_index;
    draw.widget = widget;
    draw.widget_definition = tag_get('chdt', chud_definition_index);
    s_chud_widget_collection *group = (s_chud_widget_collection *)tag_block_get_element_with_size(
        (const s_tag_block *)draw.widget_definition, widget->collection_index, sizeof(s_chud_widget_collection));
    draw.widget_collection = (s_chud_widget_text *)group;
    unsigned char text_widget;
    draw.widget_base = chud_draw_get_widget_by_index(group, widget->widget_index, text_widget);
    long can_draw = 1;
    if (game_is_playback() && group->scripting_class == _chud_scripting_class_crosshair)
        can_draw = game_playback_should_display_crosshair(user_index);
    if ((unsigned char)can_draw)
    {
        if (!text_widget)
        {
            chud_draw_bitmap_widget(user_index, &draw, is_draw_turbulence);
            return;
        }
        chud_draw_text_widget(user_index, &draw, is_draw_turbulence);
    }
}

// @address 0x4b75d0 ?generate_damage_flash_texture@c_chud_directional_damage@@QAA_NJ@Z
bool c_chud_directional_damage::generate_damage_flash_texture(long user_index)
{
    bool result = false;
    if (something_to_draw(user_index) && g_render_enable_screen_flashes)
    {
        s_widget_geometry geometry;
        geometry.texture_reference = -1;
        g_rasterizer_device->SetRenderState(D3DRS_COLORWRITEENABLE, 15);
        s_chud_render_data render_data;
        chud_build_custom_render_data(&render_data, _chud_shader_type_directional_damage);
        real_matrix4x3 basis;
        chud_compute_anchor_basis(user_index, 0, _chud_widget_anchor_top_left, &basis);
        real_rectangle2d bounds;
        set_real_rectangle2d(&bounds, -200.0f, g_chud_draw_globals.virtual_width + 200.0f,
            -200.0f, g_chud_draw_globals.virtual_height + 200.0f);
        chud_widget_build_quads_from_bounds(&bounds, &bounds, &bounds, &geometry, 1.0f, 1.0f, false);
        chud_draw_compute_geometry_common_internal(&geometry, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f);
        set_real_point3d(&geometry.widget_origin, 0.0f, 0.0f, 0.0f);
        geometry.texture_reference = -1;
        for (long index = 0; index < 4; ++index)
        {
            s_instance *damage = &m_instances[index];
            real_vector4d color;
            real_vector4d position;
            if (damage->end_time > game_time_globals->time)
            {
                c_curved_hud_test curved_test;
                chud_point_tracker_prepare_for_draw(&damage->point_tracker, 1.25f);
                real_point2d point = damage->point_tracker.m_position_screenspace;
                float x;
                float y;
                curved_test.inverse_transform(&point, &x, &y);
                color.i = damage->color.red;
                color.j = damage->color.green;
                color.k = damage->color.blue;
                color.l = damage->inner_scale * damage->fade_alpha * damage->color.alpha;
                position.i = x * g_chud_draw_globals.virtual_width;
                position.j = (float)((1.0 - y) * g_chud_draw_globals.virtual_height);
                position.k = damage->size * g_chud_draw_globals.virtual_width;
                position.l = damage->outer_scale * damage->fade_alpha * damage->color.alpha;
            }
            else
            {
                color.i = 0.0f;
                color.j = 0.0f;
                color.k = 0.0f;
                color.l = 0.0f;
                position.i = 0.0f;
                position.j = 0.0f;
                position.k = 0.0f;
                position.l = 0.0f;
            }
            g_rasterizer_device->SetPixelShaderConstantF(34 + index * 2, (const float *)&color, 1);
            g_rasterizer_device->SetPixelShaderConstantF(35 + index * 2, (const float *)&position, 1);
        }
        real_vector4d screen;
        screen.i = g_chud_draw_globals.virtual_width * 0.5f;
        screen.j = g_chud_draw_globals.virtual_height * 0.5f;
        screen.k = g_chud_draw_globals.virtual_width * 0.3f;
        screen.l = g_chud_draw_globals.virtual_height * 0.3f;
        g_rasterizer_device->SetPixelShaderConstantF(42, (const float *)&screen, 1);
        if (chud_apply_render_data(&render_data, false))
        {
            chud_draw_widget_geometry(&geometry, &basis, false, false);
            result = true;
        }
    }
    return result;
}


extern "C" {


// @address 0x1318 k_two_string_format
}

static __forceinline unsigned long chud_draw_navpoint_text_length(const wchar_t *text, long maximum)
{
    unsigned long length = 0;
    while (length < maximum && text[length])
        ++length;
    return length;
}

__forceinline void c_chud_point_tracker::prepare_for_draw(float circular_clamp)
{
    chud_point_tracker_prepare_for_draw(this, circular_clamp);
}

// @address 0x19c458 chud_navpoint_manager_draw
extern "C" void chud_navpoint_manager_draw(c_chud_navpoint_manager *manager, long user_index)
{
    s_chud_skin_info *definition = &(chud_globals->skins)[chud_get_active_skin_index(user_index)];
    if (definition->navpoints_reference.index != NONE)
    {
        for (long index = 0; index < 20; ++index)
        {
            const bool &valid = manager->m_managed_navpoints[index].valid;
            c_chud_navpoint_manager::s_managed_navpoint *navpoint = &manager->m_managed_navpoints[index];
            if (valid)
            {
                bool show_arrow = (navpoint->flags & FLAG(_chud_navpoint_draw_offscreen_bit)) != 0;
                if (navpoint->flash_type != -1 && player_mapping_globals->active_output_user_count == 1)
                    show_arrow = true;
                c_curved_hud_test curved_test;
                navpoint->point_tracker.update(&navpoint->position_worldspace, true);
                if (show_arrow)
                    navpoint->point_tracker.prepare_for_draw(0.8f);
                else
                    navpoint->point_tracker.prepare_for_draw(0.0f);
                float offscreen_amount = navpoint->point_tracker.get_offscreen_amount();
                bool selected = index == manager->named_player_managed_navpoint_index;
                bool show_distance = (float)index == manager->distanced_managed_navpoint_index;
                s_widget_geometry geometry;
                geometry.texture_reference = NONE;
                s_chud_render_data render_data;
                chud_build_custom_render_data(&render_data, _chud_shader_type_navpoints);
                real_matrix4x3 basis;
                chud_compute_anchor_basis_from_tracker(&navpoint->point_tracker, &basis, true);
                float vertical_offset = 0.0f;
                float scale = navpoint->scale;
                if (navpoint->arrow_type != NONE && (offscreen_amount == 0.0f || show_arrow))
                {
                    vertical_offset -= chud_build_geometry_from_navpoint(user_index, 1, navpoint->arrow_type, vertical_offset, scale, &geometry);
                    chud_expand_pixel32(c_chud_navpoint_manager::get_managed_navpoint_arrow_color(navpoint), &render_data.chud_color_outputs[0]);
                    render_data.chud_scalar_output_ef.l = navpoint->alpha * navpoint->fade_alpha;
                    if (chud_apply_render_data(&render_data, false))
                        chud_draw_widget_geometry(&geometry, &basis, false, false);
                }
                if (offscreen_amount == 0.0f)
                {
                    if (show_distance)
                    {
                        wchar_t text[128];
                        usnzprintf(text, 128, L"%s", manager->m_distanced_text);
                        real_rectangle2d clip;
                        set_real_rectangle2d(&clip, 0.0f, (manager->m_distanced_text_width + 1.0f) * manager->distanced_theta, 0.0f, 1000.0f);
                        if (chud_build_text_geometry(&geometry, text, _full_screen_hud_message_font, false, 1.0f, &clip))
                        {
                            geometry.x1 = manager->m_distanced_text_width * manager->distanced_theta;
                            float offset = 14.0f * scale;
                            float rotation = 0.0f;
                            float text_scale = 0.75f;
                            chud_draw_compute_geometry_common_internal(&geometry, 0.0f, 1.0f, offset, rotation, scale * text_scale, scale * text_scale);
                            chud_expand_pixel32(c_chud_navpoint_manager::get_managed_navpoint_text_color(navpoint), &render_data.chud_color_outputs[0]);
                            render_data.chud_scalar_output_ef.l = navpoint->alpha * navpoint->fade_alpha;
                            if (chud_apply_render_data(&render_data, false))
                                chud_draw_widget_geometry(&geometry, &basis, false, false);
                        }
                    }
                    if (chud_draw_navpoint_text_length(navpoint->text, 4) > 0 || selected)
                    {
                        wchar_t text[128];
                        real_rectangle2d clip;
                        if (selected)
                        {
                            usnzprintf(text, 128, k_two_string_format, manager->named_player_name, navpoint->text);
                            set_real_rectangle2d(&clip, (1.0f - manager->name_theta) * manager->named_player_name_width, 1000.0f, 0.0f, 1000.0f);
                        }
                        if (chud_build_text_geometry(&geometry, selected ? text : navpoint->text, _full_screen_hud_message_font,
                                false, 1.0f, selected ? &clip : 0))
                        {
                            if (selected)
                                geometry.x0 = (1.0f - manager->name_theta) * manager->named_player_name_width;
                            chud_draw_compute_geometry_common_internal(&geometry, 0.5f, 1.0f, 0.0f, vertical_offset, scale, scale);
                            chud_expand_pixel32(c_chud_navpoint_manager::get_managed_navpoint_text_color(navpoint), &render_data.chud_color_outputs[0]);
                            vertical_offset -= (geometry.y1 - geometry.y0) * scale;
                            render_data.chud_scalar_output_ef.l = navpoint->alpha * navpoint->fade_alpha;
                            if (chud_apply_render_data(&render_data, false))
                                chud_draw_widget_geometry(&geometry, &basis, false, false);
                        }
                    }
                    if (navpoint->icon_type != NONE)
                    {
                        vertical_offset -= chud_build_geometry_from_navpoint(user_index, 0, navpoint->icon_type, vertical_offset, scale, &geometry);
                        chud_expand_pixel32(c_chud_navpoint_manager::get_managed_navpoint_text_color(navpoint), &render_data.chud_color_outputs[0]);
                        render_data.chud_scalar_output_ef.l = navpoint->alpha * navpoint->fade_alpha;
                        if (chud_apply_render_data(&render_data, false))
                            chud_draw_widget_geometry(&geometry, &basis, false, false);
                    }
                }
            }
        }
    }
}


static __forceinline unsigned char chud_draw_directional_anchor(long user_index, s_chud_draw_widget_data *draw, long anchor, real_matrix4x3 *basis)
{
    bool result = true;
    bool use_widget_transform = false;
    c_player_view *view = c_player_view::get_global_player_view();
    render_camera *camera = &view->rasterizer_camera;
    render_projection *projection = &view->rasterizer_projection;
    real_vector3d forward = global_identity4x3->forward;
    real_vector3d up = global_identity4x3->up;
    real_vector3d left = global_identity4x3->left;
    s_chud_skin_info *row = &(chud_globals->skins)[chud_get_active_skin_index(user_index)];
    real_point3d anchor_point;
    real_matrix4x3 widget_transform;
    switch (anchor)
    {
    case _chud_widget_anchor_top_left:
        anchor_point.x = 0.0f;
        anchor_point.y = 0.0f;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_grenade_human:
    case _chud_widget_anchor_grenade_plasma:
    case _chud_widget_anchor_grenade_brute:
    case _chud_widget_anchor_grenade_fire:
    {
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[draw->user_index];
        long index = anchor - _chud_widget_anchor_grenade_human;
        if (user->m_shared_data.firebomb_before_spike != 0 && anchor == _chud_widget_anchor_grenade_fire)
            index -= 1;
        anchor_point.y = 0.0f;
        anchor_point.z = 0.0f;
        anchor_point.x = row->grenade_anchor_offset * (float)index;
        break;
    }
    case _chud_widget_anchor_top_right:
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.y = 0.0f;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_bottom_right:
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.y = g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_bottom_left:
        anchor_point.x = 0.0f;
        anchor_point.y = g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_weapon_target:
    {
        s_chud_shared_persistent_user_data *update = &c_chud_manager::x_persistent_user_data[draw->user_index].m_shared_data;
        if (update->lockable_target_available != 0 && chud_compute_anchor_basis_from_tracker(&update->lockable_target_tracker, basis, true))
        {
            anchor_point = basis->position;
            break;
        }
    }
    case _chud_widget_anchor_crosshair:
    case _chud_widget_anchor_directional_damage:
    {
        s_observer_globals *observer = g_observer_globals;
        rectangle2d *bounds = &camera->window_pixel_bounds;
        real_point2d viewport_point;
        real_point3d project_point;
        project_point.x = 0.0f;
        project_point.y = -chud_anchor_direction_error(observer, draw->user_index, anchor);
        project_point.z = -1.0f;
        render_camera_view_to_screen(camera, projection, bounds, project_point.n, &viewport_point);
        float x;
        float y;
        if (camera->enlarge_view)
        {
            float width = (float)(camera->window_pixel_bounds.x1 - camera->window_pixel_bounds.x0);
            float height = (float)(camera->window_pixel_bounds.y1 - bounds->y0);
            x = (viewport_point.x - (0.5f - camera->enlarge_center.x / camera->enlarge_size.x * 0.5f) * width) * camera->enlarge_size.x + width * 0.5f;
            y = (viewport_point.y - ((camera->enlarge_center.y / camera->enlarge_size.y + 1.0f) * 0.5f) * height) * camera->enlarge_size.y + height * 0.5f;
        }
        else
        {
            y = viewport_point.y;
            x = viewport_point.x;
        }
        short x0 = camera->window_pixel_bounds.x0;
        // match: 0x19da38: a plain long swaps r16/r17 (the -1 stored to 700(r1) moves to r16, the lwz 0(r13) to r17)
        const long &y0 = (unsigned short)bounds->y0;
        real_point2d curve_point;
        curve_point.y = y - (float)(short)y0;
        curve_point.x = x - (float)x0;
        c_curved_hud_test curved_test;
        float curved_x;
        float curved_y;
        curved_test.inverse_transform(&curve_point, &curved_x, &curved_y);
        anchor_point.x = curved_x * g_chud_draw_globals.virtual_width;
        anchor_point.y = (1.0f - curved_y) * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    }
    case _chud_widget_anchor_top_center:
        anchor_point.x = g_chud_draw_globals.virtual_width * 0.5f;
        anchor_point.y = 0.0f;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_top_center_savedfilm:
        anchor_point.x = g_chud_draw_globals.saved_film_bar_position.i;
        anchor_point.y = g_chud_draw_globals.saved_film_bar_position.j;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_bottom_center:
        anchor_point.x = g_chud_draw_globals.virtual_width * 0.5f;
        anchor_point.y = g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_parent:
    {
        anchor_point.x = 0.0f;
        anchor_point.y = 0.0f;
        anchor_point.z = 0.0f;
        if (chud_compute_parent_transform(user_index, draw, &widget_transform))
            use_widget_transform = 1;
        break;
    }
    case _chud_widget_anchor_center:
        anchor_point.x = g_chud_draw_globals.virtual_width * 0.5f;
        anchor_point.y = g_chud_draw_globals.virtual_height * 0.5f;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_backpack_weapon:
    {
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[draw->user_index];
        anchor_point.x = user->m_shared_data.backpack_horizontal_offset;
        anchor_point.y = user->m_shared_data.backpack_and_equipment_vertical_offset;
        anchor_point.z = 0.0f;
        break;
    }
    case _chud_widget_anchor_equipment:
    {
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[draw->user_index];
        anchor_point.x = 0.0f;
        anchor_point.y = user->m_shared_data.backpack_and_equipment_vertical_offset;
        anchor_point.z = 0.0f;
        break;
    }
    case _chud_widget_anchor_scoreboard_friendly:
    case _chud_widget_anchor_scoreboard_friendly_score_offset:
    {
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[draw->user_index];
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.y = g_chud_draw_globals.virtual_height - user->m_shared_data.scoreboard_player_leading_fraction * row->scoreboard_spacing;
        anchor_point.z = 0.0f;
        if (anchor == _chud_widget_anchor_scoreboard_friendly_score_offset)
            anchor_point.x = g_chud_draw_globals.virtual_width - (float)user->m_shared_data.scoreboard_scores_max_width;
        break;
    }
    case _chud_widget_anchor_scoreboard_enemy:
    case _chud_widget_anchor_scoreboard_enemy_score_offset:
    {
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[draw->user_index];
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.y = g_chud_draw_globals.virtual_height - (1.0f - user->m_shared_data.scoreboard_player_leading_fraction) * row->scoreboard_spacing;
        anchor_point.z = 0.0f;
        if (anchor == _chud_widget_anchor_scoreboard_enemy_score_offset)
            anchor_point.x = g_chud_draw_globals.virtual_width - (float)user->m_shared_data.scoreboard_scores_max_width;
        break;
    }
    case _chud_widget_anchor_messages:
        anchor_point.x = 0.0f;
        anchor_point.y = g_chud_draw_globals.current_curvature_info->message_anchor_vertical_offset * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_state_message_right:
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.y = g_chud_draw_globals.current_curvature_info->state_message_vertical_offset * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_state_message_left:
        anchor_point.x = 0.0f;
        anchor_point.y = g_chud_draw_globals.current_curvature_info->state_message_vertical_offset * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_state_message_bottom_state:
        anchor_point.x = (float)(g_chud_draw_globals.virtual_width * 0.5);
        anchor_point.y = g_chud_draw_globals.current_curvature_info->bottom_state_vertical_offset * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_state_message_bottom_primary:
        anchor_point.x = (float)(g_chud_draw_globals.virtual_width * 0.5);
        anchor_point.y = g_chud_draw_globals.current_curvature_info->bottom_primary_vertical_offset * g_chud_draw_globals.virtual_height;
        anchor_point.z = 0.0f;
        break;
    case _chud_widget_anchor_metagame_bar:
    case _chud_widget_anchor_metagame_p1:
    case _chud_widget_anchor_metagame_p2:
    case _chud_widget_anchor_metagame_p3:
    case _chud_widget_anchor_metagame_p4:
    {
        float base_offset = chud_globals->metagame_sb_primary_height;
        c_chud_persistent_user_data *user = &c_chud_manager::x_persistent_user_data[g_chud_draw_globals.user_index];
        long medal_index = user->m_shared_data.player_count;
        float spacing = chud_globals->metagame_sb_other_height;
        if (medal_index < 0)
            medal_index = 0;
        float scaled = (float)medal_index * spacing;
        float offset = 0.0f;
        switch (anchor)
        {
        case _chud_widget_anchor_metagame_bar: offset = scaled + base_offset; break;
        case _chud_widget_anchor_metagame_p1: offset = scaled; break;
        case _chud_widget_anchor_metagame_p2: offset = scaled - (double)spacing; break;
        case _chud_widget_anchor_metagame_p3: offset = scaled - spacing * 2.0; break;
        case _chud_widget_anchor_metagame_p4: offset = scaled - spacing * 3.0; break;
        }
        anchor_point.x = g_chud_draw_globals.virtual_width;
        anchor_point.z = 0.0f;
        anchor_point.y = g_chud_draw_globals.virtual_height - offset;
        break;
    }
    default:
        result = 0;
        break;
    }
    if (result)
    {
        basis->scale = 1.0f;
        basis->forward = forward;
        basis->left = left;
        basis->up = up;
        basis->position = anchor_point;
        if (use_widget_transform)
            matrix4x3_multiply(&widget_transform, basis, basis);
    }
    return result;
}


static __forceinline void chud_draw_expand_pixel32(unsigned long pixel, real_vector4d *color)
{
    const float scale = 0.003921569f;

    color->i = (float)((pixel >> 16) & 0xff) * scale;
    color->j = (float)((pixel >> 8) & 0xff) * scale;
    color->k = (float)(pixel & 0xff) * scale;
    color->l = (float)(pixel >> 24) * scale;
}

static __forceinline bool chud_draw_get_medal_sequence_index(long user_index, long medal, long *sequence_index)
{
    s_chud_skin_info *definition = chud_draw_get_medal_skin(user_index);
    bool result = false;
    const unsigned long &medal_bitmap = definition->medals_bitmap_reference.index;
    if ((long)medal_bitmap != NONE)
    {
        for (long index = 0; index < definition->medal_names.count; index++)
        {
            if (static_cast<long *>(definition->medal_names.address)[index] == medal)
            {
                *sequence_index = index;
                result = true;
                break;
            }
        }
    }
    return result;
}

// @address 0x19d0a8 ?draw@c_chud_messaging_manager@@QAAXJ@Z
void c_chud_messaging_manager::draw(long user_index)
{
    s_chud_skin_info *definition = chud_draw_get_medal_skin(user_index);

    s_widget_geometry message_geometry;
    message_geometry.texture_reference = NONE;
    for (long message_index = 0; message_index < 5; message_index++)
    {
        s_normal_message *message = &m_normal_messages[message_index];
        if (message->valid && message->precached &&
            chud_build_text_geometry(&message_geometry, message->text, _full_screen_hud_message_font, true, message->flash + 1.0f, 0))
        {
            float offset_scale = g_chud_draw_globals.current_curvature_info->message_height;
            float height_scale = g_chud_draw_globals.current_curvature_info->message_scale;
            real_matrix4x3 basis;
            chud_draw_directional_anchor(user_index, 0, _chud_widget_anchor_messages, &basis);
            s_chud_render_data render_data;
            chud_build_custom_render_data(&render_data, _chud_shader_type_text_simple);
            chud_expand_pixel32(chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_highlight), &render_data.chud_color_outputs[0]);
            chud_expand_pixel32(
                chud_globals_definition_get_skin_color(chud_globals, g_chud_draw_globals.user_skin_index, message->context + 19),
                &render_data.chud_color_outputs[1]);
            render_data.chud_scalar_output_abcd.j = message->flash;
            render_data.chud_scalar_output_ef.l *= message->alpha;
            chud_draw_compute_geometry_common_internal(&message_geometry, 0.0f, 0.5f, 0.0f, (message->vertical_offset + 0.5f) * offset_scale,
                message->scale * height_scale, message->scale * height_scale);
            if (chud_apply_render_data(&render_data, false))
                chud_draw_widget_geometry(&message_geometry, &basis, false, false);
        }
    }

    s_widget_geometry state_geometry;
    state_geometry.texture_reference = NONE;
    for (long state_index = 0; state_index < 4; state_index++)
    {
        s_state_message *state = &m_state_messages[state_index];
        if (state->valid && state->precached &&
            chud_build_text_geometry(&state_geometry, state->text, _full_screen_hud_message_font, true, state->character_scale, 0))
        {
            float scale = g_chud_draw_globals.current_curvature_info->state_message_scale;
            real_matrix4x3 basis;
            chud_compute_anchor_basis(user_index, 0, state_index + 25, &basis);
            s_chud_render_data render_data;
            chud_build_custom_render_data(&render_data, _chud_shader_type_text_simple);
            chud_draw_expand_pixel32(chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_highlight), &render_data.chud_color_outputs[0]);
            chud_draw_expand_pixel32(chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, _chud_skin_color_message_flash_neutral), &render_data.chud_color_outputs[1]);
            render_data.chud_scalar_output_abcd.j = state->flash;
            render_data.chud_scalar_output_ef.l *= state->alpha;
            float anchor_x = 0.0f;
            switch (state_index)
            {
            case 1: anchor_x = 0.0f; break;
            case 0: anchor_x = 1.0f; break;
            case 2: anchor_x = 0.5f; break;
            case 3: anchor_x = 0.5f; break;
            }
            chud_draw_compute_geometry_common_internal(&state_geometry, anchor_x, 0.0f, 0.0f, 0.0f, scale, scale);
            if (chud_apply_render_data(&render_data, false))
                chud_draw_widget_geometry(&state_geometry, &basis, false, false);
        }
    }

    s_widget_geometry medal_geometry;
    medal_geometry.texture_reference = NONE;
    for (long medal_index = 0; medal_index < 4; medal_index++)
    {
        c_chud_messaging_manager::s_medal *medal = &m_medals[medal_index];
        if (medal->valid && medal->updated)
        {
            long sequence_index;
            long animation_index;
            bool found;
            if (game_globals->options.game_mode == _game_mode_campaign)
            {
                long value = medal->medal_index;
                if (chud_globals->metagame_medals.index != NONE)
                {
                    sequence_index = MIN(MAX(value, 0),
                        static_cast<bitmap_group *>(tag_get('bitm', chud_globals->metagame_medals.index))->sequences.count);
                }
                animation_index = chud_globals->metagame_medal_animation.index;
                found = true;
            }
            else
            {
                found = chud_draw_get_medal_sequence_index(user_index, medal->medal_index, &sequence_index);
                animation_index = definition->medal_animation.index;
            }
            if (found)
            {
                float width = game_globals->options.game_mode == _game_mode_campaign ? chud_globals->metagame_medal_scale : g_chud_draw_globals.current_curvature_info->medal_scale;
                float height = game_globals->options.game_mode == _game_mode_campaign ? chud_globals->metagame_medal_width : g_chud_draw_globals.current_curvature_info->medal_width;
                chud_build_geometry_from_medal(user_index, sequence_index, &medal_geometry);
                s_chud_render_data render_data;
                chud_build_custom_render_data(&render_data, _chud_shader_type_medal);
                render_data.chud_scalar_output_ef.l *= medal->alpha;
                chud_draw_compute_geometry_common_internal(&medal_geometry, 0.5f, 0.5f, (medal->horizontal_offset + 0.5f) * height, height * -0.5f, width, width);
                real_matrix4x3 basis;
                if (game_globals->options.game_mode == _game_mode_campaign)
                {
                    chud_compute_anchor_basis(user_index, 0, _chud_widget_anchor_metagame_bar, &basis);
                    medal_geometry.origin_offset.x += chud_globals->metagame_medal_horizontal_offset;
                    medal_geometry.origin_offset.y += chud_globals->metagame_medal_vertical_offset;
                }
                else
                {
                    chud_draw_directional_anchor(user_index, 0, _chud_widget_anchor_messages, &basis);
                }
                if (animation_index != NONE)
                {
                    s_chud_aux_animation_data aux;
                    aux.alpha_value = 1.0f;
                    aux.flash_value = 0.0f;
                    float time = (float)((game_time_globals->time - medal->update_time) * 1000 / game_tick_rate());
                    ::chud_apply_widget_animation_definition(time, (::s_chud_animation_definition *)tag_get('chad', animation_index),
                        &basis, &medal_geometry, &aux);
                    render_data.chud_scalar_output_ef.l *= aux.alpha_value;
                }
                if (chud_apply_render_data(&render_data, false))
                    chud_draw_widget_geometry(&medal_geometry, &basis, false, false);
            }
        }
    }
}

#if !defined(_XBOX) || defined(__clang__)
// The text chat's rows, drawn as the messages above are (their font, colours, anchor and row height), upwards from
// where a full list of those ends.
void chud_draw_text_chat(long user_index)
{
    const unsigned long color = chud_draw_get_skin_color(g_chud_draw_globals.user_skin_index, 2);
    s_text_chat_view view;
    if (!text_chat_get_view(&view) || view.scoreboard) // the overlay draws it beside the scoreboard
        return;
    bool drawn = false;
    const float offset_scale = g_chud_draw_globals.current_curvature_info->message_height;
    const float size = port_config_text_chat_size();
    const float height_scale = g_chud_draw_globals.current_curvature_info->message_scale * size;
    const float row_height = (offset_scale < 0.0f ? -offset_scale : offset_scale) * size;
    const float base = offset_scale < 0.0f ? offset_scale * k_normal_message_count : 0.0f;
    const float top = -g_chud_draw_globals.current_curvature_info->message_anchor_vertical_offset * g_chud_draw_globals.virtual_height;
    s_widget_geometry geometry;
    geometry.texture_reference = NONE;
    for (long index = 0; index < view.count; index++)
    {
        const s_text_chat_line *line = &view.lines[index];
        if (base - (float)(index + 1) * row_height < top) // no room: a small split-screen view
            break;
        if (!chud_build_text_geometry(&geometry, line->text, _full_screen_hud_message_font, true, 1.0f, 0))
            continue;
        real_matrix4x3 basis;
        chud_draw_directional_anchor(user_index, 0, _chud_widget_anchor_messages, &basis);
        s_chud_render_data render_data;
        chud_build_custom_render_data(&render_data, 2);
        // the shader's colour is output 0, and output 1 as far as scalar b says: not at all
        chud_expand_pixel32(color, &render_data.chud_color_outputs[0]);
        render_data.chud_color_outputs[1] = render_data.chud_color_outputs[0];
        render_data.chud_scalar_output_abcd.j = 0.0f;
        render_data.chud_scalar_output_ef.l *= line->alpha;
        chud_draw_compute_geometry_common_internal(&geometry, 0.0f, 0.5f, 0.0f, base - ((float)index + 0.5f) * row_height,
            height_scale, height_scale);
        if (chud_apply_render_data(&render_data, false))
        {
            chud_draw_widget_geometry(&geometry, &basis, false, false);
            drawn = true;
        }
    }
    text_chat_hud_drawn(color, drawn);
}
#endif

static __forceinline real_rectangle2d *chud_draw_scale_rectangle(const real_rectangle2d *rectangle, float scale, real_rectangle2d *result)
{
    for (long index = 0; index < 4; ++index)
        result->n[index] = rectangle->n[index] * scale;
    return result;
}

static inline void chud_draw_update_damage_parameters(const c_chud_directional_damage::s_instance *damage,
    const float &alpha, s_widget_geometry *geometry, s_chud_render_data *render_data)
{
    const float *inputs[2] = { &damage->arrow_yaw, &damage->arrow_alpha };
    float *outputs[2] = { &geometry->widget_orientation.yaw, &render_data->chud_scalar_output_ef.l };
    float scales[2] = { 1.0f, alpha };
    long channel = 0;
    *outputs[channel] = scales[channel] * *inputs[channel];
    channel = 1;
    *outputs[channel] = scales[channel] * *inputs[channel];
}

// @address 0x19da38 ?draw@c_chud_directional_damage@@QAAXJ@Z
void c_chud_directional_damage::draw(long user_index)
{
    if (something_to_draw(user_index) && g_render_enable_screen_flashes)
    {
        s_chud_skin_info *definition = &(chud_globals->skins)[chud_get_active_skin_index(user_index)];
        D3DDevice *device = c_rasterizer::get_device();
        if (definition->damage_arrow_reference.index != NONE)
        {
            s_widget_geometry geometry;
            geometry.texture_reference = NONE;
            D3DDevice_SetRenderState_ColorWriteEnable(device, 15);
            s_chud_render_data render_data;
            chud_build_custom_render_data(&render_data, _chud_shader_type_simple);
            s_chud_draw_widget_data draw;
            draw.user_index = user_index;
            real_matrix4x3 basis;
            chud_draw_directional_anchor(user_index, &draw, _chud_widget_anchor_directional_damage, &basis);
            real_rectangle2d bounds;
            set_real_rectangle2d(&bounds, -40.0f, 40.0f, 0.0f, 40.0f);
            real_rectangle2d texture_bounds;
            set_real_rectangle2d(&texture_bounds, 0.0f, 1.0f, 0.0f, 1.0f);
            chud_widget_build_quads_from_bounds(&bounds, &bounds, &texture_bounds, &geometry, 1.0f, 1.0f, false);
            chud_draw_compute_geometry_common_internal(&geometry, 0.5f, 4.0f, 0.0f, 0.0f, 1.0f, 1.0f);
            geometry.texture_reference = NONE;
            if (definition->damage_arrow_reference.index != NONE)
            {
                const bitmap_data *bitmap;
                bitmap_group_get_xenon_hardware_format(definition->damage_arrow_reference.index, 0,
                    (c_rasterizer_texture_ref *)&geometry.texture_reference, &bitmap, 0);
                geometry.texture_address_mode = c_rasterizer::_sampler_address_border;
            }
            render_data.chud_color_outputs[1].i = 1.0f;
            render_data.chud_color_outputs[1].j = 0.0f;
            render_data.chud_color_outputs[1].k = 0.0f;
            render_data.chud_color_outputs[1].l = 1.0f;
            float alpha = render_data.chud_scalar_output_ef.l;
            for (long index = 0; index < 4; ++index)
            {
                if (m_instances[index].end_time > game_time_globals->time && !(m_instances[index].arrow_alpha <= 0.0f))
                {
                    chud_draw_update_damage_parameters(&m_instances[index], alpha, &geometry, &render_data);
                    if (chud_apply_render_data(&render_data, false))
                        chud_draw_widget_geometry(&geometry, &basis, false, false);
                }
            }
        }
        s_widget_geometry geometry;
        geometry.texture_reference = NONE;
        long bitmap_index = NONE;
        s_chud_render_data render_data;
        chud_build_custom_render_data(&render_data, _chud_shader_type_directional_damage_apply);
        real_matrix4x3 basis;
        chud_compute_anchor_basis(user_index, 0, _chud_widget_anchor_top_left, &basis);
        s_chud_globals_definition *globals = chud_globals;
        float scale = globals->directional_damage_microtexture_scale;
        if (scale < 1.0f)
            scale = 1.0f;
        long render_type = c_rasterizer::_sampler_address_wrap;
        real_rectangle2d bounds;
        set_real_rectangle2d(&bounds, -200.0f, g_chud_draw_globals.virtual_width + 200.0f, -200.0f, g_chud_draw_globals.virtual_height + 200.0f);
        real_rectangle2d texture_bounds;
        chud_draw_scale_rectangle(&bounds, (float)(1.0 / scale), &texture_bounds);
        chud_widget_build_quads_from_bounds(&bounds, &bounds, &texture_bounds, &geometry, 1.0f, 1.0f, false);
        chud_draw_compute_geometry_common_internal(&geometry, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f);
        set_real_point3d(&geometry.widget_origin, 0.0f, 0.0f, 0.0f);
        geometry.texture_reference = NONE;
        long skin_bitmap = ((s_chud_skin_info *)globals->skins)[chud_get_active_skin_index(user_index)].microtexture_reference.index;
        const bitmap_data *bitmap;
        if (skin_bitmap != NONE)
        {
            bitmap_index = skin_bitmap;
            bitmap_group_get_xenon_hardware_format(bitmap_index, 0, (c_rasterizer_texture_ref *)&geometry.texture_reference, &bitmap, 0);
            geometry.texture_address_mode = render_type;
        }
        if (bitmap_index == NONE)
        {
            bitmap_index = globals->directional_damage_microtexture.index;
            if (bitmap_index != NONE)
            {
                bitmap_group_get_xenon_hardware_format(bitmap_index, 0, (c_rasterizer_texture_ref *)&geometry.texture_reference, &bitmap, 0);
                geometry.texture_address_mode = render_type;
            }
        }
        if (g_rasterizer_alpha_blend_mode != c_rasterizer::_alpha_blend_pre_multiplied_alpha)
        {
            D3DDevice *device = c_rasterizer::get_device();
            g_rasterizer_alpha_blend_mode = c_rasterizer::_alpha_blend_pre_multiplied_alpha;
            D3DDevice_SetRenderState_AlphaBlendEnable(device, 1);
            D3DDevice_SetRenderState_BlendOp(device, 0);
            D3DDevice_SetRenderState_SrcBlend(device, 1);
            D3DDevice_SetRenderState_DestBlend(device, 7);
        }
        c_rasterizer::end_high_quality_blend();
        if (chud_apply_render_data(&render_data, false))
        {
            c_rasterizer::set_aliased_surface_as_texture(1, c_rasterizer::_surface_aux_chud_overlay);
            c_rasterizer::set_sampler_address_mode(
                1, c_rasterizer::_sampler_address_border, c_rasterizer::_sampler_address_border, c_rasterizer::_sampler_address_border);
            chud_draw_widget_geometry(&geometry, &basis, false, false);
        }
    }
}


