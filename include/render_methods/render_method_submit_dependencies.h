#ifndef RENDER_METHODS_RENDER_METHOD_SUBMIT_DEPENDENCIES_H
#define RENDER_METHODS_RENDER_METHOD_SUBMIT_DEPENDENCIES_H

struct s_frame_texture_camera;

class c_view;

extern "C" {
bool frame_texture_get_source(long frame_texture_index, s_frame_texture_camera *out_camera, long user_index);
}

#endif
