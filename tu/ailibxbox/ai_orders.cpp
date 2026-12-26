// ailibxbox/ai_orders.obj: from the records 0x20ed00 0x210be0 0x210c80 0x210c98
// @flags /TP /O2
// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z
// @address 0x21f540 ?__tls_set_g_bink_globals_allocator@@YAXPAX@Z
#include "cache/restricted_memory_regions.h"
#include "multithreading/thread_tls.h"
#include "ai/ai_orders.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory.h"
#include "cache/restricted_memory_registration.h"

// @address 0x1202060 bink_game_state
__declspec(thread) s_bink_shared_game_state *bink_game_state;

void __tls_set_g_bink_globals_allocator(void *new_address)
{
    bink_game_state = static_cast<s_bink_shared_game_state *>(new_address);
}


// Registers a member of field layout 1 (see c_restricted_memory::add_member) and publishes its
// per-thread address. One of a family of identical allocators that differ
// only in the layout index, the update callback and the thread-local pointer.






// @address 0x221420 ?reserve_memory@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_bink_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<> void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_bink_globals_allocator>::reserve_memory(const char *name, const char *type, unsigned int size, long alignment_bits)
{
  int member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size, 0, __tls_set_g_bink_globals_allocator, 0, 0);
  unsigned int offset = restricted_region_get_member_offset(k_game_state_shared_region, member_index);
  void *address = restricted_region_get_base_address(k_game_state_shared_region) + offset;
  int owner = get_current_thread_index();
  m_thread_id = owner;
  m_member_index = member_index;
  bink_game_state = static_cast<s_bink_shared_game_state *>(address);
  return restricted_region_get_base_address(k_game_state_shared_region) + restricted_region_get_member_offset(k_game_state_shared_region, member_index);
}
// @address 0x2214c0 ?allocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_bink_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_bink_globals_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}



// 0x210c98
// @address 0x2214d8 ?deallocate@?$t_restricted_allocation_manager@$00$0A@$0A@$1?__tls_set_g_bink_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_update_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_bink_globals_allocator>::deallocate(void *address)
{
    const long &member_index = +m_member_index;
    bink_game_state = 0;
    restricted_region_free_member(k_game_state_shared_region, member_index);
}
