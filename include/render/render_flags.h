#ifndef RENDER_RENDER_FLAGS_H
#define RENDER_RENDER_FLAGS_H

// Small facts noticed while drawing that a later step, player window or frame needs to know.
class c_render_flags
{
public:
    static int g_last_frame;
    static unsigned long g_this_frame;
    static unsigned long g_last_windows[4];
    static long g_active_player_window_index;
    static unsigned long g_last_window;
    static unsigned long g_this_window;
    enum e_frame_bit
    {
        _texture_camera_sourced_bit = 0,
        _texture_camera_rendered_bit,
        k_frame_bit_count,
    };

    enum e_window_bit
    {
        _tron_effect_bit = 0,
        k_window_bit_count,
    };

    static __forceinline void prepare_for_frame()
    {
        g_last_frame = g_this_frame;
        g_this_frame = 0;
    }
    static __forceinline void prepare_for_player_window(long player_window_index)
    {
        g_last_windows[g_active_player_window_index] = g_this_window;
        g_this_window = 0;
        g_active_player_window_index = player_window_index;
        g_last_window = g_last_windows[player_window_index];
    }
};

#endif // RENDER_RENDER_FLAGS_H
