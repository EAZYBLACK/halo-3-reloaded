// port/sdk/d3d: the OpenGL backend's contexts and window surface (gl_context.h). Windows: WGL (opengl32.dll, gdi32.dll,
// user32.dll through LoadLibraryA), a hidden window for each context, because a device context belongs to one thread at a
// time. Linux: EGL (libEGL.so.1), whose contexts need no surface; libwayland-egl.so.1 for a Wayland window.
#if defined(_WIN32) || defined(__linux__)

#include "gl_context.h"
#include "gpu_backend.h"
#include "gpu_crt.h"

#if defined(_WIN32)
#include "../kernel/win32_host.h"

PORT_HOST_IMPORT(void *, LoadLibraryA, 4, (const char *name));
PORT_HOST_IMPORT(void *, GetProcAddress, 8, (void *module, const char *name));
PORT_HOST_IMPORT(int, FreeLibrary, 4, (void *module));
PORT_HOST_IMPORT(void, Sleep, 4, (uint32_t milliseconds));

namespace {

struct s_pixel_format {
    uint16_t size, version;
    uint32_t flags;
    uint8_t pixel_type, color_bits, color[8], accum_bits, accum[4], depth_bits, stencil_bits, aux_buffers, layer_type,
        reserved;
    uint32_t layer_mask, visible_mask, damage_mask;
};
static_assert(sizeof(s_pixel_format) == 40, "PIXELFORMATDESCRIPTOR");

struct s_rect {
    int32_t left, top, right, bottom;
};

const uint32_t k_pixel_format_flags = 0x25; // PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER

template <typename T> void load(void *module, const char *name, T *out)
{
    void *address = module != 0 ? host_GetProcAddress(module, name) : 0;
    memcpy(out, &address, sizeof(address));
}

} // namespace

struct s_gl_context {
    void *context;
    void *window, *device; // the hidden window and its device context
};

struct s_gl_platform {
    gl_platform_log log;
    void *log_context;
    void *opengl32, *gdi32, *user32;
    int pixel_format;
    s_pixel_format descriptor;
    void *window, *device; // the game's
    void *(__stdcall *create_window)(uint32_t, const char *, const char *, uint32_t, int, int, int, int, void *, void *,
                                     void *, void *);
    int(__stdcall *destroy_window)(void *);
    void *(__stdcall *get_dc)(void *);
    int(__stdcall *release_dc)(void *, void *);
    int(__stdcall *get_client_rect)(void *, s_rect *);
    int(__stdcall *choose_pixel_format)(void *, const s_pixel_format *);
    int(__stdcall *describe_pixel_format)(void *, int, uint32_t, s_pixel_format *);
    int(__stdcall *get_pixel_format)(void *);
    int(__stdcall *set_pixel_format)(void *, int, const s_pixel_format *);
    int(__stdcall *swap_buffers)(void *);
    void *(__stdcall *create_context)(void *);
    int(__stdcall *delete_context)(void *);
    int(__stdcall *make_current)(void *, void *);
    void *(__stdcall *get_proc_address)(const char *);
    void *(__stdcall *create_context_attributes)(void *, void *, const int *);
    int(__stdcall *swap_interval)(int);
};

namespace {

bool hidden_window(s_gl_platform *p, void **out_window, void **out_device)
{
    *out_device = 0;
    *out_window = p->create_window(0, "STATIC", "", 0x80000000u /* WS_POPUP */, 0, 0, 8, 8, 0, 0, 0, 0);
    if (*out_window == 0)
        return false;
    *out_device = p->get_dc(*out_window);
    if (*out_device != 0) {
        if (p->pixel_format == 0) {
            p->pixel_format = p->choose_pixel_format(*out_device, &p->descriptor);
            if (p->pixel_format != 0)
                p->describe_pixel_format(*out_device, p->pixel_format, sizeof(p->descriptor), &p->descriptor);
        }
        if (p->pixel_format != 0 && p->set_pixel_format(*out_device, p->pixel_format, &p->descriptor))
            return true;
        p->release_dc(*out_window, *out_device);
    }
    p->destroy_window(*out_window);
    *out_window = *out_device = 0;
    return false;
}

void window_free(s_gl_platform *p, void *window, void *device)
{
    if (device != 0)
        p->release_dc(window, device);
    if (window != 0)
        p->destroy_window(window);
}

} // namespace

