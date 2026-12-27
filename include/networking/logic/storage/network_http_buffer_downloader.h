#ifndef NETWORKING_LOGIC_STORAGE_NETWORK_HTTP_BUFFER_DOWNLOADER_H
#define NETWORKING_LOGIC_STORAGE_NETWORK_HTTP_BUFFER_DOWNLOADER_H

#include "networking/logic/storage/network_http_request_hash.h"
#include "networking/tools/http_stream.h"
#include "networking/logic/storage/network_http_request_queue.h"
#include "networking/online/online_lsp_service_type.h"
#include <stddef.h>

struct s_network_storage_cache_key;
enum e_online_lsp_service_type;
enum e_download_status;

enum e_automatic_retry_mode
{
    _automatic_retry_mode_none,
    _automatic_retry_mode_failed,
    _automatic_retry_mode_failed_or_file_not_found
};

// c_url_string has no March assert naming its header. Kept beside its by-value user
// alongside the downloader that stores it by value. online_url.h makes each address the game fetches.
class c_url_string
{
public:
    enum e_cachable_type
    {
        _cachable_type_no,
        _cachable_type_on_success,
        _cachable_type_on_success_and_failure
    };
    __forceinline c_url_string() : m_service_type(_online_lsp_service_type_title_files), m_cachable_type(_cachable_type_no), m_untracked_cache_lifetime_seconds(600), m_request_type(_network_http_request_queue_type_required) {}
    __forceinline c_url_string(const char *url, e_cachable_type cachable_type) :
        m_url_string(url), m_service_type(_online_lsp_service_type_title_files), m_cachable_type(cachable_type), m_untracked_cache_lifetime_seconds(600), m_request_type(_network_http_request_queue_type_required) {}
    __forceinline void set(const c_url_string *url)
    {
        m_cachable_type = url->m_cachable_type;
        m_url_string.set(url->get_string());
        m_untracked_cache_lifetime_seconds = url->m_untracked_cache_lifetime_seconds;
        m_service_type = url->m_service_type;
        m_request_type = url->m_request_type;
    }
    __forceinline bool is_empty() const { return m_url_string.is_empty(); }
    __forceinline bool is_equal(const c_url_string *url) const
    {
        return m_service_type == url->m_service_type && m_cachable_type == url->m_cachable_type &&
            m_untracked_cache_lifetime_seconds == url->m_untracked_cache_lifetime_seconds &&
            m_url_string.is_equal(url->get_string()) && m_request_type == url->m_request_type;
    }
    __forceinline const char *get_string() const { return m_url_string.get_string(); }
    __forceinline c_static_string<256> *get_url_string() { return &m_url_string; }
    __forceinline void set_cachable(e_cachable_type cachable_type) { m_cachable_type = cachable_type; }
    __forceinline void set_untracked_cache_lifetime_seconds(long seconds) { m_untracked_cache_lifetime_seconds = seconds; }
    __forceinline void set_service_type(long service_type) { m_service_type = service_type; }
    __forceinline void set_request_type(long request_type) { m_request_type = request_type; }

    c_static_string<256> m_url_string;
    long m_service_type;
    long m_cachable_type;
    long m_untracked_cache_lifetime_seconds;
    long m_request_type;
};

