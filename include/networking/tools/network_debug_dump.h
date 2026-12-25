#ifndef NETWORKING_TOOLS_NETWORK_DEBUG_DUMP_H
#define NETWORKING_TOOLS_NETWORK_DEBUG_DUMP_H

#include "multithreading/synchronized_value.h"

// Functions defined in tu/networkinglibxbox/network_debug_dump.cpp that other units call.

class c_http_client;
class c_http_stream;
#include "memory/static_arrays.h"
#include "tag_files/file_reference.h"
#include "networking/tools/http_stream_types.h"
#include "networking/tools/http_client.h"

struct s_netdebug_upload_task
{
    bool active;
    c_static_string<256> custom_directory;
    void (*update_routine)(long, long);
    void (*completion_routine)(bool, void *);
    void *args;
    s_file_reference file_to_upload;
    unsigned long checksum;
};

struct s_netdebug_globals {
    char title[64];
    char build[64];
    char system_name[160];
    char sessionid[128];
    char system_version[256];
    char xtl_version[260];
    c_http_post_stream upload_input_stream;
    c_http_client upload_client;
    short current_task_fail_count;
    s_netdebug_upload_task current_task;
    s_netdebug_upload_task task_queue[10];
    bool initialized;
};

typedef char netdebug_upload_file_to_upload_offset[(sizeof(void *) != 4 || ((offsetof(s_netdebug_upload_task, file_to_upload) == 0x110))) ? 1 : -1];
typedef char netdebug_upload_crc_offset[(sizeof(void *) != 4 || ((offsetof(s_netdebug_upload_task, checksum) == 0x220))) ? 1 : -1];
typedef char netdebug_upload_input_stream_offset[(sizeof(void *) != 4 || ((offsetof(s_netdebug_globals, upload_input_stream) == 932))) ? 1 : -1];
typedef char netdebug_upload_client_offset[(sizeof(void *) != 4 || ((offsetof(s_netdebug_globals, upload_client) == 4472))) ? 1 : -1];
typedef char netdebug_retry_offset[(sizeof(void *) != 4 || ((offsetof(s_netdebug_globals, current_task_fail_count) == 0x21d8))) ? 1 : -1];
extern "C" s_netdebug_globals g_netdebug_globals;
void compute_task_file_upload_signatures(s_netdebug_upload_task *task);

extern "C" int upload_synchronous(c_http_client *client, c_http_stream *stream, long max_file_upload_time_seconds, s_netdebug_upload_task *task);

extern "C" {
extern c_synchronized_long g_network_debug_dump_thread_done;
}

#endif // NETWORKING_TOOLS_NETWORK_DEBUG_DUMP_H
