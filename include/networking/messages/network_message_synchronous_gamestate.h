#ifndef NETWORKING_MESSAGES_NETWORK_MESSAGE_SYNCHRONOUS_GAMESTATE_H
#define NETWORKING_MESSAGES_NETWORK_MESSAGE_SYNCHRONOUS_GAMESTATE_H

enum e_synchronous_gamestate_message_type
{
    _synchronous_gamestate_message_initiate_join,
    _synchronous_gamestate_message_gamestate_chunk,
    _synchronous_gamestate_message_checksums,
    k_number_of_synchronous_gamestate_message_types
};

// A chunk's bytes follow this header.
struct s_network_message_synchronous_gamestate
{
    unsigned char message_type;                   // e_synchronous_gamestate_message_type
    union
    {
        long next_update_number;                  // initiate join
        long chunk_offset;                        // game state chunk
        unsigned long compressed_checksum;        // checksums
    };
    long chunk_size;
    unsigned long decompressed_checksum;
};
typedef char s_network_message_synchronous_gamestate_size[(sizeof(s_network_message_synchronous_gamestate) == 16) ? 1 : -1];

#endif // NETWORKING_MESSAGES_NETWORK_MESSAGE_SYNCHRONOUS_GAMESTATE_H
