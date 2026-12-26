// networkinglibxbox/network_managed_session.obj: from the records 0x3fd378 0x3fd418 0x3fd428 0x3fd438 0x3fd458 0x3fd4e8 0x3fd5b8 0x3fd6f8 0x3fd888 0x3fd908 0x3fda08 0x3fdad0 0x3fdb60 0x3fdbd8 0x3fdf00 0x3fdfb0 0x3fe040 0x3fe230 0x3fe300 0x3fe418 0x3fe4a8 0x3fe5b8 0x3fe638 0x3fe7a0 0x3fe8a0 0x3fe988 0x3feb68 0x3ff238 0x3ff3c0 0x3ff7d8 0x3ff978 0x3ff9e0 0x3ffb08 0x3ffc38 0x3ffd38 0x3ffde8 0x3ffee0 0x3fffd0 0x400140 0x400260 0x400340 0x4003c0 0x400468 0x4004c0 0x4005b0 0x400620 0x4006a0 0x400748 0x4007a8 0x400860 0x4008c0 0x400920 0x42d268
// @flags /TP /O2 /Oc
#include "networking/online/online_managed_session_flags.h"
#include "networking/logic/logic_matchmaking_seeker.h"
#include "networking/online/online_session_search_xenon.h"
#include "cseries/crt_xdk.h"
#include "cseries/xdk_session.h"
#include "networking/transport/transport_globals.h"
#include "networking/transport/transport_available.h"
#include "cseries/cseries_types.h"
#include "cseries/bit_operations.h"
#include "shell/shell.h"
#include "cseries/async_xoverlapped.h"
#include "networking/logic/network_bandwidth.h"
#include "networking/online/online_xenon.h"
#include "networking/session/network_managed_session.h"
#include "networking/session/network_managed_session_status.h"
#include "networking/transport/transport_qos.h"
#include "networking/logic/logic_managed_user.h"
#include "networking/online/online_session_xenon.h"
#include "networking/session/network_session_class.h"
#include "networking/transport/transport_security.h"
#include "networking/transport/transport_security_types.h"
#include "networking/transport/transport_platform_types.h"
#include "networking/session/network_session_membership.h"
#include "networking/session/network_session.h"
#include "networking/session/network_session_types.h"
#include <string.h>
#include <stdlib.h>
#include "networking/online/online_session_types.h"
#include "networking/online/online_managed_session_access.h"
#if defined(__clang__)
#include "networking/logic/network_bandwidth_globals.h"
#endif
#include "cseries/async_xoverlapped_types.h"
#include "networking/online/online_managed_session_task.h"
#include "networking/logic/network_managed_session_services.h"
#include "networking/transport/transport_security_globals.h"
#include "networking/network_globals.h"
#include "networking/network_time_types.h"
#include "networking/logic/logic_managed_user_types.h"
#include "networking/network_time_access.h"
#include <new>
#include "interface/controller_types.h"
#include "networking/session/network_session_interface_types.h"
#include "networking/online/online_presence_accessors.h"
#include "interface/controller_inline.h"
#include "networking/session/network_session_manager.h"
#include "networking/session/network_session_manager_globals.h"
#include "networking/network_configuration_types.h"
#include "networking/network_configuration.h"
#include "networking/network_time_since_access.h"
#include "networking/logic/network_bandwidth_globals.h"
#include "xbox/xnet_services.h"
#include "networking/session/network_session_parameter_observer.h"
#include "networking/online/managed_session_status_flags.h"
enum e_network_session_class;
struct s_transport_session_description;
enum e_transport_platform;
struct s_transport_secure_identifier;
// @address 0x416738 ?managed_session_modify_slot_counts@@YAXJJJ_N0@Z
// @address 0x4176b8 ?managed_session_cancel_new_host@@YAXJ@Z
// @address 0x419590 ?managed_session_game_start_complete@@YAXJ_NK@Z
// @address 0x4195f0 ?managed_session_game_end_complete@@YAXJ_NK@Z
// @address 0x416d70 managed_session_get_status
// @address 0x417148 ?managed_session_get_id@@YA_NJPAUs_transport_secure_identifier@@@Z
// @address 0x416218 ?managed_session_who_has_this_session_id@@YAJPBUs_transport_secure_identifier@@@Z
// @address 0x418710 ?managed_session_build_removal_xuid_list@@YA_NJ@Z
// @address 0x418838 ?managed_session_build_add_xuid_list@@YA_NJ@Z
// @address 0x418968 add_to_player_list
// @address 0x418a68 remove_from_player_list
// @address 0x416ce0 managed_session_game_end
// @address 0x416c30 managed_session_game_start
// @address 0x4172e8 managed_session_handle_valid
// @address 0x418f90 ?managed_session_successful_delete_complete@@YAXJ@Z
// @address 0x419198 managed_session_successful_delete_host_migration_complete
// @address 0x419350 ?managed_session_successful_players_add_complete@@YAXJ@Z
// @address 0x419478 ?managed_session_successful_players_remove_complete@@YAXJ@Z
// @address 0x21f028 ?overlapped_task_terminate@@YAXPAVc_overlapped_task@@@Z
// @address 0x3ec028 ?transport_qos_listener_initiate@@YA_NPBUs_transport_secure_identifier@@@Z
// @address 0x90608 GetTickCount
// @address 0x9a4c8 ?is_signed_in_to_machine@c_controller_interface@@QBA_NXZ
// @address 0x61fbb8 XNetUnregisterKey
// @address 0x4186a8 ?managed_session_delete_host_migration_internal@@YAXJPAUs_online_managed_session@@@Z
// @address 0x418c10 ?get_first_signed_in_controller_index@@YA?AW4e_controller_index@@XZ
// @address 0x416188 ?managed_session_can_create_session@@YA_NW4e_network_session_class@@@Z
// @address 0x4162e8 managed_session_create_host
// @address 0x4165b8 managed_session_delete
// @address 0x416638 managed_session_reset_session
// @address 0x416800 managed_session_add_players
// @address 0x416f60 ?managed_session_get_security_information@@YA_NJ_NPAUs_transport_session_description@@PAW4e_transport_platform@@@Z
// @address 0x417030 managed_session_retrieve_security_information
// @address 0x4174d0 managed_session_use_new_host
// @address 0x45bee8 ?filter_local_users@c_managed_session_overlapped_task@@IAAXJPB_KPB_N1@Z

struct transport_address;
enum e_transport_platform;
struct s_transport_secure_identifier;
struct s_transport_secure_address;
struct s_managed_session_creation_flags {
    unsigned char bits;
    inline bool test(int bit) const { return (bits >> bit) & 1; }
};

struct s_network_managed_session_empty_description {
    unsigned char identifier[8];
    unsigned long data[13];
};

typedef char managed_session_entry_size[(sizeof(void *) != 4 || ((sizeof(s_online_managed_session) == 0x638))) ? 1 : -1];
typedef char managed_session_desired_online_session_state_offset[(sizeof(void *) != 4 || ((offsetof(s_online_managed_session, desired_online_session_state) == 0x110))) ? 1 : -1];
typedef char managed_session_actual_online_session_state_offset[(sizeof(void *) != 4 || ((offsetof(s_online_managed_session, actual_online_session_state) == 0x3d0))) ? 1 : -1];
typedef char managed_session_globals_size[(sizeof(void *) != 4 || ((sizeof(s_online_session_manager_globals) == 0x31c8))) ? 1 : -1];
s_online_session_manager_globals online_session_manager_globals;

// match: 0x75a494: the 8-aligned value map comes first so no alignment gap follows the 24-byte id map
// @address 0x75a4c8 k_online_context_value_map
unsigned long k_online_context_value_map[] =
{
    0x00000000,
    0x00000001,
    0x00000000,
    0x00000001,
    0x00000000,
    0x00000000,
    0x00000001,
    0x00000002,
    0x00000000,
    0x00000001,
    0x00000002,
    0x00000000,
    0x00000001,
    0x00000002,
    0x00000003,
    0x00000004,
    0x00000005,
    0x00000006,
    0x00000007,
    0x00000008,
    0x00000009,
    0x0000000a,
    0x00000000,
    0x00000001,
    0x00000002,
    0x00000003,
    0x00000004,
    0x00000005,
    0x00000006,
    0x00000007,
    0x00000008,
    0x00000009,
    0x0000000a,
    0x0000000b,
    0x0000000c,
    0x0000000d,
    0x0000000e,
    0x0000000f,
    0x00000010,
    0x00000011,
    0x00000012,
    0x00000013,
    0x00000014,
    0x00000015,
    0x00000016,
    0x00000017,
    0x00000018,
    0x00000019,
    0x0000001a,
    0x0000001b,
    0x0000001c,
    0x0000001d,
    0x0000001e,
    0x0000001f,
    0x00000020,
    0x00000000,
    0x00000001,
    0x00000002,
    0x00000003,
    0x00000a00,
};

// @address 0x75a494 k_online_context_id_map
unsigned long k_online_context_id_map[] =
{
    0x0000800b,
    0x0000800a,
    0x00000016,
    0x00000013,
    0x00000014,
    0x00000015,
};

enum { k_maximum_players = 16 };

static __forceinline bool test_bit16(unsigned short flags, long bit)
{
  bool result = (flags >> bit) & 1;
  return result;
}

typedef int BOOL;


const char *c_managed_session_overlapped_task::get_context_string() const
{
    const char *context = "unknown";
    switch (m_overlapped_task) {
    case _process_create: context = "session create"; break;
    case _process_delete: context = "session delete"; break;
    case _process_modify: context = "session modify"; break;
    case _process_add_players: context = "session add players"; break;
    case _process_remove_players: context = "session remove players"; break;
    case _process_start: context = "session start"; break;
    case _process_end: context = "session end"; break;
    case _process_session_host_migrate:
    default: break;
    }
    return context;
}

void c_managed_session_overlapped_task::success(unsigned long return_result)
{
    m_result = true;
    m_return_result = return_result;
}

void c_managed_session_overlapped_task::failure(unsigned long calling_result, unsigned long overlapped_error,
    unsigned long overlapped_extended_error)
{
    m_result = false;
    m_return_result = overlapped_extended_error;
}

void c_managed_session_overlapped_task::complete()
{
    m_completion_routine(m_managed_session_index, m_result, m_return_result);
}


