#ifndef PORT_D3D_GL_CONTEXT_H
#define PORT_D3D_GL_CONTEXT_H

/*
 * OpenGL contexts of the host for the OpenGL backend (gl_backend.cpp): WGL on Windows, EGL on Linux (X11 and Wayland),
 * both opened at run time (gl_context.cpp). Core profile contexts of one share group: the frame thread's draws into the
 * window, the others make programs on worker threads.
 */

#include <stdint.h>

struct s_gl_platform; // the libraries, the display and the pixel format every context has
struct s_gl_context;

typedef void (*gl_platform_log)(void *context, const char *text);

// NULL (the reason logged) when the host has no OpenGL. window_system, display: e_gpu_window_system and its display.
s_gl_platform *gl_platform_open(uint32_t window_system, void *display, gl_platform_log log, void *log_context);
void gl_platform_close(s_gl_platform *platform);
void *gl_platform_function(s_gl_platform *platform, const char *name);

// A core profile context of at least major.minor sharing the objects of `share` (NULL: a new share group), current on
// no thread; NULL when the driver has none.
s_gl_context *gl_context_create(s_gl_platform *platform, s_gl_context *share, int major, int minor, bool debug);
void gl_context_destroy(s_gl_platform *platform, s_gl_context *context);
// Makes the context the calling thread's, on the window (`on_window`, after gl_window_attach) or on no visible surface;
// NULL: the thread has none.
bool gl_context_make_current(s_gl_platform *platform, s_gl_context *context, bool on_window);

// The window the platform's contexts draw into (one at a time).
bool gl_window_attach(s_gl_platform *platform, uintptr_t window, uint32_t width, uint32_t height);
void gl_window_detach(s_gl_platform *platform);
void gl_window_resize(s_gl_platform *platform, uint32_t width, uint32_t height);
// The window's client area; false where the caller has to say it (Linux), or when it is empty (minimized).
bool gl_window_size(s_gl_platform *platform, uint32_t *width, uint32_t *height);
void gl_window_swap_interval(s_gl_platform *platform, int interval);
bool gl_window_swap(s_gl_platform *platform);

void gl_platform_sleep(uint32_t milliseconds);

#endif
