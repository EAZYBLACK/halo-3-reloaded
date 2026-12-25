#ifndef INTERFACE_USER_INTERFACE_CONTROLLER_GLOBALS_H
#define INTERFACE_USER_INTERFACE_CONTROLLER_GLOBALS_H

#include <stddef.h>
#include "interface/event_manager_types.h"
#include "networking/transport/transport_security_types.h"

struct s_user_interface_controller
{
    unsigned long bungienet_user_flags;
    unsigned char hopper_access_flags;
    unsigned char desires_veto;
    unsigned char desires_rematch;
    unsigned char griefer;
    unsigned char notification_pending;
    unsigned long online_presence_flags;
    unsigned char online_session_id_valid;
    s_transport_secure_identifier online_session_id;
};

struct s_user_interface_controller_globals
{
    s_user_interface_controller controllers[4];
    __declspec(align(8)) s_event_record queued_events[4];
    unsigned char controller_removed_dialog_required[4];
    unsigned char suppressed;
};

extern "C" s_user_interface_controller_globals g_user_interface_controller_globals;

typedef char ui_controller_size[(sizeof(s_user_interface_controller) == 0x1c) ? 1 : -1];
typedef char ui_controller_queued_events_offset[(offsetof(s_user_interface_controller_globals, queued_events) == 0x70) ? 1 : -1];
typedef char ui_controller_errors_offset[(offsetof(s_user_interface_controller_globals, controller_removed_dialog_required) == 0xb0) ? 1 : -1];

#endif