// @address 0x81d3e8 g_transport_security_globals
bool managed_session_can_create_session(enum e_network_session_class session_class)
{
    bool has_controller = get_first_signed_in_controller_index() != k_no_controller;
    bool session_available = g_transport_security_globals.local_address_valid;
    bool online_available = ::online_is_connected_to_live();

    if (((int)session_class) == _network_session_class_xbox_live)
        return has_controller && session_available && online_available;
    if (((int)session_class) == _network_session_class_system_link)
        return session_available;
    return true;
}

long managed_session_who_has_this_session_id(struct s_transport_secure_identifier const * session_id)
{
    long result = -1;
    for (long managed_session_index = 0;
        managed_session_index < sizeof(online_session_manager_globals.managed_sessions) / sizeof(online_session_manager_globals.managed_sessions[0]);
        managed_session_index++)
    {
        if ((online_session_get(managed_session_index)->flags & (1 << _online_managed_session_allocated_bit)) != 0)
        {
            s_online_managed_session *session = online_session_get(managed_session_index);
            if (memcmp(session_id, &session->desired_online_session_state.session_description, sizeof(s_transport_secure_identifier)) == 0 ||
                memcmp(session_id, &session->actual_online_session_state.session_description.id,
                    sizeof(s_transport_secure_identifier)) == 0)
            {
                if (result != -1)
                    return -1;
                result = managed_session_index;
            }
        }
    }
    return result;
}

struct transport_address;
struct s_transport_secure_address;
extern "C" long managed_session_create_host(long session_class, s_managed_session_creation_flags creation_flags, long secure_key_platform,
    long private_slot_count, long public_slot_count, const s_online_context *creation_contexts, long context_count)
{
    long index = managed_session_allocate();
    if (index != -1) {
        s_online_managed_session *session = online_session_get(index);
        session->session_class = session_class;
        session->secure_key_platform = _transport_platform_xenon;
        session->desired_online_session_state.private_slot_count = 0;
        session->desired_online_session_state.public_slot_count = 0;
        session_flag_set(session->flags, _online_managed_session_master_bit, creation_flags.test(_managed_session_creation_master_session_bit));
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_create_as_host_bit, true);
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_multiplayer_bit, true);
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_uses_stats_bit, true);
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_uses_matchmaking_bit, creation_flags.test(_session_creation_uses_matchmaking_bit));
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_uses_presence_bit, creation_flags.test(_session_creation_uses_presence_bit));
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_uses_arbitration_bit, creation_flags.test(_session_creation_uses_arbitration_bit));
        s_online_managed_session *create = session;
        create->context_count = 2;
        memcpy(create->creation_contexts, creation_contexts, sizeof(s_online_context) * 2);
        operation_flag_set(session->pending_operation_flags, _online_managed_session_create_bit, true);
    }
    return index;
}

// @address 0x416428 ?managed_session_create_client@@YAJW4e_network_session_class@@V?$c_flags@W4e_managed_session_creation_flags@@E$03@@W4e_transport_platform@@JJPBUs_transport_secure_identifier@@PBUs_transport_secure_address@@PBUs_transport_secure_key@@PBUs_online_context@@J@Z
long managed_session_create_client(e_network_session_class session_class,
    c_flags<e_managed_session_creation_flags, unsigned char, 4> creation_flags,
    e_transport_platform secure_key_platform, long private_slot_count, long public_slot_count,
    const s_transport_secure_identifier *session_id, const s_transport_secure_address *host_address,
    const s_transport_secure_key *key, const s_online_context *creation_contexts, long context_count)
{
    long index = managed_session_allocate();
    if (index != -1) {
        s_online_managed_session *session = online_session_get(index);
        session->session_class = session_class;
        session->secure_key_platform = secure_key_platform;
        session->desired_online_session_state.private_slot_count = 0;
        session->desired_online_session_state.public_slot_count = 16;
        session->desired_online_session_state.session_description.host_address = *host_address;
        session->desired_online_session_state.session_description.id = *session_id;
        session->desired_online_session_state.session_description.key = *key;
        session_flag_set(session->flags, _online_managed_session_master_bit, creation_flags.test(_managed_session_creation_master_session_bit));
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_multiplayer_bit, true);
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_uses_stats_bit, true);
        // These bits keep the same positions when c_network_session copies them to the managed flags.
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_uses_matchmaking_bit, creation_flags.test((e_managed_session_creation_flags)_session_creation_uses_matchmaking_bit));
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_uses_presence_bit, creation_flags.test((e_managed_session_creation_flags)_session_creation_uses_presence_bit));
        operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_uses_arbitration_bit, creation_flags.test((e_managed_session_creation_flags)_session_creation_uses_arbitration_bit));
        s_online_managed_session *create = session;
        create->context_count = 2;
        memcpy(create->creation_contexts, creation_contexts, sizeof(s_online_context) * 2);
        operation_flag_set(session->pending_operation_flags, _online_managed_session_create_bit, true);
    }
    return index;
}

extern "C" void managed_session_delete(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    if (!online_managed_session_test_bit(session->flags, _online_managed_session_created_bit) && (session->current_operation_flags & 0x7ff) == 0) {
        operation_flag_set(session->pending_operation_flags, _online_managed_session_delete_bit, true);
        operation_flag_set(session->pending_operation_flags, _online_managed_session_free_bit, true);
        managed_session_delete_session_internal(managed_session_index, session);
        return;
    }
    operation_flag_set(session->pending_operation_flags, _online_managed_session_delete_bit, true);
    operation_flag_set(session->pending_operation_flags, _online_managed_session_free_bit, true);
    session_flag_set(session->flags, _online_managed_session_pending_retry_bit, false);
    session->time_of_last_failure = 0;
}

// @address 0x8e64d8 network_time_globals
extern "C" void managed_session_reset_session(long managed_session_index, bool delay)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    operation_flag_set(session->pending_operation_flags, _online_managed_session_delete_bit, true);
    operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_create_as_host_bit, true);
    session->we_are_the_new_host = true;
    operation_flag_set(session->pending_operation_flags, _online_managed_session_create_host_migration_bit, false);
    operation_flag_set(session->pending_operation_flags, _online_managed_session_create_bit, true);
    operation_flag_set(session->pending_operation_flags, _online_managed_session_modify_session_bit, true);
    operation_flag_set(session->pending_operation_flags, _online_managed_session_players_add_bit, true);
    if (delay) {
        session_flag_set(session->flags, _online_managed_session_pending_retry_bit, true);
        session->time_of_last_failure = network_time_globals.time_locked ? network_time_globals.time_locked_timestamp : GetTickCount();
    } else {
        session_flag_set(session->flags, _online_managed_session_pending_retry_bit, false);
        session->time_of_last_failure = 0;
    }
}

void managed_session_modify_slot_counts(long managed_session_index, long private_slot_count, long public_slot_count,
    bool friends_only, bool lock_slots)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    if (session->desired_online_session_state.private_slot_count != private_slot_count || session->desired_online_session_state.public_slot_count != public_slot_count ||
        test_bit16(session->desired_online_session_state.flags.m_storage, _online_session_join_via_presence_friends_only_bit) != friends_only) {
        session->desired_online_session_state.private_slot_count = private_slot_count;
        session->desired_online_session_state.public_slot_count = public_slot_count;
        if (friends_only)
            session->desired_online_session_state.flags.m_storage |= 1 << _online_session_join_via_presence_friends_only_bit;
        else
            session->desired_online_session_state.flags.m_storage &= ~(1 << _online_session_join_via_presence_friends_only_bit);
        operation_flag_set(session->pending_operation_flags, _online_managed_session_modify_session_bit, true);
        session_flag_set(session->flags, _online_managed_session_pending_retry_bit, false);
        session->time_of_last_failure = 0;
    }
    if (lock_slots && !online_managed_session_test_bit(session->flags, _online_managed_session_master_bit) && !online_managed_session_test_bit(session->flags, _online_managed_session_flags_locked_bit))
        session_flag_set(session->flags, _online_managed_session_locking_flags_bit, true);
}

extern "C" void managed_session_add_players(long managed_session_index, const unsigned __int64 *xuids,
    const bool *online_enabled, const bool *as_privates, long xuid_count)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    add_to_player_list(session->desired_online_session_state.players, 16, xuids, online_enabled, as_privates, xuid_count);
    session_flag_set(session->flags, _online_managed_session_players_add_pending_bit, true);
    operation_flag_set(session->pending_operation_flags, _online_managed_session_modify_session_bit, true);
    operation_flag_set(session->pending_operation_flags, _online_managed_session_players_add_bit, true);
    session_flag_set(session->flags, _online_managed_session_pending_retry_bit, false);
    session->time_of_last_failure = 0;
}

class c_network_session_membership;
// @address 0x6d39f0 XSessionModify
// @address 0x6d3b58 XSessionJoinRemote
// @address 0x6d3c00 XSessionLeaveRemote

static __forceinline void player_flag_set(unsigned short &flags, long bit, bool value)
{
    if (value)
        flags |= 1 << bit;
    else
        flags &= ~(1 << bit);
}

#if !defined(_XBOX) || defined(__clang__)
extern "C" bool port_is_virtual_bot_xuid(unsigned __int64 xuid);
#endif

