#ifndef RENDER_SCREEN_POSTPROCESS_SETTINGS_H
#define RENDER_SCREEN_POSTPROCESS_SETTINGS_H

#include <stddef.h>

// Kept for tu/graphicslibxbox/rasterizer_dx9_dynamic_geometry.cpp, the one TU still on the old
// spelling (held by another pod); identical layout to c_screen_postprocess::s_settings, which is
// the real type. Remove once that TU renames to x_editable_settings.
struct s_apply_trinary_settings
{
    union { bool postprocess; bool enabled; };
    long display_alpha;
    long accum;
    long bloom_source;
    long accum_filter;
    long bloom;
    long bling;
    bool persist;
    long downsample;
    float postprocess_exposure;
    bool allow_debug_display;
    bool tone_curve;
    float tone_curve_white_point;
    unsigned char auto_exposure_lock;
    long debug_mode;
};

typedef char screen_postprocess_accum_offset[(offsetof(s_apply_trinary_settings, accum) == 8) ? 1 : -1];
typedef char screen_postprocess_bling_offset[(offsetof(s_apply_trinary_settings, bling) == 0x18) ? 1 : -1];
typedef char screen_postprocess_persist_offset[(offsetof(s_apply_trinary_settings, persist) == 0x1c) ? 1 : -1];
typedef char screen_postprocess_downsample_offset[(offsetof(s_apply_trinary_settings, downsample) == 0x20) ? 1 : -1];
typedef char screen_postprocess_tone_curve_offset[(offsetof(s_apply_trinary_settings, tone_curve) == 0x29) ? 1 : -1];
typedef char screen_postprocess_tone_curve_white_point_offset[(offsetof(s_apply_trinary_settings, tone_curve_white_point) == 0x2c) ? 1 : -1];
typedef char screen_postprocess_auto_exposure_lock_offset[(offsetof(s_apply_trinary_settings, auto_exposure_lock) == 0x30) ? 1 : -1];
typedef char screen_postprocess_settings_size[(sizeof(s_apply_trinary_settings) == 0x38) ? 1 : -1];

#endif
