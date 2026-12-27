// graphicslibxbox/camera_fx_settings.obj: from the records 0x16ae48 0x16b4b8 0x16b908 0x16ba68 0x16bc40 0x44d620 0x44d630 0x44d678 0x44d6d0 0x44d778 0x44d7d8 0x44d958 0x44dab8
// @address 0x1201ee0 scripted_exposure_game_globals
// @flags /TP /O2 /Oc
#include "render/scripted_exposure.h"
__declspec(thread) s_scripted_exposure *scripted_exposure_game_globals;
#include "cseries/cseries.h"
#include "render/camera_fx_settings.h"
#include "render/camera_fx_values.h"
#include "render/screen_postprocess.h"
#include "camera/camera_fx_settings.h"
#include "camera/cinematic_lightmap_shadow.h"
// @address 0x4645f0 ?update_scripted_exposure@s_scripted_exposure@@QAAXM@Z
// @address 0x4648d0 ?get_max_historic_exposure@c_exposure@@QAAMM@Z
#include <float.h>
#include "memory/tls_globals.h"
#include <math.h>
#include "game/game_time_types.h"
#include "math/real_math_types.h"
#include "cache/restricted_memory_regions.h"
#include "cache/cache_files.h"
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "rasterizer/rasterizer.h"
#include "rasterizer/rasterizer_surface_globals.h"
#include "rasterizer/xenon/rasterizer_xenon_d3d.h"

#ifdef HALO3_64BIT
#include "cseries/crt_xdk.h"
#include "platform/renderer.h"
#endif

// Minimum of the last N samples of a 60-entry ring buffer.
#include "render/camera_fx_globals.h"


#include "render/camera_fx_settings_types.h"


// @address 0x8e6895 g_cinematic_lightmap_shadow_enabled
unsigned char g_cinematic_lightmap_shadow_enabled;

// @address 0x75a170 ?g_HDR_target_stops@c_camera_fx_values@@2MA
float c_camera_fx_values::g_HDR_target_stops = 7.0f;

#ifndef MIN
#endif
// 0x16ae48
struct s_camera_fx_step_result {
    float value;
};

static __forceinline void camera_fx_settings_unlock_surface(c_rasterizer::e_surface surface)
{
    c_render_surface *render_surface = g_rasterizer_surface_groups[surface].get_specialized_surface(surface);
    D3DTexture_UnlockRect(render_surface->get_d3d_texture(), 0);
}
static __forceinline void camera_fx_settings_update_exposure_buffer(c_exposure &exposure, float exposure_target)
{
    exposure.m_exposure_buffer[exposure.m_buffer_index] = exposure_target;
    if (++exposure.m_buffer_index >= 60)
        exposure.m_buffer_index = 0;
}

