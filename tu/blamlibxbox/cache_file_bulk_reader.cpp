// @address 0x5b59d0 ReadFileEx
// blamlibxbox/cache_file_bulk_reader.obj: from the records 0x84d28 0x84dd0 0x84fa8 0x101960 0x101af8 0x1b3510 0x21a7a0 0x21aba0 0x21aec0 0x21afb8 0x21b050 0x21b158 0x21b438 0x21b5d0 0x21b6e8 0x21b6f8 0x21b788 0x70b8d0 0x21b1d8
// @flags /TP /O2 /Oc
// @address 0x94dd0 ?update_with_quantum_entanglement@c_asynchronous_io_arena@@QAAX_N@Z
// @address 0x1119c0 ?submit_async_read@c_asynchronous_io_arena@@QAA_NJKKV?$c_basic_buffer@X@@PAVc_asynchronous_io_marker@@@Z
// @address 0x22b2e8 ?close_file@c_asynchronous_io_arena@@QAAXJ@Z
// @address 0x22b6e8 ?sync@c_synchronous_bulk_reader_stream@@UAAXK@Z
// @address 0x3ea90 ??_7c_cache_file_async_task_read_stream@@6B@

#if !defined(_XBOX) || defined(__clang__)
#include "cache/native_streaming.h"
#endif
#include <xtl.h>
#include "cseries/crt_xdk.h"
#include "cseries/xdk_memory.h"
#include <ppcintrinsics.h>
#include <string.h>
#include "cseries/cseries.h"
#include "cache/cache_file_tag_resource_runtime.h"
#include "cache/cache_file_tag_resource_runtime_interface.h"
#include "main/main.h"
#include "cache/cache_file_bulk_reader.h"
#include "cache/cache_file_codec_work.h"
#include "cache/cache_file_builtin_decompressors.h"

#include "cache/async_io_file_types.h"
#include "cache/async_io_last_read_types.h"

#include "cache/asynchronous_io_marker_types.h"
#include "memory/basic_buffer.h"
#include "cache/indirect_cache_file_reader_types.h"
#include "cseries/xdk_async_io.h"
#include "cache/cache_file_bulk_reader_dependencies.h"

// @address 0x77dee0 g_cache_file_io_arena
c_asynchronous_io_arena g_cache_file_io_arena = { INVALID_HANDLE_VALUE, { 0 }, { 0 }, 0, { 0, 0, -1, 0 } };

#include "cache/cache_file_resource_element_set.h"
#include "memory/bit_vectors.h"

#include "cache/cache_file_resource_gestalt.h"
#include "cache/cache_file_header.h"
#include "cache/tag_resource_page_table.h"
#include "cache/tag_resource_cache_new.h"
#include "cache/tag_resource_runtime_interfaces.h"
#include "cache/cache_file_tag_resource_runtime_window_allocator_storage.h"
#include "cache/cache_file_bulk_reader_callbacks.h"

static __forceinline void cache_file_bulk_reader_set_io_status(c_asynchronous_io_marker *marker, long io_status)
{
    __lwsync();
    _InterlockedExchange(&marker->io_status, io_status);
}

// @address 0x94d28 ?pump_io@c_cache_file_tag_resource_runtime_manager@@QAAXXZ
void c_cache_file_tag_resource_runtime_manager::pump_io()
{
    g_cache_file_io_arena.update_with_quantum_entanglement(false);
    c_cache_file_async_decompression_task *request = &m_decompression_task;
    request->update();
    if (request->task_finished()) {
        request->cleanup_decompression_task(&m_codec_service);
    }
}

void c_asynchronous_io_arena::update_with_quantum_entanglement(bool block_on_completion_port)
{
    if (block_on_completion_port) {
        main_loop_pregame();
    }
#if !defined(_XBOX) || defined(__clang__)
    pump_io_completions(block_on_completion_port);
}

