// blamlibxbox/geometry_sampling.obj: from the records 0x15d3a0 0x15dd78 0x15df78 0x15e930 0x15eb80 0x15ebe8 0x15ed20 0x15eda8 0x15efc8 0x15f128 0x15f6e8 0x15f930 0x161f78 0x161ff0 0x1761e8 0x2b7b28 0x2b7ba8 0x2b7c90 0x2b7ec0 0x2b8310 0x2b8ba8
#include "geometry/geometry_definitions.h"
#include "objects/object_render_state_tls.h"
#include "math/matrix_math_types.h"
#include "game/game_globals.h"
#include "geometry/compression_info_types.h"
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "objects/object_datum.h"
#include "game/map_variant.h"
#include "cseries/cseries.h"
#if !defined(_XBOX) || defined(__clang__)
#include "cseries/pointer_utilities.h"
#endif
#include <xtl.h>
#include <xboxmath.h>
#include <ppcintrinsics.h>
#include <vectorintrinsics.h>
#include "math/real_math.h"
#include "math/projection_math.h"
#include "cache/restricted_memory_regions_inline.h"
#include "geometry/geometry_sampling.h"
#include "geometry/geometry_sampling_types.h"
#include "structures/structure_bsp_tag.h"
#include "structures/structure_instanced_geometry.h"
#include "geometry/render_geometry_mesh_types.h"
#include "game/materials_definitions.h"
#include "physics/havok_runtime_pool_types.h"
#include "scenario/scenario_lightmap_types.h"
#include "bitmaps/bitmap_data.h"
#include "bitmaps/bitmap_group_definitions.h"
#include "scenario/scenario_structure_bsp_reference.h"
#include "game/game_engine_scoring_globals.h"
#include "math/spherical_harmonics.h"
#include "render/render_objects_static_lighting.h"
#include "scenario/scenario_geometry.h"
#include "math/matrix_math.h"
#include "render/render_structure.h"
#include "scenario/scenario.h"
#include "game/materials.h"
#include "physics/collision_types.h"
#include "rasterizer/rasterizer_index_buffer.h"
#include "cache/tag_resource_cache_thread_lock.h"
#include "geometry/geometry_block_types.h"
#include "cache/cache_files.h"
#include "rasterizer/rasterizer_vertex_buffer.h"
#include "rasterizer/rasterizer_geometry.h"
#include "rasterizer/rasterizer_main_globals.h"
#include "render_methods/render_method.h"
#include "memory/tls_globals.h"
#include "physics/collision_test_vector.h"
#include "camera/camera_fx_settings.h"
#include "bitmaps/bitmap_group.h"
#include "cache/cache_file_tag_resource_runtime_interface.h"
#include "memory/tls_data_arrays.h"
#include "multithreading/thread_tls.h"
#include "render/render_structure_globals_types.h"
#include "scenario/scenario_tag.h"
#include "memory/data_types.h"
#include "memory/datum_index.h"
#include "render_methods/render_method_definitions.h"
#include "rasterizer/rasterizer_geometry_types.h"
#include "geometry/render_geometry_parts.h"
#include "scenario/scenario_lightmap_lighting_types.h"
#include "structures/structure_instanced_geometry_definition.h"
#include "geometry/geometry_material_types.h"
#include "render/render_visibility_cached_state_types.h"
#include "rasterizer/rasterizer_gpu_address.h"
#include "objects/object_definitions.h"
#include "models/model_types.h"
#include "models/render_model_definitions.h"
#include "effects/decal_types.h"
#include "math/real_constant_pool.h"
#include <math.h>
#include "geometry/geometry_sampling_dependencies.h"
#include "objects/object_header_access.h"
#include "memory/data.h"

struct rasterizer_vertex_rigid {
    unsigned short position[4];
    unsigned short texcoord[2];
    unsigned long normal;
    unsigned long tangent;
    unsigned long binormal;
};
struct s_uncompressed_triangle {
    real_point3d position[3];
    real_point2d texcoord[3];
    real_vector3d normal[3];
    long indices[3];
};
struct s_geometry_sampling_probe {
    real_point3d position;
    float coefficients[3][36];
    real_vector3d dominant_direction;
    real_vector3d direction;
    real_vector3d key_color;
    real_vector3d fill_color;
    float radius;
    bool valid;
};
struct s_geometry_sampling_lightmap_texcoord { unsigned short u, v; };
struct s_geometry_sampling_byte_color { unsigned char alpha, red, green, blue; };
struct s_geometry_sampling_model_probe { real_point3d position; float coefficients[81]; };
struct s_volume_sample { real_point3d sample_position; float radiance_transfer_matrix[81]; };

// @flags /TP /O2
// @address 0x16ebf0 ?render_geometry_get_vertex_buffer@@YAPAVc_rasterizer_vertex_buffer@@PBUs_render_geometry@@J@Z


struct s_sampling_surface { unsigned short first_structure_surface_to_triangle_mapping_index, structure_surface_to_triangle_mapping_count; };
struct s_sampling_surface_reference { unsigned short triangle, cluster; };
enum e_sampling_instance_lightmap_policy {
    _instanced_geometry_lightmapping_policy_per_pixel_separate_bitmap = 0,
    _instanced_geometry_lightmapping_policy_per_vertex,
    _instanced_geometry_lightmapping_policy_single_probe,
    _instanced_geometry_lightmapping_policy_per_pixel_shared_bitmap,
};


struct render_structure_globals;
struct s_collision_bsp_cache;
namespace {
inline structure_bsp *geometry_sampling_bsp_get(long index) {
    long tag = ((scenario_structure_bsp_reference *)global_scenario->structure_bsp_references.address)[index].structure_bsp.index;
    return (structure_bsp *)tag_get('sbsp', tag);
}
inline const scenario_structure_bsp_reference *geometry_sampling_bsp_reference_get(long index) {
    return &((scenario_structure_bsp_reference *)global_scenario->structure_bsp_references.address)[index];
}
inline structure_bsp *geometry_sampling_bsp_reference_get_bsp(const scenario_structure_bsp_reference *reference) {
    return (structure_bsp *)tag_get('sbsp', reference->structure_bsp.index);
}
inline const s_render_geometry *geometry_sampling_geometry_get(long index) {
    return g_render_structure_globals.render_geometry[index];
}
inline const s_scenario_lightmap_bsp_data *geometry_sampling_lightmap_bsp_get(long index) {
    return g_render_structure_globals.lightmap_bsp_data[index];
}
inline structure_instanced_geometry_definition *geometry_sampling_definitions_get(long index) {
    return (structure_instanced_geometry_definition *)g_collision_bsp_cache.users[get_current_thread_index()].entries[index].data;
}
}

// @address 0x16e9a0 ?find_render_method_index_from_collision@c_geometry_sampler@@CAJJJJ@Z
long c_geometry_sampler::find_render_method_index_from_collision(long bsp_index, long instance_index, long surface_index)
{
    long result = -1;
    if (instance_index != -1)
    {
        structure_bsp *bsp = geometry_sampling_bsp_get(bsp_index);
        const s_render_geometry *geometry = geometry_sampling_geometry_get(bsp_index);
        structure_instanced_geometry_instance *instance = &((structure_instanced_geometry_instance *)bsp->instanced_geometry_instances.address)[instance_index];
        structure_instanced_geometry_definition *definition = &geometry_sampling_definitions_get(bsp_index)[instance->definition_block_index];
        if (definition->structure_surfaces.count > 0)
        {
            s_sampling_surface *surface = TAG_BLOCK_GET_ELEMENT(&definition->structure_surfaces, surface_index, s_sampling_surface);
            for (long i = 0; result == -1 && i < surface->structure_surface_to_triangle_mapping_count; ++i)
            {
                s_sampling_surface_reference *reference = TAG_BLOCK_GET_ELEMENT(&definition->structure_surface_to_triangle_mappings,
                    surface->first_structure_surface_to_triangle_mapping_index + i, s_sampling_surface_reference);
                const s_mesh *mesh = &((s_mesh *)geometry->meshes.address)[(unsigned short)definition->mesh_index];
                for (long j = 0; result == -1 && j < mesh->parts.count; ++j)
                {
                    const s_part *part = &((const s_part *)mesh->parts.address)[j];
                    if (reference->triangle >= part->index_start && reference->triangle < part->index_start + part->index_count)
                        result = part->render_method_index;
                }
            }
        }
    }
    else
    {
        structure_bsp *bsp = geometry_sampling_bsp_get(bsp_index);
        if (bsp->structure_surfaces.count > 0)
        {
            s_sampling_surface *surface = TAG_BLOCK_GET_ELEMENT(&bsp->structure_surfaces, surface_index, s_sampling_surface);
            for (long i = 0; result == -1 && i < surface->structure_surface_to_triangle_mapping_count; ++i)
            {
                s_sampling_surface_reference *reference = TAG_BLOCK_GET_ELEMENT(&bsp->structure_surface_to_triangle_mappings,
                    surface->first_structure_surface_to_triangle_mapping_index + i, s_sampling_surface_reference);
                structure_cluster *cluster = &((structure_cluster *)bsp->clusters.address)[reference->cluster];
                const s_render_geometry *geometry = geometry_sampling_geometry_get(bsp_index);
                const s_mesh *mesh = &((s_mesh *)geometry->meshes.address)[cluster->mesh_index];
                for (long j = 0; result == -1 && j < mesh->parts.count; ++j)
                {
                    const s_part *part = &((const s_part *)mesh->parts.address)[j];
                    if (reference->triangle >= part->index_start && reference->triangle < part->index_start + part->index_count)
                        result = part->render_method_index;
                }
            }
        }
    }
    return result;
}

c_rasterizer_vertex_buffer *render_geometry_get_vertex_buffer(const s_render_geometry *render_geometry, long vertex_buffer_index)
{
    long resource_index = render_geometry->api_resource_handle;
    c_tag_resource_thread_access *base = &g_resource_runtime_manager.m_live_object->m_threaded_tag_resource_cache;
    const c_tag_resource_cache_file_access_cache *cache = base->m_per_thread_access_cache[get_current_thread_index()];
    const s_geometry_block *block = static_cast<const s_geometry_block *>(cache->m_cached_resources[datum_index_to_absolute_index(resource_index)]);
    return block->vertex_entries[vertex_buffer_index].vertex_buffer;
}



// @address 0x16ec58 ?read_lock@c_rasterizer_vertex_buffer_factory_interface@@SAPBXPAVc_rasterizer_vertex_buffer@@_N@Z
const void *c_rasterizer_vertex_buffer_factory_interface::read_lock(c_rasterizer_vertex_buffer *buffer, bool manually_flush)
{
    const void *result = 0;
    if (g_rasterizer_device && buffer->get_vertex_count() > 0) {
        D3DVertexBuffer *d3d_buffer = buffer->get_d3d_buffer();
        if (restricted_region_locked_for_current_thread(2))
            result = D3DVertexBuffer_Lock(d3d_buffer, 0, buffer->get_vertex_count() * buffer->get_vertex_stride(), 17);
        else
            result = rasterizer_gpu_cpu_to_cached_readonly(
                d3d_buffer->Format.dword[0] & ~3UL);
    }
    return result;
}


