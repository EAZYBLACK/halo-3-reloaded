// graphicslibxbox/rasterizer_text.obj: from the records 0x18a118 0x18a1e8 0x18b558 0x191b20 0x191be8 0x191c80 0x191eb0 0x191ee0 0x191fa8 0x192118 0x454c38 0x454cb8 0x454d98 0x454e40 0x454f20 0x4550d0 0x4556f0 0x4556f8 0x4557b8 0x4557f8 0x455920 0x455a58 0x46a628 0x46a7f0 0x46ac20 0x46adf0 0x46aee0
// @compiler xdk6021
// @flags /TP /O2 /Oc
// @address 0x96bb2c ?g_crashed_thread_signal@@3PAVc_interlocked_long@@A
// @address 0x75042c g_aspect_ratio_scale
// @address 0x7e6bf8 g_rasterizer_sampler_filter_modes
// @address 0x1a5df8 rasterizer_device_set_sampler_filter_modes
// @address 0x199f40 ?predict_character@c_chud_draw_string@@UAA_NPAVc_font_cache_base@@W4e_font_id@@Uutf32@@@Z
// @address 0x199f40 ?predict_character@c_rasterizer_draw_string@@UAA_NPAVc_font_cache_base@@W4e_font_id@@Uutf32@@@Z
// @address 0x199f40 ?predict_character@c_hardware_draw_string@@UAA_NPAVc_font_cache_base@@W4e_font_id@@Uutf32@@@Z
// @address 0x19acc8 ?precache_character@c_hardware_draw_string@@UAA_NPAVc_font_cache_base@@W4e_font_id@@Uutf32@@PAPBUs_font_character@@@Z
// @address 0x4b644 ??_7c_hardware_draw_string@@6B@
// @address 0x233de8 ?draw_character@c_draw_string@@UAAXPAVc_font_cache_base@@W4e_font_id@@Uutf32@@KKMMMMMM@Z
// @address 0x19acc8 ?precache_character@c_rasterizer_draw_string@@UAA_NPAVc_font_cache_base@@W4e_font_id@@Uutf32@@PAPBUs_font_character@@@Z
// @address 0x1a1df8 ??0c_rasterizer_draw_string@@QAA@XZ
// @address 0x1992c0 ??0c_draw_string@@QAA@XZ
// @address 0x10dc ??_7c_simple_font_cache@@6B@
// @address 0x1d10f0 ?character_data_get_hardware_block_index@c_simple_font_cache@@UAAJW4e_character_data_index@@@Z
// @address 0x233de8 ?character_data_set_hardware_block_index@c_simple_font_cache@@UAAXW4e_character_data_index@@J@Z
// @address 0x233de8 ?character_data_hardware_block_touched@c_simple_font_cache@@UAAXW4e_character_data_index@@@Z
// @address 0x1c3400 ?get_pixels@c_simple_font_cache@@UAA_NW4e_font_id@@Uutf32@@PBUs_font_character@@PAG@Z
// @address 0x55a910 ?character_predict@c_simple_font_cache@@UAA_NW4e_font_id@@Uutf32@@@Z
// @address 0x481c10 ?character_load@c_simple_font_cache@@UAA_NW4e_font_id@@Uutf32@@_NPAKPAJPAPBUs_font_character@@@Z
// @address 0x19a010 rasterizer_text_cache_initialize
// @address 0x1a18c8 simple_font_begin_rendering
// @address 0x46c608 ?add_character_to_glyph_cache@c_rasterizer_draw_string@@AAAXPAVc_font_cache_base@@W4e_font_id@@Uutf32@@KKMMMMMM@Z

#include "multithreading/registered_thread_types.h"
#include "text/font_cache_lock.h"
#include "multithreading/synchronized_value.h"
#include "math/real_constant_pool_access.h"
#include "text/font_id_types.h"
#include "rasterizer/rasterizer_text_globals.h"
#include "text/draw_string_globals.h"
#include "rasterizer/rasterizer_sampler_filter_state.h"
#include "rasterizer/rasterizer_resource_definitions.h"
#include "rasterizer/rasterizer_main_globals.h"
#include "math/real_math_types.h"
#include "bitmaps/bitmap_data.h"
#include "bitmaps/bitmaps.h"
#include <xtl.h>
#include <string.h>
#include "interface/chud/chud_draw.h"
#include "interface/interface_constants.h"
#include "memory/lruv_cache.h"
#include "rasterizer/dx9/rasterizer_dx9_dynamic_geometry.h"
#include "rasterizer/rasterizer_text.h"
#include "rasterizer/rasterizer_states.h"
#include "interface/chud/utf32_types.h"
#include "rasterizer/rasterizer_text_glyph_cache_types.h"
#include "rasterizer/rasterizer_render_globals_types.h"
#include "rasterizer/rasterizer_vertex_screen_types.h"
#include "text/character_data_index_types.h"
#include "rasterizer/simple_font_types.h"
#include "text/font_character_types.h"
#include "text/font_cache_types.h"
#include "interface/chud/chud_draw_string.h"
#include "rasterizer/rasterizer_textures_cache.h"
#include "cseries/async_helpers_internal.h"
#include "cseries/pointer_utilities.h"
#include "text/rasterizer_draw_string_types.h"
#include "math/real_constant_pool_ten.h"
#include "rasterizer/rasterizer.h"
#include "rasterizer/rasterizer_sampler_texture_calls.h"
#include "objects/object_reference_types.h"
#include "render/views/player_view_types.h"
#include "rasterizer/rasterizer_vertex_definitions.h"
#include "render_methods/render_method_definitions.h"
#include "interface/user_interface_text_render.h"
#include "bitmaps/bitmap_formats.h"
#if !defined(_XBOX) || defined(__clang__)
#include "text/draw_string.h"
#include "text/font_package_types.h"
#include "../../port/probe/extra/hd_text_atlas.h"
#include "../../port/sdk/runtime/hd_font.h"
#include "../../port/sdk/input/keycap.h"
#endif

// @address 0x10a0 k_font_cache_vtable

struct s_widget_geometry;

// @address 0x7e0230 ?g_font_6x10@simple_font@@3Us_font_data@1@A
simple_font::s_font_data simple_font::g_font_6x10 = { false, 6, 10, 16, 32, 127, 1.0f, 128, 64, 0, -1, 0, 96, 64,
    ".............#.#............................#......#...#......................................#."
    "........#....#.#..........#..........##.....#.....#.....#.....................................#."
    "........#....#.#...#.#...####..#...##..#....#....#.......#....#.....#........................#.."
    "........#.........#####.#.#...#.#.#.#..#.........#.......#..#.#.#...#........................#.."
    "........#..........#.#...###...#.#...##..........#.......#...###..#####.......#####.........#..."
    "........#..........#.#....#.#...#.#.#..#.#.......#.......#..#.#.#...#.......................#..."
    "..................#####.####...#.#.##...#........#.......#....#.....#......................#...."
    "........#..........#.#....#...#...#..###.#........#.....#.................#...........#....#...."
    "...................................................#...#.................#................#....."
    "................................................................................................"
    "................................................................................................"
    ".###....#....###...###.....#..#####...##..#####..###...###.................................###.."
    "#...#..##...#...#.#...#...##..#......#........#.#...#.#...#.................#.......#.....#...#."
    "#...#...#.......#.....#..#.#..#.....#........#..#...#.#...#...#.....#.....##..#####..##.......#."
    "#.#.#...#.....##....##..#..#..####..####.....#...###...####.............##.............##....#.."
    "#...#...#....#........#.#####.....#.#...#...#...#...#.....#...............##..#####..##.....#..."
    "#...#...#...#.....#...#....#..#...#.#...#...#...#...#....#....#.....#.......#.......#..........."
    ".###...###..#####..###.....#...###...###...#.....###...##..........#........................#..."
    "................................................................................................"
    "................................................................................................"
    "................................................................................................"
    ".####...#...####...###..###...#####.#####..###..#...#..###....###.#...#.#.....#...#.##..#..###.."
    "#....#..#...#...#.#...#.#..#..#.....#.....#...#.#...#...#.......#.#..#..#.....#...#.##..#.#...#."
    "#.##.#.#.#..#...#.#.....#...#.#.....#.....#.....#...#...#.......#.#.#...#.....##.##.#.#.#.#...#."
    "#.##.#.#.#..####..#.....#...#.####..####..#..##.#####...#.......#.##....#.....##.##.#.#.#.#...#."
    "#.####.###..#...#.#.....#...#.#.....#.....#...#.#...#...#.......#.#.#...#.....#.#.#.#.#.#.#...#."
    "#.....#...#.#...#.#...#.#..#..#.....#.....#...#.#...#...#.......#.#..#..#.....#.#.#.#..##.#...#."
    ".######...#.####...###..###...#####.#......####.#...#..###..####..#...#.#####.#...#.#..##..###.."
    "................................................................................................"
    "................................................................................................"
    "...................................................................###..#......###.............."
    "####...###..####...###..#####.#...#.#...#.#...#.#...#.#...#.#####..#....#........#....#........."
    "#...#.#...#.#...#.#...#...#...#...#.#...#.#.#.#.#...#.#...#.....#..#.....#.......#...#.#........"
    "#...#.#...#.#...#.#.......#...#...#.#...#.#.#.#..#.#..#...#....#...#.....#.......#..#...#......."
    "####..#...#.####...###....#...#...#..#.#..#.#.#...#....###....#....#......#......#.............."
    "#.....#...#.#...#.....#...#...#...#..#.#...#.#...#.#....#....#.....#......#......#.............."
    "#.....#..##.#...#.#...#...#...#...#...#....#.#..#...#...#...#......#.......#.....#.............."
    "#......####.#...#..###....#....###....#....#.#..#...#...#...#####..#.......#.....#.............."
    "...................................................................###......#..###........######"
    "................................................................................................"
    "............#...............#.........###.......#..................#.....##....................."
    "..#.........#...............#........#..........#.......#......#...#......#....................."
    "...#........#...............#........#..........#..................#......#....................."
    ".......###..####...####..####..###..####...###..####...##.....##...#..#...#...##.#..####...###.."
    "..........#.#...#.#.....#...#.#...#..#....#...#.#...#...#......#...#.#....#...#.#.#.#...#.#...#."
    ".......####.#...#.#.....#...#.#####..#....#...#.#...#...#......#...##.....#...#.#.#.#...#.#...#."
    "......#...#.#...#.#.....#...#.#......#....#...#.#...#...#......#...#.#....#...#.#.#.#...#.#...#."
    ".......####.####...####..####..####..#.....####.#...#...#......#...#..#...#...#.#.#.#...#..###.."
    "..............................................#................#................................"
    "...........................................###..............###................................."
    ".....................................................................#....#....#................"
    ".........................#..........................................#.....#.....#..............."
    ".........................#..........................................#.....#.....#..............."
    "####...####.#.##...####..###..#...#.#...#.#...#.#...#.#...#.#####...#.....#.....#..............."
    "#...#.#...#.##..#.#......#....#...#.#...#.#.#.#..#.#..#...#....#...#......#......#...##..#......"
    "#...#.#...#.#......###...#....#...#..#.#..#.#.#...#...#...#...#.....#.....#.....#...#..##......."
    "#...#.#...#.#.........#..#....#...#..#.#...#.#...#.#..#...#..#......#.....#.....#..............."
    "####...####.#.....####....###..####...#....#.#..#...#..####.#####...#.....#.....#..............."
    "#.........#...............................................#..........#....#....#................"
    "#.........#............................................###......................................"
    "................................................................................................"
    "................................................................................................"
    "................................................................................................"
    "................................................................................................"
};

