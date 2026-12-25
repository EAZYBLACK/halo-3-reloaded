#ifndef CACHE_CACHE_FILES_PENDING_LOAD_TYPES_H
#define CACHE_CACHE_FILES_PENDING_LOAD_TYPES_H

#include "cache/cache_file_header.h"
#include "cseries/cseries.h"
#include "multithreading/synchronized_value.h"

enum e_cache_copy_state
{
    _cache_copy_state_idle = 0,
    // TU2 (guessed name): new state 1, mounts an external map's content package before it is opened;
    // every later state moved up by one
    _cache_copy_state_mount_dlc = 1,
    _cache_copy_state_create_source_file = 2,
    _cache_copy_state_verify_create_source_file = 3,
    _cache_copy_state_read_dvd_header = 4,
    _cache_copy_state_verify_read_dvd_header = 5,
    _cache_copy_state_get_dvd_file_size = 6,
    _cache_copy_state_verify_get_dvd_file_size = 7,
    _cache_copy_state_find_free_map_and_clear_header = 8,
    _cache_copy_state_verify_find_free_map_and_clear_header = 9,
    _cache_copy_state_flush_clear_header = 10,
    _cache_copy_state_start_copying_map_data = 11,
    _cache_copy_state_copy_map_data = 12,
    _cache_copy_state_verify_copy_map_data = 13,
    _cache_copy_state_prepare_copy_thread = 14,
    _cache_copy_state_kick_off_copy_thread = 15,
    _cache_copy_state_finish_copy_from_thread = 16,
    _cache_copy_state_flush_after_copy = 17,
    _cache_copy_state_write_header = 18,
    _cache_copy_state_verify_write_header = 19,
    _cache_copy_state_mark_file_as_loaded = 20,
    _cache_copy_state_halt = 21,
    _cache_copy_state_close_source_file = 22,
    _cache_copy_state_finish = 23,
};

enum e_cache_copy_finish_reason
{
    _cache_copy_finish_reason_invalid = 0,
    _cache_copy_finish_reason_copied = 1,
    _cache_copy_finish_reason_cancelled = 2,
    _cache_copy_finish_reason_failed = 3
};

struct s_cache_copy_request {
    c_static_string<256> map_name;
    long action;
};

struct s_cache_file_copy_globals {
    s_cache_file_header copy_file_header;
    c_synchronized_long copy_bytes_transferred;
    long copy_start_time_ms;
    long intended_copy_bytes_transferred;
    long total_copy_bytes_transferred;
    unsigned char nuke_cache_file_success;
    bool validify_cache_file_success;
    volatile unsigned long source_file_size;
    long copy_task_id;
    long last_copy_state;
    long copy_state;
    long finish_reason;
    c_synchronized_long copy_task_is_done;
    long copying_to_map_file_index;
    void *source_file_handle;
    c_synchronized_long copy_abort_signal;
    bool copy_finished_success;
    char *buffer;
    long buffer_size;
    bool release_buffer;
    c_static_string<256> copying_map_file_path;
    s_cache_copy_request current_request;
    s_cache_copy_request pending_request;
    long running_realtime_checksum;
};

typedef char pending_load_copy_state_offset_check[(offsetof(s_cache_file_copy_globals, copy_state) == 0x3020) ? 1 : -1];
typedef char pending_load_copy_abort_signal_offset_check[(sizeof(void *) != 4 || ((offsetof(s_cache_file_copy_globals, copy_abort_signal) == 0x3034))) ? 1 : -1];
STATIC_ASSERT(offsetof(s_cache_file_copy_globals, source_file_size) == 0x3014, pending_load_bytes_total_offset);
STATIC_ASSERT_ABI32(offsetof(s_cache_file_copy_globals, buffer) == 0x303c, pending_load_copy_buffer_offset);
STATIC_ASSERT_ABI32(offsetof(s_cache_file_copy_globals, current_request) == 0x3148, pending_load_current_request_offset);
STATIC_ASSERT_ABI32(offsetof(s_cache_file_copy_globals, running_realtime_checksum) == 0x3350, pending_load_checksum_offset);
STATIC_ASSERT_ABI32(sizeof(s_cache_file_copy_globals) == 0x3358, pending_load_size);

#endif
