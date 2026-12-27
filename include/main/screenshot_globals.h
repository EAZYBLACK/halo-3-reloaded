#ifndef MAIN_SCREENSHOT_GLOBALS_H
#define MAIN_SCREENSHOT_GLOBALS_H

#include <xtl.h>
#include <stddef.h>
#include "main/screenshot_globals_header.h"

struct s_saved_camera;

struct s_gpu_memexport_stream_constant
{
    unsigned long address;
    unsigned long format;
    unsigned long flags;
    unsigned long size;
};

// Set up by init_screenshot, used and cleared by c_screenshot_render_engine::capture_screenshot_if_requested.
// Both globals of this type are 16-byte aligned, which rounds its size up to 0x80.
struct __declspec(align(16)) s_screenshot_globals : s_screenshot_globals_header
{
    bool calc_bloom;
    bool composite_bloom;
    bool raw_HDR;
    bool anisotropic_override;
    bool copy_to_display_while_rendering;
    bool disable_first_person;
    long delay_timer;
    bool force_smaller_tiles;
    void (*tile_callback)(long, long, long, long, long, long, long, long);
    bool force_exact_tiling_by_expanding_size;
    // TU2 (12070): screenshot_to_memory's caller gets the screenshot's camera back in here.
    s_saved_camera *saved_camera_buffer;
    D3DBaseTexture texture;
    s_gpu_memexport_stream_constant export_stream;
    long volatile *fence_destination;
};

typedef char screenshot_globals_saved_camera_offset[(sizeof(void *) != 4 || ((offsetof(s_screenshot_globals, saved_camera_buffer) == 0x30))) ? 1 : -1];
typedef char screenshot_globals_texture_offset[(sizeof(void *) != 4 || ((offsetof(s_screenshot_globals, texture) == 0x34))) ? 1 : -1];
typedef char screenshot_globals_export_offset[(sizeof(void *) != 4 || ((offsetof(s_screenshot_globals, export_stream) == 0x68))) ? 1 : -1];
typedef char screenshot_globals_fence_offset[(sizeof(void *) != 4 || ((offsetof(s_screenshot_globals, fence_destination) == 0x78))) ? 1 : -1];
typedef char screenshot_globals_size[(sizeof(void *) != 4 || (sizeof(s_screenshot_globals) == 0x80)) ? 1 : -1];

#endif // MAIN_SCREENSHOT_GLOBALS_H
