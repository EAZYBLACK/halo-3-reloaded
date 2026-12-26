#ifndef TAG_FILES_TAG_RESOURCE_CONTROL_DATUM_H
#define TAG_FILES_TAG_RESOURCE_CONTROL_DATUM_H

#include "memory/basic_buffer.h"
#include "cache/tag_resource_cache_internal_handle.h"
#include "cache/tag_resource_cache_file_datum_handler.h"
#include "memory/data_types.h"
#include "cseries/cseries.h"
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
    __forceinline void initialize_for_new_map(c_tag_resource_cache_controller *cache_controller) { m_cache_controller = cache_controller; }
    __forceinline void dispose_from_old_map() { m_cache_controller = 0; }
};

enum e_tag_resource_control_datum_state
{
    _tag_resource_control_state_unready = 0,
    _tag_resource_control_state_reserved,
    _tag_resource_control_state_ready_to_fixup,
    _tag_resource_control_state_fixupped,
    _tag_resource_control_state_valid,
    k_number_of_tag_resource_control_states
};
// bits of s_tag_resource_control_datum::m_flags
enum e_tag_resource_control_datum_bit
{
    _tag_resource_control_failed_in_registration_bit = 0,
    _tag_resource_control_necessary_bit,
    _tag_resource_control_deferred_bit,
    _tag_resource_control_pending_bit,
    _tag_resource_control_tracked_externally_bit,
    _tag_resource_control_should_have_page_data_bit,
    _tag_resource_control_acquired_page_reservation_bit,
    _tag_resource_control_needs_byteswapping_bit
};

struct s_tag_resource_control_datum
{
    s_datum_header header;
    unsigned char m_flags;
    unsigned char m_state;
    long page_handle;
    __forceinline bool test_flag(long bit) const { return (m_flags & (1 << bit)) != 0; }
    __forceinline void set_flag(long bit, bool state)
    {
        unsigned char mask = 1 << bit;
        if (state)
            m_flags |= mask;
        else
            m_flags &= ~mask;
    }
};
class c_tag_resource_control_datum {
public:
    __forceinline c_tag_resource_control_datum(bool optional_caching_enabled, long resource_handle, c_tag_resource_cache_control_datum_info *datum_info,
        s_tag_resource_control_datum *resource_datum, c_resource_buffer_handler *resource_datum_handler)
        : m_internal_resource_handle(resource_handle), m_external_resource_handle(c_tag_resource_cache_internal_handle(resource_handle).m_external_resource_handle),
          m_is_optional(c_tag_resource_cache_internal_handle(resource_handle).m_is_optional), m_optional_caching_enabled(optional_caching_enabled), m_datum_info(datum_info), m_resource_datum(resource_datum), m_resource_datum_handler(resource_datum_handler) {}
    int m_internal_resource_handle;
    long m_external_resource_handle;
    bool m_is_optional;
    unsigned char m_optional_caching_enabled;
    c_tag_resource_cache_control_datum_info *m_datum_info;
    s_tag_resource_control_datum *m_resource_datum;
    void set_state(e_tag_resource_control_datum_state new_state);
    bool always_required() const;
    __forceinline long get_absolute_internal_index() const { return m_internal_resource_handle & 0xffff; }
    long get_desired_page_reservation() const;
    __forceinline long get_external_resource_handle() const { return m_external_resource_handle; }
    c_basic_buffer<void> get_optional_data();
    c_basic_buffer<void> try_to_get_optional_data();
    void *get_root_address();
    __forceinline bool active() const { return ((m_resource_datum->m_flags >> _tag_resource_control_necessary_bit) & 1) != 0 ||
        (m_resource_datum->m_flags & FLAG(_tag_resource_control_deferred_bit)) != 0; }
    __forceinline bool not_required() const { return ((m_resource_datum->m_flags >> _tag_resource_control_necessary_bit) & 1) == 0 &&
        (m_resource_datum->m_flags & FLAG(_tag_resource_control_pending_bit)) != 0; }
    __forceinline bool pending() const { return !m_is_optional && ((m_resource_datum->m_flags >> _tag_resource_control_necessary_bit) & 1) == 0 &&
        (m_resource_datum->m_flags & FLAG(_tag_resource_control_pending_bit)) != 0; }
    __forceinline bool should_have_page_data() const { return (m_resource_datum->m_flags & FLAG(_tag_resource_control_should_have_page_data_bit)) != 0; }
    __forceinline bool test_flag(long bit) const { return m_resource_datum->test_flag(bit); }
    bool deferred() const;
    __forceinline void set_flag(long bit, bool state)
    {
        m_resource_datum->set_flag(bit, state);
    }
    c_resource_buffer_handler *m_resource_datum_handler;
};

#endif
