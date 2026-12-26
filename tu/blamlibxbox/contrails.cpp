// blamlibxbox/contrails.obj: from the records 0x14b590 0x14b6e8 0x14bb18 0x14bdd8 0x232ce8 0x2b4548 0x2b4620 0x2b46d8 0x2b4770 0x2b4840 0x2b4948 0x2b49b0 0x2b4a98 0x2b4b50 0x2b4c38 0x2b4d28 0x2b4ee8 0x2b4f50 0x2b4fa8 0x2b5090 0x2b5130 0x2b5200 0x2b52f0 0x2b5308 0x2b5558 0x2b5630 0x2b5830 0x2b5990 0x2b5b08 0x2b5d00 0x2b5d08 0x2b5e68 0x2b6018 0x2b60d0 0x2b6170 0x2b6190 0x2b6230 0x2b6250 0x2b62f0 0x2b6310 0x2b63b0 0x2b6ff8 0x45f268 0x45f2c8 0x45fd80 0x45fe20 0x461210 0x552d60
// @address 0x8e6404 effect_globals
// @address 0x1201ff8 g_beam_location_data
#include "effects/effect_runtime_storage.h"
// @address 0x1201f90 g_light_volume_system_data
// @address 0x1201ff4 g_light_volume_location_data
// @address 0x1202014 g_light_volume_data
// @address 0x1202004 g_contrail_gpu_data
// @address 0x1202020 g_contrail_gpu_row_data
#include "effects/particle_array_globals.h"
#include "memory/tls_data_arrays.h"
// @flags /TP /O2
#include <xtl.h>
#include "math/matrix_math_types.h"
#include "effects/effect_array_globals.h"
#include "memory/data_types.h"
#include "gpu_particle/contrail_update_shader_pair.h"
// @address 0x2cc1b8 ?evaluate@?$c_editable_property@Vc_light_volume_states@@@@QBAMPBVc_light_volume_states@@@Z
// @address 0x243908 ?__tls_set_g_effect_lightprobe_slot_data_allocator@@YAXPAX@Z
// @address 0x2cc9f0 ?__tls_set_g_beam_location_allocator@@YAXPAX@Z
// @address 0x4760e0 ?__tls_set_g_particle_emitter_gpu_data_array_allocator@@YAXPAX@Z
// @address 0x56cbc8 ?__tls_set_g_tracking_data_allocator@@YAXPAX@Z
// @address 0x2ca650 ?__tls_set_g_contrail_location_allocator@@YAXPAX@Z
// @address 0x2cb790 ?__tls_set_g_contrail_profile_allocator@@YAXPAX@Z
// @address 0x2c9e70 ?__tls_set_g_contrail_system_allocator@@YAXPAX@Z
// @address 0x1fca48 ?data_delete_all@@YAXPAUs_data_array@@@Z
// @address 0x1fc628 ?data_new@@YAPAUs_data_array@@PBDJJJPAVc_allocation_base@@@Z
// @address 0x1fccf8 ?data_set_new_base_address@@YAXPAPAUs_data_array@@PAU1@@Z
// @address 0xbac50 ?datum_new@@YAJPAUs_data_array@@@Z
// @address 0x4782c8 ?initialize_shaders@c_contrail_gpu@@CAXXZ
// @address 0x1e6a08 ?restricted_region_free_member@@YAXJJ@Z
// @address 0x481d90 ?rasterizer_vertex_get_stride_from_declaration@@YAEPBUrasterizer_vertex_declaration@@@Z
// @address 0x2ca3d8 ?query_effect@c_contrail_system@@QAAXM@Z
#include "cseries/crt_xdk.h"
#include <stdlib.h>
#include "tag_files/tag_types.h"
#include "cache/restricted_memory_regions.h"
#include "effects/contrails.h"
#include "effects/decals.h"
#include "hs/hs_runtime.h"
#include "hs/object_lists.h"
#include "rasterizer/rasterizer_vertex_definitions.h"
#include "effects/effects.h"
#include "gpu_particle/contrail_gpu_types.h"
#include "gpu_particle/contrail_gpu.h"
#include "gpu_particle/particle_block.h"
#include "effects/particle.h"
#include "effects/light_volume_types.h"
#include "effects/light_volume_definition_types.h"
#include "effects/effect_globals_definition.h"
#include "effects/transparent_sort_layer_types.h"
#include "effects/event_status_types.h"
#include "render/render_objects_static_lighting.h"
#include "rasterizer/rasterizer_vertex_types.h"
#include "math/real_math_types.h"
#include "effects/beam_states.h"
#include "effects/beams_globals.h"
#include "cache/restricted_memory.h"
#include "cache/restricted_memory_registration.h"
#include "math/function_definitions.h"
#include "effects/contrails_globals.h"
#include "gpu_particle/gpu_particle_globals.h"
#include "memory/data.h"
#include "math/random_math_range.h"
#include "cache/cache_files.h"
#include "visibility/visibility_projections_and_volumes.h"
#include "math/real_math_globals.h"

#include "effects/effect_lightprobe_slot_data.h"



#include "effects/light_volume_states.h"

#include "gpu_particle/contrail_queue_system.h"
#include "gpu_particle/spawn_shader_pair.h"
#include "gpu_particle/contrail_shader_globals.h"
#include "effects/contrail_profile.h"
#include "effects/contrail.h"
#include "effects/contrail_location.h"
#include "effects/contrail_system.h"
#include "effects/editable_property.h"
#include "effects/contrail_definition_types.h"
#include "tag_files/tag_groups.h"
#include "effects/contrail_states_types.h"
#include "cache/restricted_memory_layout.h"
#include "multithreading/thread_tls.h"
#include "cache/restricted_memory_regions_inline.h"
#include "effects/contrail_gpu.h"
#include "math/real_math.h"
#include "scenario/scenario_resource_registry.h"

void __tls_set_g_effect_lightprobe_slot_data_allocator(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_effect_lightprobe_slot_data, (s_data_array *)new_address);
}
static __forceinline void invalidate_data_array(s_data_array *array)
{
    array->valid = false;
}

// @address 0x7df418 g_contrail_spawn_shaders

static __forceinline void contrails_make_data_valid(s_data_array *data)
{
    data->valid = true;
    data_delete_all(data);
}
__forceinline c_contrail_gpu *c_contrail_gpu::get(long datum_index)
{
        return datum_get<c_contrail_gpu>((s_data_array *)g_contrail_gpu_data, datum_index);
    }
