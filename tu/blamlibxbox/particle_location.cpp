#include "effects/particle_array_globals.h"
// blamlibxbox/particle_location.obj: from the records 0x1430b0 0x1434a0 0x14b4a0 0x2b64c0 0x2b6560
// @compiler xdk6130
// @flags /TP /O2
// @address 0x1201f8c g_particle_location_data_array
__declspec(thread) s_data_array *g_particle_location_data_array;
#include "tag_files/tag_groups.h"
#include "math/matrix_math_types.h"
#include <stdlib.h>
#include "tag_files/tag_types.h"
#include "cache/restricted_memory_regions.h"
#include "gpu_particle/particle_block.h"
#include "effects/particle_emitter.h"
#include "effects/particle_location.h"
#include "effects/particle_system.h"
#include "effects/particle_system_definitions.h"
#include "effects/effect_definitions.h"
#include "memory/data.h"
#include "gpu_particle/particle_emitter_gpu.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_registration.h"
#include "effects/particle_location_runtime_api.h"
#include "multithreading/thread_tls.h"
#include "cache/restricted_memory_regions_inline.h"
#include "cache/restricted_memory.h"
#include "effects/particle_states.h"
#include "math/matrix_math.h"
#include "memory/datum_index.h"
#include "memory/data_inline.h"
#include "cache/restricted_memory_region_members.h"
#include "effects/effect_globals_definition.h"
namespace {
struct c_particle_location_data_publisher {
    static __forceinline void publish(void *address)
    {
        data_set_new_base_address((s_data_array **)&g_particle_location_data_array, (s_data_array *)address);
    }
};
}


static __forceinline bool particle_location_test_long_flag(unsigned long flags, long bit)
{
    return (_rotl(flags, 32 - bit) & 1) != 0;
}
static __forceinline const c_particle_system_definition *get_location_system_definition(
    const c_particle_system *system)
{
    const effect_definition *effect =
        TAG_GET('effe', const effect_definition, system->m_definition_index);
    const s_particle_location_effect_event *event = &static_cast<const s_particle_location_effect_event *>(effect->events.address)[system->m_event_block_index];
    return &event->particle_systems[system->m_particle_system_definition_index];
}

