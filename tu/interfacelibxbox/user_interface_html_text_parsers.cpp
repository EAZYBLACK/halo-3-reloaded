// interfacelibxbox/user_interface_html_text_parsers.obj: from the records 0x4f68d8 0x4f6950 0x4f69a8 0x4f6a20 0x4f6b28 0x4f6bd0 0x4f6ca8 0x4f6d48 0x4f6ef0 0x4f6f68 0x4f7080 0x4f70f8
// @flags /TP /O2
// @address 0x510790 ?parse_tag@c_html_line_break_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
// @address 0x510808 ?parse_tag@c_html_paragraph_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
// @address 0x510910 ?parse_tag@c_html_paragraph_close_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
// @address 0x510a90 ?parse_tag@c_html_div_close_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
// @address 0x510cd8 ?parse_tag@c_html_font_close_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
// @address 0x510f38 get_html_alignment_change
// @address 0x510ec0 ?parse_tag@c_color_close_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
// @address 0x510718 ?parse_tag@c_html_comment_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
// @address 0x510d50 ??_Gc_html_line_break_game_tag_parser@@UAAPAXI@Z
#include <wchar.h>
#include <string.h>
#include "interface/user_interface_html_text_parsers.h"

bool c_html_comment_game_tag_parser::parse_tag(const wchar_t *text_stream, long *out_text_stream_characters_parsed, wchar_t *output_text_buffer, long output_text_buffer_length, long *out_output_characters_written)
{
    bool result = true;
    wchar_t terminator[] = L"-->";
    const wchar_t *end = wcsstr(text_stream, terminator);
    if (end) {
        end += 3;
        *out_text_stream_characters_parsed = (long)(end - text_stream);
    } else {
        *out_text_stream_characters_parsed = wcslen(text_stream);
    }
    return result;
}

c_html_line_break_game_tag_parser::~c_html_line_break_game_tag_parser()
{
}

bool c_html_line_break_game_tag_parser::parse_tag(const wchar_t *text_stream, long *out_text_stream_characters_parsed, wchar_t *output_text_buffer, long output_text_buffer_length, long *out_output_characters_written)
{
    bool result = false;
    const wchar_t *end = wcschr(text_stream, L'>');
    if (end != 0 && output_text_buffer_length >= 1) {
        *output_text_buffer = 10;
        *out_text_stream_characters_parsed = (long)(end - text_stream) + 1;
        *out_output_characters_written = 1;
        result = true;
    }
    return result;
}

bool c_html_paragraph_game_tag_parser::parse_tag(const wchar_t *text_stream, long *out_text_stream_characters_parsed, wchar_t *output_text_buffer, long output_text_buffer_length, long *out_output_characters_written)
{
    bool result = false;
    const wchar_t *end = wcschr(text_stream, L'>');
    if (end != 0) {
        wchar_t paragraph_break[] = L"\n\n";
        long i;
        if (output_text_buffer_length >= 2) {
            for (i = 0; i < 2; i++)
                output_text_buffer[i] = paragraph_break[i];
            *out_text_stream_characters_parsed = (long)(end - text_stream) + 1;
            *out_output_characters_written = 2;
            e_text_justification justification;
            if (get_html_alignment_change(text_stream, &justification)) {
                if (i < output_text_buffer_length) {
                    switch (justification) {
                    case _text_justification_left:
                        output_text_buffer[i++] = (wchar_t)-7163;
                        break;
                    case _text_justification_right:
                        output_text_buffer[i++] = (wchar_t)-7162;
                        break;
                    case _text_justification_center:
                        output_text_buffer[i++] = (wchar_t)-7161;
                        break;
                    }
                    *out_output_characters_written = *out_output_characters_written + 1;
                }
            }
            result = true;
        }
    }
    return result;
}
bool c_html_paragraph_close_game_tag_parser::parse_tag(const wchar_t *text_stream, long *out_text_stream_characters_parsed, wchar_t *output_text_buffer, long output_text_buffer_length, long *out_output_characters_written)
{
    bool result = false;
    const wchar_t *end = wcschr(text_stream, L'>');
    if (end != 0) {
        wchar_t paragraph_break[] = { (wchar_t)-7158, 10, 10, 0 };
        paragraph_break[3] = 0;
        if (output_text_buffer_length >= 3) {
            for (long i = 0; i < 3; i++)
                output_text_buffer[i] = paragraph_break[i];
            *out_text_stream_characters_parsed = (long)(end - text_stream) + 1;
            *out_output_characters_written = 3;
            result = true;
        }
    }
    return result;
}

