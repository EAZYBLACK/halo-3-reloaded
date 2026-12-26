// networkinglibxbox/network_storage_manifest.obj: from the records 0x8ffc0 0x90140 0x90238 0x4046a8 0x95c10
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "networking/logic/storage/network_storage_cache.h"
#include "memory/static_arrays.h"
// @address 0xa0108 network_storage_manifest_get_hash
// @address 0x3eaa80 ?add_untracked_entry@c_network_storage_manifest@@QAAXPBUs_network_storage_cache_key@@PBUs_network_http_request_hash@@J@Z
// @address 0xa59b0 network_storage_manifest_update
// @address 0x9fe90 network_storage_manifest_get
#include "cseries/crt_xdk.h"
#include "cache/security_functions.h"
#include "networking/logic/storage/network_storage_manifest.h"
#include "networking/logic/storage/network_storage_manifest_internals.h"
#include "networking/online/online_url_version.h"
#include "networking/session/network_session_parameters.h"
#include "networking/logic/storage/network_storage_cache_key_types.h"
#include "networking/tools/blf_authentication_types.h"
#include "networking/tools/network_blf.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "networking/online/online_service_record.h"

struct s_network_storage_cache_key;

// @address 0x11fd82c g_network_storage_manifest_last_version
long g_network_storage_manifest_last_version;
// @address 0x7d1930 g_network_storage_cache

c_network_storage_manifest::e_entry_state c_network_storage_manifest::get_entry_state(const s_network_storage_cache_key *cache_key)
{
    e_entry_state result = _entry_state_none;
    c_static_string<80> key_string(cache_key->value);
    if (m_manifest == 0)
    {
        result = _entry_state_no_manifest;
    }
    else
    {
        for (long entry_index = 0; entry_index < network_blf_payload_long(m_manifest->entry_count); ++entry_index)
        {
            if (key_string.is_equal(m_manifest->entries[entry_index].cache_key.value))
            {
                result = _entry_state_tracked;
                break;
            }
        }
        if (result == _entry_state_none)
        {
            for (unsigned long entry_index = 0; entry_index < 32; ++entry_index)
            {
                if (m_untracked_entries[entry_index].state != _entry_state_none
                    && m_untracked_entries[entry_index].state != _entry_state_tracked
                    && key_string.is_equal(m_untracked_entries[entry_index].cache_key.value))
                {
                    result = m_untracked_entries[entry_index].state;
                    break;
                }
            }
        }
    }
    return result;
}

void c_network_storage_manifest::add_untracked_entry(const s_network_storage_cache_key *cache_key, const s_network_http_request_hash *hash, long untracked_lifetime_seconds) {
    long entry_to_use_index = -1;
    long oldest_expiration_time = 0x7fffffff;
    c_static_string<80> key_string(cache_key->value);
    for (unsigned long entry_index = 0; entry_index < 32; entry_index++) {
        if (slot_valid(entry_index) && key_string.is_equal(m_untracked_entries[entry_index].cache_key.value)) {
            entry_to_use_index = entry_index;
            break;
        }
    }
    if (entry_to_use_index == -1) {
        for (unsigned long entry_index = 0; entry_index < 32; entry_index++) {
            if (!slot_valid(entry_index)) {
                entry_to_use_index = entry_index;
                break;
            } else if (m_untracked_entries[entry_index].expiration_milliseconds < oldest_expiration_time) {
                entry_to_use_index = entry_index;
                oldest_expiration_time = m_untracked_entries[entry_index].expiration_milliseconds;
            }
        }
    }
    m_untracked_entries[entry_to_use_index].cache_key = *cache_key;
    if (hash != 0) {
        m_untracked_entries[entry_to_use_index].hash = *hash;
        m_untracked_entries[entry_to_use_index].state = _entry_state_untracked_success;
    } else {
        m_untracked_entries[entry_to_use_index].state = _entry_state_untracked_file_not_found;
    }
    m_untracked_entries[entry_to_use_index].expiration_milliseconds = GetTickCount() + untracked_lifetime_seconds * 1000;
}

extern "C" bool network_storage_manifest_get_hash(c_network_storage_manifest *m, const s_network_storage_cache_key *cache_key, s_network_http_request_hash *hash)
{
    bool result = false;
    c_static_string<80> name(cache_key->value);
    long now = GetTickCount();
    c_network_storage_manifest::e_entry_state state = m->get_entry_state(cache_key);
    if (state == c_network_storage_manifest::_entry_state_tracked)
    {
        if (m->m_manifest)
        {
            for (long i = 0; i < network_blf_payload_long(m->m_manifest->entry_count); i++)
            {
                if (name.is_equal(m->m_manifest->entries[i].cache_key.value))
                {
                    memcpy(hash, &m->m_manifest->entries[i].hash, sizeof(*hash));
                    result = true;
                    break;
                }
            }
        }
    }
    else if (state == c_network_storage_manifest::_entry_state_untracked_success)
    {
        for (unsigned long i = 0; i < 32; i++)
        {
            if (m->slot_valid(i) && now <= m->m_untracked_entries[i].expiration_milliseconds
                && name.is_equal(m->m_untracked_entries[i].cache_key.value))
            {
                memcpy(hash, &m->m_untracked_entries[i].hash, sizeof(*hash));
                result = true;
                break;
            }
        }
    }
    return result;
}

static __forceinline bool network_storage_manifest_version_changed()
{
    bool result = false;
    volatile long *last_version = &g_network_storage_manifest_last_version;
    long previous = *last_version;
    long current = g_online_url_hopper_directory_key;
    if (previous != current)
    {
        g_network_storage_manifest_last_version = current;
        result = true;
    }
    return result;
}
extern "C" c_network_storage_manifest *network_storage_manifest_get(void)
{
    c_network_storage_manifest *result = 0;
    const void *manifest = 0;
    unsigned long size = 0;
    security_get_working_memory(_secure_memory_region_signature_manifest, &manifest, &size);
    if (manifest != 0 && size >= 0x50cc)
        result = (c_network_storage_manifest *)manifest;
    return result;
}
extern "C" void network_storage_manifest_update(c_network_storage_manifest *manifest) {
    long now = (long)GetTickCount();
    if ((manifest->m_next_refresh_time_milliseconds != 0 && now > manifest->m_next_refresh_time_milliseconds) || network_storage_manifest_version_changed())
        network_storage_manifest_reset(manifest);
    if (!manifest->m_manifest) {
        const s_online_file_manifest *data;
        long status = manifest->m_downloader.get_data(&data, 0);
        if (status == _http_download_status_succeeded && data) {
            manifest->m_manifest = (s_online_file_manifest *)data;
            manifest->m_manifest_download_error = false;
            manifest->m_next_refresh_time_milliseconds = now + 900000;
        }
        else if (status != _http_download_status_pending) manifest->m_manifest_download_error = true;
    }
    for (long i = 0; i < 32; i++) {
        if (manifest->slot_valid(i)) {
            long *expiration_time = &manifest->m_untracked_entries[i].expiration_milliseconds;
            if (*expiration_time != -1 && now > *expiration_time) {
                g_network_storage_cache.remove(&manifest->m_untracked_entries[i].cache_key);
                memset(&manifest->m_untracked_entries[i], 0, sizeof(manifest->m_untracked_entries[i]));
            }
        }
    }
}
