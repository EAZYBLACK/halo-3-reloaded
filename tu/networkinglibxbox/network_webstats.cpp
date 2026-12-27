// networkinglibxbox/network_webstats.obj: from the records 0x95f68 0x3a7798 0x3a7840 0x3a7850 0x3a7a58 0x3a7ba8 0x3a7ce0 0x3a7e28 0x3a7e88
// @flags /TP /O2 /Oc
// @address 0xa5d18 ?network_webstats_update@@YAXXZ
// @address 0x3bdba8 network_webstats_initialize
// @address 0x3bdc50 network_webstats_dispose
// @address 0x3bdfb8 ?do_uploading_work@@YAXXZ
// @address 0x3be0f0 ?upload_failed@@YAX_N@Z
#include "cseries/cseries_types.h"
#include <string.h>
#include "memory/static_arrays.h"
#include "networking/tools/network_webstats.h"
#include "networking/tools/network_webstats_globals.h"
#include "tag_files/files_windows.h"
#include "zlib/blam_zlib_memory.h"
#include "memory/zlib_compression_level_types.h"
#include "zlib/zlib.h"
#include "networking/tools/http_stream.h"
#include "networking/tools/http_client.h"
#include "networking/online/online_lsp_manager.h"
// @address 0x41f640 ?stop@c_http_client@@QAA_NXZ
// @address 0x90608 GetTickCount
// @address 0x3ad4d8 compress3
// @address 0x3bdc60 ?network_webstats_submit_buffer@@YA_NW4e_online_lsp_service_type@@PBXJPBDJ@Z
// @address 0x3da660 ??0c_http_post_source@@QAA@XZ
// @address 0x297a08 ?blam_zlib_malloc@@YAPAXPAXII@Z
// @address 0x297a58 ?blam_zlib_free@@YAXPAX0@Z
// @address 0x1bdfe8 ?file_close@@YA_NPAUs_file_reference@@@Z
// @address 0x3b93b0 ?disconnect_from_server@c_online_lsp_manager@@QAAXJ_N@Z

#include "cseries/crt_xdk.h"

#include "tag_files/file_reference.h"

// Untagged: 0x828c446c is inside the network_globals.cpp @shared_bss pool;
// wpl places this by name via data-owners.tsv (a tag conflicts with the pool).
extern "C" {
bool g_webstats_globals_initialized;
}

// Other compilers only: the Xbox link takes this object's constant-initialized .data words and its initializer from the image.
#if !defined(_XBOX) || defined(__clang__)
s_webstats_globals g_webstats_globals;
#endif

struct s_upload_response
{
    bool complete;
    long length;
};

// 0x95f68
void network_webstats_update(void)
{
  if (g_webstats_globals_initialized && !update_lsp() && g_webstats_globals.upload_ready != _webstats_state_none) {
    upload_failed(false);
  }
}

// 0x3a7798
void network_webstats_initialize(void)
{
    g_webstats_globals_initialized = true;
    g_webstats_globals.disabled = false;
    g_webstats_globals.upload_buffer_count = 0;
    memset(&g_webstats_globals.upload_file, 0, sizeof(g_webstats_globals.upload_file));
    g_webstats_globals.upload_ready = _webstats_state_none;
    g_webstats_globals.connection_token = -1;
    g_webstats_globals.upload_fail_count = 0;
    g_webstats_globals.initial_timeout_seconds = 0;
    g_webstats_globals.timeout_time = 0;
}

// 0x3a7840
void network_webstats_dispose(void)
{
    g_webstats_globals_initialized = false;
}

static __forceinline bool network_webstats_runtime_data_compress(const void *buffer, unsigned long buffer_size,
    s_webstats_upload_buffer *destination, unsigned long *destination_size, unsigned long capacity,
    e_zlib_compression_level compression_level, unsigned long scratch_size, void *scratch_buffer)
{
    bool success = false;
    if (capacity >= 4) {
        s_memory_pool *pool = fixed_memory_pool_new("zlib pool", scratch_buffer, scratch_size, k_memory_pool_no_callback);
        if (pool) {
            s_blam_zlib_memory memory;
            blam_zlib_initialize(pool, &memory);
            destination->uncompressed_size = buffer_size;
            *destination_size = capacity - 4;
            z_stream_s stream;
            stream.next_in = (unsigned char *)buffer;
            stream.avail_in = buffer_size;
            stream.next_out = (unsigned char *)destination->compressed_data;
            stream.avail_out = *destination_size;
            if (compress3(destination_size, compression_level, &memory, &stream) == 0) {
                *destination_size += 4;
                success = true;
            }
            blam_zlib_dispose(&memory);
            fixed_memory_pool_free(pool);
        }
    }
    return success;
}

