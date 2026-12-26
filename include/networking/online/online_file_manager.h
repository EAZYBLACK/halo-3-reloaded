#ifndef NETWORKING_ONLINE_ONLINE_FILE_MANAGER_H
#define NETWORKING_ONLINE_ONLINE_FILE_MANAGER_H

#include <string.h>
#include <stddef.h>
class c_online_file_manager;
extern c_online_file_manager g_online_file_manager;
#include "cseries/async.h"
#include "networking/online/online_file_work_item_types.h"
#include "networking/tools/http_client.h"
#include "saved_games/buffered_file_writer_types.h"
#include "tag_files/file_reference.h"
#include "interface/c_signed_in_users_watcher.h"
#include "interface/queued_work_item_status_state_types.h"
#include "multithreading/synchronized_value.h"
#include "cseries/async_block.h"
#include "cseries/async_helpers.h"
#include "zlib/blam_zlib_memory_types.h"
#include "zlib/zlib.h"

enum e_map_memory_configuration;
struct s_work_item_transfer_task;

struct s_queued_work_item {
    e_queued_work_item_type type;
    s_online_file_description description;
    long priority;
    char server_identifier[33];
    unsigned __int64 user_xuid;
    unsigned __int64 share_identifier;
    long slot_index;
    bool from_auto_queue;
    char name[256];
};

struct s_online_file_buffered_writer : c_aligned_buffered_file_writer {
    char write_buffer[4096];
};

class c_online_files_enqueuer {
private:
    static e_async_completion async_do_enqueue_for_transfer(s_async_task *task);
public:
    __forceinline c_online_files_enqueuer() : m_enqueue_for_transfer_async_task_id(-1), m_enqueue_for_transfer_async_task_signal(0), m_enqueue_for_transfer_async_task_success(0)
    {
        memset(m_enqueue_queue, 0, sizeof(m_enqueue_queue));
    }
    static __forceinline e_async_completion (*enqueue_callback())(s_async_task *) { return async_do_enqueue_for_transfer; }
    __forceinline void enqueue_for_transfer(const s_queued_work_item *work_item)
    {
        if (m_enqueue_for_transfer_async_task_id != -1)
            internal_async_yield_until_done(&m_enqueue_for_transfer_async_task_signal, simple_yield_function, true, false, 0, 0);
        for (long index = 0; index < sizeof(m_enqueue_queue) / sizeof(m_enqueue_queue[0]); index++)
        {
            if (m_enqueue_queue[index].type == _queued_work_item_type_none)
            {
                m_enqueue_queue[index] = *work_item;
                break;
            }
        }
    }
    void update(bool *out_files_changed);
    s_queued_work_item m_enqueue_queue[8];
    long m_enqueue_for_transfer_async_task_id;
    c_synchronized_long m_enqueue_for_transfer_async_task_signal;
    c_synchronized_long m_enqueue_for_transfer_async_task_success;
    s_queued_work_item m_enqueue_for_transfer_work_item;
};

union u_online_file_transfer_data {
    struct {
        s_queued_work_item_status_tracker transfers[16];
        long enumerated_files_count;
        long highest_priority;
        long lowest_priority;
    } enumeration;
    struct {
        s_file_reference queued_file;
        s_file_reference transfer_file;
        s_queued_work_item work_item;
        char url[256];
    } upload;
    struct {
        s_file_reference queued_file;
        s_file_reference transfer_file;
        s_file_reference decompressed_file;
        s_blam_zlib_memory zlib_memory;
        z_stream_s stream;
        s_queued_work_item work_item;
    } compression;
    struct {
        s_file_reference queued_file;
        s_file_reference transfer_file;
        s_queued_work_item work_item;
        char input[256];
        char output[256];
    } download;
};

class c_online_files_active_transfer_tracker {
public:
    // values of c_online_files_active_transfer_tracker::m_state
    enum e_tracker_state
    {
        _tracker_state_none = 0,
        _tracker_state_refresh_running
    };

    void set_transfers(s_queued_work_item_status_tracker *new_active_transfers, long new_active_transfer_count, bool *transfers_list_changed);
    void update_transfer_status(const char *base_filename, e_queued_work_item_status_state status_state, float progress_ratio);
    bool get_transfer_status(long transfer_index, s_queued_work_item_status *out_transfer_status) const;
    bool get_transfer_status_by_slot(unsigned __int64 share_identifier, long slot_index, s_queued_work_item_status *out_transfer_status) const;
    __forceinline void mark_dirty()
    {
        m_need_refresh = true;
    }
    __forceinline void refresh()
    {
        m_file_share_changed_dirty_token++;
        m_need_refresh = true;
    }
    __forceinline void update();
    __forceinline long get_transfer_count() const { return m_active_transfer_count; }
    s_queued_work_item_status_tracker m_active_transfers[16];
    long m_active_transfer_count;
    long m_file_share_changed_dirty_token;
    bool m_need_refresh;
    long m_state;
    long m_current_async_task_id;
    volatile long m_current_async_task_signal;
    volatile long m_current_async_task_success;
    bool m_transfers_list_changed;
    c_signed_in_users_watcher m_users_watcher;
private:
    void start_enumerate_files();
    static e_async_completion async_do_enumerate_files(s_async_task *task);
    __forceinline void sort_transfers();
};

