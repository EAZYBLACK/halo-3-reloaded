// blamlibxbox/particle.obj: from the records 0x146298 0x146438 0x149478 0x2b37b0 0x2b3b50 0x2b3c50 0x2b6580 0x2b6598 0x2b6620 0x2b6638 0x2b6698 0x2b66e8 0x2b6700 0x2b6760 0x2b6878 0x2b6918
#include "effects/particle_array_globals.h"
#include "effects/effect_runtime_storage.h"
// @address 0x1201f90 g_light_volume_system_data
__declspec(thread) s_data_array *g_light_volume_system_data;
// @address 0x1201ff4 g_light_volume_location_data
__declspec(thread) s_data_array *g_light_volume_location_data;
// @address 0x1202014 g_light_volume_data
__declspec(thread) s_data_array *g_light_volume_data;
// @address 0x1201fe4 g_light_volume_gpu_data
__declspec(thread) s_data_array *g_light_volume_gpu_data;
// @address 0x8e6404 effect_globals
// @flags /TP /O2
#include "memory/data_types.h"
#include "multithreading/thread_tls.h"
#include "tag_files/tag_index.h"
#include "tag_files/tag_types.h"
#include "objects/object_reference_types.h"
// @address 0x2cbec0 ?__tls_set_g_light_volume_system_allocator@@YAXPAX@Z
#include <math.h>
#include <new>
#include "math/matrix_math.h"
#include <ppcintrinsics.h>
#include "cache/restricted_memory_regions.h"
#include "cache/restricted_memory.h"
#include "scenario/scenario.h"
#include "sound/game_sound.h"
#include "gpu_particle/particle_block.h"
#include "effects/particle.h"
#include "effects/particle_emitter.h"
#include "effects/particle_system.h"
#include "effects/particle_system_definitions.h"
#include "effects/light_volume_types.h"
#include "effects/light_volume_definition_types.h"
#include "gpu_particle/light_volume_gpu.h"
#include "memory/data.h"
#include "effects/light_volume_states.h"
#include "game/materials.h"
#include "math/real_math_globals.h"
#include "cache/cache_files.h"
#include "gpu_particle/contrail_gpu.h"
#include "gpu_particle/gpu_particle_globals.h"
#include "cache/cache_file_globals.h"
#include "tag_files/tag_groups.h"
#include "cache/restricted_memory_layout.h"
#include "effects/effect_pending_pool.h"
#include "effects/particle_globals.h"
// @address 0x11bcbe4 g_light_volume_location_last_allocation_succeeded
// @address 0x11bcbe8 g_light_volume_last_allocation_succeeded
extern "C" {
bool g_light_volume_location_last_allocation_succeeded[4];
bool g_light_volume_last_allocation_succeeded[4];
}

#include "effects/particle_location_runtime_types.h"
#include "effects/beam_types.h"
#include "effects/particle_movement_internals.h"
#include "effects/effect_globals_definition.h"
#include "effects/particle_definitions.h"
#include "effects/particle_states.h"
#include "math/random_math_range.h"
#include "memory/datum_index.h"
#include "sound/game_sound_types.h"
#include "effects/material_effect_types.h"
#include "effects/material_effects.h"
#include "effects/effects.h"

struct s_particle_impact_effect
{
    real_point3d collision_point;
    real_vector3d collision_forward;
    real_vector3d collision_normal;
    c_global_material_type material_type;
};

// @address 0xa53820 g_effect_reverse_event_queue
#include "multithreading/interlocked_slist_push.h"

static __forceinline c_light_volume *light_volume_get(long index)
{
    return &((c_light_volume *)((s_data_array *)g_light_volume_data)->data)[(unsigned short)index];
}
static __forceinline void light_volume_set_uninitialized(float *value)
{
    *(unsigned long *)value = 0xffffffff;
}
static __forceinline float light_volume_real_random(unsigned long *seed)
{
    random_seed_next(seed);
    return (float)(*seed >> 16) * 1.5259022e-05f;
}


