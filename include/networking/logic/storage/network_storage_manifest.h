#ifndef NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_MANIFEST_H
#define NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_MANIFEST_H

// Functions defined in tu/networkinglibxbox/network_storage_manifest.cpp that other units call.

class c_network_storage_manifest;

extern "C" c_network_storage_manifest *network_storage_manifest_get(void);
extern "C" void network_storage_manifest_update(c_network_storage_manifest *manifest);

#include "networking/logic/storage/network_storage_cache_key_types.h"
#include "networking/logic/storage/network_http_request_hash.h"
#include "networking/logic/storage/network_http_blf_simple_downloader.h"
struct s_online_file_manifest_entry {
    s_network_storage_cache_key cache_key;
    s_network_http_request_hash hash;
};
struct s_online_file_manifest {
    long entry_count;
    s_online_file_manifest_entry entries[128];
};
class c_network_storage_manifest {
public:
    enum e_entry_state { _entry_state_none, _entry_state_tracked, _entry_state_untracked_success, _entry_state_untracked_file_not_found, _entry_state_no_manifest };
    struct s_untracked_manifest_entry {
        e_entry_state state;
        s_network_storage_cache_key cache_key;
        s_network_http_request_hash hash;
        long expiration_milliseconds;
    };
    e_entry_state get_entry_state(const s_network_storage_cache_key *cache_key);
    void add_untracked_entry(const s_network_storage_cache_key *cache_key, const s_network_http_request_hash *hash, long untracked_lifetime_seconds);
    __forceinline bool slot_valid(long entry_index) {
        return m_untracked_entries[entry_index].state == _entry_state_untracked_success
            || m_untracked_entries[entry_index].state == _entry_state_untracked_file_not_found;
    }
public:
    long m_next_refresh_time_milliseconds;
    s_online_file_manifest *m_manifest;
    bool m_manifest_download_error;
    long m_manifest_entry_last_download_time[128];
    c_http_blf_simple_downloader<s_online_file_manifest> m_downloader;
    s_untracked_manifest_entry m_untracked_entries[32];
};

extern "C" bool network_storage_manifest_get_hash(c_network_storage_manifest *manifest,
    const s_network_storage_cache_key *cache_key, s_network_http_request_hash *hash);

#endif // NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_MANIFEST_H
