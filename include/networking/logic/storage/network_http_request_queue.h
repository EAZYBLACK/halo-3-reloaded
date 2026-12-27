#ifndef NETWORKING_LOGIC_STORAGE_NETWORK_HTTP_REQUEST_QUEUE_H
#define NETWORKING_LOGIC_STORAGE_NETWORK_HTTP_REQUEST_QUEUE_H

// Functions defined in tu/networkinglibxbox/network_http_request_queue.cpp.

extern "C" void make_url(const char *url, char *out_url);

#include <string.h>
#include "memory/static_arrays.h"
#include "networking/logic/storage/network_http_request_hash.h"
#include "networking/http_request_types.h"
#include "networking/online_lsp_server_acquire_result_types.h"
#include "networking/tools/http_client.h"
#include "networking/online/online_lsp_manager.h"
#include "multithreading/critical_section_scope.h"

class c_network_http_request_queue;
extern "C" const char k_http_request_queue_name_format[]; // "http request queue - %s"

class c_network_http_request_description {
public:
    __forceinline c_network_http_request_description() :
        m_url(),
        m_request_type(_http_request_type_get),
        m_has_file_hash(false),
        m_extra_headers(),
        m_post_source()
    {
    }
    c_network_http_request_description(const char *relative_url, e_http_request_type request_type);
    __forceinline const c_static_string<256> *get_url() const { return &m_url; }
    __forceinline e_http_request_type get_request_type() const { return m_request_type; }
    __forceinline const c_http_post_source *get_post_source() const { return &m_post_source; }
    __forceinline const char *get_headers() const { return m_extra_headers.get_string(); }
private:
    friend class c_http_buffer_downloader;

    c_static_string<256> m_url;
    e_http_request_type m_request_type;
    bool m_has_file_hash;
    s_network_http_request_hash m_file_hash;
    c_static_string<1024> m_extra_headers;
    c_http_post_source m_post_source;
};

enum e_network_http_request_state {
    _network_http_request_state_none,
    _network_http_request_state_running
};

enum e_network_http_request_result {
    _network_http_request_result_pending,
    _network_http_request_result_succeeded,
    _network_http_request_result_failed,
    _network_http_request_result_reset
};

enum e_network_http_request_queue_failure_reason {
    _network_http_request_queue_failure_reason_unknown,
    _network_http_request_queue_failure_reason_file_not_found,
    _network_http_request_queue_failure_reason_bad_request,
    _network_http_request_queue_failure_reason_internal_server_error
};

enum e_network_http_request_queue_type {
    _network_http_request_queue_type_required,
    _network_http_request_queue_type_optional,
    k_network_http_request_queue_type_count
};

enum e_client_usage_type {
    _client_usage_type_stream,
    _client_usage_type_fill_buffer
};

class c_network_http_request_item {
public:
    __forceinline c_network_http_request_item() :
        m_request_state(_network_http_request_state_none),
        m_queue(0),
        m_request_description(),
        m_fill_buffer_length(0),
        m_fill_buffer_progress(0),
        m_retries_remaining(0)
    {
    }
    __forceinline c_network_http_request_item(long request_cookie, c_network_http_request_queue *queue,
        e_online_lsp_service_type service_type, const c_network_http_request_description *request_description) :
        m_request_cookie(request_cookie),
        m_request_state(_network_http_request_state_none),
        m_queue(queue),
        m_request_description(*request_description),
        m_service_type(service_type),
        m_fill_buffer_length(0),
        m_fill_buffer_progress(0)
    {
        {
            c_critical_section_scope lock(k_crit_section_lsp_manager);
        }
        m_retries_remaining = 2;
    }
    __forceinline long get_request_cookie() const { return m_request_cookie; }
    __forceinline e_network_http_request_state get_request_state() const { return m_request_state; }
    __forceinline void set_request_state(e_network_http_request_state value) { m_request_state = value; }
    __forceinline const c_network_http_request_description *get_description() const { return &m_request_description; }
    __forceinline e_online_lsp_service_type get_service_type() const { return m_service_type; }
    __forceinline void set_client_usage_type(e_client_usage_type value) { m_client_usage_type = value; }
    __forceinline long get_retries_remaining() const { return m_retries_remaining; }
    __forceinline void failed(bool allow_retry) {
        m_retries_remaining = allow_retry ? m_retries_remaining - 1 : 0;
    }
    __forceinline char *get_fill_buffer() const { return m_fill_buffer; }
    __forceinline void set_fill_buffer(char *value) { m_fill_buffer = value; }
    __forceinline long get_fill_buffer_length() const { return m_fill_buffer_length; }
    __forceinline void set_fill_buffer_length(long value) { m_fill_buffer_length = value; }
    __forceinline long get_fill_buffer_progress() const { return m_fill_buffer_progress; }
    __forceinline void set_fill_buffer_progress(long value) { m_fill_buffer_progress = value; }
private:
    long m_request_cookie;
    e_network_http_request_state m_request_state;
    c_network_http_request_queue *m_queue;
    c_network_http_request_description m_request_description;
    e_client_usage_type m_client_usage_type;
    e_online_lsp_service_type m_service_type;
    char *m_fill_buffer;
    long m_fill_buffer_length;
    long m_fill_buffer_progress;
    long m_retries_remaining;
};