// @address 0x156308 ?light_volume_location_create@@YAJEJPAUs_light_volume_spawn_parameters@@J@Z
long light_volume_location_create(unsigned char priority, long parent_index, s_light_volume_spawn_parameters *matrix, long random_seed)
{
    long result = -1;
    if ((unsigned long)(g_light_volume_location_data->actual_count + 1) <=
        effect_globals->component_holdbacks[_effect_holdback_type_light_volume_location].holdbacks[priority].m_budget) {
        long location_index = datum_new(g_light_volume_location_data);
        c_light_volume *previous = 0;
        long i = 0;
        c_light_volume_location *location = &((c_light_volume_location *)g_light_volume_location_data->data)[(unsigned short)location_index];
        location->m_next_sibling_index = -1;
        location->m_parent_system_index = parent_index;
        location->m_first_light_volume_index = -1;
        location->m_origin = matrix->matrix.position;
        location->m_direction = matrix->matrix.forward;
        c_light_volume_system_definition *definition = (c_light_volume_system_definition *)
            global_tag_instances[datum_index_to_absolute_index(((c_light_volume_system *)
                ((s_data_array *)g_light_volume_system_data)->data)[(unsigned short)parent_index].m_definition_index)].definition;
        if (definition->m_light_volumes.count() > 0) {
            do {
                long light_volume_index = light_volume_create(priority, location_index, i, random_seed);
                if (light_volume_index != -1) {
                    if (previous)
                        previous->m_next_sibling_index = light_volume_index;
                    else
                        location->m_first_light_volume_index = light_volume_index;
                    previous = light_volume_get(light_volume_index);
                }
                ++i;
            } while (i < definition->m_light_volumes.count());
        }
        g_light_volume_location_last_allocation_succeeded[priority] = true;
        result = location_index;
    } else {
        g_light_volume_location_last_allocation_succeeded[priority] = false;
    }
    return result;
}

// @address 0x1564a8 ?light_volume_create@@YAJEJJK@Z
long light_volume_create(unsigned char priority, long parent_index, long definition_block_index, unsigned long random_seed)
{
    long result = -1;
    if (((s_data_array *)g_light_volume_data)->actual_count + 1 <=
        effect_globals->component_holdbacks[_effect_holdback_type_light_volume].holdbacks[priority].m_budget) {
        long index = datum_new((s_data_array *)g_light_volume_data);
        c_light_volume *light_volume = light_volume_get(index);
        light_volume->m_parent_location_index = parent_index;
        light_volume->m_next_sibling_index = -1;
        light_volume->m_definition_block_index = definition_block_index;
        light_volume->m_flags = 0;
        light_volume_set_uninitialized(&light_volume->m_length);
        light_volume_set_uninitialized(&light_volume->m_offset);
        light_volume_set_uninitialized(&light_volume->m_profile_density);
        light_volume_set_uninitialized(&light_volume->m_profile_length);
        light_volume->m_random_seed_starter = random_seed;
        for (long i = 0; i < 2; ++i)
            light_volume->m_random_seed[i] = light_volume_real_random(&light_volume->m_random_seed_starter);
        light_volume->m_light_volume_gpu_index = light_volume_gpu_create(priority, index);
        if (light_volume->m_light_volume_gpu_index == -1) {
            light_volume_destroy(index);
            index = -1;
        }
        g_light_volume_last_allocation_succeeded[priority] = true;
        result = index;
    } else {
        g_light_volume_last_allocation_succeeded[priority] = false;
    }
    return result;
}

void __tls_set_g_light_volume_system_allocator(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_light_volume_system_data, (s_data_array *)new_address);
}


// @address 0x2cbed8 light_volume_system_initialize_for_map
extern "C" void light_volume_system_initialize_for_map(void)
{
    data_make_valid((s_data_array *)g_light_volume_system_data);
    data_make_valid(g_light_volume_location_data);
    data_make_valid((s_data_array *)g_light_volume_data);
    light_volume_gpu_initialize_shaders();
    data_make_valid((s_data_array *)g_light_volume_gpu_data);
    data_make_valid((s_data_array *)g_light_volume_gpu_row_data);
}


