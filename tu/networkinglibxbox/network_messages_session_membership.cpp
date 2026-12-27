// OBJ: from the records 0x3f0ea8 0x3f14d8 0x3f1f08 0x3f21a8 0x3f2538 0x3f2578 0x3f2608 0x3f2658 0x3f2700 0x3f2780 0x3f28c8 0x3f2920 0x3f29d8 0x3f2a18 0x3f2ac8 0x3f2b38 0x3f2c70
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x409bb0 ?encode@c_network_message_membership_update@@SAXPAVc_bitstream@@JPBX@Z
// @address 0x3df2a0 ?player_configuration_host_encode@@YAXPAVc_bitstream@@PBUs_player_configuration_from_host@@W4e_player_configuration_encoding_type@@@Z
// @address 0x40b240 ?encode@c_network_message_delegate_leadership@@SAXPAVc_bitstream@@JPBX@Z
// @address 0x40b310 ?encode@c_network_message_boot_machine@@SAXPAVc_bitstream@@JPBX@Z
// @address 0x40b408 ?encode@c_network_message_player_add@@SAXPAVc_bitstream@@JPBX@Z
// @address 0x40b5d0 ?encode@c_network_message_player_refuse@@SAXPAVc_bitstream@@JPBX@Z
// @address 0x40b6e0 ?encode@c_network_message_player_remove@@SAXPAVc_bitstream@@JPBX@Z
// @address 0x40b7d0 ?encode@c_network_message_player_properties@@SAXPAVc_bitstream@@JPBX@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x231e28 ?read_bits_internal@c_bitstream@@AAAXPAEJ@Z
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
// @address 0x3dee70 ?player_configuration_client_decode@@YA_NPAVc_bitstream@@PAUs_player_configuration_from_client@@W4e_player_configuration_encoding_type@@@Z
// @address 0x3df3c8 ?player_configuration_host_decode@@YA_NPAVc_bitstream@@PAUs_player_configuration_from_host@@W4e_player_configuration_encoding_type@@@Z
// @address 0x231518 ?read_string_wchar@c_bitstream@@QAAXPBDPAGJ@Z
// @address 0x231d70 ?write_bits_internal@c_bitstream@@AAAXPBEJ@Z
#include "memory/bitstream.h"
#include "memory/bitstream_wide_strings.h"
#include <stddef.h>
#include "networking/messages/network_messages_session_membership.h"
#include "networking/network_game_definitions.h"
#include "networking/player_configuration_encoding_types.h"
#include "networking/messages/network_message_type_collection.h"
#include "networking/network_globals.h"
#include "cseries/cseries.h"
#include "networking/session/network_session_peer_properties_status_flags_types.h"
#include "networking/session/network_session_peer_state_types.h"
#include "shell/shell_types.h"

// the 64-bit window internals (no name in the March 2007 build)

void c_network_message_delegate_leadership::encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_delegate_leadership *message = (const s_network_message_delegate_leadership *)message_storage;
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_raw_data("desired-leader-address", &message->desired_leader_address, 288);
}

void c_network_message_boot_machine::encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_boot_machine *message = (const s_network_message_boot_machine *)message_storage;
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("reason", message->boot_reason, 4);
    packet->write_raw_data("boot-peer-address", &message->boot_peer_address, 288);
}

void c_network_message_player_refuse::encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_player_refuse *message = (const s_network_message_player_refuse *)message_storage;
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_raw_data("player-identifier", &message->player_identifier, 64);
    packet->write_integer("user-index", message->user_index, 2);
    packet->write_integer("refuse-reason", message->refuse_reason, 5);
}

void c_network_message_player_remove::encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_player_remove *message = (const s_network_message_player_remove *)message_storage;
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("user-index", message->user_index, 2);
}

void c_network_message_player_add::encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_player_add *message = (const s_network_message_player_add *)message_storage;
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("user-index", message->user_index, 2);
    packet->write_raw_data("player-identifier", &message->player_identifier, 64);
    packet->write_integer("player-update-number", message->player_update_number, 32);
    packet->write_integer("controller-index", message->controller_index, 2);
    player_configuration_client_encode(
        packet, (const s_network_game_definitions_client_configuration *)&message->player_data_from_client, _player_configuration_encoding_type_full);
    packet->write_integer("player-voice", message->player_voice_settings, 32);
}

void c_network_message_player_properties::encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_player_properties *message = (const s_network_message_player_properties *)message_storage;
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("user-index", message->user_index, 2);
    packet->write_integer("player-update-number", message->player_update_number, 32);
    packet->write_integer("controller-index", message->controller_index, 2);
    player_configuration_client_encode(
        packet, (const s_network_game_definitions_client_configuration *)&message->player_data_from_client, _player_configuration_encoding_type_full);
    packet->write_integer("player-voice", message->player_voice_settings, 32);
}