// @address 0x416908 ?managed_session_synchronize_to_player_list@@YA_NJPAVc_network_session_membership@@@Z
bool managed_session_synchronize_to_player_list(long managed_session_index, c_network_session_membership *session_membership)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    s_online_session_player *players = session->desired_online_session_state.players;
    long count = 0;
    bool result = true;
    memset(players, 0, sizeof(s_online_session_player) * 16);
    for (long player_index = (session_membership)->get_first_player(); player_index != -1;
        player_index = (session_membership)->get_next_player(player_index))
    {
        s_network_session_player *player = session_membership->get_player(player_index);
        unsigned __int64 xuid = player->player_data.client.xuid;
        if (xuid == 0)
            continue;
#if !defined(_XBOX) || defined(__clang__)
        if (port_is_virtual_bot_xuid(xuid))
            continue;
#endif
        long duplicate = 0;
        if (count > 0)
        {
            const unsigned __int64 *scan = &players->xuid;
            do
            {
                if (xuid == *scan)
                    break;
                duplicate++;
                scan += 2;
            } while (duplicate < count);
            if (duplicate < count)
                continue;
        }
        players[count].xuid = xuid;
        player_flag_set(players[count].flags.m_storage, _online_session_player_valid_bit, true);
        player_flag_set(players[count].flags.m_storage, _online_session_player_is_online_enabled_bit, player->player_data.client.is_online_enabled);
        player_flag_set(players[count].flags.m_storage, _online_session_player_occupies_private_slot_bit, !player->player_occupies_a_public_slot);
        count++;
    }
    if (::managed_session_build_removal_xuid_list(managed_session_index))
    {
        if (session->session_class == _network_session_class_xbox_live)
        {
            c_managed_session_overlapped_task *task = &session->overlapped_task;
            bool remove_ok = true;
            long queued_count = session->session_player_operation_count;
            long filtered_count = 0;
            long i = 0;
            if (queued_count > 0)
            {
                unsigned __int64 *dest = task->m_player_xuids;
                const unsigned __int64 *src = session->session_player_operation_xuids;
                do
                {
                    if (session->session_player_operation_online_enabled[i])
                    {
                        *dest = *src;
                        dest++;
                        filtered_count++;
                    }
                    src++;
                    i++;
                } while (i < queued_count);
            }
            task->m_player_count = filtered_count;
            if (filtered_count != 0 && XSessionLeaveRemote(session->transitory_online_session_state.handle, filtered_count, task->m_player_xuids, 0) != 0)
                remove_ok = false;
            result = remove_ok;
        }
        if (session->session_player_operation_count != 0)
            remove_from_player_list(session->actual_online_session_state.players, 16, session->session_player_operation_xuids, session->session_player_operation_count);
        session->session_player_operation_count = 0;
    }
    bool success = result;
    if (success && session->session_class == _network_session_class_xbox_live && session->desired_online_session_state.handle != 0)
    {
        if (!online_managed_session_test_bit(session->flags, _online_managed_session_flags_locked_bit))
        {
            success = true;
            s_online_session *slot_state = &session->desired_online_session_state;
            long private_slot_count;
            long public_slot_count;
            unsigned long session_flags = calculate_slot_counts(slot_state,
                &session->actual_online_session_state, &private_slot_count, &public_slot_count);
            if (XSessionModify(slot_state->handle, session_flags, public_slot_count, private_slot_count, 0) != 0)
                success = false;
            if (online_managed_session_test_bit(session->flags, _online_managed_session_locking_flags_bit))
                session_flag_set(session->flags, _online_managed_session_flags_locked_bit, true);
        }
        session->actual_online_session_state.flags.m_storage = session->transitory_online_session_state.flags.m_storage;
        session->actual_online_session_state.public_slot_count = session->transitory_online_session_state.public_slot_count;
        session->actual_online_session_state.private_slot_count = session->transitory_online_session_state.private_slot_count;
    }
    if (success && ::managed_session_build_add_xuid_list(managed_session_index))
    {
        if (session->session_class == _network_session_class_xbox_live)
        {
            c_managed_session_overlapped_task *task = &session->overlapped_task;
            success = true;
            task->filter_local_users(session->session_player_operation_count, session->session_player_operation_xuids, (const bool *)session->session_player_operation_online_enabled,
                (const bool *)session->session_player_operation_as_privates);
            if (task->m_player_count != 0 &&
        XSessionJoinRemote(session->transitory_online_session_state.handle, task->m_player_count, task->m_player_xuids,
            (const int *)task->m_private_slots, 0) != 0)
                success = false;
        }
        managed_session_successful_players_add_complete(managed_session_index);
    }
    session_flag_set(session->flags, _online_managed_session_players_add_succeeded_bit, false);
    session_flag_set(session->flags, _online_managed_session_players_add_failed_bit, false);
    return success;
}

extern "C" void managed_session_game_start(long managed_session_index)
{
  unsigned short query;
  managed_session_get_status(&query, managed_session_index);
  if (test_bit16(query, _managed_session_game_started_bit) && !test_bit16(query, _managed_session_game_ended_bit) && !test_bit16(query, _managed_session_game_end_in_progress_bit))
    managed_session_game_end(managed_session_index);
  s_online_managed_session *session = online_session_get(managed_session_index);
  operation_flag_set(session->pending_operation_flags, _online_managed_session_game_start_bit, true);
  session_flag_set(session->flags, _online_managed_session_game_started_bit, false);
  session_flag_set(session->flags, _online_managed_session_game_start_failed_bit, false);
  session_flag_set(session->flags, _online_managed_session_pending_retry_bit, false);
  session->time_of_last_failure = 0;
}

extern "C" void managed_session_game_end(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    if (test_bit16(session->pending_operation_flags, _online_managed_session_game_start_bit)) {
        operation_flag_set(session->pending_operation_flags, _online_managed_session_game_start_bit, false);
        session_flag_set(online_session_get(managed_session_index)->flags, _online_managed_session_game_started_bit, true);
        session_flag_set(online_session_get(managed_session_index)->flags, _online_managed_session_game_ended_bit, true);
    } else {
        operation_flag_set(session->pending_operation_flags, _online_managed_session_game_end_bit, true);
        session_flag_set(session->flags, _online_managed_session_game_ended_bit, false);
        session_flag_set(session->flags, _online_managed_session_game_end_failed_bit, false);
    }
    session_flag_set(session->flags, _online_managed_session_pending_retry_bit, false);
    session->time_of_last_failure = 0;
}

unsigned short *managed_session_get_status(unsigned short *result, long index)
{
  s_online_managed_session *entry = &online_session_manager_globals.managed_sessions[index];
  *result = 0;
  unsigned long flags = entry->flags;
  if (online_managed_session_test_bit(flags, _online_managed_session_created_bit))
    *result |= FLAG(_managed_session_creation_succeeded_bit);
  if (online_managed_session_test_bit(flags, _online_managed_session_creation_failed_bit))
    *result |= FLAG(_managed_session_creation_failed_bit);
  unsigned short primary = entry->current_operation_flags;
  if (test_bit16(primary, _online_managed_session_create_bit) || test_bit16(entry->pending_operation_flags, _online_managed_session_create_bit))
    *result |= FLAG(_managed_session_creation_in_progress_bit);
  if (online_managed_session_test_bit(flags, _online_managed_session_host_migration_in_process_bit))
    *result |= FLAG(_managed_session_host_migration_in_progress_bit);
  if (online_managed_session_test_bit(flags, _online_managed_session_host_migration_session_created_bit))
    *result |= FLAG(_managed_session_host_migration_session_created_bit);
  if (test_bit16(primary, _online_managed_session_create_host_migration_bit) || test_bit16(entry->pending_operation_flags, _online_managed_session_create_host_migration_bit))
    *result |= FLAG(_managed_session_host_migration_in_progress_bit);
  if (online_managed_session_test_bit(flags, _online_managed_session_players_add_succeeded_bit))
    *result |= FLAG(_managed_session_players_add_succeeded_bit);
  if (online_managed_session_test_bit(flags, _online_managed_session_players_add_failed_bit))
    *result |= FLAG(_managed_session_players_add_failed_bit);
  if (online_managed_session_test_bit(flags, _online_managed_session_players_add_pending_bit))
    *result |= FLAG(_managed_session_players_add_in_progress_bit);
  if (test_bit16(primary, _online_managed_session_game_start_bit) || test_bit16(entry->pending_operation_flags, _online_managed_session_game_start_bit))
    *result |= FLAG(_managed_session_game_start_in_progress_bit);
  if (online_managed_session_test_bit(flags, _online_managed_session_game_started_bit))
    *result |= FLAG(_managed_session_game_started_bit);
  if (online_managed_session_test_bit(flags, _online_managed_session_game_start_failed_bit))
    *result |= FLAG(_managed_session_game_start_failed_bit);
  if (test_bit16(primary, _online_managed_session_game_end_bit) || test_bit16(entry->pending_operation_flags, _online_managed_session_game_end_bit))
    *result |= FLAG(_managed_session_game_end_in_progress_bit);
  if (online_managed_session_test_bit(flags, _online_managed_session_game_ended_bit))
    *result |= FLAG(_managed_session_game_ended_bit);
  if (online_managed_session_test_bit(flags, _online_managed_session_game_end_failed_bit))
    *result |= FLAG(_managed_session_game_end_failed_bit);
  return result;
}

bool managed_session_get_security_information(
    long managed_session_index, bool use_new_security_key, struct s_transport_session_description *session_description, enum e_transport_platform *secure_key_platform)
{
    bool result = false;
    s_online_managed_session *entry = online_session_get(managed_session_index);
    if (managed_session_index != -1) {
        unsigned long flags = entry->flags;
        if (online_managed_session_test_bit(flags, _online_managed_session_created_bit)) {
            if (session_description) {
                if (use_new_security_key && online_managed_session_test_bit(flags, _online_managed_session_host_migration_in_process_bit) &&
                    online_managed_session_test_bit(flags, _online_managed_session_host_migration_session_created_bit) && !online_managed_session_test_bit(flags, _online_managed_session_host_migration_using_new_session_bit))
                    memcpy(session_description, &entry->host_migration_description, sizeof(*session_description));
                else
                    memcpy(session_description, &entry->actual_online_session_state.session_description, sizeof(*session_description));
            }
            if (secure_key_platform)
                *secure_key_platform = (e_transport_platform)entry->secure_key_platform;
            result = true;
        }
    }
    return result;
}

extern "C" long managed_session_retrieve_security_information(const transport_address *usable_address, long address_platform,
    s_transport_session_description *session_description, s_transport_secure_address *secure_address)
{
    long result = -1;
    s_transport_secure_identifier identifier;
    if (::transport_secure_identifier_retrieve((transport_address const *)usable_address, _transport_platform_xenon,
            &identifier, secure_address))
    {
        for (unsigned long index = 0; index < 8; ++index) {
            if (online_session_get(index)->flags & FLAG(_online_managed_session_allocated_bit)) {
                s_online_managed_session *session = online_session_get(index);
                if (memcmp(&identifier, &session->actual_online_session_state.session_description, sizeof(identifier)) == 0) {
                    result = index;
                    memcpy(session_description, &session->actual_online_session_state.session_description, sizeof(*session_description));
                    break;
                } else if (memcmp(&identifier, &session->host_migration_description, sizeof(identifier)) == 0) {
                    result = index;
                    memcpy(session_description, &session->host_migration_description, sizeof(*session_description));
                    break;
                }
            }
        }
    }
    return result;
}