// Registers a relocatable block as a member of field layout 2 (see
// c_restricted_memory::add_member), fixes up its pointers in this thread's copy of the layout
// (data_set_new_base_address, which also publishes it through a thread-local handle) and
// returns its per-thread address. One of a family of identical allocators that
// differ only in the layout index, the update callback and the handle.

// @address 0x2cbf60 __tls_set_g_light_volume_location_allocator
void __tls_set_g_light_volume_location_allocator(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_light_volume_location_data, (s_data_array *)new_address);
}

// @address 0x2cbf78 light_volume_location_destroy
extern "C" void light_volume_location_destroy(int datum_index)
{
    c_light_volume_location *datum =
        datum_get<c_light_volume_location>(g_light_volume_location_data, datum_index);

    if (datum->m_first_light_volume_index != -1)
        light_volume_destroy(datum->m_first_light_volume_index);
    if (datum->m_next_sibling_index != -1)
        light_volume_location_destroy(datum->m_next_sibling_index);
    ::datum_delete((s_data_array *)g_light_volume_location_data, datum_index);
}

// @address 0x2cbfd8 light_volume_location_add_sibling
void light_volume_location_add_sibling(c_light_volume_location *node, int sibling_index)
{
    while (node->m_next_sibling_index != -1)
        node = &((c_light_volume_location *)g_light_volume_location_data->data)
            [datum_index_to_absolute_index(node->m_next_sibling_index)];
    node->m_next_sibling_index = sibling_index;
}

// @address 0x2cc028 __tls_set_g_light_volume_allocator
void __tls_set_g_light_volume_allocator(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_light_volume_data, (s_data_array *)new_address);
}

// @address 0x2cc040 light_volume_destroy
void light_volume_destroy(int datum_index)
{
    c_light_volume *light_volume = light_volume_get(datum_index);

    if (light_volume->m_light_volume_gpu_index != -1)
        light_volume_gpu_destroy(light_volume->m_light_volume_gpu_index);
    if (light_volume->m_next_sibling_index != -1)
        light_volume_destroy(light_volume->m_next_sibling_index);
    ::datum_delete((s_data_array *)g_light_volume_data, datum_index);
}

// The owning unit still exports the legacy C entry point.

// @address 0x2cc270 ?allocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_light_volume_system_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_light_volume_system_allocator>::allocate(unsigned int size, const char *name)
{
  int member_index = g_restricted_regions[k_game_state_render_region].add_member(name, "", size, 0, __tls_set_g_light_volume_system_allocator, 0, 0);
  unsigned int offset = g_restricted_regions[k_game_state_render_region].get_member_offset(member_index);
  data_set_new_base_address((s_data_array **)&g_light_volume_system_data, (s_data_array *)(g_restricted_address[k_game_state_render_region] + offset));
  m_member_index = member_index;
  m_thread_id = get_current_thread_index();
  return g_restricted_address[k_game_state_render_region] + g_restricted_regions[k_game_state_render_region].get_member_offset(member_index);
}


// @address 0x2cc310 ?deallocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_light_volume_system_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_light_volume_system_allocator>::deallocate(void *address)
{
  g_light_volume_system_data = 0;
  restricted_region_free_member(k_game_state_render_region, m_member_index);
}

class c_particle;