bool c_html_div_game_tag_parser::parse_tag(const wchar_t *text_stream, long *out_text_stream_characters_parsed,
    wchar_t *output_text_buffer, long output_text_buffer_length, long *out_output_characters_written)
{
    bool result = false;
    const wchar_t *end = wcschr(text_stream, L'>');
    if (end) {
        wchar_t newline[] = L"\n";
        const long newline_length = 1;
        if (output_text_buffer_length >= newline_length) {
            long character_index;
            for (character_index = 0; character_index < newline_length; character_index++)
                output_text_buffer[character_index] = newline[character_index];
            *out_text_stream_characters_parsed = (long)(end - text_stream) + 1;
            *out_output_characters_written = newline_length;
            e_text_justification justification;
            if (get_html_alignment_change(text_stream, &justification)) {
                if (character_index < output_text_buffer_length) {
                    switch (justification) {
                    case _text_justification_left:
                        output_text_buffer[character_index++] = (wchar_t)-7163;
                        break;
                    case _text_justification_right:
                        output_text_buffer[character_index++] = (wchar_t)-7162;
                        break;
                    case _text_justification_center:
                        output_text_buffer[character_index++] = (wchar_t)-7161;
                        break;
                    }
                    (*out_output_characters_written)++;
                }
            }
            result = true;
        }
    }
    return result;
}

bool c_html_div_close_game_tag_parser::parse_tag(const wchar_t *text_stream, long *out_text_stream_characters_parsed, wchar_t *output_text_buffer, long output_text_buffer_length, long *out_output_characters_written)
{
    bool result = false;
    const wchar_t *end = wcschr(text_stream, L'>');
    if (end != 0) {
        wchar_t div_break[] = { (wchar_t)-7158, 10, 0 };
        div_break[2] = 0;
        if (output_text_buffer_length >= 2) {
            for (long i = 0; i < 2; i++)
                output_text_buffer[i] = div_break[i];
            *out_text_stream_characters_parsed = (long)(end - text_stream) + 1;
            *out_output_characters_written = 2;
            result = true;
        }
    }
    return result;
}

bool c_html_font_close_game_tag_parser::parse_tag(const wchar_t *text_stream, long *out_text_stream_characters_parsed, wchar_t *output_text_buffer, long output_text_buffer_length, long *out_output_characters_written)
{
    bool result = false;
    const wchar_t *end = wcschr(text_stream, L'>');
    if (end != 0 && output_text_buffer_length >= 1) {
        *output_text_buffer = -7160;
        *out_text_stream_characters_parsed = (long)(end - text_stream) + 1;
        *out_output_characters_written = 1;
        result = true;
    }
    return result;
}

bool c_color_close_game_tag_parser::parse_tag(const wchar_t *text_stream, long *out_text_stream_characters_parsed, wchar_t *output_text_buffer, long output_text_buffer_length, long *out_output_characters_written)
{
    bool result = false;
    const wchar_t *end = wcschr(text_stream, L'>');
    if (end != 0 && output_text_buffer_length >= 1) {
        *output_text_buffer = -7159;
        *out_text_stream_characters_parsed = (long)(end - text_stream) + 1;
        *out_output_characters_written = 1;
        result = true;
    }
    return result;

}


