#ifndef CACHE_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_DEPENDENCIES_H
#define CACHE_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_DEPENDENCIES_H

class c_tag_resource_cache_new;
class c_io_result;
extern "C" void tag_resource_cache_new_gobble_up_memory(c_tag_resource_cache_new *cache);
extern "C" void tag_resource_cache_new_load_required_data_blocking_internal(c_tag_resource_cache_new *cache, long try_to_load_optional_data, bool load_pending_data,
    c_io_result *out_io_result);
extern "C" void tag_resource_cache_new_idle(c_tag_resource_cache_new *cache);
extern "C" void tag_resource_cache_new_allocate_necessary_space(c_tag_resource_cache_new *cache, bool try_to_load_optional_data);
extern "C" void tag_resource_cache_new_try_to_buyback_memory_blocking(c_tag_resource_cache_new *cache, unsigned long buyback);

#endif // CACHE_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_DEPENDENCIES_H
