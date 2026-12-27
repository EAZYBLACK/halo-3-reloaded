#ifndef TEXT_UNICODE_INLINE_H
#define TEXT_UNICODE_INLINE_H

__forceinline void wchar_string_to_ascii_string(const wchar_t *in_src, char *in_dst, long in_buffer_count, long *number_of_source_characters_converted)
{
    const wchar_t *source = in_src;
    char *destination = in_dst;
    long remaining = in_buffer_count;
    long written = 0;
    while (remaining > 0)
    {
        unsigned short character = *source;
        if (remaining == 1)
            *destination = 0;
        else if (character <= 127)
            *destination = (char)character;
        else
            *destination = '?';
        source++;
        destination++;
        remaining--;
        written++;
        if (character == 0)
            break;
    }
    if (number_of_source_characters_converted)
        *number_of_source_characters_converted = written;
}

#endif // TEXT_UNICODE_INLINE_H