static __forceinline bool bitstream_overflowed(c_bitstream *stream)
{
    bool overflowed = stream->m_bitstream_data.current_memory_bit_position > (stream->m_data_size_bytes << 3);
    if (stream->m_data_error_detected)
        overflowed = true;
    return overflowed;
}

typedef char membership_decode_peer_peer_name_offset[(offsetof(s_network_message_membership_update_peer, properties_update.peer_name) == 0x5a) ? 1 : -1];
typedef char membership_decode_peer_peer_game_instance_offset[(offsetof(s_network_message_membership_update_peer, properties_update.peer_game_instance) == 0xe0) ? 1 : -1];

typedef char membership_decode_player_number_offset[(offsetof(s_network_message_membership_update_player, player_sequence_number) == 0x18) ? 1 : -1];

// @address 0x40a1e0 ?decode@c_network_message_membership_update@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_membership_update::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_membership_update *message = (s_network_message_membership_update *)message_storage;
    bool valid = true;
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->update_number = packet->read_integer("update-number", 32);
    if (packet->read_bool("complete-update"))
    {
        message->incremental_update_number = -1;
    }
    else
    {
        message->incremental_update_number = packet->read_integer("incremental-update-number", 32);
        message->baseline_checksum = packet->read_integer("baseline-checksum", 32);
    }
    message->peer_update_count = (short)packet->read_integer("peer-count", 5);
    message->player_update_count = (short)packet->read_integer("player-count", 5);
    if (message->peer_update_count >= 0 && message->peer_update_count <= 32 && message->player_update_count >= 0 && message->player_update_count <= 32)
    {
        for (long peer_index = 0; peer_index < message->peer_update_count; peer_index++)
        {
            s_network_message_membership_update_peer *peer = &message->peer_updates[peer_index];
            peer->peer_index = packet->read_integer("peer-index", 4);
            peer->peer_update_type = packet->read_integer("peer-update-type", 1);
            valid = valid && peer->peer_index >= 0 && peer->peer_index < 16;
            valid = valid && peer->peer_update_type >= 0 && peer->peer_update_type < k_network_peer_update_type_count;
            if (peer->peer_update_type == _network_peer_update_type_set)
            {
                peer->peer_connection_state = packet->read_integer("peer-connection-state", 4);
                valid = valid && peer->peer_connection_state >= 0 && peer->peer_connection_state < k_network_session_peer_state_count;
                peer->peer_info_updated = packet->read_bool("peer-info-updated");
                if (peer->peer_info_updated)
                {
                    packet->read_raw_data("peer-address", &peer->peer_address, 288);
                    packet->read_raw_data("peer-party-nonce", &peer->party_nonce, 64);
                    packet->read_raw_data("peer-join-nonce", &peer->join_nonce, 64);
                    peer->network_version_number = packet->read_integer("network-version-number", 32);
                    peer->creation_timestamp = packet->read_integer("peer-creation-timestamp", 32);
                }
                peer->peer_properties_updated = packet->read_bool("peer-properties-updated");
                if (peer->peer_properties_updated)
                {
                    peer->properties_update.peer_properties_name_updated = packet->read_bool("peer-name-updated");
                    if (peer->properties_update.peer_properties_name_updated)
                    {
                        packet->read_string_wchar("peer-name", peer->properties_update.peer_name, 16);
                        packet->read_string_wchar("peer-session-name", peer->properties_update.peer_session_name, 32);
                    }
                    peer->properties_update.has_hard_drive = packet->read_bool("has-hard-drive");
                    peer->properties_update.ready_hopper_identifier = (unsigned short)packet->read_integer("ready-hopper-id", 16);
                    peer->properties_update.game_start_error = packet->read_integer("game-start-error", 6);
                    peer->properties_update.peer_map_id_updated = packet->read_bool("peer-map-id-updated");
                    if (peer->properties_update.peer_map_id_updated)
                        peer->properties_update.peer_map_id = packet->read_integer("peer-map-id", 32);
                    peer->properties_update.peer_properties_map_updated = packet->read_bool("peer-map-updated");
                    if (peer->properties_update.peer_properties_map_updated)
                    {
                        peer->properties_update.peer_map_status = packet->read_integer("peer-map-status", 3);
                        peer->properties_update.peer_map_progress_percentage = packet->read_integer("peer-map-progress-percentage", 7);
                        valid = valid && peer->properties_update.peer_map_status >= 0 && peer->properties_update.peer_map_status < k_network_session_map_status_count;
                        valid = valid && peer->properties_update.peer_map_progress_percentage >= 0 && peer->properties_update.peer_map_progress_percentage <= 100;
                    }
                    peer->properties_update.peer_game_instance_updated = packet->read_bool("peer-game-instance-updated");
                    if (peer->properties_update.peer_game_instance_updated)
                    {
                        if (packet->read_bool("peer-game-instance-exists"))
                            packet->read_raw_data("peer-game-instance", &peer->properties_update.peer_game_instance, 64);
                        else
                            peer->properties_update.peer_game_instance = -1;
                    }
                    peer->properties_update.available_multiplayer_map_mask_updated = packet->read_bool("available-multiplayer-map-mask-updated");
                    if (peer->properties_update.available_multiplayer_map_mask_updated)
                        peer->properties_update.available_multiplayer_map_mask = packet->read_integer("available-multiplayer-map-mask", 32);
                    peer->properties_update.peer_properties_connection_updated = packet->read_bool("peer-connection-updated");
                    if (peer->properties_update.peer_properties_connection_updated)
                    {
                        read_bytes32(packet, peer->properties_update.peer_estimated_downstream_bandwidth_bps.bytes);
                        read_bytes32(packet, peer->properties_update.peer_estimated_upstream_bandwidth_bps.bytes);
                        peer->properties_update.peer_upstream_estimate_is_reliable = packet->read_bool("peer-upstream-estimate-is-reliable");
                        peer->properties_update.peer_nat_type = packet->read_integer("nat-type", 2);
                        peer->properties_update.connectivity_badness_rating = packet->read_integer("connectivity-badness-rating", 7);
                        peer->properties_update.host_badness_rating = packet->read_integer("host-badness-rating", 7);
                        peer->properties_update.client_badness_rating = packet->read_integer("client-badness-rating", 7);
                        peer->properties_update.peer_language = packet->read_integer("language", 4);
                        valid = valid && peer->properties_update.connectivity_badness_rating >= 0 && peer->properties_update.connectivity_badness_rating <= 100;
                        valid = valid && peer->properties_update.host_badness_rating >= 0 && peer->properties_update.host_badness_rating <= 100;
                        valid = valid && peer->properties_update.client_badness_rating >= 0 && peer->properties_update.client_badness_rating <= 100;
                        peer->properties_update.peer_to_peer_connectivity_mask = (unsigned short)packet->read_integer("peer-connectivity-mask", 16);
                        peer->properties_update.peer_to_peer_probed_mask = (unsigned short)packet->read_integer("peer-probe-mask", 16);
                        peer->properties_update.latency_minimum_msec = packet->read_integer("peer-latency-min", 11);
                        peer->properties_update.latency_estimate_msec = packet->read_integer("peer-latency-est", 11);
                        peer->properties_update.latency_maximum_msec = packet->read_integer("peer-latency-max", 11);
                        valid = valid && peer->properties_update.latency_minimum_msec >= 0 && peer->properties_update.latency_minimum_msec <= 2000;
                        valid = valid && peer->properties_update.latency_estimate_msec >= 0 && peer->properties_update.latency_estimate_msec <= 2000;
                        valid = valid && peer->properties_update.latency_maximum_msec >= 0 && peer->properties_update.latency_maximum_msec <= 2000;
                    }
                    peer->properties_update.peer_properties_version_updated = packet->read_bool("peer-properties-version-updated");
                    if (peer->properties_update.peer_properties_version_updated)
                    {
                        peer->properties_update.determinism_version = packet->read_integer("determinism-version", 8);
                        peer->properties_update.determinism_compatible_version = packet->read_integer("determinism-compatible-version", 8);
                    }
                    peer->properties_update.flags_updated = packet->read_bool("flags-updated");
                    if (peer->properties_update.flags_updated)
                    {
                        peer->properties_update.flags = packet->read_integer("flags", 17);
                        valid = valid && (((peer->properties_update.flags & ~0x1ffff) == 0) & FLAG(_network_session_peer_properties_status_game_stats_written_bit));
                    }
                }
            }
        }
        for (long player_index = 0; player_index < message->player_update_count; player_index++)
        {
            s_network_message_membership_update_player *player = &message->player_updates[player_index];
            player->player_index = packet->read_integer("player-index", 4);
            player->player_update_type = packet->read_integer("update-type", 1);
            valid = valid && player->player_index >= 0 && player->player_index < 16;
            valid = valid && player->player_update_type >= 0 && player->player_update_type < k_network_player_update_type_count;
            if (player->player_update_type == _network_player_update_type_set)
            {
                player->player_location_updated = packet->read_bool("player-location-updated");
                if (player->player_location_updated)
                {
                    packet->read_raw_data("identifier", &player->player_identifier, 64);
                    player->peer_index = (unsigned short)packet->read_integer("peer-index", 4);
                    player->peer_user_index = (unsigned short)packet->read_integer("peer-user-index", 2);
                    player->player_sequence_number = packet->read_integer("player-addition-number", 20);
                    player->player_occupies_a_public_slot = packet->read_bool("player-occupies-a-public-slot");
                    valid = valid && (short)player->peer_index >= 0 && (short)player->peer_index < 16;
                    valid = valid && (short)player->peer_user_index >= 0 && (short)player->peer_user_index < 4;
                }
                player->player_properties_updated = packet->read_bool("player-properties-updated");
                if (player->player_properties_updated)
                {
                    player->player_update_number = packet->read_integer("player-update-number", 32);
                    player->controller_index = packet->read_integer("controller-index", 3) - 1;
                    bool client_valid = player_configuration_client_decode(
                        packet, &player->player_data.client, _player_configuration_encoding_type_full);
                    valid = valid && client_valid;
                    bool host_valid = player_configuration_host_decode(
                        packet, &player->player_data.host, _player_configuration_encoding_type_full);
                    valid = valid && host_valid;
                    player->player_voice_settings = packet->read_integer("player-voice", 32);
                }
            }
        }
    }
    else
    {
        valid = false;
    }
    message->player_sequence_number_updated = packet->read_bool("player-addition-number-updated");
    if (message->player_sequence_number_updated)
        message->player_sequence_number = packet->read_integer("player-addition-number", 20);
    message->leader_updated = packet->read_bool("leader-updated");
    if (message->leader_updated)
        message->leader_peer_index = packet->read_integer("leader-peer_index", 4);
    message->host_updated = packet->read_bool("host-updated");
    if (message->host_updated)
        message->host_peer_index = packet->read_integer("host-peer_index", 4);
    message->slot_counts_updated = packet->read_bool("slot-counts-updated");
    if (message->slot_counts_updated)
    {
        message->private_slot_count = packet->read_integer("private-slot-count", 5);
        message->public_slot_count = packet->read_integer("public-slot-count", 5);
        message->friends_only = packet->read_bool("friends-only");
        message->are_slots_locked = packet->read_bool("are-slots-locked");
    }
    message->checksum = packet->read_integer("checksum", 32);
    valid = valid && !bitstream_overflowed(packet);
    valid = valid && (message->incremental_update_number == -1 || message->incremental_update_number < message->update_number);
    return valid;
}

