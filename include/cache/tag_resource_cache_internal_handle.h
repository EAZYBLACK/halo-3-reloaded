#ifndef CACHE_TAG_RESOURCE_CACHE_INTERNAL_HANDLE_H
#define CACHE_TAG_RESOURCE_CACHE_INTERNAL_HANDLE_H

class c_tag_resource_cache_internal_handle
{
public:
    bool m_is_optional;
    long m_external_resource_handle;

    __forceinline c_tag_resource_cache_internal_handle(long internal_resource_handle)
    {
        unsigned short salt = (unsigned short)(internal_resource_handle >> 16);
        m_is_optional = (salt & 0x8000) != 0;
        unsigned short external_salt = (unsigned short)~salt;
        external_salt |= 0x8000;
        unsigned long absolute_index = internal_resource_handle & 0xffff;
        absolute_index /= 2;
        m_external_resource_handle = (external_salt << 16) | absolute_index;
    }
};

// Inverse of c_tag_resource_cache_internal_handle's external-handle decode.
static __forceinline long tag_resource_cache_make_internal_handle(long external_resource_handle, bool is_optional)
{
    unsigned short external_salt = (unsigned short)(external_resource_handle >> 16);
    unsigned short internal_salt = (unsigned short)~external_salt;
    is_optional ? (internal_salt |= 0x8000) : (internal_salt &= ~0x8000);
    unsigned long absolute_index = (external_resource_handle & 0xffff) * 2;
    if (!is_optional)
        absolute_index++;
    return (internal_salt << 16) | absolute_index;
}

#endif
