#ifndef NETWORKING_MESSAGES_NETWORK_MESSAGES_SESSION_MEMBERSHIP_H
#define NETWORKING_MESSAGES_NETWORK_MESSAGES_SESSION_MEMBERSHIP_H

// The session membership messages (types 26..33 of the message type collection) and their encoders/decoders,
// defined in tu/networkinglibxbox/network_messages_session_membership.cpp. The registration sizes in
// network_message_types_register_session_membership (10184, 240, 44, 48, 240, 24, 12, 232) fix each layout; the
// 8-byte alignment of the player configuration and of the peer properties (they hold 64-bit fields) accounts for
// every gap between the fields.

#include "game/player_configuration.h"
#include "game/player_identifier_types.h"
#include "networking/in_addr_types.h"
#include "networking/transport/transport_security.h"
#include "networking/transport/transport_security_types.h"

class c_bitstream;
class c_network_message_type_collection;

// The peer properties a peer sends its host (peer-properties) and the host replicates (membership-update).
// The same memory as s_network_session_peer_properties (networking/session/network_session_peer_types.h), seen the way the code here uses it.
struct s_network_message_peer_properties_data
{
    wchar_t peer_name[16];
    wchar_t peer_session_name[32];
    long available_multiplayer_map_mask;
    long peer_map_id;
    long peer_map_status;
    long peer_map_progress_percentage;
    unsigned __int64 peer_game_instance;
    long ready_hopper_identifier;
    long game_start_error;
    bool has_hard_drive;
    in_addr peer_estimated_downstream_bandwidth_bps;
    in_addr peer_estimated_upstream_bandwidth_bps;
    bool peer_upstream_estimate_is_reliable;
    long peer_nat_type;
    long connectivity_badness_rating;
    long host_badness_rating;
    long client_badness_rating;
    unsigned short peer_to_peer_connectivity_mask;
    unsigned short peer_to_peer_probed_mask;
    long latency_minimum_msec;
    long latency_estimate_msec;
    long latency_maximum_msec;
    long language;
    long determinism_version;
    long determinism_compatible_version;
    unsigned long flags;
};

struct s_network_message_peer_properties
{
    s_transport_secure_identifier session_id;
    s_transport_secure_address secure_address;
    s_network_message_peer_properties_data properties;
};

struct s_network_message_delegate_leadership
{
    s_transport_secure_identifier session_id;
    s_transport_secure_address desired_leader_address;
};

#include "networking/messages/network_messages_session_players.h"

// membership-update: one peer's changes; the properties group starts at an 8-byte boundary (its bandwidth is 64-bit).
struct s_network_message_membership_update_peer_properties
{
    bool peer_properties_name_updated;
    unsigned short peer_name[16];
    unsigned short peer_session_name[32];
    bool has_hard_drive;
    unsigned short ready_hopper_identifier;
    long game_start_error;
    bool peer_map_id_updated;
    long peer_map_id;
    bool peer_properties_map_updated;
    long peer_map_status;
    long peer_map_progress_percentage;
    bool peer_game_instance_updated;
    __int64 peer_game_instance;
    bool available_multiplayer_map_mask_updated;
    long available_multiplayer_map_mask;
    bool peer_properties_connection_updated;
    in_addr peer_estimated_downstream_bandwidth_bps;
    in_addr peer_estimated_upstream_bandwidth_bps;
    bool peer_upstream_estimate_is_reliable;
    long peer_nat_type;
    long connectivity_badness_rating;
    long host_badness_rating;
    long client_badness_rating;
    long peer_language;
    unsigned short peer_to_peer_connectivity_mask;
    unsigned short peer_to_peer_probed_mask;
    long latency_minimum_msec;
    long latency_estimate_msec;
    long latency_maximum_msec;
    bool peer_properties_version_updated;
    long determinism_version;
    long determinism_compatible_version;
    bool flags_updated;
    unsigned long flags;
};

struct s_network_message_membership_update_peer
{
    s_network_message_membership_update_peer() { properties.flags = 0; }
    long peer_index;
    long peer_update_type;
    long peer_connection_state;
    bool peer_info_updated;
    s_transport_secure_address address;
    unsigned __int64 party_nonce;
    unsigned __int64 join_nonce;
    long network_version_number;
    long creation_timestamp;
    bool properties_updated;
    s_network_message_membership_update_peer_properties properties;
};