// @address 0x40ac10 ?encode@c_network_message_peer_properties@@SAXPAVc_bitstream@@JPBX@Z
void c_network_message_peer_properties::encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_peer_properties *message = (const s_network_message_peer_properties *)message_storage;
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_raw_data("secure-address", &message->secure_address, 288);
    packet->write_string_wchar("peer-name", (const unsigned short *)message->properties.peer_name, 16);
    packet->write_string_wchar("peer-session-name", (const unsigned short *)message->properties.peer_session_name, 32);
    packet->write_bool("peer-has-hard-drive", message->properties.has_hard_drive);
    packet->write_integer("ready-hopper-id", message->properties.ready_hopper_identifier, 16);
    packet->write_integer("game-start-error", message->properties.game_start_error, 6);
    packet->write_integer("peer-map-id", message->properties.peer_map_id, 32);
    packet->write_integer("peer-map-status", message->properties.peer_map_status, 3);
    packet->write_integer("peer-map-progress-percentage", message->properties.peer_map_progress_percentage, 7);
    packet->write_integer("available-multiplayer-map-mask", message->properties.available_multiplayer_map_mask, 32);
    packet->write_raw_data("peer-game-instance", &message->properties.peer_game_instance, 64);
    packet->write_raw_data("peer-estimated-downstream-bandwidth-bps", &message->properties.peer_estimated_downstream_bandwidth_bps, 32);
    packet->write_raw_data("peer-estimated-upstream-bandwidth-bps", &message->properties.peer_estimated_upstream_bandwidth_bps, 32);
    packet->write_bool("peer-upstream-estimate-is-reliable", message->properties.peer_upstream_estimate_is_reliable);
    packet->write_integer("connectivity-badness-rating", message->properties.connectivity_badness_rating, 7);
    packet->write_integer("host-badness-rating", message->properties.host_badness_rating, 7);
    packet->write_integer("client-badness-rating", message->properties.client_badness_rating, 7);
    packet->write_integer("nat-type", message->properties.peer_nat_type, 2);
    packet->write_integer("peer-connectivity-mask", message->properties.peer_connectivity.peer_to_peer_connectivity_mask, 16);
    packet->write_integer("peer-probe-mask", message->properties.peer_connectivity.peer_to_peer_probed_mask, 16);
    packet->write_integer("peer-latency-min", message->properties.peer_connectivity.latency_minimum_msec, 11);
    packet->write_integer("peer-latency-est", message->properties.peer_connectivity.latency_estimate_msec, 11);
    packet->write_integer("peer-latency-max", message->properties.peer_connectivity.latency_maximum_msec, 11);
    packet->write_integer("language", message->properties.language, 4);
    packet->write_integer("determinism-version", message->properties.determinism_version, 8);
    packet->write_integer("determinism-compatible-version", message->properties.determinism_compatible_version, 8);
    packet->write_integer("flags", message->properties.flags.get_unsafe(), 17);
}

