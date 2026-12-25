#ifndef TEXT_ASCII_WCHAR_CONVERSION_H
#define TEXT_ASCII_WCHAR_CONVERSION_H

static __forceinline void ascii_string_to_wchar_string(const char *in_src, wchar_t *in_dst, long in_buffer_count, long *number_of_source_characters_converted)
{
    const char *read = in_src;
    wchar_t *write = in_dst;
    long remaining = in_buffer_count;
    long converted_count = 0;
    while (remaining > 0) {
        unsigned char character = (unsigned char)*read;
        if (remaining == 1)
            *write = 0;
        else if (character <= 127)
            *write = (wchar_t)(signed char)*read;
        else
            *write = 0x25a1;
        if (*read == 0)
            break;
        else {
            ++write;
            ++read;
            ++converted_count;
            --remaining;
        }
    }
    if (number_of_source_characters_converted)
        *number_of_source_characters_converted = converted_count;
}

#endif