// @address 0x7e026c ?g_font_4x6@simple_font@@3Us_font_data@1@A
simple_font::s_font_data simple_font::g_font_4x6 = { false, 4, 6, 16, 32, 127, 1.0f, 128, 64, 0, -1, 0, 64, 36,
    ".....#..#.#.#.#..#..#....#..##...#..#...#.#...................#."
    ".....#..#.#.###..##...#.#.#.#...#....#...#...#................#."
    ".....#......#.#.##...#...##.....#....#..###.###.....###......#.."
    "............###..##.#...#.#.....#....#...#...#..............#..."
    ".....#......#.#.##....#.###......#..#...#.#.....##.......#..#..."
    ".................#..............................#..............."
    ".##..#..##..##....#.###..#..###..#...#............#.....#...##.."
    "#.#.##....#...#.#.#.#...#.....#.#.#.#.#..........#.......#....#."
    "#.#..#...#...#..###.##..##...##..#...##..#...#..#...###...#..#.."
    "#.#..#..#.....#...#...#.#.#..#..#.#...#..........#.......#......"
    "##..###.###.##....#.##...#...#...#...#...#..##....#.###.#....#.."
    "............................................#..................."
    "###..#..##...##.##..###.###..##.#.#.###...#.#.#.#...#.#.#.#..#.."
    "#.#.#.#.#.#.#...#.#.#...#...#...#.#..#....#.#.#.#...###.###.#.#."
    "#.#.###.##..#...#.#.##..##..#.#.###..#....#.##..#...###.#.#.#.#."
    "#...#.#.#.#.#...#.#.#...#...#.#.#.#..#..#.#.#.#.#...#.#.#.#.#.#."
    "###.#.#.##...##.##..###.#....##.#.#.###..#..#.#.###.#.#.#.#..#.."
    "................................................................"
    "##...#..##...##.###.#.#.#.#.#.#.#.#.#.#.###.##..#...##...#......"
    "#.#.#.#.#.#.#....#..#.#.#.#.#.#.#.#.#.#...#.#...#....#..#.#....."
    "##..#.#.##..###..#..#.#.#.#.###..#...#...#..#....#...#.........."
    "#...###.#.#...#..#..#.#.#.#.###.#.#..#..#...#.....#..#.........."
    "#....##.#.#.##...#..###..#..#.#.#.#..#..###.##....#.##.........."
    "...........................................................####."
    "##......#.........#.......#.....#....#...#..#....#.............."
    ".#......#.........#......#......#...........#....#.............."
    ".....##.##...##..##.###.###.###.##...#...#..#.#..#..###.##...#.."
    "....#.#.#.#.#...#.#.##...#..#.#.#.#..#...#..##...#..###.#.#.#.#."
    "....###.##...##..##..##..#....#.#.#..#...#..#.#..#..#.#.#.#..#.."
    "............................###.........##......................"
    ".............................................##..#..##..#.#....."
    ".................#...........................#...#...#.#.#......"
    "##...##.##...##.###.#.#.#.#.#.#.#.#.#.#.##..##...#...##........."
    "#.#.#.#.#....#...#..#.#.#.#.###..#..#.#..#...#...#...#.........."
    "##...##.#...##...##.###..#..###.#.#..#...##..##..#..##.........."
    "#.....#.............................#..........................."
};

// @address 0x750e38 ?g_fonts@simple_font@@3PAPAUs_font_data@1@A
simple_font::s_font_data *simple_font::g_fonts[2] = { &simple_font::g_font_4x6, &simple_font::g_font_6x10 };

extern "C" {
// @address 0x95fe50 g_font_globals

}


struct bitmap_data;

namespace {
class slot_texture_ref
{
public:
    // Mirrors c_rasterizer_texture_ref's payload: either a cache texture header
    // index (a small long) or the D3D texture pointer itself; 0 and -1 are none.
#ifdef HALO3_64BIT
    long datum_ref;
    __forceinline slot_texture_ref &operator=(const slot_texture_ref &other) { datum_ref = other.datum_ref; return *this; }
    __forceinline slot_texture_ref &operator=(const c_rasterizer_texture_ref &other) { datum_ref = other.get_datum_ref(); return *this; }
    __forceinline long get_datum_ref() const { return datum_ref; }
    __forceinline bool valid() const { return get_datum_ref() != 0 && get_datum_ref() != -1; }
    __forceinline D3DTexture *get_d3d_texture() const
    {
        long reference = datum_ref;
        bool valid = reference != 0 && reference != -1;
        return valid ? (D3DTexture *)(unsigned long long)(unsigned long)reference : 0;
    }
#else
    union
    {
        void *texture;
        long datum_ref;
    };
    __forceinline slot_texture_ref &operator=(const slot_texture_ref &other) { texture = other.texture; return *this; }
    __forceinline slot_texture_ref &operator=(const c_rasterizer_texture_ref &other) { datum_ref = other.get_datum_ref(); return *this; }
    __forceinline long get_datum_ref() const { return datum_ref; }
    __forceinline bool valid() const { return get_datum_ref() != 0 && get_datum_ref() != -1; }
    __forceinline D3DTexture *get_d3d_texture() const
    {
        long reference = datum_ref;
        bool valid = reference != 0 && reference != -1;
        return valid ? (D3DTexture *)texture : 0;
    }
#endif
};
class bitmap_texture_ref
{
public:
    bitmap_texture_ref() {}
    explicit bitmap_texture_ref(long datum_ref) { m_datum_ref = datum_ref; }
    bitmap_texture_ref(const bitmap_texture_ref &other) { m_datum_ref = other.m_datum_ref; }
    bitmap_texture_ref &operator=(bitmap_texture_ref other) { m_datum_ref = other.m_datum_ref; return *this; }
    long m_datum_ref;
};
}
// match: 0x481448: preserve the existing texture-reference assignment boundary;
// the canonical c_rasterizer_texture_ref changes native COFF register allocation.
struct s_rasterizer_text_bitmap_slot
{
    bool active;
    long glyph_width;
    long glyph_height;
    long characters_per_row;
    long first_character;
    long last_character;
    float scale;
    long texture_width;
    long texture_height;
    void *resource;
    slot_texture_ref texture_ref;
    long pitch;
    long width;
    long height;
    const unsigned char *pixels;
};
typedef char rasterizer_text_bitmap_slot_size[
    (sizeof(void *) != 4 || ((sizeof(s_rasterizer_text_bitmap_slot) == sizeof(simple_font::s_font_data)))) ? 1 : -1];
typedef char rasterizer_text_bitmap_slot_texture_offset[(sizeof(void *) != 4 || ((offsetof(s_rasterizer_text_bitmap_slot, texture_ref) == 0x28))) ? 1 : -1];

struct texture_bindings
{
    slot_texture_ref invalid;
    slot_texture_ref sampler;
};

// The font cache c_simple_font_draw_string::draw hands c_draw_string::draw. Its
// slots are c_font_cache_base's six, in the same order and with the same signatures;
// it does not derive from c_font_cache_base, whose object also holds the font cache
// scope lock. Every character is the simple font's fixed cell.
class c_simple_font_cache
{
public:
    c_simple_font_cache()
    {
        // match: 0x1a1800: draw clears the cell twice, six sth to 100(r1) in a ctr loop
        // and then three stw; the loop alone or the memset alone drops one of them.
        short *field = &m_simple_font_character.character_width;
        for (long count = 6; count != 0; count--)
            *field++ = 0;
        memset(&m_simple_font_character, 0, sizeof(m_simple_font_character));
    }
    virtual long character_data_get_hardware_block_index(e_character_data_index character_data_index) { return -1; }
    virtual void character_data_set_hardware_block_index(e_character_data_index character_data_index, long hardware_block_index) {}
    virtual void character_data_hardware_block_touched(e_character_data_index character_data_index) {}
    virtual bool get_pixels(e_font_id character_key, utf32 character_data_index, const s_font_character *character, unsigned short *pixel_buffer)
    {
        return false;
    }
    virtual bool character_predict(e_font_id font, utf32 character) { return true; }
    virtual bool character_load(
        e_font_id font, utf32 character, bool blocking, unsigned long *out_character_key, long *out_character_data_index, const s_font_character **out_character);
private:
    s_font_character m_simple_font_character;
};

#if !defined(_XBOX) || defined(__clang__)
static const s_font_character *native_character(long font, unsigned long character);
#endif

// The chud and rasterizer draw strings predict characters identically; the
// linker folded both virtuals onto one body at 0x18a118.
static __forceinline bool glyph_cache_predict_character(c_font_cache_base *font_cache, e_font_id font, utf32 character)
{
#if !defined(_XBOX) || defined(__clang__)
    if (native_character(font, character.character))
        return true;
#endif
    bool result = false;
    if (hardware_character_cache_globals.initialized)
    {
        long index = -1;
        if (g_font_globals.package_file_header && font >= 0 && (unsigned long)font < 16)
            index = g_font_globals.package_file_header->font_mapping[font];
        unsigned long key = -1;
        if (index != -1)
            key = (character.character & 0xffff) | (index << 16);
        if (hardware_cache_find_character(font_cache, key) != -1)
            return true;
        result = font_cache->character_predict(font, character);
    }
    return result;
}

bool c_rasterizer_draw_string::predict_character(c_font_cache_base *font_cache, e_font_id font, utf32 character)
{
    return glyph_cache_predict_character(font_cache, font, character);
}

bool c_chud_draw_string::predict_character(c_font_cache_base *font_cache, e_font_id font, utf32 character)
{
    return glyph_cache_predict_character(font_cache, font, character);
}

bool c_hardware_draw_string::predict_character(c_font_cache_base *font_cache, e_font_id font, utf32 character)
{
    return glyph_cache_predict_character(font_cache, font, character);
}

bool c_hardware_draw_string::precache_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, const s_font_character **out_character)
{
    return hardware_cache_load_character(font_cache, font, character, false, (long *)out_character, 0);
}

// @address 0x1a1b90 ?precache_character@c_simple_font_draw_string@@UAA_NPAVc_font_cache_base@@W4e_font_id@@Uutf32@@PAPBUs_font_character@@@Z
bool c_simple_font_draw_string::precache_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, const s_font_character **out_character)
{
    return font_cache->character_load(font, character, false, NULL, NULL, out_character);
}