// @address 0x40aeb0 ?decode@c_network_message_peer_properties@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_peer_properties::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_peer_properties *out = (s_network_message_peer_properties *)message_storage;
    packet->read_raw_data("session-id", (void *)&out->session_id, 64);
    packet->read_raw_data("secure-address", (void *)&out->secure_address, 288);
    packet->read_string_wchar("peer-name", (unsigned short *)out->properties.peer_name, 16);
    packet->read_string_wchar("peer-session-name", (unsigned short *)out->properties.peer_session_name, 32);
    out->properties.has_hard_drive = packet->read_bool("peer-has-hard-drive");
    out->properties.ready_hopper_identifier = packet->read_integer("ready-hopper-id", 16);
    out->properties.game_start_error = packet->read_integer("game-start-error", 6);
    out->properties.peer_map_id = packet->read_integer("peer-map-id", 32);
    out->properties.peer_map_status = packet->read_integer("peer-map-status", 3);
    out->properties.peer_map_progress_percentage = packet->read_integer("peer-map-progress-percentage", 7);
    out->properties.available_multiplayer_map_mask = packet->read_integer("available-multiplayer-map-mask", 32);
    packet->read_raw_data("peer-game-instance", (void *)&out->properties.peer_game_instance, 64);
    read_bytes32(packet, (unsigned char *)&out->properties.peer_estimated_downstream_bandwidth_bps);
    read_bytes32(packet, (unsigned char *)&out->properties.peer_estimated_upstream_bandwidth_bps);
    out->properties.peer_upstream_estimate_is_reliable = packet->read_bool("peer-upstream-estimate-is-reliable");
    out->properties.connectivity_badness_rating = packet->read_integer("connectivity-badness-rating", 7);
    out->properties.host_badness_rating = packet->read_integer("host-badness-rating", 7);
    out->properties.client_badness_rating = packet->read_integer("client-badness-rating", 7);
    out->properties.peer_nat_type = packet->read_integer("nat-type", 2);
    out->properties.peer_connectivity.peer_to_peer_connectivity_mask = (short)packet->read_integer("peer-connectivity-mask", 16);
    out->properties.peer_connectivity.peer_to_peer_probed_mask = (short)packet->read_integer("peer-probe-mask", 16);
    out->properties.peer_connectivity.latency_minimum_msec = packet->read_integer("peer-latency-min", 11);
    out->properties.peer_connectivity.latency_estimate_msec = packet->read_integer("peer-latency-est", 11);
    out->properties.peer_connectivity.latency_maximum_msec = packet->read_integer("peer-latency-max", 11);
    out->properties.language = packet->read_integer("language", 4);
    out->properties.determinism_version = packet->read_integer("determinism-version", 8);
    out->properties.determinism_compatible_version = packet->read_integer("determinism-compatible-version", 8);
    out->properties.flags.set_unsafe(packet->read_integer("flags", 17));
    bool valid = true;
    valid = valid && !bitstream_overflowed(packet);
    valid = valid && out->properties.connectivity_badness_rating >= 0 && out->properties.connectivity_badness_rating <= 100;
    valid = valid && out->properties.host_badness_rating >= 0 && out->properties.host_badness_rating <= 100;
    valid = valid && out->properties.client_badness_rating >= 0 && out->properties.client_badness_rating <= 100;
    valid = valid && out->properties.peer_map_status >= 0 && out->properties.peer_map_status < k_network_session_map_status_count;
    valid = valid && out->properties.peer_map_progress_percentage >= 0 && out->properties.peer_map_progress_percentage <= 100;
    valid = valid && (((out->properties.flags.get_unsafe() & ~0x1ffff) == 0) & FLAG(_network_session_peer_properties_status_game_stats_written_bit));
    return valid;
}