extern "C" {
// XDK `XMLoadDHenN3` (`_VMX128_INTRINSICS_`) statics, spelled with the header's own integer initializers (`xmconvert.inl`).
// @address 0xf40 k_dhenn3_unpack_scale
const unsigned int k_dhenn3_unpack_scale[4] = { 0x3B004020, 0x3A802008, 0x3A802008, 0 };
// @address 0xf50 k_dhenn3_unpack_shift
const unsigned int k_dhenn3_unpack_shift[4] =
    { ((32 - 10) << 16) | (32 - 10), ((32 - 11) << 16) | (32 - 21), ((32 - 11) << 16) | (32 - 32), 0 };
}
namespace {
static __forceinline __vector4 geometry_sampling_load_DHenN3(const XMDHENN3 *source)
{
    __vector4 unpacked;
    __vector4 shift_r;
    unpacked = __lvlx(source, 0);
    shift_r = __vspltisw(-16);
    unpacked = __vspltw(unpacked, 0);
    shift_r = __vsrw(__lvx(&k_dhenn3_unpack_shift, 0), shift_r);
    unpacked = __vslw(unpacked, __lvx(&k_dhenn3_unpack_shift, 0));
    unpacked = __vsraw(unpacked, shift_r);
    unpacked = __vcfsx(unpacked, 0);
    unpacked = __vmulfp(unpacked, __lvx(&k_dhenn3_unpack_scale, 0));
    return unpacked;
}
static __forceinline void geometry_sampling_uncompress_DHenN3_to_real_vector3d_normalized(unsigned long compressed, real_vector3d *normal)
{
    XMFLOAT4A unpacked;
    XMDHENN3 packed;
    packed.v = compressed;
    XMStoreFloat4A(&unpacked, geometry_sampling_load_DHenN3(&packed));
    normal->i = unpacked.x;
    normal->j = unpacked.y;
    normal->k = unpacked.z;
}
static __forceinline float geometry_sampling_uncompress_word_to_real_normalized(unsigned short value)
{
    return (float)value / 65535.0f;
}
static __forceinline void geometry_sampling_uncompress_rigid_point3d(const s_compression_info *compression, const real_point3d *point, real_point3d *out)
{
    real_point3d delta;
    delta.x = compression->x.upper - compression->x.lower;
    delta.y = compression->y.upper - compression->y.lower;
    delta.z = compression->z.upper - compression->z.lower;
    out->x = compression->x.lower + delta.x * point->x;
    out->y = compression->y.lower + delta.y * point->y;
    out->z = compression->z.lower + delta.z * point->z;
}
static __forceinline void geometry_sampling_uncompress_rigid_texcoord2d(const s_compression_info *compression, const real_point2d *point, real_point2d *out)
{
    real_point2d delta;
    delta.x = compression->u.upper - compression->u.lower;
    delta.y = compression->v.upper - compression->v.lower;
    out->x = compression->u.lower + delta.x * point->x;
    out->y = compression->v.lower + delta.y * point->y;
}
}
// @address 0x16ee18 ?extract_rigid_vertex_data@@YAXPBUrasterizer_vertex_rigid@@PBUs_compression_info@@JJPAUs_uncompressed_triangle@@@Z
inline void extract_rigid_vertex_data(const rasterizer_vertex_rigid *vertices, const s_compression_info *compression_info, long vertex_index,
    long triangle_point_index, s_uncompressed_triangle *out_triangle)
{
    const rasterizer_vertex_rigid *vertex = &vertices[vertex_index];
    real_point3d position;
    real_point2d texcoord;
    position.x = geometry_sampling_uncompress_word_to_real_normalized(vertex->position[0]);
    position.y = geometry_sampling_uncompress_word_to_real_normalized(vertex->position[1]);
    position.z = geometry_sampling_uncompress_word_to_real_normalized(vertex->position[2]);
    texcoord.x = geometry_sampling_uncompress_word_to_real_normalized(vertex->texcoord[0]);
    texcoord.y = geometry_sampling_uncompress_word_to_real_normalized(vertex->texcoord[1]);
    if (compression_info)
    {
        geometry_sampling_uncompress_rigid_point3d(compression_info, &position, &out_triangle->position[triangle_point_index]);
        geometry_sampling_uncompress_rigid_texcoord2d(compression_info, &texcoord, &out_triangle->texcoord[triangle_point_index]);
    }
    else
    {
        out_triangle->position[triangle_point_index] = position;
        out_triangle->texcoord[triangle_point_index] = texcoord;
    }
    out_triangle->indices[triangle_point_index] = vertex_index;
    geometry_sampling_uncompress_DHenN3_to_real_vector3d_normalized(vertex->normal, &out_triangle->normal[triangle_point_index]);
    __lwsync();
    __dcbf(0, vertex);
    __dcbf(sizeof(rasterizer_vertex_rigid), vertex);
}

// @address 0x16ed90 ?get_instance_triangle@@YAXPBXPBUs_compression_info@@JPBGJPAUs_uncompressed_triangle@@@Z
void get_instance_triangle(const void *vertex_data, const s_compression_info *compression_info, long last_index, const unsigned short *indices, long,
    s_uncompressed_triangle *triangle)
{
    unsigned short vertex0 = indices[last_index - 2];
    unsigned short vertex1 = indices[last_index - 1];
    unsigned short vertex2 = indices[last_index];
    extract_rigid_vertex_data((const rasterizer_vertex_rigid *)vertex_data, compression_info, vertex0, 0, triangle);
    extract_rigid_vertex_data((const rasterizer_vertex_rigid *)vertex_data, compression_info, vertex1, 1, triangle);
    extract_rigid_vertex_data((const rasterizer_vertex_rigid *)vertex_data, compression_info, vertex2, 2, triangle);
    __lwsync();
    __dcbf(0, &indices[last_index - 2]);
    __dcbf(0, &indices[last_index]);
}

// @address 0x171fe8 ?find_dominant_light_direction@@YAXPBM00PATreal_vector3d@@@Z
void find_dominant_light_direction(const float *key_light, const float *fill_light, const float *ambient_light, real_vector3d *dominant_light_dir)
{
    dominant_light_dir->i = -(0.212656f * key_light[3] + 0.715158f * fill_light[3] + 0.0721856f * ambient_light[3]);
    dominant_light_dir->j = -(0.212656f * key_light[1] + 0.715158f * fill_light[1] + 0.0721856f * ambient_light[1]);
    dominant_light_dir->k = 0.212656f * key_light[2] + 0.715158f * fill_light[2] + 0.0721856f * ambient_light[2];
    normalize3d(dominant_light_dir);
}


// @address 0x172060
void reconstruct_quadratic_lightprobe_from_linear_and_intensity(
    float *sh_red, float *sh_green, float *sh_blue, const real_rgb_color *dominant_light_intensity, real_vector3d *dominant_light_dir, float *contrast)
{
    float coefficients[9];
    float scaled[9];
    find_dominant_light_direction(sh_red, sh_green, sh_blue, dominant_light_dir);
    sh_eval_direction(coefficients, 3, dominant_light_dir);
    sh_scale(scaled, 3, coefficients, dominant_light_intensity->red);
    sh_red[4] = scaled[4];
    sh_red[5] = scaled[5];
    sh_red[6] = scaled[6];
    sh_red[7] = scaled[7];
    sh_red[8] = scaled[8];
    sh_scale(scaled, 3, coefficients, dominant_light_intensity->green);
    sh_green[4] = scaled[4];
    sh_green[5] = scaled[5];
    sh_green[6] = scaled[6];
    sh_green[7] = scaled[7];
    sh_green[8] = scaled[8];
    sh_scale(scaled, 3, coefficients, dominant_light_intensity->blue);
    sh_blue[4] = scaled[4];
    sh_blue[5] = scaled[5];
    sh_blue[6] = scaled[6];
    sh_blue[7] = scaled[7];
    sh_blue[8] = scaled[8];
    float residual = 0.0f;
    float denominator = 0.0f;
    for (long i = 0; i < 9; ++i)
    {
        float difference = dominant_light_intensity->green * coefficients[i] - sh_green[i];
        residual += difference * difference;
        denominator += sh_green[i] * sh_green[i] * 2.0f;
    }
    if (denominator > 0.0001f)
    {
        float t = 1.0f - residual / denominator;
        *contrast = t * t * t * t * 10.0f;
    }
    else
        *contrast = 10.0f;
}

// @address 0x186260 ?calculate_dominant_light_from_lightprobe@@YAXPBM00PATreal_vector3d@@PATreal_rgb_color@@PAM@Z
void calculate_dominant_light_from_lightprobe(const float *probe_r, const float *probe_g, const float *probe_b,
    real_vector3d *dir, real_rgb_color *intensity, float *contrast)
{
    float coefficients[9];
    find_dominant_light_direction(probe_r, probe_g, probe_b, dir);
    sh_eval_direction(coefficients, 3, dir);
    float key = *probe_r * coefficients[0];
    float fill = *probe_g * coefficients[0];
    float ambient = *probe_b * coefficients[0];
    float total = coefficients[0] * coefficients[0];
    for (long i = 1; i < 9; ++i)
    {
        key += coefficients[i] * probe_r[i];
        fill += coefficients[i] * probe_g[i];
        ambient += coefficients[i] * probe_b[i];
        total += coefficients[i] * coefficients[i];
    }
    if (key <= 0.0f)
        key = 0.0f;
    if (fill <= 0.0f)
        fill = 0.0f;
    if (ambient <= 0.0f)
        ambient = 0.0f;
    if (total <= 0.0001f)
        total = 0.0001f;
    total = 1.0f / total;
    intensity->red = total * key;
    intensity->green = total * fill;
    intensity->blue = total * ambient;
    float residual = 0.0f;
    float denominator = 0.0f;
    for (long i = 0; i < 9; ++i)
    {
        float difference = intensity->green * coefficients[i] - probe_g[i];
        residual += difference * difference;
        denominator += 2.0f * (probe_g[i] * probe_g[i]);
    }
    if (denominator > 0.0001f)
    {
        float t = 1.0f - residual / denominator;
        *contrast = t * t * t * t * 10.0f;
    }
    else
        *contrast = 10.0f;
}


typedef char geometry_sampling_volume_samples_offset[(offsetof(render_model_definition, volume_samples) == 0x1b4) ? 1 : -1];