// @address 0x46ba50 rasterizer_text_cache_flush
void rasterizer_text_cache_flush(void)
{
    c_font_cache_base font_cache;
    if (hardware_character_cache_globals.initialized)
    {
        for (int index = 0; index < 512; index++)
        {
            if (hardware_character_cache_globals.hardware_character_data[index].character_key != 0xffffffff)
                hardware_cache_free_character(&font_cache, index);
        }
    }
    reset_hardware_character_array();
}

// @address 0x46bad0 rasterizer_text_cache_dispose
void rasterizer_text_cache_dispose(void)
{
    int tr11;
    if (hardware_character_cache_globals.initialized)
    {
        rasterizer_text_cache_flush();
        bitmap_delete(hardware_character_cache_globals.bitmap);
        hardware_character_cache_globals.initialized = false;
        tr11 = hardware_character_cache_globals.hardware_format != 0 && hardware_character_cache_globals.hardware_format != -1;
        if ((unsigned int)(tr11 & 255) != 0)
            hardware_character_cache_globals.hardware_format = -1;
    }
    int remaining = 2;
    simple_font::s_font_data **slots = simple_font::g_fonts;
    do {
        simple_font::s_font_data *slot = *slots;
        if (slot->installed)
        {
            bitmap_delete((bitmap_data *)slot->bitmap);
            tr11 = slot->handle != 0 && slot->handle != -1;
            if ((unsigned int)(tr11 & 255) != 0)
                slot->handle = -1;
            slot->bitmap = 0;
            slot->installed = false;
        }
        remaining = remaining - 1;
        slots = slots + 1;
    } while ((unsigned int)remaining != 0);
}

// @address 0x46bbb0 reset_hardware_character_array
void reset_hardware_character_array(void)
{
    for (int i = 0; i < 512; i++) {
        s_hardware_character *entry = &hardware_character_cache_globals.hardware_character_data[i];
        memset(entry, 0, sizeof(*entry));
        entry->character_key = 0xffffffff;
        entry->character_data_index = -1;
        entry->prev_character_index = -1;
        entry->next_character_index = -1;
    }
    memset(hardware_character_cache_globals.hash_buckets, -1, sizeof(hardware_character_cache_globals.hash_buckets));
    hardware_character_cache_globals.read_index = 0;
    hardware_character_cache_globals.write_index = 0;
    hardware_character_cache_globals.x0 = 1;
    hardware_character_cache_globals.y0 = 1;
    hardware_character_cache_globals.maximum_character_height = 0;
}

static inline bool rasterizer_text_entry_is_free(const s_hardware_character *entry)
{
    if (entry->character_data_index != -1)
        return false;
    return true;
}

// @address 0x46bc58 hardware_cache_find_character
int hardware_cache_find_character(c_font_cache_base *font_cache, unsigned long key)
{
    int result = -1;
    if (hardware_character_cache_globals.initialized)
    {
        if (g_font_globals.emergency_mode)
        {
            for (int index = 0; index < 512; index++)
            {
                s_hardware_character *entry = &hardware_character_cache_globals.hardware_character_data[index];
#ifdef HALO3_64BIT
                if (entry->font_character != 0 && entry->character_key == key && rasterizer_text_entry_is_free(entry))
#else
                if (entry->font_character != 0 && entry->character_key == key && rasterizer_text_entry_is_free(entry))
#endif
                {
                    result = index;
                    break;
                }
            }
        }
        else
        {
            result = ((short *)hardware_character_cache_globals.hash_buckets)[((key >> 16) + key * 59) & 511];
            while (result != -1)
            {
                s_hardware_character *entry = &hardware_character_cache_globals.hardware_character_data[result];
                if (entry->character_key == key)
                    break;
                result = entry->next_character_index;
            }
        }
    }
    return result;
}

class c_interlocked_long;

// @address 0x46bd38 hardware_cache_load_character
extern "C" bool hardware_cache_load_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, bool blocking, long *out_character, long *out_hardware_character_index)
{
#if !defined(_XBOX) || defined(__clang__)
    // Measuring native text never decodes or uploads a fallback bitmap.
    if (out_character && !out_hardware_character_index)
        if (const s_font_character *metrics = native_character(font, character.character))
        {
            *(const s_font_character **)out_character = metrics;
            return true;
        }
#endif
#ifdef HALO3_64BIT
    const s_font_character *value_ptr = 0;
#else
    long value = 0;
#endif
    long index = -1;
    bool result = false;
    if (hardware_character_cache_globals.initialized)
    {
        long font_index = -1;
        if (g_font_globals.package_file_header && font >= 0 && (unsigned long)font < 16)
            font_index = g_font_globals.package_file_header->font_mapping[font];
        unsigned long key = -1;
        if (font_index != -1)
            key = (character.character & 0xffff) | (font_index << 16);
        index = hardware_cache_find_character(font_cache, key);
        if (index == -1)
        {
            unsigned long found_key;
            long found_data_index;
            union
            {
                long as_value;
                const s_font_character *as_character;
            } out_font_character;
            if (font_cache->character_load(font, character, blocking, &found_key, &found_data_index, &out_font_character.as_character))
            {
                if (found_key != key)
                    index = hardware_cache_find_character(font_cache, found_key);
                if (index == -1)
                {
                    long thread_index = g_registered_thread_index;
                    // match: 0x46bd38: the volatile member read preserves memory access order
                    if (g_thread_owning_device.peek() == thread_index)
                        index = hardware_cache_add_character(font_cache, font, character, found_key,
                            found_data_index, out_font_character.as_character);
                    else if (!out_hardware_character_index)
                    {
#ifdef HALO3_64BIT
                        value_ptr = out_font_character.as_character;
#else
                        value = out_font_character.as_value;
#endif
                        result = true;
                    }
                }
            }
        }
        if (index != -1)
        {
            s_hardware_character *entry = &hardware_character_cache_globals.hardware_character_data[index];
            if (!g_font_globals.emergency_mode)
                font_cache->character_data_hardware_block_touched((e_character_data_index)entry->character_data_index);
#ifdef HALO3_64BIT
            value_ptr = entry->font_character;
#else
            value = (long)entry->font_character;
#endif
            result = true;
        }
    }
    if (out_hardware_character_index)
        *out_hardware_character_index = index;
    if (out_character)
    {
#ifdef HALO3_64BIT
        *(const s_font_character **)out_character = value_ptr;
#else
        *out_character = value;
#endif
    }
    return result;
}

static __forceinline real_rectangle2d *set_rectangle2d_corners(real_rectangle2d *rectangle, float x0, float x1, float y0, float y1)
{
    rectangle->x0 = x0;
    rectangle->x1 = x1;
    rectangle->y0 = y0;
    rectangle->y1 = y1;
    return rectangle;
}

// @address 0x19b380 ?draw_character@c_chud_draw_string@@EAAXPAVc_font_cache_base@@W4e_font_id@@Uutf32@@KKMMMMMM@Z
void c_chud_draw_string::draw_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, unsigned long color, unsigned long shadow_color, float screen_left,
    float screen_top, float bitmap_xoffset, float bitmap_yoffset, float bitmap_width, float bitmap_height)
{
    long index;
#if !defined(_XBOX) || defined(__clang__)
    const bool native = native_character(font, character.character) != NULL;
    if (native || hardware_cache_load_character(font_cache, font, character, true, 0, &index))
    {
        real_rectangle2d texture;
        texture.x0 = native ? bitmap_xoffset : (float)hardware_character_cache_globals.hardware_character_data[index].x0 + bitmap_xoffset;
        texture.y0 = native ? bitmap_yoffset : (float)hardware_character_cache_globals.hardware_character_data[index].y0 + bitmap_yoffset;
#else
    if (hardware_cache_load_character(font_cache, font, character, true, 0, &index))
    {
        const s_hardware_character *hardware = &hardware_character_cache_globals.hardware_character_data[index];
        real_rectangle2d texture;
        texture.x0 = (float)hardware->x0 + bitmap_xoffset;
        texture.y0 = (float)hardware->y0 + bitmap_yoffset;
#endif
        texture.x1 = texture.x0 + bitmap_width;
        texture.y1 = texture.y0 + bitmap_height;
        real_rectangle2d position;
        position.x0 = screen_left;
        position.y0 = screen_top;
        position.x1 = position.x0 + bitmap_width;
        position.y1 = position.y0 + bitmap_height;
        long pixels = (long)(position.x1 - position.x0);
        if (pixels <= 0)
            return;
        if (position.x1 < m_pixel_clip.x0 || position.x0 > m_pixel_clip.x1 || position.y1 < m_pixel_clip.y0 || position.y0 > m_pixel_clip.y1)
            return;
        real_rectangle2d fraction;
        set_rectangle2d_corners(&fraction, real_constant_pool_zero(), real_constant_pool_one(),
            real_constant_pool_zero(), real_constant_pool_one());
        if (position.x0 < m_pixel_clip.x0)
            fraction.x0 = (m_pixel_clip.x0 - position.x0) / (position.x1 - position.x0);
        if (position.x1 > m_pixel_clip.x1)
            fraction.x1 = (m_pixel_clip.x1 - position.x0) / (position.x1 - position.x0);
        if (position.y0 < m_pixel_clip.y0)
            fraction.y0 = (m_pixel_clip.y0 - position.y0) / (position.y1 - position.y0);
        if (position.y1 > m_pixel_clip.y1)
            fraction.y1 = (m_pixel_clip.y1 - position.y0) / (position.y1 - position.y0);
        set_rectangle2d_corners(&texture,
            texture.x0 + fraction.x0 * (texture.x1 - texture.x0),
            texture.x0 + fraction.x1 * (texture.x1 - texture.x0),
            texture.y0 + fraction.y0 * (texture.y1 - texture.y0),
            texture.y0 + fraction.y1 * (texture.y1 - texture.y0));
        set_rectangle2d_corners(&position,
            position.x0 + fraction.x0 * (position.x1 - position.x0),
            position.x0 + fraction.x1 * (position.x1 - position.x0),
            position.y0 + fraction.y0 * (position.y1 - position.y0),
            position.y0 + fraction.y1 * (position.y1 - position.y0));
#if !defined(_XBOX) || defined(__clang__)
        if (native)
        {
            port_hud_queue_character(m_widget_geometry, font, character.character, &texture, &position, m_character_scale);
            return;
        }
#endif
        chud_widget_geometry_add_character(m_widget_geometry, &texture, &position, m_character_scale);
    }
}

// @address 0x481d60 ?predict_character@c_simple_font_draw_string@@UAA_NPAVc_font_cache_base@@W4e_font_id@@Uutf32@@@Z
bool c_simple_font_draw_string::predict_character(c_font_cache_base *font_cache, e_font_id font, utf32 character)
{
    return font_cache->character_load(font, character, false, NULL, NULL, NULL);
}

bool c_simple_font_cache::character_load(
    e_font_id font, utf32 character, bool blocking, unsigned long *out_character_key, long *out_character_data_index, const s_font_character **out_character)
{
    m_simple_font_character.character_width = (short)(int)((float)simple_font::g_activeFont->char_width * simple_font::g_activeFont->char_scale);
    m_simple_font_character.packed_size = 0;
    m_simple_font_character.bitmap_width = (short)(int)((float)simple_font::g_activeFont->char_width * simple_font::g_activeFont->char_scale);
    int h = simple_font::g_activeFont->char_height;
    float sc = simple_font::g_activeFont->char_scale;
    m_simple_font_character.initial_offset = 0;
    m_simple_font_character.bitmap_origin_y = 0;
    m_simple_font_character.bitmap_height = (short)(int)((float)h * sc);
    if (out_character_key)
        *out_character_key = (unsigned long)-1;
    if (out_character_data_index)
        *out_character_data_index = -1;
    if (out_character == 0)
        return true;
    *out_character = &m_simple_font_character;
    return true;
}

// @address 0x46c5c8 ?draw_character@c_rasterizer_draw_string@@EAAXPAVc_font_cache_base@@W4e_font_id@@Uutf32@@KKMMMMMM@Z
void c_rasterizer_draw_string::draw_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, unsigned long color,
    unsigned long shadow_color, float screen_left, float screen_top, float bitmap_xoffset, float bitmap_yoffset, float bitmap_width, float bitmap_height)
{
    long adjusted_shadow_color = (long)shadow_color;
    if ((adjusted_shadow_color & 0xff000000) > (color & 0xff000000))
    {
        long merged_shadow_color = (color & 0xff000000) | (adjusted_shadow_color & 0xffffff);
        shadow_color = (unsigned long)merged_shadow_color;
    }
    add_character_to_glyph_cache(font_cache, font, character, color, shadow_color, screen_left, screen_top, bitmap_xoffset, bitmap_yoffset, bitmap_width, bitmap_height);
}

