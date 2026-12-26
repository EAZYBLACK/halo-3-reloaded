// blamlibxbox/visibility_render_objects.obj: from the records 0x1702a8 0x2ffbb8 0x2ffce0 0x2ffdc0 0x2ffec8 0x2fffc8
#include "game/players_globals.h"
#include "game/player_control_types.h"
#include "render/views/player_view_types.h"
#include "game/player_control_globals.h"
#include "objects/object_render_state_tls.h"
#include "tag_files/tag_types.h"
#include "cutscene/cinematic_globals_types.h"
#include <string.h>
#include "objects/objects.h"
#include "objects/object_material_types.h"
#include "units/units.h"
#include "cseries/cseries.h"
#include "models/model_skinning.h"
#include "render/render.h"
#include "render/render_objects_static_lighting.h"
#include "visibility/visibility_render_objects.h"
#include "render/render_visibility_collection.h"
#include "visibility/visibility_collection.h"
#include "render/render_object_info.h"
#include "cache/cache_files.h"
#include "models/model_skinning_types.h"
#include "models/render_model_definitions.h"
#include "models/model_types.h"
#include "models/model_variant_types.h"
#include "cache/render_model_region_types.h"
#include "render/shader_extern_info_types.h"
#include "render/render_visibility_cached_state_types.h"
#include "game/player_mapping_types.h"
#include "game/player_types.h"
#include "memory/tls_globals.h"
#include "visibility/visibility_render_objects_globals.h"
#include "objects/object_datum.h"
#include "memory/data_types.h"
#include "render/render_object_info.h"
#include "render/render_lightmap_shadows_globals.h"
#include "camera/saved_film_director_storage.h"
#include "math/matrix_math.h"
#include "render/render_first_person_globals_types.h"
#include "visibility/visible_items_types.h"
#include "render/render_lighting_types.h"
#include "visibility/visible_items.h"
#include "render/object_renderer.h"
#include "memory/data.h"
#include "cseries/bit_test.h"
#include "tag_files/tag_groups.h"
#if !defined(_XBOX) || defined(__clang__)
#include "../../port/sdk/runtime/port_config.h"
#endif
struct s_cluster_reference;
// @flags /TP /O2 /Oc
// @address 0x315d70 ?visibility_render_objects_geometry_in_cache@@YA_NJJPBDPADJ_NPAEPA_N@Z

struct object_region_information;

struct s_player_mapping_globals;