// Whether the entry is valid (flag bit 4), copying out its 8-byte key when it is (the key is cleared
// first). The clear and the copy are memset and memcpy: the XDK expands both to counted byte loops.
bool managed_session_get_id(long managed_session_index, s_transport_secure_identifier *identifier)
{
  bool result = false;
  if (identifier)
    memset(identifier, 0, sizeof(*identifier));
  if (managed_session_index != -1) {
    s_online_managed_session *entry = &online_session_manager_globals.managed_sessions[managed_session_index];
    bool valid = online_managed_session_test_bit(entry->flags, _online_managed_session_created_bit);
    if (valid) {
      result = true;
      if (identifier)
        memcpy(identifier, &entry->actual_online_session_state.session_description.id, sizeof(entry->actual_online_session_state.session_description.id));
    }
  }
  return result;
}

long managed_session_count_master_sessions()
{
    long master_session_count = 0;
    unsigned long session_index;
    s_online_managed_session *session;
    for (session_index = 0; session_index < 8; session_index++) {
        if (online_managed_session_test_bit(online_session_get(session_index)->flags, _online_managed_session_allocated_bit)) {
            session = online_session_get(session_index);
            if (online_managed_session_test_bit(session->flags, _online_managed_session_master_bit)) {
                master_session_count++;
            }
        }
    }
    return master_session_count;
}
static __forceinline bool network_managed_session_description_is_empty(const s_transport_session_description *description)
{
    s_network_managed_session_empty_description empty = {0};
    return memcmp(description, &empty, sizeof(*description)) == 0;
}
// @address 0x417368 ?managed_session_connect_client_to_new_host@@YAXJPBUs_transport_session_description@@W4e_transport_platform@@@Z
void managed_session_connect_client_to_new_host(long managed_session_index, const s_transport_session_description *session_description,
    e_transport_platform secure_key_platform)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    if (network_managed_session_description_is_empty(session_description)) {
        managed_session_completely_reset_session_on_error(managed_session_index);
        return;
    }
    if ((bool)(_rotl(session->flags, 32 - _online_managed_session_host_migration_in_process_bit) & 1))
        managed_session_cancel_new_host(managed_session_index);
    session->we_are_the_new_host = false;
    session->we_were_the_host = (bool)((session->desired_online_session_state.flags.m_storage >> _online_session_create_as_host_bit) & 1);
    session->host_migration_description = *session_description;
    if (memcmp(session_description, &session->actual_online_session_state.session_description, sizeof(*session_description)) != 0) {
        operation_flag_set(session->pending_operation_flags, _online_managed_session_create_host_migration_bit, true);
        session_flag_set(session->flags, _online_managed_session_pending_retry_bit, false);
        session->time_of_last_failure = 0;
    } else {
        managed_session_successful_host_migration_creation_complete(managed_session_index);
    }
    session_flag_set(session->flags, _online_managed_session_host_migration_in_process_bit, true);
}

static __forceinline bool network_managed_session_get_handle(long index, void **handle)
{
    bool result = false;
    if (index != -1) {
        s_online_managed_session *session = online_session_get(index);
        if (session->actual_online_session_state.handle && session->actual_online_session_state.handle != (void *)-1) {
            *handle = session->actual_online_session_state.handle;
            result = true;
        }
    }
    return result;
}

extern "C" unsigned char managed_session_handle_valid(void *handle)
{
    void *session_handle;
    unsigned char result = false;
    for (unsigned long index = 0; index < 8; index++) {
        if (network_managed_session_get_handle(index, &session_handle) && session_handle == handle) {
            result = true;
            break;
        }
    }
    return result;
}

static __forceinline void set_session_host(unsigned short &flags, bool host)
{
    if (host)
        flags |= FLAG(_online_session_create_as_host_bit);
    else
        flags &= ~FLAG(_online_session_create_as_host_bit);
}

static __forceinline void restore_previous_description(s_online_managed_session *session)
{
    s_transport_session_description description = session->actual_online_session_state.session_description;
    session->desired_online_session_state.session_description = session->host_migration_description;
    session->transitory_online_session_state.session_description = session->host_migration_description;
    session->actual_online_session_state.session_description = session->host_migration_description;
    session->host_migration_description = description;
}

extern "C" void managed_session_use_new_host(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    restore_previous_description(session);
    session_flag_set(session->flags, _online_managed_session_host_migration_using_new_session_bit, true);
    set_session_host(session->desired_online_session_state.flags.m_storage, session->we_are_the_new_host);
    set_session_host(session->transitory_online_session_state.flags.m_storage, session->we_are_the_new_host);
    set_session_host(session->actual_online_session_state.flags.m_storage, session->we_are_the_new_host);
}

// @address 0x4175d0 ?managed_session_commit_new_host@@YAXJ@Z
void managed_session_commit_new_host(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    if (online_managed_session_test_bit(session->flags, _online_managed_session_host_migration_session_created_bit))
    {
        if (!online_managed_session_test_bit(session->flags, _online_managed_session_host_migration_using_new_session_bit))
            managed_session_use_new_host(managed_session_index);
        operation_flag_set(session->pending_operation_flags, _online_managed_session_delete_host_migration_bit, true);
        set_session_host(session->desired_online_session_state.flags.m_storage, session->we_are_the_new_host);
        set_session_host(session->transitory_online_session_state.flags.m_storage, session->we_are_the_new_host);
        set_session_host(session->actual_online_session_state.flags.m_storage, session->we_are_the_new_host);
    }
    session_flag_set(session->flags, _online_managed_session_host_migration_in_process_bit, false);
    session_flag_set(session->flags, _online_managed_session_host_migration_using_new_session_bit, false);
}

void managed_session_cancel_new_host(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    operation_flag_set(session->pending_operation_flags, _online_managed_session_create_host_migration_bit, false);
    if (session->session_class == _network_session_class_xbox_live && online_managed_session_test_bit(session->flags, _online_managed_session_host_migration_session_created_bit)) {
        if (!online_managed_session_test_bit(session->flags, _online_managed_session_host_migration_using_new_session_bit))
            restore_previous_description(session);
        operation_flag_set(session->pending_operation_flags, _online_managed_session_delete_host_migration_bit, true);
    } else {
        if (online_managed_session_test_bit(session->flags, _online_managed_session_host_migration_using_new_session_bit))
            restore_previous_description(session);
        if (test_bit16(session->current_operation_flags, _online_managed_session_create_host_migration_bit) || online_managed_session_test_bit(session->flags, _online_managed_session_host_migration_session_created_bit))
            operation_flag_set(session->pending_operation_flags, _online_managed_session_delete_host_migration_bit, true);
        set_session_host(session->desired_online_session_state.flags.m_storage, session->we_were_the_host);
        set_session_host(session->transitory_online_session_state.flags.m_storage, session->we_were_the_host);
        set_session_host(session->actual_online_session_state.flags.m_storage, session->we_were_the_host);
    }
    session_flag_set(session->flags, _online_managed_session_host_migration_in_process_bit, false);
    session_flag_set(session->flags, _online_managed_session_host_migration_using_new_session_bit, false);
}

// match: 0x61fbb8: SDK header adoption is blocked by this unit's current types/API arguments: 'DWORD' : redefinition; different basic types.


// @address 0x3b6bd0 ?transport_secure_key_create@@YA_NPAUs_transport_session_description@@W4e_transport_platform@@@Z
// @address 0x61fba8 XNetRegisterKey
// match: 0x61fba8: SDK header adoption is blocked by this unit's current types/API arguments: 'DWORD' : redefinition; different basic types.

// @address 0x21eee0 ?overlapped_task_start_internal@@YA_NPAVc_overlapped_task@@PBDJ@Z
static __forceinline bool network_managed_session_register_key(
    const s_transport_session_description *description, e_transport_platform platform)
{
    bool result = false;
    if (platform == _transport_platform_xenon &&
        XNetRegisterKey(&description->id, &description->key) == 0)
        result = true;
    return result;
}
static __forceinline void network_managed_session_process_host_migration(c_managed_session_overlapped_task *task,
    long context, void (*callback)(long, bool, unsigned long), s_online_session *session,
    bool is_host, s_transport_session_description *description)
{
    task->m_overlapped_task = c_managed_session_overlapped_task::_process_session_host_migrate;
    task->m_session = session;
    task->m_host_migration_description = description;
    task->m_managed_session_index = context;
    task->m_completion_routine = callback;
    task->m_result = false;
    task->m_return_result = 0;
    task->m_is_host = is_host;
    if (!overlapped_task_start_internal(task, "..\\networking\\online\\online_session_xenon.cpp", 362))
        task->complete();
}
// forward declarations for the session create/delete task starters (0x3ff238, 0x3ff3c0)
struct s_data_array;
extern "C" {

// @address 0x61fc50 XNetQosListen
// match: 0x61fc50: SDK header adoption is blocked by this unit's current types/API arguments: 'DWORD' : redefinition; different basic types.

// match: 0x5b6210: SDK header adoption is blocked by this unit's current types/API arguments: 'DWORD' : redefinition; different basic types.

}
struct s_managed_user_globals;
static __forceinline void network_managed_session_free(long index)
{
    s_online_managed_session *session = online_session_get(index);
    if (session->overlapped_task.get_task_state() == _overlapped_task_state_pending)
        overlapped_task_terminate(&session->overlapped_task);
    session_flag_set(session->flags, _online_managed_session_allocated_bit, false);
}
static __forceinline void network_managed_session_process_delete(c_managed_session_overlapped_task *task,
    long managed_session_index, void (*completion_routine)(long, bool, unsigned long), s_online_session *session)
{
    task->m_overlapped_task = c_managed_session_overlapped_task::_process_delete;
    task->m_session = session;
    task->m_managed_session_index = managed_session_index;
    task->m_completion_routine = completion_routine;
    task->m_result = false;
    task->m_return_result = 0;
    if (!overlapped_task_start_internal(task, "..\\networking\\online\\online_session_xenon.cpp", 339))
        task->complete();
}
static __forceinline void network_managed_session_process_create(c_managed_session_overlapped_task *task,
    long context, void (*callback)(long, bool, unsigned long), s_online_session *session, unsigned short creation_flags)
{
    task->m_overlapped_task = c_managed_session_overlapped_task::_process_create;
    task->m_session = session;
    task->m_managed_session_index = context;
    task->m_completion_routine = callback;
    task->m_result = false;
    task->m_return_result = 0;
    task->m_mask = creation_flags;
    if (!overlapped_task_start_internal(task, "..\\networking\\online\\online_session_xenon.cpp", 320))
        task->complete();
}
// @address 0x417f68 ?managed_session_delete_session_internal@@YAXJPAUs_online_managed_session@@@Z
void managed_session_delete_session_internal(long managed_session_index, s_online_managed_session *managed_session)
{
    if (!online_managed_session_test_bit(managed_session->flags, _online_managed_session_created_bit)) {
        session_flag_set(managed_session->flags, _online_managed_session_created_bit, false);
        session_flag_set(managed_session->flags, _online_managed_session_creation_failed_bit, false);
        if (test_bit16(managed_session->pending_operation_flags, _online_managed_session_free_bit)) {
            operation_flag_set(managed_session->pending_operation_flags, _online_managed_session_free_bit, false);
            network_managed_session_free(managed_session_index);
        }
        return;
    }
    if (managed_session->session_class == _network_session_class_offline) {
        managed_session_successful_delete_complete(managed_session_index);
    } else {
        if (transport_qos_globals.initialized)
            XNetQosListen((const s_transport_secure_identifier *)&managed_session->actual_online_session_state.session_description, 0, 0, 0, 16);
        if (managed_session->session_class == _network_session_class_system_link) {
            if (managed_session->secure_key_platform == _transport_platform_xenon)
                XNetUnregisterKey(&managed_session->transitory_online_session_state.session_description);
            managed_session_successful_delete_complete(managed_session_index);
        } else {
            operation_flag_set(managed_session->current_operation_flags, _online_managed_session_delete_bit, true);
            operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_delete_bit, true);
            network_managed_session_process_delete(&managed_session->overlapped_task,
                managed_session_index, managed_session_deletion_complete, &managed_session->actual_online_session_state);
        }
    }
}

