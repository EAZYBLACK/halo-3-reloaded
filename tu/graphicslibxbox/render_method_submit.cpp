// graphicslibxbox/render_method_submit.obj: from the records 0x16ff90 0x170020 0x1711d0 0x1712d0 0x1713f0 0x171508 0x1717a0 0x1718e0 0x171968 0x171f30 0x1722f0 0x172b88 0x172fa8 0x173228 0x1732d8 0x173350 0x173558 0x174830 0x174950 0x174a28 0x174ac0 0x174bf0 0x17a320 0x17a4d8 0x185ff0 0x44e008 0x457368 0x4574c0 0x4579c8 0x457ba0 0x458438 0x45a5f0 0x48d2e0 0x48d3c0
#include "rasterizer/rasterizer_main_globals.h"
#include "rasterizer/rasterizer_device_states.h"
#include "render/views/player_view_types.h"
#include "rasterizer/rasterizer_implicit_geometry.h"
#include "geometry/geometry_definitions.h"
#include "rasterizer/xenon/rasterizer_xenon_submit.h"
#include "rasterizer/rasterizer_state_globals.h"
#include "rasterizer/rasterizer_device_globals.h"
#include "cache/cache_file_tag_resource_runtime_interface.h"
#include "cache/geometry_storage.h"
#include "render/render_player_view_globals.h"
#include "render/render_texture_camera_view_globals.h"
#include "render_methods/render_method_submit_globals.h"
#include "render/render_objects.h"
#include "render_methods/render_method_data.h"
#include "scenario/cluster_reference_helpers.h"
#include "math/real_math_types.h"
#include "memory/datum_index.h"
#include "tag_files/tag_types.h"
#include "game/game_globals_storage.h"
#include <xtl.h>
#include "rasterizer/rasterizer_primitives.h"
#include "multithreading/thread_tls.h"
#include <string.h>
#include "game/game_time.h"
#include "render_methods/render_method_submit.h"
#include "render_methods/render_method_submit_geometry.h"
#include "render_methods/render_method_submit_dependencies.h"
#include "scenario/scenario_interpolators.h"
#include "render/render_mesh.h"
#include "interface/c_gui_widget.h"
#include "interface/gui_animation_transform.h"
#include "interface/gui_widget_keyframes.h"
#include "rasterizer/rasterizer_resource_definitions.h"
#include "rasterizer/rasterizer_states.h"
#include "render/views/render_player_view.h"
#include "game/players.h"
#include "render/render_structure.h"
#include "sky_atm/atmosphere.h"
#include "geometry/geometry_sampling_types.h"
#include "rasterizer/xenon/command_buffer_cache_entry_types.h"
#include "render/shader_reference_types.h"
#include "rasterizer/rasterizer_tag_instance_types.h"
#include "scenario/scenario_interpolator_types.h"
#include "cache/cache_file_globals.h"
#include "scenario/scenario.h"
#include "rasterizer/global_shader_parameter_types.h"
#include "rasterizer/rasterizer_render_globals_types.h"
#include "math/function_definitions.h"
#include "rasterizer/rasterizer_vertex_buffer.h"
#include "bitmaps/bitmap_data.h"
#include "rasterizer/rasterizer_vertex_types.h"
#include "render_methods/render_method_definitions.h"
#include "scenario/scenario_tag.h"
#include "bitmaps/bitmap_group.h"
#include "bitmaps/bitmap_group_definitions.h"
#include "render/render_camera_types.h"
#include "rasterizer/rasterizer_global_definitions.h"
#include "rasterizer/rasterizer_implicit_geometry_types.h"
#include "geometry/geometry_material_types.h"
#include "rasterizer/rasterizer_textures_cache.h"
#include "rasterizer/rasterizer.h"
#include "cubemaps/cubemap_sample.h"
#include "render/reflection_capture.h"
#include "render/render_quality_settings.h"
#include "structures/structure_bsp_tag.h"
#include "render/shader_extern_info_types.h"
#include "geometry/render_geometry_parts.h"
#include "rasterizer/xenon/command_buffer_cache_types.h"
#include "rasterizer/xenon/command_buffer_cache.h"
#include "rasterizer/rasterizer_compiled_shader_types.h"
#include "render_methods/render_method_shader_definition_types.h"
#include "rasterizer/rasterizer_vertex_definitions.h"
#include "rasterizer/rasterizer_shader_definitions.h"
#include "render_methods/render_method.h"
#include "rasterizer/rasterizer_stencil.h"
#include "rasterizer/rasterizer_index_buffer.h"
#include "render/render_geometry.h"
#include "geometry/render_geometry_types.h"
#include "geometry/render_geometry_mesh_types.h"
#include "game/game_globals.h"
#include "scenario/scenario_access.h"
#include "scenario/scenario_interpolator_definition.h"
#include "sky_atm/atmosphere_fog_interface.h"
#include "memory/data.h"
#include "render/render_texture_camera_types.h"
#include "rasterizer/rasterizer_dynamic_render_target_types.h"
#include "rasterizer/rasterizer_render_target_types.h"
#include "render/render_view.h"
#include "render/render.h"
#include "scenario/scenario_lightmap_types.h"
#include "render/render_structure_globals_types.h"
#include "rasterizer/rasterizer_render_targets.h"
#include "memory/tls_globals.h"
#include "objects/emblem_info.h"
#include "objects/emblems.h"
#include "rasterizer/rasterizer_shader_tag_types.h"
#include "cseries/pointer_utilities.h"
#include "rasterizer/xenon/d3d_vertex_shader.h"
struct s_global_shader_category_dependency { long render_method_definition_category_index; s_tag_block category_options; };
struct s_render_method_submit_declaration
{
    long position;
    long reserved0;
    long secondary;
    long reserved1;
    long lighting;
};
struct s_destination_info { short source_index; short dest_index; };

namespace
{
// Scope tag-backed plans to the frame that acquired them. Map changes can reuse
// the tag allocation, so check the loaded cache and the template datum as well.
struct s_binding_plan_epoch
{
    const cache_file_tag_instance *tags;
    long checksum;
    long frame;
    unsigned __int64 generation;
};

s_binding_plan_epoch g_binding_plan_epoch;

struct s_submitted_shader_state
{
    const void *shader_template;
    long template_index;
    unsigned short template_salt;
    e_transfer_vector_vertex_types transfer_type;
    unsigned __int64 generation;
};

s_submitted_shader_state g_submitted_shader_state;

static __forceinline unsigned __int64 render_method_submit_plan_generation()
{
    const long frame = c_render_globals::get_frame_index();
    const long checksum = cache_files_get_header()->content_hash_mask;
    if (g_binding_plan_epoch.tags != global_tag_instances || g_binding_plan_epoch.checksum != checksum ||
        g_binding_plan_epoch.frame != frame)
    {
        g_binding_plan_epoch.tags = global_tag_instances;
        g_binding_plan_epoch.checksum = checksum;
        g_binding_plan_epoch.frame = frame;
        ++g_binding_plan_epoch.generation;
    }
    return g_binding_plan_epoch.generation;
}

enum e_binding_range
{
    _binding_texture,
    _binding_pixel_constant,
    _binding_integer_constant,
    _binding_vertex_constant,
    _binding_boolean_constant,
    _binding_extern_sampler,
    _binding_pixel_extern,
    _binding_vertex_extern,
    k_binding_range_count
};

struct s_binding_range
{
    const s_render_method_routing_info *first;
    const s_render_method_routing_info *last;

    const s_render_method_routing_info *begin() const { return first; }
    const s_render_method_routing_info *end() const { return last; }
};

struct s_render_method_binding_plan
{
    const rasterizer_implicit_geometry_template *shader_template;
    const void *entry_points;
    const void *entries;
    const void *bindings;
    long template_index;
    long entry_point;
    unsigned __int64 generation;
    unsigned short template_salt;
    s_binding_range ranges[k_binding_range_count];
    // Each packed range has six count bits.
    s_render_method_routing_info routes[k_binding_range_count * 63];
};

constexpr unsigned int k_binding_plan_count = 128;
s_render_method_binding_plan g_binding_plans[k_binding_plan_count];
s_render_method_binding_plan *g_last_binding_plan;

static const s_render_method_binding_plan &render_method_submit_get_binding_plan(
    const rasterizer_implicit_geometry_template *shader_template, long template_index, long entry_point)
{
    const auto template_slot = DATUM_INDEX_TO_ABSOLUTE_INDEX(template_index);
    const auto salt = template_index != NONE ? global_tag_instances[template_slot].tag_index_datum_header : 0;
    const auto generation = render_method_submit_plan_generation();
    const auto *entry_points = (const unsigned short *)shader_template->entry_points.address;
    const auto *entries = (const rasterizer_implicit_geometry_entry *)shader_template->entries.address;
    const auto *bindings = (const rasterizer_implicit_geometry_binding *)shader_template->bindings.address;
    const auto matches = [&](const s_render_method_binding_plan &plan)
    {
        return plan.shader_template == shader_template && plan.template_index == template_index && plan.entry_point == entry_point &&
            plan.generation == generation && plan.template_salt == salt && plan.entry_points == entry_points &&
            plan.entries == entries && plan.bindings == bindings;
    };
    const auto *last = g_last_binding_plan;
    if (last && matches(*last))
        return *last;

    const unsigned int bucket = (template_slot ^ (template_slot >> 7) ^ (entry_point * 37)) & (k_binding_plan_count - 1);
    auto &plan = g_binding_plans[bucket];
    g_last_binding_plan = &plan;
    if (&plan != last && matches(plan))
        return plan;

    const auto &entry = entries[entry_points[entry_point] & 0x3ff];
    const unsigned short packed_ranges[k_binding_range_count] =
    {
        entry.textures, entry.pixel_constants, entry.integer_constants, entry.vertex_constants, entry.boolean_constants,
        entry.samplers, entry.pixel_externs, entry.vertex_externs
    };

    auto *output = plan.routes;
    for (unsigned int range = 0; range < k_binding_range_count; ++range)
    {
        const unsigned short packed = packed_ranges[range];
        const unsigned int count = packed >> 10;
        plan.ranges[range] = { output, output + count };
        for (unsigned int index = 0; index < count; ++index)
        {
            const auto &binding = bindings[(packed & 0x3ff) + index];
            output->destination_index = binding.destination_index;
            output->source_index = binding.source_index;
            if (range >= _binding_extern_sampler)
                output->extern_type = binding.source_index < k_number_of_render_method_externs
                    ? k_global_shader_parameters[binding.source_index].type : -1;
            else
                output->bitmap_flags = range == _binding_texture && (binding.bitmap_flags & 1) ? 20 : 0;
            ++output;
        }
    }
    plan.shader_template = shader_template;
    plan.entry_points = entry_points;
    plan.entries = entries;
    plan.bindings = bindings;
    plan.template_index = template_index;
    plan.template_salt = salt;
    plan.entry_point = entry_point;
    plan.generation = generation;
    return plan;
}
}

