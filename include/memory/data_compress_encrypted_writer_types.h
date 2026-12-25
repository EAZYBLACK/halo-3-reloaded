#ifndef MEMORY_DATA_COMPRESS_ENCRYPTED_WRITER_TYPES_H
#define MEMORY_DATA_COMPRESS_ENCRYPTED_WRITER_TYPES_H
#include <stddef.h>
#include "saved_games/buffered_file_writer_types.h"
#include "zlib/zlib.h"
#include "zlib/blam_zlib_memory_types.h"

// Shared by the compression owner and the online archive writer.
struct c_minidump_secure_writer_helper
{
    unsigned char key[16];
    c_aligned_buffered_file_writer *writer;
    z_stream_s stream;
    s_blam_zlib_memory zlib_memory;
    unsigned char feedback[16];
    char aes_state[352];
    unsigned long pending_size;
    long compressed_size;
    long uncompressed_size;
    long written_size;
    unsigned char begin_stream();
    unsigned char write_to_stream_internal(const void *data, unsigned long size, bool finish);
    unsigned char end_stream();
    void clear();
};

typedef char encrypted_writer_writer_offset[(offsetof(c_minidump_secure_writer_helper, writer) == 0x10) ? 1 : -1];
typedef char encrypted_writer_pending_offset[(sizeof(void *) != 4 || ((offsetof(c_minidump_secure_writer_helper, pending_size) == 0x1c0))) ? 1 : -1];
typedef char encrypted_writer_size[(sizeof(void *) != 4 || ((sizeof(c_minidump_secure_writer_helper) == 0x1d0))) ? 1 : -1];
#endif
