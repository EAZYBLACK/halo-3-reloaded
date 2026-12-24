#ifndef CACHE_TAG_RESOURCE_RUNTIME_ACCESS_H
#define CACHE_TAG_RESOURCE_RUNTIME_ACCESS_H

#include "cache/cache_file_tag_resource_runtime.h"

struct c_tag_resource_cache_dynamic_predictor;
extern "C" void tag_resource_cache_reset_state(c_tag_resource_cache_dynamic_predictor *state);
extern "C" void tag_resource_cache_new_try_to_buyback_memory_blocking(c_tag_resource_cache_new *cache, unsigned long size);
extern "C" void tag_resource_cache_free_block(s_cache_file_tag_resource_slots *slots, long slot_index, void *resource);

#endif // CACHE_TAG_RESOURCE_RUNTIME_ACCESS_H