// @address 0x222ec k_real_constant_pool
// @address 0x76b8d0 g_resource_runtime_manager
// @address 0x7e6bf8 g_rasterizer_sampler_filter_modes
// @address 0x8e6738 ?x_current_player_view@c_player_view@@1PAV1@A
// @address 0x1a5df8 rasterizer_device_set_sampler_filter_modes
// @address 0x1a4e20 D3DDevice_BlockOnFence
// @flags /TP /O2 /Oc
// @address 0x74cb03 use_command_buffers
// @address 0x5b9f20 D3DResource_IsBusy
// @address 0x8478fc g_shader_constant_water_memexport_addr
#if !defined(_XBOX) || defined(__clang__)
// PC port only: the 16 bytes at 0x82825d90 are zero in the shipped image (verified); the Xbox build resolves this tag to its linked address.
real_vector4d g_shader_constant_water_memexport_addr = { 0.0f, 0.0f, 0.0f, 0.0f };
#endif
// @address 0x1825e8 D3DDevice_RunCommandBuffer
// @address 0x5c1a60 D3DVertexShader_Bind
// @address 0x5c13b8 D3DDevice_EndCommandBuffer
// @address 0x5c0f40 D3DDevice_BeginCommandBuffer
// @address 0x5c0d48 D3DCommandBuffer_GetClone
class c_render_method;
// @address 0x184b38 ?get_compiled_pixel_shader@c_render_method@@QBAPBVc_rasterizer_compiled_pixel_shader@@W4e_entry_point@@@Z
struct s_mesh;
struct s_part;
class c_render_method;
struct s_cached_command_buffer;
struct s_mesh;
// match: 0x181958: other callers retain incompatible C-linkage mesh parameter types.
// @address 0x180008 ?render_method_submit_set_texture@@YA_NJJJ@Z
bool render_method_submit_set_texture(long sampler_index, long bitmap_group_index, long bitmap_index)
{
    bool result = false;
    if (bitmap_group_index != -1 && bitmap_index != -1)
    {
        c_rasterizer_texture_ref texture_ref;
        texture_ref.clear();
        const bitmap_data *entry;
        if (::bitmap_group_get_xenon_hardware_format(bitmap_group_index, bitmap_index, &texture_ref, &entry, (__int64 *)(0)))
        {
            c_rasterizer::set_sampler_texture(sampler_index, texture_ref);
            result = true;
        }
    }
    return result;
}
// @address 0x847b28 ?m_change_colors@c_render_method_data@@2PAKA
unsigned long c_render_method_data::m_change_colors[4];
// @address 0x8e6747 ?m_valid@c_render_method_data@@2_NA
bool c_render_method_data::m_valid;
// @address 0x8e6764 ?m_cubemap_blend_factor@c_render_method_data@@2MA
float c_render_method_data::m_cubemap_blend_factor;
// @address 0x8e6768 ?m_context_interface@c_render_method_data@@2P6AMJJJ@ZA
float (*c_render_method_data::m_context_interface)(long, long, long);
// @address 0x758d1c ?m_lightmap_bsp_index@c_render_method_data@@2JA
long c_render_method_data::m_lightmap_bsp_index = -1;
// @address 0x7dc504 ?m_lightmap_cluster_reference@c_render_method_data@@2Us_cluster_reference@@A
s_cluster_reference c_render_method_data::m_lightmap_cluster_reference = { -1, 0xff };
// @address 0x757704 ?m_lightmap_instance_index@c_render_method_data@@2JA
long c_render_method_data::m_lightmap_instance_index = -1;
// @address 0x7dc508 ?m_cubemap_dynamic_0_cluster_reference@c_render_method_data@@2Us_cluster_reference@@A
s_cluster_reference c_render_method_data::m_cubemap_dynamic_0_cluster_reference = { -1, 0xff };
// @address 0x75a150 ?m_cubemap_dynamic_0_index@c_render_method_data@@2JA
long c_render_method_data::m_cubemap_dynamic_0_index = -1;
// @address 0x7dc50c ?m_cubemap_dynamic_1_cluster_reference@c_render_method_data@@2Us_cluster_reference@@A
s_cluster_reference c_render_method_data::m_cubemap_dynamic_1_cluster_reference = { -1, 0xff };
// @address 0x75a154 ?m_cubemap_dynamic_1_index@c_render_method_data@@2JA
long c_render_method_data::m_cubemap_dynamic_1_index = -1;
// @address 0x75a158 ?m_context@c_render_method_data@@2JA
long c_render_method_data::m_context = -1;
// @address 0x180098 ?render_method_submit_valid@@YAXXZ
void render_method_submit_valid()
{
    c_render_method_data::m_lightmap_bsp_index = -1;
    c_render_method_data::m_cubemap_blend_factor = 0.0f;
    c_render_method_data::m_lightmap_cluster_reference = invalid_cluster_reference_get();
    c_render_method_data::m_lightmap_instance_index = -1;
    c_render_method_data::m_cubemap_dynamic_0_cluster_reference = invalid_cluster_reference_get();
    c_render_method_data::m_cubemap_dynamic_0_index = -1;
    c_render_method_data::m_cubemap_dynamic_1_cluster_reference = invalid_cluster_reference_get();
    c_render_method_data::m_cubemap_dynamic_1_index = -1;
    c_render_method_data::m_context_interface = 0;
    c_render_method_data::m_context = -1;
}
extern "C" {
// @address 0x75a15c g_render_method_submit_cached_definition_index
long g_render_method_submit_cached_definition_index = -1;
// @address 0x8e688b g_render_method_submit_cached_state_enabled
unsigned char g_render_method_submit_cached_state_enabled;
// @address 0x8e6894 g_render_state_cache_should_be_invalidated
unsigned char g_render_state_cache_should_be_invalidated;
// @address 0x750e6c c_lighting_interface::m_dominant_light_dir
real_vector4d c_lighting_interface::m_dominant_light_dir = { 0.0f, 0.0f, 1.0f, 1.0f };
// @address 0x750e7c c_lighting_interface::m_dominant_light_intensity
real_rgb_color c_lighting_interface::m_dominant_light_intensity = { 1.0f, 1.0f, 1.0f };
// @address 0x11bcc38 g_render_method_submit_cluster_color
real_argb_color g_render_method_submit_cluster_color;
// @address 0x11fd804 g_render_method_submit_loop_phase
float g_render_method_submit_loop_phase;
// @address 0x11fd808 g_render_method_submit_loop_phase_tick
long g_render_method_submit_loop_phase_tick;
}
// @address 0x250e8 k_global_shader_parameters
static __forceinline void render_method_submit_set_data(float cubemap_blend_factor, long structure_bsp_index,
    s_cluster_reference lightmap_cluster_reference, long lightmap_instance_index,
    s_cluster_reference cubemap_dynamic_0_cluster_reference, long cubemap_dynamic_0_index,
    s_cluster_reference cubemap_dynamic_1_cluster_reference, long cubemap_dynamic_1_index, long unused,
    const s_shader_reference *change_colors, long context, float (*context_interface)(long, long, long))
{
    c_render_method_data::m_valid = true;
    c_render_method_data::m_cubemap_blend_factor = cubemap_blend_factor;
    c_render_method_data::m_lightmap_bsp_index = structure_bsp_index;
    c_render_method_data::m_lightmap_cluster_reference = lightmap_cluster_reference;
    c_render_method_data::m_lightmap_instance_index = lightmap_instance_index;
    c_render_method_data::m_cubemap_dynamic_0_cluster_reference = cubemap_dynamic_0_cluster_reference;
    c_render_method_data::m_cubemap_dynamic_0_index = cubemap_dynamic_0_index;
    c_render_method_data::m_cubemap_dynamic_1_cluster_reference = cubemap_dynamic_1_cluster_reference;
    c_render_method_data::m_cubemap_dynamic_1_index = cubemap_dynamic_1_index;
    c_render_method_data::m_context_interface = context_interface;
    c_render_method_data::m_context = context;
    if (change_colors)
        memcpy(c_render_method_data::m_change_colors, change_colors->colors, sizeof(c_render_method_data::m_change_colors));
    if (structure_bsp_index != -1 && (lightmap_cluster_reference.bsp_index != -1 || lightmap_instance_index != -1)
        && structure_bsp_index != g_render_method_submit_cached_definition_index)
    {
        for (long i = 0; i < 49; i++)
        {
            if (k_global_shader_parameters[i].type == _extern_volatile_per_bsp)
                render_method_submit_single_extern(i);
        }
        g_render_method_submit_cached_definition_index = structure_bsp_index;
    }
}
// @address 0x181348 render_method_submit_set_structure_data
extern "C" void render_method_submit_set_structure_data(bool valid, long structure_bsp_index,
    s_cluster_reference lightmap_cluster_reference, long lightmap_instance_index,
    s_cluster_reference cubemap_dynamic_0_cluster_reference, long cubemap_dynamic_0_index,
    s_cluster_reference cubemap_dynamic_1_cluster_reference, long cubemap_dynamic_1_index, float cubemap_blend_factor,
    const s_shader_reference *change_colors, long context, float (*context_interface)(long, long, long))
{
    render_method_submit_set_data(cubemap_blend_factor, structure_bsp_index, lightmap_cluster_reference, lightmap_instance_index,
        cubemap_dynamic_0_cluster_reference, cubemap_dynamic_0_index, cubemap_dynamic_1_cluster_reference, cubemap_dynamic_1_index,
        valid, change_colors, context, context_interface);
}
static __forceinline void render_method_submit_set_data_from_extern(float cubemap_blend_factor, long structure_bsp_index,
    s_cluster_reference lightmap_cluster_reference, long lightmap_instance_index,
    s_cluster_reference cubemap_dynamic_0_cluster_reference, long cubemap_dynamic_0_index,
    s_cluster_reference cubemap_dynamic_1_cluster_reference, long cubemap_dynamic_1_index, long unused,
    const s_shader_reference *change_colors, long context, float (*context_interface)(long, long, long))
{
    c_render_method_data::m_valid = true;
    c_render_method_data::m_lightmap_bsp_index = structure_bsp_index;
    c_render_method_data::m_lightmap_cluster_reference = lightmap_cluster_reference;
    c_render_method_data::m_lightmap_instance_index = lightmap_instance_index;
    c_render_method_data::m_cubemap_dynamic_0_cluster_reference = cubemap_dynamic_0_cluster_reference;
    c_render_method_data::m_cubemap_dynamic_1_cluster_reference = cubemap_dynamic_1_cluster_reference;
    c_render_method_data::m_cubemap_blend_factor = cubemap_blend_factor;
    c_render_method_data::m_context_interface = context_interface;
    c_render_method_data::m_cubemap_dynamic_1_index = cubemap_dynamic_1_index;
    c_render_method_data::m_cubemap_dynamic_0_index = cubemap_dynamic_0_index;
    c_render_method_data::m_context = context;
    if (change_colors)
        memcpy(c_render_method_data::m_change_colors, change_colors->colors, sizeof(c_render_method_data::m_change_colors));
    if (structure_bsp_index != -1 && (lightmap_cluster_reference.bsp_index != -1 || lightmap_instance_index != -1)
        && structure_bsp_index != g_render_method_submit_cached_definition_index)
    {
        for (long i = 0; i < 49; i++)
        {
            if (k_global_shader_parameters[i].type == _extern_volatile_per_bsp)
                render_method_submit_single_extern(i);
        }
        g_render_method_submit_cached_definition_index = structure_bsp_index;
    }
}
// @address 0x181248 render_method_submit_data
extern "C" void render_method_submit_data(long structure_bsp_index, void *shader_extern_info)
{
    const s_shader_extern_info *extern_info = (const s_shader_extern_info *)shader_extern_info;
    if (extern_info)
    {
        render_method_submit_set_data_from_extern(extern_info->cubemap_state.m_blend_factor, structure_bsp_index, invalid_cluster_reference_get(), -1,
            extern_info->cubemap_state.m_current.m_cluster_reference, extern_info->cubemap_state.m_current.m_bitmap_index,
            extern_info->cubemap_state.m_last.m_cluster_reference, extern_info->cubemap_state.m_last.m_bitmap_index, 0,
            &extern_info->change_colors, extern_info->context, extern_info->context_interface);
    }
    else
    {
        c_render_method_data::m_valid = false;
        render_method_submit_valid();
    }
}
// @address 0x1152710 g_command_buffer_cache
// @address 0x181818 ?find_entry@c_command_buffer_cache@@QAAPAPAUs_cached_command_buffer@@_KI@Z
s_cached_command_buffer **c_command_buffer_cache::find_entry(unsigned __int64 key, unsigned int type)
{
    unsigned int a = (unsigned int)key;
    unsigned int b = (unsigned int)(key >> 32);
    unsigned int c = type;
    a = (a - b - c) ^ (c >> 13);
    b = (b - a - c) ^ (a << 8);
    c = (c - b - a) ^ (b >> 13);
    unsigned int bucket = c % 12287;
    s_cached_command_buffer *entry = g_command_buffer_cache.hash_table[bucket];
    if (entry != 0)
    {
        int probe_step = 0;
        int collisions = g_command_buffer_cache.collision_count;
        while (((unsigned __int64)entry->key_high << 32) + entry->key_low != key || (entry->flags >> 26) != type)
        {
            collisions = collisions + 1;
            unsigned int next_bucket = probe_step + bucket + 1;
            probe_step = probe_step + 2;
            g_command_buffer_cache.collision_count = collisions;
            bucket = next_bucket % 12287;
            if (probe_step <= 20)
            {
                entry = g_command_buffer_cache.hash_table[bucket];
                if (entry == 0)
                    break;
            }
            else
            {
                g_command_buffer_cache.collision_overflow_count = g_command_buffer_cache.collision_overflow_count + 1;
                return 0;
            }
        }
    }
    return &g_command_buffer_cache.hash_table[bucket];
}
// @address 0x181958 render_method_submit_test_geometry_keys
bool render_method_submit_test_geometry_keys(const unsigned __int64 *keys, int count)
{
    const c_tag_resource_cache_file_access_cache *access_cache =
        g_resource_runtime_manager.m_live_object->m_threaded_tag_resource_cache.m_per_thread_access_cache[get_current_thread_index()];
    bool result = true;
    int index = 0;
    while (index < count)
    {
        unsigned __int64 key = *keys;
        result = (unsigned __int64)access_cache->m_cached_resource_snapshots.begin()[(unsigned int)(key >> 15) & 0x7fff] == key;
        if (!result)
            break;
        ++index;
        ++keys;
    }
    return result;
}
__forceinline void render_method_submit_invalidate_cache()
{
    ++g_binding_plan_epoch.generation;
    c_rasterizer::g_current_alpha_blend_mode = c_rasterizer::k_number_of_alpha_blend_modes;
    c_rasterizer::g_current_separate_alpha_blend_mode = c_rasterizer::k_number_of_separate_alpha_blend_modes;
    c_rasterizer::g_current_z_buffer_mode = c_rasterizer::k_number_of_z_buffer_modes;
    c_rasterizer::g_current_stencil_mode = c_rasterizer::_stencil_mode_tron_read_pc;
    XMemSet(c_rasterizer::x_last_sampler_textures, 0, sizeof(c_rasterizer::x_last_sampler_textures));
}
// @address 0x83d74c c_rasterizer::g_current_stencil_mode
// @address 0x182c00 render_method_submit_reset_cached_state
extern "C" void render_method_submit_reset_cached_state()
{
    g_render_method_submit_cached_state_enabled = 0;
    if (g_render_state_cache_should_be_invalidated)
    {
        render_method_submit_invalidate_cache();
        g_render_state_cache_should_be_invalidated = 0;
        g_render_method_submit_cache = k_default_render_method_submit_cache;
    }
}
// @address 0x181468 render_method_submit_draw_mesh_part
extern "C" void render_method_submit_draw_mesh_part(unsigned __int64 p0, const s_render_geometry *geometry, const s_mesh *mesh, const s_part *part,
    int mode, unsigned long *selection, const geometry_material *materials)
{
    bool submitted = false;
    if (!selection)
        submitted = g_command_buffer_cache.cache_if_needed_and_render(p0, geometry, mesh, part, mode, materials);
    if (!submitted)
    {
        if (g_render_state_cache_should_be_invalidated)
        {
            render_method_submit_invalidate_cache();
            g_render_state_cache_should_be_invalidated = 0;
            g_render_method_submit_cache = k_default_render_method_submit_cache;
        }
        render_mesh_part(geometry, mesh, part, mode, selection, materials);
    }
}
// @address 0x181580 ?cache_if_needed_and_render@c_command_buffer_cache@@QAA_N_KPBUs_render_geometry@@PBUs_mesh@@PBUs_part@@HPBUgeometry_material@@@Z
bool c_command_buffer_cache::cache_if_needed_and_render(unsigned __int64 p0, const s_render_geometry *geometry,
    const s_mesh *mesh, const s_part *part, int mode, const geometry_material *materials)
{
    bool submitted = false;
    bool can_submit = false;
    if (use_command_buffers)
    {
        if (mode > _entry_point_default)
        {
            if (mode <= _entry_point_static_lighting_prt_quadratic)
                can_submit = true;
            else
                can_submit = can_submit;
        }
    }
    if (can_submit)
    {
        s_command_buffer_cache_entry **request = (s_command_buffer_cache_entry **)g_command_buffer_cache.find_entry(p0, mode);
        if (request)
        {
            c_render_method *render_method = (c_render_method *)tag_get(0, materials[part->render_method_index].render_method.index);
            bool low_pressure = g_command_buffer_cache.submit_count < 20 && g_command_buffer_cache.m_entry_count < 0xc00;
            s_cached_command_buffer *cached = (s_cached_command_buffer *)*request;
            if (cached)
            {
                __dcbt(cached->key_index * 8, g_command_buffer_cache.m_resource_snapshots);
                unsigned int flags = cached->flags;
                if ((flags & 0x3800000) == 0x1000000)
                {
#if defined(_XBOX) && !defined(__clang__)
                    // match: 0x181580: reading the whole key_range word makes cl reload key_index (lhz 0x10(r6)) here
                    // instead of reusing the halfword the __dcbt above loaded; the shift only holds on the big-endian console
                    unsigned short key_index = (unsigned short)(cached->key_range >> 16);
#else
                    unsigned short key_index = cached->key_index;
#endif
                    if (!render_method_submit_test_geometry_keys(
                            &g_command_buffer_cache.m_resource_snapshots[key_index].key, cached->key_count))
                    {
                        cached->flags = (flags & ~0x3800000) | 0x1800000;
                        ++g_command_buffer_cache.command_buffer_invalidation_count;
                    }
                }
            }
            else if (low_pressure)
                g_command_buffer_cache.new_entry(request, p0, mode);

            cached = (s_cached_command_buffer *)*request;
            if (cached)
            {
                unsigned int state = (cached->flags >> 23) & 7;
                switch (state)
                {
                case 2:
                    g_command_buffer_cache.set_dynamic_render_state(cached,
                        materials[part->render_method_index].render_method.index, render_method,
                        mesh, mode);
                    return true;
                case 3:
                    if (D3DResource_IsBusy(cached->buffer) != 0 || !low_pressure)
                        break;
                    // fall through: an idle state-3 entry is rebuilt like a new one
                case 0:
                    if (g_command_buffer_cache.record((s_cached_command_buffer *)*request, render_method,
                            materials[part->render_method_index].render_method.index, geometry, mesh, part, mode))
                    {
                        g_command_buffer_cache.set_dynamic_render_state((s_cached_command_buffer *)*request,
                            materials[part->render_method_index].render_method.index, render_method,
                            mesh, mode);
                        submitted = true;
                    }
                    break;
                }
            }
        }
    }
    return submitted;
}
// @address 0x183350 render_method_submit_set_device_texture
extern "C" void render_method_submit_set_device_texture(D3DDevice *device, long sampler, c_rasterizer_texture_ref texture_ref)
{
    if (texture_ref.get_datum_ref() != -1 && texture_ref.valid())
    {
        D3DBaseTexture *texture = texture_ref.get_d3d_texture();
        device->SetTexture(sampler, texture);
    }
    else
    {
        device->SetTexture(sampler, 0);
    }
}
// @address 0x1832a0 render_method_submit_set_bitmap_texture
extern "C" bool render_method_submit_set_bitmap_texture(D3DDevice *device, s_command_buffer_resource_snapshot *memory_entry, long sampler,
    long tag_index, long bitmap_index)
{
    bool bound = false;
    if (tag_index != -1 && bitmap_index != -1)
    {
        c_rasterizer_texture_ref texture_ref;
        texture_ref.clear();
        const bitmap_data *entry;
        if (::bitmap_group_get_xenon_hardware_format(tag_index, bitmap_index, &texture_ref, &entry, (__int64 *)&memory_entry->key))
        {
            render_method_submit_set_device_texture(device, sampler, texture_ref);
            bound = true;
        }
    }
    if (!bound)
        D3DDevice_SetTexture(device, sampler, 0, (1ui64 << 63) >> (unsigned int)(sampler + 32));
    return bound;
}
// @address 0x1848a8 ?render_method_submit@@YA_NJPBVc_render_method@@W4e_vertex_type@@W4e_transfer_vector_vertex_types@@W4e_entry_point@@_N@Z
bool render_method_submit(long render_method_context_tag_index, class c_render_method const *render_method, enum e_vertex_type vertex_type,
    enum e_transfer_vector_vertex_types prt_vertex_type, enum e_entry_point entry_point, bool is_implicit_geometry)
{
    s_render_method_submit_cache *cache = &g_render_method_submit_cache;
    bool changed = !cache->enabled ||
                   render_method != cache->render_method ||
                   entry_point != cache->entry_point ||
                   vertex_type != cache->vertex_type ||
                   prt_vertex_type != g_submitted_shader_state.transfer_type ||
                   g_submitted_shader_state.generation != render_method_submit_plan_generation();
    if (!changed && render_method)
    {
        const long template_index = render_method->get_postprocess_definition()->m_template.index;
        changed = template_index != g_submitted_shader_state.template_index;
        if (!changed && template_index != NONE)
        {
            const auto &tag = global_tag_instances[DATUM_INDEX_TO_ABSOLUTE_INDEX(template_index)];
            changed = g_submitted_shader_state.shader_template != tag.definition ||
                      g_submitted_shader_state.template_salt != tag.tag_index_datum_header;
        }
    }
    do
    {
        if (changed || is_implicit_geometry)
        {
            if (!render_method_submit_volatile_per_shader(render_method, vertex_type, prt_vertex_type, entry_point, is_implicit_geometry))
            {
                g_render_method_submit_cache = k_default_render_method_submit_cache;
                break;
            }
            if (!is_implicit_geometry)
            {
                cache->render_method = render_method;
                cache->entry_point = entry_point;
                cache->vertex_type = vertex_type;
                const long template_index = render_method->get_postprocess_definition()->m_template.index;
                const auto &tag = global_tag_instances[DATUM_INDEX_TO_ABSOLUTE_INDEX(template_index)];
                g_submitted_shader_state = { tag.definition, template_index, tag.tag_index_datum_header, prt_vertex_type, g_binding_plan_epoch.generation };
            }
            else if (changed)
            {
                // A pixel-only submit cannot satisfy a later full bind for this tuple.
                *cache = k_default_render_method_submit_cache;
            }
        }
        if (!render_method_submit_volatile_per_node(render_method_context_tag_index, render_method, entry_point, is_implicit_geometry, 0))
            break;
        return true;
    } while (0);
    return false;
}
// @address 0x184aa0 ?get_compiled_vertex_shader@c_render_method@@QBAPBVc_rasterizer_compiled_vertex_shader@@W4e_vertex_type@@W4e_entry_point@@@Z
const c_rasterizer_compiled_vertex_shader *c_render_method::get_compiled_vertex_shader(e_vertex_type vertex_type, e_entry_point entry_point) const
{
    const s_render_method_shader_definition *definition = (const s_render_method_shader_definition *)tag_get(0, this->definition.index);
    const s_global_render_method_vertex_shader *shared = (const s_global_render_method_vertex_shader *)tag_get(0,
        definition->shared_vertex_shader.index);
    const s_tag_block *vertex_entry = (const s_tag_block *)tag_block_get_element_with_size(&shared->vertex_types, vertex_type, sizeof(s_tag_block));
    const s_rasterizer_global_shader_entry_point *global_entry = (const s_rasterizer_global_shader_entry_point
        *)tag_block_get_element_with_size(vertex_entry, entry_point, sizeof(s_rasterizer_global_shader_entry_point));
    if (global_entry->default_compiled_shader_index != -1)
        return (const c_rasterizer_compiled_vertex_shader *)tag_block_get_element_with_size(&shared->compiled_shaders, global_entry->default_compiled_shader_index,
            sizeof(c_rasterizer_compiled_vertex_shader));
    else
    {
        const s_render_method_postprocess_definition *postprocess = get_postprocess_definition();
        const rasterizer_implicit_geometry_template *shader_template = (const rasterizer_implicit_geometry_template *)tag_get(0,
            postprocess->m_template.index);
        const c_rasterizer_vertex_shader *shader = (const c_rasterizer_vertex_shader *)tag_get(0, shader_template->vertex_shader.index);
        return shader->get_compiled_shader(vertex_type, entry_point, 0);
    }
}
const c_rasterizer_compiled_pixel_shader *c_render_method::get_compiled_pixel_shader(e_entry_point entry_point) const
{
    const s_render_method_shader_definition *definition = (const s_render_method_shader_definition *)tag_get(0, this->definition.index);
    long shader_index = -1;
    const s_global_render_method_pixel_shader *shared = (const s_global_render_method_pixel_shader *)tag_get(0,
        definition->shared_pixel_shader.index);
    const s_rasterizer_global_shader_entry_point *global_entry_point = (const s_rasterizer_global_shader_entry_point
        *)tag_block_get_element_with_size(&shared->entry_points, entry_point, sizeof(s_rasterizer_global_shader_entry_point));
    if (global_entry_point->category_dependency.count != 0)
    {
        const s_global_shader_category_dependency *dependency = (const s_global_shader_category_dependency
            *)tag_block_get_element_with_size(&global_entry_point->category_dependency, 0, sizeof(s_global_shader_category_dependency));
        const long *option = (const long *)tag_block_get_element_with_size(&dependency->category_options,
            (short)this->get_selected_option((short)dependency->render_method_definition_category_index), sizeof(long));
        shader_index = *option;
    }
    else if (global_entry_point->default_compiled_shader_index != -1)
        shader_index = global_entry_point->default_compiled_shader_index;
    if (shader_index == -1)
    {
        const s_render_method_postprocess_definition *postprocess = this->get_postprocess_definition();
        const rasterizer_implicit_geometry_template *shader_template = (const rasterizer_implicit_geometry_template *)tag_get(0,
            postprocess->m_template.index);
        const c_rasterizer_pixel_shader *shader = (const c_rasterizer_pixel_shader *)tag_get(0, shader_template->pixel_shader.index);
        return shader->get_compiled_shader(entry_point, 0);
    }
    else
        return (const c_rasterizer_compiled_pixel_shader *)tag_block_get_element_with_size(&shared->compiled_shaders, shader_index,
            sizeof(c_rasterizer_compiled_pixel_shader));
}
// @address 0x196068 ?get_default_texture_rasterizer_texture_ref@c_rasterizer_globals@@QBA?BVc_rasterizer_texture_ref@@J@Z
#if defined(_XBOX) && !defined(__clang__)
inline const c_rasterizer_texture_ref c_rasterizer_globals::get_default_texture_rasterizer_texture_ref(long index) const
#else
const c_rasterizer_texture_ref c_rasterizer_globals::get_default_texture_rasterizer_texture_ref(long index) const
#endif
{
    c_rasterizer_texture_ref result;
    const s_rasterizer_default_texture *default_texture = (const s_rasterizer_default_texture
        *)tag_block_get_element_with_size(&m_default_textures_refs, index, sizeof(s_rasterizer_default_texture));
    const bitmap_data *entry;
    ::bitmap_group_get_xenon_hardware_format(default_texture->bitmap.index, 0, &result, &entry, (__int64 *)(0));
    return result;
}
namespace
{
struct s_shader_plan
{
    const c_render_method *render_method;
    const rasterizer_implicit_geometry_template *shader_template;
    const s_render_method_postprocess_definition *postprocess;
    const void *options;
    unsigned __int64 generation;
    long definition_index;
    long template_index;
    e_vertex_type vertex_type;
    e_transfer_vector_vertex_types transfer_type;
    e_entry_point entry_point;
    unsigned short template_salt;
    bool pixel_only;
    const c_rasterizer_compiled_vertex_shader *vertex_shader;
    const c_rasterizer_compiled_pixel_shader *pixel_shader;
};

constexpr unsigned int k_shader_plan_count = 256;
s_shader_plan g_shader_plans[k_shader_plan_count];
s_shader_plan *g_last_shader_plan;

static const s_shader_plan &render_method_submit_get_shader_plan(const c_render_method *render_method,
    const rasterizer_implicit_geometry_template *shader_template, e_vertex_type vertex_type,
    e_transfer_vector_vertex_types transfer_type, e_entry_point entry_point, bool pixel_only)
{
    const auto generation = render_method_submit_plan_generation();
    const auto *postprocess = render_method->get_postprocess_definition();
    const long template_index = postprocess ? postprocess->m_template.index : -1;
    const unsigned short salt = template_index != NONE
        ? global_tag_instances[DATUM_INDEX_TO_ABSOLUTE_INDEX(template_index)].tag_index_datum_header : 0;
    const auto matches = [&](const s_shader_plan &plan)
    {
        return plan.render_method == render_method && plan.vertex_type == vertex_type && plan.transfer_type == transfer_type &&
            plan.entry_point == entry_point && plan.pixel_only == pixel_only && plan.generation == generation &&
            plan.shader_template == shader_template && plan.postprocess == postprocess && plan.options == render_method->options.address &&
            plan.definition_index == render_method->definition.index && plan.template_index == template_index && plan.template_salt == salt;
    };
    const auto *last = g_last_shader_plan;
    if (last && matches(*last))
        return *last;

    const auto material_address = (unsigned __int64)render_method;
    const unsigned int bucket = ((material_address >> 2) ^ (material_address >> 10) ^
        (vertex_type * 17 + transfer_type * 31 + entry_point * 37 + pixel_only * 43)) & (k_shader_plan_count - 1);
    auto &plan = g_shader_plans[bucket];
    g_last_shader_plan = &plan;
    if (&plan != last && matches(plan))
        return plan;

    const auto *vertex_shader = pixel_only ? nullptr : render_method->get_compiled_vertex_shader(vertex_type, entry_point);
    const auto *pixel_shader = render_method->get_compiled_pixel_shader(entry_point);
    plan = { render_method, shader_template, postprocess, render_method->options.address, generation,
        render_method->definition.index, template_index, vertex_type, transfer_type, entry_point, salt,
        pixel_only, vertex_shader, pixel_shader };
    return plan;
}
}

