#ifndef INCLUDE_TEXT_DRAW_STRING_TYPES_H
#define INCLUDE_TEXT_DRAW_STRING_TYPES_H

#include "text/font_id_types.h"
#include "interface/chud/utf32_types.h"
#include "math/real_math_types.h"
#include "cseries/cseries_wrapped.h"
#include "text/draw_string.h"
#include "interface/chud/chud_navpoints.h"
#include "interface/chud/chud_draw.h"

class c_font_cache_base;
struct s_font_character;
struct s_font_header;
enum e_text_style
{
    _text_style_plain = -1,
    _text_style_bold = 0,
    _text_style_italic,
    _text_style_condense,
    _text_style_underline,
    k_text_style_count
};

class c_draw_string {
    friend float chud_get_string_width(long, const wchar_t *);
    friend bool chud_build_text_geometry(s_widget_geometry *, const wchar_t *, long, unsigned char, float, const real_rectangle2d *);
    friend void subtitle_render();
    friend void cinematic_render(bool unused, bool render_titles);
    friend void closed_caption_render();
    friend short draw_string_get_line_height(c_draw_string *draw);
public:
    enum e_text_flags
    {
        _draw_text_wrap_horizontally_bit = 0,
        _draw_text_center_vertically_bit = 2,
        _draw_text_align_bottom_vertically_bit = 3,
        _draw_text_compute_bounds_only_bit = 4,
        _draw_text_precache_string_before_draw_bit = 5,
        _draw_text_use_saved_parse_state_bit = 6,
#if !defined(_XBOX) || defined(__clang__)
        _text_flag_hud_line_bounds = 7,
        k_text_flags_count = 8
#else
        k_text_flags_count = 7
#endif
    };

    c_draw_string();
    virtual ~c_draw_string() {}
    virtual bool draw(c_font_cache_base *font_cache, const char *string);
    virtual bool draw(c_font_cache_base *font_cache, const wchar_t *string);
    virtual bool draw(c_font_cache_base *font_cache, const utf32 *string);
    virtual bool predict_character(c_font_cache_base *font_cache, e_font_id font, utf32 character) = 0;
    virtual bool precache_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, const s_font_character **out_character) = 0;
    virtual void draw_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, unsigned long color, unsigned long shadow_color,
        float screen_left, float screen_top, float bitmap_xoffset, float bitmap_yoffset, float bitmap_width, float bitmap_height) {}

    void set_bounds(const rectangle2d *bounds);
    void set_font(e_font_id font);
    void set_shadow_color(const real_argb_color *color);
    void set_color_deprecated(const real_argb_color *color, bool allow_overbright);
    bool draw_more(c_font_cache_base *font_cache, const char *string);
    bool compute_utf32_string_bounds(c_font_cache_base *font_cache, const utf32 *string, rectangle2d *bounds, rectangle2d *cursor_bounds);
    bool compute_wchar_string_bounds(c_font_cache_base *font_cache, const wchar_t *string, rectangle2d *bounds, rectangle2d *cursor_bounds);
    bool precache_wchar_string_for_font(c_font_cache_base *font_cache, const wchar_t *string, e_font_id font);
    bool precache_utf32_string_for_font(c_font_cache_base *font_cache, const utf32 *string, e_font_id font);

    float get_scale() const { return m_scale; }
    float get_scale_internal() const { return m_scale * m_display_resolution_scale_adjustment; }
    void set_scale(float scale) { m_scale = scale; }
    void set_display_resolution_scale_adjustment(float scale) { m_display_resolution_scale_adjustment = scale; }
    long get_drop_shadow_style() const { return m_drop_shadow_style; }
    void set_style(e_text_style style) { m_style = style; }
    e_text_justification get_justification() const { return m_justification; }
    real_argb_color *get_color(real_argb_color *color) const { *color = m_color; return color; }

private:
    enum e_parse_string_state
    {
        _parsed_none = -1,
        _parsed_end_of_string = 0,
        _parsed_end_of_line,
        _parsed_end_of_column,
        _parsed_justification_change,
        _parsed_style_change,
        _parsed_font_change,
        _parsed_color_change,
        _parsed_character
    };

    struct s_parse_string_state
    {
        long string_index;
        const utf32 *string;
        long result;
        long previous_result;
        utf32 character;
        utf32 previous_character;
        e_font_id current_font;
        e_font_id previous_font;
        real_argb_color base_color;
        real_argb_color modifier_color;
        e_text_justification current_justification;
        e_text_justification previous_justification;
        bool can_line_break_before_current_character;
    };

    void adjust_bounds_for_vertical_alignment(c_font_cache_base *font_cache, const utf32 *string, real_rectangle2d *out_use_bounds, bool center, bool align_bottom);
    bool parse_string_new(e_font_id font_id, const utf32 *string, s_parse_string_state *parse_string_state);
    void parse_string(s_parse_string_state *parse_string_state);
    bool recache_font_header();

    struct s_line_results
    {
        float width;
        long length;
    };

    s_line_results build_one_line_of_text_to_draw(c_font_cache_base *font_cache, s_parse_string_state *parse_state, const real_rectangle2d *local_bounds, float scale);
    void draw_partial(c_font_cache_base *font_cache, s_parse_string_state *parse_state, long length);
    void text_bounds_draw_character(float screen_left, float screen_top, float bitmap_width, float bitmap_height);
    bool draw_internal(c_font_cache_base *font_cache, const utf32 *string);

public:
    c_flags<e_text_flags, long, k_text_flags_count> m_flags;
    e_font_id m_font_id;
    const s_font_header *m_styled_font_header;
    e_text_style m_style;
    e_text_justification m_justification;
    long m_drop_shadow_style;
    real_argb_color m_color;
    real_argb_color m_shadow_color;
    float m_scale;
    float m_display_resolution_scale_adjustment;
    short m_height_adjust;
    short m_tab_stop_count;
    long m_tab_stops[8];
    real_rectangle2d m_bounds;
    real_rectangle2d m_text_bounds;
    real_rectangle2d m_clip;
    real_point2d m_cursor;
    long m_permutation_proc;
    long m_permutation_context;
    short m_initial_indent;
    short m_paragraph_indent;
    s_parse_string_state m_saved_parse_state;
    short m_saved_tab_stop_index;
    short m_saved_line_count;
    short m_saved_tab_stop_line_count;
    short m_saved_maximum_tab_stop_line_count;
};

// The draw string the user interface measures and precaches text with: it predicts and
// precaches through the rasterizer glyph cache (the bodies it shares with
// c_rasterizer_draw_string) and draws nothing. March builds c_draw_string itself here.
class c_hardware_draw_string : public c_draw_string
{
public:
    __forceinline c_hardware_draw_string() {}
    virtual bool predict_character(c_font_cache_base *font_cache, e_font_id font, utf32 character);
    virtual bool precache_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, const s_font_character **out_character);
};
#endif
