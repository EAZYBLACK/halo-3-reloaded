#ifndef TEXT_FONT_PACKAGE_TYPES_H
#define TEXT_FONT_PACKAGE_TYPES_H

#include <stddef.h>
#include "text/font_cache_file_types.h"

struct s_kerning_pair
{
    unsigned char second_character;
    signed char offset;
};

struct s_font_package_font
{
    long header_offset;
    long header_size;
    short package_table_index;
    short package_table_count;
};

struct s_font_package_file_header
{
    unsigned long version;
    long font_count;
    s_font_package_font fonts[16];
    long font_mapping[16];
    unsigned long header_data_offset;
    long header_data_size;
    long package_table_offset;
    long package_table_count;
};

typedef s_font_package_file_header s_font_package;

struct s_font_globals {
    signed char initialized;
    bool cached_to_hard_drive;
    signed char emergency_mode;
    bool fonts_unavailable;
    long language;
    long failure_retry_count;
    c_synchronized_long async_error;
    s_font_loading_state package_loading_state;
    s_font_package_file_header *package_file_header;
    union
    {
        char header_storage[0x8000];
        s_font_package_file_header package_header;
    };
};

struct s_font_header
{
    unsigned long version;
    char debug_name[32];
    short ascending_height;
    short descending_height;
    short leading_height;
    short leading_width;
    unsigned long kerning_pairs_offset;
    long kerning_pair_count;
    unsigned char character_first_kerning_pair_index[256];
    unsigned long location_table_offset;
    long location_table_count;
    long character_count;
    long character_data_offset;
    long character_data_size_bytes;
    unsigned long no_such_character_data_location;
    long maximum_packed_pixel_size_bytes;
    long maximum_unpacked_pixel_size_bytes;
    long total_packed_pixel_size_bytes;
    long total_unpacked_pixel_size_bytes;
};

typedef char font_header_size[(sizeof(s_font_header) == 0x15c) ? 1 : -1];
typedef char font_globals_package_file_header_offset[(sizeof(void *) != 4 || offsetof(s_font_globals, package_file_header) == 0x158) ? 1 : -1];

#endif