bool network_webstats_submit_buffer(e_online_lsp_service_type service_type, const void *buffer,
    long buffer_size, const char *content_type, long timeout_seconds)
{
    bool success = false;
    if (g_webstats_globals_initialized) {
        if (g_webstats_globals.upload_ready == _webstats_state_none && !g_webstats_globals.disabled) {
            long scratch_size = 307200;
            char scratch_buffer[307200];
            if (network_webstats_runtime_data_compress(buffer, buffer_size, &g_webstats_globals.upload_buffer,
                (unsigned long *)&g_webstats_globals.upload_buffer_count, 40952, k_zlib_compression_good, scratch_size, scratch_buffer)) {
                c_http_post_source source;
                s_webstats_upload_buffer *upload = &g_webstats_globals.upload_buffer;
                upload->size = g_webstats_globals.upload_buffer_count + 8;
                upload->version = 1;
                g_webstats_globals.upload_buffer_count += 8;
                source.set_source_as_buffer((const char *)upload, g_webstats_globals.upload_buffer_count);
                source.set_content_type(content_type);
                g_webstats_globals.upload_input_stream.set_source(&source);
                g_webstats_globals.upload_completed_callback = 0;
                g_webstats_globals.upload_fail_count = 0;
                g_webstats_globals.initial_timeout_seconds = -1;
                g_webstats_globals.timeout_time = -1;
                g_webstats_globals.service_type = _online_lsp_service_type_webstats;
                g_webstats_globals.upload_ready = _webstats_state_buffer_ready_for_upload;
                success = true;
            } else {
                success = true;
            }
        }
    } else {
        success = true;
    }
    return success;
}

// 0x3a7ba8
void do_uploading_work(void)
{
    s_upload_response response;
    char buffer[0x400];
    response.complete = false;
    response.length = sizeof(buffer);
    if (!g_webstats_globals.http_client.do_work(&response.complete, buffer, &response.length, 0))
    {
        upload_failed(false);
        return;
    }
    if (upload_step_is_taking_too_long()) {
        upload_failed(false);
        return;
    }
    if (!response.complete)
        return;
    if (response.length != 4 || strncmp(buffer, "DONE", 4) != 0) {
        upload_failed(false);
        return;
    }
    upload_complete();
    if (g_webstats_globals.connection_token != -1) {
        g_online_lsp_manager.disconnect_from_server(g_webstats_globals.connection_token, true);
        g_webstats_globals.connection_token = -1;
    }
    if (g_webstats_globals.upload_completed_callback) {
        g_webstats_globals.upload_completed_callback(true);
        g_webstats_globals.upload_completed_callback = 0;
    }
}

// 0x3a7ce0
void upload_failed(bool force_reset)
{
  g_webstats_globals.upload_fail_count++;
  g_webstats_globals.http_client.stop();
  if (g_webstats_globals.connection_token != -1) {
    g_online_lsp_manager.disconnect_from_server(g_webstats_globals.connection_token, false);
    g_webstats_globals.connection_token = -1;
  }
  if (upload_step_is_taking_too_long()) {
    unsigned int deadline;
    if (g_webstats_globals.initial_timeout_seconds == -1) {
      deadline = 0xffffffff;
    } else {
      unsigned int now = GetTickCount();
      deadline = g_webstats_globals.initial_timeout_seconds * 1000 + now;
    }
    g_webstats_globals.timeout_time = deadline;
  }
  if (force_reset) {
    upload_complete();
  } else if (g_webstats_globals.upload_fail_count >= 3) {
    upload_complete();
    if (g_webstats_globals.upload_completed_callback) {
      g_webstats_globals.upload_completed_callback(false);
      g_webstats_globals.upload_completed_callback = 0;
    }
  }
}

void upload_complete(void)
{
  if (g_webstats_globals.upload_ready == _webstats_state_file_ready_for_upload) {
    file_close(&g_webstats_globals.upload_file);
  }
  g_webstats_globals.upload_ready = _webstats_state_none;
}

bool upload_step_is_taking_too_long(void)
{
  return (g_webstats_globals.timeout_time != 0xffffffff) && (GetTickCount() >= g_webstats_globals.timeout_time);
}

// @address 0x3bde68 ?update_lsp@@YA_NXZ
bool update_lsp(void)
{
    bool success = false;
    if (g_webstats_globals.upload_ready != _webstats_state_none) {
        if (g_webstats_globals.upload_ready == _webstats_state_buffer_ready_for_upload || g_webstats_globals.upload_ready == _webstats_state_file_ready_for_upload) {
            if (upload_step_is_taking_too_long()) {
                upload_failed(false);
            } else if (g_webstats_globals.connection_token == -1) {
                bool acquired = false;
                long ip_address;
                unsigned short port;
                e_online_lsp_server_acquire_result result = g_online_lsp_manager.acquire_server(
                    (e_online_lsp_service_type)g_webstats_globals.service_type,
                    &g_webstats_globals.connection_token, &ip_address, &port, "webstats");
                if (result == _online_lsp_server_acquire_result_pending) {
                    acquired = true;
                } else if (result == _online_lsp_server_acquire_result_success) {
                    if (g_webstats_globals.http_client.start(&g_webstats_globals.upload_input_stream,
                        ip_address, port, "/upload_server/stats.ashx", false)) {
                        acquired = true;
                    }
                }
                if (!acquired) {
                    upload_failed(false);
                }
            } else {
                bool connected = g_webstats_globals.http_client.online_files_is_connected();
                if (connected) {
                    g_online_lsp_manager.server_connected(g_webstats_globals.connection_token);
                }
                do_uploading_work();
            }
        }
        success = true;
    }
    return success;
}