void c_asynchronous_io_arena::pump_io_completions(bool block_on_completion_port)
{
#endif
    if (outstanding_io_requests <= 0) {
        return;
    }
#if defined(_XBOX) && !defined(__clang__)
    int timeout = block_on_completion_port ? -1 : 0;
#endif
    int ok;
    do {
        unsigned int bytes_transferred;
        int file_index;
        c_asynchronous_io_marker *marker;
#if !defined(_XBOX) || defined(__clang__)
        port_cache_completion completion;
        int result = port_cache_io_next(this, m_io_completion_port, block_on_completion_port, &completion);
        if (!result) return;
        marker = (c_asynchronous_io_marker *)completion.marker;
        file_index = (int)completion.slot;
        bytes_transferred = completion.bytes;
        ok = result > 0;
#else
#if defined(_WIN64)
        {
            unsigned __int64 completion_key = 0;
            ok = GetQueuedCompletionStatus(completion_port, (unsigned long *)&bytes_transferred, &completion_key,
                (struct _OVERLAPPED **)&marker, timeout);
            file_index = (int)completion_key;
        }
#else
        ok = GetQueuedCompletionStatus(m_io_completion_port, (unsigned long *)&bytes_transferred, (unsigned long *)&file_index,
            (struct _OVERLAPPED **)&marker, timeout);
#endif
        if (!ok) {
            GetLastError();
        }
#endif
        if (marker) {
            files[file_index].outstanding_io_count -= 1;
            c_asynchronous_io_marker *io_marker = marker;
            outstanding_io_requests -= 1;
            if (ok && io_marker->unaligned_requested_size <= bytes_transferred) {
                cache_file_bulk_reader_set_io_status(io_marker, _asynchronous_io_success);
            } else {
                cache_file_bulk_reader_set_io_status(io_marker, _asynchronous_io_failure);
            }
        }
    } while (ok && !block_on_completion_port && outstanding_io_requests > 0);
}

// @address 0x94fa8 ?cleanup_decompression_task@c_cache_file_async_decompression_task@@QAAXPAVc_cache_file_tag_resource_codec_service@@@Z
void c_cache_file_async_decompression_task::cleanup_decompression_task(c_cache_file_tag_resource_codec_service *codec_service)
{
    long decompressor_identifier;
    c_cache_file_decompressor *decompressor;
    c_asynchronous_io_marker *marker;
    int success;
    codec_service->m_decompression_buffer_locked = false;
    decompressor_identifier = m_active_decompressor_identifier;
    decompressor = m_active_decompressor;
    if (decompressor_identifier == -1) {
        codec_service->m_uncompressed_decompressor.destruct();
    } else if ((decompressor_identifier & (int)0x80000000) == 0) {
        codec_service->m_actual_runtime_decompressors[decompressor_identifier]->dispose_decompressor(decompressor);
    } else {
        codec_service->m_streaming_sublocation_decompressor.destruct();
    }
    marker = m_task_io_marker;
    success = (m_task_success != 0);
    __lwsync();
    _InterlockedExchange((long *)&marker->io_status, success);
    m_task_done = 0;
    m_task_id = -1;
}