// @address 0x40b280 ?decode@c_network_message_delegate_leadership@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_delegate_leadership::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_delegate_leadership *out = (s_network_message_delegate_leadership *)message_storage;
    packet->read_raw_data("session-id", (void *)&out->session_id, 64);
    packet->read_raw_data("desired-leader-address", (void *)&out->desired_leader_address, 288);
    bool success = true;
    success = success && !bitstream_overflowed(packet);
    return success;
}

// @address 0x40b360 ?decode@c_network_message_boot_machine@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_boot_machine::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_boot_machine *out = (s_network_message_boot_machine *)message_storage;
    packet->read_raw_data("session-id", (void *)&out->session_id, 64);
    out->boot_reason = packet->read_integer("reason", 4);
    packet->read_raw_data("boot-peer-address", (void *)&out->boot_peer_address, 288);
    bool success = true;
    success = success && !bitstream_overflowed(packet);
    return success;
}

// @address 0x40b488 ?decode@c_network_message_player_add@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_player_add::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_player_add *message = (s_network_message_player_add *)message_storage;
    bool success = true;
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->user_index = packet->read_integer("user-index", 2);
    packet->read_raw_data("player-identifier", &message->player_identifier, 64);
    message->player_update_number = packet->read_integer("player-update-number", 32);
    message->controller_index = packet->read_integer("controller-index", 2);
    success = success &&
        player_configuration_client_decode(
            packet, &message->player_data_from_client, _player_configuration_encoding_type_full);
    message->player_voice_settings = packet->read_integer("player-voice", 32);
    success = success && !bitstream_overflowed(packet);
    success = success && message->user_index >= 0 && message->user_index < 4;
    success = success && message->controller_index >= 0 && message->controller_index < k_number_of_controllers;
    return success;
}

