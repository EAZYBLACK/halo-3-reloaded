#include "game/campaign_bots_hooks.h"
// networkinglibxbox/network_session_membership.obj: from the records 0x3c95c8 0x3c96c8 0x3c9730 0x3c9868 0x3c9928 0x3c99d8 0x3c9c08 0x3c9c78 0x3c9d48 0x3c9e28 0x3c9ec8 0x3c9f90 0x3c9fe0 0x3ca038 0x3ca0e0 0x3ca298 0x3ca380 0x3ca410 0x3ca610 0x3ca6c8 0x3ca8a0 0x3ca988 0x3caa48 0x3caad8 0x3cabf8 0x3cac90 0x3cace0 0x3cad38 0x3cb3f0 0x3cbbb0 0x3cbc88 0x3cbd38 0x3cbda0 0x3cbfd8 0x3cc0b0 0x3cc438 0x3cc510 0x3cc5e0 0x3cc6c0 0x3cc748
// @flags /TP /O2 /Oc
#include "cseries/crt_xdk.h"
#include "game/player_color_wire.h"
#include "networking/session/network_session_peer_state_types.h"
#include "networking/session/network_session_peer_properties_status_flags_types.h"
#include "networking/session/network_game_countdown_delayed_reason_types.h"
#include "networking/network_observer_owner_types.h"
#include "networking/logic/life_cycle/peer_property_flag_test_types.h"
#include "game/player_types.h"
#include "game/player_configuration.h"
#include "networking/network_configuration_types.h"
#include "shell/shell_types.h"
#include "cseries/cseries.h"
#include "cseries/bit_operations.h"
#include <string.h>
#include "game/multiplayer_game_hopper.h"
#include "networking/session/network_managed_session.h"
#include "networking/transport/transport_security.h"
#include "networking/session/network_session_parameters.h"
#include "networking/transport/transport_address.h"
#include "networking/transport/transport_security_types.h"
#include "networking/transport/transport_platform_types.h"
#include "networking/transport/transport_unique_identifier_types.h"
#include "networking/messages/network_messages_session_membership.h"
#include "networking/delivery/network_channel.h"
#include "networking/session/network_session_membership_types.h"
#include "networking/online/online_managed_session_types.h"
#include "networking/online/online_managed_session_access.h"
#include "networking/network_time_types.h"
#include "networking/network_configuration.h"
#include "networking/session/network_session_membership.h"
#include "networking/session/network_session.h"
#include "networking/network_globals.h"
#include "networking/network_time_since_access.h"
#include "networking/session/network_session_membership_queries.h"
#include "networking/session/network_session_parameter_observer.h"
// @address 0x46284 k_network_peer_leave_quality_reason
#include "networking/session/network_session_strings.h"
#include "networking/transport/transport_security_globals.h"
#include "networking/transport/transport_unique_identifier_accessors.h"
#include "text/unicode.h"
// @address 0x3b6c80 ?transport_secure_address_get@@YA_NPAUs_transport_secure_address@@@Z
// @address 0x3b6e58 ?transport_secure_address_compare@@YA_NPBUs_transport_secure_address@@0@Z
// @address 0x3dfce8 ?set_slot_counts@c_network_session_membership@@QAAXJJ_N@Z
// @address 0x3dfd50 ?reset_membership@c_network_session_membership@@QAAXXZ
// @address 0x3dfe88 ?reset_transmitted_membership_state@c_network_session_membership@@QAAXXZ
// @address 0x3e0228 ?get_peer_from_observer_channel@c_network_session_membership@@QBAJJ@Z
// @address 0x3e0368 ?get_peer_from_unique_identifier@c_network_session_membership@@QBAJPBUs_transport_unique_identifier@@@Z
// @address 0x3e05b0 ?get_first_peer@c_network_session_membership@@QBAJXZ
// @address 0x3e0600 ?get_next_peer@c_network_session_membership@@QBAJJ@Z
// @address 0x3e0658 network_session_membership_get_compatible_determinism_version_from_peers
// @address 0x416738 ?managed_session_modify_slot_counts@@YAXJJJ_N0@Z
// @address 0x2b8908 ?multiplayer_game_hopper_build_calculated_stats@@YAXPBUs_queried_player_global_statistics@@PBUs_queried_player_hopper_statistics@@PAUs_calculated_player_statistics@@@Z
// @address 0x90608 GetTickCount
// @address 0x827ce738 ?online_session_manager_globals@@3Us_online_session_manager_globals@@A
// @address 0x3e0700 ?add_peer_internal@c_network_session_membership@@AAA_NJW4e_network_session_peer_state@@JPBUs_transport_secure_address@@_K2K@Z
// @address 0x3e0c30 ?get_player_from_identifier@c_network_session_membership@@QBAJPBUs_player_identifier@@@Z
// @address 0x3e1218 ?does_player_exist@c_network_session_membership@@QBA_NPBUs_player_identifier@@JJ@Z
// @address 0x3e12b0 ?get_first_player@c_network_session_membership@@QBAJXZ
// @address 0x3e1300 ?get_next_player@c_network_session_membership@@QBAJJ@Z
// @address 0x3e2308 ?peer_property_flag_test_any_peer@c_network_session_membership@@QBA_NW4e_network_session_peer_properties_status_flags@@@Z
// @address 0x3e25a8 ?update_player_configuration_from_host@c_network_session_membership@@AAAXJ@Z
// @address 0x3e2c90 ?find_player_in_player_add_queue@c_network_session_membership@@ABAJPBUs_player_identifier@@@Z
// @address 0x3e08b8 ?remove_peer_internal@c_network_session_membership@@AAAXJ@Z
// @address 0x3e0ec0 ?remove_player@c_network_session_membership@@QAAXJ@Z
// @address 0x3e0fa8 ?add_player_internal@c_network_session_membership@@AAAPAUs_network_session_player@@JPBUs_player_identifier@@JJJ_N@Z
// @address 0x3e1068 ?remove_player_internal@c_network_session_membership@@AAAXJ@Z
// @address 0x3e10f8 ?set_player_properties@c_network_session_membership@@QAAXJJW4e_controller_index@@PBUs_player_configuration_from_client@@K@Z
// @address 0x3e2258 ?peer_property_flag_test@c_network_session_membership@@QBA_NW4e_peer_property_flag_test_type@@W4e_network_session_peer_properties_status_flags@@@Z
// @address 0x5a4230 memcpy
// @address 0x3e2ae0 ?remove_player_from_player_add_queue@c_network_session_membership@@QAAXPBUs_player_identifier@@@Z
// @address 0x3e2d18 ??$fast_checksum@Us_network_session_shared_membership@@@@YAKKPBUs_network_session_shared_membership@@@Z
// @address 0x3dfff8 ?remove_peer@c_network_session_membership@@QAAXJ@Z
// @address 0x3e0ce8 ?find_or_add_player@c_network_session_membership@@QAAJJJPBUs_player_identifier@@_K_N2222@Z


class c_network_session_membership;

#define k_network_maximum_machines_per_session 16
#define BIT_VECTOR_TEST_FLAG(vector, bit) (((vector)[(bit) >> 5] & (1 << ((bit) & 31))) != 0)
namespace {
static __forceinline void set_membership_flag(unsigned long *flags, long index, bool value)
{
    if (value)
        flags[index >> 5] |= 1 << (index & 31);
    else
        flags[index >> 5] &= ~(1 << (index & 31));
}
static __forceinline bool test_peer_property(unsigned int flags, e_network_session_peer_properties_status_flags flag)
{
    bool result = (flags & (1 << flag)) != 0;
    return result;
}
}

// @address 0x8e64d8 network_time_globals

__forceinline void c_network_session_membership::clear()
{
    c_network_session *saved_session = m_session;
    long saved_update_number = m_local_membership_update_number;
    memset(this, 0, sizeof(*this));
    m_session = saved_session;
    m_local_membership_update_number = saved_update_number;
    m_shared_network_membership.update_number = -1;
    m_shared_network_membership.host_peer_index = -1;
    m_transmitted_shared_network_membership.update_number = -1;
    for (unsigned long peer_index = 0; peer_index < 16; ++peer_index) {
        memset(m_shared_network_membership.peers[peer_index].user_player_indices, -1, sizeof(m_shared_network_membership.peers[peer_index].user_player_indices));
        memset(m_transmitted_shared_network_membership.peers[peer_index].user_player_indices, -1, sizeof(m_transmitted_shared_network_membership.peers[peer_index].user_player_indices));
    }
    m_host_transition_peer_index = -1;
    m_local_peer_index = -1;
    for (unsigned long peer_index = 0; peer_index < 16; ++peer_index) {
        m_local_peer_state[peer_index].membership_update_number = -1;
        m_local_peer_state[peer_index].observer_channel_index = -1;
    }
}