// @address 0x17b530 ?calculate_new_value@s_real_exposure_parameter@c_camera_fx_settings@@QBAXAAVc_exposure@@KMMMM@Z
void c_camera_fx_settings::s_real_exposure_parameter::calculate_new_value(c_exposure &exposure, unsigned long flags,
    float exposure_target, float auto_exposure_screen_brightness, float exposure_min, float exposure_max) const
{
    if (flags & 4) {
        float adjusted = exposure.m_prev_exposure + auto_exposure_screen_brightness;
        char *pixels = 0;
        long pitch = 0;
        float measured = 0.0f;
        if (exposure.m_previous_render_target_index != -1) {
            c_rasterizer::e_surface surface = (c_rasterizer::e_surface)(exposure.m_previous_render_target_index + c_rasterizer::_surface_aux_exposure_0);
            c_rasterizer::lock_surface_as_texture(surface, 16, &pixels, &pitch);
            measured = -half_to_real(*(unsigned short *)pixels);
            camera_fx_settings_unlock_surface(surface);
        }
        exposure_target = adjusted + measured;
    }
    exposure.m_prev_exposure = exposure.m_exposure;
    exposure_target = MIN(MAX(exposure_target, exposure_min), exposure_max);
    s_scripted_exposure *globals = scripted_exposure_game_globals;
    if ((unsigned char)((~globals->m_flags >> s_scripted_exposure::_render_disable_autoexposure_bit) & 1))
        camera_fx_settings_update_exposure_buffer(exposure, exposure_target);
    bool instantly = (unsigned char)((~globals->m_flags >> s_scripted_exposure::_render_disable_autoexposure_bit) & 1) &&
        (globals->m_flags & FLAG(s_scripted_exposure::_render_fast_adapt_autoexposure_bit));
    if (instantly) {
        exposure.m_exposure = (float)(0.1 * exposure.m_exposure + 0.9 * exposure_target);
    } else {
        float current = exposure.m_exposure;
        if ((current < exposure_target && current < exposure.get_min_historic_exposure(auto_exposure_delay)) ||
            (current > exposure_target && current > exposure.get_max_historic_exposure(auto_exposure_delay))) {
            float blend = blend_speed;
            float delta = fabsf(current - exposure_target) * 0.05f;
            if (blend > delta)
                blend = delta;
            if (!c_screen_postprocess::x_editable_settings.m_auto_exposure_lock && (unsigned char)((~(scripted_exposure_game_globals)->m_flags >> s_scripted_exposure::_render_disable_autoexposure_bit) & 1))
                exposure.m_exposure = (1.0f - blend) * current + blend * exposure_target;
        }
#ifndef HALO3_64BIT
        else {
            exposure.m_exposure_velocity = 0.0f;
        }
#endif
    }
}

template<class T>
static __forceinline const T *camera_fx_settings_select(const c_camera_fx_settings *base, const c_camera_fx_settings *tag,
    const c_camera_fx_settings *c, const c_camera_fx_settings *d, T c_camera_fx_settings::*member)
{
    const T *result = &(base->*member);
    if (result->flags & 1) {
        if (tag)
            result = &(tag->*member);
        if (result->flags & 1) {
            if (c)
                result = &(c->*member);
            if (result->flags & 1) {
                if (d)
                    result = &(d->*member);
            }
        }
    }
    return result;
}
static __forceinline void camera_fx_settings_blend_color(real_rgb_color *current, const c_camera_fx_settings::s_color_parameter *target)
{
    current->red = (float)(current->red * (1.0 - 0.05f) + target->red * 0.05f);
    current->green = (float)(current->green * (1.0 - 0.05f) + target->green * 0.05f);
    current->blue = (float)(current->blue * (1.0 - 0.05f) + target->blue * 0.05f);
}
static __forceinline s_camera_fx_step_result camera_fx_settings_step(
    const c_camera_fx_settings::s_real_parameter *parameter, float current_value, float target_value)
{
    s_camera_fx_step_result result;
    result.value = parameter->calculate_new_value(current_value, target_value);
    return result;
}
static __forceinline void camera_fx_settings_update_real(const c_camera_fx_settings::s_real_parameter *parameter, float *current, float target)
{
    *current = camera_fx_settings_step(parameter, *current, target).value;
}
static __forceinline float camera_fx_settings_apply_global_exposure(const s_scripted_exposure *globals, float current, float offset, float scale)
{
    float blended = (1.0f - globals->m_exposure_blend) * current + globals->m_exposure_stops * globals->m_exposure_blend;
    return (blended + globals->m_exposure_bias - offset) * scale + offset;
}
// @address 0x17aec0 ?update@c_camera_fx_values@@QAAPBUs_real_exposure_parameter@c_camera_fx_settings@@PBV3@PBUstructure_camera_fx_palette_entry@@00M@Z
const c_camera_fx_settings::s_real_exposure_parameter *c_camera_fx_values::update(
    const c_camera_fx_settings *script_settings, const structure_camera_fx_palette_entry *cluster_palette_entry, const c_camera_fx_settings *scenario_settings,
    const c_camera_fx_settings *default_settings, float exposure_boost)
{
    c_camera_fx_values *self = this;
    self->m_exposure_boost = exposure_boost;
    const c_camera_fx_settings *tag = 0;
    if (cluster_palette_entry && cluster_palette_entry->camera_fx_tag.index != -1)
        tag = (const c_camera_fx_settings *)tag_get(0, cluster_palette_entry->camera_fx_tag.index);
    const c_camera_fx_settings::s_real_exposure_parameter *exposure = camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_exposure);
    float target = exposure->target;
    unsigned long flags = exposure->flags;
    float adjustment = exposure->auto_exposure_target_brightness;
    float minimum = exposure->target_min;
    float maximum = exposure->target_max;
    if (cluster_palette_entry && exposure != &script_settings->m_exposure) {
        unsigned char palette_flags = cluster_palette_entry->flags;
        if (palette_flags & FLAG(structure_camera_fx_palette_entry::_force_exposure_bit)) {
            target = cluster_palette_entry->forced_exposure;
            flags &= ~FLAG(c_camera_fx_settings::_parameter_auto_bit);
        }
        if (palette_flags & FLAG(structure_camera_fx_palette_entry::_force_auto_exposure_bit)) {
            adjustment = cluster_palette_entry->forced_exposure;
            flags |= FLAG(c_camera_fx_settings::_parameter_auto_bit);
        }
        if (palette_flags & FLAG(structure_camera_fx_palette_entry::_override_exposure_bounds_bit)) {
            minimum = cluster_palette_entry->exposure_min;
            maximum = cluster_palette_entry->exposure_max;
        }
    }
