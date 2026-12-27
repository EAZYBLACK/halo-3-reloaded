#ifndef CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_IO_H
#define CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_IO_H

#include "cseries/async_types.h"
#include "cache/cache_files_windows_async.h"

class c_cache_file_tag_resource_runtime_manager;

extern "C" void cache_file_tag_resource_runtime_manager_start_prefetching_map(c_cache_file_tag_resource_runtime_manager *manager, short campaign_insertion_point_index, const char *map_name);

#endif // CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_IO_H
