#ifndef SAVED_GAMES_GAME_STATE_COMPRESSED_BUFFER_TYPES_H
#define SAVED_GAMES_GAME_STATE_COMPRESSED_BUFFER_TYPES_H

struct s_game_state_compression_buffer;

// values of s_game_state_compressed_buffer::status
enum e_game_state_compressor_status
{
    _game_state_compressor_idle = 0,
    _game_state_compressor_pending_gamestate_decompress,
    _game_state_compressor_decompressing_gamestate,
    _game_state_compressor_contains_compressed_gamestate,
    _game_state_compressor_compression_failed,
    _game_state_compressor_decompression_failed,
    _game_state_compressor_header_validation_failed,
    _game_state_compressor_header_preparation_failed,
    _game_state_compressor_header_mismatch,
    _game_state_compressor_buffer_too_small,
    _game_state_compressor_buffer_too_big,
    k_game_state_compressor_status_count
};

struct s_game_state_compressed_buffer
{
    __forceinline void initialize()
    {
        scratch_buffer = 0;
        scratch_buffer_size = 0;
        compressed_game_state_buffer = 0;
        compressed_game_state_buffer_size = 0;
        compressed_game_state_size = 0;
        status = _game_state_compressor_idle;
    }

    unsigned char locked;
    unsigned char lock_pending;
    void *scratch_buffer;
    long scratch_buffer_size;
    s_game_state_compression_buffer *compressed_game_state_buffer;
    long compressed_game_state_buffer_size;
    long compressed_game_state_size;
    long status;
};

typedef char game_state_compressed_buffer_size[(sizeof(void *) != 4 || sizeof(s_game_state_compressed_buffer) == 0x1c) ? 1 : -1];

#endif