struct s_network_message_membership_update_player
{
    long player_index;
    long player_update_type;
    bool player_location_updated;
    s_player_identifier player_identifier;
    unsigned short peer_index;
    unsigned short peer_user_index;
    long player_sequence_number;
    bool player_occupies_a_public_slot;
    bool player_properties_updated;
    long player_update_number;
    long controller_index;
    s_player_configuration player_data;
    unsigned long player_voice_settings;
};

struct s_network_message_membership_update
{
    s_network_message_membership_update();
    s_transport_secure_identifier session_id;
    long update_number;
    long incremental_update_number;
    long baseline_checksum;
    short peer_update_count;
    short player_update_count;
    s_network_message_membership_update_peer peers[16];
    s_network_message_membership_update_player players[16];
    bool player_addition_number_updated;
    long player_addition_number;
    bool leader_updated;
    long leader_peer_index;
    bool host_updated;
    long host_peer_index;
    bool slot_counts_updated;
    long private_slot_count;
    long public_slot_count;
    bool friends_only;
    bool are_slots_locked;
    long checksum;
};

typedef char network_messages_session_membership_size_peer_properties[(sizeof(s_network_message_peer_properties) == 240) ? 1 : -1];
typedef char network_messages_session_membership_size_delegate_leadership[(sizeof(s_network_message_delegate_leadership) == 44) ? 1 : -1];
typedef char network_messages_session_membership_size_boot_machine[(sizeof(s_network_message_boot_machine) == 48) ? 1 : -1];
typedef char network_messages_session_membership_size_player_add[(sizeof(s_network_message_player_add) == 240) ? 1 : -1];
typedef char network_messages_session_membership_size_player_refuse[(sizeof(s_network_message_player_refuse) == 24) ? 1 : -1];
typedef char network_messages_session_membership_size_player_remove[(sizeof(s_network_message_player_remove) == 12) ? 1 : -1];
typedef char network_messages_session_membership_size_player_properties[(sizeof(s_network_message_player_properties) == 232) ? 1 : -1];
typedef char network_messages_session_membership_size_update_peer[(sizeof(s_network_message_membership_update_peer) == 0x138) ? 1 : -1];
typedef char network_messages_session_membership_size_update_player[(sizeof(s_network_message_membership_update_player) == 0x140) ? 1 : -1];
typedef char network_messages_session_membership_size_update[(sizeof(s_network_message_membership_update) == 10184) ? 1 : -1];

class c_network_message_membership_update
{
public:
    static void encode(c_bitstream *packet, long message_storage_size, const void *message_storage);
    static bool decode(c_bitstream *packet, long message_storage_size, void *message_storage);
};

class c_network_message_peer_properties
{
public:
    static bool decode(c_bitstream *packet, long message_storage_size, void *message_storage);
    static void encode(c_bitstream *packet, long message_storage_size, const void *message_storage);
};

class c_network_message_delegate_leadership
{
public:
    static bool decode(c_bitstream *packet, long message_storage_size, void *message_storage);
    static void encode(c_bitstream *packet, long message_storage_size, const void *message_storage);
};

class c_network_message_boot_machine
{
public:
    static bool decode(c_bitstream *packet, long message_storage_size, void *message_storage);
    static void encode(c_bitstream *packet, long message_storage_size, const void *message_storage);
};

class c_network_message_player_add
{
public:
    static bool decode(c_bitstream *packet, long message_storage_size, void *message_storage);
    static void encode(c_bitstream *packet, long message_storage_size, const void *message_storage);
};

class c_network_message_player_refuse
{
public:
    static bool decode(c_bitstream *packet, long message_storage_size, void *message_storage);
    static void encode(c_bitstream *packet, long message_storage_size, const void *message_storage);
};

class c_network_message_player_remove
{
public:
    static bool decode(c_bitstream *packet, long message_storage_size, void *message_storage);
    static void encode(c_bitstream *packet, long message_storage_size, const void *message_storage);
};

class c_network_message_player_properties
{
public:
    static bool decode(c_bitstream *packet, long message_storage_size, void *message_storage);
    static void encode(c_bitstream *packet, long message_storage_size, const void *message_storage);
};

extern "C" void network_message_types_register_session_membership(c_network_message_type_collection *message_collection);

#endif // NETWORKING_MESSAGES_NETWORK_MESSAGES_SESSION_MEMBERSHIP_H
