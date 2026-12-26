// blamlibxbox/particle_emitter.obj: from the records 0x1432e0 0x143780 0x143e98 0x1440c8 0x145358 0x14a410 0x14a9f8 0x180d90 0x295b08 0x3004c0 0x3004d8 0x709028 0x70c128
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "math/real_math_constant_pool.h"
#include "cseries/global_real_argb_colors.h"
#include "effects/particle_emitter_allocator.h"
#include "effects/effect_lightprobe_memory.h"
#include "effects/effect_lightprobe_slot_data.h"
#include "cache/restricted_memory_registration.h"
#include "effects/particle_movement_internals.h"
#include "effects/particle_location_runtime_types.h"
#include "cutscene/cinematic_globals_types.h"
#include "effects/particle_array_globals.h"
#include "cache/restricted_memory_regions.h"
#include "effects/effects.h"
#include "physics/collision_test_vector.h"
#include "math/matrix_math_types.h"
#include "physics/collision_types.h"
#include <string.h>
#include "math/real_math.h"
#include <math.h>
#include <new>
#include "cseries/cseries.h"
#include "cseries/crt_xdk.h"
#include "objects/objects.h"
#include "units/units.h"
#include "camera/following_camera.h"
#include "gpu_particle/particle_block.h"
#include "effects/particle_emitter.h"
#include "effects/particle_system.h"
#include "memory/data.h"
#include "objects/object_datum.h"
#include "math/matrix_math.h"
#include "gpu_particle/particle_emitter_gpu.h"
#include "cache/restricted_memory.h"
#include "math/real_math_types.h"
#include "units/unit_camera.h"
#include "memory/data_types.h"
#include "effects/effect_data.h"
#include "memory/tls_data_arrays.h"
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "cache/restricted_memory_layout.h"
#include "effects/particle_system_definitions.h"
#include "geometry/geometry_sampling_types.h"
#include "geometry/geometry_sampling.h"
#include "effects/effect_globals_definition.h"
#include "math/random_math.h"
#include "math/real_math_constants.h"
#include "effects/editable_property.h"
#include "effects/particle.h"
#include "units/unit_types.h"
#include "cache/restricted_memory_regions_inline.h"
#include "units/unit_definitions.h"
#include "render/views/player_view_types.h"
#include "effects/particle_random.h"
#include "effects/particle_definitions.h"
#include "effects/effect_datum.h"
#include "effects/particle_states.h"
#include "effects/particle_emitter_definitions.h"
#include "math/real_math_interpolate.h"
#include "memory/datum_index.h"
#include "math/random_math_range.h"
#include "objects/object_header_access.h"
#include "units/unit_seat_flags.h"
// @address 0x32f30 k_real_constants_minus_one
// @address 0x222ec k_real_constant_pool
// @address 0x8e6738 ?x_current_player_view@c_player_view@@1PAV1@A
// @address 0x153f08 ?interpolate@?$c_editable_property_type_base@Treal_vector3d@@@@IBA?BTreal_vector3d@@M@Z
// @address 0xbac50 ?datum_new@@YAJPAUs_data_array@@@Z
// @address 0x1fccf8 ?data_set_new_base_address@@YAXPAPAUs_data_array@@PAU1@@Z
// @address 0xbc528 ?object_try_and_get_and_verify_type@@YAPAXJK@Z

// @address 0x8e6404 effect_globals
// @address 0x22578 k_real_zero_storage

// @address 0x11bcbf8 g_particle_emitter_type_created
bool g_particle_emitter_type_created[4];

// @address 0x1201fac g_particle_emitter_data
__declspec(thread) s_data_array *g_particle_emitter_data;





// @address 0x91358 sin






const real_vector3d c_editable_property_type_base<real_vector3d>::interpolate(float t) const
{
    float magnitudes = magnitude3d(&m_start) * magnitude3d(&m_ending_interpolant);
    if (magnitudes == 0.0f)
        magnitudes = 1.0f;
    float cosine = dot_product3d(&m_start, &m_ending_interpolant) / magnitudes;
    if (cosine >= 0.9999f)
        cosine = cosine * 0.9999f;
    float sine = sqrtf(1.0f - cosine * cosine);
    float angle = (float)acos(cosine);
    float scale_start = (float)(sin((1.0 - t) * angle) / sine);
    float scale_end = (float)sin(t * angle) / sine;
    real_vector3d result;
    result.i = m_start.i * scale_start + m_ending_interpolant.i * scale_end;
    result.j = m_start.j * scale_start + m_ending_interpolant.j * scale_end;
    result.k = m_start.k * scale_start + m_ending_interpolant.k * scale_end;
    return result;
}