bool render_method_submit_bind_shaders(const c_render_method *render_method,
    const rasterizer_implicit_geometry_template *shader_template, e_vertex_type vertex_type,
    e_transfer_vector_vertex_types transfer_type, e_entry_point entry_point, bool force)
{
    const auto &plan = render_method_submit_get_shader_plan(render_method, shader_template, vertex_type, transfer_type, entry_point, force);
    if (force)
    {
        if (!plan.pixel_shader)
            return false;
        D3DDevice_SetPixelShader(g_rasterizer_device, plan.pixel_shader->get_d3d_shader());
        return true;
    }

    bool vertex_ok = false;
    if (plan.vertex_shader)
    {
        D3DVertexShader *d3d_vertex_shader = plan.vertex_shader->get_d3d_shader();
        D3DVertexDeclaration *declaration = rasterizer_get_vertex_declaration(plan.vertex_type, plan.transfer_type, plan.entry_point);
        D3DDevice_SetVertexDeclaration(c_rasterizer::get_device(), declaration);
        if (d3d_vertex_shader)
        {
            D3DDevice_SetVertexShader(c_rasterizer::get_device(), d3d_vertex_shader);
            vertex_ok = true;
        }
    }
    if (!plan.pixel_shader)
        return false;
    D3DDevice_SetPixelShader(c_rasterizer::get_device(), plan.pixel_shader->get_d3d_shader());
    return vertex_ok;
}