s_gl_platform *gl_platform_open(uint32_t, void *, gl_platform_log log, void *log_context)
{
    s_gl_platform *p = (s_gl_platform *)calloc(1, sizeof(s_gl_platform));
    if (p == 0)
        return 0;
    p->log = log;
    p->log_context = log_context;
    p->opengl32 = host_LoadLibraryA("opengl32.dll"); // before gdi32's pixel format functions are called: they go to it
    p->gdi32 = host_LoadLibraryA("gdi32.dll");
    p->user32 = host_LoadLibraryA("user32.dll");
    load(p->user32, "CreateWindowExA", &p->create_window);
    load(p->user32, "DestroyWindow", &p->destroy_window);
    load(p->user32, "GetDC", &p->get_dc);
    load(p->user32, "ReleaseDC", &p->release_dc);
    load(p->user32, "GetClientRect", &p->get_client_rect);
    load(p->gdi32, "ChoosePixelFormat", &p->choose_pixel_format);
    load(p->gdi32, "DescribePixelFormat", &p->describe_pixel_format);
    load(p->gdi32, "GetPixelFormat", &p->get_pixel_format);
    load(p->gdi32, "SetPixelFormat", &p->set_pixel_format);
    load(p->gdi32, "SwapBuffers", &p->swap_buffers);
    load(p->opengl32, "wglCreateContext", &p->create_context);
    load(p->opengl32, "wglDeleteContext", &p->delete_context);
    load(p->opengl32, "wglMakeCurrent", &p->make_current);
    load(p->opengl32, "wglGetProcAddress", &p->get_proc_address);
    p->descriptor.size = sizeof(p->descriptor);
    p->descriptor.version = 1;
    p->descriptor.flags = k_pixel_format_flags;
    p->descriptor.color_bits = 32;
    // the functions that make core profile contexts come from a context of the old kind
    void *window = 0, *device = 0, *context = 0;
    const bool loaded = p->create_window != 0 && p->destroy_window != 0 && p->get_dc != 0 && p->release_dc != 0 &&
                        p->get_client_rect != 0 && p->choose_pixel_format != 0 && p->describe_pixel_format != 0 &&
                        p->get_pixel_format != 0 && p->set_pixel_format != 0 && p->swap_buffers != 0 &&
                        p->create_context != 0 && p->delete_context != 0 && p->make_current != 0 &&
                        p->get_proc_address != 0;
    if (loaded && hidden_window(p, &window, &device) && (context = p->create_context(device)) != 0 &&
        p->make_current(device, context)) {
        void *address = p->get_proc_address("wglCreateContextAttribsARB");
        memcpy(&p->create_context_attributes, &address, sizeof(address));
        address = p->get_proc_address("wglSwapIntervalEXT");
        memcpy(&p->swap_interval, &address, sizeof(address));
        p->make_current(0, 0);
    }
    if (context != 0)
        p->delete_context(context);
    window_free(p, window, device);
    if (p->create_context_attributes == 0) {
        log(log_context, "gl: the driver has no OpenGL 3 contexts (WGL_ARB_create_context)\n");
        gl_platform_close(p);
        return 0;
    }
    return p;
}

void gl_platform_close(s_gl_platform *p)
{
    if (p == 0)
        return;
    gl_window_detach(p);
    if (p->opengl32 != 0)
        host_FreeLibrary(p->opengl32);
    if (p->gdi32 != 0)
        host_FreeLibrary(p->gdi32);
    if (p->user32 != 0)
        host_FreeLibrary(p->user32);
    free(p);
}

void *gl_platform_function(s_gl_platform *p, const char *name)
{
    void *address = p->get_proc_address(name);
    // (some drivers answer 1, 2, 3 or -1 for a function they do not have; OpenGL 1.1's are opengl32.dll's own)
    if ((uintptr_t)address <= 3u || (uintptr_t)address == ~(uintptr_t)0)
        address = host_GetProcAddress(p->opengl32, name);
    return address;
}

s_gl_context *gl_context_create(s_gl_platform *p, s_gl_context *share, int major, int minor, bool debug)
{
    s_gl_context *c = (s_gl_context *)calloc(1, sizeof(s_gl_context));
    if (c == 0)
        return 0;
    const int attributes[] = { 0x2091 /* MAJOR_VERSION */, major, 0x2092 /* MINOR_VERSION */, minor,
                               0x2094 /* FLAGS */, debug ? 1 : 0,
                               major * 10 + minor >= 32 ? 0x9126 /* PROFILE_MASK (OpenGL 3.2) */ : 0, 1 /* core */, 0 };
    if (hidden_window(p, &c->window, &c->device))
        c->context = p->create_context_attributes(c->device, share != 0 ? share->context : 0, attributes);
    if (c->context == 0) {
        window_free(p, c->window, c->device);
        free(c);
        return 0;
    }
    return c;
}