// @address 0x15aa68 particle_emitter_release_particles
extern "C" unsigned short particle_emitter_release_particles(c_particle_emitter *emitter)
{
    long particle_index = emitter->m_particle_list_head;
    while (particle_index != -1)
    {
        long next_index = ((c_particle *)g_particle_data->data)[datum_index_to_absolute_index(particle_index)].m_next_particle;
        ::datum_delete(g_particle_data, particle_index);
        particle_index = next_index;
    }
    emitter->m_particle_cpu_count = 0;
    emitter->m_particle_list_head = -1;
    c_particle_emitter_gpu *gpu =
        &((c_particle_emitter_gpu *)g_particle_emitter_gpu_proxy_data->data)[datum_index_to_absolute_index(emitter->m_emitter_gpu_index)];
    unsigned short result = gpu->m_particle_count;
    particle_emitter_gpu_row_destroy(gpu->m_row_head, true);
    gpu->m_row_head = -1;
    gpu->m_particle_count = 0;
    return result;
}






static __forceinline bool flag_mask_test(unsigned long flags, long bit)
{
    bool result = (flags & (1 << bit)) != 0;
    return result;
}

static __forceinline const s_unit_camera *particle_emitter_unit_camera(long index)
{
    s_unit_datum *unit = (s_unit_datum *)object_get(index);
    const s_unit_camera *result = 0;
    if (unit->object.parent_object_index != -1)
    {
        s_object_header *parent_header = &((s_object_header *)object_header_data->data)[datum_index_to_absolute_index(unit->object.parent_object_index)];
        if ((1 << parent_header->object_type) & _object_mask_unit)
        {
            s_unit_datum *parent = (s_unit_datum *)parent_header->datum;
            unit_definition *definition = (unit_definition *)tag_get(0, parent->object.definition_index);
            unit_seat *seat = &definition->seats[unit->unit.parent_seat_index];
            if (flag_mask_test(seat->flags, _unit_seat_is_driver_bit) || flag_mask_test(seat->flags, _unit_seat_is_invisible_bit) || flag_mask_test(seat->flags, _unit_seat_has_third_person_camera_bit))
                result = &seat->camera;
        }
    }
    if (!result)
        result = &((unit_definition *)tag_get(0, unit->object.definition_index))->camera;
    return result;
}

static __forceinline bool particle_emitter_tight_camera_track(long index)
{
    bool result = false;
    s_unit_datum *unit = (s_unit_datum *)object_try_and_get_and_verify_type(index, _object_mask_unit);
    if (unit)
        result = (unit->unit.unit_flags_words[BIG_ENDIAN_VIEW_INDEX(0, 2)] & 1) != 0;
    return result;
}

static __forceinline float particle_emitter_arcsine(float value, float upper)
{
    float lower = k_real_constants_minus_one[0];
    float clamped = lower;
    if (value > lower)
    {
        if (value < upper)
            clamped = value;
        else
            clamped = upper;
    }
    return (float)asin((double)clamped);
}

static __forceinline float normalize2d_unless_degenerate(real_vector2d *v, float one)
{
    float length = sqrtf(v->i * v->i + v->j * v->j);
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x2a6f60: 1.0f and 0.0001f load off one 0x820221fc GPR base (literal: r29/r31 swap, a second lis)
    if (fabsf(length) < k_real_constant_pool[2500])
#else
    if (fabsf(length) < 0.0001f)
#endif
        length = 0.0f;
    else
    {
        float scale = one / length;
        v->i *= scale;
        v->j *= scale;
    }
    return length;
}

// @address 0x2a6f60 ?following_camera_deterministic@@YAXJPATreal_point3d@@PATreal_vector3d@@@Z
void following_camera_deterministic(long unit_index, real_point3d *point, real_vector3d *forward)
{
    real_point3d *position = point;
    s_unit_datum *unit = (s_unit_datum *)object_get(unit_index);
    const s_unit_camera *camera = particle_emitter_unit_camera(unit_index);
    ::unit_get_camera_position(unit_index, position);
    *forward = unit->unit.aiming_vector;
    bool tight = particle_emitter_tight_camera_track(unit_index);
    float one = k_real_constant_pool[0];
    float t = compute_t_from_pitch(camera, particle_emitter_arcsine(forward->k, one), tight);
    real_vector3d track_direction, track_offset;
    camera_track_splut(camera, t, &track_direction, &track_offset, tight);
    real_vector2d horizontal = { forward->i, forward->j };
    normalize2d_unless_degenerate(&horizontal, one);
    position->i += track_offset.i * horizontal.i - track_offset.j * horizontal.j;
    position->j += track_offset.i * horizontal.j + track_offset.j * horizontal.i;
    position->k += track_offset.k;
}




// @address 0x316368 ?__tls_set_g_particle_emitter_data_array_allocator@@YAXPAX@Z
void __tls_set_g_particle_emitter_data_array_allocator(void *new_address)
{
    data_set_new_base_address((s_data_array **)&g_particle_emitter_data, (s_data_array *)new_address);
}