typedef c_flags<e_managed_session_creation_flags, unsigned char, 8> t_nms_flags;
static __forceinline bool nms_is_master(t_nms_flags flags) { return flags.test(_managed_session_creation_master_session_bit); }
static __forceinline t_nms_flags nms_make_flags(unsigned char bits) { t_nms_flags flags; flags.m_storage = bits; return flags; }
// @address 0x4180f0 ?managed_session_create_session_internal@@YAXJPAUs_online_managed_session@@@Z
void managed_session_create_session_internal(long managed_session_index, s_online_managed_session *managed_session)
{
    bool failed = false;
    managed_session->time_of_last_failure = 0;
    managed_session->has_no_valid_address = false;
    managed_session->not_connected_to_live = false;
    managed_session->desired_online_session_state.controller_index = get_first_signed_in_controller_index();
    if (online_managed_session_test_bit(managed_session->flags, _online_managed_session_force_create_offline_bit)) {
        managed_session->session_class = _network_session_class_offline;
        session_flag_set(managed_session->flags, _online_managed_session_force_create_offline_bit, false);
    }
    if (managed_session->desired_online_session_state.controller_index == k_no_controller && managed_session->session_class == _network_session_class_xbox_live) {
        failed = true;
    } else if (managed_session->session_class != _network_session_class_offline &&
        !(transport_available() && g_transport_security_globals.local_address_valid)) {
        failed = true;
        managed_session->has_no_valid_address = true;
    } else if (managed_session->session_class == _network_session_class_xbox_live && !::online_is_connected_to_live()) {
        failed = true;
        managed_session->not_connected_to_live = true;
    } else {
        unsigned short desired_flags = managed_session->desired_online_session_state.flags.m_storage;
        if (!nms_is_master(nms_make_flags(desired_flags)) &&
            managed_session_index !=
                ::managed_session_who_has_this_session_id(
                    &managed_session->desired_online_session_state.session_description.id))
        {
            failed = true;
            managed_session->has_conflicting_session_id = true;
        } else {
            managed_session->transitory_online_session_state.controller_index = managed_session->desired_online_session_state.controller_index;
            managed_session->transitory_online_session_state.flags.m_storage = desired_flags;
            managed_session->transitory_online_session_state.public_slot_count = managed_session->desired_online_session_state.public_slot_count;
            managed_session->transitory_online_session_state.private_slot_count = managed_session->desired_online_session_state.private_slot_count;
            managed_session->transitory_online_session_state.nonce = managed_session->desired_online_session_state.nonce;
            managed_session->transitory_online_session_state.session_description = managed_session->desired_online_session_state.session_description;
            managed_session->transitory_online_session_state.handle = managed_session->desired_online_session_state.handle;
            if (managed_session->session_class == _network_session_class_offline) {
                managed_session_successful_creation_complete(managed_session_index);
            } else if (managed_session->session_class == _network_session_class_system_link) {
                if (nms_is_master(nms_make_flags(desired_flags)))
                    failed = !transport_secure_key_create(&managed_session->transitory_online_session_state.session_description, (e_transport_platform)managed_session->secure_key_platform);
                if (!failed)
                    failed = !network_managed_session_register_key(&managed_session->transitory_online_session_state.session_description, (e_transport_platform)managed_session->secure_key_platform);
                if (!failed)
                    managed_session_successful_creation_complete(managed_session_index);
            } else {
                s_online_managed_session *create = managed_session;
                for (long context_index = 0; context_index < create->context_count; context_index++) {
                    long user_index = managed_session->desired_online_session_state.controller_index;
                    const s_online_context *context = &create->creation_contexts[context_index];
                    unsigned long context_id = context->id;
                    unsigned long context_value = context->value;
                    s_managed_user_context_data *user_context = &managed_user_globals.managed_user_data[user_index].contexts[context_id];
                    unsigned long map_id = k_online_context_id_map[context_id];
                    unsigned long map_value = k_online_context_value_map[context_value];
                    user_context->value = context_value;
                    user_context->valid = true;
                    XUserSetContextEx(user_index, map_id, map_value, 0);
                }
                unsigned short creation_flags = 0x3fd;
                if (managed_session->session_class != _network_session_class_system_link)
                    creation_flags = 0x3ff;
                operation_flag_set(managed_session->current_operation_flags, _online_managed_session_create_bit, true);
                operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_create_bit, true);
                network_managed_session_process_create(&managed_session->overlapped_task,
                    managed_session_index, managed_session_creation_complete, &managed_session->transitory_online_session_state, creation_flags);
            }
        }
    }
    if (failed) {
        session_flag_set(managed_session->flags, _online_managed_session_created_bit, false);
        session_flag_set(managed_session->flags, _online_managed_session_creation_failed_bit, true);
        if (test_bit16(managed_session->pending_operation_flags, _online_managed_session_players_add_bit)) {
            operation_flag_set(managed_session->pending_operation_flags, _online_managed_session_players_add_bit, false);
            ::managed_session_build_add_xuid_list(managed_session_index);
            managed_session_successful_players_add_complete(managed_session_index);
        }
        if (test_bit16(managed_session->pending_operation_flags, _online_managed_session_game_start_bit)) {
            operation_flag_set(managed_session->pending_operation_flags, _online_managed_session_game_start_bit, false);
            session_flag_set(online_session_get(managed_session_index)->flags, _online_managed_session_game_started_bit, true);
        }
        if (test_bit16(managed_session->pending_operation_flags, _online_managed_session_game_end_bit)) {
            operation_flag_set(managed_session->pending_operation_flags, _online_managed_session_game_end_bit, false);
            session_flag_set(online_session_get(managed_session_index)->flags, _online_managed_session_game_ended_bit, true);
        }
        operation_flag_set(managed_session->pending_operation_flags, _online_managed_session_create_bit, true);
        session_flag_set(managed_session->flags, _online_managed_session_pending_retry_bit, true);
        managed_session->time_of_last_failure = network_time_get();
    }
}

// @address 0x418508 ?managed_session_create_host_migration_internal@@YAXJPAUs_online_managed_session@@@Z
void managed_session_create_host_migration_internal(long managed_session_index, s_online_managed_session *managed_session)
{
    if (managed_session->we_are_the_new_host && managed_session->we_were_the_host) {
        memcpy(&managed_session->host_migration_description, &managed_session->actual_online_session_state.session_description, sizeof(managed_session->host_migration_description));
        managed_session_successful_host_migration_creation_complete(managed_session_index);
        return;
    }
    if (managed_session->session_class == _network_session_class_offline) {
        managed_session_successful_host_migration_creation_complete(managed_session_index);
    } else if (managed_session->session_class == _network_session_class_system_link) {
        bool failed = false;
        if (managed_session->we_are_the_new_host)
            failed = !transport_secure_key_create(&managed_session->host_migration_description, (e_transport_platform)managed_session->secure_key_platform);
        if (!failed)
            failed = !network_managed_session_register_key(&managed_session->host_migration_description, (e_transport_platform)managed_session->secure_key_platform);
        if (!failed)
            session_flag_set(managed_session->flags, _online_managed_session_host_migration_must_delete_session_bit, true);
        managed_session_successful_host_migration_creation_complete(managed_session_index);
    } else {
        if (managed_session->we_are_the_new_host)
            memset(&managed_session->host_migration_description, 0, sizeof(managed_session->host_migration_description));
        operation_flag_set(managed_session->current_operation_flags, _online_managed_session_create_host_migration_bit, true);
        operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_create_host_migration_bit, true);
        network_managed_session_process_host_migration(&managed_session->overlapped_task,
            managed_session_index, (void (*)(long, bool, unsigned long))managed_session_host_migration_creation_complete, &managed_session->actual_online_session_state,
            managed_session->we_are_the_new_host, &managed_session->host_migration_description);
        return;
    }
}

void managed_session_delete_host_migration_internal(long managed_session_index, s_online_managed_session *managed_session)
{
    if (online_managed_session_test_bit(managed_session->flags, _online_managed_session_host_migration_must_delete_session_bit))
    {
        if (managed_session->session_class != _network_session_class_offline && managed_session->session_class == _network_session_class_system_link && managed_session->secure_key_platform == _transport_platform_xenon)
            XNetUnregisterKey(&managed_session->host_migration_description);
    }
    managed_session_successful_delete_host_migration_complete(managed_session_index);
}