// @address 0x2cd468 ?object_has_lighting_samples@@YA_NJ@Z
inline bool object_has_lighting_samples(long object_index)
{
    bool result = false;
    object_datum *object = (object_datum *)object_get(object_index);
    _object_definition *object_definition = (_object_definition *)tag_get('obje', object->definition_index);
    if (object_definition->model.index != -1)
    {
        s_model_definition *model_definition = (s_model_definition *)tag_get('hlmt', object_definition->model.index);
        if (model_definition->render_model_index != -1)
        {
            render_model_definition *render_model =
                (render_model_definition *)tag_get('mode', model_definition->render_model_index);
            if (render_model->volume_samples.count > 0)
                result = true;
        }
    }
    return result;
}

// @address 0x2cd4e8 ?extract_world_vertex_data@@YAXPBUrasterizer_vertex_world@@JJPAUs_uncompressed_triangle@@@Z
inline void extract_world_vertex_data(const rasterizer_vertex_world *vertices, long vertex_index, long triangle_point_index, s_uncompressed_triangle *out_triangle)
{
    const rasterizer_vertex_world *vertex = &vertices[vertex_index];
    out_triangle->indices[triangle_point_index] = vertex_index;
    out_triangle->position[triangle_point_index] = vertex->position;
    geometry_sampling_uncompress_DHenN3_to_real_vector3d_normalized(vertex->normal, &out_triangle->normal[triangle_point_index]);
    out_triangle->texcoord[triangle_point_index] = vertex->texcoord;
    __lwsync();
    __dcbf(0, vertex);
    __dcbf(32, vertex);
}

// @address 0x16f9a0 ?get_structure_triangle@@YAXPBXJPBGJPAUs_uncompressed_triangle@@@Z
void get_structure_triangle(const void *vertex_data, long last_index, const unsigned short *indices, long, s_uncompressed_triangle *triangle)
{
    const unsigned short *vertex1 = &indices[last_index];
    const unsigned short *vertex0 = &indices[last_index - 2];
    unsigned short previous = vertex1[-1];
    unsigned short current = vertex1[0];
    extract_world_vertex_data((const rasterizer_vertex_world *)vertex_data, vertex0[0], 0, triangle);
    extract_world_vertex_data((const rasterizer_vertex_world *)vertex_data, previous, 1, triangle);
    extract_world_vertex_data((const rasterizer_vertex_world *)vertex_data, current, 2, triangle);
    __lwsync();
    __dcbf(0, vertex0);
    __dcbf(0, vertex1);
}



// @address 0x2cd5d0 ?geometry_sampling_point_in_triangle3d@@YAMPBTreal_point3d@@000PAM1@Z
float geometry_sampling_point_in_triangle3d(
    const real_point3d *point, const real_point3d *vertex0, const real_point3d *vertex1, const real_point3d *vertex2, float *u, float *v)
{
    real_vector3d point_vector;
    vector_from_points3d(vertex0, point, &point_vector);
    real_vector3d edge1;
    vector_from_points3d(vertex0, vertex1, &edge1);
    real_vector3d edge2;
    vector_from_points3d(vertex0, vertex2, &edge2);
    real_vector3d normal;
    cross_product3d(&edge1, &edge2, &normal);
    short projection = projection_from_vector3d(&normal);
    bool sign = projection_sign_from_vector3d(&normal, projection);
    real_vector2d projected_edge1;
    project_vector3d(&edge1, projection, sign, &projected_edge1);
    real_vector2d projected_point;
    project_vector3d(&point_vector, projection, sign, &projected_point);
    float cross_point = cross_product2d(&projected_edge1, &projected_point);
    float result = cross_point;
    if (cross_point > -0.0001f)
    {
        real_vector2d projected_edge2;
        project_vector3d(&edge2, projection, sign, &projected_edge2);
        float cross_edge2 = cross_product2d(&projected_point, &projected_edge2);
        result = result > cross_edge2 ? cross_edge2 : result;
        if (cross_edge2 > -0.0001f)
        {
            float cross_area = cross_product2d(&projected_edge1, &projected_edge2);
            result = result > cross_area - (cross_point + cross_edge2) ? cross_area - (cross_point + cross_edge2) : result;
            if ((cross_area < -0.0001f || cross_area > 0.0001f) && cross_point + cross_edge2 <= cross_area + 0.0001f)
            {
                float inverse_area = 1.0f / cross_area;
                *u = cross_edge2 * inverse_area;
                *v = cross_point * inverse_area;
            }
            else
            {
                *u = 0.0f;
                *v = 0.0f;
            }
        }
        else
        {
            *u = 0.0f;
            *v = 0.0f;
        }
    }
    else
    {
        *u = 0.0f;
        *v = 0.0f;
    }
    return result;
}


static __forceinline s_geometry_sampling_probe *geometry_sampling_copy_vector3d(const real_vector3d *source, s_geometry_sampling_probe *result)
{
    result->direction = *source;
    return result;
}
// @address 0x16f038 geometry_sampler_sample_one_air_probe
extern "C" long geometry_sampler_sample_one_air_probe(const real_point3d *sample_point, long air_probe_index, s_geometry_sampling_probe *lighting_sample)
{
    long status = 1;
    if (global_scenario->new_lightmaps.index != -1)
    {
        const s_scenario_lightmap *lightmap = (const s_scenario_lightmap *)tag_get('sLdT', global_scenario->new_lightmaps.index);
        if (air_probe_index < lightmap->airprobes.count && air_probe_index >= 0)
        {
            lighting_sample->dominant_direction.i = 0.0f;
            lighting_sample->dominant_direction.j = 0.0f;
            lighting_sample->dominant_direction.k = 0.0f;
            geometry_sampling_copy_vector3d(&k_real_math_identity_matrix_storage.up, lighting_sample);
            lighting_sample->valid = true;
            lighting_sample->position = *sample_point;
            lighting_sample->radius = 10.0f;
            const s_scenario_lightmap_airprobe *probes = (const s_scenario_lightmap_airprobe *)lightmap->airprobes.address;
            const s_scenario_lightmap_airprobe *probe = &probes[air_probe_index];
            lighting_sample->key_color.i = half_to_real(probe->probe.dominant_light_direction[0]);
            lighting_sample->key_color.j = half_to_real(probe->probe.dominant_light_direction[1]);
            lighting_sample->key_color.k = half_to_real(probe->probe.dominant_light_direction[2]);
            lighting_sample->fill_color.i = half_to_real(probe->probe.dominant_light_intensity[0]);
            lighting_sample->fill_color.j = half_to_real(probe->probe.dominant_light_intensity[1]);
            lighting_sample->fill_color.k = half_to_real(probe->probe.dominant_light_intensity[2]);
            for (long i = 0; i < 9; ++i)
            {
                lighting_sample->coefficients[0][i] = half_to_real(probe->probe.channel_coefficients[0][i]);
                lighting_sample->coefficients[1][i] = half_to_real(probe->probe.channel_coefficients[1][i]);
                lighting_sample->coefficients[2][i] = half_to_real(probe->probe.channel_coefficients[2][i]);
            }
            status = 0;
        }
    }
    return status;
}


static __forceinline float geometry_sampling_integer_power(float base, unsigned long exponent)
{
    float result = 1.0f;
    while (true)
    {
        if ((exponent & 1) != 0u) result *= base;
        exponent >>= 1;
        if (exponent == 0u) break;
        base *= base;
    }
    return result;
}
// @address 0x16f758 pixel32_RGBE_to_real_rgb_color
extern "C" real_vector3d *pixel32_RGBE_to_real_rgb_color(unsigned long packed, real_vector3d *result, long)
{
    float range = geometry_sampling_integer_power(2.0f, 2);
    float exponent_range = 127.0f / range;
    float scale = 1.0f;
    struct { float alpha; real_vector3d rgb; } color;
    color.alpha = (float)(signed char)(packed >> 24) * (1.0f / 127.0f);
    color.rgb.i = (float)(signed char)(packed >> 16) * (1.0f / 127.0f);
    color.rgb.j = (float)(signed char)(packed >> 8) * (1.0f / 127.0f);
    color.rgb.k = (float)(signed char)packed * (1.0f / 127.0f);
    scale = (float)pow(2.0, (double)(exponent_range * color.alpha));
    color.rgb.i = scale * color.rgb.i;
    color.rgb.j = scale * color.rgb.j;
    color.rgb.k = scale * color.rgb.k;
    *result = color.rgb;
    return result;
}


static __forceinline real_argb_color geometry_sampling_bitmap_pixel(long group, long bitmap, const real_point2d *point, long layer)
{
    real_argb_color result;
    return *bitmap_group_2d_get_real_pixel(&result, group, bitmap, point, layer, 0, true);
}

static inline real_argb_color geometry_sampling_decode_lightprobe(
    const real_argb_color *first, const real_argb_color *second, const real_rgb_color *first_scale, const real_rgb_color *second_scale)
{
    real_argb_color result;
    float scale = first_scale->red * first->alpha * second->alpha;
    result.red = first->red + second->red - 0.5f;
    result.green = first->green + second->green - 0.5f;
    result.blue = first->blue + second->blue - 0.5f;
    result.red = (result.red * 2.0f - 1.0f) * scale;
    result.green = (result.green * 2.0f - 1.0f) * scale;
    result.blue = (result.blue * 2.0f - 1.0f) * scale;
    return result;
}