// @address 0x316380 ?allocate@?$t_restricted_allocation_manager@$01$0A@$0A@$1?__tls_set_g_particle_emitter_data_array_allocator@@YAXPAX@Z@@UAAPAXIPBD@Z
template<> void *t_restricted_allocation_manager<k_game_state_render_region,
    static_cast<void (*)(void *)>(0), static_cast<void (*)(void *)>(0), &__tls_set_g_particle_emitter_data_array_allocator>::allocate(
    unsigned int size, const char *name)
{
    int index = restricted_memory_register_member(&g_restricted_regions[k_game_state_render_region], name, "", size, 0, __tls_set_g_particle_emitter_data_array_allocator, 0, 0);
    data_set_new_base_address((s_data_array **)&g_particle_emitter_data, (s_data_array *)restricted_region_get_member_address(k_game_state_render_region, index));
    m_member_index = index;
    m_thread_id = g_registered_thread_index;
    return restricted_region_get_member_address(k_game_state_render_region, index);
}
static __forceinline c_particle_emitter *particle_emitter_get(long index)
{
    return &((c_particle_emitter *)g_particle_emitter_data->data)[datum_index_to_absolute_index(index)];
}

static __forceinline c_particle_emitter_gpu *particle_emitter_gpu_get(long index)
{
    return &((c_particle_emitter_gpu *)g_particle_emitter_gpu_proxy_data->data)[datum_index_to_absolute_index(index)];
}



// @address 0x153350 particle_emitter_new
extern "C" long particle_emitter_new(unsigned char type, long location_index, long unit_index)
{
    long result = -1;
    if (g_particle_emitter_data->actual_count + 1 <= effect_globals->component_holdbacks[_effect_holdback_type_particle_emitter].holdbacks[type].m_budget)
    {
        long index = datum_new((s_data_array *)g_particle_emitter_data);
        c_particle_emitter *emitter = particle_emitter_get(index);
        emitter->m_particle_accumulator = k_real_zero_storage;
        emitter->m_flags = 0;
        emitter->m_next_sibling_index = -1;
        emitter->m_particle_cpu_count = 0;
        emitter->m_particle_list_head = -1;
        emitter->m_parent_location_index = location_index;
        emitter->m_definition_block_index = unit_index;
        long source = ((c_particle_location *)g_particle_location_data_array->data)[datum_index_to_absolute_index(location_index)].m_parent_system_index;
        long gpu_index = datum_new(g_particle_emitter_gpu_proxy_data);
        c_particle_emitter_gpu *gpu = particle_emitter_gpu_get(gpu_index);
        gpu->m_system_index = source;
        gpu->m_emitter_def_index = unit_index;
        gpu->m_emitter_index = index;
        gpu->m_row_head = -1;
        gpu->m_particle_count = 0;
        emitter->m_emitter_gpu_index = gpu_index;
        memset(&emitter->m_property_values, 255, sizeof(emitter->m_property_values));
        g_particle_emitter_type_created[type] = true;
        result = index;
    }
    else
    {
        g_particle_emitter_type_created[type] = false;
    }
    return result;
}




class c_particle_state_list;
class c_particle_emitter_definition;
static __forceinline real_point3d *sum_points3d(const real_point3d *point, const real_point3d *offset, real_point3d *result)
{
    result->x = point->x + offset->x;
    result->y = point->y + offset->y;
    result->z = point->z + offset->z;
    return result;
}

// @address 0x190e08 ?get_position_world@c_particle_emitter@@QBAPBTreal_point3d@@PAT2@PBVc_particle_system@@PBVc_particle_system_definition@@@Z
const real_point3d *c_particle_emitter::get_position_world(
    real_point3d *buffer, const c_particle_system *particle_system, const c_particle_system_definition *system_def) const
{
    const real_point3d *emitter_position = &m_matrix.position;
    long location_index = m_parent_location_index & 0xffff;
    if ((((c_particle_location *)g_particle_location_data_array->data)[location_index].m_flags & FLAG(c_particle_location::_location_first_person_bit)) != 0
        && system_def->m_coordinate_system != 0) {
        *buffer = *emitter_position;
        real_matrix4x3 camera;
        c_player_view::get_player_render_camera_orientation(&camera);
        matrix4x3_transform_point(&camera, buffer, buffer);
        return buffer;
    } else if ((bool)((particle_system->m_flags >> c_particle_system::_system_attached_to_camera_bit) & 1)) {
        *buffer = m_matrix.position;
        sum_points3d(buffer, &c_player_view::get_global_player_view()->rasterizer_camera.position, buffer);
        return buffer;
    } else {
        return emitter_position;
    }
}




class c_particle_state_list;


// @address 0xb34 k_random_word_normalization

static const real_rgb_color *const global_real_rgb_white = &global_real_argb_colors[_global_color_white].rgb;
static const bool debug_effects_lightprobe_sampling = false;

