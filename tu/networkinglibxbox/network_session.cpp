#include "game/campaign_bots_hooks.h"
// networkinglibxbox/network_session.obj: from the records 0x122f80 0x3ca4a0 0x3cc920 0x3cca70 0x3ccf80 0x3cd3e8 0x3cd4f8 0x3cd790 0x3cd870 0x3cdb80 0x3ce2b0 0x3ce468 0x3ce568 0x3ce618 0x3ce808 0x3ce908 0x3ce9c8 0x3cea68 0x3ceb90 0x3cee70 0x3cef48 0x3cefb0 0x3cf108 0x3cf288 0x3cf3f8 0x3cf560 0x3cf5e8 0x3cf648 0x3cf700 0x3cf860 0x3cfb98 0x3cfc80 0x3cfd40 0x3cfe00 0x3cffa8 0x3d0020 0x3d0060 0x3d0148 0x3d0300 0x3d03a8 0x3d04a0 0x3d05b8 0x3d0670 0x3d06f8 0x3d0910 0x3d0af0 0x3d0bc0 0x3d0ce0 0x3d0e90 0x3d11f0 0x3d1278 0x3d1400 0x3d1528 0x3d15e8 0x3d1660 0x3d16c8 0x3d1748 0x3d1b38 0x3d1d68
// @compiler xdk6130
// @flags /TP /O2 /J /Oc
#include "cseries/crt_xdk.h"
#include "networking/session/network_session_runtime_bindings.h"
#include "networking/logic/network_election_refuse_reason_types.h"
#include "networking/session/network_session_creation.h"

#include "networking/simulation/simulation_accessors.h"
#include "memory/tls_globals.h"
#include "networking/logic/life_cycle/life_cycle_globals_access.h"
// @address 0xf6db48 g_network_life_cycle_globals
#include "networking/session/network_session_membership_queries.h"
#include "networking/session/network_session_queries.h"
#include "networking/session/network_session_strings.h"
#include "interface/user_interface.h"
#include "interface/gui_game_mode_types.h"
#include "networking/session/network_session_peer_state_types.h"
#include "networking/delivery/network_channel_closure_reason_types.h"
#include "networking/session/network_session_peer_properties_status_flags_types.h"
#include "networking/network_observer_owner_types.h"
#include "cseries/cseries_wrapped.h"
#include "simulation/simulation.h"
#include "simulation/simulation_world.h"
#include "networking/session/network_observer_join_queries.h"
#include "interface/user_interface_networking.h"
#include "game/multiplayer_game_hopper.h"
#include "networking/logic/network_join.h"
#include "networking/session/network_managed_session.h"
#include "networking/transport/transport_address.h"
#include "networking/transport/transport_security.h"
#include "interface/user_interface_session.h"
#include "networking/logic/network_session_interface.h"
#include "networking/messages/network_message_type_collection.h"
#include "networking/session/network_session_types.h"
#include "networking/session/network_session_class.h"
#include "networking/session/network_session_peer_types.h"
#include "shell/shell.h"
#include "networking/network_configuration_types.h"
#include "interface/user_interface_error_manager.h"
#include "networking/session/network_session_local_state_types.h"
#include "simulation/simulation_world_types.h"
#include "simulation/simulation_globals.h"
#include "networking/transport/transport_security_types.h"
#include "networking/messages/network_messages_session_protocol.h"
#include "networking/transmitted_membership_entry_types.h"
#include "networking/network_utilities.h"
#include "networking/session/network_session_find_host_types.h"
#include "networking/transport/transport_platform_types.h"
#include "networking/transport/transport_unique_identifier_types.h"
#include "networking/bandwidth_configuration_host_preference_types.h"
#include "networking/session/network_session_membership.h"
#include "networking/session/network_session.h"
#include "tag_files/string_ids.h"
#include "networking/online/managed_session_status_flags.h"
class c_network_channel;
struct s_transport_session_description;
enum e_transport_platform;
// @address 0x3e6530 ?desire_channel_heartbeat@c_network_session@@UBA_NJ@Z
// @address 0x3e3d60 ?ready_for_remote_peers_to_join@c_network_session@@QBA_NXZ
// @address 0x3e4880 ?add_pending_join_to_session@c_network_session@@AAAX_K@Z
// @address 0x3e4dd8 ?disconnect@c_network_session@@QAAXXZ
// @address 0x3e5cd0 ?disband_and_reestablish_as_host@c_network_session@@QAAX_N@Z
// @address 0x3e5440 ?peer_request_player_add_status@c_network_session@@QAA?AW4e_network_join_refuse_reason@@JPBUs_player_identifier@@@Z
// @address 0x3e5518 ?peer_complete_player_add@c_network_session@@QAAXJPBUs_player_identifier@@@Z
// @address 0x3e5858 ?leader_request_delegate_leadership@c_network_session@@QAA_NPBUs_transport_secure_address@@@Z
// @address 0x3e2ef0 ?initialize_session@c_network_session@@QAA_NJW4e_network_session_type@@PAVc_network_message_gateway@@PAVc_network_observer@@PAVc_network_session_manager@@@Z
// @address 0x3e65e8 ?attempt_channel_reconnection@c_network_session@@UBA_NJ_N@Z
// @address 0x3e6888 ?channel_is_authoritative@c_network_session@@QAA_NPAVc_network_channel@@@Z
// @address 0x3e0ac0 ?set_peer_properties@c_network_session_membership@@QAAXJPBUs_network_session_peer_properties@@@Z
// @address 0x3e3040 ?create_host_session@c_network_session@@QAA_NV?$c_flags@W4e_session_creation_flags@@E$03@@W4e_network_session_class@@W4e_transport_platform@@PBVc_network_session_membership@@PBUs_online_context@@J@Z
// @address 0x3e6250 ?is_peer_joining_this_session@c_network_session@@QBA_NXZ
// @address 0x3e65a8 ?channel_get_state@c_network_session@@UBAJJ@Z
// @address 0x3e6b40 ?reset_local_host_state@c_network_session@@AAAX_N@Z
// @address 0x3e6bf8 ?handoff_remove_peer_from_consideration@c_network_session@@AAAXJ@Z
// @address 0x3e7778 ??0s_network_message_membership_update@@QAA@XZ
// @address 0x3e7be8 network_session_get_maximum_player_count
// @address 0x3e7c50 network_session_get_join_refuse_reason
// @address 0x3e3e40 ?set_default_session_parameters@c_network_session@@QAAXXZ
// @address 0x3e4f98 ?get_secure_key@c_network_session@@QBA_NPAUs_transport_secure_identifier@@PAUs_transport_secure_key@@PAW4e_transport_platform@@@Z
#if !defined(_XBOX) || defined(__clang__)
#include "networking/logic/port_matchmaking_search.h"
extern "C" {
char *getenv(const char *name);
void port_write_error(const char *text);
int port_bot_is_known(const unsigned short *gamertag);
int port_bot_learn(const unsigned short *gamertag);
bool port_is_virtual_bot_address(const void *secure_address);
bool port_is_virtual_bot_xuid(unsigned __int64 xuid);
void port_bots_session_idle(void *network_session);
void port_playlist_session_idle(void *network_session);
void port_bots_make_room_for_join(void *network_session, long incoming_players);
bool port_session_has_virtual_bots(const void *network_session);
bool port_bots_follow_host_change(const void *network_session);
long port_local_peer_network_version(void);
}
char *csnzprintf(char *buffer, unsigned int size, const char *format, ...);

namespace {
struct s_seen_peer_endpoint {
    unsigned long ip;
    unsigned char mac[6];
    unsigned long seen_ms;
    bool used;
};

static s_seen_peer_endpoint g_seen_peer_endpoints[32];
static unsigned long g_bot_cluster_ips[8];
static long g_bot_cluster_ip_count = 0;

static unsigned long extract_peer_ip(const s_transport_secure_address *addr)
{
    // The port's XNADDR holds addresses and ports as host-order (little-endian) numbers (port/sdk/online/lan.c).
    const unsigned char *raw = reinterpret_cast<const unsigned char *>(addr);
    unsigned long online_ip = ((unsigned long)raw[7] << 24) | ((unsigned long)raw[6] << 16)
        | ((unsigned long)raw[5] << 8) | (unsigned long)raw[4];
    if (online_ip != 0)
        return online_ip;
    return ((unsigned long)raw[3] << 24) | ((unsigned long)raw[2] << 16)
        | ((unsigned long)raw[1] << 8) | (unsigned long)raw[0];
}

static bool is_known_bot_cluster_ip(unsigned long ip)
{
    if (ip == 0)
        return false;
    for (long i = 0; i < g_bot_cluster_ip_count; i++) {
        if (g_bot_cluster_ips[i] == ip)
            return true;
    }
    return false;
}

static void record_peer_endpoint(const s_transport_secure_address *addr, unsigned long now_ms)
{
    unsigned long ip = extract_peer_ip(addr);
    if (ip == 0)
        return;
    const unsigned char *mac = reinterpret_cast<const unsigned char *>(addr) + 10;
    long free_slot = -1;
    long oldest_slot = 0;
    unsigned long oldest_age = 0;
    bool found = false;
    for (long i = 0; i < 32; i++) {
        if (g_seen_peer_endpoints[i].used && (now_ms - g_seen_peer_endpoints[i].seen_ms) > 180000ul)
            g_seen_peer_endpoints[i].used = false;
        if (g_seen_peer_endpoints[i].used && g_seen_peer_endpoints[i].ip == ip &&
            memcmp(g_seen_peer_endpoints[i].mac, mac, 6) == 0) {
            g_seen_peer_endpoints[i].seen_ms = now_ms;
            found = true;
            break;
        }
        if (!g_seen_peer_endpoints[i].used && free_slot == -1)
            free_slot = i;
        else if (g_seen_peer_endpoints[i].used) {
            unsigned long age = now_ms - g_seen_peer_endpoints[i].seen_ms;
            if (age >= oldest_age) {
                oldest_age = age;
                oldest_slot = i;
            }
        }
    }
    if (!found) {
        long slot = free_slot != -1 ? free_slot : oldest_slot;
        g_seen_peer_endpoints[slot].ip = ip;
        memcpy(g_seen_peer_endpoints[slot].mac, mac, 6);
        g_seen_peer_endpoints[slot].seen_ms = now_ms;
        g_seen_peer_endpoints[slot].used = true;
    }
    if (!is_known_bot_cluster_ip(ip)) {
        long distinct_macs = 0;
        for (long i = 0; i < 32; i++) {
            if (g_seen_peer_endpoints[i].used && g_seen_peer_endpoints[i].ip == ip)
                distinct_macs++;
        }
        if (distinct_macs >= 3 && g_bot_cluster_ip_count < 8)
            g_bot_cluster_ips[g_bot_cluster_ip_count++] = ip;
    }
}

static unsigned short extract_peer_port(const s_transport_secure_address *addr)
{
    const unsigned char *raw = reinterpret_cast<const unsigned char *>(addr);
    return (unsigned short)(((unsigned)raw[9] << 8) | raw[8]);
}

// Whether any player on the peer is a bot: one of this game's own (its xuid; they carry no mark in their gamertag) or
// one with a gamertag in the known-bots list (port/sdk/online/bot_registry.c).
static bool peer_has_known_bot(const c_network_session_membership *membership, long peer_index)
{
    for (long user = 0; user < 4; user++) {
        const s_network_session_player *player = membership->get_player_from_peer(peer_index, user);
        if (player && port_is_virtual_bot_xuid(player->player_data.client.xuid))
            return true;
        if (player && player->player_data.client.desired_name[0] != 0 &&
            port_bot_is_known(reinterpret_cast<const unsigned short *>(player->player_data.client.desired_name)))
            return true;
    }
    return false;
}

// A bot server: 3+ consoles behind one public address, all on game ports just above 3074 (one machine running many
// instances, HALO3_LAN_SLOTS). Players behind a shared home or carrier NAT arrive on remapped, scattered ports instead.
// Every gamertag from such a server joins the known-bots list, so the same bot is recognised when it plays alone.
static void learn_bots_from_membership(const c_network_session_membership *membership)
{
    unsigned long ip[16];
    unsigned short port[16];
    for (long p = 0; p < 16; p++) {
        ip[p] = 0;
        port[p] = 0;
    }
    for (long p = membership->get_first_peer(); p != -1 && p < 16; p = membership->get_next_peer(p)) {
        if (p == membership->local_peer_index() || port_is_virtual_bot_address(&membership->get_peer(p)->secure_address))
            continue;
        ip[p] = extract_peer_ip(&membership->get_peer(p)->secure_address);
        port[p] = extract_peer_port(&membership->get_peer(p)->secure_address);
    }
    for (long p = 0; p < 16; p++) {
        if (ip[p] == 0)
            continue;
        // consecutive instance ports: all within one 64-port window (a carrier NAT scatters its users' ports)
        long same = 0;
        unsigned short low = 0xffff, high = 0;
        for (long q = 0; q < 16; q++) {
            if (ip[q] != ip[p])
                continue;
            same++;
            if (port[q] < low)
                low = port[q];
            if (port[q] > high)
                high = port[q];
        }
        // ...or an address already seen sending 3+ distinct consoles in the last few minutes (the roster's "bot-cluster")
        if (!(same >= 3 && high - low < 64) && !is_known_bot_cluster_ip(ip[p]))
            continue;
        for (long user = 0; user < 4; user++) {
            const s_network_session_player *player = membership->get_player_from_peer(p, user);
            if (player && player->player_data.client.desired_name[0] != 0 &&
                port_bot_learn(reinterpret_cast<const unsigned short *>(player->player_data.client.desired_name)))
            {
                char line[160];
                char name[16];
                int ni = 0;
                for (; ni < 15 && player->player_data.client.desired_name[ni] != 0; ni++)
                    name[ni] = (player->player_data.client.desired_name[ni] >= 32 && player->player_data.client.desired_name[ni] < 127)
                        ? (char)player->player_data.client.desired_name[ni] : '?';
                name[ni] = 0;
                csnzprintf(line, sizeof(line), "net-bots: learned \"%s\" (%ld consoles on %lu.%lu.%lu.%lu, ports %u-%u)\n",
                    name, same, ip[p] >> 24, (ip[p] >> 16) & 0xff, (ip[p] >> 8) & 0xff, ip[p] & 0xff, (unsigned)low,
                    (unsigned)high);
                line[sizeof(line) - 1] = 0;
                port_write_error(line);
            }
        }
    }
}
} // namespace

extern "C" bool network_session_group_has_bot_cluster_peers(const c_network_session *session)
{
    if (!session || session->m_session_class != _network_session_class_xbox_live)
        return false;
    const c_network_session_membership *membership = session->get_session_membership();
    if (!membership || !membership->has_membership())
        return false;
    for (long p = membership->get_first_peer(); p != -1; p = membership->get_next_peer(p)) {
        if (p == membership->local_peer_index())
            continue;
        unsigned long ip = extract_peer_ip(&membership->get_peer(p)->secure_address);
        if (is_known_bot_cluster_ip(ip) || peer_has_known_bot(membership, p) ||
            port_is_virtual_bot_address(&membership->get_peer(p)->secure_address))
            return true;
    }
    return false;
}

// Host selection (network_session_host.cpp): whether the peer is a known bot by gamertag.
extern "C" bool network_session_peer_is_known_bot(const c_network_session_membership *membership, long peer_index)
{
    return membership && peer_has_known_bot(membership, peer_index);
}
#endif

// @address 0x3e5bb8 ?host_delegate_host@c_network_session@@QAA_NJ_N0@Z
// @address 0x3e7078 ?check_to_send_peer_join_abort@c_network_session@@QAAXXZ
// @address 0x3e82f0 ?acknowledge_join_request@c_network_session@@QAAXPBUtransport_address@@W4e_network_join_refuse_reason@@@Z
// @address 0x3e4a38 network_session_finalize_single_player_add
// @address 0x3e4be8 ?initiate_leave_protocol@c_network_session@@AAAX_N@Z
// @address 0x3e5038 ?peer_request_properties_update@c_network_session@@QAA_NPBUs_transport_secure_address@@PBUs_network_session_peer_properties@@@Z
// @address 0x3e56d8 ?peer_request_player_remove@c_network_session@@QAA_NJ@Z
// @address 0x3e59c8 ?leader_request_boot_machine@c_network_session@@QAA_NPBUs_transport_secure_address@@W4e_network_session_boot_reason@@@Z
// @address 0x3e66d0 ?notify_channel_connection@c_network_session@@UAAXJK_N@Z
// @address 0x3e6a28 ?disband_peer@c_network_session@@AAAXJ@Z
// @address 0x3e7148 ?check_to_send_peer_leave_request@c_network_session@@AAAXXZ
// @address 0x3e6e98 ?check_to_send_peer_join_request@c_network_session@@AAAXXZ
// @address 0x3e7ab0 ?send_message_to_peer@c_network_session@@ABAXW4e_session_message_transmission_type@1@JW4e_network_message_type@@JPBX@Z
// @address 0x3e6930 ?boot_peer@c_network_session@@AAAXJW4e_network_session_boot_reason@@@Z
// @address 0x3e7b70 ?send_message_to_all_peers@c_network_session@@ABAXW4e_session_message_transmission_type@1@W4e_network_message_type@@JPBX@Z
// @address 0x3e5b30 ?host_boot_machine@c_network_session@@QAA_NJW4e_network_session_boot_reason@@@Z
// @address 0x3e4150 ?process_pending_joins@c_network_session@@AAAXXZ
#include <string.h>
#include <stdlib.h>
#include "cseries/crt_xdk.h"
class c_network_session;
class c_network_channel;
class c_network_session_manager;
#include "networking/session/network_session_join_request_types.h"
#include "networking/logic/network_join_queue_types.h"
#pragma pack(push, 4)
#pragma pack(pop)