// March's methods/asserts: networking\logic\storage\network_http_buffer_downloader.cpp.
// The buffer constructor initializes the URL, request tokens, and retry state.
// The URL and download status are queried independently.
class c_http_buffer_downloader
{
public:
    enum e_internal_status
    {
        _internal_status_none,
        _internal_status_cache_retrieving,
        _internal_status_download_started,
        _internal_status_download_pending,
        _internal_status_cache_submitting,
        _internal_status_succeeded,
        _internal_status_failed,
        _internal_status_failed_file_not_found
    };
    // The buffer constructor supplies the download destination.
    // March initializes the URL/post source, request/cache tokens, buffer, status and retry fields.
    c_http_buffer_downloader();
    c_http_buffer_downloader(char *buffer, long buffer_length);
    __forceinline virtual ~c_http_buffer_downloader() { reset(); }
    void reset();
    // Moves the download on: from the cache, over the network, into the cache, or on to the next retry.
    void update();
    long get_data(const char **out_data, long *out_data_length);
    __forceinline long get_data_no_update(const char **out_data, long *out_data_length) const;
    // Fetches another address: starts again if it differs from the current one.
    void set_url(const c_url_string *url);
    void set_hash(const s_network_http_request_hash *hash);
    // set_hash(NULL), as the callers that always clear it compile it.
    __forceinline void clear_hash()
    {
        if (m_use_specified_hash == true)
        {
            reset();
            m_use_specified_hash = false;
        }
    }
    // March: m_buffer = buffer; m_buffer_size = buffer_size.
    void set_download_buffer(char *buffer, long buffer_size);
    // March: if (source) { m_post_source = *source; m_http_post_source_set = true; }
    //        else m_http_post_source_set = false. No staged caller instantiates this setter.
    void set_http_post_source(const c_http_post_source *source);
    // March: headers ? m_extra_headers.set(headers) : m_extra_headers.clear().
    void set_extra_headers(const char *extra_headers);
    __forceinline long get_download_status() const { return get_download_status_from_internal_status(m_internal_status); }
    __forceinline bool is_submitting_to_cache() const { return m_internal_status == _internal_status_cache_submitting; }
    // Retry policy and progress are available to GUI consumers.
    __forceinline long get_attempt_index() const { return m_attempt_index; }
    __forceinline void set_automatic_retries_enabled(bool enabled) { m_automatic_retry_mode = enabled ? _automatic_retry_mode_failed_or_file_not_found : _automatic_retry_mode_none; }
    __forceinline void set_fixed_retries_enabled(bool enabled) { m_automatic_retry_mode = enabled ? _automatic_retry_mode_failed : _automatic_retry_mode_none; }
private:
    void start_download();
    __forceinline void stop_download();
    void update_download();
    void start_cache_retrieve(const s_network_storage_cache_key *key, const s_network_http_request_hash *hash);
    void stop_cache_retrieve();
    void update_cache_retrieve();
    __forceinline void start_cache_submit(const s_network_storage_cache_key *cache_key, const s_network_http_request_hash *hash);
    void stop_cache_submit();
    void update_cache_submit();
    bool does_cache_entry_need_to_be_updated(const s_network_storage_cache_key *cache_key);
    // 0 -> 0, 1/2/3 -> 1, 4/5 -> 2, 6 -> 3, 7 -> 4
    static long get_download_status_from_internal_status(unsigned long internal_status);
public:
    c_url_string m_url;
    bool m_use_specified_hash;
    s_network_http_request_hash m_hash;
    c_http_post_source m_http_post_source;
    bool m_http_post_source_set;                 // (post source is set)
    c_static_string<1024> m_extra_headers;
    long m_internal_status;
    long m_request_cookie;
    long m_cache_task_token;
    char *m_download_buffer;
    long m_download_buffer_length;                       // (capacity)
    long m_download_buffer_count;
    long m_automatic_retry_mode;
    long m_next_retry_backoff_milliseconds;
    long m_next_retry_milliseconds;
    long m_attempt_index;
};

__forceinline long c_http_buffer_downloader::get_data_no_update(const char **out_data, long *out_data_length) const
{
    if (m_internal_status == _internal_status_succeeded || m_internal_status == _internal_status_cache_submitting)
    {
        *out_data = m_download_buffer;
        *out_data_length = m_download_buffer_count;
    }
    return get_download_status_from_internal_status(m_internal_status);
}

template<long k_buffer_size>
class c_http_stored_buffer_downloader : public c_http_buffer_downloader
{
public:
    // March 8259bf10: unadjusted base this, buffer immediately follows the base.
    __forceinline c_http_stored_buffer_downloader() : c_http_buffer_downloader(m_download_buffer, k_buffer_size) {}
    __forceinline virtual ~c_http_stored_buffer_downloader() {}
#if defined(_XBOX) && !defined(__clang__)
    // match: 0xa5668: declared, the compiler emits no second implicit copy past the end of the image.
    c_http_stored_buffer_downloader &operator=(const c_http_stored_buffer_downloader &other);
#endif
private:
    char m_download_buffer[k_buffer_size];
};

typedef char http_buffer_downloader_size_check[(sizeof(void *) != 4 || ((sizeof(c_http_buffer_downloader) == 0x690) )) ? 1 : -1];
typedef char http_buffer_downloader_hash_offset_check[(sizeof(void *) != 4 || ((offsetof(c_http_buffer_downloader, m_hash) == 0x115) )) ? 1 : -1];
typedef char http_buffer_downloader_post_offset_check[(sizeof(void *) != 4 || ((offsetof(c_http_buffer_downloader, m_http_post_source) == 0x12c) )) ? 1 : -1];
typedef char http_buffer_downloader_headers_offset_check[(sizeof(void *) != 4 || ((offsetof(c_http_buffer_downloader, m_extra_headers) == 0x265) )) ? 1 : -1];
typedef char http_buffer_downloader_status_offset_check[(sizeof(void *) != 4 || ((offsetof(c_http_buffer_downloader, m_internal_status) == 0x668) )) ? 1 : -1];
typedef char http_buffer_downloader_capacity_offset_check[(sizeof(void *) != 4 || ((offsetof(c_http_buffer_downloader, m_download_buffer_length) == 0x678) )) ? 1 : -1];
typedef char http_buffer_downloader_retry_offset_check[(sizeof(void *) != 4 || ((offsetof(c_http_buffer_downloader, m_attempt_index) == 0x68c) )) ? 1 : -1];

#endif
