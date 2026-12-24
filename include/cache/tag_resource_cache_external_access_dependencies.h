#ifndef CACHE_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_DEPENDENCIES_H
#define CACHE_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_DEPENDENCIES_H

class c_tag_resource_cache_new;
class c_tag_resource_error_receiver;
extern "C" void tag_resource_cache_new_gobble_up_memory(c_tag_resource_cache_new *cache);
extern "C" void tag_resource_cache_new_load_required_data_blocking_internal(c_tag_resource_cache_new *cache, long unused, bool synchronous,
    c_tag_resource_error_receiver *flag_receiver);
extern "C" void tag_resource_cache_new_update(c_tag_resource_cache_new *cache);
extern "C" void tag_resource_cache_new_allocate_necessary_space(c_tag_resource_cache_new *cache, bool force);
extern "C" void tag_resource_cache_new_try_to_buyback_memory_blocking(c_tag_resource_cache_new *cache, unsigned long size);

#endif // CACHE_TAG_RESOURCE_CACHE_EXTERNAL_ACCESS_DEPENDENCIES_H