__forceinline void c_contrail_gpu::initialize_for_map()
{
        initialize_shaders();
        x_queued_buffer_system.reset_active();
        contrails_make_data_valid((s_data_array *)g_contrail_gpu_data);
        contrails_make_data_valid((s_data_array *)g_contrail_gpu_row_data);
    }
__forceinline void c_contrail_gpu::dispose_from_map()
{
        invalidate_data_array((s_data_array *)g_contrail_gpu_row_data);
        invalidate_data_array((s_data_array *)g_contrail_gpu_data);
        x_queued_buffer_system.reset_active();
        dispose_shaders();
    }

// @address 0x7df468 g_contrail_update_shaders

__forceinline void c_contrail_gpu::dispose_shaders()
{
    g_contrail_spawn_shaders.dispose();
    g_contrail_update_shaders.dispose();
    g_contrail_render_vertex_shader.shader_reference = 0;
}


__forceinline void c_contrail_profile::initialize_for_map() { contrails_make_data_valid((s_data_array *)g_contrail_profile_data); }
__forceinline void c_contrail_profile::dispose_from_map() { invalidate_data_array((s_data_array *)g_contrail_profile_data); }
__forceinline void c_contrail::initialize_for_map() { contrails_make_data_valid(g_contrail_data_array); }
__forceinline void c_contrail::dispose_from_map() { invalidate_data_array(g_contrail_data_array); }
__forceinline void c_contrail_location::initialize_for_map() { contrails_make_data_valid(g_contrail_location_data); }
__forceinline void c_contrail_location::dispose_from_map() { invalidate_data_array(g_contrail_location_data); }

static __forceinline float contrail_real_random_range(unsigned long *seed, float minimum, float maximum)
{
    random_seed_next(seed);
    float fraction = (float)(*seed >> 16) * 1.5259022e-05f;
    return minimum + fraction * (maximum - minimum);
}
__forceinline float c_contrail::real_internal_random_range(float lower_bound, float upper_bound) const
{
    return contrail_real_random_range(&random_seed_starter, lower_bound, upper_bound);
}


__forceinline long c_contrail_gpu::create(long owner)
{
    long index = datum_new((s_data_array *)g_contrail_gpu_data);
    c_contrail_gpu *gpu = &((c_contrail_gpu *)((s_data_array *)g_contrail_gpu_data)->data)[(unsigned short)index];
    gpu->contrail_index = owner;
    gpu->row_head = -1;
    gpu->profile_count = 0;
    gpu->flags = 0;
    return index;
}
static __forceinline const c_contrail_definition *contrail_get_definition(const c_contrail *contrail)
{
    const c_contrail_location *location = c_contrail_location::get(contrail->m_parent_location_index);
    const char *system_data = g_contrail_system_data->data;
    const c_contrail_system *system = (const c_contrail_system *)(system_data + (unsigned short)location->m_parent_system_index * sizeof(c_contrail_system));
    const c_contrail_system_definition *definition =
        (const c_contrail_system_definition *)((void *)tag_get(0, system->definition_index));
    return &definition->contrails[contrail->m_definition_block_index];
}

// @address 0x8e6410 c_contrail_states::x_force_used_states
extern "C" {
unsigned long c_contrail_states::x_force_used_states;
}
// @address 0x15b600 ?frame_advance_all@c_contrail_system@@SAXM@Z
void c_contrail_system::frame_advance_all(float delta_time)
{
    if (!(delta_time <= 0.0f)) {
        c_data_iterator<c_contrail_system> iterator;
        iterator.begin(g_contrail_system_data);
        while (iterator.next()) {
            c_contrail_system *system = iterator.get_datum();
            system->query_effect(delta_time);
            if (system->get_should_pulse()) system->pulse(delta_time, false);
        }
    }
    c_data_iterator<c_contrail_system> iterator;
    iterator.begin(g_contrail_system_data);
    while (iterator.next()) {
        c_contrail_system *system = iterator.get_datum();
        if (system->get_should_frame_advance()) system->frame_advance(delta_time);
        if (!system->get_should_live() && !system->get_should_frame_advance()) contrail_system_destroy(iterator.get_index());
    }
}
// @address 0x15be48 light_volume_frame_advance
static __forceinline const c_light_volume_definition *light_volume_get_definition(const c_light_volume *light_volume)
{
    const c_light_volume_location *location = datum_get<c_light_volume_location>(g_light_volume_location_data, light_volume->m_parent_location_index);
    const c_light_volume_system *system = datum_get<c_light_volume_system>(g_light_volume_system_data, location->m_parent_system_index);
    const c_light_volume_system_definition *definition =
        (const c_light_volume_system_definition *)((void *)tag_get(0, system->m_definition_index));
    return &definition->m_light_volumes.begin()[light_volume->m_definition_block_index];
}

float c_editable_property<c_light_volume_states>::evaluate(const c_light_volume_states *states) const
{
    return c_editable_property_base::evaluate(states);
}

static __forceinline void light_volume_evaluate_property(const c_light_volume_definition *definition,
    c_editable_property<c_light_volume_states> c_light_volume_definition::*property, long *value,
    const c_light_volume_states *states)
{
    if (*value == -1 || !(definition->*property).is_constant_over_time())
        *(float *)value = (definition->*property).evaluate(states);
}

void light_volume_frame_advance(c_light_volume *light_volume, float delta_time, c_light_volume_states *light_volume_states)
{
    if (light_volume != light_volume_states->m_light_volume) {
        unsigned long valid = light_volume_states->m_valid_states;
        light_volume_states->m_light_volume = light_volume;
        light_volume_states->m_valid_states = valid & ~0x30;
        light_volume_states_update_states(light_volume_states, 48);
    }
    const c_light_volume_definition *definition = light_volume_get_definition(light_volume);
    light_volume_evaluate_property(definition, &c_light_volume_definition::m_length,
        (long *)&light_volume->m_length, light_volume_states);
    light_volume_evaluate_property(definition, &c_light_volume_definition::m_offset,
        (long *)&light_volume->m_offset, light_volume_states);
    light_volume_evaluate_property(definition, &c_light_volume_definition::m_profile_density,
        (long *)&light_volume->m_profile_density, light_volume_states);
    light_volume_evaluate_property(definition, &c_light_volume_definition::m_profile_length,
        (long *)&light_volume->m_profile_length, light_volume_states);
}