static __forceinline const s_geometry_sample *particle_lightprobe_geometry_sample(long lightprobe_index)
{
    const s_geometry_sample *sample = debug_effects_lightprobe_sampling ? 0 : &c_geometry_sampler::m_default_lightprobe_sample;
    if (lightprobe_index != -1) {
        const s_effect_lightprobe *lightprobe = &effect_lightprobe_data[datum_index_to_absolute_index(lightprobe_index)];
        const s_geometry_sample *lightprobe_sample = debug_effects_lightprobe_sampling ? 0 : &lightprobe->m_geometry_sample;
        if (lightprobe->flags.test(s_effect_lightprobe::_initialized_bit))
            sample = lightprobe->flags.test(s_effect_lightprobe::_valid_bit) ? &lightprobe->m_geometry_sample : lightprobe_sample;
    }
    return sample;
}
static __forceinline const real_rgb_color *effect_get_diffuse_tint(long lightprobe_index)
{
    return (const real_rgb_color *)&particle_lightprobe_geometry_sample(lightprobe_index)->diffuse;
}


__forceinline void c_particle_definition::evaluate_animation_rate_if_not_constant_over_time(const c_particle_state_list *particle_states, float *result) const
{
    if (!c_editable_property_base::property_value_is_initialized(result) || !m_animation_rate.is_constant_over_time())
        *result = m_animation_rate.evaluate(particle_states);
}

// @address 0x1553c8 ?initialize_particle@c_particle_definition@@QBAXPBVc_particle_state_list@@PAVc_particle@@J@Z
void c_particle_definition::initialize_particle(const c_particle_state_list *particle_states, c_particle *particle, long lightprobe_index) const
{
    evaluate_animation_rate_if_not_constant_over_time(particle_states, &particle->m_property_values.m_animation_rate);
    if ((m_appearance_flags & FLAG(_particle_random_starting_rotation_bit)) != 0)
        particle->m_physical_rotation = particle_random_range(get_local_random_seed_address(), 0.0f, 1.0f);
    particle->m_initial_color.alpha = 0.0f;
    particle->m_initial_color.rgb = global_real_argb_colors[_global_color_white].rgb;
    if (get_particle_tint_from_lightmap()) {
        real_argb_color tint = effect_get_lightmap_tint(lightprobe_index);
        particle->m_initial_color.rgb.red *= tint.rgb.red;
        particle->m_initial_color.rgb.green *= tint.rgb.green;
        particle->m_initial_color.rgb.blue *= tint.rgb.blue;
        particle->m_initial_color.alpha += tint.alpha;
    }
    if (get_particle_tint_from_diffuse_texture()) {
        const real_rgb_color *diffuse_tint = effect_get_diffuse_tint(lightprobe_index);
        particle->m_initial_color.rgb.red *= diffuse_tint->red;
        particle->m_initial_color.rgb.green *= diffuse_tint->green;
        particle->m_initial_color.rgb.blue *= diffuse_tint->blue;
    }
}




// @address 0x11fda98 working_particle
c_particle working_particle;
static __forceinline float particle_emitter_spawn_random_range(unsigned long *seed, float low, float high)
{
    random_seed_next(seed);
    return low + (float)(*seed >> 16) * k_random_word_normalization * (high - low);
}
static __forceinline real_vector3d *particle_emitter_spawn_set_vector(real_vector3d *v, float i, float j, float k)
{
    v->i = i;
    v->j = j;
    v->k = k;
    return v;
}
static __forceinline real_point3d *particle_emitter_spawn_point_from_line(const real_point3d *point, const real_vector3d *vector, float t, real_point3d *result)
{
    result->x = point->x + vector->i * t;
    result->y = point->y + vector->j * t;
    result->z = point->z + vector->k * t;
    return result;
}
static __forceinline void particle_emitter_initialize_particle_flags(unsigned short *flags, unsigned long *gpu_index)
{
    unsigned short old_flags = *flags;
    *gpu_index = -1;
    *flags = (old_flags & (FLAG(c_particle::_particle_flag_deleted_bit) | FLAG(c_particle::_particle_flag_colliding_bit) | FLAG(c_particle::_particle_flag_spawned_bit))) | 0x20;
}
// match: 0x154138: __restrict issues both position loads before the stores (lwz r10/r9, stw/stw); plain pointers serialize the copy through r11
static __forceinline void particle_emitter_copy_spawn_position(const real_point3d *__restrict source, real_point3d *__restrict destination)
{
    *destination = *source;
}
// @address 0x154138 ?spawn_particle@c_particle_emitter@@AAAXPAVc_particle_state_list@@PAVc_particle_system@@PBVc_particle_emitter_definition@@ABTreal_point3d@@MMM@Z
void c_particle_emitter::spawn_particle(class c_particle_state_list *particle_states, class c_particle_system *system,
    class c_particle_emitter_definition const *emitter_def, union real_point3d const &previous_position, float particle_t, float delta_time, float scale)
{
    // match: 0x154138: value range assumption guides branch lowering
    __assume(particle_states != 0);
    // match: 0x154138: value range assumption guides branch lowering
    __assume(system != 0);
    // match: 0x154138: value range assumption guides branch lowering
    __assume(emitter_def != 0);
    c_particle_system *particle_system = system;
    c_particle_emitter *emitter = this;
    int type = particle_system->m_priority;
    c_particle *particle;

