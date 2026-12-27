// @address 0x12020a8 g_chud_widget_data
// blamlibxbox/restricted_memory_regions.obj: from the records 0x9cd60 0x9cdc8 0x1d6b10 0x1d6bb0 0x1d6c70 0x1d6ce0 0x1d6da8 0x1d6e40 0x44dc90 0x44dd30 0x44dd48 0x44de80 0x44de90 0x44df30 0x44dfd0 0x44dfe8 0x472d98
// @flags /TP /O2 /Oc
#include "cache/restricted_memory_regions_externs.h"
#include "interface/chud/chud_widget_data.h"
#include "interface/chud/chud.h"
#include "cseries/crt_xdk.h"
#include "multithreading/thread_tls.h"
#include <ppcintrinsics.h>
#include "multithreading/synchronization.h"
#include "cache/restricted_memory_regions.h"
#include "render/camera_fx_settings.h"
typedef unsigned int uint;
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory.h"
#include "multithreading/synchronization_inline.h"
#include "cache/restricted_memory_registration.h"
#include "cache/restricted_memory_regions_inline.h"

// @address 0x1e5340 ??0c_restricted_memory@@QAA@XZ
// @address 0x1e5560 ?uninitialize@c_restricted_memory@@AAAXXZ
// @address 0x233de8 ??1s_mirror_slot@c_restricted_memory@@QAA@XZ
// @address 0x233de8 ??1s_registered_member@c_restricted_memory@@QAA@XZ

__forceinline c_restricted_memory::~c_restricted_memory()
{
    uninitialize();
}

// March 829691f0: destruction enters the region lock before uninitialization.
__forceinline void c_restricted_memory::destroy()
{
    if (m_internal_lock != -1)
        internal_critical_section_enter(m_internal_lock);
    uninitialize();
    internal_critical_section_leave(m_internal_lock);
}

// @address 0x1201e30 g_restricted_address
__declspec(thread) char *g_restricted_address[k_total_restricted_memory_regions];
// @address 0x1201e44 g_restricted_alias
__declspec(thread) bool g_restricted_alias[5];

/* natural 0x9cd60: no March name or pairing is available. */
// @address 0xacb40 restricted_region_primary_locked_for_current_thread
extern "C" bool restricted_region_primary_locked_for_current_thread(int index)
{
    return g_restricted_address[index] != 0 && !restricted_region_mirror_locked_for_current_thread(index);
}

// @address 0xacba8 ?mirror_locked_for_current_thread@c_restricted_memory@@QAA_NXZ
bool c_restricted_memory::mirror_locked_for_current_thread()
{
    bool result = false;
    if (m_mirror_count > 0)
    {
        long mirror_index = m_mirror_read_position.peek() % m_mirror_count;
        result = m_mirrors[mirror_index].restricted_section->locked_for_current_thread();
    }
    return result;
}

bool restricted_region_mirror_locked_for_current_thread(long index)
{
    return g_restricted_regions[index].mirror_locked_for_current_thread();
}
void restricted_region_destroy(long index)
{
    g_restricted_regions[index].destroy();
}
void restricted_region_free_member(long index, long member_index)
{
    g_restricted_regions[index].free_member(member_index);
}
void restricted_region_lock_primary(long index)
{
    void *base_address = g_restricted_regions[index].lock_primary();
    g_restricted_address[index] = reinterpret_cast<char *>(base_address);
}
// @address 0x1e6b38 ?restricted_region_try_and_lock_primary@@YA_NJ@Z
bool restricted_region_try_and_lock_primary(long index)
{
    void *address = g_restricted_regions[index].try_and_lock_primary();
    g_restricted_address[index] = static_cast<char *>(address);
    return address != 0;
}

void restricted_region_add_alias(long index)
{
    g_restricted_address[index] = reinterpret_cast<char *>(g_restricted_regions[index].add_alias());
    g_restricted_alias[index] = true;
}
void restricted_region_remove_alias(long index)
{
    g_restricted_regions[index].remove_alias();
    g_restricted_address[index] = 0;
    g_restricted_alias[index] = false;
}

