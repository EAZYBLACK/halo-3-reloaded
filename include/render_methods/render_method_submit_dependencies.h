#ifndef RENDER_METHODS_RENDER_METHOD_SUBMIT_DEPENDENCIES_H
#define RENDER_METHODS_RENDER_METHOD_SUBMIT_DEPENDENCIES_H

struct s_render_texture_camera;

class c_view;

extern "C" {
bool frame_texture_get_source(long camera_type, s_render_texture_camera *camera, long user_index);
}

#endif
