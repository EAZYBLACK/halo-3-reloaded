#ifndef OBJECTS_WIDGETS_MUFFINS_RENDER_H
#define OBJECTS_WIDGETS_MUFFINS_RENDER_H
#include "geometry/render_geometry_types.h"
#include "geometry/render_geometry_mesh_types.h"
#include "geometry/render_geometry_parts.h"
#include "geometry/geometry_material_types.h"
extern "C" void render_method_submit_draw_mesh_part(unsigned __int64 key, s_render_geometry *owner,
    s_mesh *mesh, s_part *part, long mode, unsigned long *selection,
    geometry_material *materials);
#endif
