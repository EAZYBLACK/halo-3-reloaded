// networkinglibxbox/network_http_buffer_downloader.obj: from the records 0x8f7e8 0x8fe00 0x93218 0x932e8 0x93358 0x933d8 0x93568 0x210cb8 0x3c3100 0x3c31d8 0x3c3578 0x3c3690 0x3c3738
// @flags /TP /O2 /Oc
#define NOD3D
#include <xtl.h>
#include "memory/static_arrays.h"
#include "math/random_math.h"
// @address 0x9f6b8 ?get_data@c_http_buffer_downloader@@QAAXXZ
// @address 0xa3170 ?get_data@c_http_buffer_downloader@@QAAJPAPBDPAJ@Z
// @address 0x3d9bc0 ?stop_cache_submit@c_http_buffer_downloader@@AAAXXZ
// @address 0x3d9bc0 ?stop_cache_retrieve@c_http_buffer_downloader@@AAAXXZ
#include "cseries/crt_xdk.h"
#include <ppcintrinsics.h>
#include "multithreading/synchronization.h"
#include "simulation/simulation.h"
#include "cache/security_functions.h"
#include "text/font_cache.h"
#include "networking/logic/storage/network_storage_manifest.h"
#include "networking/online/online_url.h"
#include "networking/session/network_session_parameters.h"
#include "networking/logic/storage/network_storage_cache_key_types.h"
#include "networking/logic/storage/network_storage_cache.h"
#include "networking/http_request_types.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/tools/network_blf.h"
#include "networking/logic/storage/network_http_buffer_url.h"
#include "networking/logic/storage/network_http_request_hash.h"
#include "multithreading/synchronized_value.h"
#include "networking/tools/blf_authentication_types.h"

enum e_network_http_request_result;
enum e_network_http_request_queue_failure_reason;
// @address 0x7d1930 g_network_storage_cache

// @address 0x90618 ?game_in_progress@@YA_NXZ

// @address 0x946a8 ?internal_critical_section_enter@@YAXJ@Z
// @address 0x947d0 ?internal_critical_section_leave@@YAXJ@Z

// @address 0x3c3e70 ?network_blf_buffer_reader_find_chunk@@YAPAXPBDKJFW4e_blf_file_authentication_type@@PAK@Z

#include "networking/logic/storage/network_http_buffer_variant_queries.h"


struct s_network_http_buffer_blf_downloader_b;

struct s_network_http_buffer_blf_downloader_a
{
    c_http_buffer_downloader m_downloader;
    char m_buffer[0x1194 - 0x690];
    long m_last_retry_count;
    void *m_data;
    unsigned long m_data_size;
};

#include "networking/logic/storage/network_http_request_queue.h"

struct s_network_http_buffer_blf_downloader_b
{
    c_http_buffer_downloader m_downloader;
    char m_buffer[0xefc0 - 0x690];
    long m_last_retry_count;
    void *m_data;
    unsigned long m_data_size;
};


// @address 0x41cc78 ??0c_network_http_request_description@@QAA@PBDW4e_http_request_type@@@Z
// @address 0x41cf98 ?cancel_request@c_network_http_request_queue@@QAAXJ@Z

static __forceinline long network_http_buffer_downloader_synchronized_get(c_synchronized_long *value)
{
    long result = value->value;
    __lwsync();
    return result;
}

static __forceinline float network_http_buffer_downloader_random_scale()
{
    random_seed_next(get_local_random_seed_address());
    unsigned short random = random_seed_high_half(get_local_random_seed_address());
    float result = (float)(double)(__int64)(unsigned int)random * 1.5259022e-05f + 1.0f;
    return result;
}