#include "networking/session/network_session_checksum.h"

#include "networking/session/network_session_parameter_payload_types.h"
#include "networking/session/network_session_parameter_session_types.h"
#include "networking/session/network_session_parameters_generic.h"
#include "networking/session/network_session_parameters.h"
#include "networking/session/network_session_parameters_generic.h"
#include "networking/messages/network_message_gateway.h"
#include "networking/session/network_session_parameters_base.h"
#include "networking/network_time_types.h"
#include "networking/network_time_access.h"
struct s_network_session13_time_value { unsigned long value; };
#include "networking/online/online_managed_session_access.h"
#include "networking/session/network_session_parameter_observer.h"
#include "networking/session/network_session_interface_types.h"
#include "networking/logic/network_session_interface_globals.h"
#include "networking/network_configuration.h"
#include "networking/session/network_session_boot_reason_types.h"
#include "networking/session/network_session_manager.h"
#include "networking/messages/network_messages_session_players.h"
struct ns5_peer_properties_message {
    ns5_peer_properties_message() { properties.flags = 0; }
    s_transport_secure_identifier identifier;
    s_transport_secure_address address;
    s_network_session_peer_properties properties;
};
#include "networking/messages/network_messages_session_membership.h"
#include "networking/session/network_managed_session_status.h"
#include "networking/logic/life_cycle/life_cycle_globals_types.h"
#include "networking/online/online_managed_session_types.h"
#include "game/game_globals_storage.h"
#include "memory/gameplay_tls_globals.h"
#include "networking/messages/network_messages_session_protocol_types.h"

__forceinline bool c_network_session_parameter_session_size::set_max_peer_count(long max_peer_count)
{
    bool result = false;
    if (this->set_allowed()) {
        if (m_data.maximum_peer_count != max_peer_count || !(m_flags & FLAG(_network_session_parameter_valid_bit))) {
            m_data.maximum_peer_count = max_peer_count;
            m_flags |= FLAG(_network_session_parameter_valid_bit);
            for (long peer_index = 0; peer_index < 16; peer_index++)
                m_transmitted_peer_updates[peer_index] = false;
            notify_set_update_required();
        }
        result = true;
    }
    return result;
}
__forceinline void c_network_session_parameters::check_parameter_registration()
{
    for (unsigned long parameter_index = 0; parameter_index < 47; parameter_index++) {
        c_network_session_parameter_base *parameter = m_parameter_interfaces[parameter_index];
        if (parameter->m_update_priority != _parameter_update_priority_default)
            parameter->get_update_payload_size();
    }
}
inline void c_network_session_parameters::initialize(c_network_session *session, c_network_observer *observer)
{
    m_session = session;
    m_observer = observer;
    register_parameters();
    check_parameter_registration();
}
__forceinline void c_network_session_parameters::transition_state(bool is_host)
{
    if (is_host) {
        m_peer_initial_update_sent_flags = 0;
        for (unsigned long parameter_index = 0; parameter_index < 47; parameter_index++) {
            c_network_session_parameter_base *parameter = m_parameter_interfaces[parameter_index];
            parameter->transition_state_to_become_host();
        }
    }
}


struct s_network_message_membership_update;
enum e_controller_index;
struct s_owner;

struct s_owner;
class c_network_observer;

extern "C" {
// @address 0x8e64d8 network_time_globals
}
static __forceinline s_network_session13_time_value network_session13_locked_network_time_get()
{
    s_network_session13_time_value result;
    result.value = network_time_globals.time_locked_timestamp;
    return result;
}
enum e_peer_reestablish_state;
struct s_online_context;
class c_network_channel_owner;
struct s_network_configuration;
static __forceinline bool network_session_get_alpha_is_locked_down()
{
    return g_user_interface_is_alpha != 0 && (g_network_configuration.alpha_ui_level == _alpha_ui_level_locked || g_eula_accepted == 0);
}
static __forceinline unsigned __int64 network_session_get_local_user_xuid(long user_index) { return
    session_interface_globals.users[user_index].player_data.client.xuid; }
class c_network_session_manager;

__forceinline void c_network_session_manager::register_session(c_network_session *session)
{
    m_sessions[session->session_index()] = session;
}
__forceinline void c_network_session_membership::network_session_set_slot_counts(long public_slot_count, long private_slot_count, bool friends_only)
{
    m_shared_network_membership.private_slot_count = public_slot_count;
    m_shared_network_membership.public_slot_count = private_slot_count;
    m_shared_network_membership.friends_only = friends_only;
    if (get_session() != 0)
        managed_session_modify_slot_counts(get_session()->m_managed_session_index,
            m_shared_network_membership.private_slot_count, m_shared_network_membership.public_slot_count, m_shared_network_membership.friends_only,
                m_shared_network_membership.are_slots_locked);
    increment_update();
}
bool c_network_session::initialize_session(long session_index, e_network_session_type session_type,
    c_network_message_gateway *message_gateway, c_network_observer *observer, c_network_session_manager *session_manager)
{
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x3e2ef0: gateway, observer and manager load off the
    // g_network_session_manager base, not the argument registers
    c_network_session_manager **globals = (c_network_session_manager **)g_network_session_manager;
    observer = ((c_network_observer **)globals)[-3];
    session_manager = globals[0];
    message_gateway = ((c_network_message_gateway **)globals)[-5];
#endif
    bool success = true;
    m_session_type = session_type;
    m_session_index = session_index;
    m_message_gateway = message_gateway;
    m_observer = observer;
    m_session_manager = session_manager;
    session_manager->register_session(this);
    observer->register_owner(observer_owner(), this);
    m_session_class = k_network_session_class_none;
    m_session_membership.set_session(this);
    m_session_membership.reset_membership();
    (*(c_network_session_parameters *)m_session_parameters).initialize(this, m_observer);
    m_local_state = _network_session_state_none;
    m_local_connection_identifier = 0;
    m_local_last_time_synchronize_success_timestamp = 0xffffffff;
    m_local_last_time_synchronize_sent_timestamp = 0xffffffff;
    m_time_exists = false;
    m_managed_session_index = -1;
    m_only_use_squad_session_for_election = false;
    m_disconnection_policy = _network_session_disconnection_allow_waiting_for_establishment;
    return success;
}
bool c_network_session::create_host_session(c_flags<e_session_creation_flags, unsigned char, 4> creation_flags, e_network_session_class
    session_class, e_transport_platform secure_key_platform,
    const c_network_session_membership *membership, const s_online_context *creation_contexts, long context_count)
{
    bool success = true;
    bool group_session = m_session_type == _network_session_type_group;
    if (network_session_get_alpha_is_locked_down() || !get_alpha_is_internal())
        success = false;
    m_session_membership.reset_membership();
    m_join_refuse_reason = _network_join_refuse_reason_none;
    m_enable_speculative_host_migration = false;
    m_time_of_last_speculative_host_migration = 0;
    m_time_of_last_speculative_host_migration_check = 0;
    m_speculative_host_migration_disallow_mask = 0;
    m_disconnection_policy = _network_session_disconnection_allow_waiting_for_establishment;
    memset(&m_player_we_are_adding, 0, sizeof(m_player_we_are_adding));
    memset(m_local_user_player_add, 0, sizeof(m_local_user_player_add));
    m_session_class = session_class;
    s_transport_secure_address secure_address;
    if (!transport_secure_address_get(&secure_address))
        memset(&secure_address, 0, sizeof(secure_address));
    unsigned __int64 party_nonce = transport_secure_nonce_generate();
    m_host_join_nonce = transport_secure_nonce_generate();
    if (success)
    {
        // match: 0x3e3040: platform value range keeps full-image prologue scheduling.
        __assume(secure_key_platform == _transport_platform_xenon);
        // match: 0x3e3040: flags value range folds the managed-session call setup.
        __assume(context_count == 2);
        c_flags<e_managed_session_creation_flags, unsigned char, 4> managed_flags;
        managed_flags.set(_managed_session_creation_master_session_bit, creation_flags.test(_session_creation_master_bit));
        managed_flags.set((e_managed_session_creation_flags)_session_creation_uses_presence_bit, creation_flags.test(_session_creation_uses_presence_bit));
        managed_flags.set((e_managed_session_creation_flags)_session_creation_uses_matchmaking_bit, creation_flags.test(_session_creation_uses_matchmaking_bit));
        managed_flags.set((e_managed_session_creation_flags)_session_creation_uses_arbitration_bit, creation_flags.test(_session_creation_uses_arbitration_bit));
        m_managed_session_index = managed_session_create_host(session_class, managed_flags, secure_key_platform, 0, 0, creation_contexts, context_count);
        if (m_managed_session_index == -1)
            success = false;
    }
    if (success)
    {
        if (membership)
        {
            success = m_session_membership.clone_for_connect(membership, this);
            for (long peer_index = (&m_session_membership)->get_first_peer(); peer_index != -1;
                peer_index = (&m_session_membership)->get_next_peer(peer_index))
            {
                if (peer_index != m_session_membership.m_shared_network_membership.host_peer_index)
                    m_session_membership.set_peer_connection_state(peer_index, _network_session_peer_state_reserved);
                else
                    m_session_membership.set_peer_connection_state(peer_index, _network_session_peer_state_connected);
                m_session_membership.set_peer_party_nonce(peer_index, party_nonce);
                m_session_membership.set_join_nonce(peer_index, m_host_join_nonce);
            }
            for (long player_index = (&m_session_membership)->get_first_player(); player_index != -1;
                player_index = (&m_session_membership)->get_next_player(player_index))
            {
                s_network_session_player *player = &m_session_membership.m_shared_network_membership.players[player_index];
                player->player_occupies_a_public_slot = group_session;
            }
            m_session_membership.network_session_set_slot_counts(0, 0, false);
        }
#if !defined(_XBOX) || defined(__clang__)
        else if (m_session_membership.add_peer(0, _network_session_peer_state_connected, port_local_peer_network_version(), &secure_address, party_nonce, m_host_join_nonce))
#else
        else if (m_session_membership.add_peer(0, _network_session_peer_state_connected, 12070, &secure_address, party_nonce, m_host_join_nonce))
#endif
        {
            m_session_membership.set_host_peer_index(0);
            m_session_membership.set_local_peer_index(0);
            m_session_membership.set_leader_peer_index(0);
            for (long user_index = 0; success && user_index < 4; user_index++)
            {
                s_player_identifier player_identifier;
                if (network_session_interface_get_local_user_identifier(user_index, &player_identifier, false))
                {
                    unsigned __int64 player_xuid = network_session_get_local_user_xuid(user_index);
                    bool silver_or_gold_live = session_interface_globals.users[user_index].player_data.client.is_silver_or_gold_live;
                    bool online_enabled = session_interface_globals.users[user_index].player_data.client.is_online_enabled;
                    bool guest = session_interface_globals.users[user_index].player_data.client.is_user_created_content_allowed;
                    bool bot = session_interface_globals.users[user_index].player_data.client.is_friend_created_content_allowed;
                    e_network_join_refuse_reason refuse_reason = can_accept_player_join_request(
                        &player_identifier, 0, user_index, player_xuid, online_enabled, guest, bot, false);
                    if (refuse_reason == _network_join_refuse_reason_none)
                    {
                        if (m_session_membership.find_or_add_player(0, user_index, &player_identifier, player_xuid, silver_or_gold_live,
                                online_enabled, guest, bot, group_session) == -1)
                            success = false;
                    }
                    else
                    {
                        network_session_set_player_failure_reason(user_index, refuse_reason);
                    }
                }
            }
        }
        else
        {
            success = false;
        }
    }
    if (success)
    {
        m_observer->update_owner(observer_owner(), m_managed_session_index);
        time_set(-(long)network_time_get());
        change_local_state_host_established();
        set_default_session_parameters();
    }
    if (!success)
    {
        if (m_managed_session_index != -1)
        {
            managed_session_delete(m_managed_session_index);
            m_managed_session_index = -1;
        }
        m_session_membership.reset_membership();
    }
    return success;
}
void c_network_session_membership::set_peer_properties(long peer_index, const s_network_session_peer_properties *peer_properties) {
    s_network_session_peer *peer = get_peer(peer_index);
    const c_network_session *session = get_session();
    if (memcmp(&peer->properties, peer_properties, sizeof(s_network_session_peer_properties)) != 0) {
        memcpy(&peer->properties, peer_properties, sizeof(s_network_session_peer_properties));
        long observer_channel_index = get_observer_channel_index(peer_index);
        if (observer_channel_index != -1) {
            if (!g_network_configuration.observer.disable_bad_client_anticheating)
                session->m_observer->observer_channel_set_observer_is_bad_client(observer_channel_index, network_owner_entry_is_pending(this, peer_index));
            session->m_observer->observer_channel_set_peer_properties(observer_channel_index, peer_properties->peer_estimated_downstream_bandwidth_bps,
                peer_properties->peer_estimated_upstream_bandwidth_bps);
        }
        increment_update();
    }
}
void c_network_session::set_default_session_parameters(void)
{
    s_network_session_privacy_mode privacy_mode = {};
    if (m_session_type == _network_session_type_squad && m_session_class == _network_session_class_xbox_live)
        privacy_mode.privacy_mode = _network_session_privacy_friends_only;
    (*(c_network_session_parameters *)m_session_parameters).clear();
    (*(c_network_session_parameters *)m_session_parameters).set_initial_update_received();
    (*(c_network_session_parameters *)m_session_parameters).m_parameters.session_mode.set(_network_session_mode_idle);
    (*(c_network_session_parameters *)m_session_parameters).m_parameters.session_size.set_max_peer_count(16);
    (*(c_network_session_parameters *)m_session_parameters).m_parameters.session_size.set_max_player_count(16);
    (*(c_network_session_parameters *)m_session_parameters).m_parameters.privacy_mode.set(&privacy_mode);
    (*(c_network_session_parameters *)m_session_parameters).m_parameters.ui_game_mode.set(_gui_game_setup_mode_none);
}
// @address 0x46284 k_network_peer_leave_quality_reason
// @rdata 0x82046284..0x8204629c
const char k_network_peer_leave_quality_reason[24] = "peer left gracefully";
// @rdata-end
void c_network_session::check_to_send_peer_join_abort(void)
{
    if (network_time_since_inline(m_local_state_data.peer_join_abort.last_join_abort_timestamp) > g_network_configuration.join_abort_interval_msec) {
        s_network_message_join_abort message;
        memset(&message, 0, sizeof(message));
        managed_session_get_id(m_managed_session_index, &message.session_id);
        message.join_nonce = m_local_state_data.peer_join_abort.join_nonce;
        m_message_gateway->send_message_directed(
            &m_local_state_data.peer_join_abort.join_usable_address, _network_message_join_abort, sizeof(message), &message);
        m_local_state_data.peer_join_abort.last_join_abort_timestamp = network_time_get();
    }
}
void c_network_session::check_to_send_peer_leave_request(void)
{
    long last_leave_request_time = m_local_state_data.peer_leaving.last_leave_attempt_timestamp;
    if (last_leave_request_time == -1 ||
        network_time_since_inline(last_leave_request_time) > g_network_configuration.leave_request_interval_msec)
    {
        s_transport_secure_identifier message;
        memset(&message, 0, sizeof(message));
        managed_session_get_id(m_managed_session_index, &message);
        send_message_to_peer(_session_message_fastest, m_session_membership.m_shared_network_membership.host_peer_index,
            _network_message_leave_session,
            sizeof(message), &message);
        m_local_state_data.peer_leaving.last_leave_attempt_timestamp = network_time_get();
    }
}
// @address 0x3e7800 ?check_to_send_time_synchronization@c_network_session@@AAAXXZ
void c_network_session::check_to_send_time_synchronization(void)
{
    c_network_session_membership *membership = &m_session_membership;
    long host_peer_index = membership->m_shared_network_membership.host_peer_index;
    long observer_channel_index = membership->m_local_peer_state[host_peer_index].observer_channel_index;
    if (m_observer->observer_channel_connected(observer_owner(), observer_channel_index)) {
        bool send = true;
        if (leaving_session())
            send = false;
        else if (m_local_last_time_synchronize_success_timestamp != -1 && network_time_since_inline(m_local_last_time_synchronize_success_timestamp) <=
            g_network_configuration.time_synchronization_interval_msec)
            send = false;
        else if (m_local_last_time_synchronize_sent_timestamp != -1 && network_time_since_inline(m_local_last_time_synchronize_sent_timestamp) <=
            g_network_configuration.time_synchronization_retry_msec)
            send = false;
        if (send) {
            s_network_message_time_synchronize message;
            memset(&message, 0, sizeof(message));
            managed_session_get_id(m_managed_session_index, &message.session_id);
            message.synchronization_stage = _network_time_synchronize_stage_initiate;
            memset(message.client_timestamps, -1, sizeof(message.client_timestamps));
            memset(message.authority_timestamps, -1, sizeof(message.authority_timestamps));
            m_observer->observer_channel_send_message(
                observer_owner(), observer_channel_index, true, _network_message_time_synchronize, sizeof(message), &message);
            m_local_last_time_synchronize_sent_timestamp = network_time_get();
        }
    }
}
bool c_network_session::get_secure_key(s_transport_secure_identifier *session_id,
    s_transport_secure_key *transport_secure_key, e_transport_platform *transport_platform) const
{
    bool result = false;
    if (m_managed_session_index != -1) {
        s_transport_session_description description;
        e_transport_platform platform;
        if (::managed_session_get_security_information(
                m_managed_session_index, false, &description, &platform))
        {
            if (session_id != 0)
                *session_id = description.id;
            if (transport_secure_key != 0)
                *transport_secure_key = description.key;
        }
        result = true;
    }
    return result;
}
static __forceinline bool network_session5_guide_opened()
{
    return session_interface_globals.peer.disconnected != 0;
}
extern "C" void network_session_finalize_single_player_add(c_network_session *session, long refuse_reason)
{
    if (refuse_reason != _network_join_refuse_reason_none)
        session->m_session_membership.remove_player_from_player_add_queue(&session->m_player_we_are_adding.player_identifier);
    long peer_index = session->m_player_we_are_adding.peer_index;
    if (peer_index == session->m_session_membership.m_shared_network_membership.host_peer_index) {
        session->m_local_user_player_add[session->m_player_we_are_adding.user_index].refuse_reason = refuse_reason;
    } else {
        s_network_message_player_refuse message;
        memset(&message, 0, sizeof(message));
        managed_session_get_id(session->m_managed_session_index, &message.session_id);
        message.refuse_reason = refuse_reason;
        message.player_identifier = session->m_player_we_are_adding.player_identifier;
        message.user_index = session->m_player_we_are_adding.user_index;
        session->send_message_to_peer(c_network_session::_session_message_reliable, peer_index,
            _network_message_player_refuse, sizeof(message), &message);
    }
    memset(&session->m_player_we_are_adding, 0, sizeof(session->m_player_we_are_adding));
}
bool c_network_session::peer_request_properties_update(
    const s_transport_secure_address *transport_secure_address, const s_network_session_peer_properties *network_session_peer_properties)
{
    bool result = false;
    if (established()) {
        if (is_host()) {
            m_session_membership.set_peer_address(m_session_membership.m_local_peer_index, transport_secure_address);
            m_session_membership.set_peer_properties(m_session_membership.m_local_peer_index, network_session_peer_properties);
            return true;
        }
        ns5_peer_properties_message message;
        memset(&message, 0, sizeof(message));
        managed_session_get_id(m_managed_session_index, &message.identifier);
        message.address = *transport_secure_address;
        message.properties = *network_session_peer_properties;
        send_message_to_peer(_session_message_reliable, m_session_membership.m_shared_network_membership.host_peer_index,
            _network_message_peer_properties, sizeof(message), &message);
        result = true;
    }
    return result;
}
bool c_network_session::peer_request_player_remove(long user_index)
{
    bool result = false;
    if (established()) {
        c_network_session_membership *membership = &m_session_membership;
        long player_index = membership->m_shared_network_membership.peers[membership->m_local_peer_index].user_player_indices[user_index];
#if !defined(_XBOX) || defined(__clang__)
        // A departing host bot only needs normal membership and managed-session
        // removal. Rehosting here would disconnect the humans it made room for.
        const bool removing_bot = is_host() && m_session_type == _network_session_type_squad && player_index != -1 &&
            campaign_bot_is_local_member(user_index, membership->get_player(player_index));
        if (m_session_class == _network_session_class_xbox_live && !removing_bot) {
#else
        if (m_session_class == _network_session_class_xbox_live) {
#endif
            if (network_session5_guide_opened() && m_session_membership.m_shared_network_membership.peer_count > 1 &&
                m_session_membership.m_shared_network_membership.player_count > 0)
                g_gui_error_manager.post_error_with_custom_message(_string_id_gui_alert__signed_out_while_in_live_session, 0, 0, k_any_controller, false, true);
            disband_and_reestablish_as_host(false);
        }
        if (is_host()) {
            if (player_index != -1) {
                m_session_membership.remove_player(player_index);
                result = true;
            }
        } else {
            s_network_message_player_remove message;
            memset(&message, 0, sizeof(message));
            managed_session_get_id(m_managed_session_index, &message.session_id);
            message.user_index = user_index;
            send_message_to_peer(_session_message_reliable, m_session_membership.m_shared_network_membership.host_peer_index,
                _network_message_player_remove, sizeof(message), &message);
            result = true;
        }
    }
    return result;
}
bool c_network_session::leader_request_boot_machine(const s_transport_secure_address *boot_peer_address, e_network_session_boot_reason boot_reason)
{
    bool result = false;
    if (established()) {
        c_network_session_membership &membership = m_session_membership;
        bool leader = false;
        if (membership.has_membership())
            leader = membership.m_local_peer_index == membership.m_shared_network_membership.leader_peer_index;
        if (leader) {
        long peer_index = membership.get_peer_from_secure_address(boot_peer_address);
        if (peer_index != -1 && peer_index != m_session_membership.m_local_peer_index) {
            if ((this)->is_host()) {
                boot_peer(peer_index, _network_session_boot_from_ui);
                result = true;
            }
            else {
                s_network_message_boot_machine message;
                memset(&message, 0, sizeof(message));
                managed_session_get_id(m_managed_session_index, &message.session_id);
                message.boot_peer_address = *boot_peer_address;
                message.boot_reason = _network_session_boot_from_ui;
                send_message_to_peer(_session_message_reliable, m_session_membership.m_shared_network_membership.host_peer_index,
                    _network_message_boot_machine, sizeof(message), &message);
                result = true;
            }
        }
        }
    }
    return result;
}
bool c_network_session::host_boot_machine(long booted_peer_index, e_network_session_boot_reason boot_reason)
{
    bool result = false;
    if ((this)->is_host()) {
        if (m_session_membership.m_local_peer_index == booted_peer_index) {
            user_interface_networking_notify_booted_from_session(m_session_type, boot_reason);
            initiate_leave_protocol(false);
            result = true;
        }
        else {
            boot_peer(booted_peer_index, boot_reason);
            result = true;
        }
    }
    return result;
}
bool c_network_session::host_delegate_host(long target_peer, bool force_selection_for_game, bool random_host_selection)
{
    bool result = false;
    if (host_established()) {
#if !defined(_XBOX) || defined(__clang__)
        // Bots are played by the host's game. A session with bots only gives its host up by choice where the bots
        // can go with it: a matchmaking group choosing its host (mp_bots.cpp, "A change of host with bots").
        if (port_session_has_virtual_bots(this) && (target_peer != -1 || !port_bots_follow_host_change(this)))
            return false;
        if (target_peer == -1) {
            bool has_remote_human = false;
            const c_network_session_membership *m = &m_session_membership;
            for (long p = m->get_first_peer(); p != -1; p = m->get_next_peer(p)) {
                if (p != m->m_local_peer_index && !port_is_virtual_bot_address(&m->m_shared_network_membership.peers[p].secure_address)) {
                    has_remote_human = true;
                    break;
                }
            }
            if (!has_remote_human)
                return false;
        }
#endif
        change_local_state_host_handoff(target_peer, false, force_selection_for_game, random_host_selection);
        result = true;
    }
    return result;
}
bool c_network_session::is_peer_joining_this_session() const {
    bool joining = false;
    if (established()) {
        const c_network_session_membership *membership = get_session_membership();
        for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
            peer_index = (membership)->get_next_peer(peer_index))
        {
            if (peer_index != membership->m_local_peer_index && membership->m_shared_network_membership.peers[peer_index].peer_connection_state != _network_session_peer_state_established) {
                joining = true;
                break;
            }
        }
    }
    return joining;
}
void c_network_session::notify_channel_connection(long observer_channel_index, unsigned long connection_identifier, bool connected)
{
    long peer_index = m_session_membership.get_peer_from_observer_channel(observer_channel_index);
    if (peer_index == -1)
        return;
    if (connected) {
        if (established() && peer_index == m_session_membership.m_shared_network_membership.host_peer_index) {
            s_transport_secure_identifier message;
            memset(&message, 0, sizeof(message));
            managed_session_get_id(m_managed_session_index, &message);
            send_message_to_peer(_session_message_reliable, peer_index, _network_message_peer_establish, sizeof(message), &message);
        }
        return;
    }
    if (is_host()) {
        m_session_membership.set_membership_update_number(peer_index, -1);
        m_session_membership.set_peer_needs_reestablishment(peer_index, true);
        ((c_network_session_parameters *)m_session_parameters)->reset_peer_state(peer_index);
    } else if (peer_index == m_session_membership.m_shared_network_membership.host_peer_index) {
        reset_connection_state();
    }
    if (m_local_state == _network_session_state_host_reestablish) {
        unsigned long mask = ~(1 << peer_index);
        m_local_state_data.host_reestablish.reestablish_sent_peer_flags &= mask;
        m_local_state_data.host_reestablish.reestablish_acknowledged_peer_flags &= mask;
    }
}