// @address 0x40b628 ?decode@c_network_message_player_refuse@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_player_refuse::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_player_refuse *out = (s_network_message_player_refuse *)message_storage;
    packet->read_raw_data("session-id", (void *)&out->session_id, 64);
    packet->read_raw_data("player-identifier", (void *)&out->player_identifier, 64);
    out->user_index = packet->read_integer("user-index", 2);
    out->refuse_reason = packet->read_integer("refuse-reason", 5);
    bool success = true;
    success = success && !bitstream_overflowed(packet);
    return success;
}

// @address 0x40b720 ?decode@c_network_message_player_remove@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_player_remove::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_player_remove *message = (s_network_message_player_remove *)message_storage;
    bool success = true;
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->user_index = packet->read_integer("user-index", 2);
    success = success && !bitstream_overflowed(packet);
    success = success && message->user_index >= 0 && message->user_index < 4;
    return success;
}

// @address 0x40b840 ?decode@c_network_message_player_properties@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_player_properties::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_player_properties *message = (s_network_message_player_properties *)message_storage;
    bool success = true;
    packet->read_raw_data("session-id", &message->session_id, 64);
    message->user_index = packet->read_integer("user-index", 2);
    message->player_update_number = packet->read_integer("player-update-number", 32);
    message->controller_index = packet->read_integer("controller-index", 2);
    success = success &&
        player_configuration_client_decode(
            packet, &message->player_data_from_client, _player_configuration_encoding_type_full);
    message->player_voice_settings = packet->read_integer("player-voice", 32);
    success = success && !bitstream_overflowed(packet);
    success = success && message->user_index >= 0 && message->user_index < 4;
    success = success && message->controller_index >= 0 && message->controller_index < k_number_of_controllers;
    return success;
}