#ifdef HALO3_64BIT
    // The adaptation coefficients and history samples assume 30 updates per second.
    // Use display time so exposure can still adapt while a paused film's camera moves.
    const unsigned long interval = (unsigned long)(GetTickCount() * 30ull / 1000ull);
    const bool advance_exposure = port_renderer_frame_rate() == 30 || self->last_update_interval != interval;
    self->last_update_interval = interval;
    if (advance_exposure)
        exposure->calculate_new_value(*self, flags, target, adjustment, minimum, maximum);
    else
        // The resolve arrives two rendered frames later. Keep its exposure paired with the sample.
        self->m_prev_exposure = self->m_exposure;
#else
    exposure->calculate_new_value(*self, flags, target, adjustment, minimum, maximum);
#endif
    self->m_auto_exposure_sensitivity = camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_auto_exposure_sensitivity)->target;
    self->m_exposure_anti_bloom = camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_exposure_anti_bloom)->target;
#ifdef HALO3_64BIT
    // PC port (from Summer's halo-3 v0.11.3): bloom and color grading move at the 30 updates a second their
    // transitions assume, as the exposure does, so a high frame rate fades them at retail speed.
    if (advance_exposure)
#endif
    {
        const c_camera_fx_settings::s_real_parameter *bloom_intensity = camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_bloom_point);
        self->m_bloom_point = bloom_intensity->calculate_new_value(self->m_bloom_point, bloom_intensity->target);
        const c_camera_fx_settings::s_real_parameter *bloom_threshold = camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_bloom_inherent);
        float threshold_target = bloom_threshold->target;
        if (cluster_palette_entry && exposure != &script_settings->m_exposure && (cluster_palette_entry->flags & FLAG(structure_camera_fx_palette_entry::_override_inherent_bloom_bit)))
            threshold_target = cluster_palette_entry->inherent_bloom;
        self->m_bloom_inherent = bloom_threshold->calculate_new_value(self->m_bloom_inherent, threshold_target);
        const c_camera_fx_settings::s_real_parameter *bloom_brightness = camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_bloom_intensity);
        float brightness_target = bloom_brightness->target;
        if (cluster_palette_entry && exposure != &script_settings->m_exposure && (cluster_palette_entry->flags & FLAG(structure_camera_fx_palette_entry::_override_inherent_bloom_bit)))
            brightness_target = cluster_palette_entry->bloom_intensity;
        self->m_bloom_intensity = bloom_brightness->calculate_new_value(self->m_bloom_intensity, brightness_target);
        camera_fx_settings_blend_color(&self->m_bloom_large_color, camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_bloom_large_color));
        camera_fx_settings_blend_color(&self->m_bloom_medium_color, camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_bloom_medium_color));
        camera_fx_settings_blend_color(&self->m_bloom_small_color, camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_bloom_small_color));
    }
