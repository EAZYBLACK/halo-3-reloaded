#ifndef NETWORKING_TOOLS_HTTP_CLIENT_H
#define NETWORKING_TOOLS_HTTP_CLIENT_H

#include "networking/tools/http_stream_types.h"
#include "networking/transport/transport_address.h"
#include "networking/transport/transport_endpoint_winsock.h"

// The owner and request queue
// agree on the 0x1060-byte layout, including the embedded transport endpoint.
class c_http_client
{
public:
    // values of c_http_client::m_current_state
    enum e_upload_state
    {
        _upload_state_none = 0,
        _upload_state_connecting,
        _upload_state_sending,
        _upload_state_receiving_header,
        _upload_state_receiving_content
    };

    c_http_client();
    bool is_started() { return m_current_state != _upload_state_none; }
    bool is_connected();
    // match: 0x3cf4c8, 0x3cff90: state comparison inlines in both async routines instead of calling the placed method.
    __forceinline bool online_files_is_connected() const { return m_current_state == _upload_state_sending || m_current_state == _upload_state_receiving_header || m_current_state == _upload_state_receiving_content; }
    bool start(c_http_stream *stream, long ip_address, unsigned short port, const char *url, bool raw_xbox_socket);
    bool stop();
    bool do_work(bool *upload_complete, char *out_response_content_buffer,
        long *out_response_content_buffer_count, long *http_response_code);
    long get_upload_position() { return m_upload_stream->get_position(); }
    long get_upload_length() { return m_upload_stream->get_length(); }
    unsigned long get_ip_address() { unsigned long address = 0; if (is_started()) address = m_address.address.ipv4_address; return address; }
    long get_upstream_quota() { return m_quota_upstream_bytes_per_second; }
    void set_upstream_quota(long bytes_per_second) { m_quota_upstream_bytes_per_second = bytes_per_second; }
    static void get_ip_address_string(long ip_address, c_static_string<16> *ip_string);
private:
    bool start_connect();
    bool send_data();
    bool receive_data(bool *out_completed_successfully, char *out_response_content_buffer,
        long *out_response_content_buffer_count, long *out_http_response_code);
    bool parse_http_response(const char *buffer, long buffer_length, bool *out_completed_successfully,
        long *http_header_size, long *http_response_code, long *content_length);
    static void transport_shutdown(void *context);
    transport_address m_address;
    c_static_string<16> m_ip_address_string;
    transport_endpoint m_endpoint_storage;
    transport_endpoint *m_endpoint;
    c_http_stream *m_upload_stream;
    char m_response_buffer[4096];
    long m_response_position;
    long m_response_buffer_count;
    long m_content_remaining;
    __int64 m_current_frame_time;
    __int64 m_last_frame_time;
    long m_quota_upstream_bytes_per_second;
    long m_current_state;
};

typedef char http_client_size_check[(sizeof(void *) != 4 || ((sizeof(c_http_client) == 0x1060) )) ? 1 : -1];

#endif
