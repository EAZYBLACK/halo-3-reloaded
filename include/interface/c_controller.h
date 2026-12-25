#ifndef INTERFACE_C_CONTROLLER_H
#define INTERFACE_C_CONTROLLER_H

#include "shell/shell.h"

// Functions defined in tu/interfacelibxbox/c_controller.cpp.

extern "C" void controllers_update(unsigned long current_milliseconds);
extern "C" unsigned long get_unlocked_primary_skulls();
extern "C" unsigned long get_unlocked_secondary_skulls();
extern "C" void controllers_process_messages();

struct c_controller_interface;

extern "C" bool controller_interface_is_gold_live(c_controller_interface *controller);
extern "C" short controller_interface_get_or_create_user_index(c_controller_interface *controller);
extern "C" e_controller_index controller_get_first_non_guest_signed_in_controller();
extern "C" bool gui_start_menu_hq_service_record_file_share_user_meets_file_share_requirements(e_controller_index controller_index, long *out_failure_reason);
e_controller_index controller_get_first_signed_in_controller();
bool voice_device_is_connected(e_controller_index controller_index);

extern "C" bool g_controller_silver_or_gold_live_cache[4];
extern "C" bool g_controller_live_gold_nonguest_cache[4];

#endif // INTERFACE_C_CONTROLLER_H