// @address 0x2c9e88 contrail_system_initialize_for_game
extern "C" void contrail_system_initialize_for_game()
{
    g_contrail_system_data = data_new("contrail_system", 160, sizeof(c_contrail_system), 0, (c_allocation_base *)&g_contrail_system_allocator);
    g_contrail_location_data = data_new("contrail", 160, sizeof(c_contrail_location), 0,
        (c_allocation_base *)&g_contrail_location_allocator);
    g_contrail_data_array = data_new("contrail", 160, sizeof(c_contrail), 0, (c_allocation_base *)&g_contrail_allocator);
    g_contrail_profile_data = data_new("contrail_profile", 1, sizeof(c_contrail_profile), 0,
        (c_allocation_base *)&g_contrail_profile_allocator);
    contrail_gpu_initialize_for_game();
}



// @address 0x2c9f60 ?initialize_for_map@c_contrail_system@@SAXXZ
void c_contrail_system::initialize_for_map()
{
    contrails_make_data_valid(g_contrail_system_data);
    c_contrail_location::initialize_for_map();
    c_contrail::initialize_for_map();
    c_contrail_profile::initialize_for_map();
    c_contrail_gpu::initialize_for_map();
}

// @address 0x2ca018 ?dispose_from_map@c_contrail_system@@SAXXZ
void c_contrail_system::dispose_from_map()
{
    c_contrail_gpu::dispose_from_map();
    c_contrail_profile::dispose_from_map();
    c_contrail::dispose_from_map();
    c_contrail_location::dispose_from_map();
    invalidate_data_array(g_contrail_system_data);
}

static __forceinline void contrails_destroy_system(long index)
{
    if (index != -1) {
        c_contrail_system *system = c_contrail_system::get(index);
        long location_index = system->m_first_location_index;
        system->m_first_location_index = -1;
        if (location_index != -1) {
            c_contrail_location::destroy(location_index);
        }
        ::datum_delete(g_contrail_system_data, index);
    }
}

// @address 0x2ca0b0 contrail_system_prepare_for_non_bsp_zone_set_switch
extern "C" void contrail_system_prepare_for_non_bsp_zone_set_switch(const s_game_non_bsp_zone_set *old_non_bsp_zone_set, const s_game_non_bsp_zone_set *new_non_bsp_zone_set,
    c_scenario_resource_registry *pending_zone_registry)
{
    c_data_iterator<c_contrail_system> iterator;
    iterator.begin(g_contrail_system_data);
    while (iterator.next()) {
        c_contrail_system *system = iterator.get_datum();
        long definition_index = system->definition_index & 65535;
        if (!pending_zone_registry->is_tag_available(definition_index))
            contrails_destroy_system(iterator.get_index());
    }
}

// @address 0x2ca180 ?create@c_contrail_system@@SAJEJJEJJE@Z
long c_contrail_system::create(unsigned char priority, long definition_index, long effect_index, unsigned char event_block_index, long event_counter, long effect_definition_index, unsigned char camera_mode)
{
    long result = -1;
    if (g_contrail_system_data->actual_count + 1 <=
        effect_globals->component_holdbacks[_effect_holdback_type_contrail_system].holdbacks[priority].m_budget) {
        long index = datum_new(g_contrail_system_data);
        c_contrail_system *system = get(index);
        system->definition_index = definition_index;
        system->m_priority = priority;
        system->m_effect_index = effect_index;
        system->m_event_block_index = event_block_index;
        system->m_event_counter = (short)event_counter;
        system->m_first_location_index = -1;
        system->m_age = 0.0f;
        system->m_effect_scale_a = 0.0f;
        system->m_effect_scale_b = 0.0f;
        system->m_camera_mode = camera_mode;
        system->m_first_person_user_mask = -1;
        system->m_lod = 0;
        system->set_flag(FLAG(_contrail_system_should_live_bit), true);
        system->set_flag(FLAG(_contrail_system_should_pulse_bit), true);
        system->set_flag(FLAG(_contrail_system_should_frame_advance_bit), false);
        system->set_flag(FLAG(_contrail_system_should_render_bit), false);
        system->set_flag(FLAG(_contrail_system_ever_frame_advanced_bit), false);
        g_contrail_system_last_allocation_succeeded[priority] = true;
        result = index;
    } else {
        g_contrail_system_last_allocation_succeeded[priority] = false;
    }
    return result;
}

// @address 0x2ca288 contrail_system_destroy
extern "C" void contrail_system_destroy(long datum_index)
{
    contrails_destroy_system(datum_index);
}

static __forceinline void contrails_location_add_sibling(c_contrail_location *location, long sibling_index)
{
    if (location->m_next_sibling_index == -1) location->m_next_sibling_index = sibling_index;
    else {
        c_contrail_location *next = c_contrail_location::get(location->m_next_sibling_index);
        next->add_sibling(sibling_index);
    }
}
// @address 0x2ca2f0 ?add_contrail_location@c_contrail_system@@QAAJPBUreal_matrix4x3@@K@Z
long c_contrail_system::add_contrail_location(const real_matrix4x3 *matrix, unsigned long random_seed)
{
    long system_index = (this - (c_contrail_system *)g_contrail_system_data->data) | (identifier << 16);
    long index = c_contrail_location::create(m_priority, system_index, matrix, random_seed);
    if (index != -1) {
        if (m_first_location_index == -1) m_first_location_index = index;
        else {
            c_contrail_location *location = c_contrail_location::get(m_first_location_index);
            contrails_location_add_sibling(location, index);
        }
    }
    return index;
}