bool c_asynchronous_io_arena::submit_async_read(
    long file_index, unsigned long offset, unsigned long unaligned_size, c_basic_buffer<void> output_buffer, c_asynchronous_io_marker *in_out_asynchronous_marker)
{
#if !defined(_XBOX) || defined(__clang__)
    if (!port_cache_io_available(in_out_asynchronous_marker)) return false;
    if ((unsigned long)file_index >= 32 || !valid_files.test(file_index)) {
        cache_file_bulk_reader_set_io_status(in_out_asynchronous_marker, _asynchronous_io_failure);
        return false;
    }
#endif
    void *handle = files[file_index].file;
    in_out_asynchronous_marker->offset = offset;
    in_out_asynchronous_marker->overlapped_offset_high = 0;
    in_out_asynchronous_marker->overlapped_event = 0;
    in_out_asynchronous_marker->unaligned_requested_size = unaligned_size;
#if !defined(_XBOX) || defined(__clang__)
    bool success = port_cache_io_submit(this, file_index, handle, offset, unaligned_size,
        output_buffer.m_size, output_buffer.m_address, in_out_asynchronous_marker) != 0;
#else
    unsigned long aligned_size = (unaligned_size + 4095) & ~4095;
    unsigned long count = aligned_size <= output_buffer.m_size ? aligned_size : output_buffer.m_size;
    unsigned long bytes_read;
    long submitted = ReadFile(handle, output_buffer.m_address, count, &bytes_read, (struct _OVERLAPPED *)in_out_asynchronous_marker);
    unsigned long error = GetLastError();
    bool success = submitted != 0 || error == 997;
#endif
    if (success) {
        ++outstanding_io_requests;
        ++files[file_index].outstanding_io_count;
        unsigned long read_offset = in_out_asynchronous_marker->offset;
        if (last_read.state < 3) {
            last_read.file_index = file_index;
            last_read.offset = read_offset;
            if (last_read.state < 1)
                last_read.state = 1;
        }
        cache_file_bulk_reader_set_io_status(in_out_asynchronous_marker, _asynchronous_io_in_progress);
    } else {
        cache_file_bulk_reader_set_io_status(in_out_asynchronous_marker, _asynchronous_io_failure);
    }
    return success;
}

void c_asynchronous_io_arena::close_file(long file_index)
{
#if !defined(_XBOX) || defined(__clang__)
    if ((unsigned long)file_index >= 32)
        return;
#endif
    if (valid_files.test(file_index)) {
        s_async_io_last_read *last = &last_read;
        if (file_index == last->file_index) {
            last->state = 0;
            last->file_index = -1;
        }
        if (files[file_index].outstanding_io_count > 0) {
            do {
#if !defined(_XBOX) || defined(__clang__)
                // Sound idle can drain this same port. Once it retires our last
                // read, blocking on the shared port would wait on another file.
                main_loop_pregame();
                if (files[file_index].outstanding_io_count > 0)
                    pump_io_completions(true);
#else
                update_with_quantum_entanglement(true);
#endif
            } while (files[file_index].outstanding_io_count > 0);
        }
        CloseHandle(files[file_index].file);
#if !defined(_XBOX) || defined(__clang__)
        files[file_index].file = NULL;
#endif
        valid_files.set(file_index, false);
    }
}



static __forceinline long cache_file_bulk_reader_first_slot(unsigned long mask)
{
    return 31 - _CountLeadingZeros(mask & -mask);
}

