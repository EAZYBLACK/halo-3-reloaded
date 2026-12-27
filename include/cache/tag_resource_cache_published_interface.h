#ifndef CACHE_TAG_RESOURCE_CACHE_PUBLISHED_INTERFACE_H
#define CACHE_TAG_RESOURCE_CACHE_PUBLISHED_INTERFACE_H

#include "cache/tag_resource_cache_new.h"
#include "tag_files/tag_resource_cache_external_access.h"

class c_tag_resource_cache_published_location_interface
{
public:
    c_tag_resource_cache_new *m_resource_cache;
    __forceinline bool address_is_locked_externally(long handle) const { return m_resource_cache->page_is_locked_externally(handle); }
    __forceinline void release_address(long handle) { tag_resource_cache_new_prepare_page_for_delete(m_resource_cache, handle); }
    __forceinline void prepare_for_move(long handle) { tag_resource_cache_new_prepare_page_for_move(m_resource_cache, handle); }
};

#endif