// @address 0x2ca490 ?pulse@c_contrail_system@@QAAXM_N@Z
// @address 0x2ca3d8 ?query_effect@c_contrail_system@@QAAXM@Z
void c_contrail_system::query_effect(float delta_time)
{
    if (!(delta_time <= 0.0f))
        effect_update_contrail_system((s_effect_update_location *)this, delta_time);
    unsigned long status = effect_get_event_status(m_effect_index, m_event_block_index, m_event_counter, &m_age);
    if (status >= _event_dormant) {
        if (status != _event_dormant)
            m_flags &= ~(FLAG(_contrail_system_should_live_bit) | FLAG(_contrail_system_should_pulse_bit));
        else
            set_flag(FLAG(_contrail_system_should_pulse_bit), m_age == 0.0f);
    } else {
        m_flags |= FLAG(_contrail_system_should_pulse_bit);
    }
}
void c_contrail_system::pulse(float delta_time, bool force_profile)
{
    c_contrail_states states;
    states.set_contrail_system(this);
    long index = m_first_location_index;
    while (index != -1) {
        c_contrail_location *location = c_contrail_location::get(index);
        contrail_location_pulse(location, delta_time, force_profile || !get_should_pulse(), &states);
        index = location->m_next_sibling_index;
    }
    set_flag(FLAG(_contrail_system_should_frame_advance_bit), true);
}
// @address 0x2ca668 ?create@c_contrail_location@@SAJEJPBUreal_matrix4x3@@K@Z
long c_contrail_location::create(unsigned char priority, long parent_index, const real_matrix4x3 *matrix, unsigned long random_seed)
{
    long result = -1;
    if (g_contrail_location_data->actual_count + 1 <=
        effect_globals->component_holdbacks[_effect_holdback_type_contrail_location].holdbacks[priority].m_budget) {
        result = datum_new(g_contrail_location_data);
        c_contrail_location *location = get(result);
        location->m_next_sibling_index = -1;
        location->m_parent_system_index = parent_index;
        location->m_first_contrail_index = -1;
        location->matrix = *matrix;
        location->origin = matrix->position;
        location->velocity = *global_zero_vector3d;
        const c_contrail_system *system = c_contrail_system::get(parent_index);
        const c_contrail_system_definition *definition =
            (const c_contrail_system_definition *)tag_get(0, system->definition_index);
        c_contrail *previous = 0;
        for (long i = 0; i < definition->contrails_count; ++i) {
            long index = c_contrail::create(priority, result, i, random_seed);
            if (index != -1) {
                if (previous) previous->m_next_sibling_index = index;
                else location->m_first_contrail_index = index;
                previous = c_contrail::get(index);
            }
        }
        g_contrail_location_last_allocation_succeeded[priority] = true;
    } else {
        g_contrail_location_last_allocation_succeeded[priority] = false;
    }
    return result;
}

// @address 0x2ca828 ?destroy@c_contrail_location@@SAXJ@Z
void c_contrail_location::destroy(long datum_index)
{
    c_contrail_location *location = get(datum_index);
    if (location->m_first_contrail_index != -1) {
        c_contrail::destroy(location->m_first_contrail_index);
    }
    if (location->m_next_sibling_index != -1) {
        destroy(location->m_next_sibling_index);
    }
    ::datum_delete(g_contrail_location_data, datum_index);
}

// @address 0x2ca890 ?add_sibling@c_contrail_location@@QAAXJ@Z
void c_contrail_location::add_sibling(long sibling_index)
{
    if (m_next_sibling_index == -1) {
        m_next_sibling_index = sibling_index;
    } else {
        c_contrail_location *next;
        next = get(m_next_sibling_index);
        next->add_sibling(sibling_index);
    }
}

// @address 0x2ca8e8 contrail_location_move_to
extern "C" void contrail_location_move_to(c_contrail_location *location, float delta_time, const real_matrix4x3 *matrix)
{
    real_point3d old_position = location->matrix.position;
    location->matrix = *matrix;
    real_vector3d velocity;
    if (delta_time == 0.0f) {
        velocity = *global_zero_vector3d;
    } else {
        float inverse_delta_time = 1.0f / delta_time;
        velocity.i = (old_position.x - location->matrix.position.x) * inverse_delta_time;
        velocity.j = (old_position.y - location->matrix.position.y) * inverse_delta_time;
        velocity.k = (old_position.z - location->matrix.position.z) * inverse_delta_time;
    }
    location->velocity = velocity;
}

// @address 0x2ca9d0 contrail_location_pulse
extern "C" void contrail_location_pulse(c_contrail_location *location, float delta_time, bool force_profile, c_contrail_states *contrail_states)
{
    if (location != contrail_states->m_contrail_location) {
        contrail_states->m_contrail_location = location;
        contrail_states->valid_states &= ~FLAG(c_contrail_states::_location_speed);
        contrail_states->update_states(0x800);
    }
    long index = location->m_first_contrail_index;
    while (index != -1) {
        c_contrail *contrail = c_contrail::get(index);
        contrail->pulse(delta_time, force_profile, contrail_states);
        index = contrail->m_next_sibling_index;
    }
}


__forceinline void c_contrail::frame_advance(float delta_time)
{
    c_contrail_gpu *gpu = c_contrail_gpu::get(m_contrail_gpu_index);
    set_should_frame_advance(gpu->get_alive());
}

// @address 0x2caa70 ?frame_advance@c_contrail_location@@QAAXM@Z
void c_contrail_location::frame_advance(float delta_time)
{
    bool should_frame_advance = false;
    long index = m_first_contrail_index;
    while (index != -1) {
        c_contrail *contrail = c_contrail::get(index);
        contrail->frame_advance(delta_time);
        should_frame_advance = should_frame_advance || contrail->get_should_frame_advance();
        index = contrail->get_next_sibling_index();
    }
    set_should_frame_advance(should_frame_advance);
}

// @address 0x2cac30 __tls_set_g_contrail_allocator
void __tls_set_g_contrail_allocator(void *new_address)
{
    data_set_new_base_address(&g_contrail_data_array, (s_data_array *)new_address);
}

// @address 0x2cac48 ?create@c_contrail@@SAJEJJK@Z
long c_contrail::create(unsigned char priority, long parent_index, long definition_block_index, unsigned long random_seed)
{
    long index = -1;
    if (g_contrail_data_array->actual_count + 1 <= effect_globals->component_holdbacks[_effect_holdback_type_contrail].holdbacks[priority].m_budget) {
        index = datum_new(g_contrail_data_array);
        c_contrail *contrail = get(index);
        contrail->m_parent_location_index = parent_index;
        contrail->m_definition_block_index = definition_block_index;
        contrail->m_next_sibling_index = -1;
        contrail->m_first_profile_index = -1;
        contrail->m_contrail_gpu_index = c_contrail_gpu::create(index);
        const c_contrail_definition *definition = contrail_get_definition(contrail);
        contrail->flags = 0;
        contrail->set_should_frame_advance(false);
        contrail->random_seed_starter = random_seed;
        for (long random_index = 0; random_index < 2; ++random_index)
            contrail->random_seed[random_index] = contrail->real_internal_random_range(0.0f, 1.0f);
        contrail->profile_accumulator = 0.0f;
        contrail->length = 0.0f;
        contrail->previous_profile_position = *global_origin3d;
        contrail->initial0 = (bool)((definition->m_appearance_flags >> c_contrail_definition::_random_u_offset_bit) & 1) ? contrail->random_seed[0] : 0.0f;
        contrail->initial1 = (bool)((definition->m_appearance_flags >> c_contrail_definition::_random_v_offset_bit) & 1) ? contrail->random_seed[1] : 0.0f;
        contrail->m_emission_rate = -1;
        contrail->m_profile_lifespan = -1;
        g_contrail_last_allocation_succeeded[priority] = true;
    } else {
        g_contrail_last_allocation_succeeded[priority] = false;
    }
    return index;
}