    if (emitter_def->is_cpu())
    {
        if ((unsigned long)(g_particle_data->actual_count + 1)
            > (unsigned long)effect_globals->component_holdbacks[_effect_holdback_type_cpu_particle].holdbacks[type & 0xff].m_budget)
            return;
        long index = datum_new(g_particle_data);
        if (index == -1)
            return;
        particle = &((c_particle *)g_particle_data->data)[datum_index_to_absolute_index(index)];
        s_data_array *emitters = (s_data_array *)g_particle_emitter_data;
        particle->m_parent_emitter_index = (long)(emitter - ((c_particle_emitter *)emitters->data)) | ((long)emitter->m_identifier << 16);
        unsigned short count = emitter->m_particle_cpu_count;
        long next_index = emitter->m_particle_list_head;
        emitter->m_particle_cpu_count = count + 1;
        particle->m_next_particle = next_index;
        emitter->m_particle_list_head = index;
    }
    else
    {
        if (!emitter_def->is_gpu())
            return;
        particle = &working_particle;
    }

    long tag_index = particle_system->m_definition_index;
    effect_definition *tag_definition = (effect_definition *)tag_get(0, tag_index);
    c_particle_system_definition *system_definition =
        &((c_particle_system_definition *)
            ((s_particle_movement_effect_event *)tag_definition->events.address)[particle_system->m_event_block_index].particle_systems.address)
            [particle_system->m_particle_system_definition_index];

    memset(&particle->m_property_values, 255, sizeof(particle->m_property_values));
    particle_emitter_initialize_particle_flags(&particle->m_flags, &particle->m_gpu_address);
    unsigned long *global_seed = get_local_random_seed_address();
    random_seed_next(global_seed);
    particle->m_age = 0.0f;
    particle->m_flags &= ~(FLAG(c_particle::_particle_flag_deleted_bit) | FLAG(c_particle::_particle_flag_colliding_bit) | FLAG(c_particle::_particle_flag_spawned_bit));

    unsigned short *random_state = particle->m_random_seed;
    unsigned long random_count = 8;
    do
    {
        *random_state++ = (unsigned short)(long)(particle_emitter_spawn_random_range(&particle_system->m_random_seed, 0.0f, 1.0f) * 65535.0f);
    } while (--random_count != 0);

    particle->m_emission_time = particle_system->m_age;
    particle_states->set_particle((c_particle *)particle);

    emitter_def->initialize_particle(particle_states, (c_particle *)particle, this, system);

    particle->m_position.x *= scale;
    particle->m_position.y *= scale;
    particle->m_position.z *= scale;
    particle->m_age = particle->m_inverse_lifespan * particle_t * delta_time + particle->m_age;

    if (system_definition->m_coordinate_system == 0)
    {
        real_point3d interpolated_point;
        real_math_interpolate_points(&previous_position, &m_matrix.position, particle_t, &interpolated_point);

        matrix3x3_transform_vector(&emitter->m_matrix.rotation, &particle->m_position_vector, &particle->m_position_vector);
        particle->m_position.x = interpolated_point.x + particle->m_position.x;
        particle->m_position.y = interpolated_point.y + particle->m_position.y;
        particle->m_position.z = interpolated_point.z + particle->m_position.z;
        matrix3x3_transform_vector(&emitter->m_matrix.rotation, &particle->m_velocity, &particle->m_velocity);

        if (emitter_def->get_emission_shape() == c_particle_emitter_definition::_emission_shape_debris)
        {
            collision_result collision;
            real_point3d collision_point;
            particle_emitter_copy_spawn_position(&particle->m_position, &collision_point);
            real_vector3d collision_vector;
            particle_emitter_spawn_set_vector(&collision_vector, 0.0f, 0.0f, -1.0f);
            collision_point.z += 1.0f;
            if (collision_test_vector(_collision_test_structure_geometry_flags, false, &collision_point, &collision_vector, -1, -1, -1, &collision))
            {
                particle_emitter_spawn_point_from_line(&collision.point, &collision.plane.n, 0.005f, &particle->m_position);
                particle->m_velocity = collision.plane.n;
                particle->m_flags |= 0x50;
            }
            else
            {
                particle->m_flags |= FLAG(c_particle::_particle_flag_at_rest_bit);
            }
        }

        if ((bool)((system_definition->m_flags >> c_particle_system_definition::_particle_system_inherit_effect_velocity_bit) & 1))
        {
            long effect_index = particle_system->m_effect_index;
            const real_vector3d *effect_velocity;
            if (effect_index != -1)
                effect_velocity = &((effect_datum *)(effect_data)->data)[datum_index_to_absolute_index(effect_index)].velocity;
            else
                effect_velocity = global_zero_vector3d;
            particle->m_velocity.i = particle->m_velocity.i + effect_velocity->i;
            particle->m_velocity.j = effect_velocity->j + particle->m_velocity.j;
            particle->m_velocity.k = effect_velocity->k + particle->m_velocity.k;
        }
    }
    else
    {
        float position_scale = (1.0f - particle_t) * delta_time;
        particle->m_position.x = particle->m_velocity.i * position_scale + particle->m_position.x;
        particle->m_position.y = particle->m_velocity.j * position_scale + particle->m_position.y;
        particle->m_position.z = particle->m_velocity.k * position_scale + particle->m_position.z;
    }

