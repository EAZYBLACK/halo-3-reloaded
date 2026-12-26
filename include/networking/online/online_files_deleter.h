#ifndef NETWORKING_ONLINE_ONLINE_FILES_DELETER_H
#define NETWORKING_ONLINE_ONLINE_FILES_DELETER_H

#include "cseries/cseries.h"
#include "networking/logic/storage/network_http_request_queue.h"

// Shared by the online file manager and the file-share deletion screen.
class c_online_files_deleter
{
public:
    __forceinline c_online_files_deleter() :
        m_user_xuid(0),
        m_share_xuid(0),
        m_slot_index(NONE),
        m_request_cookie(0),
        m_request_result(_network_http_request_result_pending)
    {
    }
    void update();
    unsigned __int64 m_user_xuid;
    unsigned __int64 m_share_xuid;
    long m_slot_index;
    char m_server_identifier[36];
    long m_request_cookie;
    long m_request_result;
    char m_request_buffer[0x400];
};

typedef char online_files_deleter_size[(sizeof(c_online_files_deleter) == 0x440) ? 1 : -1];
#endif