// @address 0x409bb0 ?encode@c_network_message_membership_update@@SAXPAVc_bitstream@@JPBX@Z
void c_network_message_membership_update::encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_membership_update *message = (const s_network_message_membership_update *)message_storage;
    packet->write_raw_data("session-id", &message->session_id, 64);
    packet->write_integer("update-number", message->update_number, 32);
    if (message->incremental_update_number == -1)
    {
        packet->write_bool("complete-update", true);
    }
    else
    {
        packet->write_bool("complete-update", false);
        packet->write_integer("incremental-update-number", message->incremental_update_number, 32);
        packet->write_integer("baseline-checksum", message->baseline_checksum, 32);
    }
    packet->write_integer("peer-count", message->peer_update_count, 5);
    packet->write_integer("player-count", message->player_update_count, 5);
    for (long peer_index = 0; peer_index < message->peer_update_count; peer_index++)
    {
        const s_network_message_membership_update_peer *peer = &message->peer_updates[peer_index];
        packet->write_integer("peer-index", peer->peer_index, 4);
        packet->write_integer("peer-update-type", peer->peer_update_type, 1);
        if (peer->peer_update_type == _network_peer_update_type_set)
        {
            packet->write_integer("peer-connection-state", peer->peer_connection_state, 4);
            packet->write_bool("peer-info-updated", peer->peer_info_updated);
            if (peer->peer_info_updated)
            {
                packet->write_raw_data("peer-address", &peer->peer_address, 288);
                packet->write_raw_data("peer-party-nonce", &peer->party_nonce, 64);
                packet->write_raw_data("peer-join-nonce", &peer->join_nonce, 64);
                packet->write_integer("network-version-number", peer->network_version_number, 32);
                packet->write_integer("peer-creation-timestamp", peer->creation_timestamp, 32);
            }
            packet->write_bool("peer-properties-updated", peer->peer_properties_updated);
            if (peer->peer_properties_updated)
            {
                packet->write_bool("peer-name-updated", peer->properties_update.peer_properties_name_updated);
                if (peer->properties_update.peer_properties_name_updated)
                {
                    packet->write_string_wchar("peer-name", peer->properties_update.peer_name, 16);
                    packet->write_string_wchar("peer-session-name", peer->properties_update.peer_session_name, 32);
                }
                packet->write_bool("has-hard-drive", peer->properties_update.has_hard_drive);
                packet->write_integer("ready-hopper-id", peer->properties_update.ready_hopper_identifier, 16);
                packet->write_integer("game-start-error", peer->properties_update.game_start_error, 6);
                packet->write_bool("peer-map-id-updated", peer->properties_update.peer_map_id_updated);
                if (peer->properties_update.peer_map_id_updated)
                    packet->write_integer("peer-map-id", peer->properties_update.peer_map_id, 32);
                packet->write_bool("peer-map-updated", peer->properties_update.peer_properties_map_updated);
                if (peer->properties_update.peer_properties_map_updated)
                {
                    packet->write_integer("peer-map-status", peer->properties_update.peer_map_status, 3);
                    packet->write_integer("peer-map-progress-percentage", peer->properties_update.peer_map_progress_percentage, 7);
                }
                packet->write_bool("peer-game-instance-updated", peer->properties_update.peer_game_instance_updated);
                if (peer->properties_update.peer_game_instance_updated)
                {
                    packet->write_bool("peer-game-instance-exists", peer->properties_update.peer_game_instance != -1);
                    if (peer->properties_update.peer_game_instance != -1)
                        packet->write_raw_data("peer-game-instance", &peer->properties_update.peer_game_instance, 64);
                }
                packet->write_bool("available-multiplayer-map-mask-updated", peer->properties_update.available_multiplayer_map_mask_updated);
                if (peer->properties_update.available_multiplayer_map_mask_updated)
                    packet->write_integer("available-multiplayer-map-mask", peer->properties_update.available_multiplayer_map_mask, 32);
                packet->write_bool("peer-connection-updated", peer->properties_update.peer_properties_connection_updated);
                if (peer->properties_update.peer_properties_connection_updated)
                {
                    packet->write_raw_data("estimated-downstream-bandwidth-bps", &peer->properties_update.peer_estimated_downstream_bandwidth_bps, 32);
                    packet->write_raw_data("estimated-upstream-bandwidth-bps", &peer->properties_update.peer_estimated_upstream_bandwidth_bps, 32);
                    packet->write_bool("peer-upstream-estimate-is-reliable", peer->properties_update.peer_upstream_estimate_is_reliable);
                    packet->write_integer("nat-type", peer->properties_update.peer_nat_type, 2);
                    packet->write_integer("connectivity-badness-rating", peer->properties_update.connectivity_badness_rating, 7);
                    packet->write_integer("host-badness-rating", peer->properties_update.host_badness_rating, 7);
                    packet->write_integer("client-badness-rating", peer->properties_update.client_badness_rating, 7);
                    packet->write_integer("language", peer->properties_update.peer_language, 4);
                    packet->write_integer("peer-connectivity-mask", peer->properties_update.peer_to_peer_connectivity_mask, 16);
                    packet->write_integer("peer-probe-mask", peer->properties_update.peer_to_peer_probed_mask, 16);
                    packet->write_integer("peer-latency-min", peer->properties_update.latency_minimum_msec, 11);
                    packet->write_integer("peer-latency-est", peer->properties_update.latency_estimate_msec, 11);
                    packet->write_integer("peer-latency-max", peer->properties_update.latency_maximum_msec, 11);
                }
                packet->write_bool("peer-properties-version-updated", peer->properties_update.peer_properties_version_updated);
                if (peer->properties_update.peer_properties_version_updated)
                {
                    packet->write_integer("determinism-version", peer->properties_update.determinism_version, 8);
                    packet->write_integer("determinism-compatible-version", peer->properties_update.determinism_compatible_version, 8);
                }
                packet->write_bool("flags-updated", peer->properties_update.flags_updated);
                if (peer->properties_update.flags_updated)
                    packet->write_integer("flags", peer->properties_update.flags, 17);
            }
        }
    }
    for (long player_index = 0; player_index < message->player_update_count; player_index++)
    {
        const s_network_message_membership_update_player *player = &message->player_updates[player_index];
        packet->write_integer("player-index", player->player_index, 4);
        packet->write_integer("update-type", player->player_update_type, 1);
        if (player->player_update_type == _network_player_update_type_set)
        {
            packet->write_bool("player-location-updated", player->player_location_updated);
            if (player->player_location_updated)
            {
                packet->write_raw_data("identifier", &player->player_identifier, 64);
                packet->write_integer("peer-index", (short)player->peer_index, 4);
                packet->write_integer("peer-user-index", (short)player->peer_user_index, 2);
                packet->write_integer("player-addition-number", player->player_sequence_number, 20);
                packet->write_bool("player-occupies-a-public-slot", player->player_occupies_a_public_slot);
            }
            packet->write_bool("player-properties-updated", player->player_properties_updated);
            if (player->player_properties_updated)
            {
                packet->write_integer("player-update-number", player->player_update_number, 32);
                packet->write_integer("controller-index", player->controller_index + 1, 3);
                player_configuration_client_encode(packet,
                    (const s_network_game_definitions_client_configuration *)&player->player_data.client,
                    _player_configuration_encoding_type_full);
                player_configuration_host_encode(
                    packet, &player->player_data.host, _player_configuration_encoding_type_full);
                packet->write_integer("player-voice", player->player_voice_settings, 32);
            }
        }
    }
    packet->write_bool("player-addition-number-updated", message->player_sequence_number_updated);
    if (message->player_sequence_number_updated)
        packet->write_integer("player-addition-number", message->player_sequence_number, 20);
    packet->write_bool("leader-updated", message->leader_updated);
    if (message->leader_updated)
        packet->write_integer("leader-peer_index", message->leader_peer_index, 4);
    packet->write_bool("host-updated", message->host_updated);
    if (message->host_updated)
        packet->write_integer("host-peer_index", message->host_peer_index, 4);
    packet->write_bool("slot-counts-updated", message->slot_counts_updated);
    if (message->slot_counts_updated)
    {
        packet->write_integer("private-slot-count", message->private_slot_count, 5);
        packet->write_integer("public-slot-count", message->public_slot_count, 5);
        packet->write_bool("friends-only", message->friends_only);
        packet->write_bool("are-slots-locked", message->are_slots_locked);
    }
    packet->write_integer("checksum", message->checksum, 32);
}

