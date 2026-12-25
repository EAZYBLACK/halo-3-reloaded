#ifndef RENDER_OBJECTS_TEXTURE_CAMERA_H
#define RENDER_OBJECTS_TEXTURE_CAMERA_H

#include "render/render_texture_camera_types.h"

class c_player_view;
typedef s_frame_texture_camera objects_render_texture_camera;
extern "C" bool frame_texture_get_source(long frame_texture_index, s_frame_texture_camera *out_camera, c_player_view *player_view);

#endif
