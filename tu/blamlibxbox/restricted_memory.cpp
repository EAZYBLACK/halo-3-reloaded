// blamlibxbox/restricted_memory.obj: from the records 0x142210 0x142338 0x1d5488 0x1d54e8 0x1d5600 0x1d5708 0x1d5888 0x1d5a08 0x1d5b30 0x1d5be0 0x1d5cf0 0x1d5d50 0x1d6d48
// @flags /TP /O2 /J /Oc
#include "multithreading/synchronization_types.h"
#include "cseries/crt_xdk.h"
#include "multithreading/synchronization.h"

#include "cache/restricted_memory_registration.h"
#include <ppcintrinsics.h>

#include "multithreading/synchronized_value.h"
#include "cache/restricted_memory.h"
#include "multithreading/thread_tls.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_copy.h"
#include "cseries/pointer_utilities.h"
#include "cache/restricted_memory_regions.h"
#include "cseries/cseries.h"

// @address 0x946a8 ?internal_critical_section_enter@@YAXJ@Z

// If the index is valid, decrement its lock count and call the native
// critical-section release (read_write_lock.cpp has the same inline expansion).
static __forceinline void restricted_memory_critical_section_leave(long index)
{
    if (index != -1)
    {
        _InterlockedDecrement(&g_synch_globals.critical_section[index].lock_count.value);
        RtlLeaveCriticalSection(&g_synch_globals.critical_section[index].critical_section);
    }
}

// @address 0x1522e8 ?internal_critical_section_try_and_enter@@YA_NJ@Z
// @address 0x5b7a60 restricted_memory_copy_aligned_blocks
// @address 0x5b7df0 restricted_memory_copy_unaligned_blocks
// @address 0x152280 ?try_and_lock@c_restricted_section@@AAAPAXXZ
void *c_restricted_section::try_and_lock()
{
    void *result = 0;
    if (internal_critical_section_try_and_enter(m_external_lock)) {
        m_owner_thread = get_current_thread_index();
        result = m_address;
    }
    return result;
}

// @address 0x1e52e0 ?unlock@c_restricted_section@@AAAXXZ
void c_restricted_section::unlock()
{
    m_owner_thread = -1;
    restricted_memory_critical_section_leave(m_external_lock);
}

// @address 0x1e5340 ??0c_restricted_memory@@QAA@XZ
c_restricted_memory::c_restricted_memory()
    : m_mirror_read_in_progress(0), m_mirror_write_in_progress(0),
      m_mirror_write_position(0), m_mirror_read_position(0),
      m_alias_allowed(0), m_alias_count(0),
      m_primary_section(0), m_internal_flags(0), m_subsection_size(0), m_reserved_size(0),
      m_mirror_count(0), m_internal_lock(-1), m_registered_member_count(0),
      m_callbacks(0), m_primary_backup_memory(0), m_mirror_backup_memory(0)
{
    for (long mirror_index = 0; mirror_index < 4; mirror_index++) {
        m_mirrors[mirror_index].valid.set(0);
        m_mirrors[mirror_index].readable_flag.set(0);
        m_mirrors[mirror_index].writable_flag.set(0);
        m_mirrors[mirror_index].restricted_section = 0;
    }
}

// @address 0x1e5458 ?add_mirror@c_restricted_memory@@QAAXPAVc_restricted_section@@@Z
void c_restricted_memory::add_mirror(c_restricted_section *mirror_section)
{
    if (m_internal_lock != -1)
        internal_critical_section_enter(m_internal_lock);
    m_mirrors[m_mirror_count].restricted_section = mirror_section;
    m_mirrors[m_mirror_count].writable_flag.set(1);
    m_mirrors[m_mirror_count].valid.set(1);
    m_mirror_count++;
    restricted_memory_critical_section_leave(m_internal_lock);
}