// @address 0x1c34f0 ?resource_stream_async@c_cache_file_tag_resource_runtime_manager@@QAAEJEJJV?$c_basic_buffer@X@@PAVc_asynchronous_io_marker@@@Z
unsigned char c_cache_file_tag_resource_runtime_manager::resource_stream_async(
    long resource_handle, unsigned char allowed_to_stream_unconditionally, long offset, long used_size, c_basic_buffer<void> stream_destination, c_asynchronous_io_marker *io_marker)
{
    bool success = false;
    if (resource_handle != -1)
    {
        s_cache_file_tag_resource_data *entry = (s_cache_file_tag_resource_data *)get_gestalt()->resources.address
            + (resource_handle & 0xffff);
        if (entry->resource_handle_salt == (resource_handle >> 16))
        {
            if (m_cache_streaming_data)
            {
                unsigned char alternate = false;
                unsigned long result = 0xFFFFFFFF;
                if (m_uber_location_table.m_file_location_table->get_streaming_location_cached_offset(entry->location_index, offset, used_size, &alternate, &result))
                {
                    success = tag_resource_cache_new_copy_resource_data(&m_threaded_tag_resource_cache, resource_handle, alternate != 0, result, used_size, stream_destination);
                    if (success)
                        cache_file_bulk_reader_set_io_status(io_marker, _asynchronous_io_success);
                }
            }
            if (!success)
            {
                const s_cache_file_zone_manifest *bits =
                    get_gestalt()->dvd_always_streaming_zone_manifests.begin();
                long absolute_index = resource_handle & 0xffff;
                bool loaded = bit_vector_test(bits->required_resources_bitvector.begin(), absolute_index) ||
                    bit_vector_test(bits->streamed_resources_bitvector.begin(), absolute_index);
                if (!m_cache_streaming_data || allowed_to_stream_unconditionally || loaded)
                {
                    long sel = entry->location_index;
                    s_indirect_cache_file_read_request request;
                    request.storage = stream_destination;
                    unsigned char alternate;
                    unsigned long result;
                    if (m_uber_location_table.m_file_location_table->get_streaming_location_io_offset(sel, offset, used_size, &alternate, &result))
                    {
                        long location;
                        if (alternate)
                            location = cache_file_resource_uber_location_table_get_optional_location_handle(&m_uber_location_table, sel);
                        else
                            location = cache_file_resource_uber_location_table_get_pageable_location_handle(&m_uber_location_table, sel);
                        request.location_identifier = m_resource_location_handler.get_location_indirect_identifier(location);
                        request.offset = result;
                        request.unaligned_read_size = used_size;
                        request.used_storage_size = used_size;
                        request.decompressor_identifier = -1;
                        request.valid_checksum = false;
                        return g_cache_file_io_arena.submit_indirect_async_read(get_location_atlas(), &request, io_marker);
                    }
                }
            }
        }
    }
    return success;
}

// 0x21aba0
void c_synchronous_bulk_reader_stream::sync(unsigned long time)
{
    m_io_arena->update_with_quantum_entanglement(time == 0xFFFFFFFF);
}

__forceinline void c_simple_io_pipe::clear_packet_flags()
{
    m_free_packets = 0;
    m_valid_packets = 0;
}

static void simple_io_pipe_reset_packets(c_simple_io_pipe::s_pipe_packet *packets)
{
    packets[0].reset(); packets[1].reset();
}

__forceinline void c_simple_io_pipe::reset()
{
    m_identifiers.value &= 3;
    clear_packet_flags();
    simple_io_pipe_reset_packets(m_packets);
    clear_packet_flags();
}

// Splits the buffer into 64 KB packets, two at most.
void c_simple_io_pipe::initialize(c_basic_buffer<void> decompression_buffer)
{
    unsigned long count = (decompression_buffer.m_size + 0xFFFF) >> 16;
    reset();
    if (count >= 2)
        count = 2;
    m_used_packets = (unsigned char)count;
    m_free_packets = (unsigned char)((1i64 << m_used_packets) - 1);
    const c_basic_buffer<void> *source = &decompression_buffer;
    unsigned long offset = 0;
    for (long index = 0; index < m_used_packets; index++) {
        c_basic_buffer<void> block;
        block.m_address = (char *)source->m_address + offset;
        block.m_size = 0x10000;
        m_packets[index].buffer = block;
        offset += 0x10000;
    }
}

// @address 0x22ba08 ??0c_cache_file_decompression_task@@QAA@KV?$c_basic_buffer@X@@PAVc_cache_file_decompressor@@_N@Z
c_cache_file_decompression_task::c_cache_file_decompression_task(unsigned long compressed_size, c_basic_buffer<void> decompression_buffer,
    c_cache_file_decompressor *decompressor, bool generate_checksum)
{
    m_io_pipe.initialize(decompression_buffer);
    m_total_bytes_initiated = 0;
    m_total_bytes_completed = 0;
    m_processed_compressed_size = 0;
    m_compressed_size = compressed_size;
    m_decompressor = decompressor;
    m_decompression_finished = 0;
    m_failed = 0;
    m_hash_initialized = 0;
    m_hash_committed = 0;
    m_generate_checksum = generate_checksum;
}

