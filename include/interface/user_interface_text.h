#ifndef INTERFACE_USER_INTERFACE_TEXT_H
#define INTERFACE_USER_INTERFACE_TEXT_H

// Functions defined in tu/interfacelibxbox/user_interface_text.cpp that other units call.

template<long k_maximum_count> class c_static_wchar_string;
enum e_utf32;

struct s_parse_text_table_entry
{
    const wchar_t *content_string;
    long private_character;
    void (*parser_function)(long, e_utf32, c_static_wchar_string<1024> *);
};

extern "C" s_parse_text_table_entry g_parse_text_table[127];

bool online_user_get_gamertag(long user_index, c_static_wchar_string<16> *gamertag);
bool string_contains_special_characters(const wchar_t *string);
bool user_interface_parse_string(long user_index, wchar_t *text, long maximum_characters);
extern "C" void network_leaderboard_add_users();
extern "C" bool parse_xml_lobby_multiplayer_map(long user_index, wchar_t *output, unsigned long capacity);

// Data defined in tu/interfacelibxbox/user_interface_text.cpp that other units use.

#include "memory/static_arrays.h"

struct s_last_known_session_state
{
    unsigned short hopper_identifier;
    c_static_wchar_string<256> map_name;
    c_static_wchar_string<256> variant_name;
    c_static_wchar_string<256> game_type_name;
    c_static_wchar_string<256> leader_name;
    long player_count;
};

extern s_last_known_session_state g_last_known_session_state;

#endif // INTERFACE_USER_INTERFACE_TEXT_H
