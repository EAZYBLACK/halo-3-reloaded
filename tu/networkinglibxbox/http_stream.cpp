// networkinglibxbox/http_stream.obj: from the records 0x1e4fd0 0x3c4118 0x3c4130 0x3c41a0 0x3c41f8 0x3c4270 0x3c4338 0x3c4590 0x3c45b8 0x3c45f0 0x3c4660 0x3c46c0 0x3c4718 0x3c4840 0x3c4848 0x3c4860 0x3c4900
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include "tag_files/files_windows.h"
#include "networking/tools/http_stream_types.h"
#include "networking/tools/http_stream.h"
#include "tag_files/file_reference.h"

// @address 0x92308 ?print@?$c_static_string@$0BAA@@@QAAPBDPBDZZ
// @address 0x1baf78 ?length@?$c_static_string@$0BAA@@@QBAJXZ
// @address 0x1be360 ?file_get_size@@YA_NPBUs_file_reference@@PAK@Z
// @address 0x1be0a8 ?file_set_position@@YA_NPAUs_file_reference@@K_N@Z
// @address 0x1be200 ?file_read@@YA_NPAUs_file_reference@@K_NPAX@Z
// @address 0x1f4f48 ?length@?$c_static_string@$0IA@@@QBAJXZ
// @address 0x3da660 ??0c_http_post_source@@QAA@XZ
// @address 0x3da6d0 ?set_source_as_file@c_http_post_source@@QAA_NPAUs_file_reference@@@Z
// @address 0x3da728 ??0c_http_post_stream@@QAA@XZ
// @address 0x3dadc8 ?print@?$c_static_string@$0GAA@@@QAAPBDPBDZZ
// @address 0x3dae30 ?length@?$c_static_string@$0GAA@@@QBAJXZ

// 0x1e4fd0
template<>
long c_static_string<128>::length() const
{
    const char *string = m_string;
    unsigned long len;
    for (len = 0; len < 128; ++len)
    {
        if (*string++ == '\0')
            break;
    }
    return len;
}

// @address 0x3da648 ?reset@c_http_stream@@UAA_NXZ
bool c_http_stream::reset()
{
    bool result = true;
    m_overall_position = 0;
    return result;
}

c_http_post_source::c_http_post_source() :
    m_source_type(_contents_source_not_set_yet),
    m_content_type("text/plain"),
    m_filename("blob"),
    m_contents_buffer(0),
    m_contents_file(0),
    m_contents_length(0),
    m_start_position(0)
{
}

bool c_http_post_source::set_source_as_file(s_file_reference *contents_file)
{
    bool result = false;
    m_source_type = _contents_source_file;
    m_contents_file = contents_file;
    if (file_get_size(contents_file, (unsigned long *)&m_contents_length))
        result = true;
    return result;
}

c_http_post_stream::c_http_post_stream()
{
    m_http_header_length = 0;
    m_mime_header_length = 0;
    m_mime_footer_length = 0;
}

// @address 0x3da7a0 ?build_headers@c_http_post_stream@@MAAXXZ
void c_http_post_stream::build_headers()
{
    m_mime_footer.set("\r\n--BUNGIEr0x0rz--\r\n");
    m_mime_footer_length = m_mime_footer.length();
    m_mime_header.print("--BUNGIEr0x0rz\r\nContent-Disposition: form-data; name=\"upload\"; filename=\"%s\"\r\n"
        "Content-Type: %s\r\n\r\n", m_http_post_source.get_filename(), m_http_post_source.get_content_type());
    m_mime_header_length = m_mime_header.length();
    m_http_header.print("POST %s HTTP/1.0\r\nContent-type: multipart/form-data; boundary=BUNGIEr0x0rz\r\n"
        "Content-Length: %d\r\n%s\r\n", m_url.get_string(), m_http_post_source.get_contents_length() + m_mime_header_length + m_mime_footer_length,
        m_extra_headers.get_string());
    m_http_header_length = m_http_header.length();
}