// @address 0x2cd800 sample_lightprobe_textures
extern "C" void sample_lightprobe_textures(long structure_bsp_index, const s_scenario_lightmap_bsp_data *bsp_lightmap_data,
    const s_scenario_lightmap_entity_data *entity_data, const real_point2d *point, float *sh_red, float *sh_green, float *sh_blue,
    real_vector3d *dominant_light_dir, real_rgb_color *dominant_light_intensity, float *contrast)
{
    long linear_sh_index = bsp_lightmap_data->lightprobe_textures_bitmap_group_reference.index;
    long dominant_intensity_index = bsp_lightmap_data->dominant_light_intensity_bitmap_group_reference.index;
    if (entity_data->lightprobe_texture_array_index != -1 && linear_sh_index != -1 && dominant_intensity_index != -1)
    {
        memset(sh_red, 0, sizeof(float) * 36);
        memset(sh_green, 0, sizeof(float) * 36);
        memset(sh_blue, 0, sizeof(float) * 36);
        const bitmap_group *linear_sh_group =
            (const bitmap_group *)tag_get('bitm', linear_sh_index);
        const bitmap_group *dominant_intensity_group =
            (const bitmap_group *)tag_get('bitm', dominant_intensity_index);
        long bitmap_index = entity_data->lightprobe_texture_array_index;
        const bitmap_data *linear_bitmap = &((bitmap_data *)linear_sh_group->bitmaps.address)[bitmap_index];
        const bitmap_data *dominant_bitmap = &((bitmap_data *)dominant_intensity_group->bitmaps.address)[bitmap_index];
        const unsigned long linear_coefficient_count = 4;
        const unsigned long dominant_coefficient_count = 1;
        const unsigned long packed_linear_depth = 8;
        const unsigned long packed_dominant_depth = 2;
        if (linear_bitmap->depth == packed_linear_depth)
        {
            for (unsigned long i = 0; i < linear_coefficient_count; ++i)
            {
                real_argb_color first = geometry_sampling_bitmap_pixel(linear_sh_index, bitmap_index, point, i * 2);
                real_argb_color decoded;
                real_argb_color second = geometry_sampling_bitmap_pixel(linear_sh_index, bitmap_index, point, i * 2 + 1);
                decoded = geometry_sampling_decode_lightprobe(&first, &second, &bsp_lightmap_data->compression_vectors[i].packed_coefficient_scale[0],
                    &bsp_lightmap_data->compression_vectors[i].packed_coefficient_scale[1]);
                sh_red[i] = decoded.red;
                sh_green[i] = decoded.green;
                sh_blue[i] = decoded.blue;
            }
        }
        else if (linear_bitmap->depth == linear_coefficient_count)
        {
            for (long i = 0; i < linear_bitmap->depth; ++i)
            {
                real_argb_color sample = geometry_sampling_bitmap_pixel(linear_sh_index, bitmap_index, point, i);
                sh_red[i] = sample.alpha;
                sh_green[i] = sample.blue;
                sh_blue[i] = sample.green;
            }
        }
        real_rgb_color *dominant_color;
        if (dominant_bitmap->depth == packed_dominant_depth)
        {
            real_argb_color decoded;
            real_argb_color first = geometry_sampling_bitmap_pixel(dominant_intensity_index, bitmap_index, point, 0);
            real_argb_color second = geometry_sampling_bitmap_pixel(dominant_intensity_index, bitmap_index, point, 1);
            decoded = geometry_sampling_decode_lightprobe(&first, &second, &bsp_lightmap_data->compression_vectors[4].packed_coefficient_scale[0],
                &bsp_lightmap_data->compression_vectors[4].packed_coefficient_scale[1]);
            // match: 0x2cd800: reading color here keeps the packed branch's load at 0x2b81ec and the other branch's load at 0x2b8264.
            real_rgb_color *const volatile &color_argument = dominant_light_intensity;
            dominant_color = color_argument;
            dominant_color->red = decoded.red;
            dominant_color->green = decoded.green;
            dominant_color->blue = decoded.blue;
        }
        else
        {
            dominant_color = dominant_light_intensity;
            if (dominant_bitmap->depth == dominant_coefficient_count)
            {
                real_argb_color sample = geometry_sampling_bitmap_pixel(dominant_intensity_index, bitmap_index, point, 0);
                dominant_color->red = sample.alpha;
                dominant_color->green = sample.blue;
                dominant_color->blue = sample.green;
            }
        }
        find_dominant_light_direction(sh_red, sh_green, sh_blue, dominant_light_dir);
        reconstruct_quadratic_lightprobe_from_linear_and_intensity(sh_red, sh_green, sh_blue, dominant_color, dominant_light_dir, contrast);
    }
}

struct s_scenario_lightmap_entity_data;
static __forceinline bool geometry_sampling_query_real_constant(
    const s_render_method_postprocess_definition *definition, long property, real_vector4d *constant)
{
    bool result = false;
    long index = definition->m_runtime_queryable_properties[property];
    if (index != -1)
    {
        *constant = definition->m_real_constants[index];
        result = true;
    }
    return result;
}
static __forceinline float geometry_sampling_uncompress_lightmap_word(unsigned short value)
{
    // match: 0x16f198: emits rldicl zero-extension instead of clrlwi; without it the texcoord offset loads (140h/148h) and fr30/fr31 swap in the caller.
    return (float)_rotl(value, 0) / 65535.0f;
}
static __forceinline float shade_scalar(float v0, float v1, float v2, float u, float v)
{
    return v0 + v * (v2 - v0) + u * (v1 - v0);
}
static __forceinline unsigned long geometry_sampling_swizzle_rgbe(unsigned long value)
{
    s_geometry_sampling_byte_color color;
    color.alpha = (unsigned char)(value >> 24);
    color.red = (unsigned char)(value >> 16);
    color.green = (unsigned char)(value >> 8);
    color.blue = (unsigned char)value;
    return (color.alpha << 24) | (color.blue << 16) | (color.green << 8) | color.red;
}
static __forceinline const unsigned long *geometry_sampling_vertex_lightprobe_get(const void *vertex_lightprobes, long vertex_index, long count)
{
    return (const unsigned long *)vertex_lightprobes + vertex_index * count;
}
static __forceinline void real_rgb_lightprobe_from_half(const half_rgb_lightprobe_with_dominant_light *probe, real_rgb_lightprobe *result)
{
    for (long i = 0; i < 27; i++)
        result->single_sh_lightprobe[i] = half_to_real(probe->coefficients[i]);
}
// @address 0x16f198 geometry_sampler_geometry_test_triangle
extern "C" void geometry_sampler_geometry_test_triangle(const real_point3d *collision_point, const s_uncompressed_triangle *triangle, float bs, float bt,
    long triangle_index,
    const void *lightmap_uv_data, const void *per_vertex_lightprobes, long, unsigned long per_vertex_stride, long lightmap_probe_index,
    const real_matrix4x3 *, s_geometry_test_result &test_result, long, const s_scenario_lightmap_bsp_data *bsp_lightmap_data)
{
    test_result.m_lightmap_uv.x = 0.0f;
    test_result.m_lightmap_uv.y = 0.0f;
    test_result.m_triangle_index = triangle_index;
    if (lightmap_uv_data)
    {
        const s_geometry_sampling_lightmap_texcoord *texcoords = (const s_geometry_sampling_lightmap_texcoord *)lightmap_uv_data;
        test_result.m_triangle_lightmap_uvs[0].x = geometry_sampling_uncompress_lightmap_word(texcoords[triangle->indices[0]].u);
        test_result.m_triangle_lightmap_uvs[0].y = geometry_sampling_uncompress_lightmap_word(texcoords[triangle->indices[0]].v);
        test_result.m_triangle_lightmap_uvs[1].x = geometry_sampling_uncompress_lightmap_word(texcoords[triangle->indices[1]].u);
        test_result.m_triangle_lightmap_uvs[1].y = geometry_sampling_uncompress_lightmap_word(texcoords[triangle->indices[1]].v);
        test_result.m_triangle_lightmap_uvs[2].x = geometry_sampling_uncompress_lightmap_word(texcoords[triangle->indices[2]].u);
        test_result.m_triangle_lightmap_uvs[2].y = geometry_sampling_uncompress_lightmap_word(texcoords[triangle->indices[2]].v);
        __lwsync();
        __dcbf(0, lightmap_uv_data);
        // match: 0x16f198: zero-bit rotate preserves 32-bit GPR value
        const unsigned long &texcoord_size = _rotl(_rotl(_rotl(_rotl(sizeof(s_geometry_sampling_lightmap_texcoord), 0), 0), 0), 0);
        __dcbf(texcoord_size, lightmap_uv_data);
        test_result.m_lightmap_uv.x = shade_scalar(test_result.m_triangle_lightmap_uvs[0].x, test_result.m_triangle_lightmap_uvs[1].x,
            test_result.m_triangle_lightmap_uvs[2].x, bs, bt);
        test_result.m_lightmap_uv.y = shade_scalar(test_result.m_triangle_lightmap_uvs[0].y, test_result.m_triangle_lightmap_uvs[1].y,
            test_result.m_triangle_lightmap_uvs[2].y, bs, bt);
    }
    test_result.m_surface_point.x = shade_scalar(triangle->position[0].x, triangle->position[1].x, triangle->position[2].x, bs, bt);
    test_result.m_surface_point.y = shade_scalar(triangle->position[0].y, triangle->position[1].y, triangle->position[2].y, bs, bt);
    test_result.m_surface_point.z = shade_scalar(triangle->position[0].z, triangle->position[1].z, triangle->position[2].z, bs, bt);
    test_result.m_surface_uv.x = shade_scalar(triangle->texcoord[0].x, triangle->texcoord[1].x, triangle->texcoord[2].x, bs, bt);
    test_result.m_surface_uv.y = shade_scalar(triangle->texcoord[0].y, triangle->texcoord[1].y, triangle->texcoord[2].y, bs, bt);
    test_result.m_surface_normal.i = shade_scalar(triangle->normal[0].i, triangle->normal[1].i, triangle->normal[2].i, bs, bt);
    test_result.m_surface_normal.j = shade_scalar(triangle->normal[0].j, triangle->normal[1].j, triangle->normal[2].j, bs, bt);
    test_result.m_surface_normal.k = shade_scalar(triangle->normal[0].k, triangle->normal[1].k, triangle->normal[2].k, bs, bt);
    if (per_vertex_lightprobes)
    {
        long count = per_vertex_stride / sizeof(unsigned long);
        const unsigned long *vertex_data[3];
        vertex_data[0] = geometry_sampling_vertex_lightprobe_get(per_vertex_lightprobes, triangle->indices[0], count);
        vertex_data[1] = geometry_sampling_vertex_lightprobe_get(per_vertex_lightprobes, triangle->indices[1], count);
        vertex_data[2] = geometry_sampling_vertex_lightprobe_get(per_vertex_lightprobes, triangle->indices[2], count);
        __lwsync();
        __dcbf(0, geometry_sampling_vertex_lightprobe_get(per_vertex_lightprobes, triangle->indices[0], count));
        __dcbf(0, geometry_sampling_vertex_lightprobe_get(per_vertex_lightprobes, triangle->indices[1], count));
        __dcbf(0, geometry_sampling_vertex_lightprobe_get(per_vertex_lightprobes, triangle->indices[2], count));
        real_vector3d unpacked[3][5];
        for (long vertex = 0; vertex < 3; vertex++)
        {
            const unsigned long *data = vertex_data[vertex];
            for (long i = 0; i < count; i++)
                pixel32_RGBE_to_real_rgb_color(geometry_sampling_swizzle_rgbe(data[i]), &unpacked[vertex][i], 1);
        }
        test_result.dominant_light_direction.k = shade_scalar(unpacked[0][0].k, unpacked[1][0].k, unpacked[2][0].k, bs, bt);
        test_result.dominant_light_direction.j = shade_scalar(unpacked[0][0].j, unpacked[1][0].j, unpacked[2][0].j, bs, bt);
        test_result.dominant_light_direction.i = shade_scalar(unpacked[0][0].i, unpacked[1][0].i, unpacked[2][0].i, bs, bt);
        long i = 0;
        do
        {
            test_result.m_interpolated_per_vertex_lightprobe[2][i] = shade_scalar(unpacked[0][i + 1].k, unpacked[1][i + 1].k, unpacked[2][i + 1].k, bs, bt);
            test_result.m_interpolated_per_vertex_lightprobe[1][i] = shade_scalar(unpacked[0][i + 1].j, unpacked[1][i + 1].j, unpacked[2][i + 1].j, bs, bt);
            test_result.m_interpolated_per_vertex_lightprobe[0][i] = shade_scalar(unpacked[0][i + 1].i, unpacked[1][i + 1].i, unpacked[2][i + 1].i, bs, bt);
        } while (++i < 4);
    }
    if (bsp_lightmap_data && lightmap_probe_index != -1)
        real_rgb_lightprobe_from_half(&((const half_rgb_lightprobe_with_dominant_light *)bsp_lightmap_data->single_probes.address)[lightmap_probe_index],
            &test_result.m_single_sh_lightprobe);
    test_result.m_triangle_vertices[0] = triangle->position[0];
    test_result.m_triangle_vertices[1] = triangle->position[1];
    test_result.m_triangle_vertices[2] = triangle->position[2];
    test_result.m_triangle_uvs[0] = triangle->texcoord[0];
    test_result.m_triangle_uvs[1] = triangle->texcoord[1];
    test_result.m_triangle_uvs[2] = triangle->texcoord[2];
    test_result.m_s = bs;
    test_result.m_t = bt;
}

