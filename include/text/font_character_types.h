#ifndef INCLUDE_TEXT_FONT_CHARACTER_TYPES_H
#define INCLUDE_TEXT_FONT_CHARACTER_TYPES_H


struct s_font_character
{
    short character_width;
    unsigned short packed_size;
    short bitmap_width;
    short bitmap_height;
    short initial_offset;
    short bitmap_origin_y;
    // The packed pixel data follows the header.
};
#endif
