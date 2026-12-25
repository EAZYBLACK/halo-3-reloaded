#ifndef MAIN_SCREENSHOT_RENDER_ENGINE_H
#define MAIN_SCREENSHOT_RENDER_ENGINE_H

#include <stddef.h>
#include "effects/screen_effect_settings.h"
#include "rasterizer/rasterizer.h"

class c_player_view;
class c_camera_fx_values;

extern "C" void rasterizer_export_screenshot_tile(long tile_x, long tile_y, long tile_width, long tile_height, long image_width,
    long image_height, long screenshot_index, long surface);

// Takes a screenshot larger than the display by drawing the view in tiles.
class c_screenshot_render_engine
{
    friend void rasterizer_export_screenshot_tile(long tile_x, long tile_y, long tile_width, long tile_height, long image_width,
        long image_height, long screenshot_index, long surface);

public:
    bool capture_screenshot_if_requested(c_player_view *view, c_camera_fx_values *camera_fx_values, long view_count);

private:
    bool init_tiling_settings();
    void calculate_bloom();
    void render_screenshot();
    bool build_camera_view(long tile_x, long tile_y);
    void render_single_tile();
    void composite_single_tile(long tile_x, long tile_y);
    void copy_composited_tile_to_display(long tile_x, long tile_y);
    void bloom_accumulate_single_tile(long tile_x, long tile_y);
    static void initialize_render_display();
    static void init_bloom_accumulate(unsigned long color);
    static void crop_render_to_tile_size(c_rasterizer::e_surface surface, c_rasterizer::e_surface dest_surface, long tile_width,
        long tile_height, long explicit_shader_index);
    static void preshrink_surface(float &current_size_x, float &current_size_y, float desired_size_x, float desired_size_y,
        c_rasterizer::e_surface surface);

    bool m_allow_game_rendering;
    c_player_view *m_view;
    c_camera_fx_values *m_camera_fx_values;
    s_screen_effect_settings m_screen_effects;
    long m_screenshot_width, m_screenshot_height;
    long m_tile_width, m_tile_height;
    long m_tile_count_x, m_tile_count_y;
    bool m_depth_of_field;
    long m_player_window_count;
};

typedef char screenshot_render_engine_size[(sizeof(void *) != 4 || (sizeof(c_screenshot_render_engine) == 0x64)) ? 1 : -1];

#endif // MAIN_SCREENSHOT_RENDER_ENGINE_H
