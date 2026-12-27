#ifndef RASTERIZER_RASTERIZER_TEXT_H
#define RASTERIZER_RASTERIZER_TEXT_H

#include "interface/chud/utf32_types.h"
#include "text/font_id_types.h"
#include "rasterizer/simple_font_types.h"
#include "text/draw_string_types.h"
#include <string.h>

namespace simple_font
{
// bits of simple_font_render_text::flags
enum RenderFlags
{
    eHandleNone = 0,
    eHandleTab,
    eHandleNewline,
    eRenderSolid = 4,
    ePrintDown = 8,
    eRightJustify = 16
};

extern s_font_data g_font_6x10;
extern s_font_data g_font_4x6;
extern s_font_data *g_fonts[2];
extern s_font_data *g_activeFont;
extern s_simple_font_globals g_simple_font_globals;
}

// Functions defined in tu/graphicslibxbox/rasterizer_text.cpp.

extern "C" int rasterizer_text_cache_initialize(void);

class c_font_cache_base;
struct s_rasterizer_text_bitmap_slot;

extern "C" void rasterizer_text_cache_flush(void);
extern "C" void rasterizer_text_cache_dispose(void);
extern "C" void reset_hardware_character_array(void);
extern "C" int hardware_cache_find_character(c_font_cache_base *font_cache, unsigned long key);
extern "C" void rasterizer_text_initialize_bitmap_slot(struct s_rasterizer_text_bitmap_slot *slot);
extern "C" bool simple_font_begin_rendering(float scale, bool drop_shadow);
extern "C" void simple_font_render_text(simple_font::s_font_data *font, long pixelX, long pixelY, long pixelPitch, long flags,
    unsigned long color, const char *text, unsigned long charCount, bool apply_display_scalar_correction);

struct s_font_character;

extern "C" long hardware_cache_add_character( c_font_cache_base *font_cache, e_font_id font_id, utf32 utf_character,
    unsigned long character_key, long character_data_index, const s_font_character *font_character);

class c_rasterizer_texture_ref;

extern "C" void *rasterizer_texture_lock(const c_rasterizer_texture_ref &texture_ref, int overwrite, long *pitch);

// The draw string the simple debug font renders through: characters collect in a
// buffer that flushes to simple_font_render_text. March has no such class.
class c_simple_font_draw_string : public c_draw_string
{
public:
    // match: 0x4611d0: render_fullscreen_text keeps the base ctor call, vptr store and field clears inline; a plain inline ctor stays an out-of-line call
    __forceinline c_simple_font_draw_string() :
        m_color(0),
        m_x(0),
        m_y(0),
        m_count(0)
    {
        memset(m_characters, 0, sizeof(m_characters));
    }
    virtual bool draw(c_font_cache_base *font_cache, const char *string)
    {
        return c_draw_string::draw(font_cache, string);
    }
    virtual bool draw(c_font_cache_base *font_cache, const wchar_t *string)
    {
        return c_draw_string::draw(font_cache, string);
    }
    virtual bool draw(c_font_cache_base *font_cache, const utf32 *string);
    virtual bool predict_character(c_font_cache_base *font_cache, e_font_id font, utf32 character);
    virtual bool precache_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, const s_font_character **out_character);
    void render_and_flush_character_cache();

private:
    virtual void draw_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, unsigned long color, unsigned long shadow_color,
        float screen_left, float screen_top, float bitmap_xoffset, float bitmap_yoffset, float bitmap_width, float bitmap_height);

    unsigned long m_color;
    long m_x;
    long m_y;
    unsigned long m_count;
    char m_characters[256];
};
#endif // RASTERIZER_RASTERIZER_TEXT_H
