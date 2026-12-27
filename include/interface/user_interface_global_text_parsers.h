#ifndef INTERFACE_USER_INTERFACE_GLOBAL_TEXT_PARSERS_H
#define INTERFACE_USER_INTERFACE_GLOBAL_TEXT_PARSERS_H

#include "tag_files/string_ids.h"

// Functions defined in tu/interfacelibxbox/user_interface_global_text_parsers.cpp that other units call.

extern "C" void user_interface_register_global_text_parsers(void);
extern "C" void user_interface_unregister_global_text_parsers(void);

// The parsers user_interface_register_global_text_parsers registers. March keeps them as file statics of
// user_interface_global_text_parsers.cpp (the map has no names for them; their constructors come from
// the HTML and text parsers). They are globals,
// constant-initialized. Each is named after the tag text it parses. The classes are in
// interface/user_interface_html_text_parsers.h and interface/game_tag_parser.h.
class c_html_comment_game_tag_parser;
class c_html_line_break_game_tag_parser;
class c_html_paragraph_game_tag_parser;
class c_html_paragraph_close_game_tag_parser;
class c_html_div_game_tag_parser;
class c_html_div_close_game_tag_parser;
class c_html_font_game_tag_parser;
class c_html_font_close_game_tag_parser;
class c_color_game_tag_parser;
class c_color_close_game_tag_parser;
class c_magic_string_game_tag_parser;

extern "C" {
extern c_html_comment_game_tag_parser g_html_comment_tag_parser;                 // <!--
extern c_html_line_break_game_tag_parser g_html_line_break_tag_parser;           // <br
extern c_html_paragraph_game_tag_parser g_html_paragraph_tag_parser;             // <p
extern c_html_paragraph_close_game_tag_parser g_html_paragraph_close_tag_parser; // </p
extern c_html_div_game_tag_parser g_html_div_tag_parser;                         // <div
extern c_html_div_close_game_tag_parser g_html_div_close_tag_parser;             // </div
extern c_html_font_game_tag_parser g_html_font_tag_parser;                       // <font
extern c_html_font_close_game_tag_parser g_html_font_close_tag_parser;           // </font
extern c_color_game_tag_parser g_color_tag_parser;                               // <color
extern c_color_close_game_tag_parser g_color_close_tag_parser;                   // </color
}

extern c_magic_string_game_tag_parser g_build_number_parser;                 // <build_number
extern c_magic_string_game_tag_parser g_version_number_parser;               // <version_number
extern c_magic_string_game_tag_parser g_player0_gamertag_parser;         // <controller0_gamertag
extern c_magic_string_game_tag_parser g_player1_gamertag_parser;         // <controller1_gamertag
extern c_magic_string_game_tag_parser g_player2_gamertag_parser;         // <controller2_gamertag
extern c_magic_string_game_tag_parser g_player3_gamertag_parser;         // <controller3_gamertag
extern c_magic_string_game_tag_parser g_day_of_week_parser;                  // <day_of_week
extern c_magic_string_game_tag_parser g_day_parser;                          // <day
extern c_magic_string_game_tag_parser g_month_name_parser;                   // <month_name
extern c_magic_string_game_tag_parser g_month_parser;                        // <month
extern c_magic_string_game_tag_parser g_year_parser;                         // <year
extern c_magic_string_game_tag_parser g_time_hours_mins_seconds_parser;                     // <time_hms
extern c_magic_string_game_tag_parser g_time_hours_mins_parser;                      // <time_hm


#endif // INTERFACE_USER_INTERFACE_GLOBAL_TEXT_PARSERS_H
