// networkinglibxbox/network_messages_simulation.obj: from the records 0x3f3058 0x3f30f0 0x3f3278 0x3f32e8
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "memory/bitstream.h"
// @address 0x40bd60 ?encode@c_network_message_view_establishment@@SAXPAVc_bitstream@@JPBX@Z

#include "networking/messages/network_messages_simulation.h"
#include "simulation/simulation_view_establishment_mode_types.h"
void c_network_message_view_establishment::encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_view_establishment *message = (const s_network_message_view_establishment *)message_storage;
    packet->write_integer("establishment-mode", message->establishment_mode, 3);
    packet->write_bool("establishment-identifier-exists", message->establishment_identifier != -1);
    if (message->establishment_identifier != -1)
    {
        packet->write_integer("establishment-identifier", message->establishment_identifier, 32);
    }
    packet->write_bool("signature-exists", message->signature_exists);
    if (message->signature_exists)
    {
        packet->write_integer("signature-size", message->signature_size_bytes, 7);
        if (message->signature_size_bytes > 0)
        {
            packet->write_raw_data("signature-data", message->signature_data, message->signature_size_bytes * 8);
        }
    }
}

// @address 0x40bdf8 ?decode@c_network_message_view_establishment@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_view_establishment::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_view_establishment *message = (s_network_message_view_establishment *)message_storage;
    bool success = true;
    message->establishment_mode = packet->read_integer("establishment-mode", 3);
    if (packet->read_bool("establishment-identifier-exists"))
        message->establishment_identifier = packet->read_integer("establishment-identifier", 32);
    else
        message->establishment_identifier = -1;
    message->signature_exists = packet->read_bool("signature-exists");
    if (message->signature_exists)
    {
        message->signature_size_bytes = packet->read_integer("signature-size", 7);
        if (message->signature_size_bytes > 0 && message->signature_size_bytes <= 60U)
            packet->read_raw_data("signature-data", message->signature_data, message->signature_size_bytes * 8);
    }
    success = success && !packet->error_occurred();
    success = success && message->establishment_mode >= 0 && message->establishment_mode < k_simulation_view_establishment_mode_count;
    success = success && (message->establishment_identifier == -1 || message->establishment_identifier >= 0);
    success = success && (!message->signature_exists || (message->signature_size_bytes >= 0 && message->signature_size_bytes <= 60U));
    return success;
}

// @address 0x40bff0 ?decode@c_network_message_player_acknowledge@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_player_acknowledge::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_player_acknowledge *message = (s_network_message_player_acknowledge *)message_storage;
    bool success = true;
    message->player_valid_mask = packet->read_integer("player-valid-mask", 16);
    message->player_in_game_mask = packet->read_integer("player-in-game-mask", 16);
    for (long player_index = 0; player_index < 16; player_index++)
    {
        if (message->player_valid_mask & (1 << player_index))
            packet->read_raw_data("player-identifier", &message->player_identifiers[player_index], 64);
    }
    success = success && !packet->error_occurred();
    success = success && (message->player_in_game_mask & ~message->player_valid_mask) == 0;
    return success;
}

// @address 0x40bf80 ?encode@c_network_message_player_acknowledge@@SAXPAVc_bitstream@@JPBX@Z
void c_network_message_player_acknowledge::encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_player_acknowledge *message = (const s_network_message_player_acknowledge *)message_storage;
    packet->write_value_internal(message->player_valid_mask, 16);
    packet->write_value_internal(message->player_in_game_mask, 16);
    long player_index = 0;
    const s_player_identifier *identifier = message->player_identifiers;
    do {
        if (message->player_valid_mask & (1 << player_index)) {
            packet->write_raw_data("player-identifier", identifier, 64);
        }
        ++player_index;
        ++identifier;
    } while (player_index < 16);
}