// @address 0x22bb00 ?finish_and_verify_hash@c_cache_file_decompression_task@@QAA_NPBUs_network_http_request_hash@@@Z
bool c_cache_file_decompression_task::finish_and_verify_hash(const s_network_http_request_hash *verify_decompression_hash)
{
    bool result = false;
    if (m_generate_checksum != 0 && m_hash_initialized != 0 && m_hash_committed == 0) {
        int digest[8];
        XHashMemoryEnd((const _XHASH_STATE *)m_hash_workspace, (unsigned char *)digest);
        if (verify_decompression_hash != 0) {
            result = memcmp(verify_decompression_hash, digest, XHASHMEMORY_DIGEST_SIZE) == 0;
        }
        m_hash_committed = 1;
    }
    return result;
}

// @address 0x22bb98 ?abort@c_cache_file_decompression_task@@QAAXPAVc_cache_file_read_stream@@@Z
void c_cache_file_decompression_task::abort(c_cache_file_read_stream *read_stream)
{
    if (m_generate_checksum != 0 && m_hash_initialized != 0 && m_hash_committed == 0) {
        int digest[6];
        XHashMemoryEnd((const _XHASH_STATE *)m_hash_workspace, (unsigned char *)digest);
        m_hash_committed = 1;
    }
    if (m_io_pipe.m_used_packets != 0) {
        unsigned char packet_index = 0;
        do {
            int mask = 1 << packet_index;
            if ((m_io_pipe.m_free_packets & mask) == 0 && (m_io_pipe.m_valid_packets & mask) == 0) {
                unsigned long used_size;
                bool read_success;
                while (!read_stream->read_finished(packet_index, &used_size, &read_success)) {
#if !defined(_XBOX) || defined(__clang__)
                    // This drain must finish before the task can be reused.
                    // A native sibling read may still be on disk.
                    read_stream->sync(port_cache_io_poll_delay_ms());
#else
                    read_stream->sync(0);
#endif
                }
            }
            packet_index++;
        } while (packet_index < m_io_pipe.m_used_packets);
    }
}

// @address 0x22c230 ?sync@c_cache_file_async_task_read_stream@@UAAXK@Z
void c_cache_file_async_task_read_stream::sync(unsigned long time)
{
    SleepEx(time, 1);
}

// @address 0x22c240 ?read_finished@c_cache_file_async_task_read_stream@@UAA_NJPAKPA_N@Z
bool c_cache_file_async_task_read_stream::read_finished(long read_index, unsigned long *out_used_size, bool *out_read_actual_success)
{
    bool finished = m_read_results[read_index].done.peek() != 0;
    if (finished)
    {
        if (m_read_results[read_index].error_code == 0)
        {
            unsigned long size = m_read_results[read_index].bytes_transferred;
            unsigned long remaining = m_unaligned_read_size - m_overlapped[read_index].offset + m_read_offset;
#if !defined(_XBOX) || defined(__clang__)
            // Submission already advanced past this block. A short host read can
            // omit alignment padding, but missing payload would strand the hash cursor.
            if (size < remaining && size < m_read_results[read_index].bytes_requested)
            {
                *out_read_actual_success = false;
                return true;
            }
#endif
            if (size <= remaining)
                remaining = size;
            *out_used_size = remaining;
            *out_read_actual_success = true;
        }
        else
        {
            *out_read_actual_success = false;
        }
    }
    return finished;
}



