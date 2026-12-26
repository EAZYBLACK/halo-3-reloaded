#ifndef RENDER_CAMERA_FX_VALUES_H
#define RENDER_CAMERA_FX_VALUES_H

#include "render/camera_fx_settings_types.h"
#include "cseries/cseries_types.h"
#include "tag_files/tag_types.h"

extern "C" void *_blkmov(void *dst, const void *src, unsigned long size);

class c_exposure {
public:
    static long m_next_render_target;
  long m_render_target_index;           // where this frame measures its brightness
  long m_previous_render_target_index;  // and where the frame before did, read back a frame later
  float m_prev_exposure;
  float m_exposure;
#ifdef HALO3_64BIT
  unsigned long last_update_interval;
#else
  float m_exposure_velocity;
#endif
  float m_exposure_buffer[60];
  long m_buffer_index;
public:
  void set_exposure(float initial_exposure)
  {
#ifdef HALO3_64BIT
      this->last_update_interval = ~0ul;
#else
      this->m_exposure_velocity = 0.0f;
#endif
      this->m_exposure = initial_exposure;
      float *history = this->m_exposure_buffer;
      history[0] = initial_exposure;
      _blkmov(history + 1, history, 236);
  }

  float get_min_historic_exposure(float seconds);
  float get_max_historic_exposure(float seconds);
};

struct structure_camera_fx_palette_entry {
    // bits of structure_camera_fx_palette_entry::flags
    enum e_flags
    {
        _force_exposure_bit = 0,
        _force_auto_exposure_bit,
        _override_exposure_bounds_bit,
        _override_inherent_bloom_bit,
        _override_bloom_intensity_bit,
        k_num_flags
    };

    string_id name;
    s_tag_reference camera_fx_tag;
    unsigned char flags;
    float forced_exposure;
    float forced_auto_exposure_brightness;
    float exposure_min;
    float exposure_max;
    float inherent_bloom;
    float bloom_intensity;
};

typedef char structure_camera_fx_palette_entry_flags_offset[(offsetof(structure_camera_fx_palette_entry, flags) == 20) ? 1 : -1];
typedef char structure_camera_fx_palette_entry_size[(sizeof(structure_camera_fx_palette_entry) == 0x30) ? 1 : -1];

class c_camera_fx_values : public c_exposure {
public:
    float m_exposure_boost;
    float m_auto_exposure_sensitivity, m_exposure_anti_bloom, m_bloom_point, m_bloom_inherent, m_bloom_intensity;
    float m_bling_intensity, m_bling_size, m_bling_angle;
    unsigned short m_bling_count;
    unsigned short reserved302;
    real_rgb_color m_bloom_large_color, m_bloom_medium_color, m_bloom_small_color;
    float m_self_illum_preferred, m_self_illum_scale, m_self_illum_exposure;

    static float g_HDR_target_stops;

    void set(const c_camera_fx_settings *settings);

    const c_camera_fx_settings::s_real_exposure_parameter *update(
        const c_camera_fx_settings *script_settings, const structure_camera_fx_palette_entry *cluster_palette_entry,
        const c_camera_fx_settings *scenario_settings, const c_camera_fx_settings *default_settings, float exposure_boost);
};

#endif // RENDER_CAMERA_FX_VALUES_H
