// networkinglibxbox/network_http_request_queue.obj: from the records 0x406198 0x4061f8 0x406300 0x4063f0 0x4064b8 0x406590 0x4066e0 0x406838 0x406938 0x406b90 0x406c10
// @flags /TP /O2 /Oc
#define NOD3D
#include "multithreading/synchronization_types.h"
#include "memory/static_arrays.h"
#include "networking/online/online_url.h"
// @address 0x41cc78 ??0c_network_http_request_description@@QAA@PBDW4e_http_request_type@@@Z
#include <string.h>
#include "multithreading/synchronization.h"
#include "networking/logic/storage/network_http_request_cache.h"
#include "text/font_cache.h"
#include "interface/user_interface_networking.h"
#include "networking/logic/network_session_interface.h"
#include "networking/logic/storage/network_http_request_queue.h"
#include "multithreading/critical_section_scope.h"
#include "networking/online_lsp_server_acquire_result_types.h"
#include "networking/http_request_types.h"
#include "networking/online/online_lsp.h"
#include "networking/tools/http_stream.h"
#include "networking/logic/storage/network_http_request_hash.h"
#include "networking/transport/transport_endpoint_winsock.h"
#include "cache/critical_sections_types.h"


// @address 0x45910 ??_7c_http_get_stream@@6B@
// @rdata 0x820475a8..0x820475c0
// @address 0x475a8 k_http_request_queue_name_format
extern "C" {
const char k_http_request_queue_name_format[] = "http request queue - %s";
}
// @rdata-end

c_network_http_request_description::c_network_http_request_description(const char *relative_url, e_http_request_type request_type) :
    m_url(relative_url),
    m_request_type(request_type),
    m_has_file_hash(false),
    m_extra_headers(),
    m_post_source()
{
}

// @address 0x41ccd8 ??0c_network_http_request_queue@@QAA@W4e_network_http_request_queue_type@@@Z
c_network_http_request_queue::c_network_http_request_queue(e_network_http_request_queue_type queue_type) :
    m_queue_type(queue_type),
    m_file_queue_count(0),
    m_lsp_connection_token(-1)
{
}

// @address 0x41d1c0 ?acquire_server@c_network_http_request_queue@@AAA?AW4e_network_http_request_result@@PAVc_network_http_request_item@@@Z
e_network_http_request_result c_network_http_request_queue::acquire_server(c_network_http_request_item *request_item)
{
    e_network_http_request_result result = _network_http_request_result_failed;
    c_static_string<256> service;
    service.clear();
    const c_network_http_request_description *description = request_item->get_description();
    service.print(k_http_request_queue_name_format, description->get_url()->get_string());
    e_online_lsp_server_acquire_result acquire_result = g_online_lsp_manager.acquire_server(
        request_item->get_service_type(), &m_lsp_connection_token, &m_server_ip, &m_server_port, service.m_string);
    if (acquire_result == _online_lsp_server_acquire_result_success) {
        e_http_request_type request_type = description->get_request_type();
        c_http_stream *stream = 0;
        c_static_string<256> url;
        url.clear();
        if (request_type == _http_request_type_get) {
            stream = &m_http_get_stream;
        } else if (request_type == _http_request_type_post) {
            c_http_post_stream *post_stream = &m_http_post_stream;
            post_stream->set_source(description->get_post_source());
            stream = post_stream;
        }
        stream->reset();
        stream->set_headers(description->get_headers());
        make_url(description->get_url()->get_string(), url.m_string);
        if (m_http_client.start((c_http_stream *)stream, m_server_ip, m_server_port, url.m_string, false)) {
            request_item->set_request_state(_network_http_request_state_running);
            result = _network_http_request_result_pending;
        }
    } else if (acquire_result == _online_lsp_server_acquire_result_pending) {
        result = _network_http_request_result_pending;
    }
    return result;
}