void gl_context_destroy(s_gl_platform *p, s_gl_context *c)
{
    if (c == 0)
        return;
    p->delete_context(c->context);
    window_free(p, c->window, c->device);
    free(c);
}

bool gl_context_make_current(s_gl_platform *p, s_gl_context *c, bool on_window)
{
    if (c == 0)
        return p->make_current(0, 0) != 0;
    return p->make_current(on_window && p->device != 0 ? p->device : c->device, c->context) != 0;
}

bool gl_window_attach(s_gl_platform *p, uintptr_t window, uint32_t, uint32_t)
{
    gl_window_detach(p);
    p->window = (void *)window;
    p->device = window != 0 ? p->get_dc(p->window) : 0;
    if (p->device != 0 && (p->get_pixel_format(p->device) == p->pixel_format ||
                           p->set_pixel_format(p->device, p->pixel_format, &p->descriptor)))
        return true;
    p->log(p->log_context, "gl: the window does not take the pixel format of the contexts\n");
    gl_window_detach(p);
    return false;
}

void gl_window_detach(s_gl_platform *p)
{
    if (p->device != 0)
        p->release_dc(p->window, p->device);
    p->window = p->device = 0;
}

void gl_window_resize(s_gl_platform *, uint32_t, uint32_t) {} // the drawing surface follows the window

bool gl_window_size(s_gl_platform *p, uint32_t *width, uint32_t *height)
{
    s_rect rect = {};
    if (p->window == 0 || !p->get_client_rect(p->window, &rect) || rect.right <= rect.left || rect.bottom <= rect.top)
        return false;
    *width = (uint32_t)(rect.right - rect.left);
    *height = (uint32_t)(rect.bottom - rect.top);
    return true;
}

void gl_window_swap_interval(s_gl_platform *p, int interval)
{
    if (p->swap_interval != 0)
        p->swap_interval(interval);
}

bool gl_window_swap(s_gl_platform *p) { return p->device != 0 && p->swap_buffers(p->device) != 0; }

void gl_platform_sleep(uint32_t milliseconds) { host_Sleep(milliseconds); }

#else // Linux

#include <dlfcn.h>
#include <unistd.h>

namespace {

const int k_egl_none = 0x3038;

template <typename T> void load(void *module, const char *name, T *out)
{
    void *address = module != 0 ? dlsym(module, name) : 0;
    memcpy(out, &address, sizeof(address));
}

} // namespace

struct s_gl_context {
    void *context;
};

struct s_gl_platform {
    gl_platform_log log;
    void *log_context;
    void *egl, *gl, *x11, *wayland;
    uint32_t window_system;
    void *display, *config, *surface;
    void *wayland_window;
    void *(*get_proc_address)(const char *);
    void *(*get_display)(void *);
    unsigned (*initialize)(void *, int *, int *);
    unsigned (*terminate)(void *);
    unsigned (*bind_api)(unsigned);
    unsigned (*choose_config)(void *, const int *, void **, int, int *);
    unsigned (*get_config_attribute)(void *, void *, int, int *);
    void *(*create_context)(void *, void *, void *, const int *);
    unsigned (*destroy_context)(void *, void *);
    void *(*create_window_surface)(void *, void *, uintptr_t, const int *);
    unsigned (*destroy_surface)(void *, void *);
    unsigned (*make_current)(void *, void *, void *, void *);
    unsigned (*swap_buffers)(void *, void *);
    unsigned (*swap_interval)(void *, int);
    void *(*wl_egl_window_create)(void *, int, int);
    void (*wl_egl_window_destroy)(void *);
    void (*wl_egl_window_resize)(void *, int, int, int, int);
};

