#ifndef RENDER_VIEWS_LIGHTMAP_SHADOWS_VIEW_H
#define RENDER_VIEWS_LIGHTMAP_SHADOWS_VIEW_H

#include "math/oriented_bounding_box.h"
#include "render/views/world_view.h"

struct light_geometry;

class c_lightmap_shadows_view : public c_world_view
{
public:
    __forceinline c_lightmap_shadows_view();
    virtual void render_submit_visibility();
    void submit_visibility_and_render(float shadow_alpha, float shadow_resolution);
    void render(long ignore_object_index);
    void render_ambient(float shadow_alpha, float shadow_resolution, long object_index, long model_index);
    void compute_visibility(long object_index, long forced_shadow_receiver_object_index);
    static bool object_shadow_visible(long object_index, s_oriented_bounding_box *obb, light_geometry *geometry);
    void setup_camera(long shadow_resolution_x, long shadow_resolution_y);
    void render_setup_internal() const;

    s_oriented_bounding_box m_projection_bounds;
};

typedef char lightmap_shadows_box_size[(sizeof(s_oriented_bounding_box) == 0x40) ? 1 : -1];
typedef char lightmap_shadows_box_extents_offset[(offsetof(s_oriented_bounding_box, m_extents) == 0x34) ? 1 : -1];
typedef char lightmap_shadows_view_box_offset[(sizeof(void *) != 4 || ((offsetof(c_lightmap_shadows_view, m_projection_bounds) == 0x298))) ? 1 : -1];
typedef char lightmap_shadows_view_size[(sizeof(void *) != 4 || ((sizeof(c_lightmap_shadows_view) == 0x2d8))) ? 1 : -1];

#endif // RENDER_VIEWS_LIGHTMAP_SHADOWS_VIEW_H