void c_network_session_membership::set_slot_counts(long private_slot_count, long public_slot_count, bool friends_only)
{
    m_shared_network_membership.private_slot_count = private_slot_count;
    m_shared_network_membership.public_slot_count = public_slot_count;
    m_shared_network_membership.friends_only = friends_only;
    if (get_session() != 0)
        managed_session_modify_slot_counts(get_session()->managed_session_index(),
            m_shared_network_membership.private_slot_count, m_shared_network_membership.public_slot_count,
            m_shared_network_membership.friends_only, m_shared_network_membership.are_slots_locked);
    increment_update();
}

void c_network_session_membership::reset_membership()
{
    for (long player_index = 0; player_index < 16; ++player_index) {
        if (is_player_valid(player_index))
            remove_player_internal(player_index);
    }
    for (long peer_index = 0; peer_index < 16; ++peer_index) {
        if (is_peer_valid(peer_index))
            remove_peer_internal(peer_index);
    }
    clear();
}

// c_network_session_membership::reset_transmitted_membership_state
void c_network_session_membership::reset_transmitted_membership_state()
{
    memset(&m_transmitted_shared_network_membership, 0, sizeof(m_transmitted_shared_network_membership));
    m_transmitted_shared_network_membership.update_number = -1;
    m_host_transition_peer_index = -1;

    for (long peer_index = 0; peer_index < 16; peer_index++)
        memset(m_transmitted_shared_network_membership.peers[peer_index].user_player_indices, -1,
            sizeof(m_transmitted_shared_network_membership.peers[peer_index].user_player_indices));

    s_local_session_peer *entry = m_local_peer_state;
    int index = 0;
    do {
        if ((1U << (index & 31)) & m_shared_network_membership.peer_valid_flags.m_storage[index >> 5]) {
            entry->membership_update_number = -1;
            entry->peer_needs_reestablishment = 0;
        }
        index++;
        entry++;
    } while ((unsigned int)index < 16U);
}

// @address 0x3dff48 ?add_peer@c_network_session_membership@@QAA_NJW4e_network_session_peer_state@@JPBUs_transport_secure_address@@_K2@Z
// c_network_session_membership::add_peer
bool c_network_session_membership::add_peer(long peer_index, e_network_session_peer_state state, long network_version_number,
    const s_transport_secure_address *secure_address, unsigned __int64 party_nonce, unsigned __int64 join_nonce)
{
    unsigned long join_start_time = network_time_get();
    bool success = add_peer_internal(peer_index, state, network_version_number, secure_address, party_nonce, join_nonce, join_start_time);
    if (success) {
        get_session()->get_session_parameters()->reset_peer_state(peer_index);
        increment_update();
    }
    return success;
}

void c_network_session_membership::remove_peer(long peer_index)
{
    s_network_session_peer *peer = get_raw_peer(peer_index);
    c_network_session *network_session = get_session();

    {
        long xuid_count = 0;
        unsigned __int64 xuids[4];
        for (unsigned long user_index = 0; user_index < 4; user_index++) {
            long player_index = peer->user_player_indices[user_index];
            if (player_index != -1) {
                xuids[xuid_count] = m_shared_network_membership.players[player_index].player_data.client.xuid;
                xuid_count++;
            }
        }
        s_online_managed_session *managed_session = online_session_get(get_session()->managed_session_index());
        remove_from_player_list(managed_session->desired_online_session_state.players, 16, xuids, xuid_count);
        operation_flag_set(managed_session->pending_operation_flags, _online_managed_session_players_remove_bit, true);
        operation_flag_set(managed_session->pending_operation_flags, _online_managed_session_modify_session_bit, true);
        session_flag_set(managed_session->flags, _online_managed_session_pending_retry_bit, false);
        managed_session->time_of_last_failure = 0;
    }

    for (long user_index = 0; user_index < 4; user_index++) {
        long player_index = peer->user_player_indices[user_index];
        if (player_index != -1)
            remove_player_internal(player_index);
    }
    remove_peer_internal(peer_index);

    network_session->get_session_parameters()->reset_peer_state(peer_index);
    if (network_session->established())
        network_session->get_session_parameters()->m_parameters.countdown_timer.set(false, 0, _network_game_countdown_delayed_reason_none, 0);

    if (m_shared_network_membership.leader_peer_index == peer_index) {
        long new_leader_peer_index = -1;
        long new_leader_time = -1;
        for (long next_peer_index = (this)->get_first_peer(); next_peer_index != -1;
            next_peer_index = (this)->get_next_peer(next_peer_index))
        {
            s_network_session_peer *next_peer = get_peer(next_peer_index);
            if (new_leader_peer_index == -1) {
                new_leader_peer_index = next_peer_index;
                new_leader_time = network_time_since(next_peer->creation_timestamp);
            } else {
                long time = network_time_since(next_peer->creation_timestamp);
                if (time < new_leader_time) {
                    new_leader_peer_index = next_peer_index;
                    new_leader_time = time;
                }
            }
        }
        if (new_leader_peer_index != -1) {
            m_shared_network_membership.leader_peer_index = new_leader_peer_index;
        }
    }

    increment_update();
}

// c_network_session_membership::get_peer_from_observer_channel
long c_network_session_membership::get_peer_from_observer_channel(long observer_channel_index) const
{
    long peer_index = -1;
    if (observer_channel_index != -1) {
        peer_index = (this)->get_first_peer();
        while (peer_index != -1 && m_local_peer_state[peer_index].observer_channel_index != observer_channel_index) {
            peer_index = (this)->get_next_peer(peer_index);
        }
    }
    return peer_index;
}

// c_network_session_membership::get_peer_from_unique_identifier
long c_network_session_membership::get_peer_from_unique_identifier(const s_transport_unique_identifier *unique_identifier) const
{
    long result = -1;
    const c_network_session *network_session = get_session();
    if (!network_session->disconnected() && has_membership()) {
        for (long peer_index = (this)->get_first_peer(); peer_index != -1;
            peer_index = (this)->get_next_peer(peer_index))
        {
            s_transport_unique_identifier peer_identifier;
            transport_secure_address_extract_identifier(get_peer_address(peer_index), &peer_identifier);
            if (memcmp(&peer_identifier, unique_identifier, sizeof(peer_identifier)) == 0) { result = peer_index; break; }
        }
    }
    return result;
}

// @address 0x3e0448 ?get_peer_from_secure_address@c_network_session_membership@@QBAJPBUs_transport_secure_address@@@Z
long c_network_session_membership::get_peer_from_secure_address(const s_transport_secure_address *secure_address) const
{
    long result = -1;
    const c_network_session *network_session = get_session();
    if (!network_session->disconnected() && has_membership()) {
        for (long peer_index = (this)->get_first_peer(); peer_index != -1;
            peer_index = (this)->get_next_peer(peer_index))
        {
            if (transport_secure_address_compare(secure_address, get_peer_address(peer_index))) {
                result = peer_index;
                break;
            }
        }
    }
    return result;
}

// @address 0x3e04e8 ?host_exists_at_incoming_address@c_network_session_membership@@QBA_NPBUtransport_address@@@Z
bool c_network_session_membership::host_exists_at_incoming_address(const transport_address *incoming_address) const
{
    bool result = false;
    const c_network_session *network_session = get_session();
    bool waiting_for_host_connection = false;
    if (network_session->m_local_state == _network_session_state_peer_joining)
        waiting_for_host_connection = transport_address_equivalent(incoming_address,
            &network_session->m_local_state_data.peer_joining.join_usable_address, false);
    if (waiting_for_host_connection) {
        result = true;
    } else if (network_session->established() || network_session->m_local_state == _network_session_state_peer_joining) {
        long peer_index = get_peer_from_incoming_address(incoming_address);
        if (peer_index != -1 && peer_index != m_local_peer_index && peer_index == host_peer_index())
            result = true;
    }
    return result;
}

// c_network_session_membership::get_first_peer
long c_network_session_membership::get_first_peer(void) const
{
    long result = -1;
    for (long peer_index = 0; peer_index < k_network_maximum_machines_per_session; peer_index++) {
        if (BIT_VECTOR_TEST_FLAG(this->m_shared_network_membership.peer_valid_flags.m_storage, peer_index)) {
            result = peer_index;
            break;
        }
    }
    return result;
}