s_gl_platform *gl_platform_open(uint32_t window_system, void *display, gl_platform_log log, void *log_context)
{
    s_gl_platform *p = (s_gl_platform *)calloc(1, sizeof(s_gl_platform));
    if (p == 0)
        return 0;
    p->log = log;
    p->log_context = log_context;
    p->window_system = window_system;
    p->egl = dlopen("libEGL.so.1", RTLD_NOW | RTLD_LOCAL);
    p->gl = dlopen("libOpenGL.so.0", RTLD_NOW | RTLD_LOCAL);
    if (p->gl == 0)
        p->gl = dlopen("libGL.so.1", RTLD_NOW | RTLD_LOCAL);
    load(p->egl, "eglGetProcAddress", &p->get_proc_address);
    load(p->egl, "eglGetDisplay", &p->get_display);
    load(p->egl, "eglInitialize", &p->initialize);
    load(p->egl, "eglTerminate", &p->terminate);
    load(p->egl, "eglBindAPI", &p->bind_api);
    load(p->egl, "eglChooseConfig", &p->choose_config);
    load(p->egl, "eglGetConfigAttrib", &p->get_config_attribute);
    load(p->egl, "eglCreateContext", &p->create_context);
    load(p->egl, "eglDestroyContext", &p->destroy_context);
    load(p->egl, "eglCreateWindowSurface", &p->create_window_surface);
    load(p->egl, "eglDestroySurface", &p->destroy_surface);
    load(p->egl, "eglMakeCurrent", &p->make_current);
    load(p->egl, "eglSwapBuffers", &p->swap_buffers);
    load(p->egl, "eglSwapInterval", &p->swap_interval);
    if (p->get_proc_address == 0 || p->get_display == 0 || p->initialize == 0 || p->terminate == 0 || p->bind_api == 0 ||
        p->choose_config == 0 || p->get_config_attribute == 0 || p->create_context == 0 || p->destroy_context == 0 ||
        p->create_window_surface == 0 || p->destroy_surface == 0 || p->make_current == 0 || p->swap_buffers == 0 ||
        p->swap_interval == 0) {
        log(log_context, "gl: no libEGL.so.1\n");
        gl_platform_close(p);
        return 0;
    }
    const bool wayland = window_system == k_gpu_window_system_wayland, x11 = window_system == k_gpu_window_system_xlib;
    void *(*get_platform_display)(unsigned, void *, const int *) = 0;
    void *address = p->get_proc_address("eglGetPlatformDisplayEXT");
    memcpy(&get_platform_display, &address, sizeof(address));
    if (get_platform_display != 0 && (wayland || x11))
        p->display = get_platform_display(wayland ? 0x31D8u /* PLATFORM_WAYLAND */ : 0x31D5u /* PLATFORM_X11 */, display, 0);
    if (p->display == 0)
        p->display = p->get_display(wayland || x11 ? display : 0);
    int major = 0, minor = 0;
    if (p->display == 0 || !p->initialize(p->display, &major, &minor) || !p->bind_api(0x30A2 /* OPENGL_API */)) {
        log(log_context, "gl: EGL has no OpenGL on this display\n");
        p->display = 0;
        gl_platform_close(p);
        return 0;
    }
    // an X11 window takes only a configuration of its own visual: the display's default (window_linux.c)
    int visual = 0;
    if (x11) {
        p->x11 = dlopen("libX11.so.6", RTLD_NOW | RTLD_LOCAL);
        int (*default_screen)(void *) = 0;
        void *(*default_visual)(void *, int) = 0;
        unsigned long (*visual_id)(void *) = 0;
        load(p->x11, "XDefaultScreen", &default_screen);
        load(p->x11, "XDefaultVisual", &default_visual);
        load(p->x11, "XVisualIDFromVisual", &visual_id);
        if (default_screen != 0 && default_visual != 0 && visual_id != 0)
            visual = (int)visual_id(default_visual(display, default_screen(display)));
    }
    const int wanted[] = { 0x3033 /* SURFACE_TYPE */, wayland || x11 ? 4 /* WINDOW_BIT */ : 0,
                           0x3040 /* RENDERABLE_TYPE */, 8 /* OPENGL_BIT */,
                           0x3024 /* RED_SIZE */, 8, 0x3023 /* GREEN_SIZE */, 8, 0x3022 /* BLUE_SIZE */, 8, k_egl_none };
    void *configs[128];
    int count = 0;
    p->choose_config(p->display, wanted, configs, 128, &count);
    for (int pass = 0; pass < 2 && p->config == 0; pass++) {
        for (int i = 0; i < count && p->config == 0; i++) {
            int id = 0, red = 0, alpha = 0;
            p->get_config_attribute(p->display, configs[i], 0x302E /* NATIVE_VISUAL_ID */, &id);
            p->get_config_attribute(p->display, configs[i], 0x3024, &red);
            p->get_config_attribute(p->display, configs[i], 0x3021 /* ALPHA_SIZE */, &alpha);
            // an opaque window: Wayland blends a surface that has alpha with what is behind it
            if (pass == 1 || (red == 8 && (visual != 0 ? id == visual : alpha == 0)))
                p->config = configs[i];
        }
    }
    if (p->config == 0) {
        log(log_context, "gl: EGL has no configuration for OpenGL and this window\n");
        gl_platform_close(p);
        return 0;
    }
    if (wayland) {
        p->wayland = dlopen("libwayland-egl.so.1", RTLD_NOW | RTLD_LOCAL);
        load(p->wayland, "wl_egl_window_create", &p->wl_egl_window_create);
        load(p->wayland, "wl_egl_window_destroy", &p->wl_egl_window_destroy);
        load(p->wayland, "wl_egl_window_resize", &p->wl_egl_window_resize);
    }
    return p;
}