// @address 0x2cae98 ?destroy@c_contrail@@SAXJ@Z
void c_contrail::destroy(long datum_index)
{
    c_contrail *contrail = get(datum_index);
    long profile_index = contrail->m_first_profile_index;
    while (profile_index != -1) {
        c_contrail_profile *profile = c_contrail_profile::get(profile_index);
        long next_profile_index = profile->get_next_sibling_index();
        c_contrail_profile::destroy(profile_index);
        profile_index = next_profile_index;
    }
    long gpu_index = contrail->m_contrail_gpu_index;
    if (gpu_index != -1) {
        c_contrail_gpu *gpu = c_contrail_gpu::get(gpu_index);
        contrail_gpu_row_destroy(gpu->row_head, true);
        gpu->profile_count = 0;
        gpu->row_head = -1;
        gpu->flags = 0;
        ::datum_delete((s_data_array *)g_contrail_gpu_data, gpu_index);
    }
    long sibling_index = contrail->m_next_sibling_index;
    if (sibling_index != -1) {
        destroy(sibling_index);
    }
    ::datum_delete(g_contrail_data_array, datum_index);
}

static __forceinline c_contrail_gpu *contrails_gpu_get(long index)
{
    return datum_get<c_contrail_gpu>((s_data_array *)g_contrail_gpu_data, index);
}
// @address 0x2cb170 ?create_profile@c_contrail@@AAAXKPAVc_contrail_states@@_NPBTreal_point3d@@M@Z
void c_contrail::create_profile(unsigned long priority, c_contrail_states *contrail_states, bool temporary, const real_point3d *direction, float profile_distance)
{
    long profile_index = m_first_profile_index;
    if (profile_index == -1 || !c_contrail_profile::get(profile_index)->get_temporary())
        profile_index = c_contrail_profile::create(this);
    if (profile_index != -1) {
        c_contrail_profile *profile = c_contrail_profile::get(profile_index);
        if (profile_index != m_first_profile_index) {
            profile->m_next_sibling_index = m_first_profile_index;
            m_first_profile_index = profile_index;
        }
        initialize_profile(profile, contrail_states, direction, profile_distance);
        profile->set_temporary(temporary);
        if (!temporary) {
            flags |= FLAG(_contrail_initialized_bit);
            previous_profile_position = profile->position;
            length = profile->cumulative_length;
        }
        c_contrail_gpu *gpu = contrails_gpu_get(m_contrail_gpu_index);
        gpu->queue_profile(priority, (c_contrail_profile const *)profile, temporary);
        c_contrail_profile::destroy(profile_index);
        m_first_profile_index = -1;
    }
}

// @address 0x2cb640 ?render_callback@c_contrail@@CAXPBXJ@Z
void c_contrail::render_callback(const void *user_data, long user_context)
{
    ((const c_contrail *)user_data)->render();
}

static __forceinline const c_contrail_location *contrails_profile_location_get(long index)
{
    return datum_get<c_contrail_location>(g_contrail_location_data, index);
}
// @address 0x2cb648 ?render@c_contrail@@QBAXXZ
void c_contrail::render() const
{
    c_contrail_states states;
    const c_contrail_location *location = contrails_profile_location_get(m_parent_location_index);
    const char *system_data = g_contrail_system_data->data;
    states.set_contrail_system((const c_contrail_system *)(system_data + (unsigned short)location->m_parent_system_index * sizeof(c_contrail_system)));
    if (c_contrail_location::get(m_parent_location_index) != states.m_contrail_location) {
        states.m_contrail_location = c_contrail_location::get(m_parent_location_index);
        states.valid_states &= ~FLAG(c_contrail_states::_location_speed);
        states.update_states(0x800);
    }
    if (this != states.contrail) {
        states.contrail = this;
        states.valid_states &= ~(FLAG(c_contrail_states::_contrail_correlation_1) | FLAG(c_contrail_states::_contrail_correlation_2));
        states.update_states(0x600);
    }
    c_contrail_gpu::get(m_contrail_gpu_index)->render(&states);
}

// @address 0x2cb7a8 ?create@c_contrail_profile@@SAJPBVc_contrail@@@Z
long c_contrail_profile::create(const c_contrail *contrail)
{
    long index = datum_new((s_data_array *)g_contrail_profile_data);
    if (index != -1) {
        c_contrail_profile *profile = get(index);
        profile->m_next_sibling_index = -1;
        profile->flags = 0;
        profile->age = 0.0f;
        for (long random_index = 0; random_index < 4; ++random_index) {
            profile->m_random_seed[random_index] = (unsigned short)(long)(contrail->real_internal_random_range(0.0f, 1.0f) * 65535.0f);
        }
        g_contrail_profile_last_allocation_succeeded = true;
    } else {
        g_contrail_profile_last_allocation_succeeded = false;
    }
    return index;
}


// @address 0x2cb958 ?evaluate@?$c_editable_property@Vc_contrail_states@@@@QBAMPBVc_contrail_states@@@Z
float c_editable_property<c_contrail_states>::evaluate(const c_contrail_states *states) const
{
    if (m_flags & FLAG(_bit_is_constant))
        return m_constant_value;
    float value = m_function.evaluate_scalar(states->m_state_values[m_input_index], states->m_state_values[m_range_input_index]);
    int modifier_input = m_output_modifier_input_index;
    if (modifier_input != -1)
    {
        switch (m_output_modifier_type)
        {
        case _output_modifier_add: value = states->m_state_values[modifier_input] + value; break;
        case _output_modifier_multiply: value = states->m_state_values[modifier_input] * value; break;
        }
    }
    return value;
}

// @address 0x2cba10 ?allocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_contrail_system_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_system_allocator>::allocate(unsigned int size, const char *name)
{
    long member_index = g_restricted_regions[k_game_state_render_region].add_member(name, "", size, 0, __tls_set_g_contrail_system_allocator, 0, 0);
    data_set_new_base_address(&g_contrail_system_data, (s_data_array *)restricted_region_get_member_address(k_game_state_render_region, member_index));
    m_member_index = member_index;
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_render_region, m_member_index);
}

// @address 0x2cbab0 ?deallocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_contrail_system_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_system_allocator>::deallocate(void *address)
{
    g_contrail_system_data = 0;
    restricted_region_free_member(k_game_state_render_region, m_member_index);
}

