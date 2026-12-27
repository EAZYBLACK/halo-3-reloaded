// blamlibxbox/physical_memory_map.obj: from the records 0x1ac768 0x1ac878 0x1ac948 0x1acad0
// @flags /TP /O2 /Oc
// @address 0x1bc858 physical_memory_stage_pop
// @address 0x1bc928 ?_physical_memory_malloc@@YAPAXW4memory_stage@@PBDJK1J@Z
// @address 0x1bcab0 physical_memory_system_malloc
#include "cache/physical_memory_map.h"
#include "memory/physical_memory_map_types.h"
// @address 0x7fbf98 physical_memory_globals
physical_globals physical_memory_globals;

#include "cseries/xdk_memory.h"
#include "cseries/cseries.h"
#include "memory/physical_memory_map.h"
// @address 0x59fed0 XPhysicalProtect
// @address 0x59fe40 XPhysicalAlloc
// @address 0x5b46e8 XMemGetPageSize
static __forceinline s_physical_memory_stage *physical_memory_get_current_stage() {
    return &physical_memory_globals.stages[physical_memory_globals.current_stage];
}
static __forceinline void physical_memory_push_stage() {
    long old_stage = physical_memory_globals.current_stage;
    long next_stage = old_stage + 1;
    physical_memory_globals.stages[next_stage] = physical_memory_globals.stages[old_stage];
    physical_memory_globals.current_stage = next_stage;
}

// @address 0x1bc748 physical_memory_resize_region_initialize
void physical_memory_resize_region_initialize(void) {
    physical_memory_push_stage();
    if (physical_memory_globals.listener)
        physical_memory_globals.listener->initialize_resize_buffer(physical_memory_current_stage_buffer());
    physical_memory_push_stage();
}

void physical_memory_stage_pop(long stage) {
    c_basic_buffer<void> old_buffer = physical_memory_current_stage_buffer();
    --physical_memory_globals.current_stage;
    if (stage != _memory_stage_resize_locked) {
        c_basic_buffer<void> new_buffer = physical_memory_current_stage_buffer();
        if ((unsigned long)(physical_memory_globals.current_stage - 3) <= 2) {
            if (physical_memory_globals.listener) {
                physical_memory_globals.listener->resize_no_fail(old_buffer, new_buffer);
            }
        }
    }
}

void * _physical_memory_malloc(enum memory_stage stage, char const * name, long size, unsigned long flags, char const * file, long line) {
    void *result = 0;
    s_physical_memory_stage *current_stage = physical_memory_get_current_stage();
    unsigned long allocation_size = (size + 65535) & 0xffff0000;
    if (allocation_size > 0) {
        c_basic_buffer<void> old_buffer = physical_memory_current_stage_buffer();
        unsigned long begin = current_stage->low_address;
        unsigned long end = current_stage->high_address;
        unsigned long physical_address = 0;
        unsigned char from_beginning = ((~flags >> _physical_memory_internal_fixed_address_bit) & 1);
        if (from_beginning) {
            unsigned long next = begin + allocation_size;
            if (next <= end) {
                current_stage->low_address = next;
                physical_address = begin;
            }
        } else {
            unsigned long next = end - allocation_size;
            if (next >= begin) {
                current_stage->high_address = next;
                physical_address = next;
            }
        }
        if (physical_address) result = physical_memory_map_physical_address(physical_address);
        if (result) {
            c_basic_buffer<void> new_buffer = physical_memory_current_stage_buffer();
            if ((unsigned long)(physical_memory_globals.current_stage - 3) <= 2) {
                if (physical_memory_globals.listener) {
                    physical_memory_globals.listener->resize_no_fail(old_buffer, new_buffer);
                }
            }
            XPhysicalProtect(result, allocation_size, 4);
        }
    } else {
        result = current_stage->next_available_zero_allocation++;
    }
    if (result) {
        ++current_stage->allocation_count;
        if (flags & FLAG(_physical_memory_internal_fixed_address_bit)) ++current_stage->fixed_address_allocation_count;
    }
    return result;
}

// The size and address only ever have these values, so the original compiler built them in.
void physical_memory_system_malloc(unsigned long size, void *expected_address, unsigned long memory_protection)
{
  unsigned long page_size;
  unsigned long page_flags;

#if !defined(_XBOX) || defined(__clang__)
  page_size = XMemGetPageSize(physical_memory_map_physical_address(0x05470000));
#else
  page_size = XMemGetPageSize((const void *)0xa5470000);
#endif
  if (page_size == 0x1000) {
    page_flags = 0;
  } else if (page_size == 0x10000) {
    page_flags = 0x20000000;
  } else if (page_size == 0x1000000) {
    page_flags = 0x80000000;
  } else {
    page_flags = 0;
  }
  XPhysicalAlloc(0x1a790000,0x5470000,0,page_flags | 4);
  return;
}
