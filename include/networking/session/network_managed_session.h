#ifndef NETWORKING_SESSION_NETWORK_MANAGED_SESSION_H
#define NETWORKING_SESSION_NETWORK_MANAGED_SESSION_H

#include "networking/session/network_session_class.h"

// Functions defined in tu/networkinglibxbox/network_managed_session.cpp.

struct s_transport_secure_identifier;

void managed_session_modify_slot_counts(long managed_session_index, long private_slot_count, long public_slot_count, bool friends_only, bool lock_slots);
bool managed_session_get_id(long managed_session_index, s_transport_secure_identifier *identifier);
long managed_session_count_master_sessions();
void managed_session_commit_new_host(long managed_session_index);
void managed_session_cancel_new_host(long managed_session_index);
void managed_session_players_remove_complete(long managed_session_index, bool success, unsigned long return_result);
void managed_session_process_pending_operations(long managed_session_index);

struct s_online_session_player;
struct s_transport_secure_address;
struct s_transport_session_description;
struct transport_address;
enum e_transport_platform;

bool managed_session_get_security_information(long managed_session_index, bool use_new_security_key, s_transport_session_description *session_description, e_transport_platform *secure_key_platform);

extern "C" void managed_session_delete(long managed_session_index);
extern "C" void managed_session_reset_session(long managed_session_index, bool delay);
extern "C" void managed_session_add_players(long managed_session_index, const unsigned __int64 *xuids,
    const bool *online_enabled, const bool *as_privates, long xuid_count);
extern "C" void managed_session_game_start(long managed_session_index);
extern "C" void managed_session_game_end(long managed_session_index);
extern "C" long managed_session_retrieve_security_information(const transport_address *usable_address, long address_platform,
    s_transport_session_description *session_description, s_transport_secure_address *secure_address);
extern "C" unsigned char managed_session_is_valid_handle(void *handle);
extern "C" void managed_session_use_new_host(long managed_session_index);
extern "C" void remove_from_player_list(s_online_session_player *players, long player_count, const unsigned __int64 *xuids, long xuid_count);
extern "C" void managed_session_remove_players(long managed_session_index, const unsigned __int64 *xuids, long xuid_count);

struct s_online_managed_session;
struct s_online_session_manager_globals;

long managed_session_who_has_this_session_id(struct s_transport_secure_identifier const * session_id);
void managed_session_delete_session_internal(long managed_session_index, s_online_managed_session *managed_session);
bool managed_session_build_removal_xuid_list(long managed_session_index);
bool managed_session_build_add_xuid_list(long managed_session_index);
extern "C" void add_to_player_list(s_online_session_player *players, long player_count, const unsigned __int64 *xuids,
    const bool *online_enabled, const bool *privates, long xuid_count);
long managed_session_allocate(void);
void managed_session_successful_creation_complete(long managed_session_index);
void managed_session_creation_complete(long managed_session_index, bool success, unsigned long return_result);
void managed_session_successful_delete_complete(long managed_session_index);
void managed_session_deletion_complete(long managed_session_index, bool success, unsigned long return_result);
void managed_session_successful_host_migration_creation_complete(long managed_session_index);
extern "C" void managed_session_successful_delete_host_migration_complete(long managed_session_index);
extern "C" void managed_session_host_migration_creation_complete(long index, bool success);
void managed_session_successful_players_add_complete(long managed_session_index);
void managed_session_completely_reset_session_on_error(long managed_session_index);

// Data defined in tu/networkinglibxbox/network_managed_session.cpp that other units use.
extern s_online_session_manager_globals online_session_manager_globals;
bool managed_session_can_create_session(enum e_network_session_class session_class);

void managed_session_connect_client_to_new_host(long managed_session_index, const s_transport_session_description *session_description, e_transport_platform secure_key_platform);

#endif // NETWORKING_SESSION_NETWORK_MANAGED_SESSION_H
