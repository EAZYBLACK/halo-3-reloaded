#ifndef NETWORKING_LOGIC_NETWORK_BANHAMMER_H
#define NETWORKING_LOGIC_NETWORK_BANHAMMER_H

// Functions defined in tu/networkinglibxbox/network_banhammer.cpp that other units call.

#include "networking/online/online_service_record.h"

enum e_controller_index;
enum e_hopper_load_status;

e_hopper_load_status network_banhammer_loaded_for_controller(e_controller_index controller_index, bool *unused_status);

bool network_banhammer_initialize();
void network_banhammer_upload_network_statistics();
void network_banhammer_report_on_cheaters(void);
void network_banhammer_update_controllers();
void network_banhammer_update_machine(void);

class c_life_cycle_state_handler;
extern "C" bool life_cycle_state_handler_matchmaking_arbitration_ready_to_update_repeated_play(const c_life_cycle_state_handler *owner);

extern "C" void network_banhammer_find_cheaters_in_current_session(void);
extern "C" bool network_banhammer_check_manifest_for_file_hash(const unsigned char *signature);
extern "C" unsigned short network_life_cycle_session_get_campaign_insertion_point(void);
extern "C" void online_service_record_manager_update(c_online_service_record_manager *download);
extern "C" void network_banhammer_update_map_file_manifest();
extern "C" void network_banhammer_update_live_ban(void); // TU2 0x3ea550

// Data defined in tu/networkinglibxbox/network_banhammer.cpp that other units use.
struct s_network_banhammer_globals;
extern s_network_banhammer_globals g_network_banhammer_globals;


#endif // NETWORKING_LOGIC_NETWORK_BANHAMMER_H