bool managed_session_build_removal_xuid_list(long managed_session_index)
{
    s_online_managed_session *entry = online_session_get(managed_session_index);
    for (long i = 0; i < 16; i++)
    {
        s_online_session_player *request = &entry->actual_online_session_state.players[i];
        if (test_bit16(request->flags, _online_session_player_valid_bit))
        {
            bool found = false;
            for (unsigned long j = 0; j < 16; j++)
            {
                s_online_session_player *player = &entry->desired_online_session_state.players[j];
                if (test_bit16(player->flags.m_storage, _online_session_player_valid_bit) && memcmp(&player->xuid, &request->xuid, sizeof(player->xuid)) == 0
                    && test_bit16(request->flags, _online_session_player_occupies_private_slot_bit) == test_bit16(player->flags.m_storage, _online_session_player_occupies_private_slot_bit))
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                entry->session_player_operation_xuids[entry->session_player_operation_count] = request->xuid;
                entry->session_player_operation_online_enabled[entry->session_player_operation_count] = test_bit16(request->flags, _online_session_player_is_online_enabled_bit);
                entry->session_player_operation_count++;
            }
        }
    }
    return entry->session_player_operation_count > 0;
}

bool managed_session_build_add_xuid_list(long managed_session_index)
{
    s_online_managed_session *entry = online_session_get(managed_session_index);
    for (long i = 0; i < 16; i++)
    {
        s_online_session_player *player = &entry->desired_online_session_state.players[i];
        if (test_bit16(player->flags.m_storage, _online_session_player_valid_bit))
        {
            bool found = false;
            for (unsigned long j = 0; j < 16; j++)
            {
                s_online_session_player *request = &entry->actual_online_session_state.players[j];
                if (test_bit16(request->flags, _online_session_player_valid_bit) && memcmp(&player->xuid, &request->xuid, sizeof(player->xuid)) == 0)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                entry->session_player_operation_xuids[entry->session_player_operation_count] = player->xuid;
                entry->session_player_operation_online_enabled[entry->session_player_operation_count] = test_bit16(player->flags.m_storage, _online_session_player_is_online_enabled_bit);
                entry->session_player_operation_as_privates[entry->session_player_operation_count] = test_bit16(player->flags.m_storage, _online_session_player_occupies_private_slot_bit);
                entry->session_player_operation_count++;
            }
        }
    }
    return entry->session_player_operation_count > 0;
}

extern "C" void add_to_player_list(s_online_session_player *players, long player_count, const unsigned __int64 *xuids,
    const bool *online_enabled, const bool *privates, long xuid_count)
{
    for (long i = 0; i < xuid_count; i++)
    {
        long empty_index = -1;
        if (xuids[i] != 0)
        {
            long j;
            for (j = 0; j < 16; j++)
            {
                s_online_session_player *p = &players[j];
                if (!(p->flags.m_storage & FLAG(_online_session_player_valid_bit)) && empty_index == -1)
                    empty_index = j;
                else if (memcmp(&xuids[i], &p->xuid, sizeof(p->xuid)) == 0)
                    break;
            }
            if (j == 16)
            {
                s_online_session_player *p = &players[empty_index];
                p->xuid = xuids[i];
                p->flags.m_storage |= FLAG(_online_session_player_valid_bit);
                if (privates[i])
                    p->flags.m_storage |= FLAG(_online_session_player_occupies_private_slot_bit);
                if (online_enabled[i])
                    p->flags.m_storage |= FLAG(_online_session_player_is_online_enabled_bit);
            }
        }
    }
}

extern "C" void remove_from_player_list(s_online_session_player *players, long player_count, const unsigned __int64 *xuids,
    long xuid_count)
{
    for (long i = 0; i < xuid_count; i++)
    {
        if (xuids[i])
        {
            s_online_session_player *player;
            long j;
            for (j = 0, player = players; j < 16; j++, player++)
            {
                if ((player->flags.m_storage & FLAG(_online_session_player_valid_bit)) && memcmp(&player->xuid, &xuids[i], sizeof(player->xuid)) == 0)
                {
                    player->flags.m_storage &= ~FLAG(_online_session_player_valid_bit);
                    memset(player, 0, sizeof(*player));
                    break;
                }
            }
        }
    }
}

// @address 0x473a8 ??_7c_managed_session_overlapped_task@@6B@
// @address 0x418b18 ?managed_session_allocate@@YAJXZ
long managed_session_allocate(void)
{
  s_online_managed_session *entries = online_session_manager_globals.managed_sessions;
  unsigned long index = 0;
  for (; index < 8; index++) {
    if (!(entries[index].flags & FLAG(_online_managed_session_allocated_bit)))
      break;
  }
  if (index != 8) {
    s_online_managed_session *entry = &entries[index];
    memset(entry, 0, sizeof(s_online_managed_session));
    entry->flags = 0;
    entry->session_class = -1;
    session_flag_set(entry->flags, _online_managed_session_allocated_bit, true);
    entry->current_operation_flags = 0;
    entry->pending_operation_flags = 0;
    memset(&entry->desired_online_session_state.controller_index, 0, sizeof(entry->desired_online_session_state));
    memset(&entry->transitory_online_session_state, 0, sizeof(entry->transitory_online_session_state));
    memset(&entry->actual_online_session_state, 0, sizeof(entry->actual_online_session_state));
    new (&entry->overlapped_task) c_managed_session_overlapped_task;
  }
  return index;
}

static __forceinline bool network_managed_session_xuid_is_guest_account(unsigned __int64 xuid)
{
    unsigned int account_flags = (unsigned int)(xuid >> 48);
    bool result = (account_flags & 15) == 9 && (account_flags & 192) != 0;
    return result;
}

static __forceinline bool network_managed_session_controller_is_guest(const c_controller_interface *controller)
{
    bool result = false;
    if (controller->get_user_index() >= 0 && controller->get_user_index() < 4)
        result = network_managed_session_xuid_is_guest_account(online_presence_user_slot(controller->get_user_index()).xuid);
    return result;
}

e_controller_index get_first_signed_in_controller_index()
{
    e_controller_index result = k_no_controller;
    for (e_controller_index index = first_controller(); index != k_no_controller;
        index = next_controller(index))
    {
        c_controller_interface *controller = controller_get(index);
        if (controller_in_use(controller) && !network_managed_session_controller_is_guest(controller))
        {
            result = index;
            break;
        }
    }
    return result;
}

static __forceinline void network_bandwidth_set_online_network_environment(bool online_environment)
{
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x418d00: the store at +24 and observer load at +12 keep the listener base in r31 across the estimate update.
    s_network_bandwidth_globals &bandwidth = transport_qos_shutdown_globals.bandwidth;
#else
    s_network_bandwidth_globals &bandwidth = network_bandwidth_globals;
#endif
    bandwidth.online_environment = online_environment;
    bandwidth.observer->set_online_network_environment(online_environment);
    ::network_bandwidth_update_estimate();
}
static __forceinline bool network_managed_session_qos_listener_initiate(const s_transport_secure_identifier *identifier)
{
    bool result = false;
    if (transport_qos_get_globals().initialized) {
        long error = XNetQosListen(identifier, 0, 0, 0, 1);
        if (error == 0)
            result = true;
    }
    return result;
}
// @address 0x418d00 ?managed_session_successful_creation_complete@@YAXJ@Z
void managed_session_successful_creation_complete(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    session->actual_online_session_state.flags.m_storage = session->transitory_online_session_state.flags.m_storage;
    session->actual_online_session_state.controller_index = session->transitory_online_session_state.controller_index;
    session->actual_online_session_state.public_slot_count = session->transitory_online_session_state.public_slot_count;
    session->actual_online_session_state.private_slot_count = session->transitory_online_session_state.private_slot_count;
    session->actual_online_session_state.nonce = session->transitory_online_session_state.nonce;
    session->actual_online_session_state.session_description = session->transitory_online_session_state.session_description;
    session->actual_online_session_state.handle = session->transitory_online_session_state.handle;
    session->desired_online_session_state.session_description = session->transitory_online_session_state.session_description;
    session->desired_online_session_state.handle = session->actual_online_session_state.handle;
    session_flag_set(session->flags, _online_managed_session_created_bit, true);
    session_flag_set(session->flags, _online_managed_session_creation_failed_bit, false);
    bool has_players = false;
    for (unsigned long player_index = 0; player_index < 16; ++player_index) {
        if (test_bit16(session->actual_online_session_state.players[player_index].flags, _online_session_player_valid_bit)) {
            has_players = true;
            break;
        }
    }
    if (has_players) {
        memset(session->actual_online_session_state.players, 0, sizeof(session->actual_online_session_state.players));
        session_flag_set(session->flags, _online_managed_session_players_add_pending_bit, true);
        operation_flag_set(session->pending_operation_flags, _online_managed_session_modify_session_bit, true);
        operation_flag_set(session->pending_operation_flags, _online_managed_session_players_add_bit, true);
    }
    if (session->session_class != _network_session_class_offline) {
        bool online = session->session_class == _network_session_class_xbox_live;
        network_bandwidth_set_online_network_environment(online);
        network_managed_session_qos_listener_initiate(&session->actual_online_session_state.session_description.id);
    }
}
// @address 0x418e70 ?managed_session_creation_complete@@YAXJ_NK@Z
void managed_session_creation_complete(long managed_session_index, bool success, unsigned long return_result)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    operation_flag_set(session->current_operation_flags, _online_managed_session_create_bit, false);
    operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_create_bit, false);
    if (!success) {
        session->transitory_online_session_state.flags.m_storage = session->actual_online_session_state.flags.m_storage;
        session->transitory_online_session_state.controller_index = session->actual_online_session_state.controller_index;
        session->transitory_online_session_state.public_slot_count = session->actual_online_session_state.public_slot_count;
        session->transitory_online_session_state.private_slot_count = session->actual_online_session_state.private_slot_count;
        session->transitory_online_session_state.nonce = session->actual_online_session_state.nonce;
        session->transitory_online_session_state.session_description = session->actual_online_session_state.session_description;
        session->transitory_online_session_state.handle = session->actual_online_session_state.handle;
        session_flag_set(session->flags, _online_managed_session_created_bit, false);
        session_flag_set(session->flags, _online_managed_session_creation_failed_bit, true);
        operation_flag_set(session->pending_operation_flags, _online_managed_session_create_bit, true);
        session_flag_set(session->flags, _online_managed_session_pending_retry_bit, true);
        session->time_of_last_failure = network_time_globals.time_locked ? network_time_globals.time_locked_timestamp : GetTickCount();
    } else {
        managed_session_successful_creation_complete(managed_session_index);
    }
}