// c_network_session_membership::get_next_peer
long c_network_session_membership::get_next_peer(long peer_index) const
{
    long result = -1;
    for (long next_peer_index = peer_index + 1; next_peer_index < k_network_maximum_machines_per_session; next_peer_index++) {
        if (BIT_VECTOR_TEST_FLAG(this->m_shared_network_membership.peer_valid_flags.m_storage, next_peer_index)) {
            result = next_peer_index;
            break;
        }
    }
    return result;
}

extern "C" {
// c_network_session_membership: the determinism version every peer can run, or -1
extern "C" long network_session_membership_get_compatible_determinism_version_from_peers(const c_network_session_membership *membership)
{
    long result = -1;
    long determinism_version = -1;
    long determinism_compatible_version = -1;
    for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
        peer_index = (membership)->get_next_peer(peer_index))
    {
        const s_network_session_peer *peer = &membership->m_shared_network_membership.peers[peer_index];
        if (determinism_version == -1 || peer->properties.determinism_version < determinism_version)
            determinism_version = peer->properties.determinism_version;
        if (determinism_compatible_version == -1 || peer->properties.determinism_compatible_version > determinism_compatible_version)
            determinism_compatible_version = peer->properties.determinism_compatible_version;
    }
    if (determinism_compatible_version <= determinism_version)
        result = determinism_version;
    return result;
}
}

static __forceinline long network_session_membership_find_observer_channel(c_network_observer *observer, e_network_observer_owner owner,
    const s_transport_secure_address *secure_address)
{
    long channel_index = -1;
    for (long index = 0; index < 32; index++) {
        c_network_observer::s_channel_observer *channel = &observer->m_channel_observers[index];
        if (channel->state && (channel->owner_flags & (1 << owner)) && transport_secure_address_compare(&channel->remote_secure_address, secure_address)) {
            channel_index = index;
            break;
        }
    }
    return channel_index;
}

#if !defined(_XBOX) || defined(__clang__)
extern "C" bool port_is_virtual_bot_address(const void *secure_address);
#endif