// @address 0x510b30 ?parse_tag@c_html_font_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
bool c_html_font_game_tag_parser::parse_tag(const wchar_t *text_stream, long *out_text_stream_characters_parsed, wchar_t *output_text_buffer, long output_text_buffer_length, long *out_output_characters_written)
{
    bool result = false;
    const wchar_t *end = wcschr(text_stream, L'>');
    if (end != 0) {
        int idx[2];
        struct { const wchar_t *names[12]; wchar_t buf[16]; wchar_t face[64]; } L;
        bool found = false;
        unsigned int i;
        L.names[0] = L"terminal";
        L.names[1] = L"body_text";
        L.names[2] = L"title";
        L.names[3] = L"super_large";
        L.names[4] = L"large_body";
        L.names[5] = L"split_screen_hud_message";
        L.names[6] = L"full_screen_hud_message";
        L.names[7] = L"english_body_text";
        L.names[8] = L"hud_number";
        L.names[9] = L"subtitle";
        L.names[10] = L"main_menu";
        L.buf[0] = 0;
        memset(&L.buf[1], 0, sizeof(L.buf) - sizeof(L.buf[0]));
        if (c_xml_tag_parser<wchar_t>::xml_get_string_attribute(text_stream, L"face", L.face, 64)) {
            for (i = 0; i < 11; i++) {
                if (_wcsnicmp(L.face, L.names[i], 64) == 0) {
                    idx[0] = i;
                    found = true;
                    break;
                }
            }
        }
        if (found) {
            L.buf[0] = (wchar_t)-0x1d00;
            L.buf[1] = (wchar_t)(idx[0] | 0xa100);
            if (output_text_buffer_length >= 2) {
                for (i = 0; i < 2; i++)
                    output_text_buffer[i] = L.buf[i];
                *out_text_stream_characters_parsed = (long)(end - text_stream) + 1;
                *out_output_characters_written = 2;
                result = true;
            }
        }
    }
    return result;
}

// @address 0x510da8 ?parse_tag@c_color_game_tag_parser@@UAA_NPB_WPAJPA_WJ1@Z
bool c_color_game_tag_parser::parse_tag(const wchar_t *text_stream, long *out_text_stream_characters_parsed, wchar_t *output_text_buffer, long output_text_buffer_length, long *out_output_characters_written)
{
    bool result = false;
    const wchar_t *end = wcschr(text_stream, L'>');
    if (end != 0) {
        struct { unsigned long argb; unsigned int pad[3]; wchar_t buf[16]; } L;
        bool found = false;
        unsigned int i;
        L.buf[0] = 0;
        memset(&L.buf[1], 0, sizeof(L.buf) - sizeof(L.buf[0]));
        if (c_xml_tag_parser<wchar_t>::xml_get_hexidecimal_attribute(text_stream, L"argb", &L.argb))
            found = true;
        if (found) {
            L.buf[0] = (wchar_t)-0x1cff;
            L.buf[1] = (wchar_t)((L.argb >> 24) | 0xb100);
            L.buf[2] = (wchar_t)(((L.argb >> 16) & 255) | 0xb100);
            L.buf[3] = (wchar_t)(((L.argb >> 8) & 255) | 0xb100);
            L.buf[4] = (wchar_t)((L.argb & 255) | 0xb100);
            if (output_text_buffer_length >= 5) {
                for (i = 0; i < 5; i++)
                    output_text_buffer[i] = L.buf[i];
                *out_text_stream_characters_parsed = (long)(end - text_stream) + 1;
                *out_output_characters_written = 5;
                result = true;
            }
        }
    }
    return result;
}

bool get_html_alignment_change(const wchar_t *text_stream, e_text_justification *justification_change)
{
    bool result = false;
    wchar_t align[32];
    if (c_xml_tag_parser<wchar_t>::xml_get_string_attribute(text_stream, L"align", align, 32)) {
        result = true;
        if (_wcsnicmp(align, L"left", 32) == 0)
            *justification_change = _text_justification_left;
        else if (_wcsnicmp(align, L"center", 32) == 0)
            *justification_change = _text_justification_center;
        else if (_wcsnicmp(align, L"right", 32) == 0)
            *justification_change = _text_justification_right;
        else
            result = false;
    }
    return result;
}