// 0x21b788
// @address 0x22c2d0 ?async_decompress_file_section_callback@@YA?AW4e_async_completion@@PAUs_async_task@@PAXJ@Z
e_async_completion async_decompress_file_section_callback(s_async_task *in_task, void *data, long data_size)
{
    s_async_decompress_file_section_task *task = static_cast<s_async_decompress_file_section_task *>(data);
    e_async_completion begin_completion = _async_completion_retry;
    c_cache_file_decompressor *decompressor = task->decompression_job.m_decompressor;
    if (!task->initialized_decompression) {
        if (decompressor->begin(task->uncompressed_output_buffer)) {
            begin_completion = _async_completion_retry;
            task->initialized_decompression = true;
        } else {
            begin_completion = _async_completion_done;
            *task->out_decompression_success = false;
        }
    }
    if (task->initialized_decompression) {
        e_async_completion completion;
        c_cache_file_decompression_task *decompression_job = &task->decompression_job;
        bool finished = decompression_job->done();
        if (!finished) {
            long abort_requested = 0;
            if (task->abort_signal)
                abort_requested = task->abort_signal->peek();
            if (abort_requested) {
#if !defined(_XBOX) || defined(__clang__)
                task->async_task_read_stream.cancel_pending_reads();
#endif
                decompression_job->abort(&task->async_task_read_stream);
                *task->out_decompression_success = false;
                completion = _async_completion_done;
            } else {
                decompression_job->run_decompression_loop(&task->async_task_read_stream);
                completion = _async_completion_retry;
            }
        } else {
            bool success = false;
            if (task->decompression_job.m_decompression_finished) {
                if (!task->valid_hash || decompression_job->finish_and_verify_hash(&task->verify_decompression_hash))
                    success = true;
            }
            *task->out_decompression_success = success;
            completion = _async_completion_done;
        }
        c_synchronized_long *out_bytes_read = task->out_bytes_read;
        if (out_bytes_read) {
            finished = decompression_job->done();
            if (!finished || task->decompression_job.m_decompression_finished) {
                unsigned long bytes_read = decompression_job->m_processed_compressed_size;
                if (bytes_read > decompression_job->m_compressed_size)
                    bytes_read = decompression_job->m_compressed_size;
                out_bytes_read->set(bytes_read);
            }
        }
        return completion;
    }
    return begin_completion;
}


// @address 0x111828 ?submit_indirect_async_read@c_asynchronous_io_arena@@QAA_NPAVc_indirect_cache_file_location_atlas@@PBUs_indirect_cache_file_read_request@@PAVc_asynchronous_io_marker@@@Z
bool c_asynchronous_io_arena::submit_indirect_async_read(
    c_indirect_cache_file_location_atlas *location_atlas, const s_indirect_cache_file_read_request *read_request, c_asynchronous_io_marker *out_async_request_done)
{
    s_indirect_cache_file_location location;
    bool result = false;
    if (location_atlas->get_location(read_request->location_identifier, &location)) {
        result = submit_async_read(location.file_index, location.offset + read_request->offset, read_request->unaligned_read_size, read_request->storage, out_async_request_done);
    }
    return result;
}


// @address 0x22c118 ?read@c_cache_file_async_task_read_stream@@UAA_NV?$c_basic_buffer@X@@KPAKJ@Z
bool c_cache_file_async_task_read_stream::read(c_basic_buffer<void> buffer, unsigned long offset, unsigned long *out_used_size, long read_index)
{
    bool result = false;
    *out_used_size = 0;
    unsigned long total = m_unaligned_read_size;
    if (offset <= total) {
        s_async_read_context *context = &m_overlapped[read_index];
#if !defined(_XBOX) || defined(__clang__)
        if (!port_cache_io_available(context)) return false;
#endif
        unsigned long size = buffer.m_size;
        unsigned long aligned = (total + 4095) & (unsigned long)~4095;
        unsigned long available = aligned - offset;
        unsigned long clamped = (size > available) ? available : size;
        unsigned long base = m_read_offset;
        s_simple_read_file_ex_overlapped_result *read_result = &m_read_results[read_index];
        context->offset_high = 0;
        context->offset = base + offset;
        context->completion = read_result;
        read_result->bytes_requested = clamped;
        read_result->done.set(0);
#if !defined(_XBOX) || defined(__clang__)
        unsigned long logical = size < total - offset ? size : total - offset;
        if (!port_cache_io_read_page(m_file_handle, buffer.m_address, logical, clamped,
            context, (void *)simple_read_file_ex_completion_routine))
#else
        unsigned long submit_available = ((m_unaligned_read_size + 4095) & (unsigned long)~4095) - offset;
        if (ReadFileEx(m_file_handle, buffer.m_address, (size > submit_available ? submit_available : size),
                (OVERLAPPED *)context, (LPOVERLAPPED_COMPLETION_ROUTINE)simple_read_file_ex_completion_routine) == 0)
#endif
        {
            GetLastError();
        } else {
            unsigned long final_size = m_unaligned_read_size - offset;
            if (size <= final_size)
                final_size = size;
            *out_used_size = final_size;
            result = true;
        }
    }
    return result;
}