void c_http_buffer_downloader::get_data()
{
    if (m_url.m_url_string.m_string[0] != 0 && (game_in_progress() || m_internal_status != 0))
    {
        long now = (long)GetTickCount();
        s_network_storage_cache_key key;
        online_url_make_cache_key(m_url.m_url_string.m_string, (char *)&key);
        if (http_buffer_downloader_does_cache_entry_need_to_be_updated(this, &key))
            reset();
        if (m_internal_status == 0)
        {
            bool cache_unavailable = false;
            bool have_hash = false;
            if (m_url.m_cachable_type != 0)
            {
                c_network_storage_manifest *manifest = (c_network_storage_manifest *)network_storage_manifest_get();
                long state = 4;
                if (manifest != 0)
                    state = manifest->get_entry_state(&key);
                if (state == 4)
                {
                    cache_unavailable = true;
                }
                else if (m_use_specified_hash != 0)
                {
                    have_hash = true;
                }
                else if (state == 1 || state == 2)
                {
                    if (network_storage_manifest_get_hash((c_network_storage_manifest *)manifest, &key, &m_hash))
                        have_hash = true;
                }
                else if (state == 3)
                {
                    if (m_next_retry_milliseconds == -1 || now > m_next_retry_milliseconds)
                    {
                        m_internal_status = _internal_status_failed_file_not_found;
                        m_attempt_index = m_attempt_index + 1;
                    }
                    else
                    {
                        cache_unavailable = true;
                    }
                }
            }
            if (!cache_unavailable && m_internal_status == 0)
            {
                if (have_hash && g_network_storage_cache.contains(&key, &m_hash))
                {
                    if (g_network_storage_cache.begin_get_buffer(&key, &m_hash, (char *)m_download_buffer, m_download_buffer_length, &m_download_buffer_count, &m_cache_task_token))
                        m_internal_status = _internal_status_cache_retrieving;
                }
                else
                {
                    if (g_network_storage_cache.contains(&key, 0))
                        g_network_storage_cache.remove(&key);
                    if (m_next_retry_milliseconds == -1 || now > m_next_retry_milliseconds)
                        m_internal_status = _internal_status_download_started;
                }
            }
        }
        if (m_internal_status == _internal_status_cache_retrieving)
            http_buffer_downloader_update_cache_retrieve(this);
        else if (m_internal_status == _internal_status_cache_submitting)
            http_buffer_downloader_update_cache_submit(this);
        else if (m_internal_status == _internal_status_download_pending || m_internal_status == _internal_status_download_started)
            update_download();

        if (m_internal_status == _internal_status_succeeded || m_internal_status == _internal_status_cache_submitting)
        {
            m_next_retry_milliseconds = -1;
            m_next_retry_backoff_milliseconds = (int)(network_http_buffer_downloader_random_scale() * 2e+03f);
        }
        else if (m_automatic_retry_mode == 1 && m_internal_status == _internal_status_failed)
        {
            m_next_retry_milliseconds = (int)(network_http_buffer_downloader_random_scale() * (float)m_next_retry_backoff_milliseconds + (float)now);
            long next = m_next_retry_backoff_milliseconds * 2;
            m_next_retry_backoff_milliseconds = next > 300000 ? 300000 : next;
            m_internal_status = 0;
            return;
        }
        else if (m_automatic_retry_mode == 2 && (m_internal_status == _internal_status_failed || m_internal_status == _internal_status_failed_file_not_found))
        {
            m_next_retry_milliseconds = (int)(network_http_buffer_downloader_random_scale() * (float)m_next_retry_backoff_milliseconds + (float)now);
            long next = m_next_retry_backoff_milliseconds * 2;
            m_next_retry_backoff_milliseconds = next > 300000 ? 300000 : next;
            m_internal_status = 0;
            return;
        }
    }
}

// @tu0-address 0x93218 network_http_buffer_downloader_get_game_variant
extern "C" long network_http_buffer_downloader_get_game_variant(
    s_network_http_buffer_blf_downloader_a *downloader, void **out_data, unsigned long *out_data_size)
{
    long size;
    const char *data;
    long result;
    size = 0;
    data = 0;
    // TU2: reads the downloader state without updating it; multiplayer_game_hopper_update updates the downloader first
    if (downloader->m_downloader.m_internal_status == c_http_buffer_downloader::_internal_status_succeeded ||
        downloader->m_downloader.m_internal_status == c_http_buffer_downloader::_internal_status_cache_submitting)
    {
        data = downloader->m_downloader.m_download_buffer;
        size = downloader->m_downloader.m_download_buffer_count;
    }
    result = network_http_buffer_downloader_get_public_status(downloader->m_downloader.m_internal_status);
    if (result == 2 && data != 0)
    {
        if (downloader->m_last_retry_count != downloader->m_downloader.m_attempt_index)
        {
            downloader->m_data = network_blf_buffer_reader_find_chunk(data, size, 0x67766172, 10, _blf_file_authentication_none, &downloader->m_data_size);
        }
    }
    else
    {
        downloader->m_data = 0;
        downloader->m_data_size = 0;
    }
    if (out_data != 0)
    {
        *out_data = downloader->m_data;
    }
    if (out_data_size != 0)
    {
        *out_data_size = downloader->m_data != 0 ? downloader->m_data_size : 0;
    }
    return result;
}


