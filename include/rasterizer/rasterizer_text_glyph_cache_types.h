#ifndef RASTERIZER_RASTERIZER_TEXT_GLYPH_CACHE_TYPES_H
#define RASTERIZER_RASTERIZER_TEXT_GLYPH_CACHE_TYPES_H

struct bitmap_data;
struct s_font_character;

// One hardware glyph slot; slots sharing a hash bucket form a doubly linked chain.
struct s_hardware_character
{
    unsigned long character_key;
    long character_data_index;
    // The cached character pointer, smuggled as a long through
    // hardware_cache_load_character's out_value (precache_character
    // passes (long *)out_character for that slot).
    const s_font_character *font_character;
    short prev_character_index;
    short next_character_index;
    short x0;
    short y0;
};

struct s_hardware_character_cache_globals
{
    bool initialized;
    long read_index;
    long write_index;
    long x0;
    long y0;
    long maximum_character_height;
    bitmap_data *bitmap;
    long hardware_format;
    float one_over_bitmap_width;
    float one_over_bitmap_height;
    char hash_buckets[1024];
    s_hardware_character hardware_character_data[512];
};

extern s_hardware_character_cache_globals hardware_character_cache_globals;

#endif // RASTERIZER_RASTERIZER_TEXT_GLYPH_CACHE_TYPES_H