#ifdef HALO3_64BIT
    if (advance_exposure)
#endif
    {
        const c_camera_fx_settings::s_real_parameter *exposure_offset = camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_self_illum_preferred);
        self->m_self_illum_preferred = exposure_offset->calculate_new_value(self->m_self_illum_preferred, exposure_offset->target);
        const c_camera_fx_settings::s_real_parameter *exposure_scale = camera_fx_settings_select(script_settings, tag, scenario_settings, default_settings, &c_camera_fx_settings::m_self_illum_scale);
        camera_fx_settings_update_real(exposure_scale, &self->m_self_illum_scale, exposure_scale->target);
    }
    s_scripted_exposure *globals = scripted_exposure_game_globals;
    self->m_self_illum_exposure = camera_fx_settings_apply_global_exposure(globals, self->m_exposure, self->m_self_illum_preferred, self->m_self_illum_scale);
    return exposure;
}

// match: 0x16f038: inline lets cl expand this into geometry_sampler_sample_one_air_probe and
// convert_probe_to_lighting_sample; plain, both keep the calls and grow 8 bytes
#if defined(_XBOX) && !defined(__clang__)
inline float half_to_real(unsigned short half)
#else
float half_to_real(unsigned short half)
#endif
{
    int sign = (half >> 15) & 1;
    int exponent = (half >> 10) & 31;
    int mantissa = half & 0x3ff;
    union { int bits; float value; } result;
    result.bits = 0;
    if (exponent == 0) {
        if (mantissa == 0) {
            result.bits = sign << 31;
            return result.value;
        }
        while (!(mantissa & 0x400)) {
            mantissa <<= 1;
            exponent -= 1;
        }
        exponent += 1;
        mantissa &= ~0x400;
    } else if (exponent == 31) {
        if (mantissa == 0) {
            result.bits = (sign << 31) | 0x7f800000;
            return result.value;
        }
        result.bits = (sign << 31) | 0x7fc00000 | (mantissa & 1);
        return result.value;
    }
    exponent += 112;
    mantissa <<= 13;
    result.bits = (sign << 31) | (exponent << 23) | mantissa;
    return result.value;
}

float c_exposure::get_min_historic_exposure(float seconds)
{
  long count = (long)((float)tls_game_time_globals()->tick_rate * seconds);
  count = MIN(MAX(count, 1), 60);
  long index = m_buffer_index - count;
  if (index < 0)
    index += 60;
  float result = FLT_MAX;
  for (long i = 0; i < count; i++) {
    if (result > m_exposure_buffer[index])
      result = m_exposure_buffer[index];
    index = (index + 1) % 60;
  }
  return result;
}

inline float c_camera_fx_settings::s_real_parameter::calculate_new_value(float current_value, float target_value) const
{
    float new_value = (float)((1.0 - blend_speed) * current_value + blend_speed * target_value);
    if (blend_limit < 0.0f) return new_value;
    float maximum_step = blend_limit;
    if ((flags & 2) != 0) maximum_step = fabsf(current_value) * maximum_step;
    float difference = new_value - current_value;
    if (fabsf(difference) <= maximum_step) return new_value;
    float minimum_step = -maximum_step;
    float clamped_difference;
    if (difference > minimum_step) clamped_difference = difference;
    else clamped_difference = minimum_step;
    float limited_change;
    if (clamped_difference < maximum_step) {
        if (difference > minimum_step) limited_change = difference;
        else limited_change = minimum_step;
    } else {
        limited_change = maximum_step;
    }
    return limited_change + current_value;
}

// @address 0x464438 __tls_set_g_scripted_exposure_game_globals_allocator
void __tls_set_g_scripted_exposure_game_globals_allocator(void *new_address)
{
    scripted_exposure_game_globals = (s_scripted_exposure *)new_address;
}

