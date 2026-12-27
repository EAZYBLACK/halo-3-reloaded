#ifndef MEMORY_DATA_COMPRESS_H
#define MEMORY_DATA_COMPRESS_H

#include "memory/zlib_compression_level_types.h"
#include "memory/data_compress_encrypted_writer_types.h"

// Functions defined in tu/blamlibxbox/data_compress.cpp that other units call.

struct s_blam_zlib_memory;
struct c_minidump_secure_writer_helper;
struct z_stream_s;


bool agnostic_stream_write(bool deflate, struct s_blam_zlib_memory * memory, struct z_stream_s * stream, char * next_in,
    long avail_in, long * bytes_consumed, char * next_out, long avail_out, long * bytes_written, bool finish, bool * done);
bool agnostic_stream_start(bool z_compress, struct s_blam_zlib_memory *zlib_memory_pool_storage, char *scratch_buffer, long scratch_size,
    struct z_stream_s *stream, enum e_zlib_compression_level compression_level);
bool runtime_data_compress(const void *uncompressed_buffer, unsigned long buffer_size, void *compressed_buffer, unsigned long *compressed_size,
    unsigned long maximum_compressed_size, e_zlib_compression_level compression_level, unsigned long scratch_size, void *scratch_buffer);

#endif // MEMORY_DATA_COMPRESS_H