// @address 0x2cbad0 ?allocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_contrail_location_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_location_allocator>::allocate(unsigned int size, const char *name)
{
    long member_index = g_restricted_regions[k_game_state_render_region].add_member(name, "", size, 0, __tls_set_g_contrail_location_allocator, 0, 0);
    data_set_new_base_address(&g_contrail_location_data, (s_data_array *)restricted_region_get_member_address(k_game_state_render_region, member_index));
    m_member_index = member_index;
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_render_region, m_member_index);
}

// @address 0x2cbb70 ?deallocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_contrail_location_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_location_allocator>::deallocate(void *address)
{
    g_contrail_location_data = 0;
    restricted_region_free_member(k_game_state_render_region, m_member_index);
}

// @address 0x2cbb90 ?allocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_contrail_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_allocator>::allocate(unsigned int size, const char *name)
{
    long member_index = g_restricted_regions[k_game_state_render_region].add_member(name, "", size, 0, __tls_set_g_contrail_allocator, 0, 0);
    data_set_new_base_address(&g_contrail_data_array, (s_data_array *)restricted_region_get_member_address(k_game_state_render_region, member_index));
    m_member_index = member_index;
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_render_region, m_member_index);
}

// @address 0x2cbc30 ?deallocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_contrail_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_allocator>::deallocate(void *address)
{
    g_contrail_data_array = 0;
    restricted_region_free_member(k_game_state_render_region, m_member_index);
}

// @address 0x2cbc50 ?allocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_contrail_profile_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_profile_allocator>::allocate(unsigned int size, const char *name)
{
    long member_index = g_restricted_regions[k_game_state_render_region].add_member(name, "", size, 0, __tls_set_g_contrail_profile_allocator, 0, 0);
    data_set_new_base_address(&g_contrail_profile_data, (s_data_array *)restricted_region_get_member_address(k_game_state_render_region, member_index));
    m_member_index = member_index;
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_render_region, m_member_index);
}

// @address 0x2cbcf0 ?deallocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_contrail_profile_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_profile_allocator>::deallocate(void *address)
{
    g_contrail_profile_data = 0;
    restricted_region_free_member(k_game_state_render_region, m_member_index);
}

void __tls_set_g_beam_location_allocator(void *new_address)
{
    data_set_new_base_address(&g_beam_location_data, (s_data_array *)new_address);
}

// @address 0x476080 ?particle_emitter_gpu_try_and_get@@YAPAXH@Z
void *particle_emitter_gpu_try_and_get(int handle)
{
    s_data_array *data = (s_data_array *)g_particle_emitter_gpu_data;
    void *result = 0;
    if (handle != -1) {
        int absolute_index = handle & 0xffff;
        if (absolute_index < data->count) {
            short *datum = (short *)(data->data + data->size * absolute_index);
            int identifier = *datum;
            if (identifier != 0 && identifier == (handle >> 16))
                result = datum;
        }
    }
    return result;
}

void __tls_set_g_particle_emitter_gpu_data_array_allocator(void *object)
{
    data_set_new_base_address((s_data_array **)&g_particle_emitter_gpu_data, (s_data_array *)object);
}

void __tls_set_g_tracking_data_allocator(void *new_address)
{
    data_set_new_base_address(&tracking_data, (s_data_array *)new_address);
}

// @address 0x2ca578 ?frame_advance@c_contrail_system@@QAAXM@Z
void c_contrail_system::frame_advance(float delta_time)
{
    bool should_frame_advance = false;
    for (long location_index = m_first_location_index; location_index != -1;) {
        c_contrail_location *location = c_contrail_location::get(location_index);
        location->frame_advance(delta_time);
        should_frame_advance = should_frame_advance || (location->flags & FLAG(c_contrail_location::_contrail_location_should_frame_advance_bit)) != 0;
        location_index = location->m_next_sibling_index;
    }
    set_flag(FLAG(_contrail_system_should_frame_advance_bit), should_frame_advance);
    set_flag(FLAG(_contrail_system_should_render_bit), should_frame_advance);
    set_flag(FLAG(_contrail_system_ever_frame_advanced_bit), true);
}


// @address 0x476b88 ?allocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_particle_emitter_gpu_data_array_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_emitter_gpu_data_array_allocator>::allocate(unsigned int size, const char *name)
{
    long member_index = restricted_memory_register_member(&g_restricted_regions[k_game_state_render_region], name, "", size, 0,
        __tls_set_g_particle_emitter_gpu_data_array_allocator, 0, 0);
    data_set_new_base_address((s_data_array **)&g_particle_emitter_gpu_data,
        (s_data_array *)restricted_region_get_member_address(k_game_state_render_region, member_index));
    m_member_index = member_index;
    m_thread_id = get_current_thread_index();
    return restricted_region_get_member_address(k_game_state_render_region, member_index);
}
// @address 0x476c28 ?deallocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_particle_emitter_gpu_data_array_allocator@@YAXPAX@Z@@UAAXPAX@Z
template<> void t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_emitter_gpu_data_array_allocator>::deallocate(void *address)
{
    g_particle_emitter_gpu_data = 0;
    restricted_region_free_member(k_game_state_render_region, m_member_index);
}
// @address 0x7df3d8 c_contrail_gpu::x_overall_storage
// @address 0x7df3c0 g_contrail_gpu_row_allocator
// @address 0x7df3cc g_contrail_gpu_emitter_allocator

// @address 0x478028 contrail_gpu_initialize_for_game
extern "C" void contrail_gpu_initialize_for_game(void)
{
    g_contrail_gpu_data = (s_data_array *)data_new((char *)"c_contrail_gpu", 160, 16, 0, (c_allocation_base *)&g_contrail_gpu_allocator);
    g_contrail_gpu_data = (s_data_array *)data_new((char *)"c_contrail_gpu::s_row", 160, 20, 0, (c_allocation_base *)&g_contrail_gpu_row_allocator);
    int size = rasterizer_vertex_get_stride_from_declaration(
        &g_rasterizer_vertex_buffer_declarations[c_contrail_gpu::x_overall_storage.format]);
    int count = c_contrail_gpu::x_overall_storage.element_count;
    size *= c_contrail_gpu::x_overall_storage.element_size;
    size *= count;
    g_contrail_gpu_buffer_address = g_contrail_gpu_emitter_allocator.reserve_memory("c_particle_emitter_gpu",
        "x_gamestate_storage", (size + 127) & 0xffffff80, 7);
    contrail_gpu_refresh_vertex_buffers(&c_contrail_gpu::x_queued_buffer_system);
    return;
}
// @address 0x15bb88 light_volume_system_frame_advance
// @address 0x8e6484 c_light_volume_states::x_force_used_states
extern "C" {
unsigned long c_light_volume_states::x_force_used_states;
}

