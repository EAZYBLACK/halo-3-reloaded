#ifndef NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_CACHE_H
#define NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_CACHE_H

// Functions defined in tu/networkinglibxbox/network_storage_cache.cpp that other units call.

struct s_load_image_from_buffer_task;
class c_network_storage_manifest;

extern "C" void network_storage_manifest_reset(c_network_storage_manifest *manifest);
extern "C" int load_image_from_buffer_callback(s_load_image_from_buffer_task *task);

#include <xtl.h>
#include "cseries/async_types.h"
#include "multithreading/synchronized_value.h"
#include "networking/logic/storage/network_storage_cache_key_types.h"
#include "networking/logic/storage/network_http_request_hash.h"

struct s_network_storage_cache_entry {
    // values of s_network_storage_cache_entry::state
    enum e_state
    {
        _state_invalid = 0,
        _state_ready,
        _state_reading,
        _state_writing,
        _state_deleting
    };

 // memory:
 int state;
 long memory_token;
 long task_id;
 c_synchronized_long io_success;
 c_synchronized_long io_done;
 FILETIME file_time;
 char *read_buffer;
 // disk:
 s_network_storage_cache_key cache_key;
 s_network_http_request_hash hash;
 long file_size;
 char filename[44];
};


struct c_network_storage_cache {
 friend class c_http_buffer_downloader;
 bool m_initialized;
 long m_next_token;
 long m_max_cache_size;
 struct s_storage {
  // match: 0x71fee8: aggregate header {false, 1, 0} + nested s_storage ctor matches static .data and 0x709ce8.
  __forceinline s_storage() : m_dirty(false), m_write_handle(-1) {}
  s_network_storage_cache_entry entries[128];
  bool m_dirty;
#ifdef HALO3_64BIT
  // PC port: s_network_storage_cache_index is 0x4a04 bytes (long + 128*148); 0xa410-0x5a0d (0x4a03) overflows by 1 byte.
  alignas(4) char m_write_buffer[0x4a04];
#else
  char m_write_buffer[0xa410 - 0x5a0d];
#endif
  long m_write_size;
  long m_write_handle;
  c_synchronized_long m_write_ready;
  c_synchronized_long m_write_overlapped;
 } m_storage;
 bool add_buffer(const s_network_storage_cache_key *cache_key,const char *buffer,long buffer_size,const s_network_http_request_hash *hash,long *task_token);
 bool contains(const s_network_storage_cache_key *cache_key,const s_network_http_request_hash *hash);
 bool begin_get_buffer(const s_network_storage_cache_key *cache_key, const s_network_http_request_hash *hash, char *buffer,
     long buffer_length, long *buffer_count, long *task_token);
 bool remove(const s_network_storage_cache_key *cache_key);
 void cancel_io_by_cookie(long request_cookie);
 bool initialize(long max_cache_size);
private:
 long contains_internal(const s_network_storage_cache_key *cache_key, const s_network_http_request_hash *hash);
 void cancel_io_internal(long index);
 bool resize_cache(long new_file_size);
 void clear_entry(long task_index) { m_storage.entries[task_index].state = s_network_storage_cache_entry::_state_invalid; }
 bool read_cache_entries();
 void clean_cache_directory();
public:
};

extern "C" {
void network_storage_cache_update(c_network_storage_cache *cache);
}

extern c_network_storage_cache g_network_storage_cache;

struct s_cache_load_operation;
extern "C" e_async_completion load_image_from_blf_file_callback(s_cache_load_operation *operation);

#endif // NETWORKING_LOGIC_STORAGE_NETWORK_STORAGE_CACHE_H