void managed_session_successful_delete_complete(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    session->actual_online_session_state.handle = 0;
    session_flag_set(session->flags, _online_managed_session_created_bit, false);
    session_flag_set(session->flags, _online_managed_session_creation_failed_bit, false);
    if (test_bit16(session->pending_operation_flags, _online_managed_session_free_bit)) {
        operation_flag_set(session->pending_operation_flags, _online_managed_session_free_bit, false);
        network_managed_session_free(managed_session_index);
    } else {
        memset(&session->host_migration_description, 0, sizeof(session->host_migration_description));
        memset(&session->actual_online_session_state, 0, sizeof(session->actual_online_session_state));
        memset(&session->transitory_online_session_state, 0, sizeof(session->transitory_online_session_state));
    }
}

// @address 0x419070 ?managed_session_deletion_complete@@YAXJ_NK@Z
void managed_session_deletion_complete(long managed_session_index, bool success, unsigned long return_result)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    operation_flag_set(session->current_operation_flags, _online_managed_session_delete_bit, false);
    operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_delete_bit, false);
    CloseHandle(session->actual_online_session_state.handle);
    session->desired_online_session_state.handle = 0;
    session->transitory_online_session_state.handle = 0;
    session->actual_online_session_state.handle = 0;
    managed_session_successful_delete_complete(managed_session_index);
}

// @address 0x4190f0 ?managed_session_successful_host_migration_creation_complete@@YAXJ@Z
void managed_session_successful_host_migration_creation_complete(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);

    session_flag_set(session->flags, _online_managed_session_host_migration_session_created_bit, true);
    operation_flag_set(session->desired_online_session_state.flags.m_storage, _online_session_create_as_host_bit, session->we_are_the_new_host);
    operation_flag_set(session->transitory_online_session_state.flags.m_storage, _online_session_create_as_host_bit, session->we_are_the_new_host);
    operation_flag_set(session->actual_online_session_state.flags.m_storage, _online_session_create_as_host_bit, session->we_are_the_new_host);
    if (session->session_class == _network_session_class_system_link)
        transport_qos_listener_initiate(&session->actual_online_session_state.session_description.id);
}

extern "C" void managed_session_successful_delete_host_migration_complete(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    session_flag_set(session->flags, _online_managed_session_host_migration_session_created_bit, false);
    session_flag_set(session->flags, _online_managed_session_host_migration_must_delete_session_bit, false);
    if (!test_bit16(session->pending_operation_flags, _online_managed_session_create_host_migration_bit))
        memset(&session->host_migration_description, 0, sizeof(session->host_migration_description));
}

// @address 0x4191f0 managed_session_host_migration_creation_complete
extern "C" void managed_session_host_migration_creation_complete(long index, bool success)
{
    s_online_managed_session *session = online_session_get(index);
    operation_flag_set(session->current_operation_flags, _online_managed_session_create_host_migration_bit, false);
    operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_create_host_migration_bit, false);
    if (network_managed_session_description_is_empty(&session->host_migration_description))
        success = false;
    if (success) {
        session_flag_set(session->flags, _online_managed_session_host_migration_must_delete_session_bit, true);
        managed_session_successful_host_migration_creation_complete(index);
    } else {
        managed_session_completely_reset_session_on_error(index);
    }
}
static __forceinline void network_managed_session_successful_modify_complete(long index)
{
    s_online_managed_session *session = online_session_get(index);
    session->actual_online_session_state.flags.m_storage = session->transitory_online_session_state.flags.m_storage;
    session->actual_online_session_state.public_slot_count = session->transitory_online_session_state.public_slot_count;
    session->actual_online_session_state.private_slot_count = session->transitory_online_session_state.private_slot_count;
}
// @address 0x4192e0 ?managed_session_modify_complete@@YAXJ_NK@Z
void managed_session_modify_complete(long managed_session_index, bool success, unsigned long return_result)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    operation_flag_set(session->current_operation_flags, _online_managed_session_modify_session_bit, false);
    operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_modify_session_bit, false);
    if (success) {
        network_managed_session_successful_modify_complete(managed_session_index);
    } else {
        session->transitory_online_session_state.flags.m_storage = session->actual_online_session_state.flags.m_storage;
        session->transitory_online_session_state.public_slot_count = session->actual_online_session_state.public_slot_count;
        session->transitory_online_session_state.private_slot_count = session->actual_online_session_state.private_slot_count;
        managed_session_completely_reset_session_on_error(managed_session_index);
    }
}

void managed_session_successful_players_add_complete(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    unsigned long flags = session->flags;
    if (session->session_player_operation_count != 0)
        add_to_player_list(session->actual_online_session_state.players, 16, session->session_player_operation_xuids,
            (const bool *)session->session_player_operation_online_enabled, (const bool *)session->session_player_operation_as_privates, session->session_player_operation_count);
    session_flag_set(flags, _online_managed_session_players_add_succeeded_bit, true);
    session->session_player_operation_count = 0;
    session_flag_set(flags, _online_managed_session_players_add_pending_bit, false);
    session->flags = flags;
}

// @address 0x4193d0 ?managed_session_players_add_complete@@YAXJ_NK@Z
void managed_session_players_add_complete(long managed_session_index, bool success, unsigned long return_result)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    operation_flag_set(session->current_operation_flags, _online_managed_session_players_add_bit, false);
    operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_players_add_bit, false);
    if (success) {
        managed_session_successful_players_add_complete(managed_session_index);
    } else {
        unsigned long flags = session->flags;
        if (session->session_player_operation_count != 0)
            remove_from_player_list(session->desired_online_session_state.players, 16, session->session_player_operation_xuids, session->session_player_operation_count);
        session_flag_set(flags, _online_managed_session_players_add_failed_bit, true);
        session->session_player_operation_count = 0;
        session_flag_set(flags, _online_managed_session_players_add_pending_bit, false);
        session->flags = flags;
    }
}

void managed_session_successful_players_remove_complete(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    if (session->session_player_operation_count != 0)
        remove_from_player_list(session->actual_online_session_state.players, 16, session->session_player_operation_xuids, session->session_player_operation_count);
    session->session_player_operation_count = 0;
}

// @address 0x4194d8 ?managed_session_players_remove_complete@@YAXJ_NK@Z
void managed_session_players_remove_complete(long managed_session_index, bool success, unsigned long return_result)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    operation_flag_set(session->current_operation_flags, _online_managed_session_players_remove_bit, false);
    operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_players_remove_bit, false);
    if (success) {
        managed_session_successful_players_remove_complete(managed_session_index);
    } else {
        operation_flag_set(session->pending_operation_flags, _online_managed_session_players_remove_bit, true);
        session_flag_set(session->flags, _online_managed_session_pending_retry_bit, true);
        session->time_of_last_failure = network_time_get();
        session->session_player_operation_count = 0;
    }
}

static __forceinline void managed_session_successful_game_start_complete(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    session_flag_set(session->flags, _online_managed_session_game_started_bit, true);
}

void managed_session_game_start_complete(long managed_session_index, bool success, unsigned long return_result)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    operation_flag_set(session->current_operation_flags, _online_managed_session_game_start_bit, false);
    operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_game_start_bit, false);
    if (success)
        managed_session_successful_game_start_complete(managed_session_index);
    else
        session_flag_set(session->flags, _online_managed_session_game_start_failed_bit, true);
}

static __forceinline void managed_session_successful_game_end_complete(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    session_flag_set(session->flags, _online_managed_session_game_ended_bit, true);
}

void managed_session_game_end_complete(long managed_session_index, bool success, unsigned long return_result)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    operation_flag_set(session->current_operation_flags, _online_managed_session_game_end_bit, false);
    operation_flag_set(online_session_manager_globals.current_operation_flags, _online_managed_session_game_end_bit, false);
    if (success)
        managed_session_successful_game_end_complete(managed_session_index);
    else
        session_flag_set(session->flags, _online_managed_session_game_end_failed_bit, true);
}

class c_network_observer;


// @address 0x3e5cd0 ?disband_and_reestablish_as_host@c_network_session@@QAAX_N@Z
static __forceinline c_network_session *network_managed_session_find(long index)
{
    c_network_session *result = 0;
    for (unsigned long session_index = 0; session_index < 3; ++session_index) {
        if (g_network_session_manager->m_sessions[session_index] &&
            !g_network_session_manager->m_sessions[session_index]->disconnected() &&
            g_network_session_manager->m_sessions[session_index]->managed_session_index() == index) {
            result = g_network_session_manager->m_sessions[session_index];
            break;
        }
    }
    return result;
}
// @address 0x419650 ?managed_session_completely_reset_session_on_error@@YAXJ@Z
void managed_session_completely_reset_session_on_error(long managed_session_index)
{
    c_network_session *session = 0;
    session = network_managed_session_find(managed_session_index);
    if (session)
        session->disband_and_reestablish_as_host(false);
    else
        managed_session_reset_session(managed_session_index, false);
}

// @address 0x416890 managed_session_remove_players

extern "C" void managed_session_remove_players(long managed_session_index, const unsigned __int64 *xuids, long xuid_count)
{
    s_online_managed_session *session = online_session_get(managed_session_index);
    remove_from_player_list(session->desired_online_session_state.players, 16, xuids, xuid_count);
    operation_flag_set(session->pending_operation_flags, _online_managed_session_players_remove_bit, true);
    operation_flag_set(session->pending_operation_flags, _online_managed_session_modify_session_bit, true);
    session_flag_set(session->flags, _online_managed_session_pending_retry_bit, false);
    session->time_of_last_failure = 0;
}

// @address 0x443fb8 managed_session_get_context_string
extern "C" const char *managed_session_get_context_string(void)
{
    return "map-variant";
}

__forceinline void c_managed_session_overlapped_task::process_modify(long managed_session_index, void (*completion_routine)(long, bool, unsigned long),
    s_online_session *session, s_online_session *desired_session, s_online_session *actual_session)
{
    m_overlapped_task = _process_modify;
    m_session = session;
    m_desired_session = desired_session;
    m_actual_session = actual_session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    if (!overlapped_task_start_internal(this, "..\\networking\\online\\online_session_xenon.cpp", 385))
        complete();
}