// @address 0x1e5560 ?uninitialize@c_restricted_memory@@AAAXXZ
void c_restricted_memory::uninitialize()
{
  if ((m_internal_flags & FLAG(_initialized)) != 0) {
    m_primary_section = 0;
    if (m_primary_backup_memory) {
      VirtualFree(m_primary_backup_memory, m_subsection_size, 0x8000);
    }
    m_primary_backup_memory = 0;
    if (m_mirror_backup_memory) {
      VirtualFree(m_mirror_backup_memory, m_subsection_size, 0x8000);
    }
    m_mirror_backup_memory = 0;
    m_mirror_write_position.set(0);
    m_mirror_read_position.set(0);
    m_mirror_read_in_progress.set(0);
    m_mirror_write_in_progress.set(0);
    for (long mirror_index = 0; mirror_index < 4; mirror_index++) {
      m_mirrors[mirror_index].valid.set(0);
      m_mirrors[mirror_index].readable_flag.set(0);
      m_mirrors[mirror_index].writable_flag.set(0);
      m_mirrors[mirror_index].restricted_section = 0;
    }
    m_subsection_size = 0;
    m_mirror_count = 0;
    m_reserved_size = 0;
    m_callbacks = 0;
    m_internal_flags = 0;
  }
}

// @address 0x1e56e0 ?mirror_contents@c_restricted_memory@@QAA_NXZ
bool c_restricted_memory::mirror_contents()
{
    bool result = false;
    m_mirror_write_in_progress.set(1);
    long mirror_index = m_mirror_write_position.peek() % m_mirror_count;
    if (mirror_index != -1) {
        if (m_mirrors[mirror_index].restricted_section->try_and_lock() != 0) {
            unsigned char *writable;
            if (m_mirrors[mirror_index].readable_flag.peek() != 0) {
                writable = (unsigned char *)m_mirrors[mirror_index].restricted_section->m_address;
                for (unsigned long member_index = 0; member_index < m_registered_member_count; member_index++) {
                    if (m_registered_member[member_index].pre_overwrite)
                        m_registered_member[member_index].pre_overwrite(writable + m_registered_member[member_index].offset);
                }
            }
#if defined(HALO3_64BIT)
            unsigned int copy_size = m_subsection_size;
            if (m_reserved_size > 0) {
                copy_size = (m_reserved_size + 127u) & ~127u;
                if (copy_size < m_reserved_size || copy_size > m_subsection_size)
                    copy_size = m_subsection_size;
            }
            restricted_memory_copy_data_between_sections(m_mirrors[mirror_index].restricted_section->m_address, m_primary_section->m_address, copy_size);
#else
            restricted_memory_copy_data_between_sections(m_mirrors[mirror_index].restricted_section->m_address, m_primary_section->m_address, m_subsection_size);
#endif
            writable = (unsigned char *)m_mirrors[mirror_index].restricted_section->m_address;
            for (unsigned long member_index = 0; member_index < m_registered_member_count; member_index++) {
                if (m_registered_member[member_index].post_copy)
                    m_registered_member[member_index].post_copy(writable + m_registered_member[member_index].offset);
            }
            m_mirrors[mirror_index].readable_flag.set(1);
            m_mirrors[mirror_index].restricted_section->unlock();
            result = true;
        }
    }
    m_mirror_write_in_progress.set(0);
    return result;
}

// @address 0x1e5860 ?internal_lock_mirror@c_restricted_memory@@AAAPAX_N@Z
void *c_restricted_memory::internal_lock_mirror(bool wait_for_mirror)
{
    long mirror_index = m_mirror_read_position.peek() % m_mirror_count;
    void *result = m_mirrors[mirror_index].restricted_section->lock();
    if (result) {
        m_mirror_read_in_progress.set(1);
        long previous_valid = m_mirrors[mirror_index].readable_flag.set(0);
        if (previous_valid != 0) {
            m_mirror_write_position.increment();
            m_mirrors[mirror_index].readable_flag.set(0);
            set_user_addresses_internal((unsigned char *)result);
        } else {
            m_mirror_read_in_progress.set(0);
            m_mirrors[mirror_index].restricted_section->unlock();
            result = 0;
        }
    }
    return result;
}