// @address 0x41cf98 ?cancel_request@c_network_http_request_queue@@QAAXJ@Z
void c_network_http_request_queue::cancel_request(long request_cookie)
{
    internal_critical_section_enter(k_crit_section_http_request_queue);
    for (long request_index = 0; request_index < m_file_queue_count; ++request_index) {
        if (m_network_http_request_items[request_index].get_request_cookie() == request_cookie) {
            if (m_network_http_request_items[request_index].get_request_state() == _network_http_request_state_running)
                request_failed(&m_network_http_request_items[request_index], false, false);
            --m_file_queue_count;
            memmove(&m_network_http_request_items[request_index], &m_network_http_request_items[request_index + 1],
                    (m_file_queue_count - request_index) * sizeof(c_network_http_request_item));
            break;
        }
    }
    _InterlockedDecrement(&g_synch_globals.critical_section[k_crit_section_http_request_queue].lock_count.value);
    RtlLeaveCriticalSection(&g_synch_globals.critical_section[k_crit_section_http_request_queue].critical_section);
}

// @address 0x41d680 ?request_failed@c_network_http_request_queue@@AAAXPAVc_network_http_request_item@@_N1@Z
void c_network_http_request_queue::request_failed(c_network_http_request_item *request_item, bool allow_retry, bool report_as_network_failure)
{
    if (m_lsp_connection_token != -1) {
        c_online_lsp_manager::get()->disconnect_from_server(m_lsp_connection_token, !report_as_network_failure);
        m_lsp_connection_token = -1;
    }
    request_item->failed(allow_retry);
    m_http_client.stop();
}

// @address 0x41cde0 ?start_request@c_network_http_request_queue@@QAAJW4e_online_lsp_service_type@@PBVc_network_http_request_description@@@Z
long c_network_http_request_queue::start_request(e_online_lsp_service_type service_type, const c_network_http_request_description *request_description)
{
    long request_cookie = 0;
    c_static_string<256> url;
    c_critical_section_scope lock(k_crit_section_http_request_queue);
    make_url(request_description->get_url()->get_string(), url.m_string);
    if ((unsigned long)m_file_queue_count < 32)
    {
        if (++m_next_request_cookie == 0)
            m_next_request_cookie = 1;
        m_network_http_request_items[m_file_queue_count] =
            c_network_http_request_item(m_next_request_cookie, this, service_type, request_description);
        m_network_http_request_items[m_file_queue_count].set_client_usage_type(_client_usage_type_stream);
        m_file_queue_count++;
        request_cookie = m_next_request_cookie;
    }
    return request_cookie;
}

__forceinline c_network_http_request_item *c_network_http_request_queue::find_http_request_item_from_cookie(long request_cookie)
{
    c_network_http_request_item *request_item = 0;
    for (long request_index = 0; request_index < m_file_queue_count; request_index++)
    {
        if (m_network_http_request_items[request_index].get_request_cookie() == request_cookie)
        {
            request_item = &m_network_http_request_items[request_index];
            break;
        }
    }
    return request_item;
}

// @address 0x41ced0 ?start_request_into_buffer@c_network_http_request_queue@@QAAJW4e_online_lsp_service_type@@PBVc_network_http_request_description@@PADJ@Z
long c_network_http_request_queue::start_request_into_buffer(e_online_lsp_service_type service_type,
    const c_network_http_request_description *request_description, char *buffer, long buffer_length)
{
    c_critical_section_scope lock(k_crit_section_http_request_queue);
    long request_cookie = start_request(service_type, request_description);
    if (request_cookie != 0)
    {
        c_network_http_request_item *request_item = find_http_request_item_from_cookie(request_cookie);
        if (request_item != 0)
        {
            request_item->set_fill_buffer(buffer);
            request_item->set_fill_buffer_length(buffer_length);
            request_item->set_fill_buffer_progress(0);
            request_item->set_client_usage_type(_client_usage_type_fill_buffer);
        }
    }
    return request_cookie;
}

