#ifndef RASTERIZER_RASTERIZER_MAIN_THREAD_H
#define RASTERIZER_RASTERIZER_MAIN_THREAD_H

enum e_render_thread_mode
{
    _render_thread_mode_disabled = 0,
    _render_thread_mode_enabled,
    _render_thread_mode_loading_screen,
    k_render_thread_mode_count
};

// Defined in tu/graphicslibxbox/rasterizer_main.cpp: the RENDER thread's entry (k_thread_default_definitions).
extern "C" bool render_thread_loop();

#endif // RASTERIZER_RASTERIZER_MAIN_THREAD_H
