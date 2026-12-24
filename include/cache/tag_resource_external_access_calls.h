#ifndef CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_CALLS_H
#define CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_CALLS_H

class c_tag_resource_page_table;
class c_tag_resource_controller_page_table_io_listener;
struct s_tag_resource_cache_external_access_block_stack;
struct s_tag_resource_paging_fiber;

#if !defined(_XBOX) || defined(__clang__)
#include "cache/tag_resource_runtime_access.h"
#else
extern "C" void cache_file_resource_optional_cache_backend_free_memory(s_tag_resource_cache_external_access_block_stack *stack, long block_index, void *address);
#endif
extern "C" void tag_resource_paging_fiber_dispose(s_tag_resource_paging_fiber *context);
extern "C" void tag_resource_page_table_flush_optional_pages(c_tag_resource_page_table *table);
extern "C" void tag_resource_page_table_defragment_pages(c_tag_resource_page_table *table);
// match: 0x22daa0: without noalias attempt_to_resize swaps its two size stack slots and grows its frame.
extern "C" __declspec(noalias) void tag_resource_page_table_get_necessary_resource_space(c_tag_resource_page_table *, unsigned long *, unsigned long *);
// match: 0x22e898: without noalias update_active_resources keeps the result byte in r3 and reloads it.
extern "C" __declspec(noalias) long tag_resource_cache_reconcile_published_resources(void *, void *, void *);
extern "C" void tag_resource_page_table_try_to_buyback_memory_from_optional_pages(c_tag_resource_page_table *table, unsigned int minimum_size);
extern "C" void tag_resource_page_table_try_to_load_more_pending_pages(c_tag_resource_page_table *table, c_tag_resource_controller_page_table_io_listener *listener);

#endif // CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_CALLS_H