// @address 0x464448 ?initialize@s_scripted_exposure@@SAXXZ
void s_scripted_exposure::initialize()
{
    scripted_exposure_game_globals = (s_scripted_exposure *)g_scripted_exposure_game_globals_allocator.reserve_memory("scripted exposure globals", 0, sizeof(s_scripted_exposure), 0);
}

// @address 0x464490 ?initialize_for_new_map@s_scripted_exposure@@SAXXZ
void s_scripted_exposure::initialize_for_new_map()
{
    scripted_exposure_game_globals->m_flags = 0;
    scripted_exposure_game_globals->m_light_intensity_scale = 1.0f;
    scripted_exposure_game_globals->m_exposure_bias = 0.0f;
    scripted_exposure_game_globals->m_exposure_blend = 0.0f;
    scripted_exposure_game_globals->m_exposure_stops = 0.0f;
    scripted_exposure_game_globals->g_original_exposure_stops = 0.0f;
    scripted_exposure_game_globals->g_target_exposure_stops = 0.0f;
    scripted_exposure_game_globals->g_original_exposure_blend = 0.0f;
    scripted_exposure_game_globals->g_target_exposure_blend = 0.0f;
    scripted_exposure_game_globals->g_exposure_animation_start_time = 0;
    scripted_exposure_game_globals->g_exposure_animation_end_time = 0;
    scripted_exposure_game_globals->g_exposure_adapt_instantly_frames = 0;
    scripted_exposure_game_globals->g_disable_autoexposure_frames = 0;
}

// @address 0x4644e8 render_animate_exposure_full
extern "C" void render_animate_exposure_full(float initial_exposure_stops, float target_exposure_stops, float initial_exposure_blend, float target_exposure_blend, float duration_seconds)
{
    scripted_exposure_game_globals->m_flags |= FLAG(s_scripted_exposure::_update_animate_exposure_bit);
    scripted_exposure_game_globals->g_original_exposure_blend = initial_exposure_blend;
    scripted_exposure_game_globals->g_target_exposure_blend = target_exposure_blend;
    scripted_exposure_game_globals->g_original_exposure_stops = initial_exposure_stops;
    scripted_exposure_game_globals->g_target_exposure_stops = target_exposure_stops;
    scripted_exposure_game_globals->g_exposure_animation_start_time = tls_game_time_globals()->time;
    scripted_exposure_game_globals->g_exposure_animation_end_time = scripted_exposure_game_globals->g_exposure_animation_start_time + (long)ceilf((float)tls_game_time_globals()->tick_rate * duration_seconds);
}

// @address 0x464590 render_exposure_set_environment_darken
extern "C" void render_exposure_set_environment_darken(float stops)
{
    scripted_exposure_game_globals->m_exposure_bias = -stops;
    scripted_exposure_game_globals->m_light_intensity_scale = (float)pow(2.0, (double)stops);
}

void s_scripted_exposure::update_scripted_exposure(float)
{
    if (m_flags & FLAG(_update_animate_exposure_bit)) {
        long start_time = g_exposure_animation_start_time;
        long end_time = g_exposure_animation_end_time;
        long duration = end_time - start_time;
        long time = tls_game_time_globals()->time;
        if (time < end_time && duration > 0) {
            float fraction = (float)(time - start_time) / (float)duration;
            float blend = (float)((3.0 - fraction * 2.0) * fraction * fraction);
            m_exposure_stops = (float)((1.0 - blend) * g_original_exposure_stops + g_target_exposure_stops * blend);
            m_exposure_blend = (float)((1.0 - blend) * g_original_exposure_blend + g_target_exposure_blend * blend);
        } else {
            m_exposure_stops = g_target_exposure_stops;
            m_exposure_blend = g_target_exposure_blend;
            m_flags &= ~FLAG(_update_animate_exposure_bit);
            g_disable_autoexposure_frames = 3;
        }
    }
    if (m_exposure_blend > 0.0f || (m_flags & FLAG(_update_force_disable_autoexposure_bit)) != 0 || g_disable_autoexposure_frames > 0)
        m_flags |= FLAG(_render_disable_autoexposure_bit);
    else
        m_flags &= ~FLAG(_render_disable_autoexposure_bit);
    if (g_disable_autoexposure_frames > 0)
        g_disable_autoexposure_frames--;
    if (g_exposure_adapt_instantly_frames > 0) {
        g_exposure_adapt_instantly_frames--;
        m_flags |= FLAG(_render_fast_adapt_autoexposure_bit);
    } else {
        m_flags &= ~FLAG(_render_fast_adapt_autoexposure_bit);
    }
}

