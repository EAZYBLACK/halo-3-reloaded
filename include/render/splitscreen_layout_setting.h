#ifndef RENDER_SPLITSCREEN_LAYOUT_SETTING_H
#define RENDER_SPLITSCREEN_LAYOUT_SETTING_H

// PC: the Split-Screen Layout setting ([display] splitscreen_layout, HALO3_SPLITSCREEN_LAYOUT; live: Start Menu >
// Settings > Gameplay / HUD): stacked (Halo 3's own), side by side, or auto (side by side on displays of 21:9 or wider).
//
// A side-by-side view is half the screen's width and its full height. It is drawn as the single-player view is, without
// the multisampled targets retail gives its split-screen views, and takes view type 3's render targets. Retail uses type
// 3 for its 3/4-width two-player views, which only the 1152x640 frame has: the targets are made side by side at every
// other size, and at 1152x640 if the setting asks for it as they are made (there, a later change to side by side waits
// for the next start or resolution change).
//
// Side by side, three players have player 1's view on the left half, a side-by-side view, and players 2 and 3 in the quarters
// on the right, one above the other. Four players are left as they are.
//
// PC only: include and call these inside #if !defined(_XBOX) || defined(__clang__).

// Whether view type 3's render targets are the side-by-side view's (rasterizer_render_targets.cpp).
extern "C" bool rasterizer_render_targets_side_by_side(void);
// Whether the setting asks for side-by-side views on this display, and whether two or three players' views (`count`) are laid
// out that way (render_cameras.cpp).
extern "C" bool splitscreen_side_by_side_wanted(void);
extern "C" bool splitscreen_side_by_side(long count);
// Whether view `screen` of `count` is then half the screen's width and its full height: both of two, the first of three.
extern "C" bool splitscreen_full_height_view(long count, long screen);

#endif // RENDER_SPLITSCREEN_LAYOUT_SETTING_H
