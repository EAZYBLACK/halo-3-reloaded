#ifndef TAG_FILES_TAG_RESOURCE_CONTROL_DATUM_H
#define TAG_FILES_TAG_RESOURCE_CONTROL_DATUM_H

#include "memory/basic_buffer.h"
#include "cache/tag_resource_cache_internal_handle.h"
#include "cache/tag_resource_cache_file_datum_handler.h"
#include "memory/data_types.h"
class c_tag_resource_fixup
{
public:
    unsigned long value;
};
typedef c_tag_resource_cache_file_datum_handler c_resource_buffer_handler;

class c_tag_resource_cache_controller;

// Per-controller datum info block; each control datum reaches its controller through this.
class c_tag_resource_cache_control_datum_info
{
public:
    c_tag_resource_cache_controller *m_cache_controller;
    __forceinline void initialize_for_new_map(c_tag_resource_cache_controller *controller) { m_cache_controller = controller; }
    __forceinline void dispose_from_old_map() { m_cache_controller = 0; }
};

enum e_tag_resource_control_datum_state { _tag_resource_control_state_valid = 4 };
struct s_tag_resource_control_datum
{
    s_datum_header header;
    unsigned char m_flags;
    unsigned char m_state;
    long page_handle;
    __forceinline bool test_flag(long bit) const { return (m_flags & (1 << bit)) != 0; }
    __forceinline void set_flag(long bit, bool value)
    {
        unsigned char mask = 1 << bit;
        if (value)
            m_flags |= mask;
        else
            m_flags &= ~mask;
    }
};
class c_tag_resource_control_datum {
public:
    __forceinline c_tag_resource_control_datum(bool cache, long h, c_tag_resource_cache_control_datum_info *o,
        s_tag_resource_control_datum *d, c_resource_buffer_handler *f)
        : m_internal_resource_handle(h), m_external_resource_handle(c_tag_resource_cache_internal_handle(h).m_external_resource_handle),
          is_optional(c_tag_resource_cache_internal_handle(h).m_is_optional), m_optional_caching_enabled(cache), m_datum_info(o), resource_datum(d), m_resource_datum_handler(f) {}
    int m_internal_resource_handle;
    long m_external_resource_handle;
    bool is_optional;
    unsigned char m_optional_caching_enabled;
    c_tag_resource_cache_control_datum_info *m_datum_info;
    s_tag_resource_control_datum *resource_datum;
    void set_state(e_tag_resource_control_datum_state state);
    bool always_required() const;
    __forceinline long get_absolute_internal_index() const { return m_internal_resource_handle & 0xffff; }
    long get_page_reservation() const;
    __forceinline long get_external_resource_handle() const { return m_external_resource_handle; }
    c_basic_buffer<void> get_cache_data();
    c_basic_buffer<void> try_to_get_optional_data();
    void *get_root_address();
    __forceinline bool active() const { return ((resource_datum->m_flags >> 1) & 1) != 0 || (resource_datum->m_flags & 4) != 0; }
    __forceinline bool not_required() const { return ((resource_datum->m_flags >> 1) & 1) == 0 && (resource_datum->m_flags & 8) != 0; }
    __forceinline bool unneeded() const { return !is_optional && ((resource_datum->m_flags >> 1) & 1) == 0 && (resource_datum->m_flags & 8) != 0; }
    __forceinline bool test_flag_5() const { return (resource_datum->m_flags & 0x20) != 0; }
    __forceinline bool test_flag(long bit) const { return resource_datum->test_flag(bit); }
    bool deferred() const;
    __forceinline void set_flag(long bit, bool value)
    {
        resource_datum->set_flag(bit, value);
    }
    c_resource_buffer_handler *m_resource_datum_handler;
};

#endif