typedef void (*session_membership_encode_proc)(c_bitstream *, long, const void *);
typedef bool (*session_membership_decode_proc)(c_bitstream *, long, void *);
typedef bool (*session_membership_compare_proc)(long, void *, void *);
typedef void (*session_membership_dispose_proc)(long, void *);
// @address 0x8e64ac g_network_message_types
static __forceinline void session_membership_register_type(c_network_message_type_collection *c, long id, const char *name, long flags,
    long minimum_size, long maximum_size, session_membership_encode_proc encode, session_membership_decode_proc decode,
    session_membership_compare_proc compare, session_membership_dispose_proc dispose)
{
    s_message_type *type = &c->m_message_types[id];
    type->name = name;
    type->flags = flags;
    type->message_size = minimum_size;
    type->message_size_maximum = maximum_size;
    type->encode_function = encode;
    type->decode_function = decode;
    type->compare_function = compare;
    type->dispose_function = dispose;
    type->initialized = 1;
}
// @address 0x40b978 network_message_types_register_session_membership
extern "C" void network_message_types_register_session_membership(c_network_message_type_collection *message_collection)
{
    c_network_message_type_collection **home = &message_collection;
    c_network_message_type_collection *c = g_network_message_types;
    session_membership_register_type(c, _network_message_membership_update, "membership-update", 0, 10184, 10184, &c_network_message_membership_update::encode,
        &c_network_message_membership_update::decode, 0, 0);
    session_membership_register_type(c, _network_message_peer_properties, "peer-properties", 0, 240, 240, &c_network_message_peer_properties::encode,
        &c_network_message_peer_properties::decode, 0, 0);
    session_membership_register_type(c, _network_message_delegate_leadership, "delegate-leadership", 0, 44, 44, &c_network_message_delegate_leadership::encode,
        &c_network_message_delegate_leadership::decode, 0, 0);
    session_membership_register_type(c, _network_message_boot_machine, "boot-machine", 0, 48, 48, &c_network_message_boot_machine::encode, &c_network_message_boot_machine::decode, 0, 0);
    session_membership_register_type(c, _network_message_player_add, "player-add", 0, 240, 240, &c_network_message_player_add::encode, &c_network_message_player_add::decode, 0, 0);
    session_membership_register_type(
        c, _network_message_player_refuse, "player-refuse", 0, 24, 24, &c_network_message_player_refuse::encode, &c_network_message_player_refuse::decode, 0, 0);
    session_membership_register_type(
        c, _network_message_player_remove, "player-remove", 0, 12, 12, &c_network_message_player_remove::encode, &c_network_message_player_remove::decode, 0, 0);
    session_membership_register_type(c, _network_message_player_properties, "player-properties", 0, 232, 232, &c_network_message_player_properties::encode,
        &c_network_message_player_properties::decode, 0, 0);
}
