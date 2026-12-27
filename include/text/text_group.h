#ifndef TEXT_TEXT_GROUP_H
#define TEXT_TEXT_GROUP_H

#include <stddef.h>

#include "tag_files/tag_types.h"
#include "networking/logic/storage/network_http_request_hash.h"

// Functions defined in tu/blamlibxbox/text_group.cpp.

extern "C" bool security_validate_hash(const void *buffer, long buffer_size, bool use_secret_hash_salt,
    const s_network_http_request_hash *hash, s_network_http_request_hash *out_actual_hash);
extern "C" bool multilingual_unicode_string_list_test_string(long tag_index, long string_id);
extern "C" char *security_print_hash(const s_network_http_request_hash *hash, char *buffer, long buffer_length);

#include "text/language_pack.h"

// A run of the language pack's string references: the strings one unic tag holds in one language.
struct s_string_reference
{
    short offset;
    short length;
};

// The unic (multilingual unicode string list) tag. Only the per-language runs are used; the strings
// themselves live in the language packs of the globals tag. The block and data ahead of them are unread here.
struct s_multilingual_unicode_string_list_group_header
{
    s_tag_block string_references;
    s_tag_data text_data;
    s_string_reference language_pack_offsets[12];
};

typedef char s_string_definition_language_pack_offsets_offset[(sizeof(void *) != 4 || offsetof(s_multilingual_unicode_string_list_group_header, language_pack_offsets) == 0x20) ? 1 : -1];

extern "C" bool string_list_get_normal_string(long tag_index, long string, c_static_wchar_string<256> *buffer);
extern "C" bool string_list_get_normal_string_by_language(long tag_index, long string, long language, c_static_wchar_string<256> *buffer);
extern "C" bool string_list_get_interface_string(long tag_index, long string, c_static_wchar_string<1024> *buffer);
extern "C" bool string_list_get_interface_string_by_language(long tag_index, long string, long language, c_static_wchar_string<1024> *buffer);

// The language whose pack is loaded (main_game.cpp).
extern long g_active_language_pack;

#endif // TEXT_TEXT_GROUP_H
