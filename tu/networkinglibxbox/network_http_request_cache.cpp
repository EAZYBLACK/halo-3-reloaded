// networkinglibxbox/network_http_request_cache.obj: from the records 0x407d58
// @flags /TP /O2 /Oc
// @address 0x41e848 ?network_http_request_cache_add_file_to_cache@@YAXPBVc_network_http_request_description@@PBXJPAUs_network_http_request_hash@@@Z
#include <xtl.h>
#include "cseries/crt_xdk.h"
#include <string.h>
#include "networking/logic/storage/network_http_request_cache.h"
#include "memory/static_arrays.h"

#include "networking/network_time_types.h"
#include "networking/logic/storage/network_http_request_hash.h"
s_network_request_cache_globals g_network_request_cache_globals;
// @address 0x8e64d8 network_time_globals
class c_network_http_request_description;

void network_http_request_cache_add_file_to_cache(
    const c_network_http_request_description *file_to_add, const void *buffer, long size, s_network_http_request_hash *out_file_hash)
{
  const char *name = (const char *)file_to_add;
  s_network_request_cache_entry *slot = 0;
  s_network_request_cache_entry *entry = g_network_request_cache_globals.cache_array;
  unsigned long offset = 0;
  do {
    if (entry->url.is_empty()) {
      slot = entry;
    } else if (strncmp(entry->url, name, 256) == 0) {
      slot = entry;
      break;
    }
    offset += sizeof(s_network_request_cache_entry);
    entry++;
  } while (offset < sizeof(g_network_request_cache_globals.cache_array));
  if (!slot)
    slot = &g_network_request_cache_globals.cache_array[g_network_request_cache_globals.time_of_first_entry_add & 31];
  slot->url.set(name);
  int hashStateStorage[24];
  XHashMemoryBegin((XHASH_STATE *)hashStateStorage);
  XHashMemoryUpdate((XHASH_STATE *)hashStateStorage, buffer, (unsigned long)size);
  XHashMemoryEnd((XHASH_STATE *)hashStateStorage, slot->file_hash);
  if (g_network_request_cache_globals.time_of_first_entry_add == 0) {
    int now = network_time_globals.time_locked ? network_time_globals.time_locked_timestamp : GetTickCount();
    g_network_request_cache_globals.time_of_first_entry_add = now;
  }
}