c_rasterizer_draw_string::c_rasterizer_draw_string() :
    c_draw_string(),
    m_rotation_origin(),
    m_rotation_angle_radians(0.0f),
    m_sine_rotation_angle(0.0f),
    m_cosine_rotation_angle(1.0f),
    m_use_shader_system(false),
    m_glyph_cache()
{
    m_rotation_origin.x = 0.0f;
    m_rotation_origin.y = 0.0f;
}

// @address 0x481d58 ?draw@c_rasterizer_draw_string@@UAA_NPAVc_font_cache_base@@PB_W@Z
bool c_rasterizer_draw_string::draw(c_font_cache_base *font_cache, const wchar_t *string)
{
    return this->c_draw_string::draw(font_cache, string);
}

// @address 0x8b8efc ?g_simple_font_globals@simple_font@@3Us_simple_font_globals@1@A
simple_font::s_simple_font_globals simple_font::g_simple_font_globals;

extern "C" int rasterizer_text_cache_initialize(void)
{
    int result = 1;
    if (g_rasterizer_device != 0)
    {
        bitmap_data *resource = (bitmap_data *)RtlAllocateHeap(GetProcessHeap(), 0, 48);
        if (resource != 0)
        {
            bitmap_2d_initialize(resource, 0x200, 0x200, 0, _bitmap_format_a4r4g4b4_font, 48, 0, 0);
            memset(&hardware_character_cache_globals, 0, sizeof(hardware_character_cache_globals));
            c_rasterizer_texture_ref texture_ref = c_rasterizer_texture_ref::allocate(resource);
            int handle = texture_ref.get_datum_ref();
            bool valid = handle != 0 && handle != -1;
            if (!valid)
                result = 0;
            else
            {
                // match: 0x8b8efc: volatile pointer cast preserves memory access order
                ((volatile bitmap_data *)resource)->internal_hardware_format = handle;
                // match: 0x8b8efc: volatile pointer cast preserves memory access order
                ((volatile bitmap_data *)resource)->flags |= FLAG(_bitmap_hardware_format_is_tracked_externally_bit);
                hardware_character_cache_globals.bitmap = resource;
                hardware_character_cache_globals.hardware_format = handle;
                hardware_character_cache_globals.one_over_bitmap_width = real_constant_pool_one() / (float)resource->width;
                hardware_character_cache_globals.one_over_bitmap_height = real_constant_pool_one() / (float)resource->height;
            }
        }
        else
            result = 0;
    }
    reset_hardware_character_array();
    if ((unsigned char)result != 0)
        hardware_character_cache_globals.initialized = 1;
    unsigned int count = 2;
    simple_font::s_font_data **slot = simple_font::g_fonts;
    do
    {
        rasterizer_text_initialize_bitmap_slot((s_rasterizer_text_bitmap_slot *)*slot);
        count--;
        slot++;
    }
    while (count != 0);
    simple_font::g_simple_font_globals.render_drop_shadow = false;
    return result;
}


struct D3DTexture;
static __forceinline c_rasterizer_texture_ref rasterizer_text_slot_make_ref(long texture)
{
    c_rasterizer_texture_ref ref;
    ref = c_rasterizer_texture_ref(texture);
    return ref;
}
// @address 0x481448 rasterizer_text_initialize_bitmap_slot
extern "C" void rasterizer_text_initialize_bitmap_slot(s_rasterizer_text_bitmap_slot *slot)
{
    if (!slot->active && g_rasterizer_device)
    {
        short height = (short)slot->texture_height;
        short width = (short)slot->texture_width;
        bitmap_data *bitmap = (bitmap_data *)RtlAllocateHeap(GetProcessHeap(), 0, sizeof(bitmap_data));
        if (bitmap)
            bitmap_2d_initialize(bitmap, width, height, 0, _bitmap_format_ay8, 48, 0, 0);
        slot->resource = bitmap;
        if (bitmap)
        {
            slot->texture_ref = c_rasterizer_texture_ref::allocate(bitmap);
            if (slot->texture_ref.valid())
            {
                // match: 0x481448: retain the texture-reference assignment boundary for register allocation.
                (bitmap_texture_ref &)((bitmap_data *)slot->resource)->internal_hardware_format =
                    bitmap_texture_ref(slot->texture_ref.get_datum_ref());
                ((bitmap_data *)slot->resource)->flags |= FLAG(_bitmap_hardware_format_is_tracked_externally_bit);
                long *pitch = &slot->pitch;
                unsigned char *destination = (unsigned char *)rasterizer_texture_lock(
                    rasterizer_text_slot_make_ref(slot->texture_ref.get_datum_ref()), 0, pitch);
                long index = 0;
                for (long y = 0; y < slot->height; ++y)
                {
                    for (long x = 0; x < slot->width; ++x)
                    {
                        *destination = slot->pixels[index++] == '#' ? 255 : 0;
                        if (x == slot->width - 1)
                        {
                            destination = destination - slot->width + *pitch;
                        }
                        ++destination;
                    }
                }
                D3DTexture *unlocked_texture = slot->texture_ref.get_d3d_texture();
                if (unlocked_texture)
                    D3DTexture_UnlockRect(unlocked_texture, 0);
            }
        }
        slot->active = true;
    }
}
extern "C" bool simple_font_begin_rendering(float scale, bool drop_shadow)
{
    bool result = false;
    if (simple_font::g_activeFont->installed)
    {
        bool rendering = c_rasterizer_draw_string::begin_rendering();
        result = rendering;
        c_rasterizer_texture_ref texture_ref((long)simple_font::g_activeFont->handle);
        reinterpret_cast<rasterizer_sampler_texture_reference_call>(&c_rasterizer::set_sampler_texture)(0, texture_ref);
#if defined(_XBOX) && !defined(__clang__)
        // match: 0x1a18c8: 0.1f (+0x56c) and 10.0f load off one 0x82022850 base (one lis/addi); spelled literals take a lis each
        float minimum_scale = literal_10_0f[347];
        float maximum_scale = literal_10_0f[0];
#else
        float minimum_scale = 0.1f;
        float maximum_scale = 10.0f;
#endif
        float clamped_scale = minimum_scale;
        if (scale > clamped_scale)
        {
            clamped_scale = maximum_scale;
            if (scale < clamped_scale)
                clamped_scale = scale;
        }
        simple_font::g_activeFont->char_scale = clamped_scale;
        simple_font::g_simple_font_globals.render_drop_shadow = drop_shadow;
    }
    return result;
}

bool c_rasterizer_draw_string::draw(c_font_cache_base *font_cache, const utf32 *string)
{
    bool result = false;
    if (string && string->character)
    {
        unsigned char async_usable = ((g_crashed_thread_signal[k_thread_async_io].peek() - 1) == 0) ^ 1;
        if (async_usable && begin_rendering())
        {
        bool drawn = c_draw_string::draw(font_cache, string);
        bool flushed = render_and_flush_glyph_cache(font_cache);
        result = drawn & flushed;
        c_rasterizer_texture_ref texture;
        texture = c_rasterizer_texture_ref(-1);
        reinterpret_cast<rasterizer_sampler_texture_reference_call>(&c_rasterizer::set_sampler_texture)(0, texture);
        }
    }
    return result;
}

void c_rasterizer_draw_string::add_character_to_glyph_cache(c_font_cache_base *font_cache, e_font_id font, utf32 character, unsigned long color,
    unsigned long shadow_color, float screen_left, float screen_top, float bitmap_xoffset, float bitmap_yoffset, float bitmap_width, float bitmap_height)
{
    bool same_group = m_glyph_cache.font == font &&
        (unsigned long)m_glyph_cache.color == color &&
        (unsigned long)m_glyph_cache.shadow_color == shadow_color;
    if (m_glyph_cache.is_full() || !same_group)
    {
        render_and_flush_glyph_cache(font_cache);
        m_glyph_cache.font = font;
        m_glyph_cache.color = color;
        m_glyph_cache.shadow_color = shadow_color;
    }
    m_glyph_cache.glyphs[m_glyph_cache.count].character = character.character;
    m_glyph_cache.glyphs[m_glyph_cache.count].screen_left = screen_left;
    m_glyph_cache.glyphs[m_glyph_cache.count].screen_top = screen_top;
    m_glyph_cache.glyphs[m_glyph_cache.count].bitmap_xoffset = bitmap_xoffset;
    m_glyph_cache.glyphs[m_glyph_cache.count].bitmap_yoffset = bitmap_yoffset;
    m_glyph_cache.glyphs[m_glyph_cache.count].width = bitmap_width;
    m_glyph_cache.glyphs[m_glyph_cache.count].height = bitmap_height;
    m_glyph_cache.count++;
}

