#ifndef TEXT_UNICODE_H
#define TEXT_UNICODE_H

// Functions defined in tu/blamlibxbox/unicode.cpp.

#include "text/escape_table_types.h"

struct utf32;
struct utf8;

// Tick deadline limiting warnings about unrecognized escape characters to once a minute.
extern "C" unsigned int g_unicode_next_escape_warning_time;

wchar_t *ustrnzcpy(wchar_t *dest, const wchar_t *src, long count);
wchar_t *ustrnzcat(wchar_t *dest, const wchar_t *src, long count);
wchar_t *ustrnupr(wchar_t *string, long count);
void utf8_string_to_wchar_string(const utf8 *source_utf8, wchar_t *destination_wchar, long buffer_count, long *number_of_source_characters_converted);
void wchar_string_to_utf32_string(const wchar_t *src, const s_escape_table *escape_table, utf32 *dst,
    long buffer_count, long *number_of_source_characters_converted);
void ascii_string_to_utf32_string(const char *src, const s_escape_table *escape_table, utf32 *dst,
    long buffer_count, long *number_of_source_characters_converted);
extern "C" int usnprintf(wchar_t *string, int size, const wchar_t *format, ...);
extern "C" unsigned char utf32_is_east_asian_character(int character);
extern "C" bool utf32_is_non_beginning_character(unsigned int character);
extern "C" bool utf32_is_non_ending_character(unsigned int character);
extern "C" unsigned int wchar_escape_character_to_utf32(unsigned short character, const s_escape_table *escape_table, bool *out_found_escape_character,
    t_unicode_char_sequence_parser *out_ascii_parser, t_unicode_sequence_parser *out_wchar_parser);
utf32 wchar_string_to_utf32_characters(const wchar_t *in_src, const s_escape_table *escape_table, const wchar_t **out_next, long *characters_processed,
    utf32 *result_buffer, long result_max_length, long *out_characters_produced);
utf32 ascii_string_to_utf32_characters(const char *in_src, const s_escape_table *escape_table, const char **out_next, long *characters_processed,
    utf32 *result_buffer, long result_max_length, long *out_characters_produced);

struct s_utf32_range;
bool utf32_can_line_break(utf32 previous_character, utf32 character);
bool utf32_in_list(utf32 character, const s_utf32_range *ranges, long count);

// Inline bounded copy used by fixed-size UI strings.
static __forceinline void ustrnzcpy_inline(wchar_t *destination, const wchar_t *source, int count)
{
    for (int i = 0; i <= count - 1; i++) {
        if ((destination[i] = *source) == 0)
            break;
        source++;
    }
    destination[count - 1] = 0;
}

#endif // TEXT_UNICODE_H