// @address 0x1594e8 effect_new_attached_from_particle
extern "C" void effect_new_attached_from_particle(c_tag_index definition_index, long particle_datum_index, unsigned char scale_a_index, unsigned char scale_b_index,
    const real_point3d *position, const real_vector3d *forward, const real_vector3d *normal,
    float scale_a, float scale_b, const unsigned short *location)
{
    s_effect_pool_node *node = (s_effect_pool_node *)InterlockedPopEntrySList(&g_effect_reverse_event_queue.free_list);
    __lwsync();
    if (node != 0) {
        s_spawn_effect_from_particle *payload = &node->creation;
        node->definition_index = definition_index;
        node->reserved = 0;
        payload->position = *position;
        payload->forward = *forward;
        payload->normal = *normal;
        payload->scale_a = scale_a;
        payload->scale_b = scale_b;
        payload->parent_particle_datum_index = particle_datum_index;
        payload->scale_a_index = scale_a_index;
        payload->scale_b_index = scale_b_index;
        payload->location = *(const s_location *)location;
        normalize3d_with_default(&payload->forward, global_down3d);
        __lwsync();
        InterlockedPushEntrySList(&g_effect_reverse_event_queue.pending, node);
    }
}
// @address 0x2c9490 ?spawn_sound@c_particle@@ABAXPBUs_particle_attachment@@PBVc_particle_collision_event@@@Z
void c_particle::spawn_sound(const s_particle_attachment *attachment, const c_particle_collision_event *) const
{
    struct {
        s_sound_location sound;
        s_location loc;
    } frame;
    // match: 0x2c9490: binding velocity first makes the copies use the rotation address and derive velocity at -24.
    const real_vector3d *velocity = global_zero_vector3d;
    const real_quaternion *rotation = global_identity_quaternion;
    frame.sound.position = m_position;
    frame.sound.orientation = *rotation;
    frame.sound.translational_velocity = *velocity;
    scenario_location_from_point(&frame.loc, &frame.sound.position);
    float magnitude = sqrtf(m_velocity.i * m_velocity.i + m_velocity.j * m_velocity.j + m_velocity.k * m_velocity.k) - 0.5f;
    float volume = magnitude > 0.0f ? (magnitude < 1.0f ? magnitude : 1.0f) : 0.0f;
    unattached_impulse_sound_new(attachment->m_tag_reference.index, &frame.sound, volume);
}

extern "C" {
// @address 0x8e6484 c_light_volume_states::x_force_used_states
}
// @address 0x2cc0a0 light_volume_render
extern "C" void light_volume_render(c_light_volume *light_volume)
{
    c_light_volume_states states;
    states.m_light_volume_system = 0;
    states.m_light_volume_location = 0;
    states.m_light_volume = 0;
    states.m_state_values[c_light_volume_states::_invalid] = 0.0f;
    states.m_valid_states = 0x200;
    states.m_used_states = c_light_volume_states::x_force_used_states;
    light_volume_states_set_system(&states,
        &((c_light_volume_system *)((s_data_array *)g_light_volume_system_data)->data)[
            (unsigned short)((c_light_volume_location *)g_light_volume_location_data->data)[(unsigned short)light_volume->m_parent_location_index].m_parent_system_index]);
    c_light_volume_location *location = &((c_light_volume_location *)g_light_volume_location_data->data)[(unsigned short)light_volume->m_parent_location_index];
    if (location != states.m_light_volume_location) {
        states.m_light_volume_location = location;
        light_volume_states_update_states(&states, 0);
    }
    if (light_volume != states.m_light_volume) {
        unsigned long valid = states.m_valid_states;
        states.m_light_volume = light_volume;
        states.m_valid_states = valid & ~0x30;
        light_volume_states_update_states(&states, 0x30);
    }
    ((const c_light_volume_gpu *)((s_data_array *)g_light_volume_gpu_data)->data)
        [datum_index_to_absolute_index(light_volume->m_light_volume_gpu_index)].render(
        &states);
}

static __forceinline c_global_material_type particle_material_from_index(short index)
{
    c_global_material_type material;
    material.m_index = index;
    return material;
}

// @address 0x2c9590 particle_spawn_material_effect
extern "C" void particle_spawn_material_effect(c_particle *particle, s_particle_attachment *attachment,
    s_particle_impact_effect *event_info, long sweetener_size)
{
    s_location location;
    long material_effect_values[7];
    scenario_location_from_point(&location, &particle->m_position);
    if (event_info)
    {
        short target_material_index = event_info->material_type.m_index;
        float magnitude = sqrtf(particle->m_velocity.j * particle->m_velocity.j + particle->m_velocity.i * particle->m_velocity.i +
            particle->m_velocity.k * particle->m_velocity.k) - 0.5f;
        float intensity = magnitude > 0.0f ? (magnitude < 1.0f ? magnitude : 1.0f) : 0.0f;
        const real_vector3d *direction = &event_info->collision_normal;
        const real_vector3d *normal = &event_info->collision_forward;
        material_effect_find_effects(false, &event_info->collision_point, attachment->m_tag_reference.index,
            k_global_material_type_invalid, particle_material_from_index(target_material_index), true, _material_effect_collision_small,
            (e_sweetener_size)sweetener_size, material_effect_values);
        material_effect_create_effects(material_effect_values, &event_info->collision_point, normal, direction, &location, 0);
        material_effect_create_sounds(material_effect_values, &event_info->collision_point, normal, direction, (const long *)&location, -1, intensity);
    }
}


