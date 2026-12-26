// networkinglibxbox/network_messages_simulation_synchronous.obj: from the records 0x3f33d0 0x3f3448 0x3f35d8 0x3f3688 0x3f36e0 0x3f3750 0x3f3840 0x3f38d0 0x3f3a30 0x3f3ad0 0x3f3ae0 0x3f3b80 0x3f3c08 0x3f3d70 0x3f3f50 0x3f3f98
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "memory/bitstream.h"
#include "memory/tls_globals.h"
#include "game/game_globals_storage.h"
#include <string.h>
#include "game/game.h"
#include "simulation/simulation.h"
#include "networking/messages/network_messages_simulation_synchronous.h"
#include "networking/messages/network_message_synchronous_gamestate.h"
#include "simulation/simulation_encoding.h"
#include "game/game_results.h"
#include "simulation/simulation_queue.h"
#include "simulation/simulation_update_types.h"
#include "networking/messages/network_message_type_collection.h"
#include "networking/messages/network_message_handler_types.h"
#include "networking/network_globals.h"
#include "main/main_game.h"
#include "game/game_results_packet.h"
#include "networking/messages/network_messages_synchronous_results.h"
// @address 0x980668 main_game_globals


struct simulation_update;
// @address 0x3c4d38 ?simulation_update_compare@@YA_NPBUsimulation_update@@PAU1@@Z

class c_network_message_synchronous_update {
public:
    static bool compare(long, void *, void *);
    static void dispose(long, void *);
};

class c_network_message_synchronous_actions {
public:
    static bool compare(long message_storage_size, void *message1_storage, void *message2_storage);
    static void dispose(long message_storage_size, void *message_storage);
};

struct s_network_message_synchronous_playback_control {
    long type;
    long identifier;
    long update_number;
};

class c_network_message_synchronous_gamestate {
public:
    static bool decode(c_bitstream *packet, long message_storage_size, void *message_storage);
};

// The first eight bytes are the two raw 32-bit words emitted by encode_game_results.
struct s_network_message_synchronous_client_ready
{
    unsigned char header[8];
    unsigned char game_results[1];
};
typedef char synchronous_update_metadata_offset[
    (sizeof(void *) != 4 || ((offsetof(s_network_message_synchronous_update, metadata.saved_film_position) == 0x14ac))) ? 1 : -1];

static __forceinline void network_messages_simulation_synchronous_clear_words(void *queue)
{
#ifdef HALO3_64BIT
    memset(queue, 0, sizeof(c_simulation_queue));
#else
    long *word = (long *)queue;
    long remaining = 7;
    do
    {
        *word = 0;
        word++;
        remaining--;
    } while (remaining != 0);
#endif
}

// @address 0x40c2e0 ?compare@c_network_message_synchronous_update@@SA_NJPAX0@Z
bool c_network_message_synchronous_update::compare(long, void *message1_storage, void *message2_storage)
{
    bool result = simulation_update_compare((const simulation_update *)message1_storage, (simulation_update *)message2_storage);
    network_messages_simulation_synchronous_clear_words(&((simulation_update *)message1_storage)->bookkeeping_simulation_queue);
    network_messages_simulation_synchronous_clear_words(&((simulation_update *)message2_storage)->bookkeeping_simulation_queue);
    network_messages_simulation_synchronous_clear_words(&((simulation_update *)message1_storage)->game_simulation_queue);
    network_messages_simulation_synchronous_clear_words(&((simulation_update *)message2_storage)->game_simulation_queue);
    return result;
}

// @address 0x40c390 ?dispose@c_network_message_synchronous_update@@SAXJPAX@Z
void c_network_message_synchronous_update::dispose(long, void *message_storage)
{
    c_simulation_queue *queue = &((simulation_update *)message_storage)->bookkeeping_simulation_queue;
    if (queue->initialized != 0)
    {
        queue->clear();
        queue->initialized = 0;
    }
    c_simulation_queue *second_queue = &((simulation_update *)message_storage)->game_simulation_queue;
    if (second_queue->initialized != 0)
    {
        second_queue->clear();
        second_queue->initialized = 0;
    }
}

// @address 0xb25f0 ?player_action_encode@@YAXPAVc_bitstream@@PBUplayer_action@@@Z

// @address 0x40c548 network_message_synchronous_actions_encode
void network_message_synchronous_actions_encode(c_bitstream *packet, long message_storage_size, const void *message_storage)
{
    const s_network_message_synchronous_actions *message = (const s_network_message_synchronous_actions *)message_storage;
    packet->write_integer("action-number", message->action_number, 32);
    packet->write_integer("current-update-number", message->current_update_number + 1, 32);
    packet->write_integer("user-flags", message->valid_user_mask, 4);
    for (long action_index = 0; action_index < 4; action_index++)
    {
        if (((1 << action_index) & message->valid_user_mask) != 0)
            player_action_encode(packet, (const player_action *)&message->user_actions[action_index]);
    }
    packet->write_integer("action-test-flags", message->action_test_flags, 27);
}