static __forceinline void camera_fx_settings_init_real(c_camera_fx_settings::s_real_parameter *p, float v, float m, float i, unsigned short flags = 1)
{
    p->flags = flags;
    p->target = v;
    p->blend_limit = m;
    p->blend_speed = i;
}
static __forceinline void camera_fx_settings_init_exposure(c_camera_fx_settings::s_real_exposure_parameter *e)
{
    camera_fx_settings_init_real(e, 0.0f, 0.05f, 0.05f, 7);
    e->target_min = -6.0f;
    e->target_max = 6.0f;
    e->auto_exposure_delay = 0.5f;
}
static __forceinline void camera_fx_settings_init_instant(c_camera_fx_settings::s_real_instant_parameter *p, float v)
{
    p->flags = FLAG(c_camera_fx_settings::_parameter_use_default_bit);
    p->target = v;
}

static __forceinline void camera_fx_settings_init_color(c_camera_fx_settings::s_color_parameter *p)
{
    p->flags = FLAG(c_camera_fx_settings::_parameter_use_default_bit);
    p->red = 1.0f;
    p->green = 1.0f;
    p->blue = 1.0f;
}
// @address 0x464770 ?set_defaults@c_camera_fx_settings@@QAAX_N@Z
void c_camera_fx_settings::set_defaults(bool)
{
    unsigned short flags = FLAG(_parameter_use_default_bit);
    m_exposure.set(0.0f, 0.05f, 0.05f, flags | FLAG(_parameter_blend_limit_relative_bit) | FLAG(_parameter_auto_bit));
    m_exposure.target_min = -6.0f;
    m_exposure.target_max = 6.0f;
    m_exposure.auto_exposure_delay = 0.5f;
    m_auto_exposure_sensitivity.set(0.0f, flags);
    m_exposure_anti_bloom.set(1.0f, flags);
    m_bloom_point.set(1.5f, 0.1f, 0.15f, flags);
    m_bloom_inherent.set(0.06f, 0.01f, 0.15f, flags);
    m_bloom_intensity.set(1.0f, 0.05f, 0.25f, flags);
    m_bloom_large_color.set(1.0f, 1.0f, 1.0f, flags);
    m_bloom_medium_color.set(1.0f, 1.0f, 1.0f, flags);
    m_bloom_small_color.set(1.0f, 1.0f, 1.0f, flags);
    m_bling_intensity.set(1.0f, 0.05f, 0.25f, flags);
    m_bling_size.set(250.0f, 2.0f, 0.25f, flags);
    m_bling_angle.set(45.0f, 10.0f, 0.1f, flags);
    m_bling_count.set(_parameter_double_sided_star_bit, flags);
    m_self_illum_preferred.set(0.0f, 0.05f, 0.2f, flags);
    m_self_illum_scale.set(1.0f, 0.05f, 0.1f, flags);
}

float c_exposure::get_max_historic_exposure(float seconds)
{
  long count = (long)((float)tls_game_time_globals()->tick_rate * seconds);
  count = MIN(MAX(count, 1), 60);
  long index = m_buffer_index - count;
  if (index < 0)
    index += 60;
  float result = -FLT_MAX;
  for (long i = 0; i < count; i++) {
    if (!(result > m_exposure_buffer[index]))
      result = m_exposure_buffer[index];
    index = (index + 1) % 60;
  }
  return result;
}

camera_fx_settings_allocation_manager g_scripted_exposure_game_globals_allocator;