bool c_rasterizer_draw_string::render_and_flush_glyph_cache(c_font_cache_base *font_cache)
{
    bool success = true;
    if (m_glyph_cache.count > 0)
    {
        switch (get_drop_shadow_style())
        {
        case _shadow_none:
            break;
        case _shadow_drop:
            success &= render_glyph_drop_shadows(font_cache);
            break;
        case _shadow_outline:
            success &= render_glyph_outline_shadows(font_cache);
            break;
        default:
            break;
        }
        if (success)
            success &= render_glyphs(font_cache);
    }
    m_glyph_cache.reset();
    return success;
}

// @address 0x1a1c88 ?render_and_flush_character_cache@c_simple_font_draw_string@@QAAXXZ
void c_simple_font_draw_string::render_and_flush_character_cache()
{
    if ((long)m_count > 0)
    {
        m_characters[m_count] = 0;
        m_count++;
        simple_font_render_text(simple_font::g_activeFont, m_x, m_y, 0x400, 0, m_color, m_characters, m_count, true);
    }
    m_color = 0;
    m_y = 0;
    m_count = 0;
}

// @address 0x1a1bc0 ?draw_character@c_simple_font_draw_string@@EAAXPAVc_font_cache_base@@W4e_font_id@@Uutf32@@KKMMMMMM@Z
void c_simple_font_draw_string::draw_character(c_font_cache_base *font_cache, e_font_id font, utf32 character, unsigned long color,
    unsigned long shadow_color, float screen_left, float screen_top, float bitmap_xoffset, float bitmap_yoffset, float bitmap_width, float bitmap_height)
{
    long iy = (long)screen_top;
    bool unchanged = m_color == color && m_y == iy;
    if (m_count == 255 || !unchanged) {
        render_and_flush_character_cache();
        m_color = color;
        m_y = iy;
        m_x = (long)screen_left;
    }
    unsigned char text_character;
    if ((unsigned char)character.character < 32 || (unsigned char)character.character > 126)
        text_character = 63;
    else
        text_character = (unsigned char)character.character;
    m_characters[m_count] = text_character;
    m_count++;
}

extern "C" {
// @address 0x11bcc9f g_simple_font_scaling_initialized
bool g_simple_font_scaling_initialized;
// @address 0x11bd7b8 g_simple_font_vertex_scale
real_vector2d g_simple_font_vertex_scale;
// @address 0x11bd7c0 g_simple_font_inverse_viewport_width
float g_simple_font_inverse_viewport_width;
// @address 0x11bd7c4 g_simple_font_inverse_viewport_height
float g_simple_font_inverse_viewport_height;

// @address 0x8e688c g_screenspace_offset_x
// @address 0x8e6890 g_screenspace_offset_y
// @address 0x757504 g_screenspace_scale_x
// @address 0x757508 g_screenspace_scale_y
}

static __forceinline rectangle2d *rasterizer_text_set_rectangle2d(rectangle2d *rectangle, short y0, short x0, short x1, short y1)
{
    rectangle->y0 = y0;
    rectangle->x0 = x0;
    rectangle->x1 = x1;
    rectangle->y1 = y1;
    return rectangle;
}
// @address 0x481a40 simple_font_submit_vertices
extern "C" void simple_font_submit_vertices(rasterizer_vertex_screen *vertices, long vertex_count)
{
    if (!g_simple_font_scaling_initialized)
    {
        rectangle2d bounds;
        if (c_player_view::get_global_player_view())
        {
            bounds = c_player_view::get_global_player_view()->rasterizer_camera.window_pixel_bounds;
        }
        else
        {
            rasterizer_text_set_rectangle2d(&bounds, 0, 0, (short)c_rasterizer::render_globals.k_render_resolution_x, (short)c_rasterizer::render_globals.k_render_resolution_y);
        }
        calculate_aspect_ratio_scaling();
        g_simple_font_vertex_scale = g_aspect_ratio_scale;
        g_simple_font_scaling_initialized = true;
        g_simple_font_inverse_viewport_width = 1.0f / (float)(bounds.x1 - bounds.x0);
        g_simple_font_inverse_viewport_height = 1.0f / (float)(bounds.y1 - bounds.y0);
    }
    float scale_x = g_simple_font_inverse_viewport_width;
    float scale_y = g_simple_font_inverse_viewport_height;
    rasterizer_scale_screen_vertices(vertices, vertex_count, &g_simple_font_vertex_scale);
    float x_scale = scale_x * 2.0f;
    float y_scale = scale_y * 2.0f;
    float x_offset = scale_x * -0.0f;
    float y_offset = scale_y * 0.0f;
    long i = vertex_count - 1;
    if (i >= 0)
    {
        do
        {
            vertices[i].x = (vertices[i].x * g_screenspace_scale_x + g_screenspace_offset_x - 0.5f) * x_scale - 1.0f + x_offset;
            vertices[i].y = y_offset - ((vertices[i].y * g_screenspace_scale_y + g_screenspace_offset_y - 0.5f) * y_scale - 1.0f);
        } while (--i >= 0);
    }
    rasterizer_draw_quads(vertices, vertex_count / 4);
}

struct D3DTexture;
extern "C" {
// @address 0x858480 g_rasterizer_shared_shader_cache

}

static __forceinline const bitmap_data *rasterizer_text_bitmap_get()
{
    return hardware_character_cache_globals.initialized ? hardware_character_cache_globals.bitmap : NULL;
}

static __forceinline const c_rasterizer_texture_ref &rasterizer_text_texture_ref_get(slot_texture_ref &invalid)
{
    if (hardware_character_cache_globals.initialized)
        return *(const c_rasterizer_texture_ref *)&hardware_character_cache_globals.hardware_format;
#ifdef HALO3_64BIT
    invalid.datum_ref = -1;
#else
    invalid.texture = (void *)-1;
#endif
    return (const c_rasterizer_texture_ref &)invalid;
}

static __forceinline bool rasterizer_text_texture_ref_valid(const c_rasterizer_texture_ref &texture_ref)
{
    long reference = texture_ref.get_datum_ref();
    return reference != 0 && reference != -1;
}