// @address 0x2cdc50 ?sample_diffuse_textures@@YAXPBUs_geometry_test_result@@PATreal_vector3d@@@Z
void sample_diffuse_textures(const s_geometry_test_result *geometry, real_vector3d *diffuse)
{
    const structure_bsp *bsp = (const structure_bsp *)geometry_sampling_bsp_get(geometry->m_structure_bsp_index);
    long render_method_index = ((geometry_material *)bsp->materials.address)[geometry->m_render_method_index].render_method.index;
    if (render_method_index != -1)
    {
        const c_render_method *method =
            (const c_render_method *)tag_get('rm  ', render_method_index);
        const s_render_method_postprocess_definition *definition = (const s_render_method_postprocess_definition *)method->m_postprocess_definition.address;
        real_argb_color weights;
        real_argb_color color;
        if (definition->sample_texture(s_render_method_postprocess_definition::_query_blend_map, geometry->m_surface_uv, 3, &weights))
        {
            float weight = weights.red;
            float blue = 0.0f;
            float green = 0.0f;
            float red = 0.0f;
            float total = 0.0f;
            if (weight > 0.0f)
            {
                if (definition->sample_texture(s_render_method_postprocess_definition::_query_albedo_base_map_0, geometry->m_surface_uv, 0, &color))
                {
                    total = weight;
                    red = color.red * weight;
                    green = color.green * weight;
                    blue = color.blue * weight;
                }
            }
            weight = weights.green;
            if (weight > 0.0f)
            {
                if (definition->sample_texture(s_render_method_postprocess_definition::_query_albedo_base_map_1,
                    geometry->m_surface_uv, 0, &color))
                {
                    total += weight;
                    red += weight * color.red;
                    green += weight * color.green;
                    blue += weight * color.blue;
                }
            }
            weight = weights.blue;
            if (weight > 0.0f)
            {
                if (definition->sample_texture(s_render_method_postprocess_definition::_query_albedo_base_map_2,
                    geometry->m_surface_uv, 0, &color))
                {
                    total += weight;
                    red += weight * color.red;
                    green += weight * color.green;
                    blue += weight * color.blue;
                }
            }
            weight = weights.alpha;
            if (weight > 0.0f)
            {
                if (definition->sample_texture(s_render_method_postprocess_definition::_query_albedo_base_map_3,
                    geometry->m_surface_uv, 0, &color))
                {
                    total += weight;
                    red += weight * color.red;
                    green += weight * color.green;
                    blue += weight * color.blue;
                }
            }
            total = total > 0.0001f ? total : 0.0001f;
            float inverse = 1.0f / total;
            diffuse->i = inverse * red;
            diffuse->j = inverse * green;
            diffuse->k = inverse * blue;
        }
        else
        {
            color.alpha = 1.0f;
            color.red = 1.0f;
            color.green = 1.0f;
            color.blue = 1.0f;
            definition->sample_texture(s_render_method_postprocess_definition::_query_albedo_base_map_0, geometry->m_surface_uv, 0, &color);
            real_vector4d constant;
            if (geometry_sampling_query_real_constant(definition, 4, &constant))
            {
                color.red *= constant.i;
                color.green *= constant.j;
                color.blue *= constant.k;
            }
            diffuse->i = color.red;
            diffuse->j = color.green;
            diffuse->k = color.blue;
        }
    }
}

static const float geometry_sampling_model_zero = 0.0f;
static const float geometry_sampling_model_one = 1.0f;


// @address 0x2ce4e8 get_volume_sample_at_location
extern "C" bool get_volume_sample_at_location(
    // match: 0x2ce4e8: pointer __restrict qualifier prevents alias reload
    const render_model_definition *render_model, const real_point3d *location, const void *, s_volume_sample *__restrict out_sample)
{
    bool sampled = false;
    if (render_model)
    {
        float minimum_weight = (float)exp(-5.0);
        memset(out_sample->radiance_transfer_matrix, 0, sizeof(out_sample->radiance_transfer_matrix));
        if (render_model->volume_samples.count > 0)
        {
            float inverse = geometry_sampling_model_one;
            float total = geometry_sampling_model_zero;
            for (long i = 0; i < render_model->volume_samples.count; ++i)
            {
                // match: 0x2ce4e8: value range assumption guides branch lowering
                __assume(i >= 0);
                const s_geometry_sampling_model_probe *probe =
                    TAG_BLOCK_GET_ELEMENT(&render_model->volume_samples, i, const s_geometry_sampling_model_probe);
                real_vector3d delta;
                vector_from_points3d(&probe->position, location, &delta);
                float distance = sqrtf((delta.k * delta.k + delta.i * delta.i) + delta.j * delta.j);
                float weight = (float)exp(static_cast<double>(distance * -5.0f));
                if (weight > minimum_weight)
                {
                    for (long j = 0; j < 81; ++j)
                        out_sample->radiance_transfer_matrix[j] += probe->coefficients[j] * weight;
                    total += weight;
                }
            }
            inverse /= total;
            for (long j = 0; j < 81; ++j)
                out_sample->radiance_transfer_matrix[j] *= inverse;
            sampled = true;
        }
    }
    return sampled;
}


namespace {
static __forceinline const object_render_state *geometry_sampling_cached_render_state_get(long index)
{
    return datum_get<object_render_state>(g_cached_object_render_states, index);
}
static __forceinline long mesh_get_vertex_buffer_index_safe(const s_mesh *mesh, long index)
{
    long result = 0;
    if (index >= 0 && index < 8 && (unsigned short)mesh->vertex_buffer_indices[index] != 0xffff)
        result = (unsigned short)mesh->vertex_buffer_indices[index];
    return result;
}
static __forceinline c_rasterizer_vertex_buffer *scenario_lightmap_bsp_get_runtime_vertex_buffer(
    const s_scenario_lightmap_bsp_data *lightmap_bsp, long vertex_buffer_index)
{
    return render_geometry_get_vertex_buffer(&lightmap_bsp->imported_geometry, vertex_buffer_index);
}
static __forceinline const unsigned short *geometry_sampling_index_buffer_read_lock(c_rasterizer_index_buffer *buffer)
{
    const void *result = 0;
    if (g_rasterizer_device)
    {
        if (restricted_region_locked_for_current_thread(2))
            result = D3DIndexBuffer_Lock(buffer->get_d3d_buffer(), 0, 0, 17);
        else
#if !defined(_XBOX) || defined(__clang__)
            result = pointer_from_address(buffer->get_d3d_buffer()->Address);
#else
            result = (const void *)(UINT_PTR)buffer->get_d3d_buffer()->Address;
#endif
    }
    return (const unsigned short *)result;
}
static __forceinline bool instance_has_lighting_samples(long structure_bsp_index, long instance_index)
{
    const s_scenario_lightmap_bsp_data *lightmap_bsp = geometry_sampling_lightmap_bsp_get(structure_bsp_index);
    bool result = false;
    if (lightmap_bsp)
    {
        const s_structure_lighting_cluster *reference =
            &((const s_structure_lighting_cluster *)lightmap_bsp->instances.address)[instance_index];
        if (reference->bucket_index != -1)
        {
            const s_lighting_cluster *bucket = &((const s_lighting_cluster *)lightmap_bsp->bsp_pervertex_blocks.address)[reference->bucket_index];
            if (bucket->vertex_buffer_index != -1 &&
                scenario_lightmap_bsp_get_runtime_vertex_buffer(lightmap_bsp, bucket->vertex_buffer_index)->get_d3d_buffer())
                result = true;
        }
        else if (reference->lightmap_index != -1)
            result = true;
        else if (reference->lightprobe_index != -1)
            result = true;
    }
    return result;
}
}

// @address 0x16dde8 ?geometry_test_vector@c_geometry_sampler@@SA?AW4e_geometry_test_vector_outcome@@ABTreal_point3d@@ABTreal_vector3d@@_NJ222AAUs_geometry_test_result@@@Z
e_geometry_test_vector_outcome c_geometry_sampler::geometry_test_vector(const real_point3d &ray_start, const real_vector3d &ray_dir, bool ignore_all_objects,
    long ignore_object_index, bool ignore_lightmap_samples, bool ignore_instanced_geometry, bool get_render_method_index, s_geometry_test_result &result)
{
    e_geometry_test_vector_outcome test_result = _geometry_test_vector_outcome_hit_nothing;
    result.m_has_per_vertex_lightprobe = false;
    result.m_has_per_pixel_lightmaps = false;
    result.m_has_single_lightprobe = false;
    s_collision_test_flags flags;
    flags.collision_flags = (FLAG(_collision_test_structure_bit) | FLAG(_collision_test_render_only_bsps_bit) | FLAG(_collision_test_front_facing_surfaces_bit) | FLAG(_collision_test_ignore_invisible_surfaces_bit));
    flags.object_flags = 0;
    s_collision_test_flags test_flags = flags;
    test_flags.collision_flags |= FLAG(_collision_test_instanced_geometry_bit);
    if (!ignore_all_objects)
    {
        s_collision_test_flags object_test_flags;
        object_test_flags.collision_flags = test_flags.collision_flags;
        object_test_flags.object_flags = test_flags.object_flags |
            (FLAG(_collision_test_objects_bit) | FLAG(_collision_test_objects_scenery_bit) | FLAG(_collision_test_objects_machines_bit) |
            FLAG(_collision_test_objects_giants_bit));
        test_flags = object_test_flags;
    }
    collision_result collision;
    real_point3d test_point = ray_start;
    real_vector3d test_vector = ray_dir;
    result.m_cluster_index = -1;
    result.m_instance_index = -1;
    result.m_object_index = -1;
    long second_ignore_object_index = -1;
    if (ignore_object_index != -1)
    {
        object_datum *object = (object_datum *)object_get(ignore_object_index);
        if ((unsigned short)object->map_variant_index != 0xffff)
        {
            s_variant_object_datum variant_object;
            game_engine_globals->runtime_map_variant.get_variant_object_datum(object->map_variant_index, &variant_object);
            if (variant_object.helper_object_index != -1)
                second_ignore_object_index = variant_object.helper_object_index;
        }
    }
    if (collision_test_vector(test_flags, false, &test_point, &test_vector, ignore_object_index, second_ignore_object_index, -1, &collision))
    {
        bool collision_valid = false;
        if (geometry_test_collision_result(collision.structure_bsp_index, collision.object_index, collision.instanced_geometry_instance_index,
            collision.surface_index, &collision.point, false, true, collision_valid, result))
            test_result = _geometry_test_vector_outcome_success;
        else if (collision.object_index != -1)
            test_result = _geometry_test_vector_outcome_hit_object_but_failed;
        else if (collision.structure_bsp_index != -1)
            test_result = collision.instanced_geometry_instance_index != -1 ? _geometry_test_vector_outcome_hit_instance_but_failed : _geometry_test_vector_outcome_hit_bsp_but_failed;
        else
            test_result = _geometry_test_vector_outcome_hit_nothing;
        result.m_collision_point = collision.point;
        result.m_global_material_type = collision.global_material_type;
    }
    return test_result;
}