// @address 0x41d700 make_url
void make_url(const char *url, char *out_url)
{
    // match: 0x41d700: prefix read through a pointer keeps both strlen calls as runtime loops; a direct literal folds them to 15
    const char *title_storage_prefix = "/storage/title/";
    c_static_string<256> str(url);
    if (str.starts_with(title_storage_prefix)) {
        c_static_string<256> sub;
        int prefix_length = (int)strlen(title_storage_prefix);
        int start = (int)strlen(title_storage_prefix);
        str.substring(start, str.length() - prefix_length, &sub);
        str.print("%s%s/%s", title_storage_prefix, g_storage_url_subdirectory.get_string(), sub.m_string);
    }
    strncpy(out_url, str.m_string, 256);
    out_url[255] = 0;
}

// @address 0x41d070 ?is_fill_buffer_complete@c_network_http_request_queue@@QAA?AW4e_network_http_request_result@@JPAJPAUs_network_http_request_hash@@PAW4e_network_http_request_queue_failure_reason@@@Z
e_network_http_request_result c_network_http_request_queue::is_fill_buffer_complete(long request_cookie, long *bytes_read,
    s_network_http_request_hash *out_file_hash, e_network_http_request_queue_failure_reason *out_failure_reason)
{
    internal_critical_section_enter(k_crit_section_http_request_queue);
    c_network_http_request_item *request_item = find_http_request_item_from_cookie(request_cookie);
    char *fill_buffer = request_item->get_fill_buffer();
    long fill_buffer_length = request_item->get_fill_buffer_length();
    long fill_buffer_progress = request_item->get_fill_buffer_progress();
    long new_bytes_read = 0;
    c_network_http_request_description request_description = *request_item->get_description();
    bool item_was_removed = false;
    e_network_http_request_result result = read_bytes_internal(request_item, fill_buffer + fill_buffer_progress,
        fill_buffer_length - fill_buffer_progress, &new_bytes_read, &item_was_removed, out_failure_reason);
    if (result == _network_http_request_result_reset) {
        request_item->set_fill_buffer_progress(0);
        *bytes_read = 0;
        result = _network_http_request_result_pending;
    } else {
        long new_progress = new_bytes_read + fill_buffer_progress;
        *bytes_read = new_progress;
        if (result == _network_http_request_result_pending) {
            request_item->set_fill_buffer_progress(new_progress);
            if (new_progress == fill_buffer_length) {
                cancel_request(request_item->get_request_cookie());
                result = _network_http_request_result_failed;
            }
        } else if (result == _network_http_request_result_succeeded) {
            network_http_request_cache_add_file_to_cache(&request_description, fill_buffer, new_progress, 0);
        }
    }
    internal_critical_section_leave(k_crit_section_http_request_queue);
    return result;
}

// @address 0x41d318 ?run_request@c_network_http_request_queue@@AAA_NPADJPAJPA_N1@Z
// match: 0x41d318: pointer __restrict qualifier prevents alias reload
bool c_network_http_request_queue::run_request(char *buffer, long buffer_length, long *__restrict out_bytes_read, bool *out_request_completed,
    long *out_http_response_code)
{
    bool result = false;
    if (m_http_client.online_files_is_connected()) {
        c_online_lsp_manager::get()->server_connected(m_lsp_connection_token);
    }
    *out_bytes_read = 0;
    *out_request_completed = false;
    if (buffer_length > 0) {
        long local_length = buffer_length;
        if (m_http_client.do_work(out_request_completed, buffer, &local_length, out_http_response_code))
        {
            *out_bytes_read = local_length;
            if (*out_request_completed) {
                c_online_lsp_manager::get()->disconnect_from_server(m_lsp_connection_token, true);
                m_lsp_connection_token = -1;
            }
            result = true;
        }
    } else {
        result = true;
    }
    return result;
}

__forceinline long c_network_http_request_queue::find_http_request_item_index(const c_network_http_request_item *request_item)
{
    c_critical_section_scope lock(k_crit_section_http_request_queue);
    long request_item_index = -1;
    for (long item_index = 0; item_index < m_file_queue_count; ++item_index) {
        if (request_item->get_request_cookie() == m_network_http_request_items[item_index].get_request_cookie()) {
            request_item_index = item_index;
            break;
        }
    }
    return request_item_index;
}