// @address 0x85843c c_performance_throttles::m_current_throttles
static void *visibility_render_objects_reset_memory_get(long handle);
// @address 0x180320 render_visibility_add_first_person_object_to_items
extern "C" void render_visibility_add_first_person_object_to_items(long user_index, long p1, bool /*p2*/, bool /*p3*/)
{
    s_render_object_first_person_globals *globals = &render_object_globals;
    void *first_person = object_try_and_get_and_verify_type(globals->first_person_camera_object_index, (unsigned long)-1);
    bool ready = first_person != 0 && globals->first_person_model_count > 0;
    if (!ready)
        return;
    bool ok = true;
    long hierarchy_count = c_visible_items::m_items.root_objects.m_count;
    long saved_object_count = c_visible_items::m_items.objects.m_count;
    if ((unsigned long)hierarchy_count < c_visible_items::m_items.root_objects.m_maximum_count) {
        c_visible_items::m_items.root_objects.m_count = (unsigned short)(hierarchy_count + 1);
        if (hierarchy_count != -1) {
            s_visible_object_hierarchy *hierarchy = &c_visible_items::m_items.root_objects.data[hierarchy_count];
            long added = 0;
            hierarchy->flags |= (FLAG(_visibility_object_visible_bit) | FLAG(_visibility_object_has_widget_bit) | FLAG(_visibility_object_never_active_camos_bit) | FLAG(_visibility_object_has_shield_impact_effect_bit));
            hierarchy->region_cluster_bitvector_start_index = -1;
            for (long processed = 0; processed < globals->first_person_model_count; processed++) {
                render_first_person_model *instance = &globals->first_person_models[processed];
                {
                    render_model_definition *definition = (render_model_definition *)tag_get(0, instance->render_model_index);
                    if (processed < globals->first_person_model_count - 1)
                        c_object_renderer::submit_object_attachments(user_index, instance->object_index);
                    if (definition->render_geometry.meshes.count > 0) {
                        unsigned long item_index = c_visible_items::m_items.objects.m_count;
                        if (item_index < c_visible_items::m_items.objects.m_maximum_count)
                            c_visible_items::m_items.objects.m_count = (unsigned short)(item_index + 1);
                        else
#if !defined(_XBOX) || defined(__clang__)
                        {
                            ok = false;
                            break;
                        }
#else
                            item_index = 0xffffffff;
#endif
                        s_visible_object_render_visibility *visibility_object = &c_visible_items::m_items.objects.data[item_index];
                        s_render_object_info *info = &visibility_object->info;
                        bool model_uses_lighting = false;
                        // match: 0x180320: shared datum access changes register allocation at the visible-item allocation.
                        object_datum *object = (object_datum *)((object_header_datum *)object_header_data->data)[(unsigned short)instance->object_index].datum;
                        long model_index = ((const s_object_material_definition *)tag_get(0, object->definition_index))->model.index;
                        if (model_index != -1)
                            model_uses_lighting = (((unsigned long)((const s_model_definition *)tag_get(0, 
                                                                         model_index))
                                                            ->flags >>
                                                        _model_active_camo_never_bit) &
                                1);
                        c_visibility_collection::object_visibility_new(visibility_object);
                        long object_index = instance->object_index;
                        long render_model_index = instance->render_model_index;
                        visibility_object->object_index = object_index;
                        info->render_model_index = render_model_index;
                        info->region_count = definition->regions.count;
                        visibility_object->flags |= FLAG(_visibility_object_visible_bit);
                        if (object->first_widget_index != -1)
                            visibility_object->flags |= FLAG(_visibility_object_has_widget_bit);
                        else
                            visibility_object->flags &= ~FLAG(_visibility_object_has_widget_bit);
                        if (model_uses_lighting)
                            visibility_object->flags |= FLAG(_visibility_object_never_active_camos_bit);
                        else
                            visibility_object->flags &= ~FLAG(_visibility_object_never_active_camos_bit);
                        visibility_object->flags = (visibility_object->flags & ~(FLAG(_visibility_object_has_shield_impact_effect_bit) |
                            FLAG(_visibility_object_is_first_person_bit))) | FLAG(_visibility_object_is_first_person_bit);
                        if (processed < globals->first_person_model_count - 1)
                            visibility_object->flags |= FLAG(_visibility_object_first_person_draw_squished_bit);
                        else
                            visibility_object->flags &= ~FLAG(_visibility_object_first_person_draw_squished_bit);
#if defined(_WIN64) || defined(__LP64__)
                        void *regions = definition->regions.address;
#else
                        void *&regions = definition->regions.address;
#endif
                        for (long region_index = 0; region_index < definition->regions.count; region_index++) {
                            BLAM_ASSUME(region_index >= 0);
                            info->region_mesh_indices[region_index] = (unsigned char)((const s_render_model_region *)regions)[region_index].permutations->mesh_start_index;
                        }
                        long lod_index = info->lod_index;
                        info->skinning_matrix_count = (unsigned char)render_model_get_skinning_matrix_count(
                            render_model_index, lod_index, info->region_mesh_indices);
                        long skinning_size = 0;
                        long matrix_count = info->skinning_matrix_count;
                        if (matrix_count > 0)
                            skinning_size = ((matrix_count + (matrix_count << 1)) << 4) + 68;
                        long skinning_memory = render_visibility_allocate_reset_memory(0, 1, skinning_size);
                        info->skinning_memory_designator = skinning_memory;
                        if (skinning_memory != -1) {
                            s_model_skinning *skinning = (s_model_skinning *)visibility_render_objects_reset_memory_get(skinning_memory);
                            render_model_build_skinning(object_index, render_model_index, instance->node_matrices, info->region_mesh_indices,
                                lod_index, true, (long)info->skinning_matrix_count, skinning);
                        } else {
                            ok = false;
                        }
                        s_shader_extern_info *render_state = 0;
                        const long &cached_object_index = instance->object_index;
                        long cached_state = object_get_cached_render_state(cached_object_index);
                        if (cached_state != -1)
                            render_state = &datum_get<object_render_state>(g_cached_object_render_states, cached_state)->render_info;
#if !defined(_XBOX) || defined(__clang__)
                        else
                        {
                            ok = false;
                            break;
                        }
#endif
                        info->render_info = render_state;
                        if (render_state != 0) {
#ifdef HALO3_64BIT
                            datum_get<object_render_state>(g_cached_object_render_states, cached_state)->render_frame_index =
                                c_render_globals::get_frame_index();
#endif
                            render_lighting *lighting = object_update_cached_render_lighting(p1, 10000.0f);
                            info->render_info->lighting = *lighting;
                        }
                        if (info->render_info != 0)
                            render_object_get_object_values(visibility_object->object_index, info);
                        added++;
                    }
                }
            }
            hierarchy->visibility_object_index_count = (unsigned short)added;
            hierarchy->lod_transparency.model_alpha = 255;
            hierarchy->lod_transparency.instance_alpha = 255;
            hierarchy->lod_transparency.shadow_alpha = 255;
            hierarchy->first_visibility_object_index = c_visible_items::get_objects_starting_index();
        } else {
            ok = false;
        }
    } else {
        ok = false;
    }
    if (!ok) {
        c_visible_items::m_items.root_objects.m_count = (unsigned short)hierarchy_count;
        c_visible_items::m_items.objects.m_count = saved_object_count;
    }
}
// @address 0x315b88 ?visibility_render_objects_get_region_zsort_offsets@@YAXJJPAUs_render_object_info@@@Z
void visibility_render_objects_get_region_zsort_offsets(long object_index, long model_definition_index, s_render_object_info *info)
{
    const object_datum *object = datum_get<object_header_datum>(object_header_data, object_index)->datum;
    const s_object_material_definition *definition = (const s_object_material_definition *)tag_get(0, object->definition_index);
    const s_model_definition *model = (const s_model_definition *)tag_get(0, definition->model.index);
    if (object->variant_index != -1) {
        const s_model_variant *variant = &((const s_model_variant *)model->variants.address)[object->variant_index];
        for (long region_index = 0; region_index < model->runtime_regions.count; region_index++) {
            if (variant->runtime_variant_region_indices[region_index] != -1)
                info->region_z_sort_offset_enum_index[region_index] = ((const s_model_variant_region *)variant->regions.address)[variant->runtime_variant_region_indices[region_index]].sort_offset_enum;
            else
                info->region_z_sort_offset_enum_index[region_index] = 0;
        }
    } else {
        memset(info->region_z_sort_offset_enum_index, 0, sizeof(info->region_z_sort_offset_enum_index));
    }
}