// @address 0x1a1960 ?begin_rendering@c_rasterizer_draw_string@@SA_NXZ
bool c_rasterizer_draw_string::begin_rendering()
{
    const bitmap_data *bitmap = rasterizer_text_bitmap_get();
    texture_bindings bindings;
    c_rasterizer_texture_ref texture_ref = rasterizer_text_texture_ref_get(bindings.invalid);
    if (bitmap && bitmap->width > 0 && bitmap->height > 0 && rasterizer_text_texture_ref_valid(texture_ref))
    {
        D3DDevice_SetPixelShader(c_rasterizer::g_device, g_rasterizer_shared_shader_cache.pixel_shaders[0]);
        D3DDevice_SetVertexShader(c_rasterizer::g_device, g_rasterizer_shared_shader_cache.vertex_shaders[0]);
        bindings.sampler = texture_ref;
        reinterpret_cast<rasterizer_sampler_texture_reference_call>(&c_rasterizer::set_sampler_texture)(0, (const c_rasterizer_texture_ref &)bindings.sampler);
        c_rasterizer::set_sampler_address_mode(
            0, c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
        if (g_rasterizer_sampler_filter_modes[0] != c_rasterizer::_sampler_filter_bilinear)
        {
            g_rasterizer_sampler_filter_modes[0] = c_rasterizer::_sampler_filter_bilinear;
            rasterizer_device_set_sampler_filter_modes(c_rasterizer::g_device, 0, c_rasterizer::_sampler_filter_bilinear, c_rasterizer::_sampler_filter_bilinear);
        }
        float constants[4];
        constants[0] = 1.0f;
        constants[1] = 1.0f;
        constants[2] = 1.0f;
        constants[3] = c_rasterizer::get_render_target_alpha_multiplier(0);
        c_rasterizer::g_device->SetPixelShaderConstantF(1, constants, 1);
        if (c_rasterizer::g_current_alpha_blend_mode != c_rasterizer::_alpha_blend_alpha_blend)
        {
            c_rasterizer::g_current_alpha_blend_mode = c_rasterizer::_alpha_blend_alpha_blend;
            D3DDevice *device = c_rasterizer::g_device;
            D3DDevice_SetRenderState_AlphaBlendEnable(device, TRUE);
            D3DDevice_SetRenderState_BlendOp(device, D3DBLENDOP_ADD);
            D3DDevice_SetRenderState_SrcBlend(device, D3DBLEND_SRCALPHA);
            D3DDevice_SetRenderState_DestBlend(device, D3DBLEND_INVSRCALPHA);
        }
        D3DDevice_SetRenderState_CullMode(c_rasterizer::g_device, D3DCULL_NONE);
        D3DDevice_SetVertexDeclaration(c_rasterizer::g_device,
            rasterizer_get_vertex_declaration(_vertex_type_screen, _transfer_vertex_none, _entry_point_default));
        return true;
    }
    return false;
}
extern "C" {
}

static __forceinline utf32 rasterizer_text_make_utf32(long value)
{
    utf32 result = { value };
    return result;
}

static __forceinline void rasterizer_text_hash_insert(long index)
{
    s_hardware_character *entry = &hardware_character_cache_globals.hardware_character_data[index];
    long bucket = ((entry->character_key >> 16) + entry->character_key * 59) & 511;
    long head = ((short *)hardware_character_cache_globals.hash_buckets)[bucket];
    if (head != -1)
        hardware_character_cache_globals.hardware_character_data[head].prev_character_index = (short)index;
    entry->next_character_index = (short)head;
    entry->prev_character_index = -1;
    ((short *)hardware_character_cache_globals.hash_buckets)[bucket] = (short)index;
}

static __forceinline bool rasterizer_text_handle_valid(long handle)
{
    return handle != 0 && handle != -1;
}

static __forceinline D3DTexture *rasterizer_text_get_d3d_texture(long handle)
{
    D3DTexture *result = 0;
    if (rasterizer_text_handle_valid(handle))
    {
#ifdef HALO3_64BIT
        result = (D3DTexture *)(uintptr_t)(unsigned long)handle;
#else
        // The handle payload is either a cache texture header index or the D3D
        // texture pointer itself (c_rasterizer_texture_ref's union).
        union
        {
            long as_handle;
            D3DTexture *as_texture;
        } view;
        view.as_handle = handle;
        result = view.as_texture;
#endif
    }
    return result;
}

static __forceinline void rasterizer_text_texture_unlock(long handle)
{
    D3DTexture *d3d_texture = rasterizer_text_get_d3d_texture(handle);
    if (d3d_texture != 0)
        D3DTexture_UnlockRect(d3d_texture, 0);
}

#if !defined(_XBOX) || defined(__clang__)
static int rasterizer_text_hd_strike(const s_font_header *header, e_port_hd_font_family *family)
{
    const char *name = header->debug_name;
    if (!strncmp(name, "conduit-", 8))
    {
        name += 8;
        *family = PORT_HD_FONT_CONDUIT;
    }
    else if (!strncmp(name, "tvnord-", 7))
    {
        name += 7;
        *family = PORT_HD_FONT_TVNORD;
    }
    else
        return 0;
    int size = 0;
    while (*name >= '0' && *name <= '9' && size < 192)
        size = size * 10 + *name++ - '0';
    return *name == 0 && size <= 192 ? size : 0;
}

// A character HD text can draw: printable, and neither a private glyph (button icons, keycaps) nor a retail checkbox,
// whose frame is translucent.
static bool rasterizer_text_hd_character(unsigned long codepoint)
{
    return codepoint >= 0x20 && codepoint <= 0xffff && (codepoint < 0xe000 || codepoint > 0xf8ff) &&
        codepoint != 0x2610 && codepoint != 0x2611;
}

// HD text keeps the game's tracking, so a line is as long as the game drew it.
static float rasterizer_text_hd_tracking(e_port_hd_font_family family)
{
    return family == PORT_HD_FONT_CONDUIT ? k_port_hd_conduit_tracking : 0.0f;
}

// The fonts are immutable. Cache strike metrics by value on each layout thread so a
// queued string never depends on a pointer into the game's evictable character cache.
struct s_native_character
{
    s_font_character metrics;
    e_port_hd_font_family family;
    float advance;
    unsigned short strike, codepoint;
    short ascent;
    bool keycap, missing;
};

static const s_native_character *native_glyph(const s_font_header *header, unsigned long character)
{
    if (!header || character > 0xffff)
        return NULL;
    e_port_hd_font_family family = PORT_HD_FONT_CONDUIT;
    const bool keycap = character >= k_keycap_first && character < k_keycap_first + k_keycap_color_count * k_keycap_stride;
    if (!keycap && !rasterizer_text_hd_character(character))
        return NULL;
    const int strike = keycap ? header->ascending_height + header->descending_height :
        rasterizer_text_hd_strike(header, &family);
    if (strike <= 0 || strike > 192)
        return NULL;
    static __declspec(thread) s_native_character cache[256];
    s_native_character &entry = cache[(character + strike * 37 + family * 11) & 255];
    // Keycaps also use the strike's baseline. Different fonts can share a line height.
    if (entry.strike == strike && entry.family == family && entry.codepoint == character &&
        (!keycap || entry.ascent == header->ascending_height))
        return entry.missing ? NULL : &entry;
    s_font_character metrics = {};
    float advance = 0;
    if (keycap)
    {
        const void *record = port_keycap_record(character, strike);
        if (!record)
            return NULL;
        memcpy(&metrics, record, sizeof(metrics));
        metrics.packed_size = 0;
        const int asc = header->ascending_height;
        metrics.bitmap_origin_y = (short)MIN(asc, MAX(metrics.bitmap_height - header->descending_height,
            (5 * metrics.bitmap_height + 4 * asc + 5) / 10));
    }
    else
    {
        s_port_hd_glyph bounds;
        if (!port_hd_font_measure(family, character, (float)strike, &bounds, &advance))
        {
            // A missing outline will continue to use the game's bitmap for this face.
            entry.strike = (unsigned short)strike;
            entry.family = family;
            entry.codepoint = (unsigned short)character;
            entry.missing = true;
            return NULL;
        }
        metrics.bitmap_width = (short)bounds.width;
        metrics.bitmap_height = (short)bounds.height;
        metrics.initial_offset = (short)bounds.bearing_x;
        metrics.bitmap_origin_y = (short)bounds.bearing_y;
        advance = (advance + rasterizer_text_hd_tracking(family)) * strike;
        metrics.character_width = (short)(advance + 0.5f) - metrics.initial_offset;
    }
    entry.metrics = metrics;
    entry.advance = advance;
    entry.family = family;
    entry.strike = (unsigned short)strike;
    entry.codepoint = (unsigned short)character;
    entry.ascent = header->ascending_height;
    entry.keycap = keycap;
    entry.missing = false;
    return &entry;
}

static const s_font_character *native_character(long font, unsigned long character)
{
    const s_native_character *glyph = native_glyph(font_get_header(font), character);
    return glyph ? &glyph->metrics : NULL;
}

bool port_hd_text_spacing(const s_font_header *header, unsigned long previous, unsigned long character,
    s_port_hd_text_spacing *spacing)
{
    const s_native_character *glyph = native_glyph(header, character);
    if (!glyph || glyph->keycap)
        return false;
    const e_port_hd_font_family family = glyph->family;
    const int strike = glyph->strike;
    spacing->advance = glyph->advance;
    spacing->kerning = rasterizer_text_hd_character(previous)
        ? port_hd_font_kerning(family, previous, character) * strike
        : 0.0f;
    return true;
}

// A fallback tile can be a different size. Preserve the clipped fraction of each
// axis so a native measurement never samples outside the bitmap's bounds.
void port_text_bitmap_texels(long font, unsigned long character, long index, real_rectangle2d *texels)
{
    const s_hardware_character &tile = hardware_character_cache_globals.hardware_character_data[index];
    const s_font_character *metrics = native_character(font, character);
    const s_font_character *bitmap = tile.font_character;
    if (metrics && bitmap && metrics->bitmap_width > 0 && metrics->bitmap_height > 0)
    {
        const float sx = (float)bitmap->bitmap_width / metrics->bitmap_width;
        const float sy = (float)bitmap->bitmap_height / metrics->bitmap_height;
        texels->x0 = MAX(0.0f, texels->x0 * sx);
        texels->x1 = MIN((float)bitmap->bitmap_width, texels->x1 * sx);
        texels->y0 = MAX(0.0f, texels->y0 * sy);
        texels->y1 = MIN((float)bitmap->bitmap_height, texels->y1 * sy);
    }
    texels->x0 += tile.x0;
    texels->x1 += tile.x0;
    texels->y0 += tile.y0;
    texels->y1 += tile.y0;
}

D3DTexture *port_hd_place_glyph(long font, unsigned long character, float pixels_x, float pixels_y, bool pixel_grid,
    real_rectangle2d *position, const real_rectangle2d *texels, real_rectangle2d *uv)
{
    const s_native_character *glyph = native_glyph(font_get_header(font), character);
    if (!glyph)
        return NULL;
    const s_font_character &metrics = glyph->metrics;
    const float texel_width = texels->x1 - texels->x0;
    const float texel_height = texels->y1 - texels->y0;
    if (pixels_x <= 0 || pixels_y <= 0 || texel_width <= 0 || texel_height <= 0)
        return NULL;
    // The caller's units to a layout texel, and where the whole tile is (the layout may have clipped it).
    const float sx = (position->x1 - position->x0) / texel_width;
    const float sy = (position->y1 - position->y0) / texel_height;
    const float tile_x = position->x0 - texels->x0 * sx;
    const float tile_y = position->y0 - texels->y0 * sy;
    // The HD glyph in render target pixels.
    float x, y, w, h;
    D3DTexture *texture;
    if (glyph->keycap)
    {
        // The whole key at the pixel size of its baked tile on screen, drawn over that tile.
        const float px = metrics.bitmap_height * sy * pixels_y;
        const unsigned int height = px >= 192.0f ? 192 : (unsigned int)(px + 0.5f);
        const unsigned int width = (unsigned int)(metrics.bitmap_width * sx * pixels_x * height / px + 0.5f);
        texture = height ? port_ui_hd_keycap_glyph(character, width, height, uv) : NULL;
        if (!texture)
            return NULL;
        x = tile_x * pixels_x;
        y = tile_y * pixels_y;
        if (pixel_grid)
        {
            x = floorf(x + 0.5f);
            y = floorf(y + 0.5f);
        }
        w = (float)width;
        h = (float)height;
    }
    else
    {
        // The layout's pen and baseline: the glyph sits its bearing right of the pen, its top above the baseline.
        float pen = (tile_x - metrics.initial_offset * sx) * pixels_x;
        float baseline = (tile_y + metrics.bitmap_origin_y * sy) * pixels_y;
        int phase = 0;
        if (pixel_grid)
        {
            // A whole pixel baseline, and the pen's whole pixel with its phase, so every texel lands on one pixel. A pen
            // that rounds up to the next whole pixel takes it, at phase 0.
            const float whole = floorf(pen);
            phase = (int)((pen - whole) * k_port_hd_pen_phases + 0.5f);
            pen = whole + phase / k_port_hd_pen_phases;
            phase %= k_port_hd_pen_phases;
            baseline = floorf(baseline + 0.5f);
        }
        s_port_ui_hd_glyph hd;
        texture = port_ui_hd_text_glyph(glyph->family, glyph->strike * sx * pixels_x,
            glyph->strike * sy * pixels_y, phase, character, &hd, uv);
        if (!texture)
            return NULL;
        x = pen + hd.bearing_x;
        y = baseline - hd.bearing_y;
        w = (float)hd.width;
        h = (float)hd.height;
    }
    x /= pixels_x;
    y /= pixels_y;
    w /= pixels_x;
    h /= pixels_y;
    // Clip only the sides the layout clipped (a scrolling list, a text box); an outline may reach past its layout bounds.
    const float tile_x1 = metrics.bitmap_width, tile_y1 = metrics.bitmap_height;
    real_rectangle2d clipped;
    set_rectangle2d_corners(&clipped,
        texels->x0 > 0 ? MAX(position->x0, x) : x,
        texels->x1 < tile_x1 ? MIN(position->x1, x + w) : x + w,
        texels->y0 > 0 ? MAX(position->y0, y) : y,
        texels->y1 < tile_y1 ? MIN(position->y1, y + h) : y + h);
    if (clipped.x1 <= clipped.x0 || clipped.y1 <= clipped.y0)
        return NULL;
    const float du = (uv->x1 - uv->x0) / w, dv = (uv->y1 - uv->y0) / h;
    uv->x1 = uv->x0 + (clipped.x1 - x) * du;
    uv->y1 = uv->y0 + (clipped.y1 - y) * dv;
    uv->x0 += (clipped.x0 - x) * du;
    uv->y0 += (clipped.y0 - y) * dv;
    *position = clipped;
    return texture;
}
#endif

// @address 0x46bee8 hardware_cache_add_character
extern "C" long hardware_cache_add_character(
    c_font_cache_base *font_cache, e_font_id font_id, utf32 utf_character, unsigned long character_key, long character_data_index, const s_font_character *font_character)
{
    bool flushed = false;
    if (hardware_character_cache_globals.x0 + font_character->bitmap_width > 512)
    {
        hardware_character_cache_globals.x0 = 1;
        hardware_character_cache_globals.y0 += hardware_character_cache_globals.maximum_character_height;
        hardware_character_cache_globals.maximum_character_height = 0;
    }
    if (hardware_character_cache_globals.y0 + font_character->bitmap_height > 512)
    {
        hardware_character_cache_globals.x0 = hardware_character_cache_globals.y0 = 1;
        hardware_character_cache_globals.maximum_character_height = 0;
        for (;
             hardware_character_cache_globals.read_index != hardware_character_cache_globals.write_index;
             hardware_character_cache_globals.read_index = (hardware_character_cache_globals.read_index + 1) & 511)
        {
            s_hardware_character *hardware_character = &hardware_character_cache_globals.hardware_character_data[hardware_character_cache_globals.read_index];
            if (hardware_character->y0 > 0)
            {
                flushed = true;
                if (hardware_character->character_key != 0xffffffff)
                    hardware_cache_free_character(font_cache, hardware_character_cache_globals.read_index);
            }
            else
            {
                break;
            }
        }
    }
    if (font_character->bitmap_height + 1 > hardware_character_cache_globals.maximum_character_height)
    {
        long min_y = hardware_character_cache_globals.y0 + hardware_character_cache_globals.maximum_character_height;
        long max_y = hardware_character_cache_globals.y0 + font_character->bitmap_height;
        for (;
             hardware_character_cache_globals.read_index != hardware_character_cache_globals.write_index;
             hardware_character_cache_globals.read_index = (hardware_character_cache_globals.read_index + 1) & 511)
        {
            s_hardware_character *hardware_character = &hardware_character_cache_globals.hardware_character_data[hardware_character_cache_globals.read_index];
            if (hardware_character->y0 >= min_y && hardware_character->y0 < max_y)
            {
                flushed = true;
                if (hardware_character->character_key != 0xffffffff)
                    hardware_cache_free_character(font_cache, hardware_character_cache_globals.read_index);
            }
            else
            {
                break;
            }
        }
        hardware_character_cache_globals.maximum_character_height = font_character->bitmap_height + 1;
    }
    long next_index = (hardware_character_cache_globals.write_index + 1) & 511;
    if (next_index == hardware_character_cache_globals.read_index)
    {
        flushed = true;
        if (hardware_character_cache_globals.hardware_character_data[hardware_character_cache_globals.read_index].character_key != 0xffffffff)
            hardware_cache_free_character(font_cache, hardware_character_cache_globals.read_index);
        hardware_character_cache_globals.read_index = (hardware_character_cache_globals.read_index + 1) & 511;
    }
    s_hardware_character *hardware_character = &hardware_character_cache_globals.hardware_character_data[hardware_character_cache_globals.write_index];
    long hardware_character_index = hardware_character_cache_globals.write_index;
    if (!g_font_globals.emergency_mode)
        font_cache->character_data_set_hardware_block_index((e_character_data_index)character_data_index, hardware_character_cache_globals.write_index);
    hardware_character->character_key = character_key;
    hardware_character->character_data_index = character_data_index;
    hardware_character->font_character = font_character;
    hardware_character->x0 = (short)hardware_character_cache_globals.x0;
    hardware_character->y0 = (short)hardware_character_cache_globals.y0;
    rasterizer_text_hash_insert(hardware_character_index);
    unsigned short pixels[16384];
    if (font_cache->get_pixels((e_font_id)character_key, rasterizer_text_make_utf32(character_data_index), font_character, pixels))
    {
        c_rasterizer_texture_ref texture_ref(-1);
        reinterpret_cast<rasterizer_sampler_texture_reference_call>(&c_rasterizer::set_sampler_texture)(0, texture_ref);
        long flags = 0;
        void *base = 0;
        if (flushed)
            flags = 1;
        long pitch;
        texture_ref = c_rasterizer_texture_ref(hardware_character_cache_globals.hardware_format);
        base = rasterizer_texture_lock(texture_ref, flags, &pitch);
        if (base != 0)
        {
            rectangle2d dirty_rect;
            dirty_rect.x0 = (hardware_character->x0 - 1 > 0) ? (hardware_character->x0 - 1) : 0;
            dirty_rect.y0 = (hardware_character->y0 - 1 > 0) ? (hardware_character->y0 - 1) : 0;
            dirty_rect.x1 = (hardware_character->x0 + font_character->bitmap_width + 1 >
                                hardware_character_cache_globals.bitmap->width)
                ? hardware_character_cache_globals.bitmap->width
                : (hardware_character->x0 + font_character->bitmap_width + 1);
            dirty_rect.y1 = (hardware_character->y0 + font_character->bitmap_height + 1 >
                                hardware_character_cache_globals.bitmap->height)
                ? hardware_character_cache_globals.bitmap->height
                : (hardware_character->y0 + font_character->bitmap_height + 1);
            for (long y = dirty_rect.y0; y < dirty_rect.y1; y++)
            {
                for (long x = dirty_rect.x0; x < dirty_rect.x1; x++)
                {
                    void *pixel = offset_pointer(base, pitch * y);
                    pixel = offset_pointer(pixel, x * 2);
                    *(unsigned short *)pixel = 0;
                }
            }
            long y = 0;
            long source_index = 0;
            for (; y < font_character->bitmap_height; y++)
            {
                void *row_base = offset_pointer(base, pitch * (hardware_character->y0 + y));
                row_base = offset_pointer(row_base, hardware_character->x0 * 2);
                for (long x = 0; x < font_character->bitmap_width; x++)
                {
                    ((unsigned short *)row_base)[x] = pixels[source_index + x];
                }
                source_index += font_character->bitmap_width;
            }
            rasterizer_text_texture_unlock(hardware_character_cache_globals.hardware_format);
        }
    }
    hardware_character_cache_globals.x0 += font_character->bitmap_width + 1;
    hardware_character_cache_globals.write_index = (hardware_character_cache_globals.write_index + 1) & 511;
    return hardware_character_index;
}

// @rdata 0x82022578
static const float k_rasterizer_text_zero = 0.0f;
#if !defined(_XBOX) || defined(__clang__)
// port_hd_place_glyph puts a glyph on the pixel grid on whole render target pixels at one texel to a pixel, where
// filtering leaves it as sharp as it was drawn; this keeps it there through the scaling's float rounding. `corners` are
// in render target pixels.
static void rasterizer_text_snap_hd_glyph(rasterizer_vertex_screen *corners, const real_rectangle2d &uv)
{
    float texels_x, texels_y;
    port_ui_hd_atlas_texels(&uv, &texels_x, &texels_y);
    float width = corners[1].x - corners[0].x;
    float height = corners[3].y - corners[0].y;
    // A glyph stretched further than its rounding (another aspect ratio) keeps its size.
    if (fabsf(width - texels_x) <= 1.0f)
        width = texels_x;
    if (fabsf(height - texels_y) <= 1.0f)
        height = texels_y;
    const float x = floorf(corners[0].x + 0.5f);
    const float y = floorf(corners[0].y + 0.5f);
    corners[0].x = corners[3].x = x;
    corners[1].x = corners[2].x = x + width;
    corners[0].y = corners[1].y = y;
    corners[2].y = corners[3].y = y + height;
}
#endif

static __forceinline real_vector2d rasterizer_text_get_aspect_ratio_scaling()
{
    calculate_aspect_ratio_scaling();
    return g_aspect_ratio_scale;
}

// @address 0x46c868 ?render_glyphs_with_color_and_offset@c_rasterizer_draw_string@@AAA_NPAVc_font_cache_base@@KPBTreal_vector2d@@@Z
bool c_rasterizer_draw_string::render_glyphs_with_color_and_offset(c_font_cache_base *font_cache, unsigned long color, const real_vector2d *glyph_pixel_offset)
{
    bool success = true;
    if ((color & 0xff000000) != 0)
    {
        long texture_index = m_glyph_cache.font;
        long triangle_count = 0;
        float sine_rotation = m_sine_rotation_angle;
        float scale = get_scale_internal();
        float cosine_rotation = m_cosine_rotation_angle;
        real_vector2d render_scale = rasterizer_text_get_aspect_ratio_scaling();
#if !defined(_XBOX) || defined(__clang__)
        const bool hd_enabled = port_ui_hd_text_prepare_atlas();
#endif
        rectangle2d bounds;
        if (c_player_view::get_global_player_view())
            bounds = c_player_view::get_global_player_view()->rasterizer_camera.window_pixel_bounds;
        else
            rasterizer_text_set_rectangle2d(&bounds, 0, 0, (short)c_rasterizer::render_globals.k_render_resolution_x, (short)c_rasterizer::render_globals.k_render_resolution_y);
        short window_y0 = bounds.y0;
        short window_x0 = bounds.x0;
        float inv_width = 1.0f / (float)(double)(bounds.x1 - window_x0);
        float inv_height = 1.0f / (float)(double)(bounds.y1 - window_y0);
        rasterizer_vertex_screen corners[4];
        rasterizer_vertex_screen out_vertices[384];
#if !defined(_XBOX) || defined(__clang__)
        D3DTexture *hd_textures[64];
        bool has_hd_glyphs = false;
#endif
        for (long i = 0; i < m_glyph_cache.count; i++)
        {
            long hardware_index;
            utf32 character;
            character.character = m_glyph_cache.glyphs[i].character;
#if defined(_XBOX) && !defined(__clang__)
            if (!hardware_cache_load_character(font_cache, (e_font_id)texture_index, character, true, 0, &hardware_index))
            {
                success = false;
                break;
            }
            s_hardware_character *hardware_character = &hardware_character_cache_globals.hardware_character_data[hardware_index];
#endif
            float x = m_glyph_cache.glyphs[i].screen_left;
            float y = m_glyph_cache.glyphs[i].screen_top;
            float left = glyph_pixel_offset->i * scale + x;
            float top = glyph_pixel_offset->j * scale + y;
            float tx = m_glyph_cache.glyphs[i].bitmap_xoffset;
            float ty = m_glyph_cache.glyphs[i].bitmap_yoffset;
            float width = m_glyph_cache.glyphs[i].width;
            float height = m_glyph_cache.glyphs[i].height;
#if !defined(_XBOX) || defined(__clang__)
            float u_base = tx, v_base = ty;
#else
            float u_base = (float)(double)hardware_character->x0 + tx;
            float v_base = (float)(double)hardware_character->y0 + ty;
#endif
            corners[0].color = corners[1].color = corners[2].color = corners[3].color = color;
            corners[0].x = corners[3].x = left;
            corners[1].x = corners[2].x = width * scale + left;
            corners[0].y = corners[1].y = top;
            corners[2].y = corners[3].y = height * scale + top;
#if !defined(_XBOX) || defined(__clang__)
            real_rectangle2d hd_uv;
            D3DTexture *hd_texture = NULL;
            if (hd_enabled)
            {
                real_rectangle2d position, texels;
                set_rectangle2d_corners(&position, left, width * scale + left, top, height * scale + top);
                set_rectangle2d_corners(&texels, u_base, u_base + width, v_base, v_base + height);
                hd_texture = port_hd_place_glyph(texture_index, character.character, render_scale.i, render_scale.j,
                    sine_rotation == k_rasterizer_text_zero, &position, &texels, &hd_uv);
                if (hd_texture)
                {
                    corners[0].x = corners[3].x = position.x0;
                    corners[1].x = corners[2].x = position.x1;
                    corners[0].y = corners[1].y = position.y0;
                    corners[2].y = corners[3].y = position.y1;
                    has_hd_glyphs = true;
                }
                hd_textures[triangle_count / 2] = hd_texture;
            }
            if (!hd_texture)
            {
                if (!hardware_cache_load_character(font_cache, (e_font_id)texture_index, character, true, 0, &hardware_index))
                {
                    success = false;
                    break;
                }
                real_rectangle2d bitmap = {tx, tx + width, ty, ty + height};
                port_text_bitmap_texels(texture_index, character.character, hardware_index, &bitmap);
                u_base = bitmap.x0;
                v_base = bitmap.y0;
                width = bitmap.x1 - bitmap.x0;
                height = bitmap.y1 - bitmap.y0;
            }
#endif
            if (sine_rotation != k_rasterizer_text_zero)
            {
                float delta_x;
                float delta_y;
                const real_point2d *origin = &m_rotation_origin;
                float *vertex = &corners[0].y;
                unsigned long count = 4;
                do
                {
                    count--;
                    delta_x = vertex[-1] - origin->x;
                    delta_y = vertex[0] - origin->y;
                    float rotated_y = delta_y * cosine_rotation + delta_x * sine_rotation;
                    delta_x = delta_x * cosine_rotation - delta_y * sine_rotation;
                    delta_y = rotated_y;
                    vertex[-1] = origin->x + delta_x;
                    vertex[0] = origin->y + delta_y;
                    vertex += 5;
                } while (count != 0);
            }
            corners[0].u = corners[3].u = u_base * hardware_character_cache_globals.one_over_bitmap_width;
            corners[1].u = corners[2].u = (u_base + width) * hardware_character_cache_globals.one_over_bitmap_width;
            corners[0].v = corners[1].v = v_base * hardware_character_cache_globals.one_over_bitmap_height;
            corners[2].v = corners[3].v = (v_base + height) * hardware_character_cache_globals.one_over_bitmap_height;
#if !defined(_XBOX) || defined(__clang__)
            if (hd_texture)
            {
                corners[0].u = corners[3].u = hd_uv.x0;
                corners[1].u = corners[2].u = hd_uv.x1;
                corners[0].v = corners[1].v = hd_uv.y0;
                corners[2].v = corners[3].v = hd_uv.y1;
            }
#endif
            rasterizer_scale_screen_vertices(corners, 4, &render_scale);
#if !defined(_XBOX) || defined(__clang__)
            if (hd_texture && sine_rotation == k_rasterizer_text_zero)
                rasterizer_text_snap_hd_glyph(corners, hd_uv);
#endif
            float x_scale = inv_width * 2.0f;
            float y_scale = inv_height * 2.0f;
            float x_offset = (float)(double)window_x0 * inv_width * -2.0f;
            float y_offset = (float)(double)window_y0 * inv_height * 2.0f;
            long normal = 3;
            do
            {
                corners[normal].x = (corners[normal].x * g_screenspace_scale_x + g_screenspace_offset_x - 0.5f) * x_scale - 1.0f + x_offset;
                corners[normal].y = y_offset - ((g_screenspace_scale_y * corners[normal].y + g_screenspace_offset_y - 0.5f) * y_scale - 1.0f);
                normal--;
            } while (normal >= 0);
            long vertex_index = triangle_count * 3;
            out_vertices[vertex_index + 0] = corners[0];
            out_vertices[vertex_index + 1] = corners[1];
            out_vertices[vertex_index + 2] = corners[3];
            out_vertices[vertex_index + 3] = corners[1];
            out_vertices[vertex_index + 4] = corners[2];
            out_vertices[vertex_index + 5] = corners[3];
            triangle_count += 2;
        }
        if (success ? triangle_count > 0 : false)
#if !defined(_XBOX) || defined(__clang__)
            if (has_hd_glyphs)
            {
                texture_bindings bindings;
                const c_rasterizer_texture_ref bitmap = rasterizer_text_texture_ref_get(bindings.invalid);
                const long glyph_count = triangle_count / 2;
                for (long first = 0; first < glyph_count;)
                {
                    D3DTexture *texture = hd_textures[first];
                    long end = first + 1;
                    while (end < glyph_count && hd_textures[end] == texture)
                        ++end;
                    c_rasterizer::set_sampler_texture(0, texture ? c_rasterizer_texture_ref(texture) : bitmap);
                    c_rasterizer::draw_textured_screen_triangle_list(out_vertices + first * 6, (end - first) * 2);
                    first = end;
                }
                c_rasterizer::set_sampler_texture(0, bitmap);
            }
            else
#endif
                c_rasterizer::draw_textured_screen_triangle_list(out_vertices, triangle_count);
    }
    return success;
}

// @address 0x1a1800 ?draw@c_simple_font_draw_string@@UAA_NPAVc_font_cache_base@@PBUutf32@@@Z
bool c_simple_font_draw_string::draw(c_font_cache_base *font_cache, const utf32 *string)
{
    bool result = false;
    float scale = get_scale();
    long initial = get_drop_shadow_style();
    if (simple_font_begin_rendering(scale, initial != 0))
    {
        c_simple_font_cache cache;
        result = c_draw_string::draw((c_font_cache_base *)&cache, string);
        render_and_flush_character_cache();
        if (*(signed char *)simple_font::g_activeFont != 0)
        {
            c_rasterizer_texture_ref texture;
            texture.clear();
            reinterpret_cast<rasterizer_sampler_texture_reference_call>(&c_rasterizer::set_sampler_texture)(0, texture);
        }
    }
    return result;
}

// March c_rasterizer::get_device.
static __forceinline D3DDevice *simple_font_get_device(void)
{
    return (D3DDevice *)g_rasterizer_device;
}

// March simple_font::get_width / get_height: the active font's cell size at the current scale.
static __forceinline long simple_font_get_width(void)
{
    return (long)((float)simple_font::g_activeFont->char_width * simple_font::g_activeFont->char_scale);
}

static __forceinline long simple_font_get_height(void)
{
    return (long)((float)simple_font::g_activeFont->char_height * simple_font::g_activeFont->char_scale);
}

// March simple_font.obj <static@8242b600>: one character quad plus its optional drop shadow.
static __forceinline long simple_font_add_quad(long x0, long y0, float u0, float texture_top, long x1, long y1, float u1, float texture_bottom,
    unsigned long color, long shadow_offset, rasterizer_vertex_screen *vertices, bool apply_shadow)
{
    long vertex_count = 4;
    vertices[0].x = (float)x0;
    vertices[0].y = (float)y0;
    vertices[0].u = u0;
    vertices[0].v = texture_top;
    vertices[0].color = color;
    vertices[1].x = (float)x0;
    vertices[1].y = (float)y1;
    vertices[1].u = u0;
    vertices[1].v = texture_bottom;
    vertices[1].color = color;
    vertices[2].x = (float)x1;
    vertices[2].y = (float)y1;
    vertices[2].u = u1;
    vertices[2].v = texture_bottom;
    vertices[2].color = color;
    vertices[3].x = (float)x1;
    vertices[3].y = (float)y0;
    vertices[3].u = u1;
    vertices[3].v = texture_top;
    vertices[3].color = color;
    if (apply_shadow && simple_font::g_simple_font_globals.render_drop_shadow)
    {
        unsigned long shadow_color = (color & 0xff000000) | 0x00010101;
        memcpy(&vertices[vertex_count], vertices, vertex_count * sizeof(rasterizer_vertex_screen));
        for (long index = 0; index < vertex_count; index++)
        {
            vertices[index].x = (float)shadow_offset + vertices[index].x;
            vertices[index].y = (float)shadow_offset + vertices[index].y;
            vertices[index].color = shadow_color;
        }
        vertex_count *= 2;
    }
    return vertex_count;
}

// @address 0x481610 simple_font_render_text
extern "C" void simple_font_render_text(simple_font::s_font_data *font, long pixelX, long pixelY, long pixelPitch, long flags, unsigned long color,
    const char *text, unsigned long charCount, bool apply_display_scalar_correction)
{
    font = simple_font::g_activeFont;
    pixelPitch = 1024;
    flags = 0;
    apply_display_scalar_correction = true;
    if (font->installed && simple_font_get_device())
    {
        float char_width = (float)simple_font_get_width();
        float char_height = (float)simple_font_get_height();
        float one_over_texture_width = 1.0f / (float)font->texture_width;
        float one_over_texture_height = 1.0f / (float)font->texture_height;
        bool vertical = (flags & simple_font::ePrintDown) != 0;
        if (((flags & simple_font::eRightJustify) != 0))
        {
            if (vertical)
                pixelY -= (long)((float)charCount * char_height);
            else
                pixelX -= (long)((float)charCount * char_width);
        }
        long column = 0;
        long row = 0;
        const char *cursor = text;
        long visible_count = 0;
        for (unsigned long index = 0; index < charCount; index++)
        {
            char character = *cursor++;
            if ((flags & simple_font::eHandleNewline) && character == '\n')
                continue;
            if ((flags & simple_font::eHandleTab) && character == '\t')
                continue;
            visible_count++;
        }
        cursor = text;
        rasterizer_vertex_screen vertices[3073];
        long verts_used = 0;
        charCount = charCount > 256 ? 256 : charCount;
        for (unsigned long index = 0; index < charCount; index++)
        {
            char character = *cursor++;
            if ((flags & simple_font::eHandleNewline) && character == '\n')
            {
                column = 0;
                row++;
                continue;
            }
            if ((flags & simple_font::eHandleTab) && character == '\t')
            {
                column = (column + 8) & ~7;
                continue;
            }
            if (character < font->char_start || character > font->char_end)
                character = ' ';
            float char_u = (float)font->char_width * one_over_texture_width;
            float char_v = (float)font->char_height * one_over_texture_height;
            float u0 = char_u * (float)((character - font->char_start) % font->char_pitch);
            float texture_top = char_v * (float)((character - font->char_start) / font->char_pitch);
            float u1 = u0 + char_u;
            float texture_bottom = texture_top + char_v;
            long x0;
            long y0;
            if (vertical)
            {
                x0 = (long)((float)pixelX + (float)row * char_width);
                y0 = (long)((float)pixelY + (float)column * char_height);
            }
            else
            {
                x0 = (long)((float)pixelX + (float)column * char_width);
                y0 = (long)((float)pixelY + (float)row * char_height);
            }
            long x1 = (long)((float)x0 + char_width);
            long y1 = (long)((float)y0 + char_height);
            long shadow_offset = (long)font->char_scale;
            verts_used += simple_font_add_quad(x0, y0, u0, texture_top, x1, y1, u1, texture_bottom, color, shadow_offset, &vertices[verts_used], true);
            column++;
            if (column >= pixelPitch)
            {
                column = 0;
                row++;
            }
        }
        if (verts_used > 0)
            ((void (*)(rasterizer_vertex_screen *, long, long))simple_font_submit_vertices)(vertices, verts_used, apply_display_scalar_correction);
    }
}

simple_font::s_font_data *simple_font::g_activeFont = simple_font::g_fonts[1];