typedef char http_request_description_layout_check[(sizeof(void *) != 4 || (sizeof(c_network_http_request_description) == 0x654)) ? 1 : -1];
typedef char http_request_item_layout_check[(sizeof(void *) != 4 || sizeof(c_network_http_request_item) == 0x678) ? 1 : -1];

class c_network_http_request_queue {
public:
    static __forceinline c_network_http_request_queue *get(e_network_http_request_queue_type queue_type);
    c_network_http_request_queue(e_network_http_request_queue_type queue_type);
    void cancel_request(long request_cookie);
    long start_request(e_online_lsp_service_type service_type, const c_network_http_request_description *request_description);
    long start_request_into_buffer(e_online_lsp_service_type service_type,
        const c_network_http_request_description *request_description, char *buffer, long buffer_length);
    e_network_http_request_result is_fill_buffer_complete(long request_cookie, long *bytes_read,
        s_network_http_request_hash *out_file_hash, e_network_http_request_queue_failure_reason *out_failure_reason);
private:
    bool run_request(char *buffer, long buffer_length, long *out_bytes_read, bool *out_request_completed, long *out_http_response_code);
    e_network_http_request_result read_bytes_internal(c_network_http_request_item *request_item, char *buffer,
        long buffer_length, long *out_bytes_read, bool *out_item_was_removed,
        e_network_http_request_queue_failure_reason *out_failure_reason);
    e_network_http_request_result acquire_server(c_network_http_request_item *request_item);
    void request_failed(c_network_http_request_item *request_item, bool allow_retry, bool report_as_network_failure);
    __forceinline c_network_http_request_item *find_http_request_item_from_cookie(long request_cookie);
    __forceinline long find_http_request_item_index(const c_network_http_request_item *request_item);
    __forceinline void remove_first_item_from_queue();
    e_network_http_request_queue_type m_queue_type;
    long m_next_request_cookie;
    long m_file_queue_count;
    c_network_http_request_item m_network_http_request_items[32];
    long m_lsp_connection_token;
    long m_server_ip;
    unsigned short m_server_port;
    c_http_client m_http_client;
    c_http_get_stream m_http_get_stream;
    c_http_post_stream m_http_post_stream;
};

extern c_network_http_request_queue g_network_http_request_queues[k_network_http_request_queue_type_count];

__forceinline c_network_http_request_queue *c_network_http_request_queue::get(e_network_http_request_queue_type queue_type)
{
    return &g_network_http_request_queues[queue_type];
}

typedef char network_http_request_queue_size_check[(sizeof(void *) != 4 || ((sizeof(c_network_http_request_queue) == 0xf858) )) ? 1 : -1];

extern c_static_string<256> g_storage_url_subdirectory;
#endif // NETWORKING_LOGIC_STORAGE_NETWORK_HTTP_REQUEST_QUEUE_H
