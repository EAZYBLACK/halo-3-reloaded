#ifndef NETWORKING_ONLINE_ONLINE_GUIDE_XENON_H
#define NETWORKING_ONLINE_ONLINE_GUIDE_XENON_H

#include "shell/shell_types.h"

// Functions defined in tu/networkinglibxbox/online_guide_xenon.cpp.

void online_guide_update_gamercard_dynamic_actions();
void online_guide_handle_custom_gamercard(bool guide_is_open);
void online_guide_update_get_game_details(void);
extern "C" void online_guide_handle_custom_action_pressed(void);
extern "C" void online_guide_update_get_service_record(void);

struct s_network_squad_status_data;


class c_string_verify_task;

extern "C" void string_verify_task_initialize(c_string_verify_task *task, long language, const wchar_t **strings_to_verify, long strings_to_verify_count);
void online_guide_set_dynamic_actions(bool show_details, bool allow_join);
extern "C" bool online_guide_can_join(void);

struct s_custom_message_text;
struct s_service_record_identity;
struct s_transport_secure_identifier;

unsigned long online_guide_show_gamer_card_ui(e_controller_index controller_index, unsigned __int64 target_user_xuid);
unsigned long online_guide_show_friends_ui(e_controller_index controller_index);
void online_guide_show_file_share_recommendation(e_controller_index controller_index, unsigned __int64 file_share_xuid, long slot_index,
    const char *server_id, const s_service_record_identity *service_record_identity, const s_custom_message_text *custom_message_text);
void online_guide_show_player_details_for_player(e_controller_index controller_index, const s_transport_secure_identifier *session_id);

class c_virtual_keyboard_task;
class c_online_service_record_manager;
extern "C" c_virtual_keyboard_task *g_virtual_keyboard_task_instance;
extern c_online_service_record_manager g_online_service_record_manager;

#endif // NETWORKING_ONLINE_ONLINE_GUIDE_XENON_H