// @address 0x1e5988 ?unlock_mirror_internal@c_restricted_memory@@AAAX_N@Z
void c_restricted_memory::unlock_mirror_internal(bool clear_user_addresses)
{
    m_mirror_read_in_progress.peek();
    long mirror_index = m_mirror_read_position.peek() % m_mirror_count;
    if (clear_user_addresses)
        clear_user_addresses_internal();
    m_mirrors[mirror_index].readable_flag.set(0);
    m_mirror_read_position.increment();
    m_mirror_read_in_progress.set(0);
    m_mirrors[mirror_index].restricted_section->unlock();
}

// Appends a field aligned to 1 << alignment_bits bytes and returns its index.
// @address 0x1e5a38 ?add_member@c_restricted_memory@@QAAJPBD0IJP6AXPAX@Z22@Z
long c_restricted_memory::add_member(const char *name, const char *type, unsigned int size, long alignment_bits,
                 field_proc_t construct, field_proc_t pre_overwrite, field_proc_t post_copy)
{
  unsigned int allocated_size = size;
  if (m_callbacks) {
    allocated_size = m_callbacks->filter_size_request(size);
  }
  int index = m_registered_member_count;
  unsigned int unaligned_offset = m_reserved_size;
  unsigned int mask = (unsigned int)((1i64 << alignment_bits) - 1);
  unsigned int offset = (unaligned_offset + mask) & ~mask;
  unsigned int padding = offset - unaligned_offset;
  m_reserved_size += padding + allocated_size;
  m_registered_member[index].offset = offset;
  m_registered_member[index].size = size;
  m_registered_member[index].construct = construct;
  m_registered_member[index].post_copy = post_copy;
  m_registered_member[index].pre_overwrite = pre_overwrite;
  m_registered_member[index].unaligned_offset = unaligned_offset;
  m_registered_member_count++;
  if (m_callbacks) {
    m_callbacks->handle_allocation(this, name, type, index, (unsigned char *)m_primary_section->get_address() + offset, size);
  }
  return index;
}

// Updates each registered member's user address. March 8296c938 has one index local.
// @address 0x1e5b48 ?set_user_addresses_internal@c_restricted_memory@@AAAXPAE@Z
void c_restricted_memory::set_user_addresses_internal(unsigned char *base_address)
{
  for (unsigned long member_index = 0; member_index < m_registered_member_count; member_index++) {
    if (m_registered_member[member_index].construct) {
      m_registered_member[member_index].construct(base_address + m_registered_member[member_index].offset);
    }
  }
}

// @address 0x1e5ba8 ?clear_user_addresses_internal@c_restricted_memory@@AAAXXZ
void c_restricted_memory::clear_user_addresses_internal()
{
    for (unsigned long member_index = 0; member_index < m_registered_member_count; member_index++)
    {
        s_registered_member *member = &m_registered_member[member_index];
        if (member->construct)
            member->construct(0);
    }
}


// @address 0x1e6ba0 ?restricted_region_unlock_primary@@YAXJ@Z
void restricted_region_unlock_primary(long index)
{
    c_restricted_memory *region = &g_restricted_regions[index];
    g_restricted_address[index] = 0;
    region->clear_user_addresses_internal();
    region->m_primary_section->unlock();
}
// @address 0x1523a8 restricted_memory_copy_data_between_sections
extern "C" void *restricted_memory_copy_data_between_sections(void *destination, const void *source, unsigned int size)
{
    unsigned int offset = (0 - address_from_pointer(destination)) & 127;
    char *dest = (char *)destination;
    const char *src = (const char *)source;
    unsigned int bulk;
    unsigned int tail;
    if (size < 0x100)
        return memcpy(destination, source, size);
    if (offset != 0) {
        memcpy(dest, src, offset);
        dest += offset;
        src += offset;
        size -= offset;
    }
    bulk = size & ~127u;
    tail = size & 127u;
    if ((address_from_pointer(src) & 15) != 0) {
        restricted_memory_copy_unaligned_blocks(dest, src, bulk);
        dest += bulk;
    } else {
        restricted_memory_copy_aligned_blocks(dest, src, bulk);
        dest += bulk;
    }
    const char *&source_cursor = src;
    source_cursor += bulk;
    if (tail != 0)
        memcpy(dest, src, tail);
    return destination;
}