// @address 0x16dfe8?geometry_test_collision_result@c_geometry_sampler@@SA_NJJJJPBTreal_point3d@@_N1AA_NAAUs_geometry_test_result@@@Z
bool c_geometry_sampler::geometry_test_collision_result(long structure_bsp_index, long collision_object_index, long collision_instanced_geometry_instance_index, long collision_surface_index,
    const real_point3d *collision_point, bool ignore_lightmap_samples, bool get_render_method_index, bool &early_out, s_geometry_test_result &test_result)
{
    bool success = false;
    if (collision_object_index != -1)
    {
        bool has_cached_lighting = false;
        long ultimate_parent_index = -1;
        long ultimate_parent_walker = collision_object_index;
        while (ultimate_parent_walker != -1)
        {
            ultimate_parent_index = ultimate_parent_walker;
            ultimate_parent_walker = ((object_datum *)object_get(ultimate_parent_walker))->parent_object_index;
        }
        long cached_render_state_index = object_get_cached_render_state(ultimate_parent_index);
        if (cached_render_state_index != -1 && geometry_sampling_cached_render_state_get(cached_render_state_index)->valid_lighting)
            has_cached_lighting = true;
        if (has_cached_lighting || object_has_lighting_samples(collision_object_index))
        {
            success = true;
            early_out = true;
            test_result.m_object_index = collision_object_index;
        }
    }
    else if (structure_bsp_index != -1)
    {
        const s_scenario_lightmap_bsp_data *lightmap_bsp = geometry_sampling_lightmap_bsp_get(structure_bsp_index);
        const s_render_geometry *render_geometry = geometry_sampling_geometry_get(structure_bsp_index);
        if (render_geometry && (ignore_lightmap_samples || lightmap_bsp))
        {
            test_result.m_render_method_index = get_render_method_index ? find_render_method_index_from_collision(structure_bsp_index, collision_instanced_geometry_instance_index, collision_surface_index) : -1;
            test_result.m_structure_bsp_index = structure_bsp_index;
            if (collision_instanced_geometry_instance_index != -1)
            {
                if (ignore_lightmap_samples || instance_has_lighting_samples(structure_bsp_index, collision_instanced_geometry_instance_index))
                {
                    structure_bsp *bsp = geometry_sampling_bsp_get(structure_bsp_index);
                    const structure_instanced_geometry_instance *instance =
                        &((structure_instanced_geometry_instance *)bsp->instanced_geometry_instances.address)[collision_instanced_geometry_instance_index];
                    const structure_instanced_geometry_definition *definition =
                        &geometry_sampling_definitions_get(structure_bsp_index)[instance->definition_block_index];
                    const s_mesh *mesh = &((s_mesh *)render_geometry->meshes.address)[(unsigned short)definition->mesh_index];
                    long vertex_buffer_index = mesh_get_vertex_buffer_index_safe(mesh, 0);
                    if (vertex_buffer_index != -1)
                    {
                        c_rasterizer_vertex_buffer *vertex_buffer = render_geometry_get_vertex_buffer(render_geometry, vertex_buffer_index);
                        const void *vertices = c_rasterizer_vertex_buffer_factory_interface::read_lock(vertex_buffer, true);
                        c_rasterizer_vertex_buffer *lightmap_texcoord_buffer = 0;
                        const void *lightmap_texcoords = 0;
                        const void *vertex_lightprobes = 0;
                        long lightprobe_vertex_count = 0;
                        unsigned long lightprobe_vertex_stride = 0;
                        c_rasterizer_vertex_buffer *lightprobe_buffer = 0;
                        long lightprobe_index = -1;
                        if (!ignore_lightmap_samples)
                        {
                            switch (instance->lightmapping_policy)
                            {
                            case _instanced_geometry_lightmapping_policy_per_pixel_separate_bitmap:
                            case _instanced_geometry_lightmapping_policy_per_pixel_shared_bitmap:
                                if (instance->lightmap_texcoord_block_index >= 0 &&
                                    instance->lightmap_texcoord_block_index < render_geometry->per_instance_lightmap_texcoords.count)
                                {
                                    const s_object_lighting_cluster *texcoords =
                                        &((s_object_lighting_cluster *)
                                            render_geometry->per_instance_lightmap_texcoords.address)[instance->lightmap_texcoord_block_index];
                                    if (texcoords->scenario_cubemap_index != -1)
                                    {
                                        lightmap_texcoord_buffer = render_geometry_get_vertex_buffer(render_geometry, texcoords->scenario_cubemap_index);
                                        lightmap_texcoords = c_rasterizer_vertex_buffer_factory_interface::read_lock(lightmap_texcoord_buffer, true);
                                        test_result.m_has_per_pixel_lightmaps = true;
                                        success = true;
                                    }
                                }
                                break;
                            case _instanced_geometry_lightmapping_policy_per_vertex:
                            {
                                const s_structure_lighting_cluster *reference =
                                    &((const s_structure_lighting_cluster *)lightmap_bsp->instances.address)[collision_instanced_geometry_instance_index];
                                if (reference->bucket_index != -1)
                                {
                                    lightprobe_buffer = scenario_lightmap_bsp_get_runtime_vertex_buffer(
                                        lightmap_bsp,
                                            ((const s_lighting_cluster *)
                                                lightmap_bsp->bsp_pervertex_blocks.address)[reference->bucket_index].vertex_buffer_index);
                                    vertex_lightprobes = c_rasterizer_vertex_buffer_factory_interface::read_lock(lightprobe_buffer, true);
                                    lightprobe_vertex_count = lightprobe_buffer->get_vertex_count();
                                    lightprobe_vertex_stride = lightprobe_buffer->get_vertex_stride();
                                    test_result.m_has_per_vertex_lightprobe = true;
                                    success = true;
                                }
                                break;
                            }
                            case _instanced_geometry_lightmapping_policy_single_probe:
                            {
                                const s_structure_lighting_cluster *reference =
                                    &((const s_structure_lighting_cluster *)lightmap_bsp->instances.address)[collision_instanced_geometry_instance_index];
                                if (reference->lightprobe_index != -1)
                                {
                                    lightprobe_index = reference->lightprobe_index;
                                    test_result.m_has_single_lightprobe = true;
                                    success = true;
                                }
                                break;
                            }
                            }
                        }
                        if ((success || ignore_lightmap_samples) && (unsigned short)mesh->index_buffer_indices[0] != 0xffff)
                        {
                            c_rasterizer_index_buffer *index_buffer = render_geometry_get_index_buffer(render_geometry,
                                (unsigned short)mesh->index_buffer_indices[0]);
                            const unsigned short *indices = geometry_sampling_index_buffer_read_lock(index_buffer);
                            test_result.m_instance_index = collision_instanced_geometry_instance_index;
                            const s_compression_info *compression =
                                &((s_compression_info *)render_geometry->compression_infos.address)[(unsigned short)definition->compression_index];
                            early_out = true;
                            real_point3d instance_point;
                            matrix4x3_inverse_transform_point(&instance->world_transform, collision_point, &instance_point);
                            bool found = false;
                            if (definition->structure_surfaces.count > 0)
                            {
                                const s_sampling_surface *surface = TAG_BLOCK_GET_ELEMENT(&definition->structure_surfaces,
                                    collision_surface_index, const s_sampling_surface);
                                float best_match = -3.402823466e+38f;
                                long best_index = -1;
                                float best_u;
                                float best_v;
                                for (long i = 0; i < surface->structure_surface_to_triangle_mapping_count; i++)
                                {
                                    s_uncompressed_triangle triangle;
                                    get_instance_triangle(vertices, compression,
                                        TAG_BLOCK_GET_ELEMENT(&definition->structure_surface_to_triangle_mappings, surface->first_structure_surface_to_triangle_mapping_index + i,
                                            s_sampling_surface_reference)->triangle,
                                        indices, vertex_buffer->get_vertex_count(), &triangle);
                                    float u;
                                    float v;
                                    float match = geometry_sampling_point_in_triangle3d(
                                        &instance_point, &triangle.position[0], &triangle.position[1], &triangle.position[2], &u, &v);
                                    if (match > best_match)
                                    {
                                        best_index = i;
                                        best_u = u;
                                        best_v = v;
                                        best_match = match;
                                        if (match > -0.0001f)
                                            break;
                                    }
                                }
                                if (best_index != -1)
                                {
                                    const s_sampling_surface_reference *reference = TAG_BLOCK_GET_ELEMENT(
                                        &definition->structure_surface_to_triangle_mappings, surface->first_structure_surface_to_triangle_mapping_index + best_index,
                                        const s_sampling_surface_reference);
                                    s_uncompressed_triangle triangle;
                                    get_instance_triangle(vertices, compression, reference->triangle, indices, vertex_buffer->get_vertex_count(), &triangle);
                                    geometry_sampler_geometry_test_triangle(&instance_point, &triangle, best_u, best_v,
                                        (reference->triangle - 2) / 3, lightmap_texcoords, vertex_lightprobes,
                                        lightprobe_vertex_count, lightprobe_vertex_stride, lightprobe_index, &instance->world_transform, test_result,
                                            structure_bsp_index, lightmap_bsp);
                                    found = true;
                                }
                            }
                            success = found;
                            c_rasterizer_index_buffer_factory_interface::unlock(index_buffer);
                        }
                        c_rasterizer_vertex_buffer_factory_interface::unlock(vertex_buffer);
                        if (lightmap_texcoord_buffer)
                            c_rasterizer_vertex_buffer_factory_interface::unlock(lightmap_texcoord_buffer);
                        if (lightprobe_buffer)
                            c_rasterizer_vertex_buffer_factory_interface::unlock(lightprobe_buffer);
                    }
                }
            }
            else
            {
                const scenario_structure_bsp_reference *bsp_reference = geometry_sampling_bsp_reference_get(structure_bsp_index);
                early_out = true;
                structure_bsp *bsp = geometry_sampling_bsp_reference_get_bsp(bsp_reference);
                if (bsp->structure_surfaces.count > 0)
                {
                    const s_sampling_surface *surface = TAG_BLOCK_GET_ELEMENT(&bsp->structure_surfaces, collision_surface_index,
                        const s_sampling_surface);
                    float best_match = -3.402823466e+38f;
                    long best_index = -1;
                    float best_u;
                    float best_v;
                    for (long i = 0; i < surface->structure_surface_to_triangle_mapping_count; i++)
                    {
                        const s_sampling_surface_reference *reference = TAG_BLOCK_GET_ELEMENT(
                            &bsp->structure_surface_to_triangle_mappings, surface->first_structure_surface_to_triangle_mapping_index + i, const s_sampling_surface_reference);
                        const s_mesh *mesh =
                            &((s_mesh *)render_geometry->meshes.address)[((structure_cluster *)bsp->clusters.address)[reference->cluster].mesh_index];
                        long vertex_buffer_index = mesh_get_vertex_buffer_index_safe(mesh, 0);
                        if (vertex_buffer_index != -1)
                        {
                            c_rasterizer_vertex_buffer *vertex_buffer = render_geometry_get_vertex_buffer(render_geometry, vertex_buffer_index);
                            const void *vertices = c_rasterizer_vertex_buffer_factory_interface::read_lock(vertex_buffer, true);
                            c_rasterizer_index_buffer *index_buffer = render_geometry_get_index_buffer(render_geometry,
                                (unsigned short)mesh->index_buffer_indices[0]);
                            const unsigned short *indices = geometry_sampling_index_buffer_read_lock(index_buffer);
                            s_uncompressed_triangle triangle;
                            get_structure_triangle(vertices, reference->triangle, indices, vertex_buffer->get_vertex_count(), &triangle);
                            float u;
                            float v;
                            float match = geometry_sampling_point_in_triangle3d(
                                collision_point, &triangle.position[0], &triangle.position[1], &triangle.position[2], &u, &v);
                            if (match > best_match)
                            {
                                best_index = i;
                                best_u = u;
                                best_v = v;
                                best_match = match;
                                if (match > -0.0001f)
                                {
                                    c_rasterizer_vertex_buffer_factory_interface::unlock(vertex_buffer);
                                    c_rasterizer_index_buffer_factory_interface::unlock(index_buffer);
                                    break;
                                }
                            }
                            c_rasterizer_vertex_buffer_factory_interface::unlock(vertex_buffer);
                            c_rasterizer_index_buffer_factory_interface::unlock(index_buffer);
                        }
                    }
                    if (best_index != -1)
                    {
                        const s_sampling_surface_reference *reference = TAG_BLOCK_GET_ELEMENT(
                            &bsp->structure_surface_to_triangle_mappings, surface->first_structure_surface_to_triangle_mapping_index + best_index, const s_sampling_surface_reference);
                        const s_mesh *mesh =
                            &((s_mesh *)render_geometry->meshes.address)[((structure_cluster *)bsp->clusters.address)[reference->cluster].mesh_index];
                        c_rasterizer_vertex_buffer *vertex_buffer = render_geometry_get_vertex_buffer(
                            render_geometry, mesh_get_vertex_buffer_index_safe(mesh, 0));
                        const void *vertices = c_rasterizer_vertex_buffer_factory_interface::read_lock(vertex_buffer, true);
                        long lightmap_texcoord_buffer_index = mesh_get_vertex_buffer_index_safe(mesh, 1);
                        c_rasterizer_vertex_buffer *lightmap_texcoord_buffer = 0;
                        const void *lightmap_texcoords = 0;
                        if (lightmap_texcoord_buffer_index != -1)
                        {
                            lightmap_texcoord_buffer = render_geometry_get_vertex_buffer(render_geometry, lightmap_texcoord_buffer_index);
                            if (lightmap_texcoord_buffer)
                            {
                                lightmap_texcoords = c_rasterizer_vertex_buffer_factory_interface::read_lock(lightmap_texcoord_buffer, true);
                                test_result.m_has_per_pixel_lightmaps = true;
                            }
                        }
                        c_rasterizer_index_buffer *index_buffer = render_geometry_get_index_buffer(render_geometry,
                            (unsigned short)mesh->index_buffer_indices[0]);
                        const unsigned short *indices = geometry_sampling_index_buffer_read_lock(index_buffer);
                        test_result.m_cluster_index = reference->cluster;
                        s_uncompressed_triangle triangle;
                        get_structure_triangle(vertices, reference->triangle, indices, vertex_buffer->get_vertex_count(), &triangle);
                        geometry_sampler_geometry_test_triangle(collision_point, &triangle, best_u, best_v, (reference->triangle - 2) / 3, lightmap_texcoords, 0,
                            0, 0, -1, 0, test_result, structure_bsp_index, lightmap_bsp);
                        success = true;
                        c_rasterizer_index_buffer_factory_interface::unlock(index_buffer);
                        c_rasterizer_vertex_buffer_factory_interface::unlock(vertex_buffer);
                        if (lightmap_texcoord_buffer)
                            c_rasterizer_vertex_buffer_factory_interface::unlock(lightmap_texcoord_buffer);
                    }
                }
            }
        }
    }
    return success;
}