// @address 0x315c68 ?visibility_render_objects_find_geometry@@YA_NHIIPAFHPAEPAHPA_N@Z
bool visibility_render_objects_find_geometry(int target_object_index, unsigned int render_model_index,
    unsigned int player_window_index, short *desired_level_of_detail, int last_level_of_detail, unsigned char *mesh_indices, int *region_count, bool *using_old_permutation)
{
    char cached_lod_byte;
    const render_model_definition *geometry_model_definition;
    long cached_render_state_index;
    char *cached_permutations;
    char *region_permutations;
    char *region_zsort;

    geometry_model_definition = (const render_model_definition *)tag_get(0, render_model_index);
    ::object_get_region_information(target_object_index, (long *)(region_count), &region_permutations,
        &region_zsort, 0);
    if ((*desired_level_of_detail != 1) && (*desired_level_of_detail == 0)) {
        *region_count = 1;
    }
    cached_permutations = 0;
    cached_render_state_index = object_get_cached_render_state(target_object_index);
    if ((int)cached_render_state_index != -1) {
        cached_permutations = datum_get<object_render_state>(
            g_cached_object_render_states, cached_render_state_index)->last_rendered_permutation_indices[0];
    }
#if !defined(_XBOX) || defined(__clang__)
    else
    {
        *using_old_permutation = true;
        return false;
    }
#endif
    visibility_render_objects_geometry_in_cache(render_model_index, *region_count, region_permutations,
        cached_permutations, *desired_level_of_detail, 1, mesh_indices, using_old_permutation);
    cached_lod_byte = *desired_level_of_detail;
    if (3 >= player_window_index) {
        *render_object_get_render_state_last_level_of_detail(target_object_index) = (char)cached_lod_byte;
    }
    return 0 < geometry_model_definition->render_geometry.meshes.count;
}

bool visibility_render_objects_geometry_in_cache(long render_model_index, long region_count, const char *region_permutation_indices, char *last_region_permutation_indices,
    long level_of_detail, bool desired_geometry, unsigned char *mesh_indices, bool *using_old_permutation)
{
    *using_old_permutation = false;
    const render_model_definition *model = (const render_model_definition *)global_tag_instances[(unsigned short)render_model_index].definition;
    unsigned short valid_mask = 0;
    for (long region_index = 0; region_index < region_count; region_index++) {
        long permutation_index = (unsigned char)region_permutation_indices[region_index];
        if (permutation_index != -1 && permutation_index < ((const s_render_model_region *)model->regions.address)[region_index].permutation_count)
            valid_mask |= 1 << region_index;
    }
    for (long region_index = 0; region_index < region_count; region_index++) {
        if (valid_mask & (1 << region_index)) {
            const s_render_model_region *region = &((const s_render_model_region *)model->regions.address)[region_index];
            mesh_indices[region_index] = (unsigned char)region->permutations[region_permutation_indices[region_index]].mesh_start_index;
            last_region_permutation_indices[region_index] = region_permutation_indices[region_index];
        } else {
            mesh_indices[region_index] = 255;
        }
    }
    return true;
}

