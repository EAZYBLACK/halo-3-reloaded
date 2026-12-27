"""Run the menu sizing and focus logic against the main and lobby layouts."""
from pathlib import Path
import subprocess
import tempfile

ui = Path(__file__).resolve().parents[3] / "tu/interfacelibxbox"
lobby = (ui / "gui_screen_pregame_lobby.cpp").read_text()
lists = (ui / "c_gui_list_widget.cpp").read_text()

# Only the underlying widget tree, skin creation and data source are simulated.
source = r"""
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"Failed: %s\n",#x); std::exit(1); } } while (0)
#include <cmath>
#include <initializer_list>
using std::min;
using std::max;
#define list_minimum min
#define list_maximum max
#define runtime_bounds current_bounds
#define gui_skin_reference_index skin_index
#define gui_widget_add_child_widget gui_widget_append_child
#define animation_collection_reference_index animation_definition_index
#define render_depth_bias font
enum { NONE = -1, _gui_text, _gui_list_item, _gui_text_widget = _gui_text,
       _gui_list_item_widget = _gui_list_item };
struct real_rectangle2d { float x0, x1, y0, y1; };
struct s_runtime_core_widget_definition {
    real_rectangle2d authored_bounds, current_bounds;
    long animation_definition_index, font;
};
struct s_list_item_widget_block { float y, scale; };
struct s_tag_block { long count; s_list_item_widget_block *address; };
struct s_gui_skin_definition {} skin;
auto *tag_get(int, long) { return &skin; }
struct c_gui_widget {
    int m_type = -1;
    s_runtime_core_widget_definition m_definition{};
    c_gui_widget *child = nullptr, *next = nullptr;
    auto *get_core_definition() { return &m_definition; }
    auto *get_children() { return child; }
    auto *get_next() { return next; }
    void init(float top, float bottom, float scale) {
        m_definition.authored_bounds = {0, 0, top, bottom};
        m_definition.current_bounds = {0, 0, top * scale, bottom * scale};
    }
};
using c_gui_bitmap_widget = c_gui_widget;
struct c_gui_list_item_widget : c_gui_widget {
    c_gui_widget label, bar;
    long index;
    long get_list_item_index() { return index; }
    void set_list_item_index(long i) { index = i; }
    auto *get_child_bitmap_widget(int) { return &bar; }
    void initialize(const s_list_item_widget_block *block) {
        m_type = _gui_list_item;
        float y = block->y, s = block->scale;
        init(y, 0, s); // Only the origin is specified on the item itself.
        child = &label;
        label.m_type = _gui_text;
        label.next = &bar;
        label.init(y+2, y+35, s);
        bar.init(y, y+25, s);
    }
    void create_and_add_children_from_skin_definition(const s_gui_skin_definition *, long, short) {}
};
struct c_gui_screen_widget {
    c_gui_list_item_widget extra;
    auto *create_list_item_widget(const s_list_item_widget_block *) { return &extra; }
    void transfer_focus_to_list(void *, long, bool, bool) {}
};
struct c_gui_data {
    long count;
    long get_current_item_count() { return count; }
};
struct c_gui_list_widget : c_gui_widget {
    struct { s_tag_block list_items; long skin_index = 1, rows = 0; } m_definition;
    c_gui_data data;
    c_gui_screen_widget screen;
    long m_focused_item_index = 0, m_scroll_position = 0;
    bool scrolls_horizontally() { return false; }
    auto *get_parent_screen() { return &screen; }
    auto *get_data() { return &data; }
    long get_selectable_item_count() { return data.count; }
    long get_focused_element_handle() { return m_focused_item_index; }
    long get_item_count(bool all) {
        long n = 0;
        for (auto *c = child; c; c = c->next) ++n;
        return all ? n : min(n, data.count - m_scroll_position);
    }
    bool set_focused_item_index(long, bool);
};
void gui_widget_append_child(c_gui_widget *list, c_gui_widget *row) {
    auto **p = &list->child;
    while (*p) p = &(*p)->next;
    *p = row;
}
"""
a = lobby.index("static void lobby_fit_row(")
source += lobby[a:lobby.index("\n#endif", a)]
a = lists.index("bool c_gui_list_widget::set_focused_item_index(")
source += lists[a:lists.index("\n}", a)+2]
source += r"""
// apart_pitch: the expected pitch of the rows above a last row set apart (which keeps its place), 0 with none.
void check(std::initializer_list<float> offsets, float scale, bool extra, float apart_pitch = 0, bool below = false) {
    c_gui_list_widget list;
    c_gui_list_item_widget rows[8];
    s_list_item_widget_block blocks[8];
    long n = 0;
    for (float y : offsets) {
        blocks[n] = {y, scale};
        rows[n].set_list_item_index(n);
        rows[n].initialize(&blocks[n]);
        gui_widget_append_child(&list, &rows[n++]);
    }
    list.m_definition.list_items = {n, blocks};
    list.data.count = n + extra;
    fit_extra_menu_option(&list, below);
    fit_extra_menu_option(&list, below); // no duplicate on a repeated request
    CHECK(list.get_item_count(true) == list.data.count);
    CHECK(list.set_focused_item_index(list.data.count-1, false));
    CHECK(list.m_scroll_position == 0);
    CHECK(list.set_focused_item_index(0, false));
    CHECK(list.m_scroll_position == 0);
    const bool apart = extra && apart_pitch > 0;
    const float step = blocks[n-1].y - blocks[n-2].y;
    const float end = blocks[n-1].y + 25 + (extra && below ? step : 0.f);
    const float pitch = apart ? apart_pitch : (end - blocks[0].y) / list.data.count;
    const float inset = extra && !below ? max(0.f, (pitch - 25) * .5f) : 0.f;
    float prev = blocks[0].y;
    long i = 0;
    for (auto *c = list.child; c; c = c->next, ++i) {
        auto *row = static_cast<c_gui_list_item_widget *>(c);
        const auto &bar = row->bar.m_definition;
        const auto &label = row->label.m_definition;
        CHECK(row->index == i);
        CHECK(bar.authored_bounds.y0 >= prev - 0.001f);
        CHECK(bar.authored_bounds.y1 > bar.authored_bounds.y0);
        const float top = extra && below ? (i < n ? blocks[i].y : blocks[n-1].y + step)
                        : apart && i == n ? blocks[n-1].y : extra ? blocks[0].y + i*pitch + inset : blocks[i].y;
        if (apart && i == n) // the rows above end clear of the gap over Start Game (from 103, 6 above it)
            CHECK(prev <= blocks[n-1].y - 6 + 0.001f);
        CHECK(std::fabs(bar.authored_bounds.y0 - top) < 0.001f);
        CHECK(std::fabs(bar.current_bounds.y0-bar.authored_bounds.y0*scale) < 0.001f);
        CHECK(std::fabs(bar.current_bounds.y1-bar.authored_bounds.y1*scale) < 0.001f);
        CHECK(std::fabs(label.current_bounds.y1-label.current_bounds.y0-33*scale) < 0.001f);
        CHECK(std::fabs(label.current_bounds.y0+10.5f*scale-
                         (bar.current_bounds.y0+bar.current_bounds.y1)*0.5f) < 0.001f);
        prev = bar.authored_bounds.y1;
    }
    CHECK(std::fabs(prev - (apart ? end : end - inset)) < 0.001f);
}
int main() {
    for (float scale : {0.75f, 1.f, 1.5f, 2.f, 2.25f})
        for (bool extra : {false, true}) {
            check({-32,0,25,50,75,100}, scale, extra, 0, true); // main menu, Quit below
            check({0,26,52,109}, scale, extra, 103.f/4);    // matchmaking: Start Game set apart
            check({0,26,52,78,109}, scale, extra, 103.f/5); // campaign and Custom Games: Start Game set apart
        }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "ui_menu_rows"
    subprocess.run(["clang++", "-std=c++17", "-Wno-multichar", "-x", "c++", "-", "-o", exe],
                   input=source, text=True, check=True)
    subprocess.run([exe], check=True)