namespace {
static __forceinline void *restricted_memory_regions_get_member_address(long region, long member)
{
    char *base = restricted_region_get_base_address(region);
    uint offset = g_restricted_regions[region].get_member_offset(member);
    return base + offset;
}
static __forceinline long restricted_memory_regions_add_member_region3(const char *name, const char *type, uint size, long alignment_bits)
{
    long member = restricted_memory_register_member(&g_restricted_regions[k_game_state_shared_region], name, type, size, alignment_bits,
        __tls_set_g_scripted_exposure_game_globals_allocator, 0, 0);
    restricted_camera_fx_set_address(restricted_memory_regions_get_member_address(k_game_state_shared_region, member));
    return member;
}
}
// @address 0x464aa8 ?reserve_memory@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_scripted_exposure_game_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0), &__tls_set_g_scripted_exposure_game_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x464aa8: value range assumption guides branch lowering
    __assume(alignment_bits == 0);
    m_member_index = restricted_memory_regions_add_member_region3(name, type, size, alignment_bits);
    m_thread_id = get_current_thread_index();
    return restricted_memory_regions_get_member_address(k_game_state_shared_region, m_member_index);
}
// @address 0x464b48 ?allocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_scripted_exposure_game_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_scripted_exposure_game_globals_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}
// @address 0x464b60 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_scripted_exposure_game_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_scripted_exposure_game_globals_allocator>::deallocate(void *address)
{
    restricted_camera_fx_set_address(0);
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}
// @address 0x464d48 ?reserve_memory@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_render_game_globals_allocator@@YAXPAX@Z@@QAAPAXPBD0IJ@Z
template<>
void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_render_game_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    // match: 0x464d48: value range assumption guides branch lowering
    __assume(alignment_bits == 0);
    long member = restricted_memory_register_member(&g_restricted_regions[k_game_state_render_region], name, type, size, alignment_bits,
        __tls_set_g_render_game_globals_allocator, 0, 0);
    render_game_globals_set_address(restricted_memory_regions_get_member_address(k_game_state_render_region, member));
    m_member_index = member;
    m_thread_id = get_current_thread_index();
    return restricted_memory_regions_get_member_address(k_game_state_render_region, m_member_index);
}
/* natural 0x44de80: sets thread-local address for region 2. */
// @address 0x464c98 __tls_set_g_render_game_globals_allocator
void __tls_set_g_render_game_globals_allocator(void *new_address)
{
    render_game_globals_set_address(new_address);
}
// @address 0x464ca8 ?initialize@s_render_game_state@@SAXXZ
void s_render_game_state::initialize()
{
    render_game_globals_set_address(g_render_game_globals_allocator.reserve_memory("render game globals", 0, sizeof(s_render_game_state), 0));
}
// @address 0x464de8 ?allocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_render_game_globals_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<>
void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_render_game_globals_allocator>::allocate(unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}
// @address 0x464e00 ?deallocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_render_game_globals_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_render_game_globals_allocator>::deallocate(void *address)
{
    render_game_globals_set_address(0);
    restricted_region_free_member(k_game_state_render_region, m_member_index);
}
/* natural 0x472d98: clears the thread's slot, then frees region 3 member. */
// @address 0x489d10 ?deallocate@?$t_restricted_allocation_manager@$02$0A@$0A@$1?__tls_set_g_user_widget_allocator_0@@YAXPAX@Z@@UAAXPAX@Z
template<>
void t_restricted_allocation_manager<k_game_state_shared_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_user_widget_allocator_0>::deallocate(void *allocation)
{
    g_chud_widget_data[0] = 0;
    restricted_region_free_member(k_game_state_shared_region, m_member_index);
}

c_restricted_memory g_restricted_regions[k_total_restricted_memory_regions];
render_game_globals_allocation_manager g_render_game_globals_allocator;