__forceinline void c_managed_session_overlapped_task::process_add_players(long managed_session_index, void (*completion_routine)(long, bool, unsigned long),
    s_online_session *session, const qword *player_xuids, const bool *online_enabled, const bool *player_private_slots, long player_count)
{
    m_overlapped_task = _process_add_players;
    m_session = session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    filter_local_users(player_count, player_xuids, online_enabled, player_private_slots);
    if (m_player_count == 0)
    {
        m_result = true;
        complete();
    }
    else if (!overlapped_task_start_internal(this, "..\\networking\\online\\online_session_xenon.cpp", 415))
    {
        complete();
    }
}

__forceinline void c_managed_session_overlapped_task::process_game_start(long managed_session_index, void (*completion_routine)(long, bool, unsigned long),
    s_online_session *session)
{
    m_overlapped_task = _process_start;
    m_session = session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    if (!overlapped_task_start_internal(this, "..\\networking\\online\\online_session_xenon.cpp", 569))
        complete();
}

__forceinline void c_managed_session_overlapped_task::process_game_end(long managed_session_index, void (*completion_routine)(long, bool, unsigned long),
    s_online_session *session)
{
    m_overlapped_task = _process_end;
    m_session = session;
    m_managed_session_index = managed_session_index;
    m_completion_routine = completion_routine;
    m_result = false;
    m_return_result = 0;
    if (!overlapped_task_start_internal(this, "..\\networking\\online\\online_session_xenon.cpp", 590))
        complete();
}

template<class t_flags, class t_enum>
static __forceinline bool managed_session_test_flags(const t_flags &flags, t_enum bit)
{
    bool result = (flags.m_storage & (1 << bit)) != 0;
    return result;
}

// @address 0x417898 ?managed_session_process_pending_operations@@YAXJ@Z
void managed_session_process_pending_operations(long managed_session_index)
{
    s_online_managed_session *session = online_session_get(managed_session_index);

    if (managed_session_test_flags(session->managed_flags, _online_managed_session_creation_failed_bit) &&
        session->desired_online_session_state.controller_index == -1 && session->session_class == _network_session_class_xbox_live)
    {
        if (get_first_signed_in_controller_index() != k_no_controller)
        {
            session->pending_operation_bits.set(_online_managed_session_create_bit, true);
            session->managed_flags.set(_online_managed_session_pending_retry_bit, false);
            session->time_of_last_failure = 0;
        }
    }
    else if (managed_session_test_flags(session->managed_flags, _online_managed_session_creation_failed_bit) && session->has_no_valid_address)
    {
        if (g_transport_security_globals.local_address_valid)
        {
            session->has_no_valid_address = false;
            session->pending_operation_bits.set(_online_managed_session_create_bit, true);
            session->managed_flags.set(_online_managed_session_pending_retry_bit, false);
            session->time_of_last_failure = 0;
        }
    }
    else if (managed_session_test_flags(session->managed_flags, _online_managed_session_creation_failed_bit) && session->not_connected_to_live)
    {
        if (online_is_connected_to_live())
        {
            session->not_connected_to_live = false;
            session->pending_operation_bits.set(_online_managed_session_create_bit, true);
            session->managed_flags.set(_online_managed_session_pending_retry_bit, false);
            session->time_of_last_failure = 0;
        }
    }
    else if (managed_session_test_flags(session->managed_flags, _online_managed_session_creation_failed_bit) && session->has_conflicting_session_id &&
        test_bit16(session->desired_online_session_state.flags.m_storage, _online_session_create_as_host_bit))
    {
        if (managed_session_index == managed_session_who_has_this_session_id(&session->desired_online_session_state.session_description.id))
        {
            session->has_conflicting_session_id = false;
            session->pending_operation_bits.set(_online_managed_session_create_bit, true);
            session->managed_flags.set(_online_managed_session_pending_retry_bit, false);
            session->time_of_last_failure = 0;
        }
    }
    else if (managed_session_test_flags(session->managed_flags, _online_managed_session_pending_retry_bit) &&
        network_time_since(session->time_of_last_failure) >= g_network_configuration.session_recreate_timeout_msec)
    {
        session->managed_flags.set(_online_managed_session_pending_retry_bit, false);
        session->time_of_last_failure = 0;
    }

    if (online_session_manager_globals.current_operations.is_empty() &&
        !session->pending_operation_bits.is_empty() &&
        (!managed_session_test_flags(session->managed_flags, _online_managed_session_pending_retry_bit) ||
            managed_session_test_flags(session->pending_operation_bits, _online_managed_session_delete_bit)))
    {
        long pending = 0;
        c_online_managed_session_operation_flags operation;
        pending = session->pending_operation_bits.get_unsafe();
        operation.set_unsafe((unsigned short)(pending & ~(pending & (pending - 1))));

        if (managed_session_test_flags(session->managed_flags, _online_managed_session_created_bit) ||
            managed_session_test_flags(operation, _online_managed_session_create_bit) ||
            managed_session_test_flags(operation, _online_managed_session_delete_bit))
        {
            session->pending_operation_bits &= ~operation;

            if (managed_session_test_flags(operation, _online_managed_session_delete_bit))
            {
                session->pending_operation_bits.set(_online_managed_session_players_remove_bit, false);
                if (managed_session_test_flags(session->managed_flags, _online_managed_session_host_migration_session_created_bit))
                {
                    managed_session_delete_host_migration_internal(managed_session_index, session);
                    session->pending_operation_bits.set(_online_managed_session_delete_host_migration_bit, false);
                    session->pending_operation_bits.set(_online_managed_session_delete_bit, true);
                }
                else
                {
                    managed_session_delete_session_internal(managed_session_index, session);
                    session = 0;
                }
            }
            else if (managed_session_test_flags(operation, _online_managed_session_create_bit))
            {
                managed_session_create_session_internal(managed_session_index, session);
            }
            else if (managed_session_test_flags(operation, _online_managed_session_delete_host_migration_bit))
            {
                managed_session_delete_host_migration_internal(managed_session_index, session);
            }
            else if (managed_session_test_flags(operation, _online_managed_session_create_host_migration_bit))
            {
                managed_session_create_host_migration_internal(managed_session_index, session);
            }
            else if (managed_session_test_flags(operation, _online_managed_session_recreate_players_bit))
            {
                memset(session->actual_online_session_state.players, 0, sizeof(session->actual_online_session_state.players));
                session->pending_operation_bits.set(_online_managed_session_players_add_bit, true);
            }
            else if (managed_session_test_flags(operation, _online_managed_session_players_remove_bit))
            {
                if (managed_session_build_removal_xuid_list(managed_session_index))
                {
                    if (session->session_class == _network_session_class_offline || session->session_class == _network_session_class_system_link)
                    {
                        managed_session_successful_players_remove_complete(managed_session_index);
                    }
                    else
                    {
                        session->current_operation_bits = operation;
                        online_session_manager_globals.current_operations = operation;
                        session->overlapped_task.process_remove_players(managed_session_index, managed_session_players_remove_complete,
                            &session->transitory_online_session_state, session->session_player_operation_xuids, (const bool *)session->session_player_operation_online_enabled, session->session_player_operation_count);
                    }
                }
            }
            else if (managed_session_test_flags(operation, _online_managed_session_modify_session_bit))
            {
                session->transitory_online_session_state.flags.m_storage = session->desired_online_session_state.flags.m_storage;
                session->transitory_online_session_state.public_slot_count = session->desired_online_session_state.public_slot_count;
                session->transitory_online_session_state.private_slot_count = session->desired_online_session_state.private_slot_count;
                if (session->session_class == _network_session_class_offline || session->session_class == _network_session_class_system_link)
                {
                    network_managed_session_successful_modify_complete(managed_session_index);
                }
                else if (!managed_session_test_flags(session->managed_flags, _online_managed_session_flags_locked_bit))
                {
                    session->current_operation_bits = operation;
                    online_session_manager_globals.current_operations = operation;
                    session->overlapped_task.process_modify(managed_session_index, managed_session_modify_complete,
                        &session->transitory_online_session_state, &session->desired_online_session_state, &session->actual_online_session_state);
                    if (managed_session_test_flags(session->managed_flags, _online_managed_session_locking_flags_bit))
                        session->managed_flags.set(_online_managed_session_flags_locked_bit, true);
                }
                else
                {
                    network_managed_session_successful_modify_complete(managed_session_index);
                }
            }
            else if (managed_session_test_flags(operation, _online_managed_session_players_add_bit))
            {
                if (managed_session_build_add_xuid_list(managed_session_index))
                {
                    if (session->session_class == _network_session_class_offline || session->session_class == _network_session_class_system_link)
                    {
                        managed_session_successful_players_add_complete(managed_session_index);
                    }
                    else
                    {
                        session->current_operation_bits = operation;
                        online_session_manager_globals.current_operations = operation;
                        session->overlapped_task.process_add_players(managed_session_index, managed_session_players_add_complete,
                            &session->transitory_online_session_state, session->session_player_operation_xuids, (const bool *)session->session_player_operation_online_enabled,
                            (const bool *)session->session_player_operation_as_privates, session->session_player_operation_count);
                    }
                }
                else
                {
                    managed_session_successful_players_add_complete(managed_session_index);
                }
            }
            else if (managed_session_test_flags(operation, _online_managed_session_game_end_bit))
            {
                if (session->session_class == _network_session_class_offline || session->session_class == _network_session_class_system_link)
                {
                    managed_session_successful_game_end_complete(managed_session_index);
                }
                else
                {
                    session->current_operation_bits = operation;
                    online_session_manager_globals.current_operations = operation;
                    session->overlapped_task.process_game_end(managed_session_index, managed_session_game_end_complete,
                        &session->transitory_online_session_state);
                }
            }
            else
            {
                if (session->session_class == _network_session_class_offline || session->session_class == _network_session_class_system_link)
                {
                    managed_session_successful_game_start_complete(managed_session_index);
                }
                else
                {
                    session->current_operation_bits = operation;
                    online_session_manager_globals.current_operations = operation;
                    session->overlapped_task.process_game_start(managed_session_index, managed_session_game_start_complete,
                        &session->transitory_online_session_state);
                }
            }
        }
    }
}
