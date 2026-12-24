#ifndef INCLUDE_RASTERIZER_RASTERIZER_SCREENSHOT_CALLS_H
#define INCLUDE_RASTERIZER_RASTERIZER_SCREENSHOT_CALLS_H

extern "C" {
bool screenshot_render_engine_build_camera_view(const void *, long, long);
void screenshot_render_engine_composite_single_tile(const void *, long, long);
void screenshot_render_engine_bloom_accumulate_single_tile(const void *, long, long);
}

#endif
