#ifndef TAG_FILES_TAG_RESOURCE_CACHE_CONTROL_H
#define TAG_FILES_TAG_RESOURCE_CACHE_CONTROL_H

#include "memory/wrapped_arrays.h"
#include "memory/allocation_description.h"

#include "memory/contiguous_allocation.h"

// Functions defined in tu/blamlibxbox/tag_resource_cache_control.cpp.

class c_tag_resource_address_cache_control_interface;
class c_tag_resource_cache_controller;
class c_tag_resource_runtime_active_set;

extern "C" void tag_resource_cache_controller_fixup_resource(c_tag_resource_cache_controller *controller, bool is_demanded, long resource_handle,
    bool *out_state_change, c_tag_resource_address_cache_control_interface *address_cache_control);
extern "C" void tag_resource_cache_controller_mark_necessary_resources(c_tag_resource_cache_controller *controller, c_tag_resource_runtime_active_set *zone_set_resource_set,
    c_tag_resource_address_cache_control_interface *address_cache_control, bool *out_memory_state_change);

template<typename t_type> class c_basic_buffer;
struct s_tag_resource_fixup_setup;
void tag_resource_fixup_cache_data_references(s_tag_resource_fixup_setup *fixup_setup, c_basic_buffer<void> *optional_data_start);

#endif // TAG_FILES_TAG_RESOURCE_CACHE_CONTROL_H
