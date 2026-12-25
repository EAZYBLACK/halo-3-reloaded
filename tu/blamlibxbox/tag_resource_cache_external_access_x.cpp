// blamlibxbox/tag_resource_cache_external_access_x.obj: from the records 0x21d1c8
// @compiler xdk5632
// @flags /TP /O2 /Oc /noGL
// @address 0x22dd10 tag_resource_cache_new_begin_tracking_resource
#include <stddef.h>
#include <stdlib.h>
#include "cache/tag_resource_cache_address_cache.h"
#include <ppcintrinsics.h>
#include "cache/tag_resource_page_datum.h"
#include "game/tag_resource_cache_external_access_page_slot_types.h"
#include "tag_files/tag_resource_cache_external_access.h"
#include "cache/tag_resource_page_table.h"
#include "cache/tag_resource_cache_new.h"

static __forceinline long tag_resource_cache_external_access_make_internal_handle(long resource, bool optional)
{
    int hi = resource >> 16;
    int low = (int)(_rotl((unsigned int)resource, 1) & 0x1fffe);
    unsigned short salt = (unsigned short)~hi;
    long base = (salt << 16) & 0x7fff0000;
    if (optional)
        return (0x80000000 | base) | low;
    return base | (low + 1);
}
static __forceinline void *tag_resource_cache_external_access_get_permanent_resource_root_address(
    c_tag_resource_cache_controller *controller, long resource_handle)
{
    int hi = resource_handle >> 16;
    bool optional = ((unsigned short)(resource_handle >> 16) & 0x8000) != 0;
    c_tag_resource_cache_file_datum_handler *handler = controller->m_resource_datum_handler;
    unsigned short salt = (unsigned short)~hi;
    long external = (0x80000000 | ((salt << 16) & 0x7fff0000)) | ((((unsigned long)resource_handle >> 1)) & 0x7fff);
    return handler->get_permanent_resource_root_address(external, optional);
}
static __forceinline void tag_resource_cache_external_access_add_page_reference(c_tag_resource_cache_new *cache, long page_index, long handle)
{
    ((s_tag_resource_page_datum *)cache->m_cache_page_table.m_resource_page_data->data)[(unsigned short)page_index].m_control_reference_count++;
    s_tag_resource_cache_external_access_page_slot *slot =
        &((s_tag_resource_cache_external_access_page_slot *)cache->m_cache_inverse_page_table.page_resource_references->data)[(unsigned short)page_index];
    cache->m_cache_inverse_page_table.m_resource_handle_storage[slot->m_first_resource_handle_index + slot->m_used_resource_handle_count] = handle;
    ++slot->m_used_resource_handle_count;
}
extern "C" void tag_resource_cache_new_begin_tracking_resource(c_tag_resource_cache_new *cache, long resource)
{
    c_tag_resource_cache_controller *controller = &cache->m_cache_controller;
    long handle = tag_resource_cache_external_access_make_internal_handle(resource, false);
    controller->begin_tracking_resource(handle, false);
    if (cache->m_resource_datum_handler->any_pageable_data(resource)) {
        tag_resource_cache_external_access_add_page_reference(cache, cache->m_resource_datum_handler->get_pageable_location_handle(resource), handle);
    }
    void *address = tag_resource_cache_external_access_get_permanent_resource_root_address(controller, handle);
    c_tag_resource_address_cache *addresses = &cache->m_cache_address_cache;
    addresses->initialize_resource_address(handle, address);
    if (cache->m_resource_datum_handler->any_optional_data(resource)) {
        long optional_handle = tag_resource_cache_external_access_make_internal_handle(resource, true);
        controller->begin_tracking_resource(optional_handle, false);
        tag_resource_cache_external_access_add_page_reference(cache, cache->m_resource_datum_handler->get_optional_location_handle(resource), optional_handle);
        void *optional_address = tag_resource_cache_external_access_get_permanent_resource_root_address(controller, optional_handle);
        addresses->initialize_resource_address(optional_handle, optional_address);
    }
}
