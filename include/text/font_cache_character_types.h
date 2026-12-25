#ifndef TEXT_FONT_CACHE_CHARACTER_TYPES_H
#define TEXT_FONT_CACHE_CHARACTER_TYPES_H

#include <stddef.h>

struct s_font_cache_character_metrics {
    short character_width;
    unsigned short packed_size;
    short bitmap_width;
    short bitmap_height;
    short initial_offset;
    short bitmap_origin_y;
};

struct s_font_cache_range {
    unsigned int begin;
    unsigned int end;
};

struct s_font_cache_page_header
{
    unsigned short entries_offset;
    unsigned short entry_count;
    unsigned short data_offset;
    unsigned short data_size;
};
struct s_font_cache_page_entry
{
    union
    {
        unsigned long character;
#if defined(_XBOX) && !defined(__clang__)
        struct
        {
            unsigned short font_index;
            unsigned short character_index;
        };
#else
        struct
        {
            unsigned short character_index;
            unsigned short font_index;
        };
#endif
    };
    unsigned short offset;
    unsigned short reserved;
};

struct s_character_datum
{
    long key;
    long last_used_time;
    long hardware_block_index;
    s_font_cache_character_metrics character;
};


typedef char font_cache_metrics_size[(sizeof(s_font_cache_character_metrics) == 12) ? 1 : -1];
typedef char font_cache_character_data_size[(sizeof(s_character_datum) == 24) ? 1 : -1];
typedef char font_cache_character_hardware_offset[(offsetof(s_character_datum, hardware_block_index) == 8) ? 1 : -1];
typedef char font_cache_character_character_offset[(offsetof(s_character_datum, character) == 12) ? 1 : -1];
typedef char font_cache_page_header_size[(sizeof(s_font_cache_page_header) == 8) ? 1 : -1];
typedef char font_cache_page_entry_size[(sizeof(s_font_cache_page_entry) == 8) ? 1 : -1];

#endif
