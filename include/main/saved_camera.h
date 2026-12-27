#ifndef MAIN_SAVED_CAMERA_H
#define MAIN_SAVED_CAMERA_H

#include "render/render_camera_types.h"

// The camera a screenshot was taken with, kept in the screenshot file.
struct s_saved_camera
{
    render_camera camera;
    real_rectangle2d frustum_bounds;
    render_projection projection;
};

typedef char saved_camera_size[(sizeof(s_saved_camera) == 0x158) ? 1 : -1];

#endif // MAIN_SAVED_CAMERA_H