extern "C" void light_volume_system_frame_advance(c_light_volume_system *system, float delta_time)
{
    c_light_volume_states states;
    states.m_state_values[c_light_volume_states::_invalid] = visibility_projections_and_volumes_zero;
    states.m_light_volume_system = 0;
    states.m_light_volume_location = 0;
    states.m_light_volume = 0;
    states.m_valid_states = 512;
    states.m_used_states = c_light_volume_states::x_force_used_states;
    light_volume_states_set_system(&states, system);
    long location_index = system->m_first_location_index;
    if (location_index != -1) {
        do {
            c_light_volume_location *location = datum_get<c_light_volume_location>(g_light_volume_location_data, location_index);
            if (location != states.m_light_volume_location) {
                states.m_light_volume_location = location;
                light_volume_states_update_states(&states, 0);
            }
            location_index = location->m_first_light_volume_index;
            if (location_index != -1) {
                do {
                    c_light_volume *light_volume = datum_get<c_light_volume>((s_data_array *)g_light_volume_data, location_index);
                    light_volume_frame_advance(light_volume, delta_time, &states);
                    location_index = light_volume->m_next_sibling_index;
                } while (location_index != -1);
            }
            location_index = location->m_next_sibling_index;
        } while (location_index != -1);
    }
    system->m_flags = (unsigned short)(system->m_flags | FLAG(c_light_volume_system::_light_volume_system_ever_frame_advanced_bit));
}


static __forceinline void light_volume_system_destroy(long datum_index)
{
    c_light_volume_system *system = datum_get<c_light_volume_system>(g_light_volume_system_data, datum_index);
    long location_index = system->m_first_location_index;
    system->m_first_location_index = -1;
    if (location_index != -1)
        light_volume_location_destroy(location_index);
    ::datum_delete(g_light_volume_system_data, datum_index);
}
// @address 0x15b758 light_volume_systems_frame_advance_all
extern "C" void light_volume_systems_frame_advance_all(float delta_time)
{
    c_data_iterator<c_light_volume_system> iterator;
    if (!(delta_time <= visibility_projections_and_volumes_zero)) {
        iterator.begin(g_light_volume_system_data);
        while (iterator.next())
            light_volume_system_query_effect(iterator.get_datum(), delta_time);
    }
    iterator.begin(g_light_volume_system_data);
    while (iterator.next()) {
        if (!(iterator.get_datum()->m_flags & FLAG(c_light_volume_system::_light_volume_system_should_live_bit))) {
            if (iterator.get_index() != -1)
                light_volume_system_destroy(iterator.get_index());
        } else {
            unsigned char active = (iterator.get_datum()->m_flags >> c_light_volume_system::_light_volume_system_should_frame_advance_bit) & 1;
            if (active)
                light_volume_system_frame_advance(iterator.get_datum(), delta_time);
        }
    }
}

static __forceinline const c_contrail_definition *contrails_profile_definition_get(const c_contrail *contrail)
{
    const c_contrail_location *location = contrails_profile_location_get(contrail->m_parent_location_index);
    const char *system_data = g_contrail_system_data->data;
    const c_contrail_system *system = (const c_contrail_system *)(system_data + (unsigned short)location->m_parent_system_index * sizeof(c_contrail_system));
    const c_contrail_system_definition *definition =
        (const c_contrail_system_definition *)((void *)tag_get(0, system->definition_index));
    return &definition->contrails[contrail->m_definition_block_index];
}
// @rdata 0x8202496c
static const float k_contrail_profile_epsilon = 0.0001f;

// @address 0x2cb2d0 contrail_extend
extern "C" void contrail_extend(c_contrail *contrail, unsigned long priority, c_contrail_states *contrail_states, bool temporary,
    const real_point3d *direction, float extend_by)
{
    float end = contrail->length + extend_by;
    float current = contrail->length;
    const c_contrail_definition *definition = contrails_profile_definition_get(contrail);
    if ((bool)((contrail->flags >> c_contrail::_contrail_initialized_bit) & 1) && (bool)((definition->m_appearance_flags >> c_contrail_definition::_origin_faded_bit) & 1)) {
        float first = definition->m_origin_fade_cutoff;
        if (first > current + k_contrail_profile_epsilon && first < end - k_contrail_profile_epsilon) {
            contrail->create_profile(priority, contrail_states, false, direction, first - current);
            current = first;
        }
        float second = definition->m_origin_fade_cutoff + definition->m_origin_fade_range;
        if (second > current + k_contrail_profile_epsilon && second < end - k_contrail_profile_epsilon) {
            contrail->create_profile(priority, contrail_states, false, direction, second - current);
            current = second;
        }
    }
    contrail->create_profile(priority, contrail_states, temporary, direction, end - current);
}

// match: the canonical noalias declaration changes the accepted pulse schedule.

// @rdata 0x820222ec
static const float k_contrails_pulse_one = 1.0f;
// @address 0x2cb448 ?pulse@c_contrail@@QAAXM_NPAVc_contrail_states@@@Z
void c_contrail::pulse(float delta_time, bool force_profile, c_contrail_states *contrail_states)
{
    const c_contrail_location *location = contrails_profile_location_get(m_parent_location_index);
    const char *system_data = g_contrail_system_data->data;
    long parent_system_index = location->m_parent_system_index;
    long local_definition_index = m_definition_block_index;
    // direction is normalized as a vector, then passed on as the profile start point
    union {
        real_vector3d vector;
        real_point3d point;
    } direction;
    direction.vector.i = location->matrix.position.x-previous_profile_position.x;
    float location_z = location->matrix.position.z;
    float location_y = location->matrix.position.y;
    direction.vector.j = location_y-previous_profile_position.y;
    direction.vector.k = location_z-previous_profile_position.z;
    const c_contrail_system *system = (const c_contrail_system *)(system_data + (unsigned short)parent_system_index * sizeof(c_contrail_system));
    const c_contrail_system_definition *system_definition =
        (const c_contrail_system_definition *)((void *)tag_get(0, system->definition_index));
    const c_contrail_definition *definition = &system_definition->contrails[local_definition_index];
    float length = normalize3d(&direction.vector);
    if ((bool)((flags >> _contrail_initialized_bit) & 1) && length <= k_contrail_profile_epsilon)
        return;
    float remaining_distance = length;
    unsigned long type = c_contrail_system::get(contrails_profile_location_get(m_parent_location_index)->m_parent_system_index)->m_priority;
    if (this != contrail_states->contrail) {
        contrail_states->contrail = this;
        contrail_states->valid_states &= ~(FLAG(c_contrail_states::_contrail_correlation_1) | FLAG(c_contrail_states::_contrail_correlation_2));
        contrail_states->update_states(0x600);
    }
    emission_rate = definition->m_emission_rate.evaluate(contrail_states);
    profile_accumulator += emission_rate * delta_time;
    float one = 1.0f;
    if (!(profile_accumulator < one)) {
        float profile_distance = remaining_distance / profile_accumulator;
        do {
            contrail_extend(this, type, contrail_states, false, &direction.point, profile_distance);
            profile_accumulator -= one;
            remaining_distance -= profile_distance;
        } while (profile_accumulator >= one);
    }
    if ((bool)((flags >> _contrail_initialized_bit) & 1) && remaining_distance <= k_contrail_profile_epsilon)
        return;
    contrail_extend(this, type, contrail_states, !force_profile, &direction.point, remaining_distance);
}

