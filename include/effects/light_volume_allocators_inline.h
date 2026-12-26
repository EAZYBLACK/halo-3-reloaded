#ifndef EFFECTS_LIGHT_VOLUME_ALLOCATORS_INLINE_H
#define EFFECTS_LIGHT_VOLUME_ALLOCATORS_INLINE_H

#include "effects/light_volume_allocators.h"
#include "effects/beams_globals.h"
#include "effects/beams.h"
#include "effects/particle.h"
#include "cache/restricted_memory_registration.h"
#include "cache/restricted_memory_regions_inline.h"
#include "memory/data.h"
#include "multithreading/thread_tls.h"

template<> __forceinline void *t_restricted_allocation_manager<k_game_state_render_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_light_volume_location_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    m_member_index = restricted_region_register_member(k_game_state_render_region, name, type, size, alignment_bits, __tls_set_g_light_volume_location_allocator, 0, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_render_region, m_member_index);
}

template<> __forceinline void *t_restricted_allocation_manager<k_game_state_render_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_light_volume_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    m_member_index = restricted_region_register_member(k_game_state_render_region, name, type, size, alignment_bits, __tls_set_g_light_volume_allocator, 0, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_render_region, m_member_index);
}

namespace {
static __forceinline long beams_restricted_region_add_member(const char *name, const char *type,
    unsigned int size, long alignment_bits, field_proc_t set_address, s_data_array **data_array)
{
    long member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_render_region], name, type, size,
        alignment_bits, set_address, 0, 0);
    void *address = restricted_region_get_member_address(k_game_state_render_region, member_index);
    data_set_new_base_address(data_array, (s_data_array *)address);
    return member_index;
}
}

template<> __forceinline void *t_restricted_allocation_manager<k_game_state_render_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_beam_system_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment_bits)
{
    m_member_index = beams_restricted_region_add_member(name, type, size, alignment_bits,
        __tls_set_g_beam_system_allocator, &g_beam_system_data);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_render_region, m_member_index);
}

#endif // EFFECTS_LIGHT_VOLUME_ALLOCATORS_INLINE_H
