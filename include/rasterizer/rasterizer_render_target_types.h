#ifndef RASTERIZER_RASTERIZER_RENDER_TARGET_TYPES_H
#define RASTERIZER_RASTERIZER_RENDER_TARGET_TYPES_H

#include <stddef.h>
#include "rasterizer/rasterizer.h"

#include "rasterizer/render_surface_types.h"
class c_render_surface_group {
public:
    long release();
    c_render_surface *get_specialized_surface(c_rasterizer::e_surface surface_context);
    long create(const s_surface_group_description &, c_rasterizer::e_surface, D3DSurface *);
    s_surface_group_description m_group_desc;
    long m_count_specializations;
    c_render_surface *surfaces;
    static c_render_surface g_surface_buffer[224];
};

typedef char render_surface_group_m_count_specializations_offset[(offsetof(c_render_surface_group, m_count_specializations) == 0x48) ? 1 : -1];
typedef char render_surface_group_surfaces_offset[(sizeof(void *) != 4 || ((offsetof(c_render_surface_group, surfaces) == 0x4c))) ? 1 : -1];

#endif