// @address 0x233de8 ?notify_channel_died@c_network_session@@UAAXJ@Z
void c_network_session::notify_channel_died(long observer_channel_index)
{
}
void c_network_session::boot_peer(long peer_index, e_network_session_boot_reason boot_reason)
{
    bool membership_locked = m_local_state == _network_session_state_host_handoff || m_local_state == _network_session_state_host_disband ||
        m_local_state == _network_session_state_host_reestablish;
    if (membership_locked)
        return;
    s_network_message_session_boot message;
    memset(&message, 0, sizeof(message));
    managed_session_get_id(m_managed_session_index, &message.session_id);
    message.boot_reason = boot_reason;
    send_message_to_peer(_session_message_fastest, peer_index, _network_message_session_boot, sizeof(message), &message);
    m_session_membership.remove_peer(peer_index);
}
void c_network_session::disband_peer(long peer_index)
{
    long connection_state = m_session_membership.m_shared_network_membership.peers[peer_index].peer_connection_state;
    bool peer_disconnected = connection_state == _network_session_peer_state_established || connection_state == _network_session_peer_state_rejoining;
    if (peer_disconnected) {
        s_transport_secure_identifier message;
        memset(&message, 0, sizeof(message));
        managed_session_get_id(m_managed_session_index, &message);
        send_message_to_peer(_session_message_fastest, peer_index, _network_message_session_disband, sizeof(message), &message);
        m_session_membership.remove_peer(peer_index);
        return;
    }
    c_network_session_membership &membership = m_session_membership;
    membership.m_shared_network_membership.peers[peer_index].peer_connection_state = _network_session_peer_state_disconnected;
    membership.increment_update();
}

void c_network_session::initiate_leave_protocol(bool immediate)
{
    e_network_session_state state = m_local_state;
    if (state == _network_session_state_none)
        return;
    if ((this)->leaving_session())
        return;
    switch (state) {
    case _network_session_state_peer_established:
        change_local_state_peer_leaving();
        break;
    case _network_session_state_peer_creating:
        break;
    case _network_session_state_peer_joining:
        change_local_state_peer_join_abort();
        return;
    case _network_session_state_host_established:
    case _network_session_state_host_handoff:
        if (immediate) {
            s_transport_secure_identifier key;
            memset(&key, 0, sizeof(key));
            managed_session_get_id(m_managed_session_index, &key);
            send_message_to_all_peers(_session_message_fastest, _network_message_session_disband, sizeof(key), &key);
            memset(&m_local_state_data, 0, sizeof(m_local_state_data));
            m_local_state = _network_session_state_host_disband;
            return;
        }
        if (state == _network_session_state_host_handoff) {
            m_local_state_data.host_handoff.host_leaving = true;
            m_local_state_data.host_handoff.handoff_eligible_peer_mask &= ~(1 << m_session_membership.m_local_peer_index);
            return;
        }
        change_local_state_host_handoff(-1, true, false, false);
        return;
    case _network_session_state_host_reestablish:
        m_local_state_data.host_reestablish.reestablish_host_leaving = true;
        return;
    case _network_session_state_election:
        if (immediate) {
            s_network_message_election_refuse message;
            memset(&message, 0, sizeof(message));
            managed_session_get_id(m_managed_session_index, &message.session_id);
            message.refuse_reason = _network_election_refuse_reason_give_up;
            send_message_to_all_peers(_session_message_fastest, _network_message_election_refuse, sizeof(message), &message);
            return;
        }
        (this)->disconnect();
        return;
    default:
        // match: 0x3e4be8: default is unreachable; omits the state range check.
        __assume(0);
    }
}
void c_network_session::reset_local_host_state(bool is_host) {
    m_session_membership.reset_transmitted_membership_state();
    if (is_host)
        (*(c_network_session_parameters *)m_session_parameters).transition_state(is_host);
}
void c_network_session::handoff_remove_peer_from_consideration(long peer_index) {
    s_local_state_data_host_handoff *state_data = &m_local_state_data.host_handoff;
    state_data->handoff_eligible_peer_mask &= ~(1 << peer_index);
    if (state_data->handoff_peer_index == peer_index) {
        state_data->handoff_transition_sent = false;
        state_data->handoff_initiated = false;
        state_data->handoff_peer_index = -1;
        state_data->handoff_selection_timestamp = network_time_get();
    }
}

long c_network_session::channel_get_state(long observer_channel_index) const
{
    return desire_channel_heartbeat(observer_channel_index) != false;
}


s_network_message_membership_update::s_network_message_membership_update()
{
}

void c_network_session::send_message_to_peer(e_session_message_transmission_type transmission_type, long peer_index,
    e_network_message_type message_type, long message_size, const void *message) const
{
    long observer_channel = m_session_membership.get_observer_channel_index(peer_index);
    if (observer_channel == -1)
        return;
    if (transmission_type == _session_message_reliable ||
        (transmission_type == _session_message_fastest &&
         m_observer->observer_channel_connected(observer_owner(), observer_channel)))
        m_observer->observer_channel_send_message(observer_owner(), observer_channel, false, message_type, message_size, message);
    if (transmission_type == _session_message_out_of_band || transmission_type == _session_message_fastest)
        m_observer->observer_channel_send_message(observer_owner(), observer_channel, true, message_type, message_size, message);
}

void c_network_session::send_message_to_all_peers(e_session_message_transmission_type transmission_type,
    e_network_message_type message_type, long message_size, const void *message) const
{
    for (long peer_index = (&m_session_membership)->get_first_peer(); peer_index != -1;
        peer_index = (&m_session_membership)->get_next_peer(peer_index))
        send_message_to_peer(transmission_type, peer_index, message_type, message_size, message);
}

// 0x3d1660: the session's player-count limit, 16 unless the settings override it
static __forceinline const s_network_session_privacy_mode *network_session_limit_block_get_limits(
    const c_generic_network_session_parameter<s_network_session_privacy_mode> *block)
{
    const s_network_session_privacy_mode *limits = 0;
    if (block->m_flags & FLAG(_network_session_parameter_valid_bit))
        limits = &block->m_data;
    return limits;
}

extern "C" long network_session_get_maximum_player_count(const c_network_session *session)
{
    const c_network_session_parameters *settings = session->get_session_parameters();
    long maximum_player_count = 16;
    if (settings->m_parameters.session_size.get_allowed())
        maximum_player_count = settings->m_parameters.session_size.m_data.maximum_player_count;
    if (settings->m_parameters.privacy_mode.m_flags & FLAG(_network_session_parameter_valid_bit))
    {
        long limit = network_session_limit_block_get_limits(&settings->m_parameters.privacy_mode)->maximum_player_count;
        if (limit != 0 && maximum_player_count >= limit)
            maximum_player_count = limit;
    }
    return maximum_player_count;
}

// 0x3d16c8: the join refuse reason from the session privacy mode.
static __forceinline const s_network_session_privacy_mode *network_session_host_peer_get_status(
    const c_generic_network_session_parameter<s_network_session_privacy_mode> *peer)
{
    const s_network_session_privacy_mode *status = 0;
    if (peer->m_flags & FLAG(_network_session_parameter_valid_bit))
        status = &peer->m_data;
    return status;
}

extern "C" long network_session_get_join_refuse_reason(const c_network_session *session)
{
    long refuse_reason = _network_join_refuse_reason_none;
    const c_network_session_parameters *membership = session->get_session_parameters();
    if (membership->m_parameters.privacy_mode.m_flags & FLAG(_network_session_parameter_valid_bit))
    {
        const s_network_session_privacy_mode *status = network_session_host_peer_get_status(&membership->m_parameters.privacy_mode);
        if (status->closed_mode == _network_session_closed_campaign)
            refuse_reason = _network_join_refuse_reason_campaign_in_progress;
        else if (status->closed_mode == _network_session_closed_theater)
            refuse_reason = _network_join_refuse_reason_film_in_progress;
        else if (status->closed_mode == _network_session_closed_matchmaking)
            refuse_reason = _network_join_refuse_reason_in_matchmaking;
        else if (status->is_closed_by_user)
            refuse_reason = _network_join_refuse_reason_session_full;
    }
    return refuse_reason;
}