    long effect_index = system_definition->get_particle_definition_index();
    char *effect_definition = effect_index != -1 ? (char *)tag_get(0, effect_index) : 0;
    unsigned long effect_flags = *(unsigned long *)effect_definition;
    c_particle_collision_event collision_event;
    if ((bool)((effect_flags >> _effect_object_deleted_bit) & 1))
    {
        collision_event.initialize(&particle->m_position, &particle->m_velocity, &global_identity4x3->up, c_global_material_type::_base_type_default);
        particle_play_attachments(particle, _particle_attachment_type_birth, emitter->m_particle_list_head, &collision_event, particle_states);
    }

    if (emitter_def->is_gpu())
    {
        unsigned short gpu_index = (unsigned short)emitter->m_emitter_gpu_index;
        particle->m_gpu_address = ((c_particle_emitter_gpu *)g_particle_emitter_gpu_proxy_data->data)[gpu_index].queue_particle(type, particle, delta_time, false);
    }
}




static __forceinline const c_particle_location *particle_emitter_pulse_get_location(c_particle_location *locations, long index)
{
    return &locations[datum_index_to_absolute_index(index)];
}

static __forceinline bool particle_emitter_pulse_should_pulse(const c_particle_system *system)
{
    bool result = (bool)((system->m_flags >> c_particle_system::_system_should_pulse_bit) & 1);
    return result;
}

// @address 0x1537f0 particle_emitter_pulse
extern "C" long particle_emitter_pulse(c_particle_emitter *emitter, float delta_time, c_particle_state_list *particle_states)
{
    long result = 0;
    const c_particle_location *location = particle_emitter_pulse_get_location(
        (c_particle_location *)g_particle_location_data_array->data, emitter->m_parent_location_index);
    c_particle_system *system = &((c_particle_system *)g_particle_system_data_array->data)[datum_index_to_absolute_index(location->m_parent_system_index)];
    // match: 0x1537f0: rotating the tag index keeps the emitter base in the first source operand of the add at 0x14383c.
    const effect_definition *effect = (const effect_definition *)tag_get(0, _rotl(system->m_definition_index, 0));
    const c_particle_system_definition *system_definition = &(
        (const c_particle_system_definition *)((s_particle_movement_effect_event *)effect->events.address)[system->m_event_block_index].particle_systems.address)
        [system->m_particle_system_definition_index];
    const c_particle_emitter_definition *emitters = system_definition->get_emitter(0);
    // match: 0x1537f0: rotating the definition index schedules its multiply by 752 before the two datum-array loads.
    const c_particle_emitter_definition *definition = &emitters[_rotl(emitter->m_definition_block_index, 0)];
    emitter->m_particle_accumulator = (float)fmod((double)emitter->m_particle_accumulator, 1.0);
    bool matrix_initialized = (bool)((emitter->m_flags >> c_particle_emitter::_emitter_matrix_initialized_bit) & 1);
    real_point3d previous_position = emitter->m_matrix.position;
    float scale = particle_emitter_calc_matrix(emitter, definition, system, particle_states);
    if (!(bool)((system->m_flags >> c_particle_system::_system_ever_frame_advanced_bit) & 1) || !matrix_initialized)
        previous_position = emitter->m_matrix.position;
    if (particle_emitter_pulse_should_pulse(system))
    {
        if (!(bool)((location->m_flags >> c_particle_location::_location_ever_pulsed_bit) & 1))
        {
            emitter->m_property_values.starting_count = definition->m_emitter_starting_count.evaluate(particle_states);
            const float &accumulated_count = +emitter->m_particle_accumulator;
            emitter->m_particle_accumulator = accumulated_count + emitter->m_property_values.starting_count;
        }
        emitter->m_property_values.emission_rate = definition->m_emission_rate.evaluate(particle_states);
        emitter->m_particle_accumulator += emitter->m_property_values.emission_rate * delta_time;
        emitter->m_property_values.max_count = definition->m_emitter_max_count.evaluate(particle_states);
        if (emitter->m_property_values.max_count > 0.0f)
        {
            float available_count = emitter->m_property_values.max_count - (float)(long)particle_emitter_gpu_get(emitter->m_emitter_gpu_index)->m_particle_count;
            float accumulated_count = emitter->m_particle_accumulator;
            if (accumulated_count > available_count)
                accumulated_count = available_count;
            emitter->m_particle_accumulator = accumulated_count;
        }
    }
    if (emitter->m_particle_accumulator >= 1.0f)
    {
        float t = 0.0f;
        float step = 1.0f / emitter->m_particle_accumulator;
        t = 0.0f;
        result = (long)(float)floor((double)emitter->m_particle_accumulator);
        if (result >= 1)
        {
            unsigned long count = result;
            do
            {
                emitter->spawn_particle(particle_states, system, definition, previous_position, t, delta_time, scale);
                --count;
                t += step;
            } while (count != 0);
        }
    }
    return result;
}