// @address 0x721aa0 asynchronous_io_arena_dispose
void asynchronous_io_arena_dispose(void)
{
    for (long file_index = 0; file_index < 32; file_index++) {
        g_cache_file_io_arena.close_file(file_index);
    }
#if !defined(_XBOX) || defined(__clang__)
    port_cache_io_close(g_cache_file_io_arena.m_io_completion_port);
    g_cache_file_io_arena.m_io_completion_port = NULL;
#else
    CloseHandle(g_cache_file_io_arena.m_io_completion_port);
#endif
}

#if !defined(_XBOX) || defined(__clang__)
// Dynamic initialization of the arena (the Xbox compiler emits it itself):
// clears the request count and file flags, opens the completion port
// and registers the arena's dispose at exit.
__attribute__((constructor)) static void asynchronous_io_arena_initialize(void)
{
    g_cache_file_io_arena.outstanding_io_requests = 0;
    g_cache_file_io_arena.valid_files.fill(32, 0);
    g_cache_file_io_arena.m_io_completion_port = port_cache_io_open();
    atexit(asynchronous_io_arena_dispose);
}
#endif


// @address 0x22bca0 ?run_decompression_loop@c_cache_file_decompression_task@@QAAXPAVc_cache_file_read_stream@@@Z
void c_cache_file_decompression_task::run_decompression_loop(c_cache_file_read_stream *read_stream)
{
    if (!m_failed)
        try_to_read_another_buffer(read_stream);
    if (!m_failed && !m_decompression_finished)
        try_to_decompress_another_buffer();
    if (m_failed)
        abort(read_stream);
}

