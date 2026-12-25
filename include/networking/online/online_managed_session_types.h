#ifndef NETWORKING_ONLINE_ONLINE_MANAGED_SESSION_TYPES_H
#define NETWORKING_ONLINE_ONLINE_MANAGED_SESSION_TYPES_H

#include "networking/online/online_context_types.h"
#include "networking/online/online_managed_session_flags.h"

#include "cseries/async_xoverlapped_types.h"
#include "cseries/cseries_wrapped.h"
#include "networking/transport/transport_security_types.h"
#include <stddef.h>

#include "networking/online/online_session_types.h"

#include "networking/online/online_managed_session_task.h"


typedef c_flags_no_init<e_online_managed_session_flags, unsigned long, k_online_managed_session_flags_count> c_online_managed_session_flags;
typedef c_flags_no_init<e_online_managed_session_operation_flags, unsigned short,
    k_online_managed_session_operation_flags_count> c_online_managed_session_operation_flags;

struct s_online_managed_session
{
    long session_class;
    long secure_key_platform;
    union { unsigned long flags; c_online_managed_session_flags managed_flags; };
    union { unsigned short primary_flags; unsigned short current_operation_flags; c_online_managed_session_operation_flags current_operation_bits; };
    union { unsigned short secondary_flags; unsigned short pending_operation_flags; c_online_managed_session_operation_flags pending_operation_bits; };
    c_managed_session_overlapped_task overlapped_task;
    unsigned long time_of_last_failure;
    bool not_connected_to_live;
    bool has_no_valid_address;
    bool has_conflicting_session_id;
    s_online_session desired_online_session_state;
    s_online_session transitory_online_session_state;
    s_online_session actual_online_session_state;
    unsigned __int64 session_player_operation_xuids[16];
    bool session_player_operation_online_enabled[16];
    bool session_player_operation_as_privates[16];
    long session_player_operation_count;
    bool we_are_the_new_host;
    bool we_were_the_host;
    s_transport_session_description host_migration_description;
    s_online_context creation_contexts[4];
    long context_count;
};

struct s_online_session_manager_globals
{
    union { unsigned short current_operation_flags; c_online_managed_session_operation_flags current_operations; };
    s_online_managed_session managed_sessions[8];
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char managed_session_task_size[(sizeof(void *) != 4 || sizeof(c_managed_session_overlapped_task) == 0xf8) ? 1 : -1];
typedef char online_managed_session_size[(sizeof(void *) != 4 || sizeof(s_online_managed_session) == 0x638) ? 1 : -1];
typedef char online_managed_session_actual_online_session_state_offset[(sizeof(void *) != 4 || offsetof(s_online_managed_session, actual_online_session_state) == 0x3d0) ? 1 : -1];
typedef char online_managed_session_context_offset[(sizeof(void *) != 4 || offsetof(s_online_managed_session, creation_contexts) == 0x614) ? 1 : -1];
typedef char online_session_manager_managed_sessions_offset[(offsetof(s_online_session_manager_globals, managed_sessions) == 8) ? 1 : -1];
#endif

#endif // NETWORKING_ONLINE_ONLINE_MANAGED_SESSION_TYPES_H