static __forceinline bool particle_emitter_frame_test_long_flag(unsigned long flags, long bit)
{
    return (_rotl(flags, 32 - bit) & 1) != 0;
}

static __forceinline bool particle_emitter_frame_test_flag(unsigned short flags, long bit)
{
    unsigned char result = (unsigned char)((flags >> bit) & 1);
    return result != 0;
}

static __forceinline bool particle_emitter_frame_can_update(const c_particle *particle)
{
    return (particle->m_flags & FLAG(c_particle::_particle_flag_at_rest_bit)) == 0 && particle->m_age <= 1.0f;
}

static __forceinline bool particle_emitter_frame_run_physics(const c_particle *particle)
{
    return (particle->m_flags & 0x48) == 0 && particle->m_age <= 1.0f;
}

static __forceinline float particle_emitter_frame_floor(float value)
{
    return (float)floor((double)value);
}

static __forceinline const c_particle_system_definition *particle_emitter_frame_get_system_definition(const c_particle_system *system)
{
    const effect_definition *effect = (const effect_definition *)tag_get(0, system->m_definition_index);
    return &((s_particle_movement_effect_event *)effect->events.address)[system->m_event_block_index].particle_systems[system->m_particle_system_definition_index];
}

static __forceinline const c_particle_definition *particle_emitter_frame_get_particle_definition(const c_particle_system *system)
{
    long index = particle_emitter_frame_get_system_definition(system)->get_particle_definition_index();
    return index != -1 ? (const c_particle_definition *)tag_get(0, index) : 0;
}

static __forceinline c_particle_system *particle_emitter_frame_get_system(long index)
{
    return &((c_particle_system *)((s_data_array *)g_particle_system_data_array)->data)[datum_index_to_absolute_index(index)];
}