// @address 0x3da868 ?read@c_http_post_stream@@UAA_NPADJPAJ@Z
bool c_http_post_stream::read(char *buffer, long buffer_max_length, long *bytes_read)
{
    bool success = false;
    char *cursor = buffer;
    long remaining = buffer_max_length;
    long stream_position = m_overall_position;
    long copy_size = 0;
    if (verify_nescessary_state_is_set())
    {
        if (m_overall_position == 0)
            build_headers();
        success = true;
        while (!at_end() && remaining > 0)
        {
            stream_position = m_overall_position;
            if (stream_position < m_http_header_length)
            {
                copy_size = remaining > m_http_header_length - stream_position ? m_http_header_length - stream_position : remaining;
                memcpy(cursor, m_http_header.get_string() + stream_position, copy_size);
            }
            else
            {
                long prologue_position = stream_position - m_http_header_length;
                if (prologue_position < m_mime_header_length)
                {
                    copy_size = remaining > m_mime_header_length - prologue_position ? m_mime_header_length - prologue_position : remaining;
                    memcpy(cursor, m_mime_header.get_string() + prologue_position, copy_size);
                }
                else
                {
                    long content_position = prologue_position - m_mime_header_length;
                    if (content_position < m_http_post_source.get_contents_length())
                    {
                        copy_size = remaining > m_http_post_source.get_contents_length() - content_position
                            ? m_http_post_source.get_contents_length() - content_position
                            : remaining;
                        if (m_http_post_source.get_source_type() == c_http_post_source::_contents_source_buffer)
                        {
                            memcpy(cursor, m_http_post_source.get_contents_buffer() + content_position, copy_size);
                        }
                        else
                        {
                            s_file_reference *file = m_http_post_source.get_contents_file();
                            bool read_result = file_set_position(file, m_http_post_source.get_start_position() + content_position, false) &&
                                file_read(file, copy_size, false, cursor);
                            if (!read_result)
                                success = false;
                        }
                    }
                    else
                    {
                        long epilogue_position = content_position - m_http_post_source.get_contents_length();
                        if (epilogue_position < m_mime_footer_length)
                        {
                            copy_size = remaining > m_mime_footer_length - epilogue_position ? m_mime_footer_length - epilogue_position : remaining;
                            memcpy(cursor, m_mime_footer.get_string() + epilogue_position, copy_size);
                        }
                        else
                        {
                            success = false;
                            break;
                        }
                    }
                }
            }
            cursor += copy_size;
            m_overall_position += copy_size;
            remaining = buffer_max_length - (cursor - buffer);
        }
        *bytes_read = cursor - buffer;
    }
    return success;
}

long c_http_post_stream::get_length()
{
    return m_http_header_length + m_mime_header_length + m_http_post_source.get_contents_length() + m_mime_footer_length;
}

bool c_http_post_stream::at_end()
{
    return m_overall_position == m_http_header_length + m_mime_header_length + m_http_post_source.get_contents_length() + m_mime_footer_length;
}

// @address 0x3dab20 ?reset@c_http_post_stream@@UAA_NXZ
bool c_http_post_stream::reset()
{
    bool result = true;
    if (m_http_post_source.get_source_type() == c_http_post_source::_contents_source_file) {
        if (!file_set_position(m_http_post_source.get_contents_file(), m_http_post_source.get_start_position(), true))
            result = false;
    }
    c_http_stream::reset();
    return result;
}

// @address 0x3dab90 ?verify_nescessary_state_is_set@c_http_post_stream@@MAA_NXZ
bool c_http_post_stream::verify_nescessary_state_is_set()
{
    long source_type = m_http_post_source.get_source_type();
    bool source_is_set = source_type == c_http_post_source::_contents_source_file || source_type == c_http_post_source::_contents_source_buffer;
    return (source_is_set & (m_url.length() != 0)) & 1;
}

bool c_http_get_stream::read(char *buffer, long buffer_max_length, long *bytes_read)
{
    bool success = false;
    char *cursor = buffer;
    long remaining = buffer_max_length;
    long stream_position = m_overall_position;
    long copy_size = 0;
    if (verify_nescessary_state_is_set())
    {
        if (m_overall_position == 0)
            build_headers();
        success = true;
        while (!at_end() && remaining > 0)
        {
            stream_position = m_overall_position;
            if (stream_position < m_http_header_length)
            {
                copy_size = remaining > m_http_header_length - stream_position ? m_http_header_length - stream_position : remaining;
                memcpy(cursor, m_http_header.get_string() + stream_position, copy_size);
            }
            else
            {
                success = false;
                break;
            }
            cursor += copy_size;
            m_overall_position += copy_size;
            remaining = buffer_max_length - (cursor - buffer);
        }
        *bytes_read = cursor - buffer;
    }
    return success;
}


// @address 0x3dabf0 ?build_headers@c_http_get_stream@@MAAXXZ
void c_http_get_stream::build_headers()
{
    m_http_header.print("GET %s HTTP/1.0\r\n%s\r\n", m_url.get_string(), m_extra_headers.get_string());
    m_http_header_length = m_http_header.length();
}

// @address 0x3dad70 ?get_length@c_http_get_stream@@UAAJXZ
long c_http_get_stream::get_length()
{
    return m_http_header_length;
}

// @address 0x3dad78 ?at_end@c_http_get_stream@@UAA_NXZ
bool c_http_get_stream::at_end()
{
    return m_overall_position == m_http_header_length;
}

// @address 0x3dad90 ?verify_nescessary_state_is_set@c_http_get_stream@@MAA_NXZ
bool c_http_get_stream::verify_nescessary_state_is_set()
{
    return m_url.length() != 0 & 1;
}

// 0x3c4900
template<>
long c_static_string<1536>::length() const
{
    const char *string = m_string;
    unsigned long len;
    for (len = 0; len < 1536; ++len)
    {
        if (*string++ == '\0')
            break;
    }
    return len;
}