long c_http_buffer_downloader::get_data(const char **buffer, long *buffer_size)
{
    get_data();
    if (buffer)
        *buffer = 0;
    if (m_internal_status == _internal_status_succeeded || m_internal_status == _internal_status_cache_submitting)
    {
        if (buffer)
            *buffer = m_download_buffer;
        if (buffer_size)
            *buffer_size = m_download_buffer_count;
    }
    return network_http_buffer_downloader_get_public_status(m_internal_status);
}
// @address 0x2214f8 http_buffer_downloader_set_extra_headers
extern "C" void http_buffer_downloader_set_extra_headers(c_http_buffer_downloader *downloader, const char *headers)
{
    if (headers != 0)
    {
        downloader->m_extra_headers.set(headers);
    }
    else
    {
        downloader->m_extra_headers.clear();
    }
}

static __forceinline c_network_http_request_queue *network_http_request_queue_get(long queue_type)
{
    return &g_network_http_request_queues[queue_type];
}
__forceinline void c_http_buffer_downloader::stop_download()
{
    if (m_internal_status == _internal_status_download_pending)
    {
        network_http_request_queue_get(m_url.m_request_type)->cancel_request(m_request_cookie);
        m_internal_status = _internal_status_none;
    }
    else if (m_internal_status == _internal_status_download_started)
    {
        m_internal_status = _internal_status_none;
    }
}
// @address 0x3d9638 ?reset@c_http_buffer_downloader@@QAAXXZ
void c_http_buffer_downloader::reset()
{
    switch (m_internal_status)
    {
    case _internal_status_cache_retrieving:
        stop_cache_retrieve();
        break;
    case _internal_status_cache_submitting:
        stop_cache_submit();
        break;
    case _internal_status_download_started:
    case _internal_status_download_pending:
        stop_download();
        break;
    }
    m_internal_status = _internal_status_none;
    m_next_retry_backoff_milliseconds = 2000;
    m_next_retry_milliseconds = -1;
}
static __forceinline s_network_storage_cache_entry *network_http_buffer_downloader_cache_entries()
{
    return g_network_storage_cache.m_storage.entries;
}
static __forceinline long network_http_buffer_downloader_find_cache_entry(long request_cookie)
{
    s_network_storage_cache_entry *entries = network_http_buffer_downloader_cache_entries();
    long index = 0;
    unsigned long offset = 0;
    do
    {
        if (entries[index].memory_token == request_cookie)
            return index;
        index++;
        offset += sizeof(s_network_storage_cache_entry);
    } while (offset < 0x5a00);
    return -1;
}
void c_http_buffer_downloader::stop_cache_retrieve()
{
    long request_cookie = m_cache_task_token;
    internal_critical_section_enter(50);
    if (g_network_storage_cache.m_initialized)
    {
        long index = network_http_buffer_downloader_find_cache_entry(request_cookie);
        if (index != -1)
            g_network_storage_cache.cancel_io_internal(index);
    }
    internal_critical_section_leave(50);
    m_cache_task_token = -1;
    m_internal_status = _internal_status_none;
}
void c_http_buffer_downloader::stop_cache_submit()
{
    long request_cookie = m_cache_task_token;
    internal_critical_section_enter(50);
    if (g_network_storage_cache.m_initialized)
    {
        long index = network_http_buffer_downloader_find_cache_entry(request_cookie);
        if (index != -1)
            g_network_storage_cache.cancel_io_internal(index);
    }
    internal_critical_section_leave(50);
    m_cache_task_token = -1;
    m_internal_status = _internal_status_none;
}
// @address 0x3d9ab0 http_buffer_downloader_update_cache_retrieve
extern "C" void http_buffer_downloader_update_cache_retrieve(c_http_buffer_downloader *downloader)
{
    bool data_ready = false;
    bool handled = false;
    long request_cookie = downloader->m_cache_task_token;
    internal_critical_section_enter(50);
    if (g_network_storage_cache.m_initialized)
    {
        long index = network_http_buffer_downloader_find_cache_entry(request_cookie);
        if (index != -1)
        {
            long state = network_http_buffer_downloader_cache_entries()[index].state;
            if (state != 0)
            {
                if (state == 1 || state == 3)
                    data_ready = network_http_buffer_downloader_synchronized_get(&network_http_buffer_downloader_cache_entries()[index].io_success) != 0;
                handled = true;
            }
        }
    }
    internal_critical_section_leave(50);
    if (handled)
    {
        if (!data_ready)
            return;
        long retry_count = downloader->m_attempt_index;
        downloader->m_cache_task_token = -1;
        downloader->m_internal_status = c_http_buffer_downloader::_internal_status_succeeded;
        downloader->m_attempt_index = retry_count + 1;
        return;
    }
    g_network_storage_cache.cancel_io_by_cookie(downloader->m_cache_task_token);
    downloader->m_cache_task_token = -1;
    downloader->m_internal_status = c_http_buffer_downloader::_internal_status_download_started;
}
// @address 0x3d9c68 http_buffer_downloader_update_cache_submit
extern "C" void http_buffer_downloader_update_cache_submit(c_http_buffer_downloader *downloader)
{
    bool in_flight = false;
    bool handled = false;
    long request_cookie = downloader->m_cache_task_token;
    internal_critical_section_enter(50);
    if (g_network_storage_cache.m_initialized)
    {
        long index = network_http_buffer_downloader_find_cache_entry(request_cookie);
        if (index != -1)
        {
            long state = network_http_buffer_downloader_cache_entries()[index].state;
            if (state != 0)
            {
                if (state == 1 || state == 2)
                    in_flight = true;
                handled = true;
            }
        }
    }
    internal_critical_section_leave(50);
    if (handled)
    {
        if (in_flight)
        {
            downloader->m_internal_status = c_http_buffer_downloader::_internal_status_succeeded;
            downloader->m_cache_task_token = -1;
        }
    }
    else
    {
        downloader->stop_cache_submit();
    }
}
// @address 0xa31e0 network_http_buffer_downloader_get_public_status
extern "C" long network_http_buffer_downloader_get_public_status(unsigned long value)
{
    long result = 0;
    switch (value)
    {
    case 0:
        result = 0;
        break;
    case 1:
    case 2:
    case 3:
        result = 1;
        break;
    case 4:
    case 5:
        result = 2;
        break;
    case 6:
        result = 3;
        break;
    case 7:
        result = 4;
        break;
    }
    return result;
}
static __forceinline bool network_http_buffer_downloader_url_equal(const s_network_http_buffer_url *a, const s_network_http_buffer_url *b)
{
    return a->m_service_type == b->m_service_type && a->cachable_type == b->cachable_type && a->m_untracked_cache_lifetime_seconds == b->m_untracked_cache_lifetime_seconds &&
        strncmp(a->url_string, b->url_string, 256) == 0 && a->m_request_type == b->m_request_type;
}
// @address 0xa3260 http_buffer_downloader_set_url
extern "C" void http_buffer_downloader_set_url(c_http_buffer_downloader *downloader, const s_network_http_buffer_url *url)
{
    s_network_http_buffer_url *current = (s_network_http_buffer_url *)&downloader->m_url;
    if (!network_http_buffer_downloader_url_equal(url, current))
    {
        current->cachable_type = url->cachable_type;
        strncpy(current->url_string, url->url_string, 256);
        current->url_string[255] = 0;
        current->m_untracked_cache_lifetime_seconds = url->m_untracked_cache_lifetime_seconds;
        current->m_service_type = url->m_service_type;
        current->m_request_type = url->m_request_type;
        downloader->reset();
    }
}