extern "C" {
// @address 0x8e6414 c_geometry_sampler::g_bounce_light_only
#if !defined(_XBOX) || defined(__clang__)
// The sparse .bss pool that holds this flag cannot take a native definition on the
// Xbox link (wpl: shared BSS range), so this unit owns the one external definition for the port.
bool c_geometry_sampler::g_bounce_light_only;
#endif
}

s_geometry_sample c_geometry_sampler::m_default_lightprobe_sample =
{
    { 0.0f, 0.0f, -1.0f },
    {
        1.89376f, -1.44314f, 0.19557f, 0.51599f, -0.30808f, -0.04173f,
        -0.46665f, 0.29195f, 0.10501f, -0.68593f, -0.28162f, -0.02457f,
        0.05725f, 0.00277f, 0.39065f, 0.29198f, -0.51806f, -0.40963f,
        -0.07886f, -0.28186f, -0.10771f, -0.08218f, -0.11293f, 0.00076f,
        -0.17254f, -0.51173f, -0.20854f, 0.04657f, 0.02307f, -0.00857f,
        -0.17355f, -0.28087f, -0.11882f, 0.17052f, -0.03682f, -0.11584f,
    },
    {
        2.13512f, -1.79217f, 0.15439f, 0.51479f, -0.27409f, 0.07048f,
        -0.62705f, 0.25751f, -0.01816f, -0.72972f, -0.26973f, 0.03089f,
        0.15399f, 0.01694f, 0.47631f, 0.36473f, -0.57259f, -0.45238f,
        -0.09771f, -0.37129f, -0.09276f, -0.09023f, -0.1829f, -0.04929f,
        -0.20565f, -0.55691f, -0.16243f, 0.15492f, 0.03688f, -0.0044f,
        -0.22628f, -0.31062f, -0.1244f, 0.18018f, -0.06977f, -0.09439f,
    },
    {
        2.25851f, -2.07371f, 0.05633f, 0.44103f, -0.19508f, 0.23114f,
        -0.7642f, 0.18839f, -0.22193f, -0.67869f, -0.2313f, 0.10002f,
        0.29664f, 0.0245f, 0.54792f, 0.41278f, -0.57895f, -0.47083f,
        -0.09933f, -0.47703f, -0.07234f, -0.07335f, -0.2495f, -0.11649f,
        -0.22986f, -0.55137f, -0.06692f, 0.27887f, 0.03516f, 0.01672f,
        -0.27793f, -0.31099f, -0.12964f, 0.18245f, -0.12532f, -0.06907f,
    },
};

extern "C" {
// @address 0x7644a0 c_geometry_sampler::g_bounce_light_scale
float c_geometry_sampler::g_bounce_light_scale = 1.5f;
}

static __forceinline const s_global_material_definition *geometry_sampling_global_get_material(c_global_material_type type)
{
    const s_global_material_definition *material = 0;
    if (type.m_index != -1 && type.m_index >= 0 && type.m_index < global_game_globals->global_materials.count())
        material = &((const s_global_material_definition *)global_game_globals->global_materials.address)[type.m_index];
    return material;
}
static __forceinline real_vector3d *geometry_sampling_transform_vector(const real_matrix4x3 *matrix, const real_vector3d *vector, real_vector3d *result)
{
    result->i = vector->i * matrix->forward.i + vector->j * matrix->left.i + vector->k * matrix->up.i;
    result->j = vector->i * matrix->forward.j + vector->j * matrix->left.j + vector->k * matrix->up.j;
    result->k = vector->i * matrix->forward.k + vector->j * matrix->left.k + vector->k * matrix->up.k;
    return result;
}
static __forceinline const object_render_state *geometry_sampling_cached_lightprobe_get(long index)
{
    return (const object_render_state *)geometry_sampling_cached_render_state_get(index);
}

