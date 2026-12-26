#ifndef SAVED_GAMES_CONTENT_ITEM_H
#define SAVED_GAMES_CONTENT_ITEM_H

enum e_content_creation_flags
{
    _content_create_always_bit = 0,
    _content_create_open_existing_bit,
    _content_create_bind_to_profile_bit,
    _content_create_bind_to_storage_device_bit,
    _content_create_strong_signed_bit,
    k_number_of_content_creation_flags
};

// Functions defined in tu/blamlibxbox/content_item.cpp that other units call.

extern "C" unsigned int content_item_get_string_length(const unsigned short *string);

struct s_content_item;
struct s_saved_game_item_metadata;

extern "C" bool content_item_get_saved_game_metadata(const s_content_item *content_item, s_saved_game_item_metadata *out_metadata);

class c_content_catalogue;
enum e_game_content_type;

extern "C" bool content_item_create(s_content_item *item, e_game_content_type content_type, c_content_catalogue *content_catalogue,
    const wchar_t *display_name, const wchar_t *extra_display_metadata_text, long content_creation_flags, long maximum_size_bytes, bool immediate);

#endif // SAVED_GAMES_CONTENT_ITEM_H