// @tu0-address 0x93568 network_http_buffer_downloader_get_map_variant
extern "C" long network_http_buffer_downloader_get_map_variant(
    s_network_http_buffer_blf_downloader_b *downloader, void **out_data, unsigned long *out_data_size)
{
    long size;
    const char *data;
    long result;
    size = 0;
    data = 0;
    // TU2: reads the downloader state without updating it; multiplayer_game_hopper_update updates the downloader first
    if (downloader->m_downloader.m_internal_status == c_http_buffer_downloader::_internal_status_succeeded ||
        downloader->m_downloader.m_internal_status == c_http_buffer_downloader::_internal_status_cache_submitting)
    {
        data = downloader->m_downloader.m_download_buffer;
        size = downloader->m_downloader.m_download_buffer_count;
    }
    result = network_http_buffer_downloader_get_public_status(downloader->m_downloader.m_internal_status);
    if (result == 2 && data != 0)
    {
        if (downloader->m_last_retry_count != downloader->m_downloader.m_attempt_index)
        {
            downloader->m_data = network_blf_buffer_reader_find_chunk(data, size, 0x6d766172, 12, _blf_file_authentication_none, &downloader->m_data_size);
        }
    }
    else
    {
        downloader->m_data = 0;
        downloader->m_data_size = 0;
    }
    if (out_data != 0)
    {
        *out_data = downloader->m_data;
    }
    if (out_data_size != 0)
    {
#if defined(__clang__)
        *out_data_size = downloader->m_data ? downloader->m_data_size : 0;
#else
        // match: 0x93568: int-typed null test keeps the two *out_data_size store/return tails apart (a pointer test merges them, function shrinks 232B -> 212B)
        unsigned long cached_data = (unsigned long)downloader->m_data;
        *out_data_size = cached_data ? downloader->m_data_size : cached_data;
#endif
    }
    return result;
}


