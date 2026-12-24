#ifndef RASTERIZER_XENON_RASTERIZER_TILING_SETTINGS_TYPES_H
#define RASTERIZER_XENON_RASTERIZER_TILING_SETTINGS_TYPES_H

// XDK d3d9types.h uses this guard for the signed-long resolve rectangle.
#ifndef D3DRECT_DEFINED
typedef struct _D3DRECT
{
    long x1;
    long y1;
    long x2;
    long y2;
} D3DRECT;
#define D3DRECT_DEFINED
#endif

struct s_rasterizer_tiling_settings
{
    long k_render_resolution_x;
    long k_render_resolution_y;
    long k_tiling_resolution_x;
    long k_tiling_resolution_y;
    long k_tile_count;
    long k_multisample_type;
    D3DRECT k_tiling_rectangles[8];
};

#endif