// @address 0x315e70 visibility_render_objects_compute_level_of_detail
int visibility_render_objects_compute_level_of_detail(long object_index, int player_window_index, const s_model_level_of_detail *level_of_detail_definition, float distance, signed char last_lod)
{
    float scaled_distance = distance;
    int cinematic_in_progress;
    cinematic_in_progress = 0;
    s_cinematic_globals_definition *cinematic = tls_cinematic_globals();
    if (cinematic != 0) {
        cinematic_in_progress = cinematic->cinematic_in_progress;
    }
    float lod_distance;
    if ((unsigned int)(cinematic_in_progress & 255) == 0) {
        if (tls_players_globals()->reading_terminal == 0) {
            lod_distance = c_performance_throttles::m_current_throttles.object_lod_modifier;
            if (lod_distance > 0.0001f) {
                scaled_distance = distance / lod_distance;
            }
        }
    }
    float zoom_magnification;
    zoom_magnification = 1.0f;
    int current_view_index;
    current_view_index = c_player_view::get_global_player_view()->user_index;
    int unit_index;
    if (current_view_index != -1) {
        long player_index = tls_player_mapping_globals()->output_user_player_mapping[current_view_index];
        if (player_index != -1) {
            player_datum *player = datum_get<player_datum>(player_data, player_index);
            if (player != 0) {
                unit_index = player->unit_index;
                if (unit_index != -1) {
                    unit_index = unit_get_aiming_unit_index(unit_index);
                    if (unit_index != -1) {
                        zoom_magnification = ::unit_get_zoom_magnification(unit_index,
                            (unsigned short)(player_control_globals)->output_state[current_view_index].output.desired_zoom_level);
                    }
                }
            }
        }
    }
    float fade_distance = level_of_detail_definition->cutoff_distance * zoom_magnification;
    int result = 1;
    if (level_of_detail_definition->lod_render_model_index != -1) {
        cinematic = tls_cinematic_globals();
        cinematic_in_progress = 0;
        if (cinematic != 0) {
            cinematic_in_progress = cinematic->cinematic_in_progress;
        }
        if ((unsigned int)(cinematic_in_progress & 255) == 0) {
            lod_distance = scaled_distance;
            if (fade_distance != 0.0f) {
#if !defined(_XBOX) || defined(__clang__)
                // This tag field also controls shadows, so scale only the local LOD threshold.
                fade_distance *= port_config_draw_distance();
#endif
                if (last_lod == 0) {
                    lod_distance = scaled_distance + 0.5f;
                } else if (last_lod == 1) {
                    lod_distance = scaled_distance - 0.5f;
                }
                if (lod_distance > fade_distance) {
                    result = 0;
                } else {
                    result = 1;
                }
            }
        }
    }
    return result;
}


// @address 0x315a60 render_object_get_object_render_info
extern "C" bool render_object_get_object_render_info(long object_index, float lod_distance, long player_window_index,
    s_render_object_info *info, signed char last_lod, signed char *desired_object_lod)
{
    bool result = false;
    bool visible = false;
    if (!object_is_hidden(object_index))
        visible = true;
    if (visible)
    {
        const object_datum *object = (const object_datum *)datum_get<object_header_datum>(object_header_data, object_index)->datum;
        const s_object_material_definition *definition = (const s_object_material_definition *)tag_get(0, object->definition_index);
        if (definition->model.index != -1)
        {
            const s_model_definition *model = (const s_model_definition *)tag_get(0, definition->model.index);
            if (!test_bit(object->flags, _object_cinematic_lod_bit))
            {
                if (test_bit(object->damage_flags, _object_dead_bit))
                    lod_distance *= 1.7f;
                signed char new_lod = (signed char)visibility_render_objects_compute_level_of_detail(object_index, player_window_index, &model->level_of_detail, lod_distance, last_lod);
                *desired_object_lod = new_lod;
                result = new_lod != -1;
                *desired_object_lod = PIN(new_lod, 0, 1);
            }
            visibility_render_objects_get_region_zsort_offsets(object_index, definition->model.index, info);
        }
    }
    return result;
}

static rasterizer_main_memory_globals rasterizer_memory_globals;
rasterizer_main_memory_globals *rasterizer_memory_get_globals()
{
    return &rasterizer_memory_globals;
}
static __forceinline void *visibility_render_objects_reset_memory_get(long handle)
{
    void *result = 0;
    if ((handle & (long)0x80000000) == 0)
        result = rasterizer_memory_globals.buffer + (handle & 0xfffffff);
    return result;
}

typedef char visibility_user_index_offset[(sizeof(void *) != 4 || ((offsetof(c_player_view, user_index) == 10688))) ? 1 : -1];
typedef char visibility_zoom_offset[(
    (offsetof(s_player_control_globals, output_state) + offsetof(s_player_control_output_state, output) +
        offsetof(s_player_control_state, desired_zoom_level) == 1002)) ? 1 : -1];