// @address 0x9fcd0 http_buffer_downloader_does_cache_entry_need_to_be_updated
static __forceinline bool network_http_buffer_downloader_hash_equal(const s_network_http_request_hash *a, const s_network_http_request_hash *b)
{
    return memcmp(a, b, sizeof(*a)) == 0;
}

extern "C" unsigned char http_buffer_downloader_does_cache_entry_need_to_be_updated(
    c_http_buffer_downloader *downloader, const s_network_storage_cache_key *key)
{
    c_network_storage_manifest *manifest = (c_network_storage_manifest *)network_storage_manifest_get();
    bool result = false;
    if (manifest != 0 && downloader->m_use_specified_hash == 0 && downloader->m_url.m_cachable_type != 0)
    {
        long state = manifest->get_entry_state(key);
        if (state == 1)
        {
            if (downloader->m_internal_status == c_http_buffer_downloader::_internal_status_succeeded)
            {
                long now = (long)GetTickCount();
                long expiration_time = 0;
                if (manifest->m_manifest != 0)
                {
                    c_static_string<80> key_string(key->value);
                    for (long entry_index = 0;
                        entry_index < network_blf_payload_long(manifest->m_manifest->entry_count);
                        entry_index++)
                    {
                        if (key_string.is_equal(manifest->m_manifest->entries[entry_index].cache_key.value))
                        {
                            expiration_time = manifest->m_manifest_entry_last_download_time[entry_index];
                            break;
                        }
                    }
                }
                if (now > expiration_time + 300000)
                {
                    s_network_http_request_hash hash;
                    result = !network_storage_manifest_get_hash(manifest, key, &hash)
                        || !network_http_buffer_downloader_hash_equal(&hash, &downloader->m_hash);
                }
            }
        }
        else if (state == 0)
        {
            if (downloader->m_url.m_cachable_type == 1)
                result = downloader->m_internal_status == c_http_buffer_downloader::_internal_status_succeeded;
            else if (downloader->m_url.m_cachable_type == 2)
                result = downloader->m_internal_status == c_http_buffer_downloader::_internal_status_succeeded
                    || downloader->m_internal_status == c_http_buffer_downloader::_internal_status_failed_file_not_found;
        }
    }
    return result;
}


static __forceinline void network_http_buffer_downloader_touch_manifest(c_network_storage_manifest *manifest, const s_network_storage_cache_key *key)
{
    if (manifest->m_manifest != 0)
    {
        c_static_string<80> key_string(key->value);
        for (long index = 0; index < network_blf_payload_long(manifest->m_manifest->entry_count); ++index)
        {
            if (key_string.is_equal(manifest->m_manifest->entries[index].cache_key.value))
            {
                manifest->m_manifest_entry_last_download_time[index] = GetTickCount();
                break;
            }
        }
    }
}