void c_network_session::acknowledge_join_request(const transport_address *incoming_address, e_network_join_refuse_reason refuse_reason)
{
    s_network_message_join_refuse refusal;
    memset(&refusal, 0, sizeof(refusal));
    managed_session_get_id(m_managed_session_index, &refusal.session_id);
    refusal.join_refuse_reason = refuse_reason;
    m_message_gateway->send_message_directed(incoming_address, _network_message_join_refuse, sizeof(refusal), &refusal);
}
bool c_network_session::attempt_channel_reconnection(long observer_channel_index, bool preexisting_connection) const {
    long peer_index = m_session_membership.get_peer_from_observer_channel(observer_channel_index);
    bool attempt_reconnection = false;
    if (peer_index != -1) {
        const s_network_session_peer *peer = 0;
        if (established())
            peer = m_session_membership.get_peer(peer_index);
        if ((this)->is_host() && !preexisting_connection && (peer == 0 || peer->player_count == 0))
            attempt_reconnection = false;
        else if ((this)->leaving_session() && !(this)->is_host())
            attempt_reconnection = false;
        else
            attempt_reconnection = true;
    }
    return attempt_reconnection;
}
bool c_network_session::channel_is_authoritative(c_network_channel *channel) {
    bool authoritative = false;
    if ((established() || peer_joining()) && !(this)->is_host()) {
        long observer_channel = (m_observer)
                                    ->observer_channel_find_by_network_channel(
                                        observer_owner(), channel);
        long peer_index = m_session_membership.get_peer_from_observer_channel(observer_channel);
        if (peer_index != -1 && peer_index == m_session_membership.m_shared_network_membership.host_peer_index)
            authoritative = true;
    }
    return authoritative;
}

static __forceinline bool network_session3_status_test(const unsigned short *flags, long bit)
{
    bool result = (*flags >> bit) & 1;
    return result;
}
static __forceinline const s_network_session_peer *network_session3_get_local_peer(const c_network_session_membership *membership)
{
    return &membership->m_shared_network_membership.peers[membership->m_local_peer_index];
}
bool c_network_session::ready_for_remote_peers_to_join() const {
    bool result = false;
    unsigned short status;
    bool is_established;
    if (network_session3_status_test(managed_session_get_status(&status, m_managed_session_index), _managed_session_creation_succeeded_bit)) {
        is_established = ((unsigned long)m_local_state >= _network_session_state_peer_established && (unsigned long)m_local_state < _network_session_state_election);
        if (is_established)
            result = true;
        else if (m_local_state == _network_session_state_peer_joining && m_session_membership.has_membership()
            && (*(c_network_session_parameters *)m_session_parameters).initial_update_received()
            && network_session3_get_local_peer(&m_session_membership)->peer_connection_state >= _network_session_peer_state_connected)
            result = true;
    }
    return result;
}

void c_network_session::add_pending_join_to_session(unsigned __int64 join_nonce)
{
    c_network_session_membership *membership = &m_session_membership;
    long player_count = 0;
    long peer_index;
    bool player_flags_a[16];
    bool player_flags_b[16];
    unsigned __int64 player_xuids[16];
    for (peer_index = (membership)->get_first_peer(); peer_index != -1;
        peer_index = (membership)->get_next_peer(peer_index))
    {
        s_network_session_peer *peer = &membership->m_shared_network_membership.peers[peer_index];
        if (peer->join_nonce == join_nonce) {
            unsigned long user_index;
            for (user_index = 0; user_index < 4; user_index++) {
                long player_index = peer->user_player_indices[user_index];
                if (player_index != -1) {
                    // match: 0x3e4880: restrict player pointer keeps register coloring.
                    s_network_session_player *__restrict player = &membership->m_shared_network_membership.players[player_index];
                    player_xuids[player_count] = player->player_data.client.xuid;
                    player_flags_a[player_count] = player->player_data.client.is_online_enabled;
                    player_flags_b[player_count] = player->player_occupies_a_public_slot == 0;
                    player_count++;
                }
            }
            peer->peer_connection_state = _network_session_peer_state_joining;
            membership->increment_update();
        }
    }
    managed_session_add_players(m_managed_session_index, player_xuids, player_flags_a, player_flags_b, player_count);
}

void c_network_session::disconnect()
{
    e_network_session_state *state = &m_local_state;
    if (*state != _network_session_state_none) {
        if (m_disconnection_policy == _network_session_disconnection_reestablishes_as_host) {
            disband_and_reestablish_as_host(m_session_type == _network_session_type_group);
            return;
        }
        initiate_leave_protocol(true);
        c_network_session_membership *membership = &m_session_membership;
        membership->reset_membership();
        (*(c_network_session_parameters *)m_session_parameters).clear();
        long *connection_number = &m_local_connection_identifier;
        long *managed_session = &m_managed_session_index;
        *connection_number = *connection_number + 1;
        membership->m_add_queue_first_used_slot = 0;
        membership->m_add_queue_first_free_slot = 0;
        long index = *managed_session;
        m_local_last_time_synchronize_success_timestamp = 0xffffffff;
        m_local_last_time_synchronize_sent_timestamp = 0xffffffff;
        m_time_exists = false;
        m_local_state = _network_session_state_none;
        if (index != -1) {
            managed_session_delete(index);
            m_managed_session_index = -1;
            m_observer->update_owner(observer_owner(), -1);
        }
    }
}

void c_network_session::disband_and_reestablish_as_host(bool migrate_not_reset)
{
    bool initialize_parameters = false;
    network_join_flush_join_queue();
    if (!m_session_membership.has_membership())
        m_session_membership.m_shared_network_membership.update_number = 1;
    if (!(*(c_network_session_parameters *)m_session_parameters).initial_update_received()) {
        initialize_parameters = true;
        (*(c_network_session_parameters *)m_session_parameters).set_initial_update_received();
    }
    if (migrate_not_reset)
        change_local_state_host_reestablish(false, 0);
    else
        change_local_state_host_established();
    if (initialize_parameters)
        set_default_session_parameters();
    c_network_session_membership *membership = &m_session_membership;
    long local_peer_index = m_session_membership.m_local_peer_index;
    for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
        peer_index = (membership)->get_next_peer(peer_index))
    {
        if (peer_index != local_peer_index)
            m_session_membership.remove_peer(peer_index);
        else {
            m_session_membership.set_peer_connection_state(local_peer_index, _network_session_peer_state_established);
        }
    }
    if (!migrate_not_reset)
        managed_session_reset_session(m_managed_session_index, false);
    if (this == g_network_life_cycle_globals.manager.m_group_session)
        g_network_life_cycle_globals.manager.m_active_squad_session->initiate_leave_protocol(false);
}

// @address 0x3e4b38 ?abort_pending_join@c_network_session@@AAAX_K@Z
void c_network_session::abort_pending_join(unsigned __int64 join_nonce)
{
    c_network_session_membership *membership = &m_session_membership;
    if (membership->m_shared_network_membership.peers[membership->m_shared_network_membership.host_peer_index].join_nonce != join_nonce && m_host_join_nonce != join_nonce) {
        for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
            peer_index = (membership)->get_next_peer(peer_index))
        {
            if (membership->m_shared_network_membership.peers[peer_index].join_nonce == join_nonce)
                boot_peer(peer_index, _network_session_boot_for_join_abort);
        }
    } else {
        disconnect();
    }
}

typedef char network_session_previous_id_offset[(sizeof(void *) != 4 || ((offsetof(s_online_managed_session, host_migration_description) == 0x5d6))) ? 1 : -1];
static __forceinline bool network_session5_managed_compare_id(long index, const s_transport_secure_identifier *id)
{
    bool result = false;
    if (index != -1) {
        const s_online_managed_session *session = &online_session_manager_globals.managed_sessions[index];
        if ((bool)(_rotl(session->flags, 32 - _online_managed_session_created_bit) & 1))
            result = memcmp(id, &session->actual_online_session_state.session_description.id, sizeof(*id)) == 0;
        if (!result && memcmp(id, &session->host_migration_description.id, sizeof(*id)) == 0)
            result = true;
    }
    return result;
}
// @address 0x3e4ed8 ?compare_session_id@c_network_session@@QBA_NPBUs_transport_secure_identifier@@@Z
bool c_network_session::compare_session_id(const s_transport_secure_identifier *session_id) const
{
    return network_session5_managed_compare_id(m_managed_session_index, session_id);
}

// @address 0x3e5c18 ?session_is_full@c_network_session@@QBA_NJJ@Z
bool c_network_session::session_is_full(long joining_peer_count, long joining_player_count) const
{
    bool result = false;
    if (established()) {
        const c_network_session_parameters *settings = get_session_parameters();
        long max_peer_count = 16;
        if (settings->m_parameters.session_size.get_allowed())
            max_peer_count = settings->m_parameters.session_size.m_data.maximum_peer_count;
        long max_player_count = network_session_get_maximum_player_count(this);
        result = result || m_session_membership.m_shared_network_membership.peer_count + joining_peer_count > max_peer_count;
        result = result || m_session_membership.m_shared_network_membership.player_count + joining_player_count > max_player_count;
    }
    return result;
}

// @address 0x3e5160 ?peer_request_player_add@c_network_session@@QAAXJPBUs_player_identifier@@JW4e_controller_index@@PBUs_player_configuration_from_client@@K@Z
void c_network_session::peer_request_player_add(long user_index, const s_player_identifier *player_identifier, long player_update_number,
    e_controller_index controller_index, const s_player_configuration_from_client *player_data_from_client, unsigned long player_voice_settings)
{
    if (memcmp(&m_local_user_player_add[user_index].player_identifier, player_identifier, sizeof(*player_identifier)) != 0 ||
        m_local_user_player_add[user_index].refuse_reason == _network_join_refuse_reason_player_add_pending) {
        if (memcmp(&m_local_user_player_add[user_index].player_identifier, player_identifier, sizeof(*player_identifier)) != 0) {
            m_local_user_player_add[user_index].player_identifier = *player_identifier;
            m_local_user_player_add[user_index].refuse_reason = _network_join_refuse_reason_player_add_pending;
            m_local_user_player_add[user_index].request_time = 0;
        }
        if (established() &&
            network_time_since_inline(m_local_user_player_add[user_index].request_time) >=
                g_network_configuration.user_addition_interval_msec)
        {
            m_local_user_player_add[user_index].request_time = network_time_get();
            if (m_session_membership.add_player_to_player_add_queue(player_identifier, m_session_membership.m_local_peer_index, user_index, player_update_number,
                    controller_index, player_data_from_client, player_voice_settings))
            {
                if ((this)->is_host()) {
                    long local_peer_index = m_session_membership.m_local_peer_index;
                    e_network_join_refuse_reason refuse_reason = can_accept_player_join_request(player_identifier, local_peer_index, user_index,
                        player_data_from_client->xuid, player_data_from_client->is_online_enabled, player_data_from_client->is_user_created_content_allowed, player_data_from_client->is_friend_created_content_allowed, true);
                    if (refuse_reason != _network_join_refuse_reason_none) {
                        m_local_user_player_add[user_index].refuse_reason = refuse_reason;
                        m_session_membership.remove_player_from_player_add_queue(player_identifier);
                    }
                } else if (!(this)->is_host()) {
                    s_network_message_player_add message;
                    memset(&message, 0, sizeof(message));
                    managed_session_get_id(m_managed_session_index, &message.session_id);
                    message.user_index = user_index;
                    message.player_identifier = *player_identifier;
                    message.player_update_number = player_update_number;
                    message.controller_index = controller_index;
                    message.player_data_from_client = *player_data_from_client;
                    message.player_voice_settings = player_voice_settings;
                    long channel = m_session_membership.get_observer_channel_index(m_session_membership.m_shared_network_membership.host_peer_index);
                    if (channel != -1)
                        m_observer->observer_channel_send_message(observer_owner(), channel, false, _network_message_player_add,
                            sizeof(message), &message);
                }
            }
        }
    }
}

static __forceinline bool network_session5_peer_valid(const c_network_session *session, long peer_index)
{
    return (session->m_session_membership.m_shared_network_membership.peer_valid_flags.m_storage[peer_index >> 5] & (1 << (peer_index & 31))) != 0;
}

static __forceinline const s_player_add_queue_entry *network_session5_queue_entry(const c_network_session_membership *membership, long index)
{
    // match: 0x3e7cd0: reload m_add_queue_first_free_slot on every queue probe (removal: -24B, 190w diff).
    const volatile long *queue_count = &membership->m_add_queue_first_free_slot;
    long last = *queue_count;
    // match: 0x3e7cd0: reload m_add_queue_first_used_slot on every queue probe (removal: -24B, 190w diff).
    const volatile long *queue_first = &membership->m_add_queue_first_used_slot;
    long first = *queue_first;
    const s_player_add_queue_entry *entry = 0;
    if (first < last && first <= index && index < last)
        entry = &membership->m_player_add_queue[index];
    else if (first > last && (first <= index || index < last))
        entry = &membership->m_player_add_queue[index];
    return entry;
}
// @address 0x3e7cd0 ?can_accept_player_join_request@c_network_session@@QBA?AW4e_network_join_refuse_reason@@PBUs_player_identifier@@JJ_K_N222@Z
e_network_join_refuse_reason c_network_session::can_accept_player_join_request(const s_player_identifier *player_identifier, long peer_index,
    long peer_user_index, unsigned __int64 player_xuid, bool is_online_enabled, bool is_user_created_content_allowed, bool is_friend_created_content_allowed, bool player_add_not_join) const
{
    long player_count = 0;
    long result = network_session_get_join_refuse_reason(this);
    if (!result) {
        const c_network_session_membership *membership = &m_session_membership;
        long player_index = membership->get_player_from_identifier(player_identifier);
        unsigned long peer_flags;
        if (peer_index != -1)
            peer_flags = m_session_membership.m_shared_network_membership.peer_valid_flags.m_storage[peer_index >> 5];
        if (peer_index != -1 && (peer_flags & (1 << (peer_index & 31)))) {
            const s_network_session_peer *peer = &m_session_membership.m_shared_network_membership.peers[peer_index];
            player_count += peer->player_count;
            if (membership->find_player_in_player_add_queue(player_identifier) == -1 && peer->user_player_indices[peer_user_index] == -1)
                player_count++;
            {
                const s_player_add_queue_entry *entry = network_session5_queue_entry(membership, 0);
                if (entry && entry->peer_index == peer_index && peer->user_player_indices[entry->peer_user_index] == -1)
                    player_count++;
            }
            {
                const s_player_add_queue_entry *entry = network_session5_queue_entry(membership, 1);
                if (entry && entry->peer_index == peer_index && peer->user_player_indices[entry->peer_user_index] == -1)
                    player_count++;
            }
            {
                const s_player_add_queue_entry *entry = network_session5_queue_entry(membership, 2);
                if (entry && entry->peer_index == peer_index && peer->user_player_indices[entry->peer_user_index] == -1)
                    player_count++;
            }
            {
                const s_player_add_queue_entry *entry = network_session5_queue_entry(membership, 3);
                if (entry && entry->peer_index == peer_index && peer->user_player_indices[entry->peer_user_index] == -1)
                    player_count++;
            }
        }
        if (peer_index != -1 && !(peer_flags & (1 << (peer_index & 31))))
            result = _network_join_refuse_reason_session_boot;
        if (!result) {
        if (m_session_type == _network_session_type_group && player_add_not_join)
            result = _network_join_refuse_reason_in_matchmaking;
        else if (player_count > g_network_configuration.maximum_multiplayer_split_screen)
            result = _network_join_refuse_resason_no_split_screen_on_alpha;
        else if (player_index != -1) {
            if (m_session_membership.m_shared_network_membership.players[player_index].peer_index != peer_index)
                result = _network_join_refuse_reason_player_add_failed;
        }
        else if ((peer_index == -1 ||
                     (network_session5_peer_valid(this, peer_index) &&
                         m_session_membership.m_shared_network_membership.peers[peer_index].user_player_indices[peer_user_index] == -1)) &&
            session_is_full(0, 1))
            result = _network_join_refuse_reason_session_full;
        }
        if (!result) {
            if (m_session_class == _network_session_class_xbox_live && !is_online_enabled)
                result = _network_join_refuse_reason_player_not_online_enabled;
            else if (!(game_in_progress() && game_globals->options.game_mode == _game_mode_ui_shell) && !is_user_created_content_allowed) {
                char *session = user_interface_game_settings_get_map_variant();
                if (session && !((const c_map_variant *)session)->m_built_in)
                    result = _network_join_refuse_reason_user_content_not_permitted;
            }
        }
    }
    return (e_network_join_refuse_reason)result;
}

// @address 0x3e5440 ?peer_request_player_add_status@c_network_session@@QAA?AW4e_network_join_refuse_reason@@JPBUs_player_identifier@@@Z
e_network_join_refuse_reason c_network_session::peer_request_player_add_status(long user_index, const s_player_identifier *player_identifier)
{
    long result;
    if (memcmp(player_identifier, &m_local_user_player_add[user_index].player_identifier, sizeof(s_player_identifier)) != 0) {
        result = _network_join_refuse_reason_player_add_pending;
    } else if (m_local_user_player_add[user_index].refuse_reason == _network_join_refuse_reason_none) {
        long player_index = m_session_membership.get_player_from_identifier(player_identifier);
        result = _network_join_refuse_reason_player_add_pending;
        if (player_index != -1) {
            const s_network_session_player *player = &m_session_membership.m_shared_network_membership.players[player_index];
            if (player->peer_index == m_session_membership.m_local_peer_index && player->peer_user_index == user_index)
                result = _network_join_refuse_reason_none;
        }
    } else {
        result = m_local_user_player_add[user_index].refuse_reason;
    }
    return (e_network_join_refuse_reason)result;
}