// @address 0x40c5d8 network_message_synchronous_actions_decode
bool network_message_synchronous_actions_decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_synchronous_actions *message = (s_network_message_synchronous_actions *)message_storage;
    bool success = true;
    message->action_number = packet->read_integer("action-number", 32);
    message->current_update_number = packet->read_integer("current-update-number", 32) - 1;
    message->valid_user_mask = packet->read_integer("user-flags", 4);
    for (long action_index = 0; action_index < 4; action_index++)
    {
        if (((1 << action_index) & message->valid_user_mask) != 0)
            success = success && player_action_decode(packet, (player_action *)&message->user_actions[action_index]);
    }
    message->action_test_flags = packet->read_integer("action-test-flags", 27);
    success = success && !packet->error_occurred();
    success = success && message->action_number >= 0;
    success = success && message->current_update_number >= -1;
    return success;
}

// @address 0x40c3e8 network_message_synchronous_playback_control_encode
void network_message_synchronous_playback_control_encode(
    c_bitstream *packet, long message_storage_size, const s_network_message_synchronous_playback_control *message_storage)
{
    packet->write_integer("type", message_storage->type, 1);
    packet->write_integer("identifier", message_storage->identifier + 1, 5);
    packet->write_bool("update-number-valid", message_storage->update_number != -1);
    if (message_storage->update_number != -1)
    {
        packet->write_integer("update-number", message_storage->update_number, 32);
    }
}

// @address 0x40c458 network_message_synchronous_playback_control_decode
bool network_message_synchronous_playback_control_decode(c_bitstream *packet, long message_storage_size, s_network_message_synchronous_playback_control *message_storage)
{
    message_storage->type = packet->read_integer("type", 1);
    message_storage->identifier = packet->read_integer("identifier", 5) - 1;
    if (packet->read_bool("update-number-valid"))
    {
        message_storage->update_number = packet->read_integer("update-number", 32);
    }
    else
    {
        message_storage->update_number = -1;
    }
    bool success = true;
    success = success && !packet->error_occurred();
    success = success && message_storage->type >= 0 && message_storage->type < 2;
    return success;
}

// @address 0x3c4470 ?player_action_compare@@YA_NPBUplayer_action@@PAU1@@Z
// @address 0x40c738 ?compare@c_network_message_synchronous_actions@@SA_NJPAX0@Z
bool c_network_message_synchronous_actions::compare(long message_storage_size, void *message1_storage, void *message2_storage)
{
    s_network_message_synchronous_actions *first_message = (s_network_message_synchronous_actions *)message1_storage;
    s_network_message_synchronous_actions *second_message = (s_network_message_synchronous_actions *)message2_storage;
    bool result = true;
    if (first_message->valid_user_mask == second_message->valid_user_mask) {
        for (long i = 0; i < 4; i++) {
            if (((1 << i) & first_message->valid_user_mask) != 0) {
                result = result && player_action_compare((const player_action *)&first_message->user_actions[i], (player_action *)&second_message->user_actions[i]);
            }
        }
        return result;
    }
    return false;
}

// @address 0x233de8 ?dispose@c_network_message_synchronous_actions@@SAXJPAX@Z
void c_network_message_synchronous_actions::dispose(long message_storage_size, void *message_storage)
{
}

// @address 0x40c7d8 network_message_synchronous_encode_update_received
void network_message_synchronous_encode_update_received(c_bitstream *stream, long message_storage_size, const long *value)
{
    stream->write_integer("update-number", *value + 1, 32);
}

// @address 0x40c7e8 network_message_synchronous_acknowledge_decode
int network_message_synchronous_acknowledge_decode(c_bitstream *packet, long message_storage_size, long *message_storage)
{
    *message_storage = packet->read_integer("update-number", 32) - 1;
    bool success = true;
    success = success && !packet->error_occurred();
    success = success && *message_storage >= -1;
    return success;
}

// @address 0x40c888 network_message_synchronous_gamestate_encode
void network_message_synchronous_gamestate_encode(
    c_bitstream *packet, long message_storage_size, const s_network_message_synchronous_gamestate *message_storage)
{
    const unsigned char *data = (const unsigned char *)(message_storage + 1);
    packet->write_integer("message-type", message_storage->message_type, 8);
    packet->write_integer("chunk-offset-next-update-compressed-checksum", message_storage->chunk_offset, 32);
    packet->write_integer("chunk-size", message_storage->chunk_size, 13);
    if (message_storage->message_type == _synchronous_gamestate_message_checksums)
        packet->write_integer("decompressed-checksum", message_storage->decompressed_checksum, 32);
    if (message_storage->chunk_size > 0)
        packet->write_raw_data("additional-data", data, message_storage->chunk_size << 3);
}

