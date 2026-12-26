"""Exercise the menu mouse picker without a renderer or game data."""
from pathlib import Path
import subprocess
import tempfile

mouse = (Path(__file__).resolve().parents[2] / "probe/extra/ui_mouse.cpp").read_text()

# Supply only the widget tree and projected corners. Use the game's actual
# rectangle collection, sibling spacing, clipping and selection code.
source = r"""
#include <cmath>
#include <cstdio>
#include <initializer_list>
enum { _gui_list, _gui_list_item, _gui_screen, _gui_bitmap, _gui_text,
       _gui_list_widget = _gui_list, _gui_list_item_widget = _gui_list_item,
       _gui_screen_widget = _gui_screen, _gui_bitmap_widget = _gui_bitmap,
       _gui_text_widget = _gui_text, _controller0 = 0, _unload_as_submenu = 0,
       _animation_state_unload_as_submenu = _unload_as_submenu };
struct real_point2d { float x, y; };
struct real_rectangle2d { float x0, x1, y0, y1; };
using rectangle2d = real_rectangle2d;
struct pointer_hit { rectangle2d viewport; real_point2d point; };
struct s_gui_widget_render_data {
    real_point2d corners[4];
    real_point2d *vertex = corners;
};
struct { float i; } g_interface_authoring_to_target_dimensions_scaling;
struct c_gui_widget {
    int type = _gui_bitmap;
    bool enabled = true, visible = true;
    c_gui_widget *child = nullptr, *next = nullptr;
    real_rectangle2d bounds = {};
    struct { float alpha = 1; } color;
    c_gui_widget *get_children() { return child; }
    c_gui_widget *get_next() { return next; }
    c_gui_widget *get_animated_state() { return this; }
    int get_type() { return type; }
    bool get_enabled() { return enabled; }
    bool should_render(void *) { return visible; }
    void get_current_bounds(real_rectangle2d *out) { *out = bounds; }
    void assemble_render_data(s_gui_widget_render_data *data, const rectangle2d *, int, bool, bool, bool) {
        const float s = g_interface_authoring_to_target_dimensions_scaling.i;
        for (int i = 0; i < 4; ++i)
            data->corners[i] = {s * (i & 2 ? bounds.x1 : bounds.x0),
                                s * (i & 1 ? bounds.y1 : bounds.y0)};
    }
};
struct c_gui_list_widget : c_gui_widget {
    int scroll = 0, count = 9;
    bool non_interactive() { return false; }
    bool is_submenu_that_needs_disposal() { return false; }
    bool is_animation_active(int) { return false; }
    bool has_active_submenu() { return false; }
    int get_scroll_position() { return scroll; }
    int get_selectable_item_count() { return count; }
};
struct c_gui_list_item_widget : c_gui_widget {
    int index;
    bool can_receive_focus() { return true; }
    int get_list_item_index() { return index; }
};
struct c_gui_text_widget : c_gui_widget {};
bool measure_text_ink(c_gui_text_widget *text, const pointer_hit &, rectangle2d &ink) {
    s_gui_widget_render_data data;
    text->assemble_render_data(&data, nullptr, 0, true, true, true);
    ink = {data.corners[0].x, data.corners[3].x, data.corners[0].y, data.corners[3].y};
    return true;
}
c_gui_widget *row_face(c_gui_list_item_widget *) { return nullptr; }
bool contains(c_gui_widget *, const pointer_hit &) { return false; }
"""
source += mouse[mouse.index("struct rect2f {"):mouse.index("// Measure a text widget")]
source += mouse[mouse.index("struct list_item_geometry {"):mouse.index("struct indicator_hit {")]
source += r"""
int main() {
    c_gui_list_widget list;
    c_gui_list_item_widget items[9];
    c_gui_widget art[9];
    list.type = _gui_list;
    list.child = items;
    for (int i = 0; i < 9; ++i) {
        // Blam Network slots specify just an offset from the list origin.
        float x = 100 + 140 * (i % 3), y = 80 + 88 * (i / 3);
        items[i].type = _gui_list_item;
        items[i].index = i;
        items[i].bounds = {x, 100, y, 80};
        items[i].child = &art[i];
        items[i].next = i == 8 ? nullptr : &items[i + 1];
        art[i].bounds = {x, x + 116, y, y + 64};
    }
    int errors = 0;
    for (float s : {1.f, 0.75f, 1.5f, 2.f}) {
        g_interface_authoring_to_target_dimensions_scaling.i = s;
        auto check = [&](int slot, float dx, float dy, int expected) {
            const auto &b = items[slot].bounds;
            pointer_hit hit = {{0, 1152*s, 0, 640*s}, {(b.x0+dx)*s, (b.y0+dy)*s}};
            auto *item = find_row(&list, hit);
            int actual = item ? item->index : -1;
            if (actual != expected) {
                if (errors++ < 12)
                    std::printf("scale %g slot %d at %g,%g expected %d got %d\n",
                                s, slot, dx, dy, expected, actual);
            }
        };
        for (int i = 0; i < 9; ++i)
            check(i, 58, 32, i);
        for (int i = 0; i < 9; ++i) {
            check(i, 1, 1, i);
            check(i, 115, 63, i);
            check(i, 128, 32, -1);
            check(i, 58, 76, -1);
        }
        // A partial last page can end with a text-only navigation tile.
        c_gui_text_widget arrow;
        arrow.type = _gui_text;
        arrow.bounds = art[7].bounds;
        arrow.bounds.y0 += 12;
        items[7].child = &arrow;
        list.scroll = 3;
        list.count = 11;
        check(7, 58, 32, 7);
        check(7, 58, 76, -1);
        check(8, 58, 32, -1);
        items[7].child = &art[7];
        list.scroll = 0;
        list.count = 9;
        items[4].enabled = false;
        check(4, 58, 32, -1);
        items[4].enabled = true;
        art[8].visible = false;
        check(8, 58, 32, -1);
        // A normal positive-sized row can provide its own hit area.
        auto saved = items[8].bounds;
        items[8].bounds = art[8].bounds;
        check(8, 58, 32, 8);
        items[8].bounds = saved;
        art[8].visible = true;
    }
    return errors != 0;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "ui_mouse_grid"
    subprocess.run(["clang++", "-std=c++17", "-x", "c++", "-", "-o", exe],
                   input=source, text=True, check=True)
    subprocess.run([exe], check=True)