static __forceinline bool network_session_get_local_user_configuration(long user_index, s_player_configuration *configuration)
{
    bool result = false;
    if (session_interface_globals.users[user_index].user_state == _network_session_interface_user_state_exists)
    {
        memcpy(configuration, &session_interface_globals.users[user_index].player_data, sizeof(s_player_configuration));
        result = true;
    }
    return result;
}
// @address 0x3e3550 ?join_remote_session@c_network_session@@QAA_NV?$c_flags@W4e_session_creation_flags@@E$03@@W4e_network_session_class@@W4e_transport_platform@@PBUs_transport_secure_identifier@@PBUs_transport_secure_key@@PBUs_transport_secure_address@@_KPBVc_network_session_membership@@PBUs_network_session_join_request_payload@@PBUs_online_context@@J_N@Z
bool c_network_session::join_remote_session(c_flags<e_session_creation_flags, unsigned char, 4> creation_flags,
    e_network_session_class session_class, e_transport_platform secure_key_platform, const s_transport_secure_identifier *session_id,
    const s_transport_secure_key *key, const s_transport_secure_address *remote_address, unsigned __int64 join_nonce,
    const c_network_session_membership *membership, const s_network_session_join_request_payload *payload,
    const s_online_context *creation_contexts, long context_count, bool public_join)
{
    bool success = true;
    if (network_session_get_alpha_is_locked_down() || !get_alpha_is_internal())
        success = false;
    s_network_session_join_request join_request;
    memset(&join_request, 0, sizeof(join_request));
    join_request.join_nonce = join_nonce;
    join_request.join_to_public_slots = public_join;
    if (payload)
        join_request.payload = *payload;
    if (membership)
    {
        long player_mapping[16] = { 0 };
        long player_count = 0;
        join_request.joining_peer_count = membership->m_shared_network_membership.peer_count;
        join_request.party_nonce = membership->get_peer(membership->m_shared_network_membership.host_peer_index)->party_nonce;
        long peer_count = 0;
        for (long player_index = (membership)->get_first_player(); player_index != -1;
            player_index = (membership)->get_next_player(player_index))
        {
            const s_player_configuration *player_data = membership->get_player_data(player_index);
            join_request.joining_players[player_count].player_identifier = *membership->get_player_identifier(player_index);
            join_request.joining_players[player_count].player_xuid = player_data->client.xuid;
            join_request.joining_players[player_count].is_silver_or_gold_live = player_data->client.is_silver_or_gold_live;
            join_request.joining_players[player_count].is_online_enabled = player_data->client.is_online_enabled;
            join_request.joining_players[player_count].is_user_created_content_allowed = player_data->client.is_user_created_content_allowed;
            join_request.joining_players[player_count].is_friend_created_content_allowed = player_data->client.is_friend_created_content_allowed;
            join_request.joining_players[player_count].player_global_statistics = player_data->client.global_statistics;
            join_request.joining_players[player_count].player_hopper_statistics = player_data->client.hopper_statistics;
            player_mapping[player_index] = player_count;
            player_count++;
        }
        join_request.joining_player_count = player_count;
        for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
            peer_index = (membership)->get_next_peer(peer_index))
        {
            const s_network_session_peer *peer = membership->get_peer(peer_index);
            join_request.joining_peers[peer_count].secure_address = peer->secure_address;
            join_request.joining_peers[peer_count].network_version_number = peer->network_version_number;
            for (long user_index = 0; user_index < 4; user_index++)
            {
                long player_index = peer->user_player_indices[user_index];
                if (player_index != -1)
                    join_request.joining_peers[peer_count].user_player_indices[user_index] = player_mapping[player_index];
                else
                    join_request.joining_peers[peer_count].user_player_indices[user_index] = -1;
            }
            peer_count++;
        }
    }
    else
    {
        join_request.joining_peer_count = 1;
        join_request.party_nonce = transport_secure_nonce_generate();
#if !defined(_XBOX) || defined(__clang__)
        join_request.joining_peers[0].network_version_number = port_local_peer_network_version();
#else
        join_request.joining_peers[0].network_version_number = 12070;
#endif
        success = transport_secure_address_get(&join_request.joining_peers[0].secure_address);
        if (success)
        {
            long player_count = 0;
            for (long user_index = 0; user_index < 4; user_index++)
            {
                if (network_session_interface_get_local_user_identifier(user_index, &join_request.joining_players[player_count].player_identifier, false))
                {
                    s_player_configuration configuration;
                    network_session_get_local_user_configuration(user_index, &configuration);
                    join_request.joining_players[player_count].player_xuid = configuration.client.xuid;
                    join_request.joining_players[player_count].is_silver_or_gold_live = configuration.client.is_silver_or_gold_live;
                    join_request.joining_players[player_count].is_online_enabled = configuration.client.is_online_enabled;
                    join_request.joining_players[player_count].is_user_created_content_allowed = configuration.client.is_user_created_content_allowed;
                    join_request.joining_players[player_count].is_friend_created_content_allowed = configuration.client.is_friend_created_content_allowed;
                    join_request.joining_players[player_count].player_global_statistics = configuration.client.global_statistics;
                    join_request.joining_players[player_count].player_hopper_statistics = configuration.client.hopper_statistics;
                    join_request.joining_peers[0].user_player_indices[user_index] = player_count;
                    player_count++;
                }
                else
                {
                    join_request.joining_peers[0].user_player_indices[user_index] = -1;
                }
            }
            join_request.joining_player_count = player_count;
        }
    }
    if (success)
        success = create_session_for_remote_join(creation_flags, session_class, secure_key_platform, session_id, key, remote_address, false,
            join_nonce, &join_request, creation_contexts, 2);
    return success;
}

// @address 0x3e39b8 ?connect_peer_to_remote_session@c_network_session@@QAA_NV?$c_flags@W4e_session_creation_flags@@E$03@@W4e_network_session_class@@W4e_transport_platform@@PBUs_transport_secure_identifier@@PBUs_transport_secure_key@@PBUs_transport_secure_address@@_KPBUs_online_context@@J@Z
bool c_network_session::connect_peer_to_remote_session(c_flags<e_session_creation_flags, unsigned char, 4> creation_flags,
    e_network_session_class session_class, e_transport_platform secure_key_platform, const s_transport_secure_identifier *session_id,
    const s_transport_secure_key *key, const s_transport_secure_address *remote_address, unsigned __int64 join_nonce,
    const s_online_context *creation_contexts, long context_count)
{
    bool success = true;
    if (network_session_get_alpha_is_locked_down() || !get_alpha_is_internal())
        success = false;
    if (success) {
        s_network_session_join_request join_request;
        memset(&join_request, 0, sizeof(join_request));
        success = create_session_for_remote_join(
            creation_flags, session_class, secure_key_platform, session_id, key, remote_address, true, join_nonce, &join_request, creation_contexts, 2);
    }
    return success;
}

// @address 0x3e3ac8 ?create_session_for_remote_join@c_network_session@@AAA_NV?$c_flags@W4e_session_creation_flags@@E$03@@W4e_network_session_class@@W4e_transport_platform@@PBUs_transport_secure_identifier@@PBUs_transport_secure_key@@PBUs_transport_secure_address@@_N_KPAUs_network_session_join_request@@PBUs_online_context@@J@Z
bool c_network_session::create_session_for_remote_join(c_flags<e_session_creation_flags, unsigned char, 4> creation_flags,
    e_network_session_class session_class, e_transport_platform secure_key_platform, const s_transport_secure_identifier *session_id,
    const s_transport_secure_key *key, const s_transport_secure_address *remote_secure_address, bool connect_not_join, unsigned __int64 join_nonce,
    s_network_session_join_request *join_request, const s_online_context *creation_contexts, long context_count)
{
    bool success = false;
    if (!m_session_manager->get_session(session_id)) {
        s_transport_secure_address local_address;
        if (transport_secure_address_get(&local_address)) {
            c_flags<e_managed_session_creation_flags, unsigned char, 4> managed_flags;
            managed_flags.set(_managed_session_creation_master_session_bit, creation_flags.test(_session_creation_master_bit));
            managed_flags.set((e_managed_session_creation_flags)_session_creation_uses_presence_bit, creation_flags.test(_session_creation_uses_presence_bit));
            managed_flags.set((e_managed_session_creation_flags)_session_creation_uses_matchmaking_bit, creation_flags.test(_session_creation_uses_matchmaking_bit));
            managed_flags.set((e_managed_session_creation_flags)_session_creation_uses_arbitration_bit, creation_flags.test(_session_creation_uses_arbitration_bit));
            m_managed_session_index = managed_session_create_client(
                session_class, managed_flags, secure_key_platform, 0, 16, session_id, remote_secure_address, key, creation_contexts, 2);
            if (m_managed_session_index != -1)
                success = true;
        }
    }
    if (success) {
        m_host_join_nonce = 0;
        m_join_refuse_reason = _network_join_refuse_reason_none;
        m_enable_speculative_host_migration = false;
        m_time_of_last_speculative_host_migration = 0;
        m_time_of_last_speculative_host_migration_check = 0;
        m_speculative_host_migration_disallow_mask = 0;
        m_disconnection_policy = _network_session_disconnection_allow_waiting_for_establishment;
        memset(&m_player_we_are_adding, 0, sizeof(m_player_we_are_adding));
        memset(m_local_user_player_add, 0, sizeof(m_local_user_player_add));
        m_observer->update_owner(observer_owner(), m_managed_session_index);
        m_session_class = session_class;
        m_session_membership.reset_membership();
        (*(c_network_session_parameters *)m_session_parameters).clear();
        time_set(-(long)network_time_get());
        s_local_state_data_peer_creating state;
        unsigned int state_size = sizeof(state);
        memset(&state, 0, state_size);
        state.secure_key_platform = (e_transport_platform)secure_key_platform;
        state.connect_not_join = connect_not_join;
        state.join_nonce = join_nonce;
        state.join_request = *join_request;
        memset(&m_local_state_data, 0, sizeof(m_local_state_data));
        memcpy(&m_local_state_data, &state, state_size);
        m_local_state = _network_session_state_peer_creating;
    }
    if (!success && m_managed_session_index != -1) {
        managed_session_delete(m_managed_session_index);
        m_managed_session_index = -1;
    }
    return success;
}

// @address 0x3e63d0 ?handle_leave_internal@c_network_session@@QAA_NJ@Z
bool c_network_session::handle_leave_internal(long peer_index)
{
    bool result = false;
    long observer_channel_index = m_session_membership.get_observer_channel_index(peer_index);
    if (m_session_class == _network_session_class_xbox_live)
        m_observer->quality_statistics_notify_peer_left_gracefully(observer_owner(), observer_channel_index); // TU2
    long state = m_local_state;
    bool membership_locked = state == _network_session_state_host_handoff || state == _network_session_state_host_disband || state == _network_session_state_host_reestablish;
    if (!membership_locked && (m_session_membership.m_shared_network_membership.peer_valid_flags.m_storage[peer_index >> 5] & (1 << (peer_index & 31))) != 0) {
        int message[2];
        memset(message, 0, sizeof(message));
        managed_session_get_id(m_managed_session_index, (s_transport_secure_identifier *)message);
        m_observer->observer_channel_send_message(observer_owner(), observer_channel_index, true, _network_message_leave_acknowledge, 8, message);
        m_session_membership.remove_peer(peer_index);
        result = true;
    } else if (state == _network_session_state_host_handoff) {
        handoff_remove_peer_from_consideration(peer_index);
        result = true;
    } else if (state == _network_session_state_host_reestablish) {
        unsigned long peer_mask = 1 << peer_index;
        s_local_state_data_host_reestablish *state_data = &m_local_state_data.host_reestablish;
        if ((state_data->reestablish_leaving_peer_flags & peer_mask) == 0)
            state_data->reestablish_leaving_peer_flags |= peer_mask;
        result = true;
    }
    return result;
}

// @address 0x3e6310 ?host_connection_refused@c_network_session@@QAAXPBUtransport_address@@W4e_network_join_refuse_reason@@@Z
void c_network_session::host_connection_refused(const transport_address *incoming_address, e_network_join_refuse_reason join_refuse_reason)
{
    long state = m_local_state;
    bool waiting_for_host = false;
    if (state == _network_session_state_peer_joining)
        waiting_for_host = transport_address_equivalent(incoming_address, &m_local_state_data.peer_joining.join_usable_address, false);
    if (waiting_for_host) {
        if (join_refuse_reason == _network_join_refuse_reason_holding_in_queue && state == _network_session_state_peer_joining) {
            m_local_state_data.peer_joining.join_ping_from_host_timestamp = network_time_get();
        } else {
            m_join_refuse_reason = join_refuse_reason;
            disconnect();
        }
    }
}

// @address 0x3e6168 ?join_abort@c_network_session@@QAA_NPBUtransport_address@@_K@Z
bool c_network_session::join_abort(const transport_address *incoming_address, unsigned __int64 join_nonce)
{
    bool result = false;
    long index = 0;
    long entry_count = g_network_join_data.join_queue_entry_count;
    if (entry_count > 0) {
        s_networking_join_queue_entry *entry = g_network_join_data.join_queue;
        do {
            if (entry->join_nonce == join_nonce) {
                network_join_remove_join_from_queue_internal(entry);
                entry_count = g_network_join_data.join_queue_entry_count;
            } else {
                index++;
                entry++;
            }
        } while (index < entry_count);
    }
    long state = m_local_state;
    bool membership_locked = state == _network_session_state_host_handoff || state == _network_session_state_host_disband || state == _network_session_state_host_reestablish;
    if (!membership_locked || state == _network_session_state_host_handoff || state == _network_session_state_host_reestablish) {
        abort_pending_join(join_nonce);
        result = true;
    }
    return result;
}

// @address 0x3e5858 ?leader_request_delegate_leadership@c_network_session@@QAA_NPBUs_transport_secure_address@@@Z
bool c_network_session::leader_request_delegate_leadership(const s_transport_secure_address *player)
{
    bool result = false;
    if (established()) {
        c_network_session_membership *membership = &m_session_membership;
        bool leader = false;
        if (membership->has_membership())
            leader = membership->m_local_peer_index == membership->m_shared_network_membership.leader_peer_index;
        if (leader) {
            long peer_index = membership->get_peer_from_secure_address(player);
            if (peer_index != -1 && peer_index != m_session_membership.m_shared_network_membership.leader_peer_index) {
                if ((this)->is_host()) {
                    membership->set_leader_peer_index(peer_index);
                    result = true;
                } else {
                    struct leadership_request_message {
                        s_transport_secure_identifier session_id;
                        s_transport_secure_address player;
                    } message;
                    memset(&message, 0, sizeof(message));
                    managed_session_get_id(m_managed_session_index, &message.session_id);
                    memcpy(&message.player, player, sizeof(message.player));
                    long channel = m_session_membership.get_observer_channel_index(m_session_membership.m_shared_network_membership.host_peer_index);
                    if (channel != -1)
                        m_observer->observer_channel_send_message(observer_owner(), channel, false, _network_message_delegate_leadership,
                            sizeof(message), &message);
                    result = true;
                }
            }
        }
    }
    return result;
}

// @address 0x3e5518 ?peer_complete_player_add@c_network_session@@QAAXJPBUs_player_identifier@@@Z
void c_network_session::peer_complete_player_add(long user_index, const s_player_identifier *player_identifier)
{
    if (memcmp(player_identifier, &m_local_user_player_add[user_index].player_identifier, sizeof(s_player_identifier)) == 0) {
        memset(&m_local_user_player_add[user_index], 0, sizeof(m_local_user_player_add[user_index]));
        m_local_user_player_add[user_index].request_time = 0;
    }
}

static __forceinline bool network_session7_join_allowed_by_privacy(const c_network_session *session)
{
    bool allowed = true;
    if ((*(c_network_session_parameters *)session->m_session_parameters).m_parameters.privacy_mode.get_allowed()) {
        const s_network_session_privacy_mode *privacy = (*(c_network_session_parameters *)session->m_session_parameters).m_parameters.privacy_mode.get();
        if (privacy->closed_mode != _network_session_closed_not_closed || privacy->is_closed_by_user)
            allowed = false;
    }
    return allowed;
}

static __forceinline bool network_session7_player_identifier_is_valid(const s_player_identifier *identifier)
{
    unsigned char invalid[8];
    int i;
    invalid[0] = 0;
    for (i = 1; i < 8; i++)
        invalid[i] = 0;
    return memcmp(invalid, identifier, sizeof(*identifier)) != 0;
}

