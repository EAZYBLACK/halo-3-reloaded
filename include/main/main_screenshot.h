#ifndef MAIN_MAIN_SCREENSHOT_H
#define MAIN_MAIN_SCREENSHOT_H

struct s_saved_camera;

extern "C" unsigned char init_screenshot(short width, short height);
void screenshot_get_scales(float *scale_x, float *scale_y);
extern "C" unsigned char screenshot_to_memory(long render_width, long render_height, unsigned long buffer_width, unsigned long buffer_height,
    void *buffer, long buffer_bytes, s_saved_camera *out_saved_camera, long volatile *completion_fence_handle);

extern "C" float g_screenspace_scale_x, g_screenspace_scale_y;
extern "C" float g_screenspace_offset_x, g_screenspace_offset_y;

#endif // MAIN_MAIN_SCREENSHOT_H
