// Keyboard and mouse prompt keys ("keycaps"), ported from ODST Reloaded: a menu prompt's key drawn as a square frame
// in Halo 3's menu blue over a faint fill of it, with the key's name in capitals in Conduit. The text formatter
// (tu/interfacelibxbox/user_interface_text.cpp) writes one private-use character per key; the font cache
// (tu/blamlibxbox/font_cache.cpp) lays it out from the baked strikes (keycaps_pack.h, port/tools/keycaps), and
// the renderer (tu/graphicslibxbox/rasterizer_text.cpp) draws it at the screen's resolution
// (port_ui_hd_keycap_glyph, port/probe/extra/hd_text_atlas.cpp).
#pragma once
#include "../runtime/port_abi.h"

#ifdef __cplusplus
extern "C" {
#endif

enum e_port_keycap_color {
    k_keycap_silver, k_keycap_green, k_keycap_red, k_keycap_blue, k_keycap_gold, k_keycap_color_count
};

// A private-use character encodes both the resolved binding and its action color. Every color draws the same blue
// keycap of the menus (port/tools/keycaps/generate_keycap.py); the color stays in the character so callers keep their
// meaning.
enum { k_keycap_first = 0xe800, k_keycap_stride = 128 };
// The character of the key a binding label names ("Enter", "F1", "Esc": port_input_kbm_control_label), or 0 when the
// pack has no key for it (the caller writes the label as text instead).
PORT_MS_ABI unsigned port_keycap_character(const char *label, enum e_port_keycap_color color);
// Native s_font_character immediately followed by packed ARGB4444 pixels: the baked strike nearest
// `line_height`, used for layout and as a fallback if the font atlas is unavailable.
PORT_MS_ABI const void *port_keycap_record(unsigned character, int line_height);
// The binding a keycap character names (0 for any other character). Its key is drawn with the label in capitals.
PORT_MS_ABI const char *port_keycap_label(unsigned character);

#ifdef __cplusplus
}
#endif