// @address 0x22bd20 ?try_to_read_another_buffer@c_cache_file_decompression_task@@QAAXPAVc_cache_file_read_stream@@@Z
void c_cache_file_decompression_task::try_to_read_another_buffer(c_cache_file_read_stream *read_stream)
{
    c_cache_file_decompression_task *task = this;
    while (cache_file_bulk_reader_first_slot(task->m_io_pipe.m_free_packets) != -1 && task->m_total_bytes_initiated < task->m_compressed_size)
    {
        c_simple_io_pipe *pipe = &task->m_io_pipe;
        long index = cache_file_bulk_reader_first_slot(pipe->m_free_packets);
        volatile unsigned char *free_packets = &pipe->m_free_packets;
        unsigned long mask = 1 << index;
        *free_packets = *free_packets & (unsigned char)~mask;
        s_simple_io_pipe_identifiers identifiers;
        identifiers.value = pipe->m_identifiers.value;
        pipe->m_packets[index].sequence_id.sequence_id = identifiers.next_read_id;
        s_simple_io_pipe_identifiers next_identifiers;
        next_identifiers.value = pipe->m_identifiers.value;
        ++next_identifiers.next_read_id;
        pipe->m_identifiers.value = next_identifiers.value;
        pipe->m_packets[index].sequence_id.used_size = 0;
        unsigned long used_size;
        const c_simple_io_pipe::s_pipe_packet *packet = &pipe->m_packets[index];
        if (read_stream->read(packet->buffer, task->m_total_bytes_initiated, &used_size, index))
            task->m_total_bytes_initiated += used_size;
        else
        {
            c_simple_io_pipe *failed_pipe = &task->m_io_pipe;
            failed_pipe->m_packets[index].sequence_id.used_size = 0;
            failed_pipe->m_valid_packets |= mask;
            task->m_failed = true;
        }
    }
    if (!task->m_failed)
    {
        if (!task->m_hash_initialized && task->m_generate_checksum)
            task->m_hash_initialized = security_incremental_hash_begin(task->m_hash_workspace, sizeof(task->m_hash_workspace), true);
        read_stream->sync(0);
    }
    else
        task->abort(read_stream);
    if (task->m_io_pipe.m_used_packets != 0)
    {
        unsigned char packet_index = 0;
        do
        {
            if ((task->m_io_pipe.m_free_packets & (1 << packet_index)) == 0 && (task->m_io_pipe.m_valid_packets & (1 << packet_index)) == 0)
            {
                unsigned long used_size;
                bool read_success;
                if (read_stream->read_finished(packet_index, &used_size, &read_success))
                {
                    if (read_success)
                    {
                        c_simple_io_pipe *pipe = &task->m_io_pipe;
                        long index = packet_index;
                        task->m_total_bytes_completed += used_size;
                        pipe->m_packets[index].sequence_id.used_size = used_size;
                        pipe->m_valid_packets |= (1 << index);
                    }
                    else
                        task->m_failed = true;
                }
            }
            packet_index++;
        } while (packet_index < task->m_io_pipe.m_used_packets);
    }
}

// @address 0x22bf80 ?try_to_decompress_another_buffer@c_cache_file_decompression_task@@QAAXXZ
void c_cache_file_decompression_task::try_to_decompress_another_buffer()
{
    c_simple_io_pipe *pipe = &m_io_pipe;
    if (pipe->find_next_output_packet_index() != -1)
    {
        long index = pipe->find_next_output_packet_index();
        c_basic_buffer<void> decompressed_buffer;
        long mask = 1 << index;
        pipe->m_valid_packets &= ~mask;
        s_simple_io_pipe_identifiers identifiers;
        identifiers.value = pipe->m_identifiers.value;
        identifiers.next_write_id++;
        pipe->m_identifiers.value = identifiers.value;
        c_simple_io_pipe::s_pipe_packet *packet = &pipe->m_packets[index];
        s_simple_io_pipe_packet_identifier packet_identifier;
        packet_identifier.value = packet->sequence_id.value;
        c_basic_buffer<void> buffer = packet->buffer;
        c_basic_buffer<void> input_buffer;
        input_buffer.m_address = buffer.m_address;
        input_buffer.m_size = packet_identifier.used_size;
        bool success = m_decompressor->decompress_buffer(input_buffer, &decompressed_buffer);
        m_processed_compressed_size += input_buffer.m_size;
        if (!success)
        {
            pipe->m_valid_packets &= ~mask;
            pipe->m_free_packets |= mask;
            m_failed = true;
        }
        else
        {
            pipe->m_valid_packets &= ~mask;
            pipe->m_free_packets |= mask;
            if (m_hash_initialized && decompressed_buffer.m_size)
                XHashMemoryUpdate((_XHASH_STATE *)m_hash_workspace, decompressed_buffer.m_address, decompressed_buffer.m_size);
        }
    }
    else if (m_processed_compressed_size >= m_compressed_size)
    {
        c_basic_buffer<void> decompressed_buffer;
        if (m_decompressor->finish(&decompressed_buffer))
        {
            if (m_hash_initialized && decompressed_buffer.m_size)
                XHashMemoryUpdate((_XHASH_STATE *)m_hash_workspace, decompressed_buffer.m_address, decompressed_buffer.m_size);
            m_decompression_finished = true;
        }
        else
            m_failed = true;
    }
}