// @address 0x3e5e30 ?join_accept@c_network_session@@QAAXPBUs_network_session_join_request@@PBUtransport_address@@@Z
void c_network_session::join_accept(const s_network_session_join_request *join_request, const transport_address *incoming_address)
{
    e_network_join_refuse_reason result = can_accept_join_request(join_request);
    long peer;
    for (peer = 0; !result && peer < join_request->joining_peer_count; peer++) {
        const s_network_session_join_request_peer *request_peer = &join_request->joining_peers[peer];
        c_network_session_membership *membership = &m_session_membership;
        long peer_index = membership->get_peer_from_secure_address(&request_peer->secure_address);
        if (peer_index != -1) {
            result = _network_join_refuse_reason_address_invalid;
            continue;
        }
        long i;
        for (i = 0; i < 16; i++) {
#ifdef HALO3_64BIT
            if (!membership->m_shared_network_membership.peer_valid_flags.test(i)) {
#else
            if ((((const unsigned long *)this)[(i >> 5) + 17] & (1 << (i & 31))) == 0) {
#endif
                peer_index = i;
                break;
            }
        }
        if (peer_index == -1) {
            result = _network_join_refuse_reason_session_full;
        } else {
            if (membership->add_peer(peer_index, _network_session_peer_state_reserved, request_peer->network_version_number, &request_peer->secure_address,
                    join_request->party_nonce, join_request->join_nonce))
#ifdef HALO3_64BIT
                m_observer->observer_channel_initiate_connection(observer_owner(), membership->get_observer_channel_index(peer_index));
#else
                m_observer->observer_channel_initiate_connection(observer_owner(), *(const long *)((const char *)this + (peer_index + 0x638) * 12));
#endif
            else
                result = _network_join_refuse_reason_too_many_observers;
            if (!result) {
                long user;
                for (user = 0; user < 4; user++) {
                    long requested_player_index = request_peer->user_player_indices[user];
                    if (requested_player_index != -1) {
                        long player_index = membership->find_or_add_player(peer_index, user,
                            &join_request->joining_players[requested_player_index].player_identifier,
                            join_request->joining_players[requested_player_index].player_xuid,
                            join_request->joining_players[requested_player_index].is_silver_or_gold_live,
                                join_request->joining_players[requested_player_index].is_online_enabled,
                                join_request->joining_players[requested_player_index].is_user_created_content_allowed,
                            join_request->joining_players[requested_player_index].is_friend_created_content_allowed, join_request->join_to_public_slots);
                        s_player_configuration configuration;
                        memset(&configuration, 0, sizeof(configuration));
                        configuration.client.xuid = join_request->joining_players[requested_player_index].player_xuid;
                        configuration.client.is_silver_or_gold_live = join_request->joining_players[requested_player_index].is_silver_or_gold_live;
                        configuration.client.is_online_enabled = join_request->joining_players[requested_player_index].is_online_enabled;
                        configuration.client.user_selected_team_index = -1;
                        configuration.client.is_user_created_content_allowed = join_request->joining_players[requested_player_index].is_user_created_content_allowed;
                        configuration.client.is_friend_created_content_allowed = join_request->joining_players[requested_player_index].is_friend_created_content_allowed;
                        configuration.client.global_statistics = join_request->joining_players[requested_player_index].player_global_statistics;
                        configuration.client.hopper_statistics = join_request->joining_players[requested_player_index].player_hopper_statistics;
                        configuration.host.team_index = -1;
                        configuration.host.assigned_team_index = -1;
                        multiplayer_game_hopper_build_calculated_stats(&configuration.client.global_statistics,
                            &configuration.client.hopper_statistics, &configuration.host.calculated_statistics);
                        memcpy(&membership->m_shared_network_membership.players[player_index].player_data, &configuration, sizeof(configuration));
                        membership->m_shared_network_membership.update_number = membership->m_shared_network_membership.update_number + 1;
                        membership->m_local_membership_update_number = membership->m_local_membership_update_number + 1;
                    }
                }
            }
        }
    }
    if (!result) {
        c_network_session_membership *membership = &m_session_membership;
        long peer_index = membership->get_peer_from_incoming_address(incoming_address);
        if (peer_index != -1) {
#ifdef HALO3_64BIT
            long channel = membership->get_observer_channel_index(peer_index);
#else
            long channel = *(const long *)((const char *)this + (peer_index + 0x638) * 12);
#endif
            if (channel != -1) {
                if (m_session_membership.m_shared_network_membership.peers[peer_index].peer_connection_state == _network_session_peer_state_reserved) {
                    membership->m_shared_network_membership.peers[peer_index].peer_connection_state = _network_session_peer_state_connected;
                    membership->m_shared_network_membership.update_number = membership->m_shared_network_membership.update_number + 1;
                    membership->m_local_membership_update_number = membership->m_local_membership_update_number + 1;
                }
                m_observer->observer_channel_initiate_connection(observer_owner(), channel);
            } else {
                result = _network_join_refuse_reason_too_many_observers;
            }
        } else {
            result = _network_join_refuse_reason_address_invalid;
        }
    }
    if (result) {
        acknowledge_join_request(incoming_address, result);
        abort_pending_join(join_request->join_nonce);
    }
}

// @address 0x3e80c0 ?can_accept_join_request@c_network_session@@QBA?AW4e_network_join_refuse_reason@@PBUs_network_session_join_request@@@Z
e_network_join_refuse_reason c_network_session::can_accept_join_request(const s_network_session_join_request *join_request) const
{
    int result = _network_join_refuse_reason_none;
    if (!(this)->is_host())
        result = _network_join_refuse_reason_session_not_joinable;
    if (result == _network_join_refuse_reason_none && !network_session7_join_allowed_by_privacy(this))
        result = _network_join_refuse_reason_session_privacy;
    if (result == _network_join_refuse_reason_none) {
        long peer_count = join_request->joining_peer_count;
        long player_count = 0;
        long peer;
        for (peer = 0; result == _network_join_refuse_reason_none && peer < join_request->joining_peer_count; peer++) {
            const s_network_session_join_request_peer *request_peer = &join_request->joining_peers[peer];
            long existing_peer = m_session_membership.get_peer_from_secure_address(&request_peer->secure_address);
            long peer_player_count = 0;
            long user;
            for (user = 0; result == _network_join_refuse_reason_none && user < 4; user++) {
                long player_index = request_peer->user_player_indices[user];
                if (player_index != -1) {
                    if (network_session7_player_identifier_is_valid(&join_request->joining_players[player_index].player_identifier)) {
                        player_count++;
                        peer_player_count++;
                        result = can_accept_player_join_request(&join_request->joining_players[player_index].player_identifier, existing_peer, user,
                            join_request->joining_players[player_index].player_xuid, join_request->joining_players[player_index].is_online_enabled,
                            join_request->joining_players[player_index].is_user_created_content_allowed, join_request->joining_players[player_index].is_friend_created_content_allowed, false);
                    }
                }
            }
            if (result == _network_join_refuse_reason_none) {
                if (peer_player_count > g_network_configuration.maximum_multiplayer_split_screen) {
                    result = _network_join_refuse_resason_no_split_screen_on_alpha;
                } else {
                    if (existing_peer != -1) {
                        peer_count--;
                        player_count -= m_session_membership.m_shared_network_membership.peers[existing_peer].player_count;
                    }
                    if (peer_player_count == 0)
                        result = _network_join_refuse_reason_player_count_zero;
                }
            }
        }
#if !defined(_XBOX) || defined(__clang__)
        if (result == _network_join_refuse_reason_none && session_is_full(peer_count, player_count)) {
            port_bots_make_room_for_join(const_cast<c_network_session *>(this), player_count);
            if (session_is_full(peer_count, player_count))
                result = _network_join_refuse_reason_session_full;
        }
#else
        if (result == 0 && session_is_full(peer_count, player_count))
            result = _network_join_refuse_reason_session_full;
#endif
#if !defined(_XBOX) || defined(__clang__)
        // Bot backfill control (Start Menu > Settings > Network > Bot Backfill):
        //   0 (normal): allow bot clusters right away
        //   1 (delay):  during the first 45s of gathering, keep 2 open slots (1 in <=4p playlists) for humans
        //   2 (off):    reject joins from detected >=3-peer same-IP bot clusters
        if (result == _network_join_refuse_reason_none && m_session_class == _network_session_class_xbox_live &&
            m_session_type == _network_session_type_group && m_session_parameters != 0 &&
            (*(const c_network_session_parameters *)m_session_parameters).m_parameters.session_mode.get() ==
                _network_session_mode_matchmaking_gathering) {
            unsigned long now_ms = network_time_get();
            for (long p = m_session_membership.get_first_peer(); p != -1; p = m_session_membership.get_next_peer(p)) {
                if (p != m_session_membership.local_peer_index())
                    record_peer_endpoint(&m_session_membership.get_peer(p)->secure_address, now_ms);
            }
            bool joining_bot_cluster = false;
            for (long j = 0; j < join_request->joining_peer_count; j++) {
                record_peer_endpoint(&join_request->joining_peers[j].secure_address, now_ms);
                unsigned long ip = extract_peer_ip(&join_request->joining_peers[j].secure_address);
                if (is_known_bot_cluster_ip(ip))
                    joining_bot_cluster = true;
            }
            if (joining_bot_cluster) {
                int backfill = port_config_bot_backfill();
                if (backfill == 2) {
                    result = _network_join_refuse_reason_session_full;
                } else if (backfill == 1) {
                    if (port_matchmaking_search_elapsed_ms() < k_port_backfill_delay_ms) {
                        long max_players = network_session_get_maximum_player_count(this);
                        long reserve = max_players > 4 ? 2 : 1;
                        long cur_players = m_session_membership.get_player_count();
                        if (cur_players + player_count > max_players - reserve)
                            result = _network_join_refuse_reason_session_full;
                    }
                }
            }
        }
#endif
    }
    return (e_network_join_refuse_reason)result;
}

// @address 0x3e6530 ?desire_channel_heartbeat@c_network_session@@UBA_NJ@Z
bool c_network_session::desire_channel_heartbeat(long observer_channel_index) const
{
    bool result = false;
    if (m_session_membership.has_membership()) {
        long peer_index = m_session_membership.get_peer_from_observer_channel(observer_channel_index);
        if (peer_index == m_session_membership.m_shared_network_membership.host_peer_index)
            result = 1;
        else if (m_session_membership.m_local_peer_index == m_session_membership.m_shared_network_membership.host_peer_index && peer_index != -1)
            result = 1;
    }
    return result;
}

void c_network_session::check_to_send_peer_join_request(void)
{
    if (m_session_membership.m_shared_network_membership.update_number != -1 || m_local_state_data.peer_joining.join_ping_from_host_timestamp != -1)
        return;
    if (m_observer->get_secure_connection_status(m_local_state_data.peer_joining.observer_channel_index) != _transport_secure_connection_established)
        return;
    long last_time = m_local_state_data.peer_joining.last_join_attempt_timestamp;
    long now;
    if (network_time_globals.time_locked)
        now = network_time_globals.time_locked_timestamp;
    else
        now = GetTickCount();
    if (now - last_time <= g_network_configuration.join_request_interval_msec)
        return;
    if (m_local_state_data.peer_joining.connect_not_join) {
        struct s_peer_join_request_message {
            unsigned short message_type;
            char pad02[2];
            s_transport_secure_identifier identifier;
            unsigned __int64 join_nonce;
        } message;
        memset(&message, 0, sizeof(message));
        message.message_type = 7;
        managed_session_get_id(m_managed_session_index, &message.identifier);
        message.join_nonce = m_local_state_data.peer_joining.join_nonce;
        m_message_gateway->send_message_directed(
            &m_local_state_data.peer_joining.join_usable_address, _network_message_peer_connect, sizeof(message), &message);
        ++m_local_state_data.peer_joining.join_attempt_count;
        m_local_state_data.peer_joining.last_join_attempt_timestamp = network_time_get();
        return;
    } else {
        struct s_peer_join_abort_message {
            unsigned short message_type;
            char pad02[2];
            long compatible_version;
            long unknown;
            s_transport_secure_identifier identifier;
            char pad14[4];
            s_network_session_join_request join_request;
        } message;
        memset(&message, 0, sizeof(message));
        message.message_type = 7;
        message.compatible_version = k_network_compatible_version;
        message.unknown = 12070; // current_network_version: TU2 is 12070 (11855 here was TU0 and made every TU2 host refuse the join)
        managed_session_get_id(m_managed_session_index, &message.identifier);
        message.join_request = m_local_state_data.peer_joining.join_request;
        m_message_gateway->send_message_directed(
            &m_local_state_data.peer_joining.join_usable_address, _network_message_join_request, sizeof(message), &message);
        ++m_local_state_data.peer_joining.join_attempt_count;
        m_local_state_data.peer_joining.last_join_attempt_timestamp = network_time_get();
        return;
    }
}

// @address 0x3e6c80 ?check_to_send_peer_reestablish@c_network_session@@AAA?AW4e_peer_reestablish_state@@W42@@Z
e_peer_reestablish_state c_network_session::check_to_send_peer_reestablish(e_peer_reestablish_state peer_reestablish_state)
{
    long managed_session_index = m_managed_session_index;
    unsigned short status;
    managed_session_get_status(&status, managed_session_index);
    switch (peer_reestablish_state) {
    case _peer_reestablish_state_creating_host_migration:
        if (network_session3_status_test(&status, _managed_session_host_migration_session_created_bit)) {
            managed_session_use_new_host(managed_session_index);
            if (m_session_class == _network_session_class_system_link) {
                c_network_session_membership *membership = &m_session_membership;
                c_network_observer *observer = m_observer;
                long channel_index = membership->m_local_peer_state[membership->m_shared_network_membership.host_peer_index].observer_channel_index;
                c_network_observer::s_channel_observer *channel = &observer->m_channel_observers[channel_index];
                unsigned char closed = channel->channel.m_channel_state <= _network_channel_state_closed;
                if (!closed) {
                    observer->discard_secure_connection(channel_index, false, _network_channel_reason_observer_reset_security);
                    channel->flags &= ~FLAG(c_network_observer::_observer_ever_connected_bit);
                }
                m_observer->observer_channel_initiate_connection((e_network_observer_owner)m_session_index, channel_index);
            }
            peer_reestablish_state = _peer_reestablish_state_opening_channels;
        }
        break;
    case _peer_reestablish_state_opening_channels:
        {
            c_network_session_membership *membership = &m_session_membership;
            c_network_observer *observer = m_observer;
            if (observer->m_channel_observers[
                    membership->m_local_peer_state[membership->m_shared_network_membership.host_peer_index].observer_channel_index].state == _observer_state_connected) {
                s_transport_secure_identifier message;
                long channel;
                memset(&message, 0, sizeof(message));
                managed_session_get_id(managed_session_index, &message);
                channel = m_session_membership.m_local_peer_state[m_session_membership.m_shared_network_membership.host_peer_index].observer_channel_index;
                if (channel != -1)
                    observer->observer_channel_send_message((e_network_observer_owner)m_session_index, channel, false,
                        _network_message_peer_reestablish, sizeof(message), &message);
                peer_reestablish_state = _peer_reestablish_state_waiting_for_membership_update;
            }
        }
        break;
    case _peer_reestablish_state_waiting_for_membership_update:
        if (m_session_membership.m_has_received_a_membership_update) {
            unsigned int i;
            unsigned char *flags;
            managed_session_commit_new_host(managed_session_index);
            flags = &m_observer->m_channel_observers[0].flags;
            for (i = 32; i != 0; i--) {
                *flags &= ~FLAG(c_network_observer::_observer_use_new_security_bit);
                flags += sizeof(c_network_observer::s_channel_observer);
            }
            peer_reestablish_state = _peer_reestablish_state_waiting_to_establish;
        }
        break;
    case _peer_reestablish_state_waiting_to_establish:
        if (m_session_membership.all_peers_established())
            peer_reestablish_state = _peer_reestablish_state_none;
        break;
    }
    return peer_reestablish_state;
}

// @address 0x3e7268 ?check_to_send_host_reestablish@c_network_session@@AAAXXZ
void c_network_session::check_to_send_host_reestablish(void)
{
    s_local_state_data_host_reestablish *local_state = &m_local_state_data.host_reestablish;
    bool send_to_all = false;
    int last_time;
    int now;
    long peer_index;
    if ((unsigned int)((1 << local_state->reestablish_original_host_peer_index) | local_state->reestablish_leaving_peer_flags | local_state->reestablish_acknowledged_peer_flags) == (unsigned
        int)m_session_membership.m_shared_network_membership.peer_valid_flags.m_storage[0]
        || (last_time = local_state->reestablish_timestamp, now = network_time_get(), now - last_time >= g_network_configuration.host_reestablish_maximum_send_to_original_host_delay_msec))
        send_to_all = true;
    for (peer_index = (&m_session_membership)->get_first_peer(); peer_index != -1;
        peer_index = (&m_session_membership)->get_next_peer(peer_index))
    {
        if ((peer_index != local_state->reestablish_original_host_peer_index || send_to_all) && (((unsigned int)local_state->reestablish_sent_peer_flags & (1 <<
            peer_index)) == 0)) {
            long channel = m_session_membership.get_observer_channel_index(peer_index);
            if (channel != -1) {
                if (m_observer->m_channel_observers[channel].state == _observer_state_connected) {
                    s_network_message_host_reestablish message;
                    long managed_session_index;
                    memset(&message, 0, sizeof(message));
                    managed_session_index = m_managed_session_index;
                    managed_session_get_id(managed_session_index, &message.session_id);
                    const s_online_managed_session *managed_session =
                        &online_session_manager_globals.managed_sessions[managed_session_index];
                    message.new_session = managed_session->host_migration_description;
                    message.secure_key_platform = managed_session->secure_key_platform;
                    if (m_session_membership.get_observer_channel_index(peer_index) != -1)
                        m_observer->observer_channel_send_message(observer_owner(), channel, false, _network_message_host_reestablish,
                            sizeof(message), &message);
                    local_state->reestablish_sent_peer_flags |= (1 << peer_index);
                }
            }
        }
    }
}

__forceinline void c_network_session::update_membership()
{
    s_network_message_membership_update message1;
    s_network_message_membership_update message2;
    unsigned long message1_peers = 0;
    unsigned long message2_peers = 0;
    for (long peer_index = (&m_session_membership)->get_first_peer(); peer_index != -1;
        peer_index = (&m_session_membership)->get_next_peer(peer_index))
    {
        long observer_channel = m_session_membership.m_local_peer_state[peer_index].observer_channel_index;
        long update_number = m_session_membership.m_local_peer_state[peer_index].membership_update_number;
        bool needs_update = observer_channel != -1;
        if (needs_update)
        {
            if (m_session_membership.m_shared_network_membership.peers[peer_index].peer_connection_state >= _network_session_peer_state_connected)
                needs_update = true;
            else
                needs_update = false;
        }
        else
            needs_update = !(!needs_update);
        needs_update = needs_update && m_session_membership.m_local_peer_state[peer_index].peer_needs_reestablishment == 0;
        needs_update = needs_update && m_observer->m_channel_observers[observer_channel].state == _observer_state_connected;
        needs_update = needs_update && update_number != m_session_membership.m_shared_network_membership.update_number;
        if (needs_update && m_observer->observer_channel_backlogged(observer_owner(), observer_channel, _network_message_membership_update)) {
            needs_update = false;
            m_observer->observer_channel_set_waiting_on_backlog(observer_channel, 26);
        }
        if (needs_update && m_local_state == _network_session_state_host_reestablish)
            needs_update = false;
        if (needs_update) {
            if (update_number != -1 && update_number == m_session_membership.m_transmitted_shared_network_membership.update_number)
                message1_peers |= 1 << peer_index;
            else
                message2_peers |= 1 << peer_index;
        }
    }
    if (message2_peers != 0)
        m_session_membership.build_membership_update((const s_network_session_shared_membership
            *)&m_session_membership.m_shared_network_membership.update_number, 0, &message2);
    if (message1_peers != 0)
        m_session_membership.build_membership_update((const s_network_session_shared_membership *)&m_session_membership.m_shared_network_membership.update_number,
            (const s_network_session_shared_membership *)&m_session_membership.m_transmitted_shared_network_membership.update_number, &message1);
    for (long peer_index = (&m_session_membership)->get_first_peer(); peer_index != -1;
        peer_index = (&m_session_membership)->get_next_peer(peer_index))
    {
        unsigned long peer_bit = 1 << peer_index;
        long observer_channel = m_session_membership.m_local_peer_state[peer_index].observer_channel_index;
        s_network_message_membership_update *message;
        if (peer_bit & message1_peers)
            message = &message1;
        else if (peer_bit & message2_peers)
            message = &message2;
        else
            continue;
        if (m_observer->m_channel_observers[observer_channel].state == _observer_state_connected) {
            if (m_observer->observer_channel_backlogged(observer_owner(), observer_channel, _network_message_membership_update)) {
                m_observer->observer_channel_set_waiting_on_backlog(observer_channel, 26);
            }
            else {
                m_session_membership.set_membership_update_number(peer_index, m_session_membership.m_shared_network_membership.update_number);
                if (observer_channel != -1)
                    m_observer->observer_channel_send_message(observer_owner(), observer_channel, false, _network_message_membership_update,
                        sizeof(*message), message);
            }
        }
    }
    c_network_session_membership *membership = &m_session_membership;
    if (message2_peers != 0 || message1_peers != 0) {
        memcpy(&membership->m_transmitted_shared_network_membership.update_number, &membership->m_shared_network_membership.update_number,
            sizeof(s_network_session_shared_membership));
        membership->m_baseline_checksum = fast_checksum(-1, (const s_network_session_shared_membership
            *)&membership->m_transmitted_shared_network_membership.update_number);
    }
}

// @address 0x3e7418 network_session_check_to_send_membership_update
extern "C" void network_session_check_to_send_membership_update(c_network_session *session)
{
    session->update_membership();
}

// @address 0x3e7988 ?handle_disconnection@c_network_session@@AAAXXZ
void c_network_session::handle_disconnection()
{
    if (!leaving_session()) {
        bool is_established = ((unsigned long)m_local_state >= _network_session_state_peer_established && (unsigned long)m_local_state < _network_session_state_election);
        if (is_established && !is_host() && m_session_membership.has_membership() && m_session_membership.m_shared_network_membership.peer_count > 1
            && m_session_membership.m_shared_network_membership.peers[m_session_membership.m_local_peer_index].peer_connection_state == _network_session_peer_state_established) {
            c_network_session_membership *membership = &m_session_membership;
            c_network_observer *observer = m_observer;
            long channel_index = membership->m_local_peer_state[membership->m_shared_network_membership.host_peer_index].observer_channel_index;
#if !defined(_XBOX) || defined(__clang__)
            if (channel_index == -1) {
                change_local_state_election();
                return;
            }
#endif
            c_network_observer::s_channel_observer *channel_observer = &observer->m_channel_observers[channel_index];
            unsigned char closed = channel_observer->channel.m_channel_state <= _network_channel_state_closed;
            if (!closed)
                channel_observer->channel.close(_network_channel_reason_observer_reset);
            change_local_state_election();
            return;
        }
    }
    disconnect();
}

// @address 0x3e5580 ?peer_request_player_desired_properties_update@c_network_session@@QAA_NJJW4e_controller_index@@PBUs_player_configuration_from_client@@K@Z
bool c_network_session::peer_request_player_desired_properties_update(long user_index, long player_update_number, e_controller_index controller_index,
    const s_player_configuration_from_client *player_data_from_client, unsigned long player_voice_settings)
{
    bool result = false;
    if (established()) {
        if ((this)->is_host()) {
            c_network_session_membership *membership = &m_session_membership;
            long player_index = membership->m_shared_network_membership.peers[membership->m_local_peer_index].user_player_indices[user_index];
            if (player_index != -1) {
                membership->set_player_properties(player_index, player_update_number, controller_index, player_data_from_client, player_voice_settings);
                result = true;
            }
        } else {
            s_network_message_player_properties message;
            memset(&message, 0, sizeof(message));
            managed_session_get_id(m_managed_session_index, &message.session_id);
            message.user_index = user_index;
            message.player_update_number = player_update_number;
            message.controller_index = controller_index;
            message.player_voice_settings = player_voice_settings;
            message.player_data_from_client = *player_data_from_client;
            long channel = m_session_membership.m_local_peer_state[m_session_membership.m_shared_network_membership.host_peer_index].observer_channel_index;
            if (channel != -1)
                m_observer->observer_channel_send_message(observer_owner(), channel, false, _network_message_player_properties, sizeof(message), &message);
            result = true;
        }
    }
    return result;
}

static __forceinline bool network_session_status_test(unsigned short flags, long bit)
{
    bool result = (flags >> bit) & 1;
    return result;
}

static __forceinline void network_session_status_set(unsigned short &flags, long bit, bool enable)
{
    if (enable)
        flags |= (1 << bit);
    else
        flags &= ~(1 << bit);
}

static __forceinline void network_session_managed_flag_set(unsigned long &flags, long bit, bool value)
{
    if (value)
        flags |= (1 << bit);
    else
        flags &= ~(1 << bit);
}

static __forceinline void network_session_managed_session_reset_players_add_status(long index)
{
    s_online_managed_session *session = &online_session_manager_globals.managed_sessions[index];
    network_session_managed_flag_set(session->flags, _online_managed_session_players_add_succeeded_bit, false);
    network_session_managed_flag_set(session->flags, _online_managed_session_players_add_failed_bit, false);
}

static __forceinline bool network_session_player_identifier_is_valid(const s_player_identifier *identifier)
{
    s_player_identifier zero_identifier = { 0 };
    return memcmp(&zero_identifier, identifier, sizeof(s_player_identifier)) != 0;
}


void c_network_session::process_pending_joins()
{
    c_network_session_membership *membership = &m_session_membership;
    unsigned short session_flags;
    managed_session_get_status(&session_flags, m_managed_session_index);

    if (network_session_status_test(session_flags, _managed_session_players_add_succeeded_bit) || network_session_status_test(session_flags, _managed_session_players_add_failed_bit))
    {
        network_session_managed_session_reset_players_add_status(m_managed_session_index);
        if (network_session_player_identifier_is_valid(&m_player_we_are_adding.player_identifier))
        {
            e_network_join_refuse_reason refuse_reason = _network_join_refuse_reason_player_add_failed;
            if (network_session_status_test(session_flags, _managed_session_players_add_succeeded_bit))
            {
                refuse_reason = can_accept_player_join_request(
                    &m_player_we_are_adding.player_identifier,
                    m_player_we_are_adding.peer_index,
                    m_player_we_are_adding.user_index,
                    m_player_we_are_adding.xuid,
                    m_player_we_are_adding.is_online_enabled,
                    m_player_we_are_adding.is_user_created_content_allowed,
                    m_player_we_are_adding.is_friend_created_content_allowed,
                    true);
                if (refuse_reason == _network_join_refuse_reason_none &&
                    !membership->is_player_in_player_add_queue(&m_player_we_are_adding.player_identifier))
                    refuse_reason = _network_join_refuse_reason_player_add_failed;
                if (refuse_reason == _network_join_refuse_reason_none)
                    membership->commit_player_from_player_add_queue(&m_player_we_are_adding.player_identifier);
                else
                    managed_session_remove_players(m_managed_session_index, (const unsigned __int64 *)&m_player_we_are_adding.player_identifier, 1);
            }
            network_session_finalize_single_player_add(this, refuse_reason);
        }
        else
        {
            long peer_index;
            for (peer_index = (membership)->get_first_peer(); peer_index != -1;
                peer_index = (membership)->get_next_peer(peer_index))
            {
                if (membership->get_peer_connection_state(peer_index) == _network_session_peer_state_joining)
                    break;
            }
            if (peer_index != -1)
            {
                unsigned __int64 join_nonce = membership->get_join_nonce(peer_index);
                if (network_session_status_test(session_flags, _managed_session_players_add_succeeded_bit))
                {
                    for (; peer_index != -1; peer_index = (membership)->get_next_peer(peer_index))
                    {
                        if (membership->get_peer_connection_state(peer_index) == _network_session_peer_state_joining && join_nonce == membership->get_join_nonce(peer_index))
                        {
                            if (peer_index == membership->host_peer_index())
                                membership->set_peer_connection_state(peer_index, _network_session_peer_state_waiting);
                            else
                                membership->set_peer_connection_state(peer_index, _network_session_peer_state_joined);
                        }
                    }
                }
                else if (join_nonce == m_host_join_nonce && !managed_session_is_master_session(m_managed_session_index))
                {
                    session_flags = 0;
                    disconnect();
                }
                else if (join_nonce == m_host_join_nonce)
                {
                    for (long kick_peer_index = (membership)->get_first_peer();
                        kick_peer_index != -1;
                        kick_peer_index = (membership)->get_next_peer(kick_peer_index))
                    {
                        if (kick_peer_index != membership->host_peer_index())
                            boot_peer(kick_peer_index, _network_session_boot_for_join);
                        else
                            membership->set_peer_connection_state(kick_peer_index, _network_session_peer_state_connected);
                    }
                    managed_session_reset_session(m_managed_session_index, true);
                }
                else
                {
                    abort_pending_join(join_nonce);
                }
            }
        }
    }

    if (!disconnected())
    {
        unsigned long peer_waiting_mask = 0;
        for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
            peer_index = (membership)->get_next_peer(peer_index))
        {
            long connection_state = membership->get_peer_connection_state(peer_index);
            if (connection_state == _network_session_peer_state_waiting)
                peer_waiting_mask |= (1 << peer_index);
            else if (connection_state == _network_session_peer_state_connected && !network_session_status_test(session_flags, _managed_session_players_add_in_progress_bit))
                peer_waiting_mask |= (1 << peer_index);
        }

        long peer_index;
        unsigned long peer_bit;
        for (peer_index = 0, peer_bit = 1; peer_waiting_mask != 0; peer_index++, peer_bit <<= 1)
        {
            if (peer_waiting_mask & peer_bit)
            {
                bool can_advance = true;
                long connection_state = membership->get_peer_connection_state(peer_index);
                unsigned __int64 join_nonce = membership->get_join_nonce(peer_index);
                peer_waiting_mask &= ~peer_bit;
                for (long check_peer_index = (membership)->get_first_peer();
                    check_peer_index != -1;
                    check_peer_index = (membership)->get_next_peer(check_peer_index))
                {
                    if (membership->get_join_nonce(check_peer_index) == join_nonce)
                    {
                        peer_waiting_mask &= ~(1 << check_peer_index);
                        if (membership->get_peer_connection_state(check_peer_index) != connection_state)
                            can_advance = false;
                    }
                }
                if (can_advance)
                {
                    if (connection_state == _network_session_peer_state_connected)
                    {
                        add_pending_join_to_session(join_nonce);
                        network_session_status_set(session_flags, _managed_session_players_add_in_progress_bit, true);
                    }
                    else
                    {
                        for (long advance_peer_index = peer_index; advance_peer_index != -1;
                            advance_peer_index = (membership)->get_next_peer(advance_peer_index))
                        {
                            if (membership->get_join_nonce(advance_peer_index) == join_nonce)
                                membership->set_peer_connection_state(advance_peer_index, _network_session_peer_state_established);
                        }
                        m_time_of_last_speculative_host_migration_check = network_time_get();
                    }
                    break;
                }
            }
        }
    }

    if (!disconnected() && !network_session_status_test(session_flags, _managed_session_players_add_in_progress_bit))
    {
        const s_player_add_queue_entry *add_entry = membership->get_first_player_from_player_add_queue();
        bool player_occupies_public_slot = true;
        if (add_entry != 0)
        {
            m_player_we_are_adding.player_identifier = add_entry->player_identifier;
            m_player_we_are_adding.peer_index = add_entry->peer_index;
            m_player_we_are_adding.user_index = add_entry->peer_user_index;
            m_player_we_are_adding.xuid = add_entry->player_data_from_client.xuid;
            m_player_we_are_adding.is_online_enabled = add_entry->player_data_from_client.is_online_enabled;
            m_player_we_are_adding.is_user_created_content_allowed = add_entry->player_data_from_client.is_user_created_content_allowed;
            m_player_we_are_adding.is_friend_created_content_allowed = add_entry->player_data_from_client.is_friend_created_content_allowed;
            e_network_join_refuse_reason refuse_reason = can_accept_player_join_request(
                &m_player_we_are_adding.player_identifier,
                m_player_we_are_adding.peer_index,
                m_player_we_are_adding.user_index,
                m_player_we_are_adding.xuid,
                m_player_we_are_adding.is_online_enabled,
                m_player_we_are_adding.is_user_created_content_allowed,
                m_player_we_are_adding.is_friend_created_content_allowed,
                true);
            if (refuse_reason != _network_join_refuse_reason_none)
                network_session_finalize_single_player_add(this, refuse_reason);
            else
                managed_session_add_players(m_managed_session_index, &add_entry->player_data_from_client.xuid, &m_player_we_are_adding.is_online_enabled,
                    &player_occupies_public_slot, 1);
        }
    }

    if (!disconnected() && !membership_is_locked())
    {
        unsigned long timeout = (session_type() == _network_session_type_squad)
            ? g_network_configuration.join_remote_squad_player_reservation_timeout_msec
            : g_network_configuration.join_timeout_msec;
        for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
            peer_index = (membership)->get_next_peer(peer_index))
        {
            unsigned __int64 join_nonce = membership->get_join_nonce(peer_index);
            unsigned long creation_timestamp = membership->get_creation_timestamp(peer_index);
            if ((join_nonce != m_host_join_nonce
                    && membership->get_peer_connection_state(peer_index) < _network_session_peer_state_established
                    && timeout != (unsigned long)-1
                    && network_time_since_inline(creation_timestamp) >= timeout)
                || (join_nonce != m_host_join_nonce
                    && membership->get_peer_connection_state(peer_index) == _network_session_peer_state_disconnected))
            {
                abort_pending_join(join_nonce);
            }
        }
    }
}

