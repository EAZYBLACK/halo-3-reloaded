#ifndef CACHE_CACHE_FILE_CODEC_WORK_H
#define CACHE_CACHE_FILE_CODEC_WORK_H

#include <stddef.h>
#include "cseries/cseries.h"
#include "cseries/async_types.h"
#include "cseries/async_file_overlapped_windows.h"
#include "cache/asynchronous_io_marker_types.h"
#include "cache/cache_file_decompressor.h"
#include "memory/basic_buffer.h"
#include "memory/data_types.h"
#include "multithreading/synchronized_value.h"
#include "networking/logic/storage/network_http_request_hash.h"
#if !defined(_XBOX) || defined(__clang__)
#include "cache/native_streaming.h"
#endif

struct s_async_task;
class c_asynchronous_io_arena;
class c_indirect_cache_file_location_atlas;
class c_indirect_cache_file_bulk_read_iterator;
struct s_indirect_cache_file_read_request;

// Reads pieces of one section; up to two reads run at once, told apart by read_index.
class c_cache_file_read_stream
{
public:
    virtual bool read(c_basic_buffer<void> buffer, unsigned long offset, unsigned long *out_used_size, long read_index) = 0;
    virtual void sync(unsigned long time) = 0;
    virtual bool read_finished(long read_index, unsigned long *out_used_size, bool *out_read_actual_success) = 0;
};

// Reads through the map files' io arena while the caller waits.
class c_synchronous_bulk_reader_stream : public c_cache_file_read_stream
{
public:
    virtual bool read(c_basic_buffer<void> buffer, unsigned long offset, unsigned long *out_used_size, long read_index);
    virtual void sync(unsigned long time);
    virtual bool read_finished(long read_index, unsigned long *out_used_size, bool *out_actual_read_success);

    c_asynchronous_io_marker m_io_markers[2];
    unsigned long m_io_markers_in_use;
    c_asynchronous_io_arena *m_io_arena;
    c_indirect_cache_file_location_atlas *m_location_atlas;
    c_indirect_cache_file_bulk_read_iterator *m_read_iterator;
    const s_indirect_cache_file_read_request *m_master_read_request;
    unsigned long *m_total_io_size;
};

typedef char synchronous_bulk_reader_stream_size[
    (sizeof(void *) != 4 || ((sizeof(c_synchronous_bulk_reader_stream) == 0x54))) ? 1 : -1];

// Reads from an open file on behalf of a background task.
class c_cache_file_async_task_read_stream : public c_cache_file_read_stream
{
public:
    __forceinline c_cache_file_async_task_read_stream(void *file_handle, unsigned long read_offset, unsigned long unaligned_read_size) :
        m_file_handle(file_handle), m_read_offset(read_offset), m_unaligned_read_size(unaligned_read_size)
    {
        for (long read_index = 0; read_index < NUMBEROF(m_read_results); read_index++)
            m_read_results[read_index].done.set(0);
    }

    virtual bool read(c_basic_buffer<void> buffer, unsigned long offset, unsigned long *out_used_size, long read_index);
    virtual void sync(unsigned long time);
    virtual bool read_finished(long read_index, unsigned long *out_used_size, bool *out_read_actual_success);
#if !defined(_XBOX) || defined(__clang__)
    void cancel_pending_reads()
    {
        port_cache_io_cancel_page(&m_overlapped[0]);
        port_cache_io_cancel_page(&m_overlapped[1]);
    }
#endif

private:
    void *m_file_handle;
    unsigned long m_read_offset;
    unsigned long m_unaligned_read_size;
    s_async_read_context m_overlapped[2];
    s_simple_read_file_ex_overlapped_result m_read_results[2];
};

typedef char cache_file_async_task_read_stream_size[(sizeof(void *) != 4 || ((sizeof(c_cache_file_async_task_read_stream) == 0x58))) ? 1 : -1];

union s_simple_io_pipe_packet_identifier
{
    unsigned long value;
#if defined(_XBOX) && !defined(__clang__)
    struct {
        unsigned long sequence_id : 15;
        unsigned long used_size : 17;
    };
#else // little-endian hosts allocate bit-fields from the low bit: declare them low to high so each field keeps its Xbox bit position
    struct {
        unsigned long used_size : 17;
        unsigned long sequence_id : 15;
    };
#endif
};

union s_simple_io_pipe_identifiers
{
    unsigned long value;
#if defined(_XBOX) && !defined(__clang__)
    struct {
        unsigned long next_read_id : 15;
        unsigned long next_write_id : 15;
        unsigned long unused : 2;
    };
#else // little-endian hosts allocate bit-fields from the low bit: declare them low to high so each field keeps its Xbox bit position
    struct {
        unsigned long unused : 2;
        unsigned long next_write_id : 15;
        unsigned long next_read_id : 15;
    };
#endif
};

