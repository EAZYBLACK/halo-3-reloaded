// blamlibxbox/breakable_surfaces.obj: from the records 0x9e468 0x9e520 0xf0240 0x115bf8 0x229ae0 0x229b08 0x229ba8 0x229bf0 0x229c58 0x229c70 0x229d98 0x229e70 0x22a230 0x22a6b0 0x22aa38 0x22ae28 0x22afb0 0x22b078 0x22b590 0x22b628 0x22b760 0x22b810 0x22b888 0x22baa0 0x22bbd0 0x22bcb8 0x22bde8 0x22bf40 0x22c3c8 0x22c618 0x22cc80 0x22cd88 0x22cf40 0x22d0e0 0x22d180 0x22d198 0x22d278
#include "structures/structure_bsp_tag.h"
#include "rasterizer/rasterizer_state_globals.h"
#include "render_methods/render_method_submit_globals.h"
#include "physics/breakable_surface_event_data.h"
#include <stddef.h>
#include "rasterizer/rasterizer_render_targets.h"
#include "rasterizer/rasterizer_main_globals.h"
#include "memory/tls_globals.h"
#include "multithreading/thread_tls.h"
#include "math/real_math_bounds_storage.h"
#include "objects/damage_data.h"
#include "memory/tls_data_arrays.h"
#include "math/real_math_types.h"
#include "tag_files/tag_index.h"
#include "math/real_math.h"
#include "math/matrix_math_types.h"
#include "memory/static_arrays.h"
#include "memory/data_types.h"
#include "tag_files/tag_types.h"
#include "game/game_time_types.h"
#include <string.h>
#include <math.h>
#include <ppcintrinsics.h>
#include <vectorintrinsics.h>
#include "tag_files/tag_groups.h"
#include "cseries/cseries.h"
#include "game/game_globals.h"
#include "game/materials_definitions.h"
#include "cache/restricted_memory_regions.h"
#include "sound/game_sound.h"
#include "objects/damage.h"
#include "physics/breakable_surfaces.h"
#include "physics/breakable_surface_types.h"
#include "physics/havok.h"
#include "scenario/scenario_soft_ceilings.h"
#include "phys/phys_base.h"
#include "physics/havok_utilities.h"
#include "scenario/scenario.h"
#include "physics/soft_ceiling_plane_sphere_types.h"
#include "physics/rasterizer_vertex_transparent_types.h"
#include "physics/soft_ceiling_triangle_types.h"
#include "physics/soft_ceiling_group_types.h"
#include "units/bipeds.h"
#include "math/matrix_math.h"
#include "memory/data.h"
#include "scenario/scenario_tag.h"
#include "cache/restricted_memory.h"
#include "bitmaps/bitmap_data.h"
#include "objects/object_datum.h"
#include "structures/structure_runtime_resources.h"
#include "cache/restricted_memory_regions_inline.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "physics/collision_bsp_cache_types.h"
#include "structures/structure_instanced_geometry_definition.h"
#include "sound/game_sound_types.h"
#include "structures/structure_instanced_geometry.h"
#include "physics/breakable_surface_globals.h"
#include "physics/collisions_breakable_surface_types.h"
#include "physics/collision_materials.h"
#include "rasterizer/rasterizer_implicit_geometry.h"
#include "math/random_math.h"
#include "physics/breakable_surface_event_types.h"
#include "physics/breakable_surface_allocators.h"
#include "scenario/cluster_reference_helpers.h"
#include "cache/restricted_memory_layout.h"
#include "cache/restricted_memory_registration.h"
#include "rasterizer/simple_hash_table.h"
#include "math/real_math_functions.h"
#include "physics/breakable_surface_key.h"
#include "phys/phys_bvh_vm.h"
#include "phys/phys_bvh_sphere_query.h"
#include "cseries/crt_xdk.h"
#include "rasterizer/rasterizer_textures_cache.h"
#include "rasterizer/rasterizer.h"
#include "bitmaps/bitmap_group.h"
#include "bitmaps/bitmap_group_definitions.h"
#include "physics/breakable_surface_definition.h"
#include "rasterizer/rasterizer_stencil.h"
#include "objects/damage_effect_definitions.h"
#include "physics/soft_ceiling_design_types.h"
#include "effects/breakable_surface_effects.h"
#include "memory/datum_index.h"
#include "math/random_math_range.h"
#include "math/integer_math.h"
#include "physics/collision_surface_types.h"

// @flags /TP /O2 /Oc
// @address 0x1201f4c g_breakable_surface_event_data
extern "C" {
__declspec(thread) s_data_array *g_breakable_surface_event_data;
}
// @address 0x7e67ac k_null_rectangle3d_storage
// @address 0xae300 ?breakable_surface_get_surface_set_count@@YAJJJ@Z
// @address 0x23a690 ?__tls_set_g_breakable_surface_globals_allocator@@YAXPAX@Z
// @address 0x23a948 breakable_surfaces_dispose_from_old_structure_bsp


// @address 0x1201eac g_breakable_surface_globals
extern "C" {
__declspec(thread) void *g_breakable_surface_globals;
}

// @address 0x7e6bf8 g_rasterizer_sampler_filter_modes
// @address 0x1a5df8 rasterizer_device_set_sampler_filter_modes


struct s_breakable_surfaces_dispose_iterator
{
    s_breakable_surface_set_broken_event *event;
    s_data_iterator iterator;
};


template <long count> struct c_breakable_surfaces_static_flags;

template <long count> struct c_breakable_surfaces_static_flags {
    unsigned long bits[(count + 31) / 32];
    __forceinline void set(long index, bool value)
    {
        unsigned long mask = 1UL << (index & 31);
        long word_index = index >> 5;
        if (value)
            bits[word_index] |= mask;
        else
            bits[word_index] &= ~mask;
    }
    __forceinline bool test(long index) const { unsigned long mask = 1UL << (index & 31); return (mask & bits[index >> 5]) != 0; }
};

struct s_breakable_surface_hash {
    short buckets[1024];
    c_additive_hash<1024, 4096, 1, 0>::data_t elements[4096];
    short element_count;
    short bucket_mask;
};

struct s_breakable_surface_sound_location {
    s_sound_location sound;
    s_location location;
};

namespace {
struct s_surface_fill_stack_item {
    short surface_index;
    short neighbor_surface_index;
    unsigned short edge_index;
    bool first_element;
    bool edge_reversed;
    collision_edge *edge;
    collision_surface *surface;
    collision_surface *neighbor_surface;
    __forceinline void initialize(long index, bool is_root) { surface_index = (short)index; first_element = is_root; }
};
struct s_breakable_surfaces_traversal_stack {
    long count;
    s_surface_fill_stack_item frames[1024];
    __forceinline s_surface_fill_stack_item &top() { return frames[count - 1]; }
    __forceinline s_surface_fill_stack_item &push() { return frames[count++]; }
    __forceinline void pop() { --count; }
    __forceinline void push_surface(long surface_index, bool root) {
        long index = count++;
        frames[index].initialize(surface_index, root);
    }
};
}