__forceinline void c_http_buffer_downloader::start_cache_submit(const s_network_storage_cache_key *key, const s_network_http_request_hash *hash)
{
    m_hash = *hash;
    if (g_network_storage_cache.add_buffer(key, m_download_buffer, m_download_buffer_count, &m_hash, &m_cache_task_token))
        m_internal_status = _internal_status_cache_submitting;
}

// @address 0x3d9710 ?update_download@c_http_buffer_downloader@@AAAXXZ
void c_http_buffer_downloader::update_download()
{
    c_network_http_request_queue *queue = network_http_request_queue_get(this->m_url.m_request_type);
    if (this->m_internal_status == c_http_buffer_downloader::_internal_status_download_started)
    {
        c_network_http_request_description description(
            this->m_url.m_url_string.m_string, this->m_http_post_source_set ? _http_request_type_post : _http_request_type_get);
        if (this->m_http_post_source_set)
            description.m_post_source = this->m_http_post_source;
        description.m_extra_headers.set(this->m_extra_headers.get_string());
        e_online_lsp_service_type service_type = (e_online_lsp_service_type)this->m_url.m_service_type;
        this->m_request_cookie = queue->start_request_into_buffer(service_type, &description, (char *)this->m_download_buffer, this->m_download_buffer_length);
        this->m_internal_status = this->m_request_cookie != 0 ? c_http_buffer_downloader::_internal_status_download_pending
                                                              : c_http_buffer_downloader::_internal_status_failed;
    }
    else if (this->m_internal_status == c_http_buffer_downloader::_internal_status_download_pending)
    {
        long failure_reason;
        long result = ((long)(queue)
                ->is_fill_buffer_complete(this->m_request_cookie, (long *)(&this->m_download_buffer_count), 0,
                    (e_network_http_request_queue_failure_reason *)&failure_reason));
        s_network_storage_cache_key key;
        online_url_make_cache_key(this->m_url.m_url_string.m_string, (char *)&key);
        bool invalid_hash = false;
        if (result == 1)
        {
            this->m_request_cookie = 0;
            this->m_internal_status = _internal_status_succeeded;
            ++this->m_attempt_index;
            if (this->m_url.m_cachable_type != 0)
            {
                s_network_http_request_hash hash;
                if (security_calculate_hash(this->m_download_buffer, this->m_download_buffer_count, true, &hash))
                {
                    if (this->m_use_specified_hash)
                    {
                        if (!network_http_buffer_downloader_hash_equal(&this->m_hash, &hash))
                            invalid_hash = true;
                        else if (g_network_storage_cache.add_buffer(&key, this->m_download_buffer, this->m_download_buffer_count, &this->m_hash, &this->m_cache_task_token))
                            this->m_internal_status = c_http_buffer_downloader::_internal_status_cache_submitting;
                    }
                    else
                    {
                        c_network_storage_manifest *manifest = (c_network_storage_manifest *)network_storage_manifest_get();
                        if (manifest != 0)
                        {
                            if (manifest->get_entry_state(&key) == 1)
                            {
                                s_network_http_request_hash expected_hash;
                                if (!network_storage_manifest_get_hash(manifest, &key, &expected_hash) ||
                                    !network_http_buffer_downloader_hash_equal(&hash, &expected_hash))
                                    invalid_hash = true;
                                else
                                    network_http_buffer_downloader_touch_manifest(manifest, &key);
                            }
                            else
                                manifest->add_untracked_entry(&key, &hash, this->m_url.m_untracked_cache_lifetime_seconds);
                        }
                        if (!invalid_hash)
                        {
                            this->start_cache_submit(&key, &hash);
                        }
                    }
                }
                else
                    invalid_hash = true;
            }
        }
        if (invalid_hash || result == 2)
        {
            this->m_request_cookie = 0;
            this->m_internal_status = !invalid_hash && failure_reason == 1 ? _internal_status_failed_file_not_found : _internal_status_failed;
            ++this->m_attempt_index;
            if (failure_reason == 1 && this->m_url.m_cachable_type == 2)
            {
                c_network_storage_manifest *manifest = (c_network_storage_manifest *)network_storage_manifest_get();
                if (manifest != 0)
                    manifest->add_untracked_entry(&key, 0, this->m_url.m_untracked_cache_lifetime_seconds);
            }
        }
    }
}