extern "C" {


}

__forceinline void c_network_session_membership::idle()
{
    commit_players();
    if (is_host())
    {
        for (long player_index = get_first_player(); player_index != -1; player_index = get_next_player(player_index))
            update_player_configuration_from_host(player_index);
    }
}

__forceinline void c_network_session::idle_peer_join_abort()
{
    long elapsed = network_time_since_inline(m_local_state_data.peer_join_abort.join_abort_initiated_timestamp);
    if (elapsed > g_network_configuration.join_abort_timeout_msec)
        disconnect();
    else
        check_to_send_peer_join_abort();
}

__forceinline void c_network_session::idle_peer_established()
{
    if (m_local_state_data.peer_leaving.peer_reestablishment_state != _peer_reestablish_state_none)
        m_local_state_data.peer_leaving.peer_reestablishment_state = check_to_send_peer_reestablish(m_local_state_data.peer_leaving.peer_reestablishment_state);
}

__forceinline void c_network_session::idle_peer_leaving()
{
    if (m_local_state_data.peer_leaving.peer_reestablishment_state != _peer_reestablish_state_none)
    {
        m_local_state_data.peer_leaving.peer_reestablishment_state = check_to_send_peer_reestablish(m_local_state_data.peer_leaving.peer_reestablishment_state);
        if (m_local_state_data.peer_leaving.peer_reestablishment_state == _peer_reestablish_state_none)
            m_local_state_data.peer_leaving.leave_initiated_timestamp = network_time_get();
    }
    if (m_local_state_data.peer_leaving.peer_reestablishment_state == _peer_reestablish_state_none)
    {
        long elapsed = network_time_since_inline(m_local_state_data.peer_leaving.leave_initiated_timestamp);
        if (elapsed > g_network_configuration.leave_timeout_msec)
            disconnect();
        else
            check_to_send_peer_leave_request();
    }
}