void gl_platform_close(s_gl_platform *p)
{
    if (p == 0)
        return;
    if (p->display != 0) {
        gl_window_detach(p);
        p->terminate(p->display);
    }
    void *libraries[] = { p->wayland, p->x11, p->gl }; // (libEGL stays: drivers keep threads and handlers in it)
    for (void *library : libraries)
        if (library != 0)
            dlclose(library);
    free(p);
}

void *gl_platform_function(s_gl_platform *p, const char *name)
{
    void *address = p->gl != 0 ? dlsym(p->gl, name) : 0;
    return address != 0 ? address : p->get_proc_address(name);
}

s_gl_context *gl_context_create(s_gl_platform *p, s_gl_context *share, int major, int minor, bool debug)
{
    p->bind_api(0x30A2);
    const int attributes[] = { 0x3098 /* MAJOR_VERSION */, major, 0x30FB /* MINOR_VERSION */, minor,
                               0x30FC /* CONTEXT_FLAGS_KHR */, debug ? 1 : 0,
                               major * 10 + minor >= 32 ? 0x30FD /* OPENGL_PROFILE_MASK (3.2) */ : k_egl_none, 1 /* core */,
                               k_egl_none };
    void *context = p->create_context(p->display, p->config, share != 0 ? share->context : 0, attributes);
    s_gl_context *c = context != 0 ? (s_gl_context *)calloc(1, sizeof(s_gl_context)) : 0;
    if (c != 0)
        c->context = context;
    else if (context != 0)
        p->destroy_context(p->display, context);
    return c;
}

void gl_context_destroy(s_gl_platform *p, s_gl_context *c)
{
    if (c == 0)
        return;
    p->destroy_context(p->display, c->context);
    free(c);
}

bool gl_context_make_current(s_gl_platform *p, s_gl_context *c, bool on_window)
{
    p->bind_api(0x30A2); // each thread's own setting
    void *surface = c != 0 && on_window ? p->surface : 0;
    return p->make_current(p->display, surface, surface, c != 0 ? c->context : 0) != 0;
}

bool gl_window_attach(s_gl_platform *p, uintptr_t window, uint32_t width, uint32_t height)
{
    gl_window_detach(p);
    uintptr_t native = window;
    if (p->window_system == k_gpu_window_system_wayland) {
        if (p->wl_egl_window_create == 0 || p->wl_egl_window_destroy == 0 || p->wl_egl_window_resize == 0) {
            p->log(p->log_context, "gl: no libwayland-egl.so.1\n");
            return false;
        }
        p->wayland_window = p->wl_egl_window_create((void *)window, (int)width, (int)height);
        native = (uintptr_t)p->wayland_window;
    }
    p->surface = native != 0 ? p->create_window_surface(p->display, p->config, native, 0) : 0;
    if (p->surface != 0)
        return true;
    p->log(p->log_context, "gl: EGL makes no surface for the window\n");
    gl_window_detach(p);
    return false;
}

void gl_window_detach(s_gl_platform *p)
{
    if (p->surface != 0)
        p->destroy_surface(p->display, p->surface);
    if (p->wayland_window != 0)
        p->wl_egl_window_destroy(p->wayland_window);
    p->surface = p->wayland_window = 0;
}

void gl_window_resize(s_gl_platform *p, uint32_t width, uint32_t height)
{
    if (p->wayland_window != 0)
        p->wl_egl_window_resize(p->wayland_window, (int)width, (int)height, 0, 0);
}

bool gl_window_size(s_gl_platform *, uint32_t *, uint32_t *) { return false; }

void gl_window_swap_interval(s_gl_platform *p, int interval) { p->swap_interval(p->display, interval); }

bool gl_window_swap(s_gl_platform *p) { return p->surface != 0 && p->swap_buffers(p->display, p->surface) != 0; }

void gl_platform_sleep(uint32_t milliseconds) { usleep(milliseconds * 1000u); }

#endif
#endif
