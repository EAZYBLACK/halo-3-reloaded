#ifndef RENDER_SCRIPTED_EXPOSURE_H
#define RENDER_SCRIPTED_EXPOSURE_H

// Scripted exposure: fades the picture between two exposures, and scales it when the scene is darkened.
struct s_scripted_exposure {
    // bits of s_scripted_exposure::m_flags
    enum e_flags
    {
        _render_fast_adapt_autoexposure_bit = 0,
        _render_disable_autoexposure_bit,
        _update_animate_exposure_bit,
        _update_force_disable_autoexposure_bit
    };

    unsigned long m_flags;
    float m_light_intensity_scale;
    float m_exposure_bias;
    float m_exposure_blend;
    float m_exposure_stops;
    float g_original_exposure_stops;
    float g_target_exposure_stops;
    float g_original_exposure_blend;
    float g_target_exposure_blend;
    long g_exposure_animation_start_time;
    long g_exposure_animation_end_time;
    long g_exposure_adapt_instantly_frames;
    long g_disable_autoexposure_frames;

    static void initialize();
    static void initialize_for_new_map();
    void update_scripted_exposure(float dt);
};

extern __declspec(thread) s_scripted_exposure *scripted_exposure_game_globals;

#endif