long breakable_surface_get_surface_set_count(long structure_bsp_index, long instanced_geometry_instance_index)
{
    int result = 0;
    structure_bsp *definition =
        (structure_bsp *)
            global_tag_instances[datum_index_to_absolute_index(((scenario_structure_bsp_reference
                *)global_scenario->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index)]
                .definition;
    if (instanced_geometry_instance_index == -1)
        return definition->breakable_surface_sets.count;
    if (instanced_geometry_instance_index >= 0 && instanced_geometry_instance_index < definition->instanced_geometry_instances.count) {
        structure_instanced_geometry_instance *variant = &((structure_instanced_geometry_instance
            *)definition->instanced_geometry_instances.address)[instanced_geometry_instance_index];
        result = ((structure_instanced_geometry_definition
            *)g_collision_bsp_cache.users[get_current_thread_index()].entries[structure_bsp_index].data)[variant->definition_block_index].breakable_surface_sets.count;
    }
    return result;
}

void __tls_set_g_breakable_surface_globals_allocator(void *new_address)
{
    g_breakable_surface_globals = new_address;
}


// @address 0xae248 ?breakable_surface_get_first_set@@YAPAUs_breakable_surface_set@@JJ@Z
struct s_breakable_surface_set * breakable_surface_get_first_set(long structure_bsp_index, long instanced_geometry_instance_index)
{
    s_breakable_surface_set *result = 0;
    s_breakable_surface_globals *globals = (s_breakable_surface_globals *)g_breakable_surface_globals;
    if ((globals->initialized_bsp_indices & (1 << structure_bsp_index)) != 0 && breakable_surface_get_surface_set_count(structure_bsp_index, instanced_geometry_instance_index) > 0) {
        short entry_index = instanced_geometry_instance_index == -1
            ? globals->structure_first_breakable_surface_set_index[structure_bsp_index]
            : globals->instance_first_breakable_surface_set_index[structure_bsp_index][instanced_geometry_instance_index];
        if (entry_index != -1)
            result = &globals->breakable_surface_sets[entry_index];
    }
    return result;
}


// @address 0x23a6b8 ?breakable_surfaces_initialize@@YAXXZ
void breakable_surfaces_initialize(void)
{
    g_breakable_surface_globals = (char *)g_breakable_surface_globals_allocator.reserve_memory("breakable surface breakable_surface_globals", 0,
        0x3ce18, 0);
    g_breakable_surface_event_data = data_new("breakable surface set broken events", 0x40, 0x464, 0, (c_allocation_base
        *)&g_breakable_surface_set_broken_event_allocator);
    s_breakable_surface_globals *globals = (s_breakable_surface_globals *)g_breakable_surface_globals;
    globals->enabled = 1;
    globals->reset_everything_on_bsp_dispose = 0;
}

// @address 0x23a758 breakable_surfaces_dispose
void breakable_surfaces_dispose(void)
{
    data_dispose(g_breakable_surface_event_data);
    g_breakable_surface_event_data = 0;
}


// @address 0x23a7a0 breakable_surfaces_initialize_for_new_map
void breakable_surfaces_initialize_for_new_map(void)
{
    s_data_array *data = g_breakable_surface_event_data;
    data->valid = 1;
    data_delete_all(data);
    breakable_surfaces_reset();
    data_delete_all(g_breakable_surface_event_data);
    s_breakable_surface_globals *globals = (s_breakable_surface_globals *)g_breakable_surface_globals;
    globals->next_breakable_surface_set_index = 0;
    globals->initialized_bsp_indices = 0;
}

// @address 0x23a808 breakable_surfaces_dispose_from_old_map
void breakable_surfaces_dispose_from_old_map(void)
{
    g_breakable_surface_event_data->valid = 0;
}

// 0x229c70
static __forceinline long breakable_surfaces_bsp_surface_set_count(long slot_index)
{
    structure_bsp *definition =
        (structure_bsp *)tag_get('sbsp', ((scenario_structure_bsp_reference
            *)global_scenario->structure_bsp_references.address)[slot_index].structure_bsp.index);
    return definition->breakable_surface_sets.count;
}

// @address 0x23a820 ?breakable_surfaces_initialize_for_new_structure_bsp@@YAXK@Z
void breakable_surfaces_initialize_for_new_structure_bsp(unsigned long activating_structure_bsp_mask)
{
    for (long slot_index = 0; slot_index < 16; slot_index++) {
        if ((activating_structure_bsp_mask & (1 << slot_index)) && !((1 << slot_index) & ((s_breakable_surface_globals
            *)g_breakable_surface_globals)->initialized_bsp_indices)) {
            long count = breakable_surfaces_bsp_surface_set_count(slot_index);
            if (count == 0) {
                ((s_breakable_surface_globals *)g_breakable_surface_globals)->structure_first_breakable_surface_set_index[slot_index] = -1;
            } else {
                ((s_breakable_surface_globals *)g_breakable_surface_globals)->structure_first_breakable_surface_set_index[slot_index] =
                    (short)((s_breakable_surface_globals *)g_breakable_surface_globals)->next_breakable_surface_set_index;
                ((s_breakable_surface_globals *)g_breakable_surface_globals)->next_breakable_surface_set_index += count;
            }
            for (long variant_index = 0; variant_index < 4096; variant_index++) {
                long count = breakable_surface_get_surface_set_count(slot_index, variant_index);
                if (count == 0) {
                    ((s_breakable_surface_globals *)g_breakable_surface_globals)->instance_first_breakable_surface_set_index[slot_index][variant_index] = -1;
                } else {
                    ((s_breakable_surface_globals *)g_breakable_surface_globals)->instance_first_breakable_surface_set_index[slot_index][variant_index] =
                        (short)((s_breakable_surface_globals *)g_breakable_surface_globals)->next_breakable_surface_set_index;
                    ((s_breakable_surface_globals *)g_breakable_surface_globals)->next_breakable_surface_set_index += count;
                }
            }
            ((s_breakable_surface_globals *)g_breakable_surface_globals)->initialized_bsp_indices |= 1 << slot_index;
        }
    }
}


namespace {


static __forceinline void breakable_surfaces_set_visited(unsigned long *flags, long index, bool value)
{
    unsigned long mask = 1UL << (index & 31);
    long word_index = index >> 5;
    if (value)
        flags[word_index] |= mask;
    else
        flags[word_index] &= ~mask;
}
static __forceinline bool breakable_surfaces_test_visited(const unsigned long *flags, long index)
{
    unsigned long mask = 1UL << (index & 31);
    return (mask & flags[index >> 5]) != 0;
}
}

static __forceinline c_breakable_surfaces_static_flags<256> *breakable_surfaces_get_surface_flags(long slot_index, long variant_index, long set_index)
{
    structure_bsp *definition = (structure_bsp *)global_tag_instances[
        datum_index_to_absolute_index(((scenario_structure_bsp_reference
            *)global_scenario->structure_bsp_references.address)[slot_index].structure_bsp.index)].definition;
    if (variant_index == -1)
        return &((c_breakable_surfaces_static_flags<256> *)definition->breakable_surface_sets.address)[set_index];
    structure_instanced_geometry_definition *instances = (structure_instanced_geometry_definition
        *)g_collision_bsp_cache.users[get_current_thread_index()].entries[slot_index].data;
    return &((c_breakable_surfaces_static_flags<256> *)instances[((structure_instanced_geometry_instance
        *)definition->instanced_geometry_instances.address)[variant_index].definition_block_index].breakable_surface_sets.address)[set_index];
}

// @address 0x23ade0 breakable_surfaces_find_support_surfaces
extern "C" void breakable_surfaces_find_support_surfaces(long structure_bsp_index, long instance_geometry_index,
    long breakable_surface_set_index, long seed_surface_index, collision_bsp *bsp, long *supported_surface_count, long *supported_surface_indices)
{
    c_breakable_surfaces_static_flags<256> *set_flags = breakable_surfaces_get_surface_flags(structure_bsp_index, instance_geometry_index, breakable_surface_set_index);
    s_breakable_surfaces_traversal_stack stack;
    c_breakable_surfaces_static_flags<32768> visited;
    long collision_surface_count = bsp->surfaces.count;
    *supported_surface_count = 0;
    memset(&visited, 0, ((collision_surface_count + 31) >> 5) * sizeof(unsigned long));
    stack.count = 0;
    stack.push().surface_index = (short)seed_surface_index;
    stack.top().first_element = true;
    for (;;) {
        stack.top().surface = &((collision_surface *)bsp->surfaces.address)[stack.top().surface_index];
        stack.top().edge_index = stack.top().surface->first_edge_index;
        bool extant = (set_flags->bits[stack.top().surface->breakable_surface_index >> 5] & (1UL << (stack.top().surface->breakable_surface_index &
        31))) != 0;
        visited.bits[stack.top().surface_index >> 5] |= 1UL << (stack.top().surface_index & 31);
        if (extant) {
            if (*supported_surface_count < 1024) {
                long index = (*supported_surface_count)++;
                supported_surface_indices[index] = stack.top().surface_index;
            }
        }
        for (;;) {
            stack.top().edge = &((collision_edge *)bsp->edges.address)[stack.top().edge_index];
            stack.top().edge_reversed = stack.top().edge->surface_indices[1] == stack.top().surface_index;
            stack.top().neighbor_surface_index = stack.top().edge->surface_indices[!stack.top().edge_reversed];
            if (!breakable_surfaces_test_visited(visited.bits, stack.top().neighbor_surface_index)) {
                stack.top().neighbor_surface = &((collision_surface *)bsp->surfaces.address)[stack.top().neighbor_surface_index];
                if (stack.top().neighbor_surface->breakable_surface_set_index == breakable_surface_set_index) {
                    stack.push_surface(stack.top().neighbor_surface_index, false);
                    break;
                }
            }
            stack.top().edge_index = stack.top().edge->edge_indices[stack.top().edge_reversed];
            while (stack.top().edge_index == stack.top().surface->first_edge_index) {
                if (stack.top().first_element)
                return;
                stack.pop();
                stack.top().edge_index = stack.top().edge->edge_indices[stack.top().edge_reversed];
            }
        }
    }
}


// @address 0x23b260 breakable_surfaces_find_supported_surfaces
extern "C" void breakable_surfaces_find_supported_surfaces(s_breakable_surface_set *breakable_surface_set, long breakable_surface_set_index, long seed_surface_index,
    collision_bsp *bsp, unsigned long *supported_bit_vector)
{
    s_breakable_surfaces_traversal_stack stack;
    stack.count = 0;
    stack.push().surface_index = (short)seed_surface_index;
    stack.top().first_element = true;
    for (;;) {
        stack.top().surface = &((collision_surface *)bsp->surfaces.address)[stack.top().surface_index];
        stack.top().edge_index = stack.top().surface->first_edge_index;
        breakable_surfaces_set_visited(supported_bit_vector, stack.top().surface_index, true);
        for (;;) {
            stack.top().edge = &((collision_edge *)bsp->edges.address)[stack.top().edge_index];
            stack.top().edge_reversed = stack.top().edge->surface_indices[1] == stack.top().surface_index;
            stack.top().neighbor_surface_index = stack.top().edge->surface_indices[!stack.top().edge_reversed];
            if (!breakable_surfaces_test_visited(supported_bit_vector, stack.top().neighbor_surface_index)) {
                stack.top().neighbor_surface = &((collision_surface *)bsp->surfaces.address)[stack.top().neighbor_surface_index];
                if (stack.top().neighbor_surface->breakable_surface_set_index == breakable_surface_set_index &&
                breakable_surface_set->extant_flags.test(stack.top().neighbor_surface->breakable_surface_index)) {
                    stack.push_surface(stack.top().neighbor_surface_index, false);
                    break;
                }
            }
            stack.top().edge_index = stack.top().edge->edge_indices[stack.top().edge_reversed];
            while (stack.top().edge_index == stack.top().surface->first_edge_index) {
                if (stack.top().first_element)
                return;
                stack.pop();
                stack.top().edge_index = stack.top().edge->edge_indices[stack.top().edge_reversed];
            }
        }
    }
}

// 0x22b590
void breakable_surfaces_reset(void)
{
    ((s_breakable_surface_globals *)g_breakable_surface_globals)->breakable_surface_sets.set_all(s_breakable_surface_set());
    ((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decal_last_index = -1;
    ((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decal_next_index = 0;
}

// 0x22b628
// @address 0x23c1d8 breakable_surface_valid
unsigned char breakable_surface_valid(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index, long breakable_surface_index, long surface_index)
{
    const collision_bsp *table = 0;
    bool result = false;
    if (instanced_geometry_instance_index == -1) {
        table = g_collision_bsp_cache.thread_users[get_current_thread_index()].collision_bsps[structure_bsp_index];
    } else {
        structure_bsp *definition =
            (structure_bsp *)
                global_tag_instances[datum_index_to_absolute_index(((scenario_structure_bsp_reference
                    *)global_scenario->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index)]
                    .definition;
        if (instanced_geometry_instance_index >= 0 && instanced_geometry_instance_index < definition->instanced_geometry_instances.count)
            table = &((structure_instanced_geometry_definition *)g_collision_bsp_cache.users[get_current_thread_index()]
                    .entries[structure_bsp_index]
                    .data)[((structure_instanced_geometry_instance
                        *)definition->instanced_geometry_instances.address)[instanced_geometry_instance_index].definition_block_index]
                         .bsp;
    }
    if (table != 0 && (surface_index >= 0 && surface_index < table->surfaces.count)) {
        collision_surface *set = &((collision_surface *)table->surfaces.address)[surface_index];
        if ((set->flags & FLAG(_collision_surface_breakable_bit)) && set->breakable_surface_set_index == breakable_surface_set_index && set->breakable_surface_index == breakable_surface_index)
            result = true;
    }
    return result;
}

static __forceinline s_breakable_surface_set *breakable_surface_get_set(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index)
{
    s_breakable_surface_set *first = ::breakable_surface_get_first_set(structure_bsp_index, instanced_geometry_instance_index);
    return first ? &first[breakable_surface_set_index] : 0;
}

// 0x22b760
bool breakable_surface_extant(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index, long breakable_surface_index)
{
    s_breakable_surface_set *set = breakable_surface_get_set(structure_bsp_index, instanced_geometry_instance_index, breakable_surface_set_index);
    return set && global_structure_bsp_is_active(structure_bsp_index) && set->extant_flags.test(breakable_surface_index);
}

// 0x22b810
// @address 0x23c3c0 breakable_surface_flags_internal_set
void breakable_surface_flags_internal_set(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index, long breakable_surface_index, long surface_value)
{
    s_breakable_surface_globals *globals = (s_breakable_surface_globals *)g_breakable_surface_globals;
    if (globals->enabled) {
        s_breakable_surface_set *set = breakable_surface_get_set(structure_bsp_index, instanced_geometry_instance_index, breakable_surface_set_index);
        if (set) {
            unsigned long *flags = set->extant_flags.get_writeable_bits_direct();
            flags[breakable_surface_index >> 5] &= ~(1UL << (breakable_surface_index & 31));
            globals->havok_geometry_dirty = 1;
        }
    }
}


static __forceinline s_breakable_surface_set_broken_event *breakable_surfaces_event_get(long index)
{
    return &((s_breakable_surface_set_broken_event *)g_breakable_surface_event_data->data)[datum_index_to_absolute_index(index)];
}
// 0x229d98
void breakable_surfaces_dispose_from_old_structure_bsp(unsigned long deactivating_structure_bsp_mask)
{
    if (((s_breakable_surface_globals *)g_breakable_surface_globals)->reset_everything_on_bsp_dispose) {
        breakable_surfaces_initialize_for_new_map();
        ((s_breakable_surface_globals *)g_breakable_surface_globals)->reset_everything_on_bsp_dispose = 0;
    }
    s_breakable_surfaces_dispose_iterator iterator;
    iterator.iterator.absolute_index = -1;
    iterator.iterator.index = -1;
    iterator.iterator.data = g_breakable_surface_event_data;
    iterator.event = (s_breakable_surface_set_broken_event *)data_iterator_next(&iterator.iterator);
    while (iterator.event != 0) {
        if (((1 << iterator.event->structure_bsp_index) & deactivating_structure_bsp_mask) != 0) {
            s_breakable_surface_set *entry = ::breakable_surface_get_first_set(iterator.event->structure_bsp_index, iterator.event->instanced_geometry_instance_index);
            if (entry)
                entry = &entry[iterator.event->breakable_surface_set_index];
            ::datum_delete(g_breakable_surface_event_data, iterator.iterator.index);
            entry->broken_event_index = -1;
        }
        iterator.event = (s_breakable_surface_set_broken_event *)data_iterator_next(&iterator.iterator);
    }
}
// @address 0x23c438 breakable_surface_effect_queue
extern "C" void breakable_surface_effect_queue(const real_point3d *origin, const real_vector3d *impact_vector,
    const s_location *location, long structure_bsp_index, long instanced_geometry_instance_index,
    long breakable_surface_set_index, long breakable_surface_index, long seed_surface_index)
{
    s_breakable_surface_set *set = breakable_surface_get_set(structure_bsp_index, instanced_geometry_instance_index, breakable_surface_set_index);
    if (set) {
        long previous = set->broken_event_index;
        if (previous == -1 || breakable_surfaces_event_get(previous)->game_time != game_time_globals->time) {
            if (g_breakable_surface_event_data->actual_count < 64) {
                structure_bsp *definition = (structure_bsp *)global_tag_instances[
                    datum_index_to_absolute_index(((scenario_structure_bsp_reference
                        *)global_scenario->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index)].definition;
                long event_index = datum_new(g_breakable_surface_event_data);
                set->broken_event_index = event_index;
                s_breakable_surface_set_broken_event *event = breakable_surfaces_event_get(event_index);
                unsigned long *flags = event->broken_surfaces_flags;
                unsigned long mask = 1 << (breakable_surface_index & 31);
                event->seed_surface_index = seed_surface_index;
                event->location = *location;
                event->next_broken_event_index = previous;
                event->structure_bsp_index = (char)structure_bsp_index;
                event->instanced_geometry_instance_index = (short)instanced_geometry_instance_index;
                event->breakable_surface_set_index = breakable_surface_set_index;
                event->game_time = game_time_globals->time;
                flags[breakable_surface_index >> 5] |= mask;
                if (instanced_geometry_instance_index != -1) {
                    const real_matrix4x3 *matrix = &((structure_instanced_geometry_instance
                        *)definition->instanced_geometry_instances.address)[instanced_geometry_instance_index].world_transform;
                    matrix4x3_inverse_transform_point(matrix, origin, &event->origin);
                    matrix4x3_inverse_transform_vector(matrix, impact_vector, &event->impact_vector);
                } else {
                    event->origin = *origin;
                    event->impact_vector = *impact_vector;
                }
                normalize3d(&event->impact_vector);
            }
        }
        if (set->broken_event_index != -1) {
            unsigned long *flags = breakable_surfaces_event_get(set->broken_event_index)->broken_surfaces_flags;
            flags[breakable_surface_index >> 5] |= 1 << (breakable_surface_index & 31);
        }
    }
}

// @address 0x23c650 distributed_client_breakable_surface_damage_effect
extern "C" void distributed_client_breakable_surface_damage_effect(long structure_bsp_index, long instanced_geometry_instance_index, long seed_surface_index, const real_point3d *epicenter,
    const s_location *location)
{
    const collision_bsp *table;
    if (instanced_geometry_instance_index == -1) {
        table = g_collision_bsp_cache.thread_users[get_current_thread_index()].collision_bsps[structure_bsp_index];
    } else {
        structure_bsp *definition =
            (structure_bsp *)
                global_tag_instances[datum_index_to_absolute_index(((scenario_structure_bsp_reference
                    *)global_scenario->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index)]
                    .definition;
        table = &((structure_instanced_geometry_definition *)g_collision_bsp_cache.users[get_current_thread_index()]
                .entries[structure_bsp_index]
                .data)[((structure_instanced_geometry_instance *)definition->instanced_geometry_instances.address)[instanced_geometry_instance_index].definition_block_index]
                     .bsp;
    }
    collision_surface *record = &((collision_surface *)table->surfaces.address)[seed_surface_index];
    if (((s_breakable_surface_globals *)g_breakable_surface_globals)->enabled) {
        breakable_surface_effect_queue(epicenter, 0, location, structure_bsp_index, instanced_geometry_instance_index, record->breakable_surface_set_index,
            record->breakable_surface_index, seed_surface_index);
    }
}

// 0x22bbd0
// @address 0x23c780 is_surfaces_shortest_edge
unsigned char is_surfaces_shortest_edge(collision_bsp *bsp, long surface_index, long test_edge_index)
{
    long nearest_edge = -1;
    float nearest_distance_squared = 3.4028234663852886e+38f;
    long first_edge = ((collision_surface *)bsp->surfaces.address)[surface_index].first_edge_index;
    long current_edge = first_edge;
    do {
        collision_edge *edge = &((collision_edge *)bsp->edges.address)[current_edge];
        real_point3d *start = &((collision_vertex *)bsp->vertices.address)[edge->vertex_indices[0]].point;
        real_point3d *end = &((collision_vertex *)bsp->vertices.address)[edge->vertex_indices[1]].point;
        float dx = end->x - start->x;
        float dy = end->y - start->y;
        float dz = end->z - start->z;
        float distance_squared = dx * dx;
        distance_squared += dz * dz;
        distance_squared += dy * dy;
        bool side = edge->surface_indices[1] == surface_index;
        if (!(distance_squared >= nearest_distance_squared)) {
            nearest_edge = current_edge;
            nearest_distance_squared = distance_squared;
        }
        current_edge = edge->edge_indices[side];
    } while (current_edge != first_edge);
    return test_edge_index == nearest_edge;
}

// 0x22bcb8
// @address 0x23c868 breakle_surface_impact_decal_allocate
long breakle_surface_impact_decal_allocate(void)
{
    long slot_index = ((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decal_next_index;
    if (((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decal_last_index == -1) {
        ((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decal_next_index = 1;
        ((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decal_last_index = 0;
        return slot_index;
    }
    if (slot_index != ((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decal_last_index) {
        ((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decal_next_index = (slot_index + 1) % 127;
        return slot_index;
    }
    s_breakable_surface_impact_decal *slot = &((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decals[slot_index];
    s_breakable_surface_set *entry = ::breakable_surface_get_first_set(slot->structure_bsp_index, slot->instance_geometry_index);
    if (entry)
        entry += slot->breakable_surface_set_index;
    for (long index = 0; index < 16; index++) {
        if (entry->impact_decal_indices[index] == slot_index)
            entry->impact_decal_indices[index] = -1;
    }
    ((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decal_next_index = (((s_breakable_surface_globals
        *)g_breakable_surface_globals)->impact_decal_next_index + 1) % 127;
    ((s_breakable_surface_globals *)g_breakable_surface_globals)->impact_decal_last_index = ((s_breakable_surface_globals
        *)g_breakable_surface_globals)->impact_decal_next_index;
    return slot_index;
}


// @address 0x23d830 breakable_surface_get_collision_bsp
real_matrix4x3 *breakable_surface_get_collision_bsp(long structure_bsp_index, long instanced_geometry_instance_index, const void **transform)
{
    structure_bsp *definition =
        (structure_bsp *)
            global_tag_instances[datum_index_to_absolute_index(((scenario_structure_bsp_reference
                *)global_scenario->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index)]
                .definition;
    if (instanced_geometry_instance_index != -1) {
        structure_instanced_geometry_instance *node = &((structure_instanced_geometry_instance
            *)definition->instanced_geometry_instances.address)[instanced_geometry_instance_index];
        structure_instanced_geometry_definition *block = &((structure_instanced_geometry_definition
            *)g_collision_bsp_cache.users[get_current_thread_index()].entries[structure_bsp_index].data)[node->definition_block_index];
        if (transform)
            *transform = node;
        return (real_matrix4x3 *)&block->bsp;
    }
    if (transform)
        *transform = global_identity4x3;
    s_structure_bsp_resource *resource = &definition->resource_interface;
    s_structure_bsp_resources *reference;
    if (resource->use_tag_resource)
        reference = resource->tag_resources.get_resources();
    else
        reference = (s_structure_bsp_resources *)resource->raw_resources.address;
    return (real_matrix4x3 *)reference->collision_bsp;
}

static __forceinline void breakable_surfaces_get_plane(const collision_bsp *bsp, long plane_index, real_plane3d *plane);
static __forceinline float breakable_surfaces_plane_distance(const real_plane3d *plane, const real_point3d *point)
{
    return point->x * plane->n.i + (point->y * plane->n.j + point->z * plane->n.k) - plane->d;
}
// @address 0x23d938 breakable_surface_break
extern "C" void breakable_surface_break(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index, long breakable_surface_index, long seed_surface_index,
    const real_point3d *damage_epicenter, const s_location *damage_location, const real_vector3d *impact_vector)
{
    if (breakable_surface_extant(structure_bsp_index, instanced_geometry_instance_index, breakable_surface_set_index, breakable_surface_index)) {
        s_breakable_surface_set *entry = ::breakable_surface_get_first_set(structure_bsp_index, instanced_geometry_instance_index);
        if (entry) entry += breakable_surface_set_index;
        real_vector3d normal;
        if (!impact_vector) {
            const void *node;
            const collision_bsp *bsp = (const collision_bsp *)breakable_surface_get_collision_bsp(structure_bsp_index, instanced_geometry_instance_index, &node);
            real_plane3d plane;
            breakable_surfaces_get_plane(bsp, ((collision_surface *)bsp->surfaces.address)[seed_surface_index].plane_designator, &plane);
            float distance = breakable_surfaces_plane_distance(&plane, damage_epicenter);
            if (distance == 0.0f) impact_vector = &global_identity4x3->up;
            else {
                long side = distance < 0.0f ? -1 : 1;
                scale_vector3d(&plane.n, (float)-side, &normal);
                impact_vector = &normal;
            }
        }
        breakable_surface_flags_internal_set(structure_bsp_index, instanced_geometry_instance_index, breakable_surface_set_index, breakable_surface_index, 0);
        breakable_surface_effect_queue(damage_epicenter, impact_vector, damage_location, structure_bsp_index, instanced_geometry_instance_index, breakable_surface_set_index, breakable_surface_index, seed_surface_index);
        entry->support_dirty = true;
    }
}
// 0x22cf40
static __forceinline float breakable_surfaces_distance(const real_point3d *a, const real_point3d *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// @address 0x23daf0 get_surface_area
float get_surface_area(collision_bsp *bsp, long collision_surface_index, float scale)
{
    const real_point3d *points[8];
    long point_count = 0;
    float area = 0.0f;
    long first_edge = ((collision_surface *)bsp->surfaces.address)[collision_surface_index].first_edge_index;
    long current_edge = first_edge;
    do {
        collision_edge *edge = &((collision_edge *)bsp->edges.address)[current_edge];
        bool side = edge->surface_indices[1] == collision_surface_index;
        points[point_count++] = &((collision_vertex *)bsp->vertices.address)[edge->vertex_indices[side]].point;
        current_edge = edge->edge_indices[side];
    } while (current_edge != first_edge);
    for (long index = 0; index < point_count - 2; index++) {
        float c = breakable_surfaces_distance(points[0], points[index + 1]) * scale;
        float a = breakable_surfaces_distance(points[index + 1], points[index + 2]) * scale;
        float b = breakable_surfaces_distance(points[0], points[index + 2]) * scale;
        float half_perimeter = (b + a + c) * 0.5f;
        area += sqrtf((half_perimeter - b) * (half_perimeter - a) * (half_perimeter - c) * half_perimeter);
    }
    return area;
}

extern "C" {
}


// 0x22d0e0
template <>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void
    *)>(0),__tls_set_g_breakable_surface_globals_allocator>::reserve_memory(
    const char *name, const char *type, unsigned int size, long alignment)
{
    m_member_index = restricted_region_register_member(k_game_state_shared_region, name, type, size, 0, __tls_set_g_breakable_surface_globals_allocator, 0, 0);
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_shared_region, m_member_index);
}

extern "C" {
}

// 0x22d180
template <>
void *t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void
    *)>(0),__tls_set_g_breakable_surface_globals_allocator>::allocate(
    unsigned int size, const char *name)
{
    return reserve_memory(name, "", size, 0);
}

// 0x22d198
template <>
void t_restricted_allocation_manager<k_game_state_shared_region,static_cast<void (*)(void *)>(0),static_cast<void (*)(void
    *)>(0),__tls_set_g_breakable_surface_globals_allocator>::deallocate(void *memory)
{
    long value = m_member_index;
    g_breakable_surface_globals = 0;
    restricted_region_free_member(k_game_state_shared_region, value);
}


// 28 bytes, same layout as s_breakable_surface_impact_decal


// @address 0x23de28 additive_hash_add_element
bool additive_hash_add_element(s_breakable_surface_hash *hash, long first_hash, long second_hash, unsigned short key, long value)
{
    bool result = false;
    if (hash->element_count < 4096) {
        short bucket = (short)(hash->bucket_mask & first_hash);
        short head = hash->buckets[bucket];
        long index = hash->element_count;
        hash->element_count++;
        hash->buckets[bucket] = (short)index;
        hash->elements[index].key = key;
        hash->elements[index].value = value;
        hash->elements[index].next = head;
        result = true;
    }
    return result;
}

// @address 0x23c998 breakable_surface_create_impact_decal
void breakable_surface_create_impact_decal(const real_point3d *point, long structure_bsp_index, long instance_geometry_index, long surface_index)
{
    const void *node;
    real_matrix4x3 *matrix = breakable_surface_get_collision_bsp(structure_bsp_index, instance_geometry_index, &node);
    collision_surface *record = &((collision_surface *)((collision_bsp *)matrix)->surfaces.address)[surface_index];
    long free_material_index = 0;
    s_breakable_surface_set *set = breakable_surface_get_set(structure_bsp_index, instance_geometry_index, record->breakable_surface_set_index);
    if (set != 0) {
        free_material_index = -1;
        for (long material_index = 0; material_index < 16; material_index++) {
            if ((unsigned char)set->impact_decal_indices[material_index] == 255)
                free_material_index = material_index;
        }
        if (free_material_index != -1) {
            s_breakable_surface_globals *globals = (s_breakable_surface_globals *)g_breakable_surface_globals;
            s_breakable_surface_impact_decal *slot = &globals->impact_decals[globals->impact_decal_next_index];
            long new_slot_index = breakle_surface_impact_decal_allocate();
            set->impact_decal_indices[free_material_index] = (char)new_slot_index;
            slot->creation_time = game_time_globals->time;
            slot->breakable_surface_index = record->breakable_surface_index;
            short set_index_value = record->breakable_surface_set_index;
            slot->structure_bsp_index = structure_bsp_index;
            slot->instance_geometry_index = instance_geometry_index;
            slot->surface_index = surface_index;
            slot->breakable_surface_set_index = set_index_value;
            slot->position = *point;
        }
    }
}


static __forceinline c_additive_hash<1024, 4096, 1, 0>::data_t *breakable_surfaces_hash_find(s_breakable_surface_hash *hash, long first_hash,
    unsigned short key)
{
    c_additive_hash<1024, 4096, 1, 0>::data_t *found = 0;
    short index = hash->buckets[hash->bucket_mask & first_hash];
    while (index != -1) {
        if (hash->elements[index].key == key) {
            found = &hash->elements[index];
            index = -1;
        } else {
            index = hash->elements[index].next;
        }
    }
    return found;
}

static __forceinline void breakable_surfaces_hash_insert(s_breakable_surface_hash *hash, long first_hash, unsigned short key, long value)
{
    if (hash->element_count < 4096) {
        short bucket = (short)(hash->bucket_mask & first_hash);
        short head = hash->buckets[bucket];
        long index = hash->element_count;
        hash->element_count++;
        hash->buckets[bucket] = (short)index;
        hash->elements[index].key = key;
        hash->elements[index].value = value;
        hash->elements[index].next = head;
    }
}

// @address 0x23aa20 breakable_surface_surface_list_calculate
void breakable_surface_surface_list_calculate(s_breakable_surfaces_list *surfaces, real_rectangle3d *bounds, long seed_surface_index,
    long breakable_surface_set_index, const unsigned long *broken_surfaces_flags, float *area, float transform_scale, collision_bsp *bsp)
{
    short queue[4096];
    s_breakable_surface_hash hash;
    long queue_count;
    long queue_head = 0;
    long material_index = ((collision_surface *)bsp->surfaces.address)[seed_surface_index].material_index;
    hash.bucket_mask = 1023;
    memset(hash.buckets, -1, sizeof(hash.buckets));
    hash.element_count = 0;
    *area = get_surface_area(bsp, seed_surface_index, transform_scale);
    *bounds = k_null_rectangle3d_storage;
    long list_count = surfaces->count++;
    queue[0] = (short)seed_surface_index;
    surfaces->indices[list_count] = (short)seed_surface_index;
    queue_count = 1;
    additive_hash_add_element(&hash, seed_surface_index, 0, (unsigned short)seed_surface_index, seed_surface_index);
    do {
        long current = queue[queue_head++];
        collision_surface *surface = &((collision_surface *)bsp->surfaces.address)[current];
        long edge_index = surface->first_edge_index;
        do {
            collision_edge *edge = &((collision_edge *)bsp->edges.address)[edge_index];
            long side = edge->surface_indices[1] == current;
            const real_point3d *point = &((collision_vertex *)bsp->vertices.address)[edge->vertex_indices[side]].point;
            long adjacent = edge->surface_indices[!side];
            short key = (short)adjacent;
            if (!breakable_surfaces_hash_find(&hash, key, (unsigned short)key)) {
                if (adjacent != -1) {
                    collision_surface *adjacent_surface = &((collision_surface *)bsp->surfaces.address)[adjacent];
                    if (adjacent_surface->breakable_surface_set_index == breakable_surface_set_index && adjacent_surface->material_index == material_index) {
                        if ((broken_surfaces_flags[adjacent_surface->breakable_surface_index >> 5] & (1UL << (adjacent_surface->breakable_surface_index & 31))) != 0) {
                            if (surfaces->count != 512) {
                                long count = surfaces->count++;
                                surfaces->indices[count] = key;
                                *area += get_surface_area(bsp, adjacent, transform_scale);
                            }
                        }
                        if (queue_count >= 4096)
                            break;
                        breakable_surfaces_hash_insert(&hash, adjacent, (unsigned short)key, adjacent);
                        queue[queue_count++] = key;
                    }
                }
            }
            if (bounds->x0 > point->x)
                bounds->x0 = point->x;
            if (bounds->x1 < point->x)
                bounds->x1 = point->x;
            if (bounds->y0 > point->y)
                bounds->y0 = point->y;
            if (bounds->y1 < point->y)
                bounds->y1 = point->y;
            if (bounds->z0 > point->z)
                bounds->z0 = point->z;
            if (bounds->z1 < point->z)
                bounds->z1 = point->z;
            edge_index = edge->edge_indices[side];
        } while (edge_index != surface->first_edge_index);
    } while (queue_head < queue_count);
}

extern "C" {
}

static __forceinline s_breakable_surface_set_broken_event *breakable_surfaces_event_try_and_get(long index)
{
    s_data_array *data = g_breakable_surface_event_data;
    if (index != -1) {
        long absolute_index = datum_index_to_absolute_index(index);
        if (absolute_index < data->count) {
            s_breakable_surface_set_broken_event *event = (s_breakable_surface_set_broken_event *)(data->data + data->size * absolute_index);
            long identifier = event->identifier;
            if (identifier != 0 && identifier == (index >> 16))
                return event;
        }
    }
    return 0;
}

static __forceinline unsigned short breakable_surfaces_random_word()
{
    unsigned long *seed = get_local_random_seed_address();
    random_seed_next(seed);
    return (unsigned short)(*seed >> 16);
}

static __forceinline collision_bsp *breakable_surfaces_get_bsp(long slot_index, long variant_index)
{
    if (variant_index == -1)
        return (collision_bsp *)g_collision_bsp_cache.thread_users[get_current_thread_index()].collision_bsps[slot_index];
    structure_bsp *definition =
        (structure_bsp *)
            global_tag_instances[datum_index_to_absolute_index(((scenario_structure_bsp_reference
                *)global_scenario->structure_bsp_references.address)[slot_index].structure_bsp.index)]
                .definition;
    return (collision_bsp *)&((structure_instanced_geometry_definition *)g_collision_bsp_cache.users[get_current_thread_index()]
            .entries[slot_index]
            .data)[((structure_instanced_geometry_instance *)definition->instanced_geometry_instances.address)[variant_index].definition_block_index]
        .bsp;
}

static __forceinline void breakable_surfaces_get_plane(const collision_bsp *bsp, long plane_index, real_plane3d *plane)
{
    const real_plane3d *source = &((real_plane3d *)bsp->planes.address)[plane_index & 0x7fff];
    if (plane_index & 0x8000) {
        plane->n.i = -source->n.i;
        plane->n.j = -source->n.j;
        plane->n.k = -source->n.k;
        plane->d = -source->d;
    } else {
        *plane = *source;
    }
}

// @address 0x23bc28 breakable_surface_particle_initialize
void breakable_surface_particle_initialize(long breakable_surface_event_index, real_point3d *position, real_vector3d *velocity)
{
    s_breakable_surface_set_broken_event *event = breakable_surfaces_event_try_and_get(breakable_surface_event_index);
    if (event) {
        s_breakable_surface_set *set = breakable_surface_get_first_set(event->structure_bsp_index, event->instanced_geometry_instance_index);
        if (set)
            set = &set[event->breakable_surface_set_index];
        if (set) {
            long surface_index = event->surfaces.indices[breakable_surfaces_random_word() % event->surfaces.count];
            collision_bsp *bsp;
            if (event->instanced_geometry_instance_index == -1) {
                bsp = (collision_bsp *)g_collision_bsp_cache.thread_users[get_current_thread_index()].collision_bsps[event->structure_bsp_index];
            } else {
                structure_bsp *definition =
                    (structure_bsp *)
                        global_tag_instances[datum_index_to_absolute_index(((scenario_structure_bsp_reference
                            *)global_scenario->structure_bsp_references.address)[event->structure_bsp_index].structure_bsp.index)]
                            .definition;
                bsp = (collision_bsp *)&((structure_instanced_geometry_definition *)g_collision_bsp_cache.users[get_current_thread_index()]
                        .entries[event->structure_bsp_index]
                        .data)[((structure_instanced_geometry_instance
                            *)definition->instanced_geometry_instances.address)[event->instanced_geometry_instance_index].definition_block_index]
                          .bsp;
            }
            collision_surface *surface = &((collision_surface *)bsp->surfaces.address)[surface_index];
            long first_edge = surface->first_edge_index;
            long edge_index = first_edge;
            real_rectangle3d bounds = k_null_rectangle3d_storage;
            real_plane3d plane;
            breakable_surfaces_get_plane(bsp, surface->plane_designator, &plane);
            do {
                collision_edge *edge = &((collision_edge *)bsp->edges.address)[edge_index];
                long side = edge->surface_indices[1] == surface_index;
                real_rectangle3d_enclose_point(&bounds, &((collision_vertex
                    *)bsp->vertices.address)[edge->vertex_indices[side]].point);
                edge_index = edge->edge_indices[side];
            } while (edge_index != first_edge);
            random_seed_next(get_local_random_seed_address());
            float random_fraction = (float)(unsigned short)(*get_local_random_seed_address() >> 16) * 1.5259022e-05f;
            position->x = interpolate_linear(bounds.x0, bounds.x1, random_fraction);
            random_seed_next(get_local_random_seed_address());
            random_fraction = (float)(unsigned short)(*get_local_random_seed_address() >> 16) * 1.5259022e-05f;
            position->y = interpolate_linear(bounds.y0, bounds.y1, random_fraction);
            random_seed_next(get_local_random_seed_address());
            random_fraction = (float)(unsigned short)(*get_local_random_seed_address() >> 16) * 1.5259022e-05f;
            position->z = interpolate_linear(bounds.z0, bounds.z1, random_fraction);
            float magnitude = plane.n.j * plane.n.j + (plane.n.k * plane.n.k + plane.n.i * plane.n.i);
            float t;
            if (magnitude != 0.0f) {
                const float &z = +position->z;
                t = (position->y * plane.n.j + (position->x * plane.n.i + z * plane.n.k) - plane.d) * (-1.0f / magnitude);
            } else {
                t = 0.0f;
            }
            point_from_line3d(position, &plane.n, t, position);
            if (event->impact_vector.i * event->impact_vector.i + event->impact_vector.j * event->impact_vector.j + event->impact_vector.k * event->impact_vector.k != 0.0f) {
                *velocity = event->impact_vector;
            } else {
                velocity->i = position->x - event->origin.x;
                velocity->j = position->y - event->origin.y;
                velocity->k = position->z - event->origin.z;
                fast_normalize3d(velocity);
            }
            random_seed_next(get_local_random_seed_address());
            random_fraction = (float)(unsigned short)(*get_local_random_seed_address() >> 16) * 1.5259022e-05f;
            velocity->i = random_fraction * 0.2f - 0.1f + velocity->i;
            random_seed_next(get_local_random_seed_address());
            random_fraction = (float)(unsigned short)(*get_local_random_seed_address() >> 16) * 1.5259022e-05f;
            velocity->j = random_fraction * 0.2f - 0.1f + velocity->j;
            random_seed_next(get_local_random_seed_address());
            random_fraction = (float)(unsigned short)(*get_local_random_seed_address() >> 16) * 1.5259022e-05f;
            velocity->k = random_fraction * 0.2f - 0.1f + velocity->k;
        }
    }
}


// @address 0x23b5e8 breakable_surface_break_unsupported_surfaces
void breakable_surface_break_unsupported_surfaces(long structure_bsp_index, long instance_geometry_index, long breakable_surface_set_index, long seed_surface_index, collision_bsp *bsp,
    const unsigned long *supported_surface_bitvector, const real_point3d *damage_epicenter, const s_location *damage_location)
{
    s_breakable_surfaces_traversal_stack stack;
    c_breakable_surfaces_static_flags<32768> visited;
    memset(&visited, 0, ((bsp->surfaces.count + 31) >> 5) * sizeof(unsigned long));
    stack.count = 0;
    stack.push().surface_index = (short)seed_surface_index;
    stack.top().first_element = true;
    for (;;) {
        stack.top().surface = &((collision_surface *)bsp->surfaces.address)[stack.top().surface_index];
        stack.top().edge_index = stack.top().surface->first_edge_index;
        bool extant = (supported_surface_bitvector[stack.top().surface_index >> 5] & (1UL << (stack.top().surface_index & 31))) != 0;
        visited.bits[stack.top().surface_index >> 5] = (1UL << (stack.top().surface_index & 31)) | visited.bits[stack.top().surface_index >> 5];
        if (!extant)
        breakable_surface_break(
        structure_bsp_index, instance_geometry_index, breakable_surface_set_index, stack.top().surface->breakable_surface_index, stack.top().surface_index, damage_epicenter, damage_location, 0);
        for (;;) {
            stack.top().edge = &((collision_edge *)bsp->edges.address)[stack.top().edge_index];
            stack.top().edge_reversed = stack.top().edge->surface_indices[1] == stack.top().surface_index;
            stack.top().neighbor_surface_index = stack.top().edge->surface_indices[!stack.top().edge_reversed];
            if (!(visited.bits[stack.top().neighbor_surface_index >> 5] & (1UL << (stack.top().neighbor_surface_index & 31)))) {
                visited.bits[stack.top().neighbor_surface_index >> 5] |= 1UL << (stack.top().neighbor_surface_index & 31);
                stack.top().neighbor_surface = &((collision_surface *)bsp->surfaces.address)[stack.top().neighbor_surface_index];
                if (stack.top().neighbor_surface->breakable_surface_set_index == breakable_surface_set_index) {
                    stack.push_surface(stack.top().neighbor_surface_index, false);
                    break;
                }
            }
            stack.top().edge_index = stack.top().edge->edge_indices[stack.top().edge_reversed];
            while (stack.top().edge_index == stack.top().surface->first_edge_index) {
                if (stack.top().first_element)
                return;
                stack.pop();
                stack.top().edge_index = stack.top().edge->edge_indices[stack.top().edge_reversed];
            }
        }
    }
}

// @address 0x23b9d8 breakable_surface_break_unsupported_surfaces
void breakable_surface_break_unsupported_surfaces(long structure_bsp_index, long instanced_geometry_instance_index, long seed_surface_index, const real_point3d *damage_epicenter,
    const s_location *damage_location)
{
    long surface_count;
    c_breakable_surfaces_static_flags<32768> visited;
    long surface_indices[1024];
    collision_bsp *bsp = (collision_bsp *)breakable_surface_get_collision_bsp(structure_bsp_index, instanced_geometry_instance_index, 0);
    collision_surface *surface = &((collision_surface *)bsp->surfaces.address)[seed_surface_index];
    s_breakable_surface_set *set = ::breakable_surface_get_first_set(structure_bsp_index, instanced_geometry_instance_index);
    if (set)
        set = &set[surface->breakable_surface_set_index];
    memset(&visited, 0, ((bsp->surfaces.count + 31) >> 5) * sizeof(unsigned long));
    breakable_surfaces_find_support_surfaces(structure_bsp_index, instanced_geometry_instance_index, surface->breakable_surface_set_index, seed_surface_index, bsp, &surface_count,
        surface_indices);
    for (long index = 0; index < surface_count; index++) {
        long surface_index = surface_indices[index];
        if (!breakable_surfaces_test_visited(visited.bits, surface_index)) {
            if (set->extant_flags.test(((collision_surface *)bsp->surfaces.address)[surface_index].breakable_surface_index))
                breakable_surfaces_find_supported_surfaces(set, surface->breakable_surface_set_index, surface_index, bsp, visited.bits);
        }
    }
    breakable_surface_break_unsupported_surfaces(structure_bsp_index, instanced_geometry_instance_index, surface->breakable_surface_set_index, seed_surface_index, bsp, visited.bits, damage_epicenter, damage_location);
}

// @address 0x23bb60 breakable_surfaces_update_support
void breakable_surfaces_update_support(void)
{
    s_breakable_surface_globals *globals = (s_breakable_surface_globals *)g_breakable_surface_globals;
    long count = globals->next_breakable_surface_set_index;
    long index = 0;
    if (index < count) {
        s_breakable_surface_set *entry = &globals->breakable_surface_sets[0];
        do {
            if (entry->support_dirty && entry->broken_event_index != -1) {
                s_breakable_surface_set_broken_event *event = breakable_surfaces_event_get(entry->broken_event_index);
                breakable_surface_break_unsupported_surfaces(event->structure_bsp_index, event->instanced_geometry_instance_index, event->seed_surface_index, &event->center, &event->location);
                entry->support_dirty = false;
                return;
            }
            entry++;
            index++;
        } while (index < count);
    }
}


static __forceinline long breakable_surfaces_first_active_structure_bsp()
{
    return lowest_bit_set(g_active_structure_bsp_mask);
}
static __forceinline long breakable_surfaces_next_active_structure_bsp(long structure_bsp_index)
{
    return lowest_bit_set(g_active_structure_bsp_mask & ~(unsigned long)((1i64 << (structure_bsp_index + 1)) - 1));
}

// @address 0x23cf78 breakable_surface_damage_area_of_effect
extern "C" void breakable_surface_damage_area_of_effect(const s_location *location, const real_point3d *epicenter, float
    radius)
{
    if (((s_breakable_surface_globals *)g_breakable_surface_globals)->enabled && location->cluster_reference.bsp_index != NONE) {
        if (radius > global_lean_pivot_offset)
            radius = global_lean_pivot_offset;
        for (long structure_bsp_index = breakable_surfaces_first_active_structure_bsp(); structure_bsp_index != -1;
             structure_bsp_index = breakable_surfaces_next_active_structure_bsp(structure_bsp_index)) {
            structure_bsp *definition = (structure_bsp *)tag_get('sbsp',
                ((scenario_structure_bsp_reference *)global_scenario->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index);
            s_structure_physics *breakable_surfaces = &definition->structure_physics;
            if (breakable_surfaces->breakable_surface_mopp_code.count > 0) {
                const phys_bvh_bytecode *code = (const phys_bvh_bytecode *)breakable_surfaces->breakable_surface_mopp_code.address;
                phys_vec4 center;
                center.set(epicenter->x, epicenter->y, epicenter->z, 0.0f);
                phys_inline_array<phys_bvh_primitive_info, 2048> hits;
                float query_radius = radius > 0.1f ? radius : 0.1f;
                phys_sphere sphere(center, query_radius);
                phys_bvh_sphere_vm_query_sphere(code, sphere, &hits);
                if (hits.getSize() > 0) {
                    for (long hit_index = 0; hit_index < hits.getSize(); hit_index++) {
                        s_structure_physics_breakable_surface_key_value *record = &((s_structure_physics_breakable_surface_key_value
                            *)breakable_surfaces->breakable_surface_key_table.address)[hits[hit_index].ID];
                        breakable_surface_break(structure_bsp_index, record->instanced_geometry_index, record->breakable_surface_set_index,
                            record->breakable_surface_index, record->seed_surface_index, epicenter, location, 0);
                    }
                }
            }
        }
    }
    if (((s_breakable_surface_globals *)g_breakable_surface_globals)->havok_geometry_dirty) {
        havok_notify_static_geometry_modfied(-1, -1, -1, -1, -1);
        ((s_breakable_surface_globals *)g_breakable_surface_globals)->havok_geometry_dirty = 0;
    }
}


extern "C" {
// @address 0x83d74c c_rasterizer::g_current_stencil_mode
c_rasterizer::e_stencil_mode c_rasterizer::g_current_stencil_mode = c_rasterizer::_stencil_mode_off;
}

static __forceinline void breakable_surfaces_render_identity(real_matrix4x3 *matrix)
{
    matrix->scale = 1.0f;
    matrix->forward.i = 1.0f; matrix->forward.j = 0.0f; matrix->forward.k = 0.0f;
    matrix->left.i = 0.0f; matrix->left.j = 1.0f; matrix->left.k = 0.0f;
    matrix->up.i = 0.0f; matrix->up.j = 0.0f; matrix->up.k = 1.0f;
    matrix->position.x = 0.0f; matrix->position.y = 0.0f; matrix->position.z = 0.0f;
}




// @rdata 0x82032ef4
static const float breakable_surfaces_crack_delay = 20.0f;
// @rdata 0x82024a28
static const float breakable_surfaces_crack_two_pi = 6.2831855f;

static __forceinline real_vector3d *breakable_surfaces_render_vector_from_points(const real_point3d *a, const real_point3d *b, real_vector3d *result)
{
    result->i = b->x - a->x;
    result->j = b->y - a->y;
    result->k = b->z - a->z;
    return result;
}

static __forceinline long breakable_surfaces_render_random_range(unsigned long *seed, long lower, long upper)
{
    random_seed_next(seed);
    long value = (long)(*seed >> 16);
    return lower + value % (upper - lower);
}

static __forceinline float breakable_surfaces_render_real_random_range(unsigned long *seed, float lower, float upper)
{
    random_seed_next(seed);
    unsigned long bits = *seed >> 16;
    float unit = (float)(unsigned __int64)bits * 1.5259022e-05f;
    return unit * (upper - lower) + lower;
}

// @address 0x23d1c8 ?breakable_surface_render_cracks@@YAXJJJ@Z
void breakable_surface_render_cracks(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index)
{
    s_breakable_surface_set *first = ::breakable_surface_get_first_set(structure_bsp_index, instanced_geometry_instance_index);
    if (!first)
        return;
    s_breakable_surface_set *set = &first[breakable_surface_set_index];
    if (!set)
        return;
    const cache_file_tag_instance *tag_instances = global_tag_instances;
    const structure_bsp *definition =
        (const struct structure_bsp *)
            tag_instances[datum_index_to_absolute_index(((scenario_structure_bsp_reference
                *)global_scenario->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index)]
                .definition;
    const collision_bsp *bsp = (const collision_bsp *)breakable_surface_get_collision_bsp(structure_bsp_index, instanced_geometry_instance_index, 0);
    const s_global_material_definition *material = 0;
    const s_breakable_surface_definition *crack = 0;
    const bitmap_group_sequence *sequence = 0;
    if (g_render_state_cache_should_be_invalidated) {
        c_rasterizer::g_current_alpha_blend_mode = c_rasterizer::k_number_of_alpha_blend_modes;
        c_rasterizer::g_current_separate_alpha_blend_mode = c_rasterizer::k_number_of_separate_alpha_blend_modes;
        c_rasterizer::g_current_z_buffer_mode = c_rasterizer::k_number_of_z_buffer_modes;
        c_rasterizer::g_current_stencil_mode = c_rasterizer::_stencil_mode_tron_read_pc;
        XMemSet(c_rasterizer::x_last_sampler_textures, 0, sizeof(c_rasterizer::x_last_sampler_textures));
        tag_instances = global_tag_instances;
    }
    for (long index = 0; index < 16; index++) {
        long slot_index = (signed char)set->impact_decal_indices[index];
        if (slot_index == -1)
            continue;
        unsigned long random = (unsigned long)slot_index * 0x10100;
        const s_breakable_surface_impact_decal *slot = (const s_breakable_surface_impact_decal *)&((s_breakable_surface_globals
            *)g_breakable_surface_globals)->impact_decals[slot_index];
        const collision_surface *surface = &((collision_surface *)bsp->surfaces.address)[slot->surface_index];
        float alpha = 1.0f - ((float)(game_time_globals->time - slot->creation_time) * game_time_globals->tick_length - breakable_surfaces_crack_delay) *
            0.06666667f;
        alpha = PIN(alpha, 0.0f, 1.0f);
        real_plane3d plane;
        breakable_surfaces_get_plane(bsp, surface->plane_designator, &plane);
        if (!material) {
            short material_index =
                TAG_BLOCK_GET_ELEMENT(&definition->collision_materials, surface->material_index, structure_collision_material)->runtime_global_material_type.m_index;
            const s_global_material_definition *game_material = 0;
            if (material_index != -1 && material_index >= 0 && material_index < global_game_globals->material_count)
                game_material = &global_game_globals->global_materials[material_index];
            crack = (const s_breakable_surface_definition
                *)tag_instances[datum_index_to_absolute_index(game_material->breakable_surface.index)].definition;
            if (crack->crack_bitmap.index == -1)
                return;
            const bitmap_group *bitmap = (const bitmap_group *)tag_instances[datum_index_to_absolute_index(crack->hole_bitmap.index)].definition;
            if (bitmap->sequences.count == 0)
                return;
            sequence = (const bitmap_group_sequence *)bitmap->sequences.address;
            if (sequence->sprites.count == 0)
                return;
            material = game_material;
        }
        {
            rasterizer_vertex_transparent vertices[4];
            long sprite_index = breakable_surfaces_render_random_range(&random, 0, sequence->sprites.count);
            const bitmap_group_sprite *sprite = &((const bitmap_group_sprite *)sequence->sprites.address)[sprite_index];
            unsigned long color = ((long)(alpha * 255.0f) << 24) | 0xffffff;
            vertices[0].position.x = -0.2f; vertices[0].position.y = 0.0f; vertices[0].position.z = 0.2f;
            vertices[0].u = sprite->bounds.x1; vertices[0].v = sprite->bounds.x0; vertices[0].color = color;
            vertices[1].position.x = 0.2f; vertices[1].position.y = 0.0f; vertices[1].position.z = 0.2f;
            vertices[1].u = sprite->bounds.x1; vertices[1].v = sprite->bounds.x1; vertices[1].color = color;
            vertices[2].position.x = -0.2f; vertices[2].position.y = 0.0f; vertices[2].position.z = -0.2f;
            vertices[2].u = sprite->bounds.x0; vertices[2].v = sprite->bounds.x0; vertices[2].color = color;
            vertices[3].position.x = 0.2f; vertices[3].position.y = 0.0f; vertices[3].position.z = -0.2f;
            vertices[3].u = sprite->bounds.x0; vertices[3].v = sprite->bounds.x1; vertices[3].color = color;
            c_rasterizer_texture_ref texture;
            const bitmap_data *bitmap_entry;
            bitmap_group_get_xenon_hardware_format(crack->hole_bitmap.index, sprite->bitmap_index, &texture, &bitmap_entry, 0);
            c_rasterizer::set_sampler_texture(0, texture);
            c_rasterizer::set_sampler_address_mode(
                0, c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
            if (g_rasterizer_sampler_filter_modes[0] != c_rasterizer::_sampler_filter_bilinear) {
                g_rasterizer_sampler_filter_modes[0] = c_rasterizer::_sampler_filter_bilinear;
                rasterizer_device_set_sampler_filter_modes(c_rasterizer::get_device(), 0, c_rasterizer::_sampler_filter_bilinear, c_rasterizer::_sampler_filter_bilinear);
            }
            real_matrix4x3 node_matrix;
            if (instanced_geometry_instance_index == -1)
                breakable_surfaces_render_identity(&node_matrix);
            else {
                const structure_bsp *transform_definition =
                    (const structure_bsp *)
                        global_tag_instances[datum_index_to_absolute_index(((scenario_structure_bsp_reference
                            *)global_scenario->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index)]
                            .definition;
                memcpy(&node_matrix, &((const structure_instanced_geometry_instance
                    *)transform_definition->instanced_geometry_instances.address)[instanced_geometry_instance_index].world_transform, sizeof(node_matrix));
            }
            real_point3d position;
            matrix4x3_transform_point(&node_matrix, &((collision_vertex *)bsp->vertices.address)[((collision_edge
                *)bsp->edges.address)[surface->first_edge_index].vertex_indices[0]].point, &position);
            matrix4x3_transform_vector(&node_matrix, &plane.n, &plane.n);
            real_vector3d forward;
            breakable_surfaces_render_vector_from_points(&slot->position, &position, &forward);
            float angle = breakable_surfaces_render_real_random_range(&random, 0.0f, breakable_surfaces_crack_two_pi);
            float cosine = (float)cos(angle);
            float sine = (float)sin(angle);
            rotate_vector_about_axis(&forward, &plane.n, sine, cosine);
            real_matrix4x3 matrix;
            matrix4x3_from_point_and_nonaxial_forward_and_left(&matrix, &slot->position, &forward, &plane.n);
            matrix.scale = breakable_surfaces_render_real_random_range(&random, 0.15f, 0.4f);
            matrix4x3_transform_point(&matrix, &vertices[0].position, &vertices[0].position);
            matrix4x3_transform_point(&matrix, &vertices[1].position, &vertices[1].position);
            matrix4x3_transform_point(&matrix, &vertices[2].position, &vertices[2].position);
            matrix4x3_transform_point(&matrix, &vertices[3].position, &vertices[3].position);
            c_rasterizer::draw_textured_transparent_quad(vertices, c_rasterizer::_alpha_blend_alpha_blend);
        }
        tag_instances = global_tag_instances;
    }
}


static __forceinline real_vector3d *breakable_surfaces_vector_from_points(
    const real_point3d *a, const real_point3d *b, real_vector3d *v)
{
    v->i = b->x - a->x;
    v->j = b->y - a->y;
    v->k = b->z - a->z;
    return v;
}
static __forceinline float breakable_surfaces_magnitude_squared(const real_vector3d *v)
{
    return v->i * v->i + v->j * v->j + v->k * v->k;
}
static __forceinline float breakable_surfaces_distance_squared(const real_point3d *a, const real_point3d *b)
{
    real_vector3d v;
    return breakable_surfaces_magnitude_squared(breakable_surfaces_vector_from_points(a, b, &v));
}
// @rdata 0x82021784 breakable_damage_max_distance
static const float breakable_damage_max_distance = 3.402823466e38f;
// @rdata 0x82022c68 breakable_damage_count_scale
static const float breakable_damage_count_scale = 2.5f;
// @address 0x23caf0 ?breakable_surface_damage@@YAXJJJJPBUs_damage_data@@J@Z
void breakable_surface_damage(long structure_bsp_index, long instanced_geometry_instance_index, long breakable_surface_set_index, long breakable_surface_index,
    const s_damage_data *damage_data, long seed_surface_index)
{
    collision_bsp *bsp;
    collision_surface *record;
    do {
        if (((s_breakable_surface_globals *)g_breakable_surface_globals)->enabled == 0)
            break;
        if (breakable_surface_extant(structure_bsp_index, instanced_geometry_instance_index, breakable_surface_set_index, breakable_surface_index) == 0)
            break;
        const void *node_out;
        bsp = (collision_bsp *)breakable_surface_get_collision_bsp(structure_bsp_index, instanced_geometry_instance_index, &node_out);
        const structure_bsp *structure_bsp =
            (const struct structure_bsp *)
                global_tag_instances[datum_index_to_absolute_index(((scenario_structure_bsp_reference
                    *)global_scenario->structure_bsp_references.address)[structure_bsp_index].structure_bsp.index)]
                    .definition;
        record = &((collision_surface *)bsp->surfaces.address)[seed_surface_index];
        short material_index =
            TAG_BLOCK_GET_ELEMENT(&structure_bsp->collision_materials, record->material_index, structure_collision_material)->runtime_global_material_type.m_index;
        const s_global_material_definition *entry = 0;
        if (material_index != -1 && material_index >= 0 && material_index < global_game_globals->material_count)
            entry = &global_game_globals->global_materials[material_index];
        if (entry->breakable_surface.index == -1)
            break;
        const cache_file_tag_instance *tag_instances = global_tag_instances;
        const s_breakable_surface_definition *material_def =
            (const s_breakable_surface_definition *)tag_instances[datum_index_to_absolute_index(entry->breakable_surface.index)].definition;
        float best_count = material_def->maximum_vitality;
        if (best_count <= 0.0f)
            break;
        float force = 0.0f;
        long damage_index = damage_data->definition_index;
        unsigned char damage_bit = (unsigned char)((damage_data->flags >> _damage_collision_bit) & 1);
        if (damage_index != -1) {
            const s_damage_effect_definition *damage_def = (const s_damage_effect_definition
                *)tag_instances[datum_index_to_absolute_index(damage_index)].definition;
            float damage = _real_random_range(tls_random_seed(), damage_def->damage.damage_upper_bound.lower,
                damage_def->damage.damage_upper_bound.upper);
            float base = damage_def->damage.damage_minimum;
            damage = (damage - base) * damage_data->scale + base;
            damage *= damage_armor_table_lookup(damage_def->damage.general_damage, damage_def->damage.specific_damage, entry->general_armor,
                entry->specific_armor);
            float limit = material_def->maximum_vitality * breakable_damage_count_scale;
            if (limit > 0.001f)
                force = damage / limit;
        }
        if (damage_bit != 0) {
            if (material_def->maximum_vitality <= 10.0f) goto apply_damage;
        } else {
            unsigned long seed2 = *tls_random_seed();
            random_seed_next(&seed2);
            unsigned __int64 random2 = seed2 >> 16;
            *tls_random_seed() = seed2;
            float r = (float)(double)(__int64)random2 * 1.5259022e-05f;
            if (r <= force) goto apply_damage;
        }
        if (damage_bit == 0)
            breakable_surface_create_impact_decal(&damage_data->epicenter, structure_bsp_index, instanced_geometry_instance_index, seed_surface_index);
        break;
    apply_damage:
        float best = breakable_damage_max_distance;
        long best_edge = -1;
        breakable_surface_break(structure_bsp_index, instanced_geometry_instance_index, breakable_surface_set_index, breakable_surface_index, seed_surface_index,
            &damage_data->epicenter, &damage_data->location, &damage_data->direction);
        record = &((collision_surface *)bsp->surfaces.address)[seed_surface_index];
        long first_edge = record->first_edge_index;
        long edge_index = first_edge;
        do {
            collision_edge *edge = &((collision_edge *)bsp->edges.address)[edge_index];
            short edge_surface = edge->surface_indices[1];
            real_point3d *point_a = &((collision_vertex *)bsp->vertices.address)[edge->vertex_indices[0]].point;
            real_point3d *point_b = &((collision_vertex *)bsp->vertices.address)[edge->vertex_indices[1]].point;
            bool side = seed_surface_index - edge_surface == 0;
            float dist = breakable_surfaces_distance_squared(point_a, point_b);
            if (!(dist >= best)) {
                best_edge = edge_index;
                best = dist;
            }
            edge_index = edge->edge_indices[side];
        } while (edge_index != first_edge);
        edge_index = first_edge;
        do {
            collision_edge *edge = &((collision_edge *)bsp->edges.address)[edge_index];
            bool side = seed_surface_index - edge->surface_indices[1] == 0;
            if (edge_index != best_edge) {
                short nearby_index = edge->surface_indices[!side];
                collision_surface *nearby = &((collision_surface *)bsp->surfaces.address)[nearby_index];
                if ((nearby->flags & FLAG(_collision_surface_breakable_bit)) != 0) {
                    long nearby_surface = nearby->breakable_surface_index;
                    const long &record_surface = record->breakable_surface_index;
                    if (nearby_surface != record_surface) {
                        long nearby_set = nearby->breakable_surface_set_index;
                        if (nearby_set == record->breakable_surface_set_index && is_surfaces_shortest_edge(bsp, nearby_index, edge_index) == 0)
                            breakable_surface_break(structure_bsp_index, instanced_geometry_instance_index, nearby_set, nearby_surface, nearby_index,
                                &damage_data->epicenter, &damage_data->location, 0);
                    }
                }
            }
            edge_index = edge->edge_indices[side];
        } while (edge_index != record->first_edge_index);
    } while (false);
    if (((s_breakable_surface_globals *)g_breakable_surface_globals)->havok_geometry_dirty != 0) {
        havok_notify_static_geometry_modfied(-1, -1, -1, -1, -1);
        ((s_breakable_surface_globals *)g_breakable_surface_globals)->havok_geometry_dirty = 0;
    }
}
class phys_bvh_bytecode;

struct s_scenario_soft_ceiling;

static __forceinline long breakable_surfaces_structure_design_index(long bsp_index)
{
    const scenario *scenario_definition = global_scenario;
    BLAM_ASSUME(scenario_definition != 0);
    return ((const scenario_structure_bsp_reference *)scenario_definition->structure_bsp_references.address)[bsp_index].structure_design.index;
}

// @address 0x100108 scenario_soft_ceilings_object_is_on_kill_surface
extern "C" bool scenario_soft_ceilings_object_is_on_kill_surface(long object_index)
{
    bool result = false;
    const object_datum *object = (object_datum *)((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(object_index)].datum;
    if ((unsigned char)((object->physics_flags >> _object_connected_to_physics_bit) & 1) != 0 && object->parent_object_index == -1) {
        float radius = object->bounding_sphere_radius;
        real_point3d center = object->bounding_sphere_center;
        if (!(radius > 0.3f))
            radius = 0.3f;
        phys_vec4 query_center;
        query_center.set(center.x, center.y, center.z, 0.0f);
        long bsp_index = breakable_surfaces_first_active_structure_bsp();
        do {
            if (bsp_index == -1)
                break;
            long design_index = breakable_surfaces_structure_design_index(bsp_index);
            if (design_index != -1) {
                const s_soft_ceiling_design *design =
                    TAG_GET('sddt', const s_soft_ceiling_design, design_index);
                if (design && design->mopp_size != 0) {
                    const phys_bvh_bytecode *code = design->code;
                    phys_sphere sphere(query_center, radius);
                    phys_inline_array<phys_bvh_primitive_info, 8192> hits;
                    phys_bvh_sphere_vm_query_sphere(code, sphere, &hits);
                    for (long hit_index = 0; hit_index < hits.getSize(); hit_index++) {
                        unsigned long key = hits[hit_index].ID;
                        unsigned long group_index = key >> 16;
                        const s_structure_soft_ceiling *group = &design->groups[group_index];
                        if (group->type == _soft_ceiling_type_soft_kill) {
                            unsigned long triangle_index = key & 0xffff;
                            const s_structure_soft_ceiling_triangle *triangle = &group->triangles[triangle_index];
                            float plane_distance;
                            if (scenario_soft_ceiling_triangle_vs_sphere_fast_test(&design->plane_count, triangle,
                                    &center, radius, &plane_distance) &&
                                scenario_soft_ceiling_from_name(group->name)) {
                                real_vector3d normal;
                                float distance;
                                if (havok_calculate_sphere_vs_triangle_collision(&center, radius, &triangle->vertices[0],
                                        &triangle->vertices[1], &triangle->vertices[2], &normal, &distance) &&
                                    distance - radius < 0.0f) {
                                    result = true;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            bsp_index = breakable_surfaces_next_active_structure_bsp(bsp_index);
        } while (!result);
    }
    return result;
}


// @address 0x74f77a ?breakable_surface_effect_enabled@@3_NA
bool breakable_surface_effect_enabled = true;

static inline const real_quaternion *breakable_surfaces_identity_quaternion() { return global_identity_quaternion; }
// @address 0x125ac0 breakable_surfaces_update
extern "C" void breakable_surfaces_update(void)
{
    long lifetime = (long)((float)game_time_globals->tick_rate * 0.15f + 0.5f);
    real_rectangle3d bounds;
    float area;
    s_breakable_surface_sound_location location;
    breakable_surfaces_update_support();
    if (((s_breakable_surface_globals *)g_breakable_surface_globals)->havok_geometry_dirty) {
        havok_notify_static_geometry_modfied(-1, -1, -1, -1, -1);
        ((s_breakable_surface_globals *)g_breakable_surface_globals)->havok_geometry_dirty = 0;
    }
    s_breakable_surfaces_dispose_iterator iterator;
    iterator.iterator.absolute_index = -1;
    iterator.iterator.index = -1;
    iterator.iterator.data = g_breakable_surface_event_data;
    iterator.event = (s_breakable_surface_set_broken_event *)data_iterator_next(&iterator.iterator);
    while (iterator.event != 0) {
        if (!iterator.event->effects_created) {
            // match: 0x125ac0: the char->short->long widening keeps the event-data and
            // global_game_globals bases in r21/r20; a plain bool test moves them to r22/r21
            const unsigned char &flag = breakable_surface_effect_enabled;
            const unsigned short &value = flag;
            const unsigned long &enabled = value;
            if (enabled != 0 && value != 0) {
                structure_bsp *definition = (structure_bsp *)global_tag_instances[
                    datum_index_to_absolute_index(((scenario_structure_bsp_reference
                        *)global_scenario->structure_bsp_references.address)[iterator.event->structure_bsp_index].structure_bsp.index)].definition;
                collision_bsp *bsp;
                real_matrix4x3 *matrix;
                float scale;
                if (iterator.event->instanced_geometry_instance_index == -1) {
                    bsp = (collision_bsp *)g_collision_bsp_cache.thread_users[get_current_thread_index()].collision_bsps[iterator.event->structure_bsp_index];
                    matrix = 0;
                    scale = 1.0f;
                } else {
                    structure_instanced_geometry_instance *variant = &((structure_instanced_geometry_instance
                        *)definition->instanced_geometry_instances.address)[iterator.event->instanced_geometry_instance_index];
                    bsp = (collision_bsp *)&((structure_instanced_geometry_definition *)g_collision_bsp_cache.users[get_current_thread_index()]
                            .entries[iterator.event->structure_bsp_index]
                            .data)[variant->definition_block_index]
                              .bsp;
                    matrix = &variant->world_transform;
                    scale = variant->world_transform.scale;
                }
                collision_surface *surface = &((collision_surface *)bsp->surfaces.address)[iterator.event->seed_surface_index];
                s_global_material_definition *material = 0;
                short material_index = TAG_BLOCK_GET_ELEMENT(&definition->collision_materials, surface->material_index,
                    structure_collision_material)->runtime_global_material_type.m_index;
                if (material_index != -1 && material_index >= 0 && material_index < global_game_globals->material_count)
                    material = &global_game_globals->global_materials[material_index];
                breakable_surface_surface_list_calculate(&iterator.event->surfaces, &bounds, iterator.event->seed_surface_index,
                    iterator.event->breakable_surface_set_index, iterator.event->broken_surfaces_flags, &area, scale, bsp);
                real_point3d *position = &iterator.event->center;
                position->x = (bounds.x0 + bounds.x1) * 0.5f;
                position->y = (bounds.y0 + bounds.y1) * 0.5f;
                position->z = (bounds.z0 + bounds.z1) * 0.5f;
                if (matrix != 0)
                    matrix4x3_transform_point(matrix, position, position);
                if (material->breakable_surface.index != -1) {
                    s_breakable_surface_definition *effect = (s_breakable_surface_definition
                        *)global_tag_instances[datum_index_to_absolute_index(material->breakable_surface.index)].definition;
                    if (effect->effect.index != -1) {
                        float volume = area * 0.33333334f;
                        volume = PIN(volume, 0.05f, 1.0f);
                        effect_new_breakable_surface(effect->effect.index, iterator.iterator.index, 1.0f, volume);
                    }
                    if (effect->sound.index != -1) {
                        location.sound.position = *position;
                        location.sound.orientation = *breakable_surfaces_identity_quaternion();
                        location.sound.translational_velocity = *global_zero_vector3d;
                        location.location = iterator.event->location;
                        unattached_impulse_sound_new(effect->sound.index, &location.sound, 1.0f);
                    }
                }
            }
            iterator.event->effects_created = 1;
        } else if (game_time_globals->time - iterator.event->game_time > lifetime) {
            s_breakable_surface_set *set = breakable_surface_get_set(iterator.event->structure_bsp_index, iterator.event->instanced_geometry_instance_index,
                iterator.event->breakable_surface_set_index);
            if (set != 0) {
                if (set->broken_event_index == iterator.iterator.index) {
                    set->broken_event_index = iterator.event->next_broken_event_index;
                } else if (set->broken_event_index != -1) {
                    long previous = set->broken_event_index;
                    do {
                        s_breakable_surface_set_broken_event *previous_event = breakable_surfaces_event_get(previous);
                        previous = previous_event->next_broken_event_index;
                        if (previous == iterator.iterator.index) {
                            previous_event->next_broken_event_index = iterator.event->next_broken_event_index;
                            break;
                        }
                    } while (previous != -1);
                }
            }
            datum_delete(g_breakable_surface_event_data, iterator.iterator.index);
        }
        iterator.event = (s_breakable_surface_set_broken_event *)data_iterator_next(&iterator.iterator);
    }
}

t_breakable_surface_globals_allocator g_breakable_surface_globals_allocator;
t_breakable_surface_events_allocator g_breakable_surface_set_broken_event_allocator;
