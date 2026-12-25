#ifndef INTERFACE_USER_INTERFACE_NETWORKING_H
#define INTERFACE_USER_INTERFACE_NETWORKING_H

#include "shell/shell_types.h"
#include "interface/gui_network_session_advertisement_types.h"
#include "networking/session/network_session_class.h"

// Functions defined in tu/interfacelibxbox/user_interface_networking.cpp.

class c_game_results;

bool user_interface_networking_get_closed(void);
e_gui_network_session_advertisement_mode user_interface_networking_get_session_advertisement(void);
bool user_interface_networking_build_is_compatible(long executable_type, long executable_version, long compatible_version);
long user_interface_networking_get_current_party_size(void);
bool user_interface_networking_set_closed(bool closed);
const c_game_results *user_interface_networking_get_final_game_results();
void user_interface_networking_join_update(void);
bool user_interface_networking_should_show_teams(void);
void user_interface_networking_start_game_when_ready_update(void);
void user_interface_network_dialogs_update();

class c_dialog_result_message;
bool user_interface_networking_handle_dialog_result(const c_dialog_result_message *dialog_result_message);

extern "C" bool user_interface_networking_xbox_guide_was_active_recently(void);
extern "C" long user_interface_networking_get_current_location(void);
extern "C" bool user_interface_networking_dialogs_handle_results(const c_dialog_result_message *dialog_result_message);
extern "C" bool user_interface_networking_set_session_advertisement(long advertisement_mode);
extern "C" bool user_interface_reset_networking_to_pregame(void);
extern "C" void user_interface_initialize_coop_game_settings(int unused_context, int controller_index);
e_controller_index user_interface_networking_get_saved_game_controller(void);

struct s_transport_secure_address;
struct s_transport_secure_identifier;
struct s_transport_secure_key;

void user_interface_join_remote_session(bool join_to_public_slots, e_network_session_class session_class,
    const s_transport_secure_identifier *remote_session_id, const s_transport_secure_address *remote_host_address,
    const s_transport_secure_key *key);

#include "networking/session/network_session_types.h"
#include "networking/session/network_session_boot_reason_types.h"
#include "tag_files/string_ids.h"
void user_interface_networking_notify_booted_from_session(e_network_session_type session_type, e_network_session_boot_reason boot_reason);
#endif // INTERFACE_USER_INTERFACE_NETWORKING_H