// @address 0x15a480 particle_emitter_frame_advance
extern "C" int particle_emitter_frame_advance(c_particle_emitter *emitter, c_particle_state_list *particle_states, float delta_time)
{
    const c_particle_location *location = particle_emitter_pulse_get_location(
        (c_particle_location *)g_particle_location_data_array->data, emitter->m_parent_location_index);
    c_particle_emitter_gpu *gpu = particle_emitter_gpu_get(emitter->m_emitter_gpu_index);
    c_particle_system *system = particle_emitter_frame_get_system(location->m_parent_system_index);
    const c_particle_system_definition *emitter_def = particle_emitter_frame_get_system_definition(system);
    bool active = particle_emitter_frame_test_flag(emitter->m_flags, c_particle_emitter::_emitter_passed_visibility_last_frame_bit) || !particle_emitter_frame_test_flag(emitter->m_flags, c_particle_emitter::_emitter_failed_visibility_last_frame_bit);
    bool keep = active || !particle_emitter_frame_test_flag(emitter_def->m_flags, c_particle_system_definition::_particle_system_freeze_when_offscreen_bit);
    if (keep)
    {
        const c_particle_emitter_definition *unit_array = emitter_def->get_emitter(0);
        const c_particle_emitter_definition *base = &unit_array[emitter->m_definition_block_index];
        long movement_tag = emitter_def->get_particle_definition_index();
        const c_particle_definition *movement_def =
            movement_tag != -1 ? (const c_particle_definition *)tag_get(0, movement_tag) : 0;
        const c_particle_movement_definition *movement = base->get_particle_movement();
        long type_byte = system->m_priority;
        if (movement != 0) {
            long first = emitter->m_particle_list_head;
            if (first != -1) {
                movement->update_particles(system, (const c_particle_location *)location, first, delta_time);
            }
        }
        long particle_index = emitter->m_particle_list_head;
        c_particle *prev_particle = 0;
        while (particle_index != -1) {
            c_particle *particle = &((c_particle *)g_particle_data->data)[(unsigned short)particle_index];
            // match: 0x15a480: zero-bit rotate preserves 32-bit GPR value
            long next_index = (long)_rotl(particle->m_next_particle, 0);
            float age = particle->m_inverse_lifespan * delta_time + particle->m_age;
            particle->m_age = age;
            if (!(age <= 1.0f))
                particle->m_flags = particle->m_flags | FLAG(c_particle::_particle_flag_at_rest_bit);
            if (particle_emitter_frame_can_update(particle)) {
                particle_states->set_particle((const c_particle *)particle);
                if (!c_editable_property_base::property_value_is_initialized(&particle->m_property_values.m_self_acceleration) ||
                    !base->m_particle_self_acceleration.is_constant_over_time())
                {
                    float t = base->m_particle_self_acceleration.c_editable_property_base::evaluate(particle_states);
                    particle->m_property_values.m_self_acceleration = base->m_particle_self_acceleration.interpolate_public(t);
                }
                particle->m_velocity.i = particle->m_property_values.m_self_acceleration.i * delta_time + particle->m_velocity.i;
                particle->m_velocity.j = particle->m_property_values.m_self_acceleration.j * delta_time + particle->m_velocity.j;
                particle->m_velocity.k = particle->m_property_values.m_self_acceleration.k * delta_time + particle->m_velocity.k;
            }
            unsigned short pflags = particle->m_flags;
            if (particle_emitter_frame_run_physics(particle)) {
                const real_vector3d *velocity = &particle->m_velocity;
                if ((pflags & 0x80) != 0 && !(dot_product3d(velocity, velocity) > 0.0625f)) {
                    particle->m_flags = pflags | 0x40;
                } else {
                    particle->m_flags = pflags & 0xff7f;
                    particle->m_position.x += particle->m_velocity.i * delta_time;
                    particle->m_position.y += particle->m_velocity.j * delta_time;
                    particle->m_position.z += particle->m_velocity.k * delta_time;
                    particle->m_physical_rotation += particle->m_angular_velocity * delta_time;
                    particle->m_physical_rotation -= particle_emitter_frame_floor(particle->m_physical_rotation);
                }
            }
            else if (particle_emitter_frame_test_flag(pflags, 6) && particle_emitter_frame_test_long_flag(movement_def->m_main_flags, _particle_dies_at_rest_bit))
            {
                particle->m_flags = pflags | FLAG(c_particle::_particle_flag_at_rest_bit);
            }
            if (!particle_emitter_frame_test_flag(particle->m_flags, c_particle::_particle_flag_at_rest_bit)) {
                bool use_gpu = true;
                if (particle_emitter_frame_test_flag(particle->m_flags, 6) && ((const c_particle_emitter_definition *)base)->is_gpu_when_at_rest()) {
                    real_vector3d *vel = &particle->m_velocity;
                    float len = normalize3d(vel);
                    const real_vector3d *src = len > 0.0f ? vel : global_down3d;
                    use_gpu = false;
                    vel->i = src->i * 0.001f;
                    vel->j = src->j * 0.001f;
                    vel->k = src->k * 0.001f;
                    particle->m_angular_velocity = 0.0f;
                    particle->m_flags = particle->m_flags | FLAG(c_particle::_particle_flag_at_rest_bit);
                }
                particle->m_gpu_address = gpu->queue_particle(type_byte, particle, delta_time, use_gpu);
            }
            if (!particle_emitter_frame_test_flag(particle->m_flags, c_particle::_particle_flag_at_rest_bit)) {
                prev_particle = particle;
            } else {
                const c_particle_definition *def2 = particle_emitter_frame_get_particle_definition(system);
                if (particle_emitter_frame_test_long_flag(def2->m_main_flags, _particle_has_death_attachment_bit)) {
                    particle->m_age = 1.0f;
                    particle_state_list_set_particle(particle_states, (const c_particle *)particle);
                    particle_play_attachments(particle, _particle_attachment_type_death, -1, 0, particle_states);
                }
                particle->m_next_particle = -1;
                emitter->m_particle_cpu_count = emitter->m_particle_cpu_count + 0xffff;
                datum_delete(g_particle_data, particle_index);
                if (prev_particle != 0)
                    prev_particle->m_next_particle = next_index;
                else
                    emitter->m_particle_list_head = next_index;
            }
            particle_index = next_index;
        }
    }
    {
        bool cinematic = false;
        s_cinematic_globals_definition *cine = cinematic_globals;
        if (cine != 0)
            cinematic = cine->cinematic_in_progress;
        if (cinematic != 0)
            emitter->m_flags |= FLAG(c_particle_emitter::_emitter_passed_visibility_last_frame_bit);
        else
            emitter->m_flags &= ~FLAG(c_particle_emitter::_emitter_passed_visibility_last_frame_bit);
        emitter->m_flags &= ~FLAG(c_particle_emitter::_emitter_failed_visibility_last_frame_bit);
        if (keep != 0)
            emitter->m_flags |= FLAG(c_particle_emitter::_emitter_was_frame_advanced_this_frame_bit);
        else
            emitter->m_flags &= ~FLAG(c_particle_emitter::_emitter_was_frame_advanced_this_frame_bit);
    }
    return gpu->m_particle_count;
}

c_particle_emitter_allocation_manager g_particle_emitter_allocator;