__forceinline void c_network_http_request_queue::remove_first_item_from_queue()
{
    --m_file_queue_count;
    memmove(m_network_http_request_items, m_network_http_request_items + 1, m_file_queue_count * sizeof(c_network_http_request_item));
}

// @address 0x41d418 ?read_bytes_internal@c_network_http_request_queue@@AAA?AW4e_network_http_request_result@@PAVc_network_http_request_item@@PADJPAJPA_NPAW4e_network_http_request_queue_failure_reason@@@Z
e_network_http_request_result c_network_http_request_queue::read_bytes_internal(
    c_network_http_request_item *request_item, char *buffer, long buffer_length, long *out_bytes_read,
    bool *out_item_was_removed, e_network_http_request_queue_failure_reason *out_failure_reason)
{
    internal_critical_section_enter(k_crit_section_http_request_queue);
    e_network_http_request_result result = _network_http_request_result_failed;
    e_network_http_request_queue_failure_reason failure_reason = _network_http_request_queue_failure_reason_unknown;
    long request_item_index = find_http_request_item_index(request_item);
    *out_bytes_read = 0;
    *out_item_was_removed = false;
    if (request_item_index == 0) {
        if (request_item->get_request_state() == _network_http_request_state_none) {
            // TU2 (12070): matchmaking requests ignore the UI networking throttle
            if (network_life_cycle_in_matchmaking() || !user_interface_networking_xbox_guide_was_active_recently())
                result = acquire_server(request_item);
            else
                result = _network_http_request_result_pending;
        } else if (request_item->get_request_state() == _network_http_request_state_running) {
            bool request_completed = false;
            long http_response_code = 0;
            if (run_request(buffer, buffer_length, out_bytes_read, &request_completed, &http_response_code)) {
                result = request_completed ? _network_http_request_result_succeeded : _network_http_request_result_pending;
            } else if (http_response_code == 404) {
                failure_reason = _network_http_request_queue_failure_reason_file_not_found;
            } else if (http_response_code == 400) {
                failure_reason = _network_http_request_queue_failure_reason_bad_request;
            } else if (http_response_code == 500) {
                failure_reason = _network_http_request_queue_failure_reason_internal_server_error;
            }
        }
    } else {
        result = _network_http_request_result_pending;
    }
    if (out_failure_reason)
        *out_failure_reason = failure_reason;
    if (result == _network_http_request_result_succeeded) {
        c_static_string<256> url;
        make_url(request_item->get_description()->get_url()->get_string(), url.m_string);
        remove_first_item_from_queue();
        *out_item_was_removed = true;
    } else if (result == _network_http_request_result_failed) {
        c_static_string<256> url;
        make_url(request_item->get_description()->get_url()->get_string(), url.m_string);
        if (failure_reason == _network_http_request_queue_failure_reason_file_not_found
            || failure_reason == _network_http_request_queue_failure_reason_bad_request) {
            request_failed(request_item, false, false);
            request_item->set_request_state(_network_http_request_state_none);
            remove_first_item_from_queue();
            *out_item_was_removed = true;
        } else {
            request_failed(request_item, true, true);
            request_item->set_request_state(_network_http_request_state_none);
            if (request_item->get_retries_remaining() > 0) {
                result = _network_http_request_result_reset;
            } else {
                remove_first_item_from_queue();
                *out_item_was_removed = true;
            }
        }
    }
    internal_critical_section_leave(k_crit_section_http_request_queue);
    return result;
}

c_static_string<256> g_storage_url_subdirectory = "";
c_network_http_request_queue g_network_http_request_queues[k_network_http_request_queue_type_count] = {
    c_network_http_request_queue(_network_http_request_queue_type_required),
    c_network_http_request_queue(_network_http_request_queue_type_optional),
};