// @address 0x2c90f0 particle_play_attachments
extern "C" void particle_play_attachments(const c_particle *particle, long type, long particle_index,
    const c_particle_collision_event *event_info, const c_particle_state_list *particle_states)
{
    const s_data_array *emitters = (const s_data_array *)g_particle_emitter_data;
    const s_data_array *locations = (const s_data_array *)g_particle_location_data_array;
    const s_data_array *particles = (const s_data_array *)g_particle_system_data_array;
    const c_particle_emitter *emitter = &((c_particle_emitter *)emitters->data)[(particle->m_parent_emitter_index & 0xffffUL)];
    const c_particle_location *location = &((c_particle_location *)locations->data)[(emitter->m_parent_location_index & 0xffffUL)];
    const c_particle_system *part = &((c_particle_system *)particles->data)[(location->m_parent_system_index & 0xffffUL)];
    const effect_definition *tag = (const effect_definition *)
        global_tag_instances[datum_index_to_absolute_index(part->m_definition_index)].definition;
    const c_particle_system_definition *group = &((const s_particle_movement_effect_event *)tag->events.address)[part->m_event_block_index]
        .particle_systems[part->m_particle_system_definition_index];
    const s_particle_collision_effect *def;
    if (group->get_particle_definition_index() != -1)
        def = (const s_particle_collision_effect *)
            global_tag_instances[datum_index_to_absolute_index(group->get_particle_definition_index())].definition;
    else
        def = 0;
    float zero = 0.0f;
    for (long count = 0; (unsigned)count < def->count; count++) {
        const s_particle_attachment *entry = &def->entries[count];
        if (type == (long)entry->m_type) {
            long owner = entry->m_tag_reference.index;
            if (owner != -1) {
                unsigned long group_tag = g_cache_file_globals.tags_header->groups[global_tag_instances[(short)owner].group_index].group_tags[0];
                if (group_tag != 0x65666665) {
                    if (group_tag != 0x666f6f74) {
                        particle->spawn_sound(entry, event_info);
                    } else {
                        particle_spawn_material_effect((c_particle *)particle, (s_particle_attachment *)entry,
                            (s_particle_impact_effect *)event_info, !(bool)((def->flags >> 4) & 1) ? -1 : _small_sweetener);
                    }
                } else {
                    const real_point3d *position;
                    const real_vector3d *direction;
                    const real_vector3d *velocity;
                    if (event_info) {
                        position = &event_info->m_collision_point;
                        direction = &event_info->m_collision_forward;
                        velocity = &event_info->m_collision_normal;
                    } else {
                        position = &particle->m_position;
                        direction = &particle->m_velocity;
                        velocity = &global_identity4x3->up;
                    }
                    unsigned char flag_a = entry->m_primary_scale;
                    float scale_a = zero;
                    float scale_b = zero;
                    if (((1 << flag_a) & 0xffefffff) != 0)
                        scale_a = particle_states->get_state_value(flag_a);
                    unsigned char flag_b = entry->m_secondary_scale;
                    if (((1 << flag_b) & 0xffefffff) != 0)
                        scale_b = particle_states->get_state_value(flag_b);
                    long effect_storage;
                    c_tag_index *effect = new (&effect_storage) c_tag_index(owner);
                    effect_new_attached_from_particle(*effect, particle_index, flag_a, flag_b, position, direction, velocity,
                        scale_a, scale_b, (const unsigned short *)&part->m_location);
                }
            }
        }
    }
}

t_particle_restricted_allocation_manager g_memory_pool_allocator;