// @address 0x1849c8 ?set_pixel_and_vertex_shaders@@YA_NPBVc_render_method@@W4e_vertex_type@@W4e_transfer_vector_vertex_types@@W4e_entry_point@@@Z
bool set_pixel_and_vertex_shaders(const c_render_method *render_method, e_vertex_type vertex_type,
    e_transfer_vector_vertex_types prt_vertex_type, e_entry_point entry_point)
{
    const auto *postprocess = render_method->get_postprocess_definition();
    const auto *shader_template = postprocess && postprocess->m_template.index != -1
        ? (const rasterizer_implicit_geometry_template *)tag_get(0, postprocess->m_template.index) : nullptr;
    return render_method_submit_bind_shaders(render_method, shader_template, vertex_type, prt_vertex_type, entry_point, false);
}
// @tu0-address 0x8368cc g_command_buffer_device
static __forceinline void render_method_submit_stream(const s_render_geometry *geometry, long buffer_index, long stream, unsigned __int64 frequency)
{
    const c_rasterizer_vertex_buffer *buffer = (const c_rasterizer_vertex_buffer *)render_geometry_get_vertex_buffer(geometry, buffer_index);
    D3DDevice_SetStreamSource(g_command_buffer_device, stream, buffer->m_d3d_buffer, 0, buffer->m_stride, frequency);
}
// @address 0x46e178 ?record_streams@c_command_buffer_cache@@QAAEPAUs_command_buffer_cache_entry@@PBUs_render_geometry@@PBUs_mesh@@PAJ@Z
unsigned char c_command_buffer_cache::record_streams(s_command_buffer_cache_entry *request,
    const s_render_geometry *owner, const s_mesh *part, long *index_type)
{
    bool result = false;
    s_command_buffer_resource_snapshot *entry = g_command_buffer_cache.new_resource_snapshot(request);
    if (entry)
    {
        const c_tag_resource_cache_file_access_cache *cache =
            g_resource_runtime_manager.m_live_object->m_threaded_tag_resource_cache.m_per_thread_access_cache[get_current_thread_index()];
        entry->key = cache->m_cached_resource_snapshots.begin()[datum_index_to_absolute_index(owner->api_resource_handle)];
        const c_rasterizer_index_buffer *indices = render_geometry_get_index_buffer(owner, (unsigned short)part->index_buffer_indices[0]);
        D3DDevice_SetIndices(g_command_buffer_device, indices->get_d3d_buffer());
        unsigned long vertex_buffer = (unsigned short)part->vertex_buffer_indices[0];
        *index_type = indices->get_primitive_type();
        render_method_submit_stream(owner, vertex_buffer, 0, 1);
        unsigned long lighting = (unsigned short)part->vertex_buffer_indices[2];
        if (lighting == 0xffff)
        {
            lighting = (unsigned short)part->vertex_buffer_indices[1];
            if (lighting != 0xffff)
                render_method_submit_stream(owner, lighting, 4, 2);
        }
        else
            render_method_submit_stream(owner, lighting, 4, 2);
        if ((unsigned short)part->vertex_buffer_indices[3] != 0xffff)
            render_method_submit_stream(owner, (unsigned short)part->vertex_buffer_indices[3], 2, 1);
        result = true;
    }
    return result;
}
// @address 0x471468 render_method_submit_build_declaration
extern "C" void render_method_submit_build_declaration(long position, long secondary, long vertex_type, s_render_method_submit_declaration *declaration)
{
    declaration->position = 0;
    declaration->position = c_vertex_declaration_table::calculate_stride(0, position);
    switch (vertex_type)
    {
    case _vertex_type_particle_model:
    case _vertex_type_chud_simple:
        declaration->lighting = c_vertex_declaration_table::calculate_stride(1, _transfer_prt_linear);
        declaration->secondary = 0;
        break;
    case _vertex_type_flat_world:
        declaration->lighting = c_vertex_declaration_table::calculate_stride(1, _transfer_prt_quadratic);
        declaration->secondary = 0;
        break;
    case _vertex_type_chud_fancy:
        declaration->lighting = c_vertex_declaration_table::calculate_stride(1, _transfer_prt_ambient_only);
        declaration->secondary = 0;
        break;
    case _vertex_type_flat_skinned:
    case _vertex_type_screen:
    case _vertex_type_debug:
    case _vertex_type_light_volume:
        declaration->lighting = 0;
        declaration->secondary = c_vertex_declaration_table::calculate_stride(2, secondary);
        break;
    }
}
// @address 0x4a44c0 apply_texture_coordinate_animation
extern "C" void apply_texture_coordinate_animation(s_animation_transform *transform, float time, bool combinative,
    const s_texture_coordinate_keyframe_block *keyframe0, const s_texture_coordinate_keyframe_block *keyframe1, const c_function_definition *transition_function)
{
    if (keyframe0->transition_type == 1)
        transition_function = keyframe0->transition_function;
    const float zero = 0.0f;
    float progress = zero;
    if (transition_function->m_data.address != 0 && transition_function->m_data.size > 0)
        progress = transition_function->map_to_output_range_legacy(transition_function->evaluate_legacy(time, 1.0f));
    transform->texture_uv.x =
        (keyframe1->texture_uv.x - keyframe0->texture_uv.x) * progress + keyframe0->texture_uv.x + (combinative ? transform->texture_uv.x : zero);
    transform->texture_uv.y =
        (keyframe1->texture_uv.y - keyframe0->texture_uv.y) * progress + keyframe0->texture_uv.y + (combinative ? transform->texture_uv.y : zero);
}
// @address 0x4a45a0 apply_sprite_animation
extern "C" void apply_sprite_animation(s_animation_transform *transform, float time, bool combinative,
    const s_sprite_keyframe_block *keyframe0, const s_sprite_keyframe_block *keyframe1, const c_function_definition *transition_function)
{
    if (keyframe0->transition_type == 1)
        transition_function = keyframe0->transition_function;
    float progress = 0.0f;
    if (transition_function->m_data.address != 0 && transition_function->m_data.size > 0)
        progress = transition_function->map_to_output_range_legacy(transition_function->evaluate_legacy(time, 1.0f));
    transform->bitmap_sprite_sequence =
        (short)((long)((float)(keyframe1->sequence - keyframe0->sequence) * progress + 0.5f) + keyframe0->sequence);
    transform->bitmap_sprite_frame =
        (short)((long)((float)(keyframe1->frame - keyframe0->frame) * progress + 0.5f) + keyframe0->frame);
}
// @address 0x75a1c8 k_d3d_texture_address_modes
#if !defined(_XBOX) || defined(__clang__)
// A stored reflection picture a surface uses, and the place it was taken from (create_frame_textures takes it again).
static void render_method_submit_note_reflection(long bitmap_group_index, long bitmap_index, long structure_bsp_index, long cluster_index)
{
    if (g_reflection_capturing || render_quality_reflection_size() == 0 || g_reflection_note_count >= k_maximum_reflection_notes)
        return;
    for (long i = 0; i < g_reflection_note_count; i++)
        if (g_reflection_notes[i].bitmap_index == bitmap_index && g_reflection_notes[i].structure_bsp_index == structure_bsp_index)
            return;
    const structure_bsp *bsp = global_structure_bsp_get(structure_bsp_index);
    if (!bsp || cluster_index < 0 || cluster_index >= bsp->clusters.count)
        return;
    // the surface's own area first, then any: placed pieces all use the map's first picture and say area 0
    for (long c = -1; c < bsp->clusters.count; c++)
    {
        const structure_cluster *cluster = &((const structure_cluster *)bsp->clusters.address)[c < 0 ? cluster_index : c];
        const s_structure_cluster_cubemap_info *info = 0;
        for (long i = 0; i < cluster->cubemaps.count && !info; i++)
            if (((const s_structure_cluster_cubemap_info *)cluster->cubemaps.address)[i].cubemap_bitmap_index == bitmap_index)
                info = &((const s_structure_cluster_cubemap_info *)cluster->cubemaps.address)[i];
        c_rasterizer_texture_ref texture_ref;
        const bitmap_data *entry;
        texture_ref.clear();
        if (!info)
            continue;
        if (!::bitmap_group_get_xenon_hardware_format(bitmap_group_index, bitmap_index, &texture_ref, &entry, (__int64 *)(0)))
            return;
        s_reflection_note *note = &g_reflection_notes[g_reflection_note_count++];
        note->texture = texture_ref.get_d3d_texture();
        note->structure_bsp_index = structure_bsp_index;
        note->bitmap_index = bitmap_index;
        note->position = info->position;
        note->frames = 0;
        return;
    }
}
#endif
// @address 0x18a398 render_method_submit_dynamic_cubemap
extern "C" void render_method_submit_dynamic_cubemap(long sampler_index, long cubemap_index, long structure_bsp_index, long cluster_index)
{
    bool has_texture = false;
    if (cubemap_index != -1 && structure_bsp_index != -1 && structure_bsp_is_active(structure_bsp_index))
    {
        const scenario_structure_bsp_reference *reference =
            &((const scenario_structure_bsp_reference *)((scenario *)global_scenario)->structure_bsp_references.address)[structure_bsp_index];
        if (reference->structure_bsp.index != -1)
        {
            int lightmap_index = reference->cubemap_bitmap_group_reference.index;
            if (lightmap_index != -1 && cubemap_index >= 0)
            {
                const bitmap_group *definition = (const bitmap_group *)tag_get(0, lightmap_index);
                if (cubemap_index < definition->bitmaps.count &&
                    render_method_submit_set_texture(sampler_index, lightmap_index, cubemap_index))
                {
                    has_texture = true;
#if !defined(_XBOX) || defined(__clang__)
                    render_method_submit_note_reflection(lightmap_index, cubemap_index, structure_bsp_index, cluster_index);
#endif
                }
            }
        }
    }
    if (!has_texture)
    {
        int rasterizer_index = global_game_globals->rasterizer_globals_ref.index;
        const c_rasterizer_globals *definition;
        if (rasterizer_index != -1)
            definition = (const c_rasterizer_globals *)tag_get(0, rasterizer_index);
        else
            definition = 0;
        c_rasterizer::set_sampler_texture(sampler_index, ((const c_rasterizer_globals *)definition)->get_default_texture_rasterizer_texture_ref(2));
    }
    c_rasterizer::set_sampler_address_mode(sampler_index, c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp,
        c_rasterizer::_sampler_address_clamp);
    if (g_rasterizer_sampler_filter_modes[sampler_index] != c_rasterizer::_sampler_filter_trilinear)
    {
        if (sampler_index >= 0 && (unsigned int)sampler_index < 26)
            g_rasterizer_sampler_filter_modes[sampler_index] = c_rasterizer::_sampler_filter_trilinear;
        rasterizer_device_set_sampler_filter_modes(c_rasterizer::get_device(), sampler_index, c_rasterizer::_sampler_filter_trilinear, c_rasterizer::_sampler_filter_trilinear);
    }
    D3DDevice *device = c_rasterizer::get_device();
    (c_rasterizer::get_device())->m_Pending.m_Mask[1] |= 1ui64 << 60;
    device->m_Constants.PixelShaderF[15].x = device->m_Constants.PixelShaderF[15].y =
        device->m_Constants.PixelShaderF[15].z = device->m_Constants.PixelShaderF[15].w = c_render_method_data::m_cubemap_blend_factor;
}
// @address 0x18a550 render_method_submit_set_default_texture
extern "C" void render_method_submit_set_default_texture(D3DDevice *d3d_device, s_command_buffer_resource_snapshot *memory_entry,
    int extern_index, int default_sampler)
{
    if (d3d_device != 0)
    {
        D3DDevice_SetSamplerState(d3d_device, default_sampler, D3DSAMP_ADDRESSU, k_d3d_texture_address_modes[1]);
        D3DDevice_SetSamplerState(d3d_device, default_sampler, D3DSAMP_ADDRESSV, k_d3d_texture_address_modes[1]);
        D3DDevice_SetSamplerState(d3d_device, default_sampler, D3DSAMP_ADDRESSW, k_d3d_texture_address_modes[1]);
        rasterizer_device_set_sampler_filter_modes(d3d_device, default_sampler, c_rasterizer::_sampler_filter_bilinear, c_rasterizer::_sampler_filter_bilinear);
    }
    else
    {
        c_rasterizer::set_sampler_address_mode(default_sampler, c_rasterizer::_sampler_address_clamp,
            c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
        if (g_rasterizer_sampler_filter_modes[default_sampler] != c_rasterizer::_sampler_filter_bilinear)
        {
            if (default_sampler >= 0 && (unsigned int)default_sampler < 26)
                g_rasterizer_sampler_filter_modes[default_sampler] = c_rasterizer::_sampler_filter_bilinear;
            rasterizer_device_set_sampler_filter_modes(c_rasterizer::get_device(), default_sampler, c_rasterizer::_sampler_filter_bilinear, c_rasterizer::_sampler_filter_bilinear);
        }
    }
    int rasterizer_index = global_game_globals->rasterizer_globals_ref.index;
    const c_rasterizer_globals *rasterizer_definition;
    if (rasterizer_index != -1)
        rasterizer_definition = (const c_rasterizer_globals *)tag_get(0, rasterizer_index);
    else
        rasterizer_definition = 0;
    int default_texture_index;
    const s_tag_reference *material_textures = (const s_tag_reference *)((const c_rasterizer_globals *)rasterizer_definition)->m_material_textures_refs.address;
    if (extern_index != _render_method_extern_texture_cook_torrance_cc0236)
    {
        if (extern_index != _render_method_extern_texture_cook_torrance_dd0236)
        {
            default_texture_index = material_textures[1].index;
        }
        else
        {
            default_texture_index = material_textures[2].index;
        }
    }
    else
        default_texture_index = material_textures[0].index;
    if (d3d_device != 0)
    {
        render_method_submit_set_bitmap_texture(d3d_device, memory_entry, default_sampler, default_texture_index, 0);
        return;
    }
    render_method_submit_set_texture(default_sampler, default_texture_index, 0);
}
// @address 0x183020 ?evaluate_function@@YAMJPBUs_render_method_animated_parameter@@@Z
float evaluate_function(long render_method_context_tag_index, const s_render_method_animated_parameter *anim_parameter)
{
#if defined(_XBOX) && !defined(__clang__)
    // match: 0x183020: shared constant-pool base register; one base feeds the 0.0 range and 1.0 period lfs
    const float *pool_base = k_real_constant_pool;
    float fv2 = pool_base[200];
#else
    float fv2 = 0.0f;
#endif
    float fv4;
    int t = anim_parameter->input_name;
    int is_692 = (t - 692 == 0);
    int is_range = (unsigned char)(t == 693 || t == 694 || t == 695 || t == 696);
    if (c_render_method_data::m_context_interface && (t != 0 || anim_parameter->range_name != 0)
        && (unsigned char)is_692 == 0 && (unsigned char)is_range == 0)
    {
        fv4 = c_render_method_data::m_context_interface(c_render_method_data::m_context, t, render_method_context_tag_index);
        fv2 = c_render_method_data::m_context_interface(c_render_method_data::m_context, anim_parameter->range_name, render_method_context_tag_index);
    }
    else
    {
#if defined(_XBOX) && !defined(__clang__)
        // match: 0x183020: shared constant-pool base register; the 1.0 lfs reuses the pool base
        float inv = pool_base[0] / anim_parameter->m_time_period_in_seconds;
#else
        float inv = 1.0f / anim_parameter->m_time_period_in_seconds;
#endif
        fv4 = game_time_get_safe_in_seconds() * inv;
        if ((unsigned char)is_692 != 0)
        {
            fv4 = (game_time_get_safe_in_seconds() + (float)c_render_method_data::m_context) * inv;
        }
        else if ((unsigned char)is_range != 0)
        {
            scenario *sc = ((scenario *)global_scenario);
            int idx = t - 693;
            unsigned int id = 0;
            if (sc->interpolators.count > idx)
                id = ((s_scenario_interpolator_definition *)sc->interpolators.address)[idx].name;
            s_scenario_interpolator_state *st = scenario_get_interpolator_state(id, 0);
            int flag = 0;
            if (st != 0)
                flag = st->flags & FLAG(_scenario_interpolator_state_active_bit);
            if ((unsigned char)flag != 0)
            {
                fv4 = hs_interpolator_get_current_value(id, true);
            }
            else
            {
                unsigned int local_index = (unsigned int)-1;
                s_scenario_interpolator_state *st2 = scenario_get_interpolator_state(id, (long *)&local_index);
                float v = fv2;
                if (st2 != 0)
                {
                    float start = st2->start;
                    v = scenario_interpolator_evaluate_at(local_index, start);
                }
                fv4 = v;
            }
        }
        if ((unsigned char)is_range == 0 && *static_cast<const unsigned char *>(anim_parameter->function.m_data.address) != 3)
            fv4 = (float)(fv4 - __fcfid(__fctidz(fv4)));
    }
    return anim_parameter->function.evaluate_legacy(fv4, fv2);
}
static void render_method_submit_apply_externs(const s_render_method_binding_plan &plan, long type, bool force,
    long *last_sampler_textures)
{
    for (const auto &route : plan.ranges[_binding_extern_sampler])
    {
        if (type == route.extern_type)
        {
            if (g_render_state_cache_should_be_invalidated)
                last_sampler_textures[route.destination_index] = -1;
            submit_extern_texture(0, 0, route.source_index, route.destination_index);
        }
    }
    for (const auto &route : plan.ranges[_binding_pixel_extern])
    {
        if (force || type == route.extern_type)
        {
            real_vector4d value;
            get_extern_constant(route.source_index, &value);
            c_rasterizer::get_device()->SetPixelShaderConstantF(route.destination_index, value.n, 1);
        }
    }
    for (const auto &route : plan.ranges[_binding_vertex_extern])
    {
        if (force || type == route.extern_type)
        {
            real_vector4d value;
            get_extern_constant(route.source_index, &value);
            c_rasterizer::get_device()->SetVertexShaderConstantF(route.destination_index, value.n, 1);
        }
    }
}

// @address 0x182368 render_method_submit_externs
void render_method_submit_externs(const c_render_method *render_method, long entry_point, long volatility_level, unsigned char using_command_buffers)
{
    const s_render_method_postprocess_definition *postprocess = render_method->get_postprocess_definition();
    long template_index = postprocess->m_template.index;
    const auto *shader_template = (const rasterizer_implicit_geometry_template *)tag_get(0, template_index);
    render_method_submit_apply_externs(render_method_submit_get_binding_plan(shader_template, template_index, entry_point),
        volatility_level, using_command_buffers, c_rasterizer::x_last_sampler_textures);
}

void render_method_submit_apply_bindings(const s_render_method_postprocess_definition *postprocess,
    const rasterizer_implicit_geometry_template *shader_template, long entry_point, long *last_sampler_textures)
{
    const auto &plan = render_method_submit_get_binding_plan(shader_template, postprocess->m_template.index, entry_point);
    const auto *textures = (const s_render_method_postprocess_texture *)postprocess->m_textures.address;
    const auto *values = (const real_vector4d *)postprocess->m_real_constants.address;
    const long *integer_values = (const long *)postprocess->m_int_constants.address;
    unsigned long boolean_values = postprocess->m_bool_constants;
    render_method_submit_apply_externs(plan, _extern_volatile_per_shader, false, last_sampler_textures);
    for (const auto &binding : plan.ranges[_binding_texture])
    {
        long sampler = binding.destination_index + binding.bitmap_flags;
        const s_render_method_postprocess_texture *texture = &textures[binding.source_index];
        long address_mode = texture->address_mode & 15;
        c_rasterizer::set_sampler_address_mode(sampler, (c_rasterizer::e_sampler_address_mode)address_mode,
            (c_rasterizer::e_sampler_address_mode)(texture->address_mode >> 4),
            (c_rasterizer::e_sampler_address_mode)address_mode);
        c_rasterizer::set_sampler_filter_mode(sampler, static_cast<c_rasterizer::e_sampler_filter_mode>(texture->filter_mode));
        if (!set_extern_texture(0, sampler, texture->extern_texture_mode))
        {
            long bitmap_index = texture->bitmap_reference.index;
            if (bitmap_index != -1)
            {
                const bitmap_group *bitmap =
                    (const bitmap_group *)tag_get('bitm', bitmap_index);
                long frame = texture->bitmap_index > 0 ? texture->bitmap_index : 0;
                long maximum = bitmap->bitmaps.count - 1;
                render_method_submit_set_texture(
                    sampler, bitmap_index, frame < maximum ? (texture->bitmap_index > 0 ? texture->bitmap_index : 0) : maximum);
            }
            else if (texture->extern_texture_mode)
            {
                long globals_index = global_game_globals->rasterizer_globals_ref.index;
                const c_rasterizer_globals *globals = globals_index != -1
                    ? (const c_rasterizer_globals *)tag_get('rasg', globals_index)
                    : 0;
                c_rasterizer::set_sampler_texture(sampler, globals->get_default_texture_rasterizer_texture_ref(0));
            }
        }
    }
    for (const auto &binding : plan.ranges[_binding_pixel_constant])
    {
        c_rasterizer::set_pixel_shader_constant(binding.destination_index, 1, &values[binding.source_index]);
    }
    for (const auto &binding : plan.ranges[_binding_integer_constant])
    {
        int value[4];
        value[0] = integer_values[binding.source_index];
        value[1] = 0;
        value[2] = 1;
        value[3] = 0;
        D3DDevice_SetPixelShaderConstantI(g_rasterizer_device, binding.destination_index, value, 1);
    }
    for (const auto &binding : plan.ranges[_binding_vertex_constant])
    {
        c_rasterizer::set_vertex_shader_constant(binding.destination_index, 1, &values[binding.source_index]);
    }
    for (const auto &binding : plan.ranges[_binding_boolean_constant])
    {
        int boolean_constant = (boolean_values & (1 << binding.source_index)) != 0;
        D3DDevice_SetPixelShaderConstantB(g_rasterizer_device, binding.destination_index, &boolean_constant, 1);
    }
}

static __forceinline void render_method_submit_add_destination(
    short constant_index, short register_index, s_destination_info *destinations, short *count)
{
    for (long index = 0; index < *count; ++index)
    {
        if (destinations[index].source_index == constant_index && destinations[index].dest_index == register_index)
            return;
    }
    s_destination_info *destination = &destinations[*count];
    ++*count;
    destination->source_index = constant_index;
    destination->dest_index = register_index;
}
// @address 0x1833c8 update_constants
extern "C" void update_constants(long render_method_context_tag_index, real_vector4d *constants, s_destination_info *destination_indices,
    short *destination_count, const s_tag_block_index &real_constants, const s_tag_block &routing_info_block, const s_tag_block &overlay_block)
{
    long packed_range = real_constants.value;
    *destination_count = 0;
    for (long index = 0; index < (long)((unsigned long)packed_range >> 10); packed_range = real_constants.value, ++index)
    {
        const s_render_method_routing_info *route = &((const s_render_method_routing_info *)routing_info_block.address)[(packed_range & 0x3ff) + index];
        const s_render_method_animated_parameter *animated = &((const s_render_method_animated_parameter *)overlay_block.address)[route->source_index];
        float value = evaluate_function(render_method_context_tag_index, animated);
        long type = animated->m_parameter_type;
        if (type == _render_method_animated_parameter_type_color)
        {
            real_rgb_color color;
            animated->function.map_to_color_range_legacy(value, &color);
            float green = color.green;
            float blue = color.blue;
            constants[route->shader_source_index].i = color.red;
            constants[route->shader_source_index].j = green;
            constants[route->shader_source_index].k = blue;
        }
        else
        {
            value = animated->function.map_to_output_range_legacy(value);
            switch (type)
            {
            case _render_method_animated_parameter_type_scale_uniform:
                constants[route->shader_source_index].j = value;
            case _render_method_animated_parameter_type_value:
            case _render_method_animated_parameter_type_scale_x:
                constants[route->shader_source_index].i = value;
                break;
            case _render_method_animated_parameter_type_scale_y:
                constants[route->shader_source_index].j = value;
                break;
            case _render_method_animated_parameter_type_translation_x:
                constants[route->shader_source_index].k = value;
                break;
            case _render_method_animated_parameter_type_translation_y:
            case _render_method_animated_parameter_type_alpha:
                constants[route->shader_source_index].w = value;
                break;
            }
        }
        render_method_submit_add_destination(route->shader_source_index, route->destination_index, destination_indices, destination_count);
    }
}
struct s_weighted_atmosphere_parameters;
// @address 0x4b6d0 k_mesh_part_type_entry_points
// @address 0x1819e0 ?set_dynamic_render_state@c_command_buffer_cache@@QAAXPAUs_cached_command_buffer@@JPBVc_render_method@@PBUs_mesh@@J@Z
void c_command_buffer_cache::set_dynamic_render_state(s_cached_command_buffer *cached, long context,
    const c_render_method *render_method, const s_mesh *mesh, long entry_point)
{
    c_command_buffer_cache *memory = &g_command_buffer_cache;
    long shader_entry_point;
    if (entry_point == _entry_point_static_lighting_prt_quadratic)
    {
        if (mesh->flags & FLAG(_mesh_has_vertex_color_bit))
            shader_entry_point = _entry_point_vertex_color_lighting;
        else if (!memory->alternate_entry_point)
            shader_entry_point = k_mesh_part_type_entry_points[mesh->transfer_vector_vertex_type];
        else
            shader_entry_point = _entry_point_static_lighting_sh;
    }
    else
        shader_entry_point = entry_point;
    const s_render_method_postprocess_definition *postprocess = render_method->get_postprocess_definition();
    const c_render_method *method = (const c_render_method *)render_method;
    if (shader_entry_point != _entry_point_albedo)
    {
        if (method->flags & FLAG(c_render_method::k_shader_flag_atmosphere_custom_settings))
            atmosphere_fog_interface_set_atmosphere_constants_by_index(method->m_custom_setting_index);
        else if (method->flags & FLAG(c_render_method::k_shader_flag_atmosphere_fog))
            c_atmosphere_fog_interface::disable_atmosphere();
        else if (c_atmosphere_fog_interface::m_last_custom_index != -2)
        {
            c_atmosphere_fog_interface::m_last_custom_index = -2;
            c_atmosphere_fog_interface::set_constant(&c_atmosphere_fog_interface::m_default_parameters, true, true);
        }
    }
    if (cached->flags & 0x200000)
        render_method_submit_volatile_per_node(context, render_method, shader_entry_point, false, true);
    for (unsigned long index = 0; index < (unsigned char)cached->flags; ++index)
    {
        long constant = ((cached->flags >> 8) & 0x1fff) + index;
        long register_index = memory->constant_registers[constant];
        if (register_index >= 256)
            c_rasterizer::get_device()->SetPixelShaderConstantF(register_index - 256, memory->constants[constant].n, 1);
        else
            c_rasterizer::get_device()->SetVertexShaderConstantF(register_index, memory->constants[constant].n, 1);
    }
    const long template_index = postprocess->m_template.index;
    const auto *shader_template = (const rasterizer_implicit_geometry_template *)tag_get(0, template_index);
    const auto &plan = render_method_submit_get_binding_plan(shader_template, template_index, entry_point);
    if (cached->flags & 0x400000)
    {
        const auto *textures = (const s_render_method_postprocess_texture *)postprocess->m_textures.address;
        for (const auto &route : plan.ranges[_binding_texture])
        {
            const s_render_method_postprocess_texture *texture = &textures[route.source_index];
            if (texture->extern_texture_mode)
            {
                long sampler = route.destination_index + route.bitmap_flags;
                c_rasterizer::x_last_sampler_textures[sampler] = -1;
                if (!set_extern_texture(0, sampler, texture->extern_texture_mode))
                {
                    long bitmap_index = texture->bitmap_reference.index;
                    if (bitmap_index != -1)
                    {
                        const bitmap_group *bitmap = (const bitmap_group *)tag_get(0, bitmap_index);
                        long frame = texture->bitmap_index > 0 ? texture->bitmap_index : 0;
                        long maximum = bitmap->bitmaps.count - 1;
                        render_method_submit_set_texture(sampler, bitmap_index, frame < maximum ? (texture->bitmap_index > 0 ? texture->bitmap_index : 0) : maximum);
                    }
                    else
                    {
                        long globals_index = global_game_globals->rasterizer_globals_ref.index;
                        const c_rasterizer_globals *globals = globals_index != -1 ? (const c_rasterizer_globals *)tag_get(0, globals_index) : 0;
                        c_rasterizer::set_sampler_texture(sampler, globals->get_default_texture_rasterizer_texture_ref(0));
                    }
                }
            }
        }
    }
    unsigned long booleans = postprocess->m_bool_constants;
    const long *integers = (const long *)postprocess->m_int_constants.address;
    for (const auto &route : plan.ranges[_binding_boolean_constant])
    {
        int enabled = (booleans & (1 << route.source_index)) != 0;
        c_rasterizer::get_device()->SetPixelShaderConstantB(route.destination_index, &enabled, 1);
    }
    for (const auto &route : plan.ranges[_binding_integer_constant])
    {
        int value[4];
        value[0] = integers[route.source_index];
        value[1] = 0;
        value[2] = 1;
        value[3] = 0;
        c_rasterizer::get_device()->SetPixelShaderConstantI(route.destination_index, value, 1);
    }
    if (postprocess->m_flags & FLAG(s_render_method_postprocess_definition::_alpha_to_coverage_bit))
        rasterizer_set_alpha_test_enabled(1, 0);
    D3DDevice_RunCommandBuffer(c_rasterizer::get_device(), cached->buffer, 0x3fffffff);
#ifdef HALO3_64BIT
    // Replay writes sampler state directly. The next draw may set an inherited sampler
    // before it reaches the usual render-method this invalidation.
    XMemSet(g_rasterizer_sampler_address_modes, -1, sizeof(g_rasterizer_sampler_address_modes));
    XMemSet(g_rasterizer_sampler_filter_modes, -1, sizeof(g_rasterizer_sampler_filter_modes));
#endif
    if (g_render_method_submit_cached_state_enabled)
        g_render_state_cache_should_be_invalidated = 1;
    else
    {
        render_method_submit_invalidate_cache();
        g_render_method_submit_cache = k_default_render_method_submit_cache;
    }
    if (postprocess->m_flags & FLAG(s_render_method_postprocess_definition::_alpha_to_coverage_bit))
        rasterizer_set_alpha_test_enabled(0, 0);
}
// @address 0x181fa8 render_method_submit_volatile_per_node
bool render_method_submit_volatile_per_node(long render_method_context_tag_index, const c_render_method *render_method, long entry_point, bool is_implicit_geometry, bool using_command_buffers)
{
    bool result = false;
    if ((c_render_method_data::m_valid || is_implicit_geometry) && render_method)
    {
        const s_render_method_postprocess_definition *postprocess = render_method->get_postprocess_definition();
        const rasterizer_implicit_geometry_template *shader_template = (const rasterizer_implicit_geometry_template *)tag_get(0,
            postprocess->m_template.index);
        if (shader_template->entry_point_mask & (1 << entry_point))
        {
            render_method_submit_apply_externs(
                render_method_submit_get_binding_plan(shader_template, postprocess->m_template.index, entry_point),
                _extern_volatile_per_node, using_command_buffers, c_rasterizer::x_last_sampler_textures);
            if (entry_point < postprocess->m_entry_points.count)
            {
                const unsigned short *entry_points = (const unsigned short *)postprocess->m_entry_points.address;
                const s_render_method_postprocess_pass *pass = &postprocess->m_passes[entry_points[entry_point] & 0x3ff];
                for (long index = 0; index < (long)(pass->bitmaps.value >> 10); index++)
                {
                    const s_render_method_routing_info *route = &(
                        (const s_render_method_routing_info *)postprocess->m_routing_info.address)[(pass->bitmaps.value & 0x3ff) + index];
                    const s_render_method_animated_parameter *animated = &postprocess->m_overlays[route->source_index];
                    const s_render_method_postprocess_texture *texture = &((const s_render_method_postprocess_texture *)postprocess->m_textures.address)[route->shader_source_index];
                    float value = evaluate_function(render_method_context_tag_index, animated);
                    const bitmap_group *group = (const bitmap_group *)tag_get(0, texture->bitmap_reference.index);
                    long bitmap_index =
                        (long)((float)floor((float)fmod(
                                   (double)animated->function.map_to_output_range_legacy(value),
                                   (double)(float)group->bitmaps.count)) +
                            0.5f);
                    if (using_command_buffers)
                    {
                        long address_mode = texture->address_mode & 0xf;
                        c_rasterizer::set_sampler_address_mode(route->destination_index, (c_rasterizer::e_sampler_address_mode)address_mode,
                            (c_rasterizer::e_sampler_address_mode)(texture->address_mode >> 4), (c_rasterizer::e_sampler_address_mode)address_mode);
                        c_rasterizer::set_sampler_filter_mode(route->destination_index, static_cast<c_rasterizer::e_sampler_filter_mode>(texture->filter_mode));
                    }
                    c_rasterizer::x_last_sampler_textures[route->destination_index] = -1;
                    render_method_submit_set_bitmap_texture(c_rasterizer::get_device(), 0, route->destination_index, texture->bitmap_reference.index, bitmap_index);
                }
                if ((pass->vertex_real_constants.value >> 10) != 0 || (pass->pixel_real_constants.value >> 10) != 0)
                {
                    real_vector4d constants[64];
                    s_destination_info destinations[64];
                    short destination_count = 0;
                    memcpy(constants, postprocess->m_real_constants.address, postprocess->m_real_constants.count() * sizeof(real_vector4d));
                    update_constants(render_method_context_tag_index, constants, destinations, &destination_count, pass->vertex_real_constants,
                        postprocess->m_routing_info, postprocess->m_overlays);
                    for (long destination_index = 0; destination_index < destination_count; destination_index++)
                        c_rasterizer::get_device()->SetVertexShaderConstantF(
                            destinations[destination_index].dest_index, constants[destinations[destination_index].source_index].n, 1);
                    update_constants(render_method_context_tag_index, constants, destinations, &destination_count, pass->pixel_real_constants, postprocess->m_routing_info,
                        postprocess->m_overlays);
                    for (long destination_index = 0; destination_index < destination_count; destination_index++)
                        c_rasterizer::get_device()->SetPixelShaderConstantF(
                            destinations[destination_index].dest_index, constants[destinations[destination_index].source_index].n, 1);
                }
            }
            result = true;
        }
    }
    return result;
}
static __forceinline void render_method_submit_constant_mask_set(unsigned __int64 *mask, long index)
{
    mask[0] |= (unsigned __int64)1 << (index / 4);
    mask[index / 64 + 1] |= (unsigned __int64)1 << (index % 64);
}
// @address 0x46e2d0 render_method_submit_compute_constant_masks
extern "C" void render_method_submit_compute_constant_masks(c_command_buffer_cache *memory, s_cached_command_buffer *rasterizer_entry,
    const c_render_method *render_method, long entry_point,
    // match: 0x46e2d0: pointer __restrict qualifier prevents alias reload
    unsigned __int64 *__restrict pixel_mask, unsigned __int64 *__restrict vertex_mask, unsigned long *__restrict texture_mask)
{
    const s_render_method_postprocess_definition *postprocess = render_method->get_postprocess_definition();
    const long template_index = postprocess->m_template.index;
    const auto *shader_template = (const rasterizer_implicit_geometry_template *)tag_get(0, template_index);
    const auto &plan = render_method_submit_get_binding_plan(shader_template, template_index, entry_point);
    for (const auto &route : plan.ranges[_binding_pixel_extern])
    {
        if (route.extern_type == _extern_volatile_per_node || route.extern_type == _extern_volatile_per_shader)
        {
            rasterizer_entry->flags |= 0x200000;
            render_method_submit_constant_mask_set(pixel_mask, route.destination_index);
        }
    }
    for (const auto &route : plan.ranges[_binding_vertex_extern])
    {
        if (route.extern_type == _extern_volatile_per_node || route.extern_type == _extern_volatile_per_shader)
        {
            rasterizer_entry->flags |= 0x200000;
            render_method_submit_constant_mask_set(vertex_mask, route.destination_index);
        }
    }
    for (const auto &route : plan.ranges[_binding_extern_sampler])
    {
        if (route.extern_type == _extern_volatile_per_node)
            rasterizer_entry->flags |= 0x200000;
    }
    const auto *textures = (const s_render_method_postprocess_texture *)postprocess->m_textures.address;
    for (const auto &route : plan.ranges[_binding_texture])
    {
        const long sampler = route.destination_index + route.bitmap_flags;
        if (textures[route.source_index].extern_texture_mode)
        {
            *texture_mask |= 1 << sampler;
            if ((rasterizer_entry->flags & 0x3800000) == 0)
            {
                rasterizer_entry->flags |= 0x400000;
                g_command_buffer_cache.texture_entry_count++;
            }
        }
    }
    if (c_render_method_data::m_valid && entry_point < postprocess->m_entry_points.count)
    {
        const s_render_method_postprocess_pass *pass = &postprocess->m_passes[((const unsigned short *)postprocess->m_entry_points.address)[entry_point] & 0x3ff];
        for (long index = 0; index < (long)(pass->pixel_real_constants.value >> 10); index++)
        {
            long register_index =
                postprocess->m_routing_info[(pass->pixel_real_constants.value & 0x3ff) + index]
                    .destination_index;
            rasterizer_entry->flags |= 0x200000;
            render_method_submit_constant_mask_set(pixel_mask, register_index);
        }
        for (long index = 0; index < (long)(pass->vertex_real_constants.value >> 10); index++)
        {
            long register_index =
                postprocess->m_routing_info[(pass->vertex_real_constants.value & 0x3ff) + index]
                    .destination_index;
            rasterizer_entry->flags |= 0x200000;
            render_method_submit_constant_mask_set(vertex_mask, register_index);
        }
        for (long index = 0; index < (long)(pass->bitmaps.value >> 10); index++)
        {
            long register_index = postprocess->m_routing_info[(pass->bitmaps.value & 0x3ff) + index].destination_index;
            *texture_mask |= 1 << register_index;
            rasterizer_entry->flags |= 0x200000;
        }
    }
    if (entry_point == _entry_point_albedo)
    {
        pixel_mask[0] |= g_command_buffer_cache.pixel_constant_masks[0].groups;
        vertex_mask[0] |= g_command_buffer_cache.vertex_constant_mask.groups;
    }
    else
    {
        pixel_mask[0] |= g_command_buffer_cache.pixel_constant_masks[1].groups;
        vertex_mask[0] |= g_command_buffer_cache.vertex_constant_mask.groups;
    }
}
static __forceinline s_dynamic_render_target *render_method_submit_dynamic_target(long type)
{
    if (g_dynamic_render_target_indices[type] != -1)
    {
        long index = g_dynamic_render_target_indices[type];
        return datum_get<s_dynamic_render_target>(g_dynamic_render_targets, index);
    }
    return 0;
}
// @address 0x8e6910 c_render_flags::g_this_frame
// @address 0x8e691c c_render_flags::g_last_window
// match: 0x184c68: canonical owner takes c_player_view *, while this caller retains long.
// @address 0x184c68 set_extern_texture
extern "C" bool set_extern_texture(D3DDevice *device, long sampler, long texture_type)
{
    bool result = false;
    long target_type = 0;
    switch (texture_type)
    {
    case _render_method_extern_texture_global_target_texaccum:
        {
            s_frame_texture_camera camera;
            if (frame_texture_get_source(_dynamic_render_target_type_texture_camera, &camera, 0))
            {
                target_type = 1;
                c_render_flags::g_this_frame |= FLAG(c_render_flags::_texture_camera_sourced_bit);
            }
        }
        break;
    case _render_method_extern_texture_global_target_z:
        target_type = 2;
        break;
    case _render_method_extern_texture_global_target_shadow_buffer1:
        target_type = 3;
        break;
    case _render_method_extern_texture_global_target_normal:
        if (TEST_BIT(c_render_flags::g_last_window, c_render_flags::_tron_effect_bit))
        {
            c_rasterizer::set_aliased_surface_as_texture(sampler, c_rasterizer::_surface_depth_camera);
            result = true;
        }
        break;
    }
    if (target_type != 0)
    {
        s_dynamic_render_target *target = render_method_submit_dynamic_target(target_type);
        if (target)
        {
            if (device)
                render_method_submit_set_device_texture(device, sampler, target->accumulation_texture);
            else
                c_rasterizer::set_sampler_texture(sampler, target->accumulation_texture);
            result = true;
        }
    }
    return result;
}
// The former local surface view called +0x44 width and +0x48 height.
// Access the canonical description members at those same offsets.
// @address 0x750e68 c_lights_view::g_gel_bitmap_index
// @address 0x83f770 g_view_stack
struct render_structure_globals;
static __forceinline void render_method_submit_filter(long sampler, long filter)
{
    long *cache = g_rasterizer_sampler_filter_modes;
    if (cache[sampler] != filter)
    {
        if (sampler >= 0 && (unsigned long)sampler < 26)
            cache[sampler] = filter;
        rasterizer_device_set_sampler_filter_modes(c_rasterizer::get_device(), sampler, filter, filter);
    }
}
static __forceinline const c_rasterizer_globals *render_method_submit_globals()
{
    long index = global_game_globals->rasterizer_globals_ref.index;
    return index != -1 ? (const c_rasterizer_globals *)tag_get(0, index) : 0;
}
static __forceinline void render_method_submit_vector(float *value, float x, float y, float z, float w)
{
    value[0] = x;
    value[1] = y;
    value[2] = z;
    value[3] = w;
}
static __forceinline const render_camera *render_method_submit_current_camera()
{
    c_view *view = 0;
    if (c_view::get_current_stack_level() >= 0)
        view = g_view_stack[c_view::get_current_stack_level()];
    if (!view)
        view = c_player_view::get_global_player_view();
    return view->get_rasterizer_camera();
}
static __forceinline void render_method_submit_depth(const render_camera *camera, float *depth)
{
    const float &near_distance = camera->z_near;
    float far_distance = camera->z_far;
    depth[0] = 1.0f / near_distance;
    depth[1] = -((far_distance - near_distance) / (near_distance * far_distance));
    depth[2] = 0.0f;
    depth[3] = 0.0f;
}
// @address 0x1835d0 submit_extern_texture
extern "C" void submit_extern_texture(D3DDevice *device, s_command_buffer_resource_snapshot *memory_entry, long index,
    long sampler)
{
    float scene_dimensions[4];
    switch (index)
    {
    case _render_method_extern_texture_global_target_texaccum:
        {
            c_rasterizer::set_sampler_address_mode(sampler, c_rasterizer::_sampler_address_clamp,
                c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
            render_method_submit_filter(sampler, c_rasterizer::_sampler_filter_point);
            if (c_rasterizer::m_albedo_texture.valid())
            {
                c_rasterizer::set_sampler_texture(sampler, c_rasterizer::m_albedo_texture);
                long width, height;
                c_rasterizer_texture_ref texture = c_rasterizer::m_albedo_texture;
                texture.get_width_height(0, &width, &height);
                scene_dimensions[0] = (float)width;
                scene_dimensions[1] = (float)height;
            }
            else
            {
                c_rasterizer::e_surface surface = c_rasterizer::_surface_albedo;
                c_rasterizer::set_aliased_surface_as_texture(sampler, surface);
                c_render_surface *render_surface = g_rasterizer_surface_groups[surface].get_specialized_surface(surface);
                scene_dimensions[0] = (float)render_surface->description.m_texture_width;
                scene_dimensions[1] = (float)g_rasterizer_surface_groups[surface].get_specialized_surface(surface)->description.m_texture_height;
            }
            c_rasterizer::get_device()->SetPixelShaderConstantF(14, scene_dimensions, 1);
        }
        break;
    case _render_method_extern_texture_global_target_normal:
        {
            c_rasterizer::set_sampler_address_mode(sampler, c_rasterizer::_sampler_address_clamp,
                c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
            render_method_submit_filter(sampler, c_rasterizer::_sampler_filter_point);
            if (c_rasterizer::m_normal_texture.valid())
            {
                c_rasterizer::set_sampler_texture(sampler, c_rasterizer::m_normal_texture);
                long width, height;
                c_rasterizer_texture_ref texture = c_rasterizer::m_normal_texture;
                texture.get_width_height(0, &width, &height);
                scene_dimensions[0] = (float)width;
                scene_dimensions[1] = (float)height;
            }
            else
            {
                c_rasterizer::e_surface surface = c_rasterizer::_surface_normal;
                c_rasterizer::set_aliased_surface_as_texture(sampler, surface);
                c_render_surface *render_surface = g_rasterizer_surface_groups[surface].get_specialized_surface(surface);
                scene_dimensions[0] = (float)render_surface->description.m_texture_width;
                scene_dimensions[1] = (float)g_rasterizer_surface_groups[surface].get_specialized_surface(surface)->description.m_texture_height;
            }
            c_rasterizer::get_device()->SetPixelShaderConstantF(14, scene_dimensions, 1);
        }
        break;
    case _render_method_extern_texture_global_target_z:
        {
            c_rasterizer::set_sampler_address_mode(sampler, c_rasterizer::_sampler_address_clamp,
                c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
            render_method_submit_filter(sampler, c_rasterizer::_sampler_filter_point);
            c_rasterizer::set_aliased_surface_as_texture(sampler, c_rasterizer::_surface_depth_stencil);
            const render_camera *camera = render_method_submit_current_camera();
            float depth[4];
            render_method_submit_depth(camera, depth);
            c_rasterizer::get_device()->SetPixelShaderConstantF(201, depth, 1);
        }
        break;
    case _render_method_extern_texture_global_target_shadow_buffer1:
        c_rasterizer::set_sampler_address_mode(sampler, c_rasterizer::_sampler_address_clamp,
                c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
        render_method_submit_filter(sampler, c_rasterizer::_sampler_filter_bilinear);
        if (c_rasterizer::surface_valid(c_rasterizer::_surface_shadow_1))
            c_rasterizer::set_aliased_surface_as_texture(sampler, c_rasterizer::_surface_shadow_1);
        else
            c_rasterizer::set_sampler_texture(sampler, render_method_submit_globals()->get_default_texture_rasterizer_texture_ref(0));
        break;
    case _render_method_extern_texture_global_target_texture_camera:
        c_rasterizer::set_sampler_address_mode(sampler, c_rasterizer::_sampler_address_clamp,
                c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
        render_method_submit_filter(sampler, c_rasterizer::_sampler_filter_point);
        break;
    case _render_method_extern_texture_dynamic_light_gel_0:
        {
            bool success = false;
            if (c_lights_view::g_gel_bitmap_index != -1 && render_method_submit_set_texture(sampler, c_lights_view::g_gel_bitmap_index, 0))
            {
                c_rasterizer::set_sampler_address_mode(sampler, c_rasterizer::_sampler_address_wrap,
                c_rasterizer::_sampler_address_wrap, c_rasterizer::_sampler_address_wrap);
                render_method_submit_filter(sampler, c_rasterizer::_sampler_filter_trilinear);
                success = true;
            }
            if (!success)
                c_rasterizer::set_sampler_texture(sampler, render_method_submit_globals()->get_default_texture_rasterizer_texture_ref(0));
        }
        break;
    case _render_method_extern_texture_dynamic_environment_map_0:
        {
            render_method_submit_dynamic_cubemap(sampler, c_render_method_data::m_cubemap_dynamic_0_index,
                c_render_method_data::m_cubemap_dynamic_0_cluster_reference.bsp_index,
                c_render_method_data::m_cubemap_dynamic_0_cluster_reference.cluster_index);
        }
        break;
    case _render_method_extern_texture_dynamic_environment_map_1:
        {
            render_method_submit_dynamic_cubemap(sampler, c_render_method_data::m_cubemap_dynamic_1_index,
                c_render_method_data::m_cubemap_dynamic_1_cluster_reference.bsp_index,
                c_render_method_data::m_cubemap_dynamic_1_cluster_reference.cluster_index);
        }
        break;
    case _render_method_extern_texture_lightprobe_texture:
        if (c_render_method_data::m_lightmap_bsp_index != -1)
        {
            s_scenario_lightmap_bsp_data *lightmap = g_render_structure_globals.lightmap_bsp_data[c_render_method_data::m_lightmap_bsp_index];
            if (lightmap && lightmap->lightprobe_textures_bitmap_group_reference.index != -1)
            {
                const bitmap_group *bitmap = (const bitmap_group *)tag_get(0, lightmap->lightprobe_textures_bitmap_group_reference.index);
                if (bitmap->bitmaps.count > 0 && render_method_submit_set_texture(sampler, lightmap->lightprobe_textures_bitmap_group_reference.index, 0))
                {
                    c_rasterizer::set_sampler_address_mode(sampler, c_rasterizer::_sampler_address_clamp,
                c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
                    render_method_submit_filter(sampler, c_rasterizer::_sampler_filter_lightprobe_texture_array);
                    int enabled;
                    if ((unsigned char)((const bitmap_data *)bitmap->bitmaps.address)->depth == 8)
                    {
                        enabled = 1;
                        float scale[4];
                        render_method_submit_vector(
                            scale, lightmap->compression_vectors[0].scale, lightmap->compression_vectors[1].scale,
                                lightmap->compression_vectors[2].scale, 0.0f);
                        c_rasterizer::get_device()->SetPixelShaderConstantF(210, scale, 1);
                        render_method_submit_vector(
                            scale, lightmap->compression_vectors[3].scale, lightmap->compression_vectors[4].scale,
                                lightmap->compression_vectors[5].scale, 0.0f);
                        c_rasterizer::get_device()->SetPixelShaderConstantF(211, scale, 1);
                        render_method_submit_vector(
                            scale, lightmap->compression_vectors[6].scale, lightmap->compression_vectors[7].scale,
                                lightmap->compression_vectors[8].scale, 0.0f);
                        c_rasterizer::get_device()->SetPixelShaderConstantF(212, scale, 1);
                    }
                    else
                        enabled = 0;
                    c_rasterizer::get_device()->SetPixelShaderConstantB(10, &enabled, 1);
                }
            }
        }
        break;
    case _render_method_extern_texture_dominant_light_intensity_map:
        if (c_render_method_data::m_lightmap_bsp_index != -1)
        {
            s_scenario_lightmap_bsp_data *lightmap = g_render_structure_globals.lightmap_bsp_data[c_render_method_data::m_lightmap_bsp_index];
            if (lightmap && lightmap->dominant_light_intensity_bitmap_group_reference.index != -1)
            {
                const bitmap_group *bitmap = (const bitmap_group *)tag_get(0, lightmap->dominant_light_intensity_bitmap_group_reference.index);
                if (bitmap->bitmaps.count > 0 && render_method_submit_set_texture(sampler, lightmap->dominant_light_intensity_bitmap_group_reference.index, 0))
                {
                    c_rasterizer::set_sampler_address_mode(sampler, c_rasterizer::_sampler_address_wrap,
                c_rasterizer::_sampler_address_wrap, c_rasterizer::_sampler_address_wrap);
                    render_method_submit_filter(sampler, c_rasterizer::_sampler_filter_lightprobe_texture_array);
                }
            }
        }
        break;
    case _render_method_extern_texture_cook_torrance_cc0236:
    case _render_method_extern_texture_cook_torrance_dd0236:
    case _render_method_extern_texture_cook_torrance_c78d78:
        render_method_submit_set_default_texture(device, memory_entry, index, sampler);
        break;
    case _render_method_extern_active_camo_distortion_texture:
        render_method_submit_set_texture(sampler, render_method_submit_globals()->m_active_camo_distort_texture.index, 0);
        break;
    case _render_method_extern_scene_ldr_texture:
        {
            c_rasterizer::set_aliased_surface_as_texture(sampler, c_rasterizer::_surface_accum_LDR);
            c_rasterizer::set_sampler_address_mode(sampler, c_rasterizer::_sampler_address_clamp,
                c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
            render_method_submit_filter(sampler, c_rasterizer::_sampler_filter_bilinear);
            float dimensions[4];
            c_render_surface *render_surface = g_rasterizer_surface_groups[c_rasterizer::_surface_accum_LDR].get_specialized_surface(c_rasterizer::_surface_accum_LDR);
            dimensions[0] = (float)render_surface->description.m_texture_width;
            dimensions[1] = (float)g_rasterizer_surface_groups[c_rasterizer::_surface_accum_LDR].get_specialized_surface(c_rasterizer::_surface_accum_LDR)->description.m_texture_height;
            c_rasterizer::get_device()->SetPixelShaderConstantF(14, dimensions, 1);
        }
        break;
    case _render_method_extern_scene_hdr_texture:
        {
            c_rasterizer::set_aliased_surface_as_texture(sampler, c_rasterizer::_surface_accum_HDR);
            c_rasterizer::set_sampler_address_mode(sampler, c_rasterizer::_sampler_address_clamp,
                c_rasterizer::_sampler_address_clamp, c_rasterizer::_sampler_address_clamp);
            render_method_submit_filter(sampler, c_rasterizer::_sampler_filter_bilinear);
            float dimensions[4];
            c_render_surface *render_surface = g_rasterizer_surface_groups[c_rasterizer::_surface_accum_HDR].get_specialized_surface(c_rasterizer::_surface_accum_HDR);
            dimensions[0] = (float)render_surface->description.m_texture_width;
            dimensions[1] = (float)g_rasterizer_surface_groups[c_rasterizer::_surface_accum_HDR].get_specialized_surface(c_rasterizer::_surface_accum_HDR)->description.m_texture_height;
            c_rasterizer::get_device()->SetPixelShaderConstantF(14, dimensions, 1);
        }
        break;
    }
}
// @address 0x75a278 c_rasterizer::g_trilinear_threshold
static __forceinline void render_method_submit_set_address_mode(D3DDevice *device, long sampler, c_rasterizer::e_sampler_address_mode u,
    c_rasterizer::e_sampler_address_mode v, c_rasterizer::e_sampler_address_mode w)
{
    device->SetSamplerState(sampler, D3DSAMP_ADDRESSU, k_d3d_texture_address_modes[u]);
    device->SetSamplerState(sampler, D3DSAMP_ADDRESSV, k_d3d_texture_address_modes[v]);
    device->SetSamplerState(sampler, D3DSAMP_ADDRESSW, k_d3d_texture_address_modes[w]);
}
static __forceinline long render_method_submit_allocate_constant()
{
    if (g_command_buffer_cache.m_constant_count < 4096)
        return g_command_buffer_cache.m_constant_count++;
    return -1;
}
static __forceinline long render_method_submit_get_frame(const s_render_method_postprocess_texture *texture)
{
    if (texture->bitmap_index > 0)
        return texture->bitmap_index;
    return 0;
}
// @address 0x46e9b0 render_method_submit_set_staged_constants
extern "C" unsigned char render_method_submit_set_staged_constants(c_command_buffer_cache *memory, s_command_buffer_cache_entry *request,
    const c_render_method *render_method,
    const s_render_method_postprocess_definition *postprocess, const rasterizer_implicit_geometry_template *definition,
    // match: 0x46e9b0: pointer __restrict qualifier prevents alias reload
    const unsigned __int64 *__restrict vertex_mask, const unsigned __int64 *__restrict pixel_mask,
    const long *texture_mask, long entry_point)
{
    bool result = true;
    const auto &plan = render_method_submit_get_binding_plan(definition, postprocess->m_template.index, entry_point);
    const s_render_method_postprocess_texture *textures = (const s_render_method_postprocess_texture *)postprocess->m_textures.address;
    const real_vector4d *values = (const real_vector4d *)postprocess->m_real_constants.address;
    for (const auto &route : plan.ranges[_binding_extern_sampler])
    {
        if (route.extern_type == _extern_volatile_per_shader)
        {
            s_command_buffer_resource_snapshot *memory_entry = g_command_buffer_cache.new_resource_snapshot(request);
            if (memory_entry != 0)
            {
                submit_extern_texture(g_command_buffer_device, memory_entry, route.source_index, route.destination_index);
                long sampler = route.destination_index;
                if (c_rasterizer::g_trilinear_threshold <= 3)
                    g_command_buffer_device->m_Constants.TextureFetch[sampler].TriClamp = c_rasterizer::g_trilinear_threshold;
            }
            else
                result = false;
        }
    }
    for (const auto &route : plan.ranges[_binding_texture])
    {
        long sampler = route.destination_index;
        const s_render_method_postprocess_texture *texture = &textures[route.source_index];
        // The recorded-state mask tests the serialized sampler before remapping it.
        if (((1 << sampler) & *texture_mask) == 0)
        {
            sampler += route.bitmap_flags;
            render_method_submit_set_address_mode(g_command_buffer_device, sampler, (c_rasterizer::e_sampler_address_mode)(texture->address_mode & 0xf),
                (c_rasterizer::e_sampler_address_mode)(texture->address_mode >> 4), (c_rasterizer::e_sampler_address_mode)(texture->address_mode & 0xf));
            unsigned long filter = texture->filter_mode;
            if (filter <= c_rasterizer::_sampler_filter_lightprobe_texture_array)
                rasterizer_device_set_sampler_filter_modes(g_command_buffer_device, sampler, filter, filter);
            if (set_extern_texture(g_command_buffer_device, sampler, texture->extern_texture_mode) == 0)
            {
                if (texture->bitmap_reference.index != -1)
                {
                    const bitmap_group *bitmap =
                        (const bitmap_group *)global_tag_instances[DATUM_INDEX_TO_ABSOLUTE_INDEX(texture->bitmap_reference.index)].definition;
                    long frame = MIN(render_method_submit_get_frame(texture), bitmap->bitmaps.count - 1);
                    s_command_buffer_resource_snapshot *memory_entry = g_command_buffer_cache.new_resource_snapshot(request);
                    if (memory_entry != 0)
                        render_method_submit_set_bitmap_texture(g_command_buffer_device, memory_entry, sampler, texture->bitmap_reference.index, frame);
                    else
                        result = false;
                }
                else
                {
                    if (texture->extern_texture_mode != _render_method_extern_none)
                    {
                        long globals_index = global_game_globals->rasterizer_globals_ref.index;
                        const c_rasterizer_globals *globals;
                        if (globals_index != -1)
                            globals = TAG_GET('rasg', const c_rasterizer_globals, globals_index);
                        else
                            globals = 0;
                        const s_rasterizer_default_texture *default_texture = (const s_rasterizer_default_texture *)globals->m_default_textures_refs.address;
                        c_rasterizer_texture_ref texture_ref;
                        texture_ref.clear();
                        const bitmap_data *bitmap_entry;
                        s_command_buffer_resource_snapshot *memory_entry = g_command_buffer_cache.new_resource_snapshot(request);
                        if (memory_entry != 0)
                        {
                            ::bitmap_group_get_xenon_hardware_format(default_texture->bitmap.index, 0, &texture_ref,
                                &bitmap_entry, (__int64 *)memory_entry);
                            render_method_submit_set_device_texture(g_command_buffer_device, sampler, texture_ref);
                        }
                        else
                            result = false;
                    }
                }
            }
            if (c_rasterizer::g_trilinear_threshold <= 3)
                g_command_buffer_device->m_Constants.TextureFetch[sampler].TriClamp = c_rasterizer::g_trilinear_threshold;
        }
    }
#ifdef HALO3_64BIT
    typedef char rasterizer_submit_entry_flags_offset_64[(offsetof(s_cached_command_buffer, flags) == 16) ? 1 : -1];
    if ((((const s_cached_command_buffer *)request)->flags & 0x3800000u) == 0)
#else
    if (request->state == 0)
#endif
    {
        for (const auto &route : plan.ranges[_binding_pixel_constant])
        {
            long register_index = route.destination_index;
            if (((1ui64 << ((unsigned __int64)register_index >> 2)) & pixel_mask[0]) != 0)
            {
                if (((1ui64 << (register_index % 64)) & pixel_mask[(register_index / 64) + 1]) == 0)
                {
                    long stage = render_method_submit_allocate_constant();
                    if (stage != -1)
                    {
#ifdef HALO3_64BIT
                        {
                            s_cached_command_buffer *cached_request = (s_cached_command_buffer *)request;
                            cached_request->flags = (cached_request->flags & ~0xffu) | ((cached_request->flags + 1u) & 0xffu);
                        }
#else
                        request->constant_count++;
#endif
                        memcpy(g_command_buffer_cache.constant_data[stage], &values[route.source_index], sizeof(values[route.source_index]));
                        g_command_buffer_cache.constant_keys[stage] = route.destination_index + 0x100;
                    }
                    else
                        result = false;
                }
            }
            else
            {
                g_command_buffer_device->SetPixelShaderConstantF(route.destination_index, values[route.source_index].n, 1);
            }
        }
        for (const auto &route : plan.ranges[_binding_vertex_constant])
        {
            long register_index = route.destination_index;
            if (((1ui64 << ((unsigned __int64)register_index >> 2)) & vertex_mask[0]) != 0)
            {
                if (((1ui64 << (register_index % 64)) & vertex_mask[(register_index / 64) + 1]) == 0)
                {
                    long stage = render_method_submit_allocate_constant();
                    if (stage != -1)
                    {
#ifdef HALO3_64BIT
                        {
                            s_cached_command_buffer *cached_request = (s_cached_command_buffer *)request;
                            cached_request->flags = (cached_request->flags & ~0xffu) | ((cached_request->flags + 1u) & 0xffu);
                        }
#else
                        request->constant_count++;
#endif
                        memcpy(g_command_buffer_cache.constant_data[stage], &values[route.source_index], sizeof(values[route.source_index]));
                        g_command_buffer_cache.constant_keys[stage] = route.destination_index;
                    }
                    else
                        result = false;
                }
            }
            else
            {
                g_command_buffer_device->SetVertexShaderConstantF(route.destination_index, values[route.source_index].n, 1);
            }
        }
    }
    else
    {
        for (const auto &route : plan.ranges[_binding_pixel_constant])
        {
            long register_index = route.destination_index;
            if (((1ui64 << ((unsigned __int64)register_index >> 2)) & pixel_mask[0]) == 0)
                g_command_buffer_device->SetPixelShaderConstantF(route.destination_index, values[route.source_index].n, 1);
        }
        for (const auto &route : plan.ranges[_binding_vertex_constant])
        {
            long register_index = route.destination_index;
            if (((1ui64 << ((unsigned __int64)register_index >> 2)) & vertex_mask[0]) == 0)
                g_command_buffer_device->SetVertexShaderConstantF(route.destination_index, values[route.source_index].n, 1);
        }
    }
    return result;
}
static __forceinline real_rgb_color render_method_submit_player_color(long index)
{
    real_rgb_color color;
    return *player_profile_get_rgb_color(&color, index);
}
static __forceinline real_vector3d *render_method_submit_cross(const real_vector3d *a, const real_vector3d *b, real_vector3d *result)
{
    float k = a->i * b->j - a->j * b->i;
    float i = a->j * b->k - a->k * b->j;
    float j = a->k * b->i - a->i * b->k;
    result->i = i;
    result->j = j;
    result->k = k;
    return result;
}
// match: 0x464e20: __restrict on value keeps the later bsp_index lbz after these stores
static __forceinline void render_method_submit_constant(float *__restrict value, float x, float y, float z, float w)
{
    value[0] = x;
    value[1] = y;
    value[2] = z;
    value[3] = w;
}
static __forceinline const real_vector4d *render_method_submit_light_direction()
{
    return &c_lighting_interface::m_dominant_light_dir;
}
static __forceinline const real_rgb_color *render_method_submit_light_intensity()
{
    return &c_lighting_interface::m_dominant_light_intensity;
}
static __forceinline void render_method_submit_color(real_vector4d *value, real_rgb_color color, float alpha)
{
    *(real_rgb_color *)value = color;
    value->w = alpha;
}
// @address 0x464e20 get_extern_constant
extern "C" void get_extern_constant(long extern_index, real_vector4d *constant)
{
    switch (extern_index)
    {
    case _render_method_extern_object_emblem_color_background:
    case _render_method_extern_object_emblem_color_primary:
    case _render_method_extern_object_emblem_color_secondary:
        {
            long color_index;
            float alpha;
            if (tls_game_globals()->options.game_mode == _game_mode_ui_shell)
            {
                switch (extern_index)
                {
                case _render_method_extern_object_emblem_color_background:
                    color_index = g_user_interface_emblem_info.background_color_index;
                    alpha = (g_user_interface_emblem_info.emblem_info_flags & FLAG(_emblem_info_flag_alternate_foreground_channel_off)) ? 0.0f : 1.0f;
                    break;
                case _render_method_extern_object_emblem_color_primary:
                    color_index = g_user_interface_emblem_info.primary_color_index;
                    alpha = (g_user_interface_emblem_info.emblem_info_flags & FLAG(_emblem_info_flag_flip_foreground)) ? 1.0f : 0.0f;
                    break;
                default:
                    color_index = g_user_interface_emblem_info.secondary_color_index;
                    alpha = (g_user_interface_emblem_info.emblem_info_flags & FLAG(_emblem_info_flag_flip_background)) ? 1.0f : 0.0f;
                    break;
                }
            }
            else
            {
                long color_function, alpha_function;
                switch (extern_index)
                {
                case _render_method_extern_object_emblem_color_background: color_function = 636; alpha_function = 631; break;
                case _render_method_extern_object_emblem_color_primary: color_function = 634; alpha_function = 632; break;
                default: color_function = 635; alpha_function = 633; break;
                }
                color_index = (long)c_render_method_data::m_context_interface(
                    c_render_method_data::m_context, color_function, -1);
                alpha = c_render_method_data::m_context_interface(c_render_method_data::m_context, alpha_function, -1);
            }
            render_method_submit_color(constant, render_method_submit_player_color(color_index), alpha);
        }
        break;
    case _render_method_extern_object_change_color_primary:
    case _render_method_extern_object_change_color_secondary:
    case _render_method_extern_object_change_color_tertiary:
    case _render_method_extern_object_change_color_quaternary:
        {
            unsigned long color = c_render_method_data::m_change_colors[extern_index - 15];
            constant->w = 1.0f;
            constant->i = (float)((color >> 16) & 255) * 0.003921569f;
            constant->j = (float)((color >> 8) & 255) * 0.003921569f;
            constant->k = (float)(color & 255) * 0.003921569f;
        }
        break;
    case _render_method_extern_light_dir_0:
    case _render_method_extern_light_dir_1:
    case _render_method_extern_light_dir_2:
    case _render_method_extern_light_dir_3:
        {
            const real_vector4d *direction = render_method_submit_light_direction();
            render_method_submit_constant(constant->n, direction->i, direction->j, direction->k, direction->w);
        }
        break;
    case _render_method_extern_light_color_0:
    case _render_method_extern_light_color_1:
    case _render_method_extern_light_color_2:
    case _render_method_extern_light_color_3:
        {
            const real_rgb_color *intensity = render_method_submit_light_intensity();
            render_method_submit_constant(constant->n, intensity->red, intensity->green, intensity->blue, 1.0f);
        }
        break;
    case _render_method_extern_flat_envmap_matrix_x:
        {
            render_method_submit_constant(constant->n, 1.0f, 0.0f, 0.0f, 0.0f);
            s_frame_texture_camera camera;
            if (frame_texture_get_source(_dynamic_render_target_type_texture_camera, &camera, 0))
            {
                real_vector3d right;
                render_method_submit_cross(&camera.forward, &camera.up, &right);
                render_method_submit_constant(constant->n, right.i, right.j, right.k, 0.0f);
            }
        }
        break;
    case _render_method_extern_flat_envmap_matrix_y:
        {
            render_method_submit_constant(constant->n, 0.0f, 0.0f, 1.0f, 0.0f);
            s_frame_texture_camera camera;
            if (frame_texture_get_source(_dynamic_render_target_type_texture_camera, &camera, 0))
                render_method_submit_constant(constant->n, -camera.up.n[0], -camera.up.n[1], -camera.up.n[2], 0.0f);
        }
        break;
    case _render_method_extern_flat_envmap_matrix_z:
        {
            render_method_submit_constant(constant->n, 0.0f, 1.0f, 0.0f, 0.0f);
            s_frame_texture_camera camera;
            if (frame_texture_get_source(_dynamic_render_target_type_texture_camera, &camera, 0))
                render_method_submit_constant(constant->n, -camera.forward.n[0], -camera.forward.n[1], -camera.forward.n[2], 0.0f);
        }
        break;
    case _render_method_extern_debug_tint:
        render_method_submit_constant(constant->n, 1.0f, 1.0f, 1.0f, 0.0f);
        if (cluster_reference_valid(&c_render_method_data::m_lightmap_cluster_reference))
            render_method_submit_constant(constant->n, g_render_method_submit_cluster_color.rgb.red, g_render_method_submit_cluster_color.rgb.green,
                g_render_method_submit_cluster_color.rgb.blue, g_render_method_submit_cluster_color.alpha);
        break;
    case _render_method_extern_screen_constants:
        {
        constant->i = 1.0f / (float)c_rasterizer::render_globals.k_render_resolution_x;
        constant->j = 1.0f / (float)c_rasterizer::render_globals.k_render_resolution_y;
        float field_of_view = c_player_view::get_global_player_view()->get_rasterizer_camera()->vertical_field_of_view;
        constant->k = (float)c_rasterizer::render_globals.k_render_resolution_y / ((float)tan(field_of_view * 0.5f) * 2.0f);
        constant->w = 0.0f;
        }
        break;
    case _render_method_extern_water_memory_export_address:
        *constant = g_shader_constant_water_memexport_addr;
        break;
    case _render_method_extern_tree_animation_timer:
        {
            if (g_render_method_submit_loop_phase_tick != tls_game_time_globals()->time)
            {
                g_render_method_submit_loop_phase_tick = tls_game_time_globals()->time;
                float phase = tls_game_time_globals()->tick_length * (float)g_render_method_submit_loop_phase_tick * 0.6f;
                g_render_method_submit_loop_phase = phase - (float)floor(phase);
            }
            constant->i = g_render_method_submit_loop_phase;
        }
        break;
    default:
        constant->w = 1.0f;
        constant->k = 1.0f;
        constant->j = 1.0f;
        constant->i = 1.0f;
        break;
    }
}
// @address 0x46e7d8 ?record_render_method@c_command_buffer_cache@@QAAEPAUs_cached_command_buffer@@PBVc_render_method@@JJJ@Z
unsigned char c_command_buffer_cache::record_render_method(s_cached_command_buffer *request, const c_render_method *render_method, long vertex_type, long transfer_type,
    long entry_point)
{
    unsigned long e0[4];
    int d0[8];
    bool result = false;
    const s_render_method_postprocess_definition *postprocess = (const s_render_method_postprocess_definition *)render_method->m_postprocess_definition.address;
    long tag_index = postprocess->m_template.index;
    if (tag_index != -1)
    {
        const rasterizer_implicit_geometry_template *definition = (const rasterizer_implicit_geometry_template *)tag_get(0, tag_index);
        if ((definition->entry_point_mask & (1u << entry_point)) != 0)
        {
            D3DVertexDeclaration *vertex_declaration = rasterizer_get_vertex_declaration(
                (e_vertex_type)vertex_type, (e_transfer_vector_vertex_types)transfer_type, (e_entry_point)entry_point);
            const auto &shader_plan = render_method_submit_get_shader_plan(render_method, definition,
                (e_vertex_type)vertex_type, (e_transfer_vector_vertex_types)transfer_type, (e_entry_point)entry_point, false);
            const auto *vertex_shader = shader_plan.vertex_shader;
            const auto *pixel_shader = shader_plan.pixel_shader;
            if (vertex_shader != 0)
            {
                if (pixel_shader != 0)
                {
                    D3D::CVertexShader *d3d_vertex_shader = D3D::Promote(vertex_shader->get_d3d_shader());
                    D3DPixelShader *d3d_pixel_shader = pixel_shader->get_d3d_shader();
                    render_method_submit_build_declaration(vertex_type, transfer_type, entry_point, (s_render_method_submit_declaration *)d0);
                    if ((d3d_vertex_shader->UCodeMagicAndFlags & 0x40) == 0)
                    {
                        unsigned long fence = d3d_vertex_shader->Fence;
                        if (fence != 0)
                        {
                            D3DDevice_BlockOnFence(fence);
                            d3d_vertex_shader->Fence = 0;
                        }
                        D3DVertexShader_Bind(d3d_vertex_shader, 0, vertex_declaration, (const DWORD *)d0, d3d_pixel_shader);
                    }
                    D3DDevice_SetVertexDeclaration(g_command_buffer_device, 0);
                    D3DDevice_SetVertexShader(g_command_buffer_device, d3d_vertex_shader);
                    D3DDevice_SetPixelShader(g_command_buffer_device, d3d_pixel_shader);
                    if (g_command_buffer_cache.transparent == 1)
                        rasterizer_set_alpha_blend_mode(g_command_buffer_device, postprocess->m_blend_mode);
                    unsigned __int64 pixel_mask[5] = {0};
                    unsigned __int64 vertex_mask[5] = {0};
                    e0[0] = 0;
                    render_method_submit_compute_constant_masks(&g_command_buffer_cache, request, render_method, entry_point,
                        pixel_mask, vertex_mask, (unsigned long *)e0);
                    if (render_method_submit_set_staged_constants(&g_command_buffer_cache,
                            (s_command_buffer_cache_entry *)request, render_method,
                            (const s_render_method_postprocess_definition *)postprocess, (const rasterizer_implicit_geometry_template *)definition,
                            vertex_mask, pixel_mask, (const long *)e0, entry_point) != 0)
                        result = true;
                }
            }
        }
    }
    return result;
}
// @address 0x46f248 ?record@c_command_buffer_cache@@QAAEPAUs_cached_command_buffer@@PBVc_render_method@@JPBUs_render_geometry@@PBUs_mesh@@PBUs_part@@J@Z
unsigned char c_command_buffer_cache::record(s_cached_command_buffer *cached,
    const c_render_method *render_method, long tag_index, const s_render_geometry *geometry,
    const s_mesh *part, const s_part *range, long mode)
{
    struct s_render_method_submit_sizes
    {
        int physical;
        int runtime;
        long index_type;
    } sizes;
    bool drawn = false;
    bool success = false;
    bool transparent = tag_index != -1 &&
        ((const c_render_method *)tag_get(0, tag_index))
            ->get_postprocess_definition()->m_blend_mode != c_rasterizer::_alpha_blend_opaque;
    D3DTAGCOLLECTION *state;
    if (transparent)
    {
        g_command_buffer_cache.transparent = 1;
        state = &g_command_buffer_cache.transparent_state;
    }
    else
    {
        g_command_buffer_cache.transparent = 0;
        state = &g_command_buffer_cache.opaque_state;
    }
    D3DDevice_BeginCommandBuffer(g_command_buffer_device, (D3DCommandBuffer *)g_command_buffer_cache.m_command_buffer,
        g_command_buffer_cache.m_command_buffer_flags, state,
        &g_command_buffer_cache.state_a, g_command_buffer_cache.m_tile_rects, g_command_buffer_cache.m_tile_count);
    g_command_buffer_cache.submit_count++;
    g_command_buffer_cache.command_buffer_build_count++;
    g_command_buffer_cache.m_recorded_snapshot_count = 0;
    if (g_command_buffer_cache.record_streams((s_command_buffer_cache_entry *)cached, geometry, part, &sizes.index_type))
    {
        long kind = part->transfer_vector_vertex_type;
        long entry_point;
        if (mode == _entry_point_static_lighting_prt_quadratic)
        {
            if (part->flags & FLAG(_mesh_has_vertex_color_bit))
                entry_point = _entry_point_vertex_color_lighting;
            else if (!g_command_buffer_cache.alternate_entry_point)
                entry_point = k_mesh_part_type_entry_points[kind];
            else
                entry_point = _entry_point_static_lighting_sh;
        }
        else
            entry_point = mode;
        if (g_command_buffer_cache.record_render_method(cached, render_method, part->vertex_type, kind, entry_point))
        {
            long index_type = sizes.index_type;
            g_command_buffer_device->m_Pending.m_Mask[2] &= ~(1ui64 << 17);
            long count = index_type == 5 ? (long)range->index_count - 2 : (long)range->index_count / 3;
            D3DPRIMITIVETYPE primitive = g_primitive_types[index_type];
            D3DDevice_DrawIndexedVertices(g_command_buffer_device, primitive, 0, range->index_start,
                D3DVERTEXCOUNT(primitive, count));
            drawn = true;
        }
    }
    D3DDevice_EndCommandBuffer(g_command_buffer_device);
    if (drawn)
    {
        D3DCommandBuffer_GetClone((D3DCommandBuffer *)g_command_buffer_cache.m_command_buffer, 0, 0, (DWORD *)&sizes.runtime, 0, (DWORD *)&sizes.physical);
        bool allocated = true;
        DWORD physical_buffer_address;
        if ((cached->flags & 0x3800000) == 0)
        {
            allocated = false;
            if (g_command_buffer_cache.runtime_offset + sizes.runtime <= 0xc0000 &&
                g_command_buffer_cache.physical_offset + sizes.physical <= 0x1c0000)
            {
                cached->buffer = (D3DCommandBuffer *)((char *)g_command_buffer_cache.m_runtime_buffer + g_command_buffer_cache.runtime_offset);
                physical_buffer_address = address_from_pointer(
                    static_cast<char *>(g_command_buffer_cache.m_physical_buffer) + g_command_buffer_cache.physical_offset);
                g_command_buffer_cache.runtime_offset = ((sizes.runtime + 15) & ~15) + g_command_buffer_cache.runtime_offset;
                g_command_buffer_cache.physical_offset = ((sizes.physical + 31) & ~31) + g_command_buffer_cache.physical_offset;
                allocated = true;
            }
            else
                physical_buffer_address = sizes.index_type;
        }
        else
            physical_buffer_address = cached->buffer->Identifier;
        if (allocated)
        {
            D3DCommandBuffer_GetClone((D3DCommandBuffer *)g_command_buffer_cache.m_command_buffer, 0, cached->buffer, (DWORD *)&sizes.runtime,
                pointer_from_address(physical_buffer_address), (DWORD *)&sizes.physical);
            success = true;
            cached->flags = (cached->flags & 0xfc7fffff) | 0x01000000;
            cached->buffer->Identifier = physical_buffer_address;
        }
    }
    if (!success)
    {
        cached->flags = (cached->flags & 0xfc7fffff) | 0x00800000;
        g_command_buffer_cache.command_buffer_clone_failure_count++;
    }
    return success;
}
// @address 0x75a160 ?k_default_render_method_submit_cache@@3Us_render_method_submit_cache@@A
s_render_method_submit_cache k_default_render_method_submit_cache = { true, NULL, 22, 18 };
// @address 0x11526c0 ?g_render_method_submit_cache@@3Us_render_method_submit_cache@@A
s_render_method_submit_cache g_render_method_submit_cache = k_default_render_method_submit_cache;
