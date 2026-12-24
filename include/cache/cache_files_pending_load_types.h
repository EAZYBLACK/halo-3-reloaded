#ifndef CACHE_CACHE_FILES_PENDING_LOAD_TYPES_H
#define CACHE_CACHE_FILES_PENDING_LOAD_TYPES_H

#include "cache/cache_file_header.h"
#include "cseries/cseries.h"
#include "multithreading/synchronized_value.h"

enum e_cache_file_copy_state
{
    _cache_file_copy_idle = 0,
    // TU2 (guessed name): new state 1, mounts an external map's content package before it is opened;
    // every later state moved up by one
    _cache_file_copy_make_source_ready = 1,
    _cache_file_copy_open_source = 2,
    _cache_file_copy_source_opened = 3,
    _cache_file_copy_read_header = 4,
    _cache_file_copy_verify_header = 5,
    _cache_file_copy_get_size = 6,
    _cache_file_copy_verify_size = 7,
    _cache_file_copy_create_destination = 8,
    _cache_file_copy_destination_created = 9,
    _cache_file_copy_flush_destination = 10,
    _cache_file_copy_begin_copy = 11,
    _cache_file_copy_copy_chunk = 12,
    _cache_file_copy_chunk_copied = 13,
    _cache_file_copy_begin_stream = 14,
    _cache_file_copy_stream = 15,
    _cache_file_copy_stream_finished = 16,
    _cache_file_copy_flush_complete = 17,
    _cache_file_copy_write_header = 18,
    _cache_file_copy_header_written = 19,
    _cache_file_copy_complete = 20,
    _cache_file_copy_cancel = 21,
    _cache_file_copy_close_source = 22,
    _cache_file_copy_finish = 23,
};

enum e_cache_file_copy_result
{
    _cache_file_copy_pending = 0,
    _cache_file_copy_succeeded = 1,
    _cache_file_copy_cancelled = 2,
    _cache_file_copy_failed = 3
};

struct s_cache_files_windows_cached_map {
    c_static_string<256> name;
    long level;
};

struct s_cache_files_windows_pending_load {
    s_cache_file_header header;
    c_synchronized_long copy_bytes_transferred;
    long copy_start_time;
    long intended_copy_bytes_transferred;
    long total_copy_bytes_transferred;
    unsigned char nuke_cache_file_success;
    bool validify_cache_file_success;
    volatile unsigned long source_file_size;
    long task_id;
    long last_copy_state;
    long copy_state;
    long finish_reason;
    c_synchronized_long task_done;
    long copying_to_map_file_index;
    void *source_file_handle;
    c_synchronized_long copy_abort_signal;
    bool copy_finished_success;
    char *buffer;
    long buffer_size;
    bool release_copy_buffer;
    c_static_string<256> m_copying_map_file_path;
    s_cache_files_windows_cached_map m_cached_maps[2];
    long checksum;
};

typedef char pending_load_copy_state_offset_check[(offsetof(s_cache_files_windows_pending_load, copy_state) == 0x3020) ? 1 : -1];
typedef char pending_load_copy_abort_signal_offset_check[(sizeof(void *) != 4 || ((offsetof(s_cache_files_windows_pending_load, copy_abort_signal) == 0x3034))) ? 1 : -1];
STATIC_ASSERT(offsetof(s_cache_files_windows_pending_load, source_file_size) == 0x3014, pending_load_bytes_total_offset);
STATIC_ASSERT_ABI32(offsetof(s_cache_files_windows_pending_load, buffer) == 0x303c, pending_load_copy_buffer_offset);
STATIC_ASSERT_ABI32(offsetof(s_cache_files_windows_pending_load, m_cached_maps) == 0x3148, pending_load_cached_maps_offset);
STATIC_ASSERT_ABI32(offsetof(s_cache_files_windows_pending_load, checksum) == 0x3350, pending_load_checksum_offset);
STATIC_ASSERT_ABI32(sizeof(s_cache_files_windows_pending_load) == 0x3358, pending_load_size);

#endif
