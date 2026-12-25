#ifndef CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_TYPES_H
#define CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_TYPES_H

#include "cache/cache_file_tag_resource_runtime.h"
#include "cseries/cseries.h"
#include "multithreading/synchronized_value.h"

#include "memory/wrapped_flags.h"
#include "cache/tag_resource_cache_address_cache.h"

#include "cache/tag_resource_cache_thread_lock.h"





#if defined(_XBOX) && !defined(__clang__)
class c_tag_resource_runtime_listener;
class c_tag_resource_runtime_active_set;
class c_tag_resource_cache_file_prefetch_set;
class c_tag_resource_page_range_allocator;
class c_tag_resource_cache_file_reader;
extern "C" long tag_resource_cache_new_initialize_for_new_map(c_tag_resource_cache_new *cache, long resource_count, long maximum_page_count, long unknown,
    c_tag_resource_runtime_listener *runtime_listener, c_tag_resource_cache_file_reader *file_reader,
    c_tag_resource_cache_file_datum_handler *datum_handler, c_cache_file_tag_resource_location_handler *page_allocator,
    c_tag_resource_runtime_active_set *first_interface, c_tag_resource_cache_file_prefetch_set *second_interface,
    c_allocation_base *allocator, c_tag_resource_page_range_allocator *range_allocator);
#else
class c_tag_resource_runtime_listener;
class c_tag_resource_cache_file_reader;
class c_tag_resource_cache_file_datum_handler;
class c_tag_resource_cache_file_location_handler;
class c_tag_resource_cache_new_loaded_query;
class c_tag_resource_cache_file_prefetch_set;
class c_tag_resource_page_range_allocator;

extern "C" long tag_resource_cache_new_initialize_for_new_map(c_tag_resource_cache_new *cache, unsigned long maximum_tracked_resource_count,
    unsigned long maximum_resource_location_count, long unknown, c_tag_resource_runtime_listener *resource_listener,
    c_tag_resource_cache_file_reader *cache_file_reader, c_tag_resource_cache_file_datum_handler *resource_datum_handler,
    c_tag_resource_cache_file_location_handler *resource_location_handler, c_tag_resource_cache_new_loaded_query *zone_set_resource_set,
    c_tag_resource_cache_file_prefetch_set *optional_zone_set_prefetch_set, c_allocation_base *tracking_data_allocator, c_tag_resource_page_range_allocator *storage_allocator);
#endif

#endif // CACHE_CACHE_FILE_TAG_RESOURCE_RUNTIME_TYPES_H