// @address 0x40c910 ?decode@c_network_message_synchronous_gamestate@@SA_NPAVc_bitstream@@JPAX@Z
bool c_network_message_synchronous_gamestate::decode(c_bitstream *packet, long message_storage_size, void *message_storage)
{
    s_network_message_synchronous_gamestate *message = (s_network_message_synchronous_gamestate *)message_storage;
    unsigned char *data = (unsigned char *)(message + 1);
    message->message_type = (unsigned char)packet->read_integer("message-type", 8);
    message->chunk_offset = packet->read_integer("chunk-offset-next-update-compressed-checksum", 32);
    message->chunk_size = packet->read_integer("chunk-size", 13);
    if (message->message_type == _synchronous_gamestate_message_checksums)
        message->decompressed_checksum = packet->read_integer("decompressed-checksum", 32);
    bool success = true;
    success = success && !packet->error_occurred();
    success = success && message->chunk_size >= 0 && message->chunk_size <= 0x10000;
    success = success && message_storage_size == message->chunk_size + 16;
    if (success && message->chunk_size > 0)
    {
        packet->read_raw_data("additional-data", data, message->chunk_size << 3);
        success = success && !packet->error_occurred();
    }
    return success;
}

// @address 0xb53d0 ?simulation_update_encode@@YAXPAVc_bitstream@@PBUsimulation_update@@@Z
// @address 0xb57e0 ?simulation_update_decode@@YA_NPAVc_bitstream@@PAUsimulation_update@@@Z
// @address 0x12a990 ?simulation_destroy_update@@YAXPAUsimulation_update@@@Z

// @address 0x40c0d8 network_message_synchronous_update_encode
void network_message_synchronous_update_encode(c_bitstream *packet, long message_storage_size, s_network_message_synchronous_update *message_storage)
{
    simulation_update_encode(packet, &message_storage->update);
    packet->write_integer("metadata-flags", message_storage->metadata.flags, 3);
    if ((bool)((message_storage->metadata.flags >> _simulation_update_from_saved_film_bit) & 1))
    {
        packet->write_integer("saved-film-position", message_storage->metadata.saved_film_position, 32);
        packet->write_integer("saved-film-tick", message_storage->metadata.saved_film_tick, 32);
    }
}




// @address 0x40c150 network_message_synchronous_update_decode
bool network_message_synchronous_update_decode(c_bitstream *packet, long message_storage_size, s_network_message_synchronous_update *message_storage)
{
    bool result = false;
    bool game_ready = false;
    game_globals_storage *game = tls_game_globals();
    if (game != 0 && game->game_in_progress != 0 && game->initializing == 0 && game->map_active != 0)
        game_ready = true;
    if (game_ready || main_game_globals.map_reset_in_progress != 0)
    {
        if (!(game_is_playback() && game->options.game_mode == _game_mode_multiplayer && game->active_structure_bsp_mask == 0))
        {
            bool success = simulation_update_decode(packet, &message_storage->update);
            unsigned short key_flags = (unsigned short)packet->read_integer("metadata-flags", 3);
            message_storage->metadata.flags = key_flags;
            if ((bool)(((key_flags >> 2) & 0x3fff) & 1))
            {
                message_storage->metadata.saved_film_position = packet->read_integer("saved-film-position", 32);
                message_storage->metadata.saved_film_tick = packet->read_integer("saved-film-tick", 32);
            }
            bool ok = true;
            ok = ok && !packet->error_occurred();
            ok = ok && success;
            if (success && !ok)
                simulation_destroy_update(&message_storage->update);
            result = ok;
        }
    }
    return result;
}

typedef void (*network_messages_simulation_synchronous_encode_proc)(c_bitstream *, long, const void *);
typedef bool (*network_messages_simulation_synchronous_decode_proc)(c_bitstream *, long, void *);
typedef bool (*network_messages_simulation_synchronous_compare_proc)(long, void *, void *);
typedef void (*network_messages_simulation_synchronous_dispose_proc)(long, void *);

// @address 0x8e64ac g_network_message_types

static __forceinline void network_messages_simulation_synchronous_register_type(
    c_network_message_type_collection *message_collection,
    long type_index,
    const char *name,
    long flags,
    long minimum_size,
    long maximum_size,
    network_messages_simulation_synchronous_encode_proc encode,
    network_messages_simulation_synchronous_decode_proc decode,
    network_messages_simulation_synchronous_compare_proc compare,
    network_messages_simulation_synchronous_dispose_proc dispose)
{
    s_message_type *type = &message_collection->m_message_types[type_index];
    type->name = name;
    type->flags = flags;
    type->message_size = minimum_size;
    type->message_size_maximum = maximum_size;
    type->encode_function = encode;
    type->decode_function = decode;
    type->compare_function = compare;
    type->dispose_function = dispose;
    type->initialized = true;
}

