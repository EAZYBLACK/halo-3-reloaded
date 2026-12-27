#ifndef NETWORKING_LOGIC_STORAGE_NETWORK_HTTP_BLF_SIMPLE_DOWNLOADER_H
#define NETWORKING_LOGIC_STORAGE_NETWORK_HTTP_BLF_SIMPLE_DOWNLOADER_H

#include "networking/logic/storage/dynamic_matchmaking_hopper_statistics_types.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/tools/blf_authentication_types.h"

void *network_blf_buffer_reader_find_chunk(
    const char *buffer, unsigned long buffer_count, long desired_chunk_type, short desired_version_major, e_blf_file_authentication_type authentication_type, unsigned long *out_data_length);

// The chunk of a downloaded file that holds each type of data, and the version this game reads.
template<typename t_blf_type> struct s_http_blf_chunk;

struct s_online_file_manifest;
struct s_map_file_manifest;
struct s_files_user_recent_players;
struct s_files_user_banhammer_messages;
struct s_matchmaking_tips;
struct s_message_of_the_day;
struct s_network_configuration;
struct s_hopper_configuration_table;
struct s_game_hopper_description_table;
struct s_game_set;
class c_game_variant;
class c_map_variant;
template<> struct s_http_blf_chunk<s_online_file_manifest> { enum { k_type = 'onfm', k_version = 1 }; };
template<> struct s_http_blf_chunk<s_map_file_manifest> { enum { k_type = 'mapm', k_version = 1 }; };
template<> struct s_http_blf_chunk<s_files_user_recent_players> { enum { k_type = 'furp', k_version = 2 }; };
template<> struct s_http_blf_chunk<s_files_user_banhammer_messages> { enum { k_type = 'bhms', k_version = 1 }; };
template<> struct s_http_blf_chunk<s_dynamic_matchmaking_hopper_statistics> { enum { k_type = 'mmhs', k_version = 3 }; };
template<> struct s_http_blf_chunk<s_matchmaking_tips> { enum { k_type = 'mmtp', k_version = 1 }; };
template<> struct s_http_blf_chunk<s_message_of_the_day> { enum { k_type = 'motd', k_version = 1 }; };
// TU2: version 135 (TU0 125), the grown 0x206c-byte layout.
template<> struct s_http_blf_chunk<s_network_configuration> { enum { k_type = 'netc', k_version = 135 }; };
template<> struct s_http_blf_chunk<s_hopper_configuration_table> { enum { k_type = 'mhcf', k_version = 11 }; };
template<> struct s_http_blf_chunk<s_game_hopper_description_table> { enum { k_type = 'mhdf', k_version = 3 }; };
template<> struct s_http_blf_chunk<s_game_set> { enum { k_type = 'gset', k_version = 6 }; };
template<> struct s_http_blf_chunk<c_game_variant> { enum { k_type = 'gvar', k_version = 10 }; };
template<> struct s_http_blf_chunk<c_map_variant> { enum { k_type = 'mvar', k_version = 12 }; };

// The stored buffer holds the whole file: the data and up to this many bytes of other chunks and headers.
enum { k_http_blf_file_overhead = 2205 };

template <typename t_blf_type>
class c_http_blf_simple_downloader
{
public:
    c_http_blf_simple_downloader();
    __forceinline ~c_http_blf_simple_downloader() {}
    __forceinline void reset()
    {
        m_downloader.reset();
        m_last_attempt_index = m_downloader.get_attempt_index();
    }
    __forceinline void set_url(const c_url_string *url) { m_downloader.set_url(url); }
    __forceinline void set_hash(const s_network_http_request_hash *hash) { m_downloader.set_hash(hash); }
    __forceinline void clear_hash() { m_downloader.clear_hash(); }
    __forceinline void set_automatic_retries_enabled(bool enabled) { m_downloader.set_automatic_retries_enabled(enabled); }
    __forceinline void set_fixed_retries_enabled(bool enabled) { m_downloader.set_fixed_retries_enabled(enabled); }
    __forceinline long get_attempt_index() const { return m_downloader.get_attempt_index(); }
    __forceinline long get_download_status() const { return m_downloader.get_download_status(); }
    __forceinline bool is_submitting_to_cache() const { return m_downloader.is_submitting_to_cache(); }
    __forceinline const c_url_string *get_url() const { return &m_downloader.m_url; }
    __forceinline void update() { m_downloader.update(); }
    __forceinline long get_data(const t_blf_type **out_data, long *out_data_length)
    {
        m_downloader.update();
        return get_data_no_update(out_data, out_data_length);
    }
    long get_data_no_update(const t_blf_type **out_data, long *out_data_length);
private:
    c_http_stored_buffer_downloader<sizeof(t_blf_type) + k_http_blf_file_overhead> m_downloader;
    long m_last_attempt_index;
    const t_blf_type *m_last_chunk_data;
    long m_last_data_length;
};

template <typename t_blf_type>
__forceinline c_http_blf_simple_downloader<t_blf_type>::c_http_blf_simple_downloader()
{
    m_last_chunk_data = 0;
    m_last_data_length = 0;
    m_last_attempt_index = m_downloader.get_attempt_index();
}

// Returns the state of the download and, once it is complete, the data found in it.
template <typename t_blf_type>
long c_http_blf_simple_downloader<t_blf_type>::get_data_no_update(const t_blf_type **out_data, long *out_data_length)
{
    const char *buffer = 0;
    long buffer_size = 0;
    long status = m_downloader.get_data_no_update(&buffer, &buffer_size);
    if (status == 2 && buffer != 0) // _http_download_status_succeeded
    {
        // Only reset and the constructor store the attempt, so a finished download is looked through on every call.
        if (m_last_attempt_index != m_downloader.get_attempt_index())
            m_last_chunk_data = static_cast<const t_blf_type *>(network_blf_buffer_reader_find_chunk(buffer, buffer_size,
                s_http_blf_chunk<t_blf_type>::k_type, s_http_blf_chunk<t_blf_type>::k_version, _blf_file_authentication_type_none,
                reinterpret_cast<unsigned long *>(&m_last_data_length)));
    }
    else
    {
        m_last_chunk_data = 0;
        m_last_data_length = 0;
    }
    if (out_data != 0)
        *out_data = m_last_chunk_data;
    if (out_data_length != 0)
        *out_data_length = m_last_chunk_data != 0 ? m_last_data_length : 0;
    return status;
}

// This instantiation has an out-of-line constructor; every lobby screen that holds one calls it.
template<> c_http_blf_simple_downloader<s_dynamic_matchmaking_hopper_statistics>::c_http_blf_simple_downloader();

#endif