// Two buffers that take turns: one is filled from the file while the other is unpacked. Each packet carries the
// number of the read that filled it, so the pieces are unpacked in file order whichever read finishes first.
class c_simple_io_pipe
{
public:
    struct s_pipe_packet
    {
        // match: buffer initialization follows iterator startup.
        __forceinline s_pipe_packet() : buffer(c_basic_buffer<void>::_uninitialized) {}
        __forceinline void reset() { buffer.m_address = 0; buffer.m_size = 0; }

        volatile s_simple_io_pipe_packet_identifier sequence_id;
        c_basic_buffer<void> buffer;
    };

    void initialize(c_basic_buffer<void> decompression_buffer);
    long find_next_output_packet_index() const;

    volatile s_simple_io_pipe_identifiers m_identifiers;
    unsigned char m_used_packets; // how many of the packets exist
    volatile unsigned char m_free_packets;
    volatile unsigned char m_valid_packets;
    s_pipe_packet m_packets[2];

private:
    __forceinline void clear_packet_flags();
    __forceinline void reset();
};

STATIC_ASSERT(offsetof(c_simple_io_pipe, m_packets) == 8, simple_io_pipe_packets_offset);

// Unpacks one section: keeps the reads going, feeds each finished piece to the decompressor and, when asked,
// checks the unpacked data's hash.
class c_cache_file_decompression_task
{
public:
    c_cache_file_decompression_task(unsigned long compressed_size, c_basic_buffer<void> decompression_buffer,
        c_cache_file_decompressor *decompressor, bool generate_checksum);

    void run_decompression_loop(c_cache_file_read_stream *read_stream);
    void try_to_read_another_buffer(c_cache_file_read_stream *read_stream);
    void try_to_decompress_another_buffer();
    bool finish_and_verify_hash(const s_network_http_request_hash *verify_decompression_hash);
    void abort(c_cache_file_read_stream *read_stream);
    __forceinline bool done() const { return m_failed || m_decompression_finished; }

    char m_hash_workspace[88];
    c_simple_io_pipe m_io_pipe;
    unsigned long m_total_bytes_initiated;
    unsigned long m_total_bytes_completed;
    unsigned long m_processed_compressed_size;
    unsigned long m_compressed_size;
    c_cache_file_decompressor *m_decompressor;
    unsigned char m_decompression_finished;
    unsigned char m_failed;
    signed char m_hash_initialized;
    signed char m_hash_committed;
    signed char m_generate_checksum;
};

STATIC_ASSERT_ABI32(offsetof(c_cache_file_decompression_task, m_decompressor) == 0x88, decompression_task_decompressor_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_decompression_task, m_decompression_finished) == 0x8c, decompression_task_finished_offset);
STATIC_ASSERT_ABI32(offsetof(c_cache_file_decompression_task, m_failed) == 0x8d, decompression_task_failed_offset);
STATIC_ASSERT_ABI32(sizeof(c_cache_file_decompression_task) == 0x94, decompression_task_size);

// Reads and unpacks one section of an open file on the async thread. Returns the task, or -1.
extern "C" long async_decompress_file_section(e_async_priority priority, void *file_handle, unsigned long offset, unsigned long size,
    const s_network_http_request_hash *verify_decompression_hash, c_basic_buffer<void> decompression_scratch_buffer,
    c_cache_file_decompressor *decompressor, c_basic_buffer<void> uncompressed_output_buffer, bool *out_decompression_success,
    c_synchronized_long *in_abort_signal, c_synchronized_long *out_bytes_read, c_synchronized_long *out_done);

// What async_decompress_file_section hands to async_decompress_file_section_callback.
struct s_async_decompress_file_section_task
{
    c_basic_buffer<void> uncompressed_output_buffer;
    s_network_http_request_hash verify_decompression_hash;
    c_synchronized_long *abort_signal;
    c_synchronized_long *out_bytes_read;
    bool *out_decompression_success;
    bool valid_hash;
    bool initialized_decompression;
    c_cache_file_async_task_read_stream async_task_read_stream;
    c_cache_file_decompression_task decompression_job;

    __forceinline s_async_decompress_file_section_task(c_basic_buffer<void> uncompressed_output_buffer, void *file_handle, unsigned long offset,
        unsigned long size, const s_network_http_request_hash *&verify_decompression_hash, bool valid_hash,
        c_basic_buffer<void> decompression_scratch_buffer, c_cache_file_decompressor *decompressor, bool *out_decompression_success,
        c_synchronized_long *in_abort_signal, c_synchronized_long *out_bytes_read);
};
typedef char async_section_read_stream_offset[
    (sizeof(void *) != 4 || ((offsetof(s_async_decompress_file_section_task, async_task_read_stream) == 0x2c))) ? 1 : -1];
typedef char async_section_decompression_job_offset[
    (sizeof(void *) != 4 || ((offsetof(s_async_decompress_file_section_task, decompression_job) == 0x84))) ? 1 : -1];

e_async_completion async_decompress_file_section_callback(s_async_task *task, void *data, long data_size);

#endif // CACHE_CACHE_FILE_CODEC_WORK_H