// @address 0x16d410 geometry_sampler_sample
extern "C" e_geometry_sample_result geometry_sampler_sample(const real_point3d &ray_start, const real_vector3d &ray_dir, bool ignore_all_objects,
    long ignore_object_index, bool light_probe, bool sample_diffuse, s_geometry_sample &sampled_result)
{
    e_geometry_sample_result result;
    sampled_result.needs_interpolation = true;
    if (global_scenario->new_lightmaps.index != -1)
    {
        s_geometry_test_result geometry;
        e_geometry_test_vector_outcome test_result = c_geometry_sampler::geometry_test_vector(
            ray_start, ray_dir, ignore_all_objects, ignore_object_index, false, false, true, geometry);
        if (test_result == _geometry_test_vector_outcome_success)
        {
            if (geometry.m_object_index != -1)
            {
                object_datum *object = (object_datum *)object_get(geometry.m_object_index);
                long parent_index = -1;
                long ultimate_parent_walker = geometry.m_object_index;
                while (ultimate_parent_walker != -1)
                {
                    parent_index = ultimate_parent_walker;
                    ultimate_parent_walker = ((object_datum *)object_get(ultimate_parent_walker))->parent_object_index;
                }
                long cached_render_state_index = object_get_cached_render_state(parent_index);
                sampled_result.sample_point = geometry.m_collision_point;
                if (cached_render_state_index != -1)
                {
                    const object_render_state *render_state = geometry_sampling_cached_render_state_get(cached_render_state_index);
                    const s_global_material_definition *material = geometry_sampling_global_get_material(geometry.m_global_material_type);
                    if (material && (bool)((material->flags >> _global_material_radiance_transfer_interior_bit) & 1) && object_has_lighting_samples(geometry.m_object_index))
                    {
                        const _object_definition *object_definition =
                            (const _object_definition *)tag_get('obje', object->definition_index);
                        if (object_definition->model.index != -1)
                        {
                            const s_model_definition *model_definition =
                                (const s_model_definition *)tag_get('hlmt', object_definition->model.index);
                            if (model_definition->render_model_index != -1)
                            {
                                const render_model_definition *render_model =
                                    (const render_model_definition *)tag_get('mode', model_definition->render_model_index);
                                object_datum *parent = (object_datum *)object_get(parent_index);
                                const real_matrix4x3 *matrix = (const real_matrix4x3 *)((char *)parent + parent->node_matrices_offset);
                                real_point3d model_point;
                                matrix4x3_inverse_transform_point(matrix, &ray_start, &model_point);
                                s_volume_sample model_result;
                                if (get_volume_sample_at_location(render_model, &model_point, matrix, &model_result) && cached_render_state_index != -1)
                                {
                                    const object_render_state *lightprobe = geometry_sampling_cached_lightprobe_get(
                                        cached_render_state_index);
                                    float scale = MAX(model_result.radiance_transfer_matrix[0] * 3.545f, 0.1f);
                                    scale = MIN(scale, 1.0f);
                                    sh_scale(sampled_result.light_probe_r, 3, lightprobe->render_info.lightprobe_sample.light_probe_r, scale);
                                    sh_scale(sampled_result.light_probe_g, 3, lightprobe->render_info.lightprobe_sample.light_probe_g, scale);
                                    sh_scale(sampled_result.light_probe_b, 3, lightprobe->render_info.lightprobe_sample.light_probe_b, scale);
                                    calculate_dominant_light_from_lightprobe(sampled_result.light_probe_r, sampled_result.light_probe_g, sampled_result.light_probe_b,
                                        &sampled_result.m_dominant_light_dir, &sampled_result.dominant_light_intensity, &sampled_result.dominant_light_contrast);
                                    sampled_result.diffuse.i = 0.5f;
                                    sampled_result.diffuse.j = 0.5f;
                                    sampled_result.diffuse.k = 0.5f;
                                    sampled_result.normal = k_real_math_identity_matrix_storage.up;
                                    sampled_result.needs_interpolation = true;
                                    result = _geometry_sample_result_sampled;
                                }
                            }
                        }
                    }
                    else if (render_state->valid_lighting == 1)
                    {
                        const object_render_state *lightprobe = (const object_render_state *)render_state;
                        memcpy(sampled_result.light_probe_r, lightprobe->render_info.lightprobe_sample.light_probe_r, sizeof(float) * 9);
                        memcpy(sampled_result.light_probe_g, lightprobe->render_info.lightprobe_sample.light_probe_g, sizeof(float) * 9);
                        memcpy(sampled_result.light_probe_b, lightprobe->render_info.lightprobe_sample.light_probe_b, sizeof(float) * 9);
                        sampled_result.m_dominant_light_dir = lightprobe->render_info.lightprobe_sample.m_dominant_light_dir;
                        sampled_result.dominant_light_contrast = lightprobe->render_info.lightprobe_sample.dominant_light_contrast;
                        sampled_result.dominant_light_intensity = lightprobe->render_info.lightprobe_sample.dominant_light_intensity;
                        sampled_result.needs_interpolation = true;
                        result = _geometry_sample_result_sampled;
                    }
                    else
                    {
                        result = _geometry_sample_result_no_geometry;
                    }
                }
            }
            else
            {
                long structure_bsp_index = geometry.m_structure_bsp_index;
                const s_scenario_lightmap_bsp_data *lightmap_bsp = geometry_sampling_lightmap_bsp_get(structure_bsp_index);
                if (lightmap_bsp && scenario_structure_bsp_has_valid_lightmap_geometry(global_scenario_index, structure_bsp_index))
                {
                    memset(&sampled_result, 0, sizeof(sampled_result));
                    sampled_result.needs_interpolation = true;
                    if (geometry.m_instance_index == -1 && geometry.m_cluster_index == -1)
                    {
                        sampled_result = c_geometry_sampler::m_default_lightprobe_sample;
                        result = _geometry_sample_result_no_lighting_data;
                    }
                    else
                    {
                        const s_scenario_lightmap_entity_data *entity;
                        if (geometry.m_instance_index != -1)
                        {
                            entity =
                                (const s_scenario_lightmap_entity_data *)
                                    &((const s_structure_lighting_cluster *)lightmap_bsp->instances.address)[geometry.m_instance_index];
                            const structure_instanced_geometry_instance *instance =
                                &((structure_instanced_geometry_instance *)
                                    geometry_sampling_bsp_get(structure_bsp_index)->instanced_geometry_instances.address)[geometry.m_instance_index];
                            geometry_sampling_transform_vector(&instance->world_transform, &geometry.m_surface_normal, &sampled_result.normal);
                        }
                        else
                        {
                            entity =
                                &((const s_scenario_lightmap_entity_data *)lightmap_bsp->clusters.address)[geometry.m_cluster_index];
                            sampled_result.normal = geometry.m_surface_normal;
                        }
                        if (sample_diffuse)
                        {
                            real_vector3d *diffuse = &sampled_result.diffuse;
                            diffuse->i = diffuse->j = diffuse->k = 0.0f;
                            if (geometry.m_render_method_index != -1)
                                sample_diffuse_textures(&geometry, diffuse);
                        }
                        if (light_probe)
                        {
                            if (geometry.m_has_per_vertex_lightprobe)
                            {
                                for (long i = 0; i < 4; i++)
                                {
                                    sampled_result.light_probe_r[i] = geometry.m_interpolated_per_vertex_lightprobe[0][i];
                                    sampled_result.light_probe_g[i] = geometry.m_interpolated_per_vertex_lightprobe[1][i];
                                    sampled_result.light_probe_b[i] = geometry.m_interpolated_per_vertex_lightprobe[2][i];
                                }
                                sampled_result.dominant_light_intensity = geometry.m_interpolated_dominant_light_intensity;
                                find_dominant_light_direction(sampled_result.light_probe_r, sampled_result.light_probe_g, sampled_result.light_probe_b, &sampled_result.m_dominant_light_dir);
                                reconstruct_quadratic_lightprobe_from_linear_and_intensity(sampled_result.light_probe_r, sampled_result.light_probe_g, sampled_result.light_probe_b,
                                    &sampled_result.dominant_light_intensity, &sampled_result.m_dominant_light_dir, &sampled_result.dominant_light_contrast);
                            }
                            else if (geometry.m_has_per_pixel_lightmaps)
                            {
                                sample_lightprobe_textures(structure_bsp_index, lightmap_bsp, entity, &geometry.m_lightmap_uv,
                                    sampled_result.light_probe_r, sampled_result.light_probe_g, sampled_result.light_probe_b,
                                    &sampled_result.m_dominant_light_dir, &sampled_result.dominant_light_intensity, &sampled_result.dominant_light_contrast);
                            }
                            else if (geometry.m_has_single_lightprobe)
                            {
                                for (long i = 0; i < 9; i++)
                                {
                                    sampled_result.light_probe_r[i] = geometry.m_single_sh_lightprobe.single_sh_lightprobe[i];
                                    sampled_result.light_probe_g[i] = geometry.m_single_sh_lightprobe.single_sh_lightprobe[9 + i];
                                    sampled_result.light_probe_b[i] = geometry.m_single_sh_lightprobe.single_sh_lightprobe[18 + i];
                                }
                                calculate_dominant_light_from_lightprobe(sampled_result.light_probe_r, sampled_result.light_probe_g, sampled_result.light_probe_b,
                                    &sampled_result.m_dominant_light_dir, &sampled_result.dominant_light_intensity, &sampled_result.dominant_light_contrast);
                            }
                            else
                            {
                                sampled_result.light_probe_r[0] = 1.0f;
                                sampled_result.light_probe_g[0] = 1.0f;
                                sampled_result.light_probe_b[0] = 1.0f;
                            }
                            if (sampled_result.diffuse.i > 0.0f || sampled_result.diffuse.j > 0.0f || sampled_result.diffuse.k > 0.0f)
                            {
                                real_vector3d direction;
                                direction.i = -geometry.m_surface_normal.i;
                                direction.j = -geometry.m_surface_normal.j;
                                direction.k = -geometry.m_surface_normal.k;
                                float red_scale = sh_reconstruct_order_3(&geometry.m_surface_normal, sampled_result.light_probe_r);
                                float green_scale = sh_reconstruct_order_3(&geometry.m_surface_normal, sampled_result.light_probe_g);
                                float blue_scale = sh_reconstruct_order_3(&geometry.m_surface_normal, sampled_result.light_probe_b);
                                red_scale = MAX(red_scale, 0.0f);
                                green_scale = MAX(green_scale, 0.0f);
                                blue_scale = MAX(blue_scale, 0.0f);
                                if (c_geometry_sampler::g_bounce_light_only)
                                {
                                    memset(sampled_result.light_probe_r, 0, sizeof(sampled_result.light_probe_r));
                                    memset(sampled_result.light_probe_g, 0, sizeof(sampled_result.light_probe_g));
                                    memset(sampled_result.light_probe_b, 0, sizeof(sampled_result.light_probe_b));
                                }
                                float red_sh[9];
                                float green_sh[9];
                                float blue_sh[9];
                                sh_eval_directional_light(3, &direction, sampled_result.diffuse.i * red_scale * c_geometry_sampler::g_bounce_light_scale,
                                    sampled_result.diffuse.j * green_scale * c_geometry_sampler::g_bounce_light_scale,
                                        sampled_result.diffuse.k * blue_scale * c_geometry_sampler::g_bounce_light_scale,
                                    red_sh, green_sh, blue_sh);
                                sh_add(sampled_result.light_probe_r, 3, sampled_result.light_probe_r, red_sh);
                                sh_add(sampled_result.light_probe_g, 3, sampled_result.light_probe_g, green_sh);
                                sh_add(sampled_result.light_probe_b, 3, sampled_result.light_probe_b, blue_sh);
                            }
                        }
                        result = _geometry_sample_result_sampled;
                    }
                }
                else
                {
                    lighting_interface_get_default_sky_lightprobe(
                        sampled_result.light_probe_r, sampled_result.light_probe_g, sampled_result.light_probe_b, &sampled_result.m_dominant_light_dir, &sampled_result.dominant_light_intensity);
                    sampled_result.normal = k_real_math_identity_matrix_storage.up;
                    sampled_result.dominant_light_contrast = 10.0f;
                    sampled_result.diffuse.i = 1.0f;
                    sampled_result.diffuse.j = 1.0f;
                    sampled_result.diffuse.k = 1.0f;
                    result = _geometry_sample_result_no_lightmap;
                }
            }
        }
        else
        {
            result = test_result == _geometry_test_vector_outcome_hit_nothing ? _geometry_sample_result_no_geometry : _geometry_sample_result_unlit_geometry;
        }
    }
    else
    {
        sampled_result = c_geometry_sampler::m_default_lightprobe_sample;
        sampled_result.needs_interpolation = false;
        result = _geometry_sample_result_no_lightprobes;
    }
    return result;
}
