#ifndef RENDER_SPLITSCREEN_LAYOUT_SETTING_H
#define RENDER_SPLITSCREEN_LAYOUT_SETTING_H

// PC: the Two-Player Split setting ([display] splitscreen_layout, HALO3_SPLITSCREEN_LAYOUT; live: Start Menu >
// Settings > Gameplay / HUD): stacked (Halo 3's own), side by side, or auto (side by side on displays wider than 16:9).
//
// A side-by-side view is half the screen's width and its full height. It is drawn as the single-player view is, without
// the multisampled targets retail gives its split-screen views, and takes view type 3's render targets. Retail uses type
// 3 for its 3/4-width two-player views, which only the 1152x640 frame has: the targets are made side by side at every
// other size, and at 1152x640 if the setting asks for it as they are made (there, a later change to side by side waits
// for the next start or resolution change). Three and four players are left as they are.
//
// PC only: include and call these inside #if !defined(_XBOX) || defined(__clang__).

// Whether view type 3's render targets are the side-by-side view's (rasterizer_render_targets.cpp).
extern "C" bool rasterizer_render_targets_side_by_side(void);
// Whether the setting asks for side-by-side views on this display, and whether `count` players' views are (render_cameras.cpp).
extern "C" bool splitscreen_side_by_side_wanted(void);
extern "C" bool splitscreen_side_by_side(long count);

#endif // RENDER_SPLITSCREEN_LAYOUT_SETTING_H