// @address 0x8e6404 effect_globals
// @address 0x11bcbdc g_particle_location_last_allocation_succeeded
// 16 entries: indexed by the particle-system type byte shared with g_particle_system_last_allocation_succeeded,
// which exactly fills 0x119a434..0x119a444; all bytes are zero in the shipped image.
extern "C" { bool g_particle_location_last_allocation_succeeded[16]; }
static __forceinline c_particle_location *particle_location_get(long location_index)
{
    return &((c_particle_location *)g_particle_location_data_array->data)[datum_index_to_absolute_index(location_index)];
}
static __forceinline long particle_location_emitter_get_index(const c_particle_emitter *emitter)
{
    return (long)(emitter - ((c_particle_emitter *)((s_data_array *)g_particle_emitter_data)->data)) | ((long)emitter->m_identifier << 16);
}
static __forceinline void particle_location_add_emitter(c_particle_location *location, c_particle_emitter *emitter)
{
    long emitter_index = particle_location_emitter_get_index(emitter);
    emitter->m_next_sibling_index = -1;
    if (location->m_emitter_list_head == -1)
        location->m_emitter_list_head = emitter_index;
    if (location->m_emitter_list_tail != -1)
        datum_get<c_particle_emitter>(g_particle_emitter_data, location->m_emitter_list_tail)->m_next_sibling_index = emitter_index;
    location->m_emitter_list_tail = emitter_index;
}
// @address 0x153120 particle_location_create
extern "C" long particle_location_create(unsigned char priority, long parent_system_index, unsigned long random_seed)
{
    long result = -1;
    s_data_array *locations = (s_data_array *)g_particle_location_data_array;
    if (locations->actual_count + 1 <= effect_globals->component_holdbacks[_effect_holdback_type_particle_location].holdbacks[priority].m_budget) {
        result = datum_new((s_data_array *)g_particle_location_data_array);
        c_particle_location *location = particle_location_get(result);
        location->m_emitter_list_head = -1;
        location->m_emitter_list_tail = -1;
        location->m_next_sibling_index = -1;
        location->m_matrix = *global_identity4x3;
        location->velocity = *global_zero_vector3d;
        location->m_bounding_sphere_radius = 0.0f;
        location->m_flags = 0;
        location->m_lod_amount = 1.0f;
        location->m_parent_system_index = parent_system_index;
        location->m_random_seed = (unsigned char)random_seed;
        const c_particle_system *system = &((c_particle_system *)g_particle_system_data_array->data)[datum_index_to_absolute_index(parent_system_index)];
        const c_particle_system_definition *definition = get_location_system_definition(system);
        for (long i = 0; i < definition->get_emitter_count(); ++i) {
            long emitter_index = particle_emitter_new(system->m_priority, result, i);
            if (emitter_index != -1) {
                particle_location_add_emitter(location,
                    &((c_particle_emitter *)g_particle_emitter_data->data)[datum_index_to_absolute_index(emitter_index)]);
            }
        }
        g_particle_location_last_allocation_succeeded[priority] = true;
    } else {
        g_particle_location_last_allocation_succeeded[priority] = false;
    }
    return result;
}
// @address 0x153510 particle_location_pulse
extern "C" int particle_location_pulse(s_particle_location_datum *location, float delta_time, c_particle_state_list *particle_states)
{
    long count = 0;
    c_particle_system *system =
        &((c_particle_system *)g_particle_system_data_array->data)[datum_index_to_absolute_index(location->m_parent_system_index)];
    const c_particle_system_definition *definition = get_location_system_definition(system);
    bool flag = particle_location_test_long_flag(location->m_flags, c_particle_location::_location_passed_visibility_last_frame_bit) || !particle_location_test_long_flag(location->m_flags, c_particle_location::_location_failed_visibility_last_frame_bit);
    bool update_emitters = location->m_lod_amount > 0.0f
        && (flag || flag_test(definition->m_flags, c_particle_system_definition::_particle_system_continue_when_offscreen_bit));
    bool remove_emitters = location->m_lod_amount == 0.0f
        || (!flag && (definition->m_flags & FLAG(c_particle_system_definition::_particle_system_freeze_when_offscreen_bit)) == 0);
    long emitter_index = location->m_emitter_list_head;
    if (emitter_index != -1) {
        do {
            c_particle_emitter *emitter =
                &((c_particle_emitter *)((s_data_array *)g_particle_emitter_data)->data)[(unsigned short)emitter_index];
            if (update_emitters)
                count += particle_emitter_pulse(emitter, delta_time, particle_states);
            else if (remove_emitters)
                count -= particle_emitter_release_particles((c_particle_emitter *)emitter);
            emitter_index = emitter->m_next_sibling_index;
        } while (emitter_index != -1);
    }
    unsigned long flags = location->m_flags | FLAG(c_particle_location::_location_ever_pulsed_bit);
    location->m_flags = flags;
    if (!update_emitters)
        return count;
    if (!particle_location_test_long_flag(flags, c_particle_location::_location_bounding_sphere_initialized_bit)) {
        location->m_flags = flags | FLAG(c_particle_location::_location_bounding_sphere_initialized_bit);
        location->m_bounding_sphere_center = location->m_matrix.position;
        return count;
    }
    if (definition->get_coordinate_system() != 1) {
        float radius = location->m_bounding_sphere_radius;
        const real_point3d *sphere_center = &location->m_bounding_sphere_center;
        const real_point3d *sphere_point = &location->m_matrix.position;
        float sphere_dy = sphere_center->y - sphere_point->y;
        float sphere_dx = sphere_center->x - sphere_point->x;
        float sphere_dz = sphere_center->z - sphere_point->z;
        bool inside_sphere = true;
        if (sphere_dx * sphere_dx + sphere_dz * sphere_dz + sphere_dy * sphere_dy > radius * radius)
            inside_sphere = false;
        if (!inside_sphere) {
            real_vector3d offset;
            vector_from_points3d(&location->m_bounding_sphere_center, &location->m_matrix.position, &offset);
            float length = normalize3d(&offset);
            float scale = (length - radius) * 0.5f;
            point_from_line3d(&location->m_bounding_sphere_center, &offset, scale,
                &location->m_bounding_sphere_center);
            location->m_bounding_sphere_radius += scale;
        }
    }
    return count;
}
// @address 0x15b510 particle_location_destroy
extern "C" void particle_location_destroy(unsigned long location_index)
{
    c_particle_location *location = datum_get<c_particle_location>(g_particle_location_data_array, location_index);
    long emitter_index = location->m_emitter_list_head;
    while (emitter_index != -1)
    {
        c_particle_emitter *emitter = datum_get<c_particle_emitter>(g_particle_emitter_data, emitter_index);
        long next_emitter_index = emitter->m_next_sibling_index;
        particle_emitter_release_particles((c_particle_emitter *)emitter);
        long gpu_index = emitter->m_emitter_gpu_index;
        if (gpu_index != -1)
        {
            c_particle_emitter_gpu *gpu =
                &((c_particle_emitter_gpu *)particle_location_gpu_data_get()->data)[datum_index_to_absolute_index(gpu_index)];
            particle_emitter_gpu_row_destroy(gpu->m_row_head, true);
            gpu->m_row_head = -1;
            gpu->m_particle_count = 0;
            ::datum_delete((s_data_array *)particle_location_gpu_data_get(), gpu_index);
        }
        ::datum_delete((s_data_array *)g_particle_emitter_data, emitter_index);
        emitter_index = next_emitter_index;
    }
    ::datum_delete((s_data_array *)g_particle_location_data_array, location_index);
}
// @address 0x2cbe00 ?allocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_particle_location_data_array_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_location_data_array_allocator>::allocate(unsigned int size, const char *name)
{
    m_member_index = restricted_region_add_member<c_particle_location_data_publisher>(
        k_game_state_render_region, name, "", size, 0, __tls_set_g_particle_location_data_array_allocator, 0, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_render_region, m_member_index);
}
// @address 0x2cbea0 ?deallocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_particle_location_data_array_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_location_data_array_allocator>::deallocate(void *address)
{
    g_particle_location_data_array = 0;
    restricted_region_free_member(k_game_state_render_region, m_member_index);
}

t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_location_data_array_allocator> g_particle_location_data_array_allocator;

