#ifndef INTERFACE_CHUD_CHUD_MESSAGING_H
#define INTERFACE_CHUD_CHUD_MESSAGING_H

#include "interface/chud/chud_messaging_handle_types.h"
#include "interface/chud/chud_messaging_manager.h"

// Functions defined in tu/interfacelibxbox/chud_messaging.cpp.

bool network_get_unique_player_name(wchar_t *name, long name_length, long existing_name_count, const wchar_t **existing_names);
void chud_messaging_special_load(bool begin);
void chud_post_action_response(long user_index);

class c_chud_messaging_manager;
typedef c_chud_messaging_manager s_chud_text_block;
template<long k_maximum_count> class c_static_wchar_string;

void chud_get_string(long user_index, long string, c_static_wchar_string<256> *buffer);

extern "C" void chud_messaging_special_autosave(bool begin);
extern "C" void chud_messaging_special_saving(bool begin);
extern "C" void chud_messaging_post_metagame_medal(long user_index, long medal_index);
extern "C" bool chud_strings_equal(const wchar_t *string_a, const wchar_t *string_b);
extern "C" bool chud_messaging_clamp_index(s_chud_messaging_handle handle, long index, long *result);

enum e_chud_message_context;

void chud_messaging_post(long user_index, long string_index, e_chud_message_context context);

class c_chud_messaging_manager;
extern "C" void chud_messaging_manager_update_messages(c_chud_messaging_manager *messaging_manager, long user_index);
extern "C" long chud_messaging_manager_get_new_medal_index(c_chud_messaging_manager *manager);

extern "C" unsigned char chud_debug_messages;

#endif // INTERFACE_CHUD_CHUD_MESSAGING_H