__forceinline void c_contrail::submit() const
{
    const c_contrail_system *system = c_contrail_system::get(c_contrail_location::get(m_parent_location_index)->m_parent_system_index);
    const c_contrail_system_definition *definition =
        (const c_contrail_system_definition *)((void *)tag_get(0, system->definition_index));
    const c_contrail_definition *contrail_definition = &definition->contrails[m_definition_block_index];
    c_transparency_renderer::add_element(&c_contrail_location::get(m_parent_location_index)->matrix.position, 0, 0.0f,
        (e_transparent_sort_layer)contrail_definition->sort_layer, render_callback, this, -1, 0.0f);
}

static __forceinline const c_contrail *contrails_contrail_get(long index)
{
    return datum_get<c_contrail>(g_contrail_data_array, index);
}

// @address 0x2cab40 ?submit@c_contrail_location@@QAAXXZ
void c_contrail_location::submit()
{
    long index = m_first_contrail_index;
    while (index != -1)
    {
        const c_contrail *contrail = contrails_contrail_get(index);
        contrail->submit();
        index = contrail->get_next_sibling_index();
    }
}

// @address 0x7644ac c_contrail_profile::x_default_initial_color
extern "C" {
const real_argb_color c_contrail_profile::x_default_initial_color = { 0.0f, 1.0f, 1.0f, 1.0f };
}
// @address 0x2caf70 ?initialize_profile@c_contrail@@AAAXPAVc_contrail_profile@@PAVc_contrail_states@@PBTreal_point3d@@M@Z
void c_contrail::initialize_profile(c_contrail_profile *contrail_profile, c_contrail_states *contrail_states, const real_point3d *direction, float distance)
{
    unsigned long state_flags = contrail_states->valid_states;

    const c_contrail_location *location = datum_get<c_contrail_location>(g_contrail_location_data, m_parent_location_index);
    const c_contrail_system *system = datum_get<c_contrail_system>(g_contrail_system_data, location->m_parent_system_index);
    const c_contrail_system_definition *system_definition =
        (const c_contrail_system_definition *)((void *)tag_get(0, system->definition_index));
    const c_contrail_definition *definition = &system_definition->contrails[m_definition_block_index];

    contrail_states->m_contrail_profile = contrail_profile;
    contrail_states->valid_states = state_flags & 0xfffffffeu & 0xffffffc3u;
    contrail_states->update_states(0x3d);

    float lifespan = definition->m_profile_lifespan.evaluate(contrail_states);
    profile_lifespan = lifespan;
    contrail_profile->lifespan = lifespan;

    real_point3d offset;
    offset.x = direction->x * distance + previous_profile_position.x;
    offset.y = direction->y * distance + previous_profile_position.y;
    offset.z = direction->z * distance + previous_profile_position.z;
    contrail_profile->position = offset;

    if ((bool)((flags >> _contrail_initialized_bit) & 1))
        contrail_profile->cumulative_length = this->length + distance;

    real_argb_color sampled_tint;
    const real_argb_color *tint;
    if ((bool)((definition->m_appearance_flags >> c_contrail_definition::_tint_from_lightmap_bit) & 1)) {
        long lightprobe_index = system->m_lightprobe_index;
        sampled_tint = effect_get_lightmap_tint(lightprobe_index);
        tint = &sampled_tint;
    } else {
        tint = &c_contrail_profile::x_default_initial_color;
    }
    contrail_profile->m_initial_color = *tint;

    if ((bool)((definition->m_appearance_flags >> c_contrail_definition::_profile_opacity_from_scale_a_bit) & 1))
        contrail_profile->initial_alpha = system->m_effect_scale_a;
    else
        contrail_profile->initial_alpha = 1.0f;

    contrail_profile->velocity = *global_zero_vector3d;
}

t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_system_allocator> g_contrail_system_allocator;
t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_location_allocator> g_contrail_location_allocator;
t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0), &__tls_set_g_contrail_allocator> g_contrail_allocator;
t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_contrail_profile_allocator> g_contrail_profile_allocator;
t_restricted_allocation_manager<k_game_state_render_region, static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0),
    &__tls_set_g_particle_emitter_gpu_data_array_allocator> g_particle_emitter_gpu_allocator;


// @address 0x11bcbd0 g_contrail_system_last_allocation_succeeded
bool g_contrail_system_last_allocation_succeeded[3];

// @address 0x11bcbd4 g_contrail_location_last_allocation_succeeded
bool g_contrail_location_last_allocation_succeeded[3];

// @address 0x11bcbd8 g_contrail_last_allocation_succeeded
bool g_contrail_last_allocation_succeeded[3];

// @address 0x11bcbdb g_contrail_profile_last_allocation_succeeded
bool g_contrail_profile_last_allocation_succeeded;

// @address 0x1201f88 g_contrail_system_data
__declspec(thread) s_data_array *g_contrail_system_data;
// @address 0x1201ff0 g_contrail_location_data
__declspec(thread) s_data_array *g_contrail_location_data;
// @address 0x1202010 g_contrail_data_array
__declspec(thread) s_data_array *g_contrail_data_array;

// @address 0x1201fd0 g_particle_emitter_gpu_data
__declspec(thread) s_data_array *g_particle_emitter_gpu_data;

// @address 0x1202054 g_contrail_profile_data
__declspec(thread) s_data_array *g_contrail_profile_data;