__forceinline void c_network_session::idle()
{
    if (!disconnected())
    {
        m_session_membership.idle();

        if (established() && m_session_membership.all_peers_established() && m_disconnection_policy == _network_session_disconnection_allow_waiting_for_establishment)
            m_disconnection_policy = _network_session_disconnection_reestablishes_as_host;

        switch (current_local_state())
        {
        case _network_session_state_peer_creating:
            idle_peer_creating();
            break;
        case _network_session_state_peer_joining:
            idle_peer_joining();
            break;
        case _network_session_state_peer_join_abort:
            idle_peer_join_abort();
            break;
        case _network_session_state_peer_established:
            idle_peer_established();
            break;
        case _network_session_state_peer_leaving:
            idle_peer_leaving();
            break;
        case _network_session_state_host_disband:
            disconnect();
            break;
        case _network_session_state_host_handoff:
            idle_host_handoff();
            break;
        case _network_session_state_host_reestablish:
            idle_host_reestablish();
            break;
        case _network_session_state_election:
            idle_election();
            break;
        }

        if (is_host() && !membership_is_locked())
            process_pending_joins();

        if (is_host())
        {
            if (!membership_is_locked())
            {
                for (long peer_index = m_session_membership.get_first_peer(); peer_index != -1; peer_index = m_session_membership.get_next_peer(peer_index))
                {
                    long observer_channel_index = m_session_membership.get_observer_channel_index(peer_index);
                    if (observer_channel_index != -1 && m_observer->observer_channel_dead(observer_owner(), observer_channel_index))
                    {
                        bool disband = true;
                        long host_badness = m_session_membership.get_host_peer()->properties.host_badness_rating +
                            g_network_configuration.bandwidth.host_preference_connectivity_rankings_spread;
                        if (g_network_configuration.allow_third_party_host_elections != 0
#if !defined(_XBOX) || defined(__clang__)
                            && !port_session_has_virtual_bots(this) // (hosting stays with the bots; the peer goes)
#endif
                            && !network_life_cycle_in_matchmaking() // TU2: no host migration on channel death in matchmaking
                            && !network_owner_entry_is_pending(&m_session_membership, peer_index)
                            && m_session_membership.get_peer(peer_index)->peer_connection_state == _network_session_peer_state_established
                            && host_badness >= m_session_membership.get_peer(peer_index)->properties.client_badness_rating)
                        {
                            do
                            {
                                long game_mode = -1;
                                if ((*(c_network_session_parameters *)m_session_parameters).m_parameters.ui_game_mode.get_allowed())
                                    game_mode = *(*(c_network_session_parameters *)m_session_parameters).m_parameters.ui_game_mode.get();
                                e_bandwidth_configuration_host_preference host_preference;
                                if (session_type() == _network_session_type_group)
                                    host_preference = _host_preference_matchmaking;
                                else if (game_in_progress() && game_globals->options.game_mode == _game_mode_ui_shell)
                                    host_preference = _host_preference_lobby;
                                else
                                {
                                    if (game_mode == _gui_game_setup_mode_campaign || game_mode == _gui_game_setup_mode_theater)
                                        break;
                                    host_preference = _host_preference_custom_game;
                                }
                                s_network_session_find_host result = find_good_peer_to_be_host(
                                    host_preference, false, false, false, -1, 1 << peer_index, 1 << peer_index, true);
                                long host_peer_index = result.selected_host;
                                if (host_peer_index != -1 && host_peer_index != m_session_membership.m_shared_network_membership.host_peer_index)
                                {
                                    host_delegate_host(host_peer_index, false, false);
                                    disband = false;
                                }
                            } while (0);
                        }
                        if (disband)
                            disband_peer(peer_index);
                    }
                }

                if (established() && session_type() == _network_session_type_squad)
                {
                    long public_slot_count = 0;
                    long private_slot_count = 0;
                    bool friends_only = false;
                    long maximum_player_count = 0;
                    if ((*(c_network_session_parameters *)m_session_parameters).m_parameters.session_size.get_allowed())
                    {
                        maximum_player_count = network_session_get_maximum_player_count(this);
                        if (maximum_player_count < 0)
                            maximum_player_count = 0;
                    }
                    if ((*(c_network_session_parameters *)m_session_parameters).m_parameters.privacy_mode.get_allowed())
                    {
                        const s_network_session_privacy_mode *privacy = (*(c_network_session_parameters *)m_session_parameters).m_parameters.privacy_mode.get();
                        if (privacy->closed_mode == _network_session_closed_not_closed && !privacy->is_closed_by_user)
                        {
                            switch (privacy->privacy_mode)
                            {
                            case _network_session_privacy_friends_only:
                                friends_only = true;
                            case _network_session_privacy_open:
                                private_slot_count = maximum_player_count;
                                public_slot_count = 0;
                                break;
                            case _network_session_privacy_invitation_only:
                                private_slot_count = 0;
                                public_slot_count = maximum_player_count;
                                break;
                            }
                        }
                    }
                    if (m_session_membership.m_shared_network_membership.private_slot_count != public_slot_count
                        || m_session_membership.m_shared_network_membership.public_slot_count != private_slot_count
                        || m_session_membership.m_shared_network_membership.friends_only != friends_only)
                        m_session_membership.set_slot_counts(public_slot_count, private_slot_count, friends_only);
                }
            }
        }
        else if (established())
        {
            long observer_channel_index = m_session_membership.get_host_observer_channel_index();
            if (
#if !defined(_XBOX) || defined(__clang__)
                observer_channel_index == -1 ||
#endif
                m_observer->observer_channel_dead(observer_owner(), observer_channel_index))
                handle_disconnection();
        }

        if (established() && !is_host())
            check_to_send_time_synchronization();

        idle_observer_state();

        if (is_host())
            network_session_check_to_send_membership_update(this);

        (*(c_network_session_parameters *)m_session_parameters).update();

#if !defined(_XBOX) || defined(__clang__)
        port_bots_session_idle(this);
        port_playlist_session_idle(this); // lobby playlists (port/sdk/online/playlists.cpp)
        // Learn bot gamertags from bot servers in any online session (twice a second at most).
        // One timer per session type: the squad session idles first each frame and must not starve the group's.
        if (m_session_class == _network_session_class_xbox_live && established() && m_session_type >= 0 &&
            m_session_type < 4) {
            static unsigned long s_last_learn_ms[4] = { 0, 0, 0, 0 };
            unsigned long now_ms = network_time_get();
            if (now_ms - s_last_learn_ms[m_session_type] >= 500) {
                s_last_learn_ms[m_session_type] = now_ms;
                learn_bots_from_membership(&m_session_membership);
            }
        }
        // Enforce Humans Only (bot_backfill = off) for any initial bots
        // that slipped in before the 3rd distinct MAC on their IP triggered cluster detection.
        if (m_session_class == _network_session_class_xbox_live && m_session_type == _network_session_type_group) {
            long cur_mode = (*(c_network_session_parameters *)m_session_parameters).m_parameters.session_mode.get();
            if (is_host() && cur_mode == _network_session_mode_matchmaking_gathering) {
                unsigned long now_ms = network_time_get();
                for (long p = m_session_membership.get_first_peer(); p != -1; p = m_session_membership.get_next_peer(p)) {
                    if (p != m_session_membership.local_peer_index() &&
                        !port_is_virtual_bot_address(&m_session_membership.get_peer(p)->secure_address))
                        record_peer_endpoint(&m_session_membership.get_peer(p)->secure_address, now_ms);
                }
                if (port_config_bot_backfill() == 2) {
                    for (long p = m_session_membership.get_first_peer(); p != -1;) {
                        long next_p = m_session_membership.get_next_peer(p);
                        if (p != m_session_membership.local_peer_index() &&
                            (is_known_bot_cluster_ip(extract_peer_ip(&m_session_membership.get_peer(p)->secure_address)) ||
                             peer_has_known_bot(&m_session_membership, p))) {
                            boot_peer(p, _network_session_boot_for_join);
                        }
                        p = next_p;
                    }
                }
            }
        }
#endif

#if !defined(_XBOX) || defined(__clang__)
        {
            static int s_net_log = -1;
            static unsigned long s_last_stat_time[4] = { 0, 0, 0, 0 };
            if (s_net_log < 0)
            {
                const char *v = getenv("HALO3_NET_LOG");
                s_net_log = (v != 0 && v[0] != 0 && v[0] != '0') ? 1 : 0;
            }
            if (s_net_log && established() && m_session_type >= 0 && m_session_type < 4)
            {
                unsigned long now = network_time_get();
                if (now - s_last_stat_time[m_session_type] >= 3000)
                {
                    s_last_stat_time[m_session_type] = now;
                    char line[384];
                    // Who is in the session (on change): names, public IPs, and whether a peer shares its IP with
                    // 2+ others (the SlopBox bot box). Tells a human-hosted lobby from an all-bot one in the log.
                    {
                        static unsigned long s_roster_signature[4] = { 0, 0, 0, 0 };
                        unsigned long peer_ip[16];
                        char peer_name[16][16];
                        char player_name[16][16];
                        unsigned __int64 player_xuid[16];
                        unsigned long signature = (unsigned long)m_session_membership.host_peer_index() * 2654435761ul;
                        for (long p = 0; p < 16; p++)
                        {
                            peer_ip[p] = 0;
                            peer_name[p][0] = 0;
                            player_name[p][0] = 0;
                            player_xuid[p] = 0;
                        }
                        for (long p = m_session_membership.get_first_peer(); p != -1 && p < 16; p = m_session_membership.get_next_peer(p))
                        {
                            const s_network_session_peer *peer = m_session_membership.get_peer(p);
                            peer_ip[p] = extract_peer_ip(&peer->secure_address);
                            int ni = 0;
                            for (; ni < 15 && peer->properties.peer_name[ni] != 0; ni++)
                                peer_name[p][ni] = (peer->properties.peer_name[ni] >= 32 && peer->properties.peer_name[ni] < 127) ? (char)peer->properties.peer_name[ni] : '?';
                            peer_name[p][ni] = 0;
                            for (long ui = 0; ui < 4 && player_name[p][0] == 0; ui++)
                            {
                                const s_network_session_player *pl = m_session_membership.get_player_from_peer(p, ui);
                                if (!pl)
                                    continue;
                                const wchar_t *gt = pl->player_data.client.desired_name;
                                int gi = 0;
                                for (; gi < 15 && gt[gi] != 0; gi++)
                                    player_name[p][gi] = (gt[gi] >= 32 && gt[gi] < 127) ? (char)gt[gi] : '?';
                                player_name[p][gi] = 0;
                                player_xuid[p] = pl->player_data.client.xuid;
                            }
                            for (int c = 0; player_name[p][c] != 0; c++)
                                signature = signature * 131ul + (unsigned char)player_name[p][c];
                            signature = signature * 31ul + (unsigned long)(p + 1) * 7919ul + peer_ip[p];
                            for (int c = 0; peer_name[p][c] != 0; c++)
                                signature = signature * 131ul + (unsigned char)peer_name[p][c];
                        }
                        if (signature != s_roster_signature[m_session_type])
                        {
                            s_roster_signature[m_session_type] = signature;
                            long humans = 0, bots = 0;
                            for (long p = 0; p < 16; p++)
                            {
                                if (peer_ip[p] == 0 && peer_name[p][0] == 0)
                                    continue;
                                long same_ip = 0;
                                for (long q = 0; q < 16; q++)
                                    if (peer_ip[p] != 0 && peer_ip[q] == peer_ip[p])
                                        same_ip++;
                                bool bot_like = same_ip >= 3 || is_known_bot_cluster_ip(peer_ip[p]) ||
                                    peer_has_known_bot(&m_session_membership, p);
                                if (bot_like)
                                    bots++;
                                else
                                    humans++;
                                csnzprintf(line, sizeof(line),
                                    "net-roster: type=%d peer=%ld%s%s name=\"%s\" player=\"%s\" xuid=%016llx ip=%lu.%lu.%lu.%lu:%u %s%s\n",
                                    (int)m_session_type, p, p == m_session_membership.local_peer_index() ? "[L]" : "",
                                    p == m_session_membership.host_peer_index() ? "[H]" : "", peer_name[p],
                                    player_name[p], (unsigned long long)player_xuid[p],
                                    peer_ip[p] >> 24, (peer_ip[p] >> 16) & 0xff, (peer_ip[p] >> 8) & 0xff, peer_ip[p] & 0xff,
                                    (unsigned)extract_peer_port(&m_session_membership.get_peer(p)->secure_address),
                                    bot_like ? "bot-cluster" : "human?",
                                    peer_has_known_bot(&m_session_membership, p) ? " known-bot" : "");
                                line[sizeof(line) - 1] = 0;
                                port_write_error(line);
                            }
                            csnzprintf(line, sizeof(line), "net-roster: type=%d total=%ld likely_humans=%ld bot_cluster=%ld\n",
                                (int)m_session_type, humans + bots, humans, bots);
                            line[sizeof(line) - 1] = 0;
                            port_write_error(line);
                        }
                    }
                    long mode = (*(c_network_session_parameters *)m_session_parameters).m_parameters.session_mode.get();
                    long host_ch = m_session_membership.get_host_observer_channel_index();
                    long hrtt = -1, hloss = -1, hbw = -1;
                    if (host_ch >= 0 && host_ch < 32 && m_observer)
                    {
                        hrtt = m_observer->m_channel_observers[host_ch].average_rtt_msec;
                        hloss = m_observer->m_channel_observers[host_ch].stream.average_lost_packet_rate;
                        hbw = m_observer->m_channel_observers[host_ch].stream.current_bandwidth_bps;
                    }
                    csnzprintf(line, sizeof(line),
                        "net-stat: type=%d state=%d mode=%ld is_host=%d local=%ld host=%ld peers=%ld bw=%ld cap=%ld host_rtt=%ldms host_loss=%ld%% host_stream=%ld\n",
                        (int)m_session_type, (int)m_local_state, mode, is_host() ? 1 : 0,
                        m_session_membership.local_peer_index(), m_session_membership.host_peer_index(),
                        m_session_membership.get_peer_count(),
                        m_observer ? m_observer->m_bandwidth_estimated_bps : -1L,
                        m_observer ? m_observer->m_allocated_upstream_bandwidth : -1L,
                        hrtt, hloss, hbw);
                    line[sizeof(line) - 1] = 0;
                    port_write_error(line);
                    if (is_host() && m_observer && m_session_type == _network_session_type_group)
                    {
                        for (long p = m_session_membership.get_first_peer(); p != -1; p = m_session_membership.get_next_peer(p))
                        {
                            if (p == m_session_membership.local_peer_index())
                                continue;
                            long ch = m_session_membership.m_local_peer_state[p].observer_channel_index;
                            if (ch >= 0 && ch < 32)
                            {
                                csnzprintf(line, sizeof(line),
                                    "net-stat:   remote peer=%ld rtt=%ldms loss=%ld%% stream=%ld max=%ld\n",
                                    p, m_observer->m_channel_observers[ch].average_rtt_msec,
                                    m_observer->m_channel_observers[ch].stream.average_lost_packet_rate,
                                    m_observer->m_channel_observers[ch].stream.current_bandwidth_bps,
                                    m_observer->m_channel_observers[ch].stream.maximum_bandwidth_bps);
                                line[sizeof(line) - 1] = 0;
                                port_write_error(line);
                            }
                        }
                    }
                }
            }
        }
#endif

        if (simulation_is_initialized())
        {
            c_simulation_world *world = simulation_get_world();
            if (world && world->m_world_type != _simulation_world_type_none && !simulation_world_all_client_views_active(world))
                m_time_of_last_speculative_host_migration_check = network_time_get();
        }

        bool migrate = host_established() && m_enable_speculative_host_migration && m_session_class == _network_session_class_xbox_live;
        if (migrate)
        {
            migrate = false;
            if (!network_join_is_any_join_in_progress_or_join_queue_active())
                migrate = true;
        }

        if (migrate)
        {
            bool find_host = false;
            long excluded_peer_mask = m_speculative_host_migration_disallow_mask;
            long migration_interval;
            e_bandwidth_configuration_host_preference host_preference;
            if (session_type() == _network_session_type_group)
            {
                migration_interval = g_network_configuration.bandwidth.host_speculative_migration_check_interval_matchmaking_msec;
                host_preference = _host_preference_matchmaking;
            }
            else if (game_in_progress() && game_globals->options.game_mode == _game_mode_ui_shell)
            {
                migration_interval = g_network_configuration.bandwidth.host_speculative_migration_check_interval_msec;
                host_preference = _host_preference_lobby;
            }
            else
            {
                migration_interval = g_network_configuration.bandwidth.host_speculative_migration_check_interval_custom_msec;
                host_preference = _host_preference_custom_game;
            }

            if (migration_interval != 0
                && network_time_since_inline(m_time_of_last_speculative_host_migration) > g_network_configuration.bandwidth.host_speculative_migration_remigrate_interval_msec
                && network_time_since_inline(m_time_of_last_speculative_host_migration_check) > migration_interval)
                find_host = true;
#if !defined(_XBOX) || defined(__clang__)
            if (find_host && port_session_has_virtual_bots(this))
                find_host = false; // (hosting stays with the bots)
#endif

            if (find_host)
            {
                s_network_session_find_host result = find_good_peer_to_be_host(host_preference, true, false, false, -1, excluded_peer_mask, 0, true);
                long host_peer_index = result.selected_host;
                if (host_peer_index != -1 && host_peer_index != m_session_membership.m_local_peer_index)
                {
                    m_time_of_last_speculative_host_migration = network_time_get();
                    m_speculative_host_migration_disallow_mask |= 1 << host_peer_index;
                    host_delegate_host(host_peer_index, false, false);
                }
                else
                {
                    m_time_of_last_speculative_host_migration_check = network_time_get();
                }
            }
        }
    }
}

// @address 0x132e58 network_session_idle
extern "C" void network_session_idle(c_network_session *session)
{
    session->idle();
}
