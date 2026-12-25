#ifndef CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_CALLS_H
#define CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_CALLS_H

class c_tag_resource_page_table;
class c_tag_resource_page_table_io_listener;
class c_tag_resource_cache_controller;
class c_tag_resource_address_cache_control_interface;
struct BStateSwitcher;

#include "cache/tag_resource_runtime_access.h"
extern "C" void tag_resource_paging_fiber_dispose(BStateSwitcher *context);
extern "C" void tag_resource_page_table_flush_optional_pages(c_tag_resource_page_table *table);
extern "C" void tag_resource_page_table_defragment_pages(c_tag_resource_page_table *table);
// match: 0x22daa0: without noalias attempt_to_resize swaps its two size stack slots and grows its frame.
extern "C" __declspec(noalias) void tag_resource_page_table_get_necessary_resource_space(c_tag_resource_page_table *, unsigned long *, unsigned long *);
// match: 0x22e898: without noalias update_active_resources keeps the result byte in r3 and reloads it.
extern "C" __declspec(noalias) void tag_resource_cache_controller_fixup_available_and_necessary_resources(
    c_tag_resource_cache_controller *controller, bool *out_state_change, c_tag_resource_address_cache_control_interface *address_cache_control);
extern "C" void tag_resource_page_table_try_to_buyback_memory_from_optional_pages(c_tag_resource_page_table *table, unsigned int buyback);
extern "C" void tag_resource_page_table_try_to_load_more_pending_pages(c_tag_resource_page_table *table, c_tag_resource_page_table_io_listener *async_io_listener);

#endif // CACHE_TAG_RESOURCE_EXTERNAL_ACCESS_CALLS_H