// @address 0x40ca78 ?network_message_types_register_simulation_synchronous@@YAXPAVc_network_message_type_collection@@@Z
void network_message_types_register_simulation_synchronous(class c_network_message_type_collection * message_collection)
{
    c_network_message_type_collection *volatile *home = &message_collection;
    c_network_message_type_collection *collection = g_network_message_types;
#ifdef HALO3_64BIT
    network_messages_simulation_synchronous_register_type(collection, _network_message_synchronous_update, "synchronous-update", 0,
        sizeof(s_network_message_synchronous_update), sizeof(s_network_message_synchronous_update),
        (network_messages_simulation_synchronous_encode_proc)network_message_synchronous_update_encode,
        (network_messages_simulation_synchronous_decode_proc)network_message_synchronous_update_decode,
        c_network_message_synchronous_update::compare,
        c_network_message_synchronous_update::dispose);
#else
    network_messages_simulation_synchronous_register_type(collection, 38, "synchronous-update", 0, 5300, 5300,
        (network_messages_simulation_synchronous_encode_proc)network_message_synchronous_update_encode,
        (network_messages_simulation_synchronous_decode_proc)network_message_synchronous_update_decode,
        c_network_message_synchronous_update::compare,
        c_network_message_synchronous_update::dispose);
#endif
    network_messages_simulation_synchronous_register_type(collection, _network_message_synchronous_playback_control, "synchronous-playback-control", 0, 12, 12,
        (network_messages_simulation_synchronous_encode_proc)network_message_synchronous_playback_control_encode,
        (network_messages_simulation_synchronous_decode_proc)network_message_synchronous_playback_control_decode,
        0, 0);
    network_messages_simulation_synchronous_register_type(collection, _network_message_synchronous_actions, "synchronous-actions", 0, 480, 480,
        network_message_synchronous_actions_encode, network_message_synchronous_actions_decode,
        c_network_message_synchronous_actions::compare,
        c_network_message_synchronous_actions::dispose);
    network_messages_simulation_synchronous_register_type(collection, _network_message_synchronous_acknowledge, "synchronous-acknowledge", 0, 4, 4,
        (network_messages_simulation_synchronous_encode_proc)network_message_synchronous_encode_update_received,
        (network_messages_simulation_synchronous_decode_proc)network_message_synchronous_acknowledge_decode,
        0, 0);
    network_messages_simulation_synchronous_register_type(collection, _network_message_synchronous_gamestate, "synchronous-gamestate", 1, 16, 65536,
        (network_messages_simulation_synchronous_encode_proc)network_message_synchronous_gamestate_encode,
        c_network_message_synchronous_gamestate::decode,
        0, 0);
    network_messages_simulation_synchronous_register_type(collection, _network_message_synchronous_client_ready, "synchronous-client-ready", 2, 0, 0,
        0, 0, 0, 0);
}

// @address 0x40cc58 network_message_synchronous_encode_game_results
void network_message_synchronous_encode_game_results(c_bitstream *stream, long message_storage_size, const void *message_storage)
{
    const s_network_message_synchronous_client_ready *message = (const s_network_message_synchronous_client_ready *)message_storage;
    stream->write_raw_data("results-header", message->header, 32);
    stream->write_raw_data("results-header", message->header + 4, 32);
    game_results_encode_player_data(stream, (const s_game_results_incremental_update *)message->game_results);
}

static __forceinline void network_messages_simulation_synchronous_read_bytes(
    c_bitstream *packet, unsigned char *buffer, long size_in_bits)
{
    unsigned __int64 value = bitstream_read_accumulator_from_memory(packet, size_in_bits) << (64 - size_in_bits);
    unsigned long bytes = size_in_bits / 8;
    do
    {
        *buffer++ = (unsigned char)(value >> 56);
        value <<= 8;
        --bytes;
    } while (bytes != 0);
}

// @address 0x40cca0 network_message_synchronous_decode_game_results
bool network_message_synchronous_decode_game_results(c_bitstream *stream, long message_storage_size, void *message_storage)
{
    s_network_message_synchronous_client_ready *message = (s_network_message_synchronous_client_ready *)message_storage;
    bool success = true;
    network_messages_simulation_synchronous_read_bytes(stream, message->header, 32);
    network_messages_simulation_synchronous_read_bytes(stream, message->header + 4, 32);
    success = success && game_results_incremental_update_decode(stream, (s_game_results_incremental_update *)message->game_results);
    return success;
}
