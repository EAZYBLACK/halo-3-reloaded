#ifndef INTERFACE_USER_INTERFACE_TEXT_PARSER_H
#define INTERFACE_USER_INTERFACE_TEXT_PARSER_H

#include "interface/parser_entry_types.h"

// Functions defined in tu/interfacelibxbox/user_interface_text_parser.cpp that other units call.

class c_game_tag_parser;

void user_interface_text_parser_unregister(c_game_tag_parser *parser, long screen_index);
bool user_interface_text_parse_xml(const wchar_t *text_buffer, wchar_t *output_buffer, long output_buffer_length, bool *has_overflowed, long screen_index);

// Only the manager methods used by other units are declared here.
class c_user_interface_text_parse_manager
{
public:
    c_user_interface_text_parse_manager();
    void register_parser(c_game_tag_parser *parser, long screen_index);
    void unregister_parser(c_game_tag_parser *parser, long screen_index);
    bool parse_xml_text(const wchar_t *text_buffer, wchar_t *output_buffer, long output_buffer_length, bool *has_overflowed, long screen_index);
    bool parse_magic_character(wchar_t character, wchar_t *result_buffer, long result_buffer_length);

    long m_tag_parser_count;
    s_parser_entry m_tag_parsers[256];
};

extern c_user_interface_text_parse_manager g_parse_manager;




#endif // INTERFACE_USER_INTERFACE_TEXT_PARSER_H