struct s_online_file_manager_self {
    // match: the constructor only ever runs on the one global instance g_online_file_manager
    __forceinline s_online_file_manager_self();
};

class c_online_file_manager : s_online_file_manager_self {
public:
    c_online_file_manager();
    void stop();
    __forceinline void set_upstream_quota(long bytes_per_second)
    {
        if (m_quota_upstream_bytes_per_second_test_override == -1)
            m_http_client.set_upstream_quota(bytes_per_second);
    }
    static __forceinline c_online_file_manager *get()
    {
        return (c_online_file_manager *)(&g_online_file_manager);
    }
    __forceinline void memory_initialize(e_map_memory_configuration memory_configuration);
    void enqueue_for_transfer(e_queued_work_item_type work_item_type, const s_online_file_description *description, const char *source_filename,
        const char *server_identifier, unsigned __int64 user_xuid, unsigned __int64 share_identifier, long slot_index, bool from_auto_queue);
    void attempt_failed(bool failure_was_fatal, const s_queued_work_item_status_tracker *queued_file);
    void update();
    __forceinline void start()
    {
        if (m_compression_scratch_buffer && !m_running)
        {
            m_running = true;
            m_upload_directory_dirty = true;
            m_active_transfer_tracker.refresh();
        }
    }
    __forceinline const c_online_files_active_transfer_tracker *get_active_transfers() const { return &m_active_transfer_tracker; }
    bool m_running;
    long m_state;
    bool m_upload_directory_dirty;
    bool m_failed_last_attempt;
    bool m_failed_attempt_message_shown;
    c_synchronized_long m_highest_priority;
    c_synchronized_long m_lowest_priority;
    long m_next_refresh_milliseconds;
    void *m_compression_scratch_buffer;
    long m_compression_scratch_buffer_size;
    c_http_client m_http_client;
    c_http_post_stream m_http_post_stream;
    c_http_get_stream m_http_get_stream;
    long m_quota_upstream_bytes_per_second_test_override;
    long m_current_async_task_id;
    c_synchronized_long m_current_async_task_signal;
    struct s_sync_word {
        volatile long m_value;
        __forceinline s_sync_word() : m_value(0) {}
        __forceinline long *operator&() { return (long *)&m_value; }
    };
    s_sync_word m_current_async_task_success;
    s_sync_word m_current_async_task_cancelled;
    bool m_current_async_task_failure_was_fatal;
    long m_bump_transfer_priority_async_task_id;
    c_synchronized_long m_bump_transfer_priority_async_task_signal;
    long m_cancel_transfer_async_task_id;
    c_synchronized_long m_cancel_transfer_async_task_signal;
    c_online_files_enqueuer m_enqueuer;
    c_signed_in_users_watcher m_users_watcher;
    c_online_files_active_transfer_tracker m_active_transfer_tracker;
    s_online_file_buffered_writer writer;
    u_online_file_transfer_data m_state_data;
private:
    void start_enumerate_files();
    void end_enumerate_files();
    void setup_task(s_work_item_transfer_task *task);
    static void create_file_reference_with_extension(s_file_reference *destination_file_reference, const char *base_filename, const char *extension);
    void start_compressing_file(const s_queued_work_item_status_tracker *status_tracker);
    void start_uploading_file(const s_queued_work_item_status_tracker *status_tracker, bool resume_upload);
    void start_downloading_file(const s_queued_work_item_status_tracker *status_tracker, bool resume_download);
    void start_decompressing_file(const s_queued_work_item_status_tracker *status_tracker);
    static e_async_completion async_do_enumerate_and_or_cleanup_files(s_async_task *task);
    static e_async_completion async_do_upload(s_async_task *task);
    static e_async_completion async_do_compression(s_async_task *task);
    static e_async_completion async_do_download(s_async_task *task);
    static e_async_completion async_do_bump_transfer_priority(s_async_task *task);
    static e_async_completion async_do_decompression(s_async_task *task);
public:
  void bump_transfer_priority(char const *transfer_name);
};

typedef char online_file_manager_size_check[(sizeof(void *) != 4 || sizeof(c_online_file_manager) == 0x76f8) ? 1 : -1];
typedef char online_file_manager_http_offset[(sizeof(void *) != 4 || ((offsetof(c_online_file_manager, m_http_client) == 0x20))) ? 1 : -1];
typedef char online_file_manager_quota_offset[(sizeof(void *) != 4 || ((offsetof(c_online_file_manager, m_quota_upstream_bytes_per_second_test_override) == 0x295c))) ? 1 : -1];
typedef char online_file_transfer_data_size[(sizeof(void *) != 4 || sizeof(u_online_file_transfer_data) == 0x1410) ? 1 : -1];
typedef char online_file_compression_work_item_offset[(sizeof(void *) != 4 || offsetof(u_online_file_transfer_data, compression.work_item) == 0x370) ? 1 : -1];
typedef char online_files_enqueuer_size[(sizeof(void *) != 4 || sizeof(c_online_files_enqueuer) == 0x14e0) ? 1 : -1];
#endif