bool c_network_session_membership::add_peer_internal(long peer_index, e_network_session_peer_state state, long network_version_number,
    const s_transport_secure_address *secure_address, unsigned __int64 party_nonce, unsigned __int64 join_nonce, unsigned long creation_timestamp)
{
    bool success = true;
    s_network_session_peer *peer = &m_shared_network_membership.peers[peer_index];
    s_local_session_peer *transmitted = &m_local_peer_state[peer_index];
    c_network_session *network_session = m_session;
    c_network_observer *observer = network_session ? network_session->m_observer : 0;
    long observer_index = -1;
    s_transport_secure_address own_address;
    if (!transport_secure_address_get(&own_address))
        memset(&own_address, 0, sizeof(own_address));
#if !defined(_XBOX) || defined(__clang__)
    if (network_session && !transport_secure_address_compare(secure_address, &own_address) &&
        !port_is_virtual_bot_address(secure_address)) {
#else
    if (network_session && !transport_secure_address_compare(secure_address, &own_address)) {
#endif
        observer_index = network_session_membership_find_observer_channel(observer, network_session->observer_owner(), secure_address);
        if (observer_index == -1)
            observer_index = observer->allocate_observer(network_session->observer_owner(), secure_address);
        if (observer_index == -1)
            success = false;
    }
    if (success) {
        m_shared_network_membership.peer_count++;
        set_membership_flag(m_shared_network_membership.peer_valid_flags.m_storage, peer_index, true);
        peer->peer_connection_state = state;
        peer->network_version_number = network_version_number;
        memcpy(&peer->secure_address, secure_address, sizeof(*secure_address));
        peer->party_nonce = party_nonce;
        peer->join_nonce = join_nonce;
        peer->creation_timestamp = creation_timestamp;
        transmitted->observer_channel_index = observer_index;
    }
    return success;
}

void c_network_session_membership::remove_peer_internal(long peer_index)
{
    s_network_session_peer *peer = get_raw_peer(peer_index);
    s_local_session_peer *transmitted = &m_local_peer_state[peer_index];
    const c_network_session *network_session = get_session();
    c_network_observer *observer = (network_session ? network_session->m_observer : 0);
    for (unsigned int player_index = 0; player_index < 4; ++player_index) {}
    if (transmitted->observer_channel_index != -1)
        observer->observer_channel_release(network_session->observer_owner(), transmitted->observer_channel_index);
    memset(transmitted, 0, sizeof(*transmitted));
    transmitted->membership_update_number = -1;
    transmitted->observer_channel_index = -1;
    memset(peer, 0, sizeof(*peer));
    memset(peer->user_player_indices, -1, sizeof(peer->user_player_indices));
    set_membership_flag(m_shared_network_membership.peer_valid_flags.m_storage, peer_index, false);
    --m_shared_network_membership.peer_count;
}

// @address 0x3e09a0 ?set_peer_address@c_network_session_membership@@QAAXJPBUs_transport_secure_address@@@Z
// c_network_session_membership::set_peer_address
void c_network_session_membership::set_peer_address(long peer_index, const s_transport_secure_address *secure_address)
{
    s_network_session_peer *peer = get_peer(peer_index);
    if (memcmp(&peer->secure_address, secure_address, sizeof(s_transport_secure_address)) != 0)
    {
        memcpy(&peer->secure_address, secure_address, sizeof(s_transport_secure_address));
        increment_update();
    }
}

// @address 0x3e0a30 network_session_membership_all_peers_have_connectivity_information
extern "C" bool network_session_membership_all_peers_have_connectivity_information(const c_network_session_membership *membership)
{
    bool result = true;
    unsigned long valid_peer_mask = membership->m_shared_network_membership.peer_valid_flags.m_storage[0];
    for (long peer_index = (membership)->get_first_peer(); peer_index != -1;
        peer_index = (membership)->get_next_peer(peer_index))
    {
        const s_network_session_peer *peer = &membership->m_shared_network_membership.peers[peer_index];
        if ((valid_peer_mask & ~peer->properties.peer_connectivity.peer_to_peer_probed_mask) != 0 || peer->properties.peer_estimated_upstream_bandwidth_bps == 0) {
            result = false;
            break;
        }
    }
    return result;
}

// c_network_session_membership::get_player_from_identifier
long c_network_session_membership::get_player_from_identifier(const s_player_identifier *player_identifier) const
{
    long player_index = -1;
    const c_network_session *network_session = get_session();
    if ((network_session == 0 || network_session->m_local_state != _network_session_state_none) &&
        m_shared_network_membership.update_number != -1) {
        player_index = (this)->get_first_player();
        while (player_index != -1) {
            if (memcmp(player_identifier->identifier, m_shared_network_membership.players[player_index].player_identifier.identifier, sizeof(player_identifier->identifier)) == 0)
                break;
            player_index = (this)->get_next_player(player_index);
        }
    }
    return player_index;
}

long c_network_session_membership::find_or_add_player(long peer_index, long user_index, const s_player_identifier *player_identifier,
    unsigned __int64 player_xuid, bool is_silver_or_gold_live, bool is_online_enabled, bool is_user_created_content_allowed, bool is_friend_created_content_allowed, bool player_occupies_a_public_slot)
{
    c_network_session *network_session = get_session();
    s_network_session_peer *peer = get_peer(peer_index);
    long player_index = peer->user_player_indices[user_index];
    if (player_index != -1) {
        if (memcmp(&m_shared_network_membership.players[player_index].player_identifier, player_identifier, sizeof(s_player_identifier)) != 0) {
            remove_player(player_index);
            player_index = -1;
        }
    }

    if (player_index == -1) {
        long existing_player_index = get_player_from_identifier(player_identifier);
        if (existing_player_index != -1)
            remove_player(existing_player_index);

        for (long new_player_index = 0; new_player_index < 16; new_player_index++) {
            if (!is_player_valid(new_player_index)) {
                player_index = new_player_index;
                break;
            }
        }

        add_player_internal(player_index, player_identifier, peer_index, user_index, m_shared_network_membership.player_sequence_number, player_occupies_a_public_slot);
        m_shared_network_membership.player_sequence_number = (m_shared_network_membership.player_sequence_number + 1) % 0x100000;

        s_network_session_player *player = get_player(player_index);
        player->player_data.client.xuid = player_xuid;
        player->player_data.client.is_silver_or_gold_live = is_silver_or_gold_live;
        player->player_data.client.is_online_enabled = is_online_enabled;
        player->player_data.client.is_user_created_content_allowed = is_user_created_content_allowed;
        player->player_data.client.is_friend_created_content_allowed = is_friend_created_content_allowed;
        player->player_data.client.user_selected_team_index = -1;
        player->player_data.host.team_index = -1;
        player->player_data.host.assigned_team_index = -1;

        if (get_session()->established())
            get_session()->get_session_parameters()->m_parameters.countdown_timer.set(false, 0, _network_game_countdown_delayed_reason_none, 0);

        increment_update();
    }

    return player_index;
}

void c_network_session_membership::remove_player(long player_index)
{
    c_network_session *session = get_session();
    s_network_session_player *player = get_player(player_index);
    if (get_peer_connection_state(player->peer_index) >= _network_session_peer_state_joining)
        managed_session_remove_players(session->managed_session_index(), &player->player_data.client.xuid, 1);
    remove_player_internal(player_index);
    if (get_session()->established())
        get_session()->get_session_parameters()->m_parameters.countdown_timer.set(false, 0, _network_game_countdown_delayed_reason_none, 0);
    increment_update();
}

#if !defined(_XBOX) || defined(__clang__)
// Controller sign-out happens before the session processes a removal. Remember
// the local squad member while it exists, without changing any network fields.
static const s_network_session_player *campaign_bot_members[4];
bool campaign_bot_is_local_member(long user, const s_network_session_player *player)
{
    return user >= 0 && user < 4 && player && campaign_bot_members[user] == player;
}
#endif

s_network_session_player *c_network_session_membership::add_player_internal(long player_index, const s_player_identifier *player_identifier,
    long peer_index, long peer_user_index, long player_sequence_number, bool player_occupies_a_public_slot)
{
    s_network_session_player *player = get_raw_player(player_index);
    set_membership_flag(m_shared_network_membership.player_valid_flags.m_storage, player_index, true);
    ++m_shared_network_membership.player_count;
    player->player_identifier = *player_identifier;
    player->peer_index = peer_index;
    player->peer_user_index = peer_user_index;
#if !defined(_XBOX) || defined(__clang__)
    if (peer_index == m_local_peer_index && peer_user_index >= 0 && peer_user_index < 4 &&
        get_session() && session_type() == _network_session_type_squad)
        campaign_bot_members[peer_user_index] = campaign_bot_user(peer_user_index) ? player : 0;
#endif
    player->player_sequence_number = player_sequence_number;
    player->player_occupies_a_public_slot = player_occupies_a_public_slot;
    player->controller_index = -1;
    if (peer_index != -1 && peer_user_index != -1) {
        s_network_session_peer *player_peer = get_peer(peer_index);
        player_peer->user_player_indices[peer_user_index] = player_index;
        ++player_peer->player_count;
    }
    player->player_data.host.team_index = -1;
    player->player_data.host.assigned_team_index = -1;
    return player;
}

void c_network_session_membership::remove_player_internal(long player_index)
{
    s_network_session_player *player = get_player(player_index);
#if !defined(_XBOX) || defined(__clang__)
    if (campaign_bot_is_local_member(player->peer_user_index, player))
        campaign_bot_members[player->peer_user_index] = 0;
#endif
    if (player->peer_index != -1 && player->peer_user_index != -1) {
        s_network_session_peer *player_peer = get_peer(player->peer_index);
        player_peer->user_player_indices[player->peer_user_index] = -1;
        --player_peer->player_count;
    }
    set_membership_flag(m_shared_network_membership.player_valid_flags.m_storage, player_index, false);
    --m_shared_network_membership.player_count;
    memset(player, 0, sizeof(*player));
}


void c_network_session_membership::set_player_properties(long player_index, long player_update_number, e_controller_index controller_index,
    const s_player_configuration_from_client *player_data_from_client, unsigned long player_voice_settings)
{
    s_network_session_player *player = &m_shared_network_membership.players[player_index];
    bool changed = false;

    if (player->player_update_number != player_update_number) {
        changed = true;
        player->player_update_number = player_update_number;
    }
    if (player->controller_index != controller_index) {
        changed = true;
        player->controller_index = controller_index;
    }
    if (memcmp(&player->player_data.client, player_data_from_client, sizeof(player->player_data.client)) != 0) {
        memcpy(&player->player_data.client, player_data_from_client, sizeof(player->player_data.client));
        bool should_update = false;
        if (m_shared_network_membership.update_number != -1 && m_shared_network_membership.host_peer_index != -1) {
            should_update = m_shared_network_membership.host_peer_index - m_local_peer_index == 0;
        }
        if (should_update) {
            update_player_configuration_from_host(player_index);
        }
        changed = true;
    }
    if (player->player_voice_settings != player_voice_settings) {
        changed = true;
        player->player_voice_settings = player_voice_settings;
    }
    if (changed) {
        m_shared_network_membership.update_number++;
        m_local_membership_update_number++;
    }
}

bool c_network_session_membership::does_player_exist(struct s_player_identifier const * player_identifier, long peer_index, long peer_user_index) const
{
    bool result = false;
    if (is_peer_valid(peer_index))
    {
        long player_index = m_shared_network_membership.peers[peer_index].user_player_indices[peer_user_index];
        if (player_index != -1)
        {
            if (!player_identifier || player_identifier_compare(&this->m_shared_network_membership.players[player_index].player_identifier, player_identifier))
                result = true;
        }
    }
    return result;
}

// c_network_session_membership::get_first_player
long c_network_session_membership::get_first_player(void) const
{
    long result = -1;
    for (long player_index = 0; player_index < k_network_maximum_machines_per_session; player_index++) {
        if (BIT_VECTOR_TEST_FLAG(this->m_shared_network_membership.player_valid_flags.m_storage, player_index)) {
            result = player_index;
            break;
        }
    }
    return result;
}

// c_network_session_membership::get_next_player
long c_network_session_membership::get_next_player(long player_index) const
{
    long result = -1;
    for (long next_player_index = player_index + 1; next_player_index < k_network_maximum_machines_per_session; next_player_index++) {
        if (BIT_VECTOR_TEST_FLAG(this->m_shared_network_membership.player_valid_flags.m_storage, next_player_index)) {
            result = next_player_index;
            break;
        }
    }
    return result;
}

bool c_network_session_membership::peer_property_flag_test(e_peer_property_flag_test_type test_type, e_network_session_peer_properties_status_flags flag) const
{
    bool result = true;
    for (long peer_index = 0; peer_index < 16; ++peer_index) {
        if (is_peer_valid(peer_index)) {
            const s_network_session_peer *peer = get_peer(peer_index);
            bool test = true;
            switch (test_type) {
            case _peer_property_flag_test_all_peers:
                test = true;
                break;
            case _peer_property_flag_test_host:
                if (host_peer_index() != peer_index) test = false;
                break;
            case _peer_property_flag_test_all_peers_but_host:
                if (host_peer_index() == peer_index) test = false;
                break;
            default:
                // match: 0x3e2258: test type is 0..2; the hint omits the dead default branch
                __assume(0);
            }
            if (test && !test_peer_property(peer->properties.flags.m_storage, flag)) {
                result = false;
                break;
            }
        }
    }
    return result;
}

// c_network_session_membership::peer_property_flag_test_any_peer
bool c_network_session_membership::peer_property_flag_test_any_peer(e_network_session_peer_properties_status_flags flag) const
{
    bool result = false;
    for (int peer_index = 0; peer_index < 16; peer_index++) {
        if (((1 << (peer_index & 31)) & m_shared_network_membership.peer_valid_flags.m_storage[peer_index >> 5]) != 0
            && ((1 << flag) & m_shared_network_membership.peers[peer_index].properties.flags.m_storage) != 0) {
            result = true;
            break;
        }
    }
    return result;
}

void c_network_session_membership::update_player_configuration_from_host(long player_index)
{
    s_network_session_player *player = get_player(player_index);
    s_calculated_player_statistics calculated_statistics;
    memset(&calculated_statistics, 0, sizeof(calculated_statistics));
    multiplayer_game_hopper_build_calculated_stats(&player->player_data.client.global_statistics,
        &player->player_data.client.hopper_statistics, &calculated_statistics);
    if (memcmp(&calculated_statistics, &player->player_data.host.calculated_statistics, sizeof(s_calculated_player_statistics)) != 0) {
        memcpy(&player->player_data.host.calculated_statistics, &calculated_statistics, sizeof(s_calculated_player_statistics));
        increment_update();
    }
}
// @address 0x3e2a08 ?add_player_to_player_add_queue@c_network_session_membership@@QAA_NPBUs_player_identifier@@JJJW4e_controller_index@@PBUs_player_configuration_from_client@@K@Z
bool c_network_session_membership::add_player_to_player_add_queue(const s_player_identifier *player_identifier, long peer_index, long peer_user_index,
    long player_update_number, e_controller_index controller_index,
    const s_player_configuration_from_client *player_data_from_client, unsigned long player_voice_settings)
{
    int index = find_player_in_player_add_queue(player_identifier);
    int next = m_add_queue_first_free_slot + 1;
    next = next - ((next / 4) << 2);

    if (index == -1 && next != m_add_queue_first_used_slot) {
        index = m_add_queue_first_free_slot;
        m_add_queue_first_free_slot = next;
    }

    if (index != -1) {
        s_player_add_queue_entry *entry = &m_player_add_queue[index];
        memcpy(entry->player_identifier.identifier, player_identifier->identifier, sizeof(entry->player_identifier.identifier));
        entry->peer_index = peer_index;
        entry->peer_user_index = peer_user_index;
        entry->player_update_number = player_update_number;
        entry->controller_index = controller_index;
        memcpy(&entry->player_data_from_client, player_data_from_client, sizeof(entry->player_data_from_client));
        entry->player_voice_settings = player_voice_settings;
    }
    return index != -1;
}


void c_network_session_membership::remove_player_from_player_add_queue(const s_player_identifier *player_identifier)
{
    long index = find_player_in_player_add_queue(player_identifier);
    if (index != -1) {
        if (index == m_add_queue_first_used_slot) {
            m_add_queue_first_used_slot = (m_add_queue_first_used_slot + 1) % 4;
        } else if ((index + 1) % 4 == m_add_queue_first_free_slot) {
            if (m_add_queue_first_free_slot == 0)
                m_add_queue_first_free_slot = 4;
            --m_add_queue_first_free_slot;
            return;
        } else {
            void *(*const copy)(void *, const void *, size_t) = memcpy;
            copy(&m_player_add_queue[index], &m_player_add_queue[m_add_queue_first_used_slot], sizeof(s_player_add_queue_entry));
            m_add_queue_first_used_slot = (m_add_queue_first_used_slot + 1) % 4;
        }
    }
}

// 0x3cc5e0
void c_network_session_membership::commit_player_from_player_add_queue(const s_player_identifier *player_identifier)
{
    s_player_add_queue_entry *entry = &m_player_add_queue[m_add_queue_first_used_slot];
    s_network_session_peer *peer = get_peer(entry->peer_index);
    bool left_game = false;
    for (unsigned long user_index = 0; user_index < 4; ++user_index) {
        long peer_player_index = peer->user_player_indices[user_index];
        if (peer_player_index != -1) {
            if (get_player(peer_player_index)->player_occupies_a_public_slot) {
                left_game = true;
                break;
            }
        }
    }
    long player_index = find_or_add_player(entry->peer_index, entry->peer_user_index, &entry->player_identifier,
        entry->player_data_from_client.xuid, entry->player_data_from_client.is_silver_or_gold_live, entry->player_data_from_client.is_online_enabled, entry->player_data_from_client.is_user_created_content_allowed,
        entry->player_data_from_client.is_friend_created_content_allowed, left_game);
    set_player_properties(player_index, entry->player_update_number, (e_controller_index)entry->controller_index,
        (const s_player_configuration_from_client *)&entry->player_data_from_client, entry->player_voice_settings);
    m_add_queue_first_used_slot = (m_add_queue_first_used_slot + 1) % 4;
}

// c_network_session_membership::find_player_in_player_add_queue
long c_network_session_membership::find_player_in_player_add_queue(const s_player_identifier *player_identifier) const
{
    int result = -1;
    int index = m_add_queue_first_used_slot;
    int count = m_add_queue_first_free_slot;
    if (index != count) {
        do {
            if (memcmp(player_identifier->identifier, m_player_add_queue[index].player_identifier.identifier, sizeof(player_identifier->identifier)) == 0) {
                result = index;
                break;
            }
            int next = index + 1;
            index = next - ((next / 4) << 2);
        } while (index != count);
    }
    return result;
}


#if !defined(_XBOX) || defined(__clang__)
// Hash exactly what legacy peers decode, including for delta baselines.
// Copy padding as well: the retail checksum covers every byte.
static void membership_wire_copy(
    const s_network_session_shared_membership *data, s_network_session_shared_membership &wire)
{
    memcpy(&wire, data, sizeof(wire));
    for (int i = 0; i < 16; ++i)
        if (BIT_VECTOR_TEST_FLAG(wire.player_valid_flags.m_storage, i))
            player_colors_to_wire(wire.players[i].player_data.client.appearance, true);
}
#endif

template <class T> unsigned long fast_checksum(unsigned long checksum, const T *data)
{
#if !defined(_XBOX) || defined(__clang__)
    s_network_session_shared_membership wire;
    membership_wire_copy(data, wire);
    data = &wire;
#endif
    unsigned long a, b, c;
    const unsigned long *words = reinterpret_cast<const unsigned long *>(data);
    a = b = c = checksum + 0xdeadbeef + sizeof(T);
    for (unsigned long index = 0; index < sizeof(T) / (3 * sizeof(*words)); ++index) {
        a += words[0];
        b += words[1];
        c += words[2];
        a -= c; a ^= (c << 4) ^ (c >> 28); c += b;
        b -= a; b ^= (a << 6) ^ (a >> 26); a += c;
        c -= b; c ^= (b << 8) ^ (b >> 24); b += a;
        a -= c; a ^= (c << 16) ^ (c >> 16); c += b;
        b -= a; b ^= (a << 19) ^ (a >> 13); a += c;
        c -= b; c ^= (b << 4) ^ (b >> 28); b += a;
        words += 3;
    }
    switch (sizeof(T) % (3 * sizeof(*words))) {
    case 3 * sizeof(*words) - 1: a += words[0]; b += words[1]; c += words[2] >> 8; break;
    case 2 * sizeof(*words) + sizeof(unsigned short): a += words[0]; b += words[1]; c += words[2] >> 16; break;
    case 2 * sizeof(*words) + 1: a += words[0]; b += words[1]; c += words[2] >> 24; break;
    case 2 * sizeof(*words): a += words[0]; b += words[1]; break;
    case 2 * sizeof(*words) - 1: a += words[0]; b += words[1] >> 8; break;
    case sizeof(*words) + sizeof(unsigned short): a += words[0]; b += words[1] >> 16; break;
    case sizeof(*words) + 1: a += words[0]; b += words[1] >> 24; break;
    case sizeof(*words): a += words[0]; break;
    case 3: a += words[0] >> 8; break;
    case 2: a += words[0] >> 16; break;
    case 1: a += words[0] >> 24; break;
    }
    c ^= b; c -= (b << 14) ^ (b >> 18);
    a ^= c; a -= (c << 11) ^ (c >> 21);
    b ^= a; b -= (a << 25) ^ (a >> 7);
    c ^= b; c -= (b << 16) ^ (b >> 16);
    a ^= c; a -= (c << 4) ^ (c >> 28);
    b ^= a; b -= (a << 14) ^ (a >> 18);
    c ^= b; c -= (b << 24) ^ (b >> 8);
    return c;
}
template unsigned long fast_checksum<s_network_session_shared_membership>(unsigned long, const s_network_session_shared_membership *);

template<long flag>
static __forceinline bool membership_managed_session_flag_test(const s_online_managed_session *entry)
{
    return ((entry->flags >> (flag + 1)) & 1) != 0;
}
static __forceinline bool managed_session_get_security_information(long managed_session_index, bool use_new_security_key,
    s_transport_session_description *session_description, e_transport_platform *secure_key_platform)
{
    s_online_managed_session *entry = &online_session_manager_globals.managed_sessions[managed_session_index];
    bool result = false;
    if (managed_session_index != -1 && membership_managed_session_flag_test<3>(entry)) {
        if (secure_key_platform)
            *secure_key_platform = (e_transport_platform)entry->secure_key_platform;
        result = true;
    }
    return result;
}
// @address 0x3e0298 ?get_peer_from_incoming_address@c_network_session_membership@@QBAJPBUtransport_address@@@Z
long c_network_session_membership::get_peer_from_incoming_address(const transport_address *incoming_address) const
{
    long peer_index = -1;
    const c_network_session *network_session = get_session();
    if (!network_session->disconnected()) {
        e_transport_platform platform;
        if (managed_session_get_security_information(network_session->managed_session_index(), false, 0, &platform)) {
            s_transport_secure_address secure_address;
            if (transport_secure_address_retrieve(incoming_address, platform, &secure_address))
                peer_index = get_peer_from_secure_address(&secure_address);
        }
    }
    return peer_index;
}
// @address 0x3e2370 ?apply_peer_properties_update@c_network_session_membership@@CAXPAUs_network_session_peer_properties@@PBUs_network_message_membership_update_peer_properties@@@Z
void c_network_session_membership::apply_peer_properties_update(
    s_network_session_peer_properties *properties, const s_network_message_membership_update_peer_properties *update_data)
{
    if (update_data->peer_properties_name_updated) {
        memset(properties->peer_name, 0, sizeof(properties->peer_name));
        ustrnzcpy_inline(properties->peer_name, (const wchar_t *)update_data->peer_name, 16);
        memset(properties->peer_session_name, 0, sizeof(properties->peer_session_name));
        ustrnzcpy_inline(properties->peer_session_name, (const wchar_t *)update_data->peer_session_name, 32);
    }
    properties->has_hard_drive = update_data->has_hard_drive;
    properties->ready_hopper_identifier = update_data->ready_hopper_identifier;
    properties->game_start_error = update_data->game_start_error;
    if (update_data->peer_map_id_updated)
        properties->peer_map_id = update_data->peer_map_id;
    if (update_data->peer_properties_map_updated) {
        properties->peer_map_status = update_data->peer_map_status;
        properties->peer_map_progress_percentage = update_data->peer_map_progress_percentage;
    }
    if (update_data->available_multiplayer_map_mask_updated)
        properties->available_multiplayer_map_mask = update_data->available_multiplayer_map_mask;
    if (update_data->peer_game_instance_updated)
        properties->peer_game_instance = update_data->peer_game_instance;
    if (update_data->peer_properties_connection_updated) {
        properties->peer_estimated_downstream_bandwidth_bps = update_data->peer_estimated_downstream_bandwidth_bps.s_addr;
        properties->peer_estimated_upstream_bandwidth_bps = update_data->peer_estimated_upstream_bandwidth_bps.s_addr;
        properties->peer_upstream_estimate_is_reliable = update_data->peer_upstream_estimate_is_reliable;
        properties->peer_nat_type = update_data->peer_nat_type;
        properties->connectivity_badness_rating = update_data->connectivity_badness_rating;
        properties->host_badness_rating = update_data->host_badness_rating;
        properties->client_badness_rating = update_data->client_badness_rating;
        memcpy(&properties->peer_connectivity, &update_data->peer_to_peer_connectivity_mask, sizeof(properties->peer_connectivity));
        properties->language = update_data->peer_language;
    }
    if (update_data->peer_properties_version_updated) {
        properties->determinism_version = update_data->determinism_version;
        properties->determinism_compatible_version = update_data->determinism_compatible_version;
    }
    if (update_data->flags_updated)
        properties->flags.m_storage = update_data->flags;
}

// @address 0x3e2680 ?build_peer_properties_update@c_network_session_membership@@CAXPBUs_network_session_peer_properties@@0PAUs_network_message_membership_update_peer_properties@@@Z
void c_network_session_membership::build_peer_properties_update(const s_network_session_peer_properties *properties,
    const s_network_session_peer_properties *baseline_properties, s_network_message_membership_update_peer_properties *update_data)
{
    if (baseline_properties == 0 || wcsncmp(properties->peer_name, baseline_properties->peer_name, 16) != 0 || wcsncmp(properties->peer_session_name, baseline_properties->peer_session_name, 32) != 0) {
        update_data->peer_properties_name_updated = true;
        ustrnzcpy_inline((wchar_t *)update_data->peer_name, properties->peer_name, 16);
        ustrnzcpy_inline((wchar_t *)update_data->peer_session_name, properties->peer_session_name, 32);
    }
    update_data->has_hard_drive = properties->has_hard_drive;
    update_data->ready_hopper_identifier = (unsigned short)properties->ready_hopper_identifier;
    update_data->game_start_error = properties->game_start_error;
    if (baseline_properties == 0 || properties->peer_map_id != baseline_properties->peer_map_id) {
        update_data->peer_map_id_updated = true;
        update_data->peer_map_id = properties->peer_map_id;
    }
    if (baseline_properties == 0 || properties->peer_map_status != baseline_properties->peer_map_status || properties->peer_map_progress_percentage != baseline_properties->peer_map_progress_percentage) {
        update_data->peer_properties_map_updated = true;
        update_data->peer_map_status = properties->peer_map_status;
        update_data->peer_map_progress_percentage = properties->peer_map_progress_percentage;
    }
    if (baseline_properties == 0 || (unsigned long)properties->available_multiplayer_map_mask != (unsigned long)baseline_properties->available_multiplayer_map_mask) {
        update_data->available_multiplayer_map_mask_updated = true;
        update_data->available_multiplayer_map_mask = properties->available_multiplayer_map_mask;
    }
    if (baseline_properties == 0 || (unsigned __int64)properties->peer_game_instance != (unsigned __int64)baseline_properties->peer_game_instance) {
        update_data->peer_game_instance_updated = true;
        update_data->peer_game_instance = properties->peer_game_instance;
    }
    if (baseline_properties == 0 || properties->peer_estimated_downstream_bandwidth_bps != baseline_properties->peer_estimated_downstream_bandwidth_bps || properties->peer_estimated_upstream_bandwidth_bps != baseline_properties->peer_estimated_upstream_bandwidth_bps ||
        properties->peer_upstream_estimate_is_reliable != baseline_properties->peer_upstream_estimate_is_reliable || properties->peer_nat_type != baseline_properties->peer_nat_type ||
        (long)properties->connectivity_badness_rating != (long)baseline_properties->connectivity_badness_rating || properties->host_badness_rating != baseline_properties->host_badness_rating ||
        properties->client_badness_rating != baseline_properties->client_badness_rating
        || memcmp(&properties->peer_connectivity, &baseline_properties->peer_connectivity, sizeof(properties->peer_connectivity)) != 0
        || properties->language != baseline_properties->language)
    {
        update_data->peer_properties_connection_updated = true;
        update_data->peer_estimated_downstream_bandwidth_bps.s_addr = properties->peer_estimated_downstream_bandwidth_bps;
        update_data->peer_estimated_upstream_bandwidth_bps.s_addr = properties->peer_estimated_upstream_bandwidth_bps;
        update_data->peer_upstream_estimate_is_reliable = properties->peer_upstream_estimate_is_reliable;
        update_data->peer_nat_type = properties->peer_nat_type;
        update_data->connectivity_badness_rating = properties->connectivity_badness_rating;
        update_data->host_badness_rating = properties->host_badness_rating;
        update_data->client_badness_rating = properties->client_badness_rating;
        memcpy(&update_data->peer_to_peer_connectivity_mask, &properties->peer_connectivity, sizeof(properties->peer_connectivity));
        update_data->peer_language = properties->language;
    }
    if (baseline_properties == 0 || properties->determinism_version != baseline_properties->determinism_version
        || properties->determinism_compatible_version != baseline_properties->determinism_compatible_version) {
        update_data->peer_properties_version_updated = true;
        update_data->determinism_version = properties->determinism_version;
        update_data->determinism_compatible_version = properties->determinism_compatible_version;
    }
    if (baseline_properties == 0 || (unsigned long)properties->flags.m_storage != (unsigned long)baseline_properties->flags.m_storage) {
        update_data->flags_updated = true;
        update_data->flags = properties->flags.m_storage;
    }
}

// @address 0x3dfbe8 ?clone_for_connect@c_network_session_membership@@QAA_NPBV1@PAVc_network_session@@@Z
bool c_network_session_membership::clone_for_connect(const c_network_session_membership *membership, c_network_session *network_session)
{
    bool success = true;
    unsigned long time = network_time_get();
    c_network_observer *observer = network_session->m_observer;
    memcpy(this, membership, sizeof(*this));
    m_session = network_session;
    m_shared_network_membership.update_number = 1;
    memset(&m_transmitted_shared_network_membership, 0, sizeof(m_transmitted_shared_network_membership));
    for (long peer_index = (this)->get_first_peer(); peer_index != -1;
        peer_index = (this)->get_next_peer(peer_index))
    {
        s_network_session_peer *peer = get_peer(peer_index);
        s_local_session_peer *transmitted = &m_local_peer_state[peer_index];
        peer->creation_timestamp = time;
        transmitted->peer_needs_reestablishment = 0;
        transmitted->membership_update_number = -1;
        if (transmitted->observer_channel_index != -1) {
            long observer_index = observer->allocate_observer(network_session->observer_owner(), &peer->secure_address);
            if (observer_index == -1)
                success = false;
        }
    }
    return success;
}

// @address 0x3e2180 ?commit_players@c_network_session_membership@@QAA_NXZ
bool c_network_session_membership::commit_players()
{
    bool result = true;
    if (m_needs_player_update) {
        c_network_session *network_session = m_session;
        if (network_session) {
            if (m_completed_first_player_update || !managed_session_is_master_session(network_session->managed_session_index()) || managed_session_count_master_sessions() == 1) {
                result = managed_session_synchronize_to_player_list(network_session->managed_session_index(), this);
                m_completed_first_player_update = true;
                m_needs_player_update = false;
            }
        }
    }
    return result;
}

static __forceinline unsigned __int64 network_session_membership_local_machine_nonce_get()
{
    if (!g_transport_security_globals.local_machine_nonce_valid) {
        g_transport_security_globals.local_machine_nonce = transport_secure_nonce_generate();
        g_transport_security_globals.local_machine_nonce_valid = true;
    }
    return g_transport_security_globals.local_machine_nonce;
}

// @address 0x3e1358 ?build_membership_update@c_network_session_membership@@QBAXPBUs_network_session_shared_membership@@0PAUs_network_message_membership_update@@@Z
void c_network_session_membership::build_membership_update(const s_network_session_shared_membership *membership,
    const s_network_session_shared_membership *baseline, s_network_message_membership_update *update) const
{
    unsigned long removed_peer_mask = 0;
    unsigned long changed_peer_mask = 0;
    c_network_session *network_session = m_session;
    memset(update, 0, sizeof(*update));
    managed_session_get_id(network_session->managed_session_index(), (s_transport_secure_identifier *)update);
    update->update_number = membership->update_number;
    update->incremental_update_number = -1;
    if (baseline != 0) {
        update->incremental_update_number = baseline->update_number;
        update->baseline_checksum = m_baseline_checksum;
    }
    unsigned long peer_bit = 1;
    for (long peer_index = 0; peer_index < 16; peer_index++, peer_bit <<= 1) {
        const s_network_session_peer *peer = &membership->peers[peer_index];
        const s_network_session_peer *previous_peer;
        if (baseline != 0 && BIT_VECTOR_TEST_FLAG(baseline->peer_valid_flags.m_storage, peer_index))
            previous_peer = &baseline->peers[peer_index];
        else
            previous_peer = 0;
        if (previous_peer != 0 && !BIT_VECTOR_TEST_FLAG(membership->peer_valid_flags.m_storage, peer_index)) {
            removed_peer_mask |= peer_bit;
            s_network_message_membership_update_peer *peer_update = &update->peer_updates[update->peer_update_count++];
            peer_update->peer_index = peer_index;
            peer_update->peer_update_type = _network_peer_update_type_clear;
            continue;
        }
        if (!BIT_VECTOR_TEST_FLAG(membership->peer_valid_flags.m_storage, peer_index))
            continue;
        bool info_updated = previous_peer == 0 || peer->network_version_number != previous_peer->network_version_number ||
            memcmp(&peer->secure_address, &previous_peer->secure_address, sizeof(peer->secure_address)) != 0 ||
            peer->party_nonce != previous_peer->party_nonce || peer->join_nonce != previous_peer->join_nonce ||
            peer->creation_timestamp != previous_peer->creation_timestamp;
        bool properties_updated = info_updated ||
            memcmp(&peer->properties, &previous_peer->properties, sizeof(peer->properties)) != 0;
        if (!info_updated && !properties_updated && peer->peer_connection_state == previous_peer->peer_connection_state)
            continue;
        s_network_message_membership_update_peer *peer_update = &update->peer_updates[update->peer_update_count++];
        peer_update->peer_index = peer_index;
        peer_update->peer_update_type = _network_peer_update_type_set;
        peer_update->peer_connection_state = (e_network_session_peer_state)peer->peer_connection_state;
        peer_update->peer_info_updated = info_updated;
        if (info_updated) {
            peer_update->network_version_number = peer->network_version_number;
            peer_update->peer_address = peer->secure_address;
            changed_peer_mask |= peer_bit;
            peer_update->party_nonce = peer->party_nonce;
            peer_update->join_nonce = peer->join_nonce;
            peer_update->creation_timestamp = (long)peer->creation_timestamp;
        }
        peer_update->peer_properties_updated = properties_updated;
        if (properties_updated)
            build_peer_properties_update(&peer->properties, info_updated ? 0 : &previous_peer->properties, &peer_update->properties_update);
    }
    for (long player_index = 0; player_index < 16; player_index++) {
        const s_network_session_player *player = &membership->players[player_index];
        const s_network_session_player *previous_player;
        if (baseline != 0 && BIT_VECTOR_TEST_FLAG(baseline->player_valid_flags.m_storage, player_index))
            previous_player = &baseline->players[player_index];
        else previous_player = 0;
        unsigned long peer_mask = 1 << player->peer_index;
        if (previous_player != 0 && !BIT_VECTOR_TEST_FLAG(membership->player_valid_flags.m_storage, player_index)) {
            if ((peer_mask & removed_peer_mask) != 0 || (peer_mask & changed_peer_mask) != 0)
                continue;
            s_network_message_membership_update_player *player_update = &update->player_updates[update->player_update_count++];
            player_update->player_index = player_index;
            player_update->player_update_type = _network_player_update_type_clear;
            continue;
        }
        if (!BIT_VECTOR_TEST_FLAG(membership->player_valid_flags.m_storage, player_index))
            continue;
        if (previous_player != 0 && (peer_mask & changed_peer_mask) == 0) {
            if (memcmp(player, previous_player, sizeof(*player)) == 0)
                continue;
        }
        s_network_message_membership_update_player *player_update = &update->player_updates[update->player_update_count++];
        player_update->player_index = player_index;
        player_update->player_update_type = _network_player_update_type_set;
        bool location_updated = previous_player == 0 || (peer_mask & changed_peer_mask) != 0 ||
            memcmp(&player->player_identifier.identifier, &previous_player->player_identifier.identifier, sizeof(player->player_identifier.identifier)) != 0 ||
            player->peer_index != previous_player->peer_index ||
            player->peer_user_index != previous_player->peer_user_index ||
            player->player_sequence_number != previous_player->player_sequence_number ||
            player->player_occupies_a_public_slot != previous_player->player_occupies_a_public_slot;
        player_update->player_location_updated = location_updated;
        if (location_updated) {
            player_update->player_identifier = player->player_identifier;
            player_update->peer_index = (short)player->peer_index;
            player_update->peer_user_index = (short)player->peer_user_index;
            player_update->player_sequence_number = player->player_sequence_number;
            player_update->player_occupies_a_public_slot = player->player_occupies_a_public_slot;
        }
        bool properties_updated = location_updated ||
            player->player_update_number != previous_player->player_update_number ||
            player->controller_index != previous_player->controller_index ||
            memcmp(&player->player_data, &previous_player->player_data, sizeof(player->player_data)) != 0 ||
            (unsigned long)player->player_voice_settings != (unsigned long)previous_player->player_voice_settings;
        player_update->player_properties_updated = properties_updated;
        if (properties_updated) {
            player_update->player_update_number = player->player_update_number;
            player_update->controller_index = player->controller_index;
            player_update->player_data = player->player_data;
            player_update->player_voice_settings = (unsigned long)player->player_voice_settings;
        }
    }
    if (baseline == 0 || membership->player_sequence_number != baseline->player_sequence_number) {
        update->player_sequence_number_updated = true;
        update->player_sequence_number = membership->player_sequence_number;
    }
    if (baseline == 0 || membership->leader_peer_index != baseline->leader_peer_index) {
        update->leader_updated = true;
        update->leader_peer_index = membership->leader_peer_index;
    }
    if (baseline == 0 || membership->host_peer_index != baseline->host_peer_index) {
        update->host_updated = true;
        update->host_peer_index = membership->host_peer_index;
    }
    if (baseline == 0 || membership->private_slot_count != baseline->private_slot_count ||
        membership->public_slot_count != baseline->public_slot_count ||
        membership->friends_only != baseline->friends_only ||
        membership->are_slots_locked != baseline->are_slots_locked) {
        update->slot_counts_updated = true;
        update->private_slot_count = membership->private_slot_count;
        update->public_slot_count = membership->public_slot_count;
        update->friends_only = membership->friends_only;
        update->are_slots_locked = membership->are_slots_locked;
    }
    update->checksum = (long)fast_checksum<s_network_session_shared_membership>(-1, membership);
}

// @address 0x3e1a10 ?handle_membership_update@c_network_session_membership@@QAA_NPBUs_network_message_membership_update@@@Z
bool c_network_session_membership::handle_membership_update(const s_network_message_membership_update * message)
{
    c_network_session *network_session = m_session;
    bool failure = false;
    s_transport_secure_address host_address;
    host_address.ina[0] = 0;
    memset(host_address.ina + 1, 0, sizeof(host_address) - 1);
    if (m_shared_network_membership.host_peer_index != -1)
        memcpy(&host_address, get_peer_address(m_shared_network_membership.host_peer_index), sizeof(host_address));

    if (message->incremental_update_number == -1) {
        reset_membership();
        m_has_received_a_membership_update = true;
    } else if (message->incremental_update_number != m_shared_network_membership.update_number) {
        failure = true;
    } else {
            for (long player_index = 0; player_index < message->player_update_count; ++player_index) {
                const s_network_message_membership_update_player *player = &message->player_updates[player_index];
                if (is_player_valid(player->player_index)) {
                    if (player->player_update_type == _network_player_update_type_clear || player->player_location_updated)
                        remove_player_internal(player->player_index);
                }
            }
            for (long peer_index = 0; peer_index < message->peer_update_count; ++peer_index) {
                const s_network_message_membership_update_peer *peer = &message->peer_updates[peer_index];
                if (is_peer_valid(peer->peer_index)) {
                    long observer_channel = m_local_peer_state[peer->peer_index].observer_channel_index;
                    if (peer->peer_update_type == _network_peer_update_type_clear) {
                        if (observer_channel != -1 && network_session->m_session_class == _network_session_class_xbox_live)
                            network_session->m_observer->quality_statistics_notify_peer_left_gracefully(network_session->observer_owner(), observer_channel); // TU2
                    }
                    if (peer->peer_update_type == _network_peer_update_type_clear || peer->peer_info_updated) {
                        s_network_session_peer *session_peer = &m_shared_network_membership.peers[peer->peer_index];
                        for (long user_index = 0; user_index < 4; ++user_index) {
                            if (session_peer->user_player_indices[user_index] != -1)
                                remove_player_internal(session_peer->user_player_indices[user_index]);
                        }
                        remove_peer_internal(peer->peer_index);
                        if (peer->peer_index == m_local_peer_index)
                            m_local_peer_index = -1;
                    }
                }
            }
    }

    if (message->slot_counts_updated) {
        m_shared_network_membership.are_slots_locked = message->are_slots_locked;
        bool friends_only = message->friends_only;
        long private_slot_count = message->public_slot_count;
        long public_slot_count = message->private_slot_count;
        m_shared_network_membership.friends_only = friends_only;
        m_shared_network_membership.public_slot_count = private_slot_count;
        m_shared_network_membership.private_slot_count = public_slot_count;
        // match: 0x3e1a10: volatile reloads the just-stored count instead of forwarding the register
        volatile long *private_slot_count_field = &m_shared_network_membership.private_slot_count;
        if (get_session() != 0)
            managed_session_modify_slot_counts(
                get_session()->managed_session_index(), *private_slot_count_field,
                private_slot_count, friends_only, m_shared_network_membership.are_slots_locked);
        increment_update();
    }

    if (!failure) {
        m_shared_network_membership.update_number = message->update_number;
        ++m_local_membership_update_number;
        for (long peer_index = 0; !failure && peer_index < message->peer_update_count; ++peer_index) {
            const s_network_message_membership_update_peer *peer = &message->peer_updates[peer_index];
            if (peer->peer_update_type != _network_peer_update_type_set)
                continue;
            long peer_index_value = peer->peer_index;
            if (peer->peer_info_updated) {
                if (!add_peer_internal(peer_index_value, (e_network_session_peer_state)peer->peer_connection_state,
                        peer->network_version_number, (const s_transport_secure_address *)&peer->peer_address,
                        peer->party_nonce, peer->join_nonce, peer->creation_timestamp))
                    failure = true;
            } else {
                m_shared_network_membership.peers[peer_index_value].peer_connection_state = (e_network_session_peer_state)peer->peer_connection_state;
            }
            if (!failure) {
                if (peer->peer_properties_updated) {
                    s_network_session_peer *session_peer = &m_shared_network_membership.peers[peer_index_value];
                    apply_peer_properties_update(&session_peer->properties, &peer->properties_update);
                    long observer_channel = m_local_peer_state[peer_index_value].observer_channel_index;
                    if (observer_channel != -1) {
                        if (!g_network_configuration.observer.disable_bad_client_anticheating)
                            network_session->m_observer->observer_channel_set_observer_is_bad_client(
                                observer_channel, network_owner_entry_is_pending(this, peer_index_value));
                        network_session->m_observer->observer_channel_set_peer_properties(observer_channel,
                            session_peer->properties.peer_estimated_downstream_bandwidth_bps, session_peer->properties.peer_estimated_upstream_bandwidth_bps);
                    }
                }
            }
        }
    }

    if (!failure) {
        for (long player_index = 0; player_index < message->player_update_count; ++player_index) {
            const s_network_message_membership_update_player *player = &message->player_updates[player_index];
            if (player->player_update_type != _network_player_update_type_set)
                continue;
            long player_index_value = player->player_index;
            if (player->player_location_updated)
                add_player_internal(player_index_value, (const s_player_identifier *)player->player_identifier.identifier,
                    (short)player->peer_index, (short)player->peer_user_index, player->player_sequence_number, player->player_occupies_a_public_slot);
            if (player->player_properties_updated) {
                set_player_properties(player_index_value, player->player_update_number, (e_controller_index)player->controller_index,
                    &player->player_data.client, player->player_voice_settings);
                memcpy(&m_shared_network_membership.players[player_index_value].player_data.host,
                    player->player_data.host.data, sizeof(player->player_data.host.data));
                increment_update();
            }
        }
        if (message->player_sequence_number_updated)
            m_shared_network_membership.player_sequence_number = message->player_sequence_number;
        if (message->leader_updated) {
            if (is_peer_valid(message->leader_peer_index))
                m_shared_network_membership.leader_peer_index = message->leader_peer_index;
            else
                failure = true;
        }
        if (message->host_updated) {
            if (is_peer_valid(message->host_peer_index))
                m_shared_network_membership.host_peer_index = message->host_peer_index;
            else
                failure = true;
        }
    }

    if (!failure) {
        if (m_local_peer_index == -1) {
            for (long peer_index = 0; peer_index < 16; ++peer_index) {
                if (is_peer_valid(peer_index) && transport_secure_address_compare(&m_shared_network_membership.peers[peer_index].secure_address,
                    &g_transport_security_globals.local_secure_address)) {
                    m_local_peer_index = peer_index;
                    break;
                }
            }
        }
        if (m_local_peer_index == -1 || !is_peer_valid(m_local_peer_index))
            failure = true;
    }

    if (!failure) {
        if (m_shared_network_membership.host_peer_index == -1 || !is_peer_valid(m_shared_network_membership.host_peer_index))
            failure = true;
        m_shared_network_membership.update_number = message->update_number;
    }

    if (!failure) {
        if (fast_checksum(-1, (const s_network_session_shared_membership *)&m_shared_network_membership.update_number) != message->checksum)
            failure = true;
    }

    if (!failure && network_session != 0) {
        m_needs_player_update = true;
        failure = !commit_players();
    }

    if (failure) {
        reset_membership();
        m_shared_network_membership.host_peer_index = 0;
        unsigned long start_time = network_time_get();
        add_peer_internal(0, _network_session_peer_state_established, 0, &host_address, 0, 0, start_time);
        m_local_peer_index = 1;
        start_time = network_time_get();
        unsigned __int64 local_machine_nonce = network_session_membership_local_machine_nonce_get();
        add_peer_internal(1, _network_session_peer_state_established, (long)(unsigned long)(local_machine_nonce & 0xffffffff),
            &g_transport_security_globals.local_secure_address, 0, 0, start_time);
        if (network_session != 0)
            network_session->disband_and_reestablish_as_host(network_session->m_session_type == _network_session_type_group);
    }
    return !failure;
}
