// blamlibxbox/visibility_collection.obj: from the records 0x1493c0 0x153d28 0x154818 0x154960 0x156b40 0x157a88 0x172e70 0x17d478 0x222db8 0x222e18 0x222e78
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "cseries/long_sort.h"
#include "math/real_math.h"
#include "visibility/visibility_projection_types.h"
#include "tag_files/tag_types.h"
#include "objects/object_reference_types.h"
#include <string.h>
#include <math.h>
#include "scenario/scenario.h"
#include "visibility/visibility_projections_and_volumes.h"
#include "objects/object_datum.h"
#include "objects/object_header.h"
#include "tag_files/tag_groups.h"
#include "visibility/visibility_portal_traversal.h"
#include "structures/structures.h"
#include "visibility/visibility_collection_types.h"
#include "visibility/visible_items.h"
#include "visibility/visible_items_types.h"
#include "visibility/visibility_collection.h"
#include "visibility/visibility_region_types.h"
#include "objects/object_definitions.h"
#include "visibility/visibility_globals.h"

// @address 0xa09f50 g_visibility_globals
#if !defined(_XBOX) || defined(__clang__)
s_visibility_globals g_visibility_globals;
#endif

// @address 0x765d68 ?instance_default_fade_start_pixels@@3JA
long instance_default_fade_start_pixels = 36;
// @address 0x765d6c ?instance_default_fade_end_pixels@@3JA
long instance_default_fade_end_pixels = 30;

// Static globals owned by this unit: the marker count starts at -1 and each
// m_items list header starts with its capacity; the rest is zero-initialized.
// @address 0x781598 ?m_items@c_visible_items@@2Us_visible_items@@A
s_visible_items c_visible_items::m_items = { {768}, {896}, {1024}, {1152}, {348}, {50}, {6} };
// @address 0x765d70 ?m_marker_count@c_visible_items@@0JA
long c_visible_items::m_marker_count = -1;
// @address 0x809938 ?m_markers@c_visible_items@@0PAUs_marker_indices@1@A
c_visible_items::s_marker_indices c_visible_items::m_markers[6];
extern "C" {
// @address 0x80b954 g_screen_fade_color
real_rgb_color g_screen_fade_color;
}

__forceinline void c_visible_items::clear()
{
    memset(m_items.visible_subpart_bitvector, 0, m_items.visible_subpart_bitvector_count * sizeof(long));
    m_items.root_objects.clear();
    m_items.objects.clear();
    m_items.instance_list.clear();
    m_items.instances.clear();
    m_items.clusters.clear();
    m_items.lights.clear();
    m_items.skies.clear();
    m_items.visible_subpart_bitvector_count = 0;
    m_items.visiblity_region_cluster_bitvector_count = 0;
    m_marker_count = -1;
}
void c_visible_items::clear_all()
{
    clear();
}
void c_visible_items::push_marker()
{
    ++m_marker_count;
    m_markers[m_marker_count].cluster_count = (unsigned short)m_items.clusters.get_count();
    m_markers[m_marker_count].instance_list_count = (unsigned short)m_items.instance_list.get_count();
    m_markers[m_marker_count].instances_count = (unsigned short)m_items.instances.get_count();
    m_markers[m_marker_count].light_count = (unsigned short)m_items.lights.get_count();
    m_markers[m_marker_count].objects_count = (unsigned short)m_items.objects.get_count();
    m_markers[m_marker_count].root_objects_count = (unsigned short)m_items.root_objects.get_count();
    m_markers[m_marker_count].sky_count = (unsigned short)m_items.skies.get_count();
    m_markers[m_marker_count].visible_subpart_bitvector_count = m_items.visible_subpart_bitvector_count;
    m_markers[m_marker_count].visibility_region_cluster_bitvector_count = m_items.visiblity_region_cluster_bitvector_count;
}
// @address 0x166bb0 ?sphere_is_visible@c_visibility_collection@@IAA_NPBTreal_point3d@@MF_NPA_N22@Z
bool c_visibility_collection::sphere_is_visible(const real_point3d *center, float radius, short region_cluster_index, bool ignore_visibility_volumes,
    // match: 0x166bb0: pointer __restrict qualifier prevents alias reload
    bool *__restrict fully_contained, bool *__restrict lit, bool *__restrict shadow_casting)
{
    s_visibility_input *input = m_input;
    bool result = true;
    *shadow_casting = true;
    *lit = true;
    *fully_contained = false;
    if (input->collection_shape == _visibility_collection_shape_projections)
    {
        result = visibility_region_test_sphere(&input->region, region_cluster_index, center, radius, fully_contained);
    }
    else if (input->collection_shape == _visibility_collection_shape_sphere)
    {
        result = point_in_sphere(&input->sphere_center, center, input->sphere_radius + radius);
        if (result)
            *fully_contained = distance3d(center, &input->sphere_center) + radius <= input->sphere_radius;
    }
    return result;
}
// @address 0x1649d0 ?prepare_collection_for_build@c_visibility_collection@@IAA?AW4e_collection_shape@@JW4e_collection_type@@PBUvisibility_projection@@JUs_cluster_reference@@JPBTreal_point3d@@MJJ@Z
e_collection_shape c_visibility_collection::prepare_collection_for_build(long flags, e_collection_type collection_type,
    const visibility_projection *projections, long projection_count, s_cluster_reference initial_cluster_reference, long intersection_marker_index,
    const real_point3d *sphere_center, float sphere_radius, long user_index, long player_window_index)
{
    this->m_input->cluster_reference = initial_cluster_reference;
    this->m_input->collection_type = collection_type;
    this->m_input->user_index = user_index;
    long marker_index = c_visible_items::get_marker_index();
    this->m_input->player_window_index = player_window_index;
    this->m_input->flags = flags;
    this->m_input->projection_count = (short)projection_count;
    this->m_input->sphere_center = *sphere_center;
    this->m_input->sphere_radius = sphere_radius;
    this->m_input->visible_items_marker_index = marker_index;
    if (projections != this->m_input->region.projections)
        memcpy(this->m_input->region.projections, projections, projection_count * sizeof(visibility_projection));
    this->m_input->region.projection_count = (short)projection_count;
    if ((unsigned char)initial_cluster_reference.bsp_index == 255)
    {
        s_location location;
        scenario_location_from_point(&location, sphere_center);
        this->m_input->cluster_reference = location.cluster_reference;
    }
    if (this->m_input->collection_type == _visibility_collection_type_camera && (this->m_input->flags & FLAG(_visibility_collection_use_pvs_visibility)))
        this->m_input->collection_shape = _visibility_collection_shape_pvs;
    else if (projection_count == 0 || (sphere_radius < 3.0f && !(this->m_input->flags & FLAG(_visibility_collection_force_frustum_visibility))))
        this->m_input->collection_shape = _visibility_collection_shape_sphere;
    else
        this->m_input->collection_shape = _visibility_collection_shape_projections;
    return (e_collection_shape)this->m_input->collection_shape;
}
// @address 0x167af8 ?get_part_bitvector_space@c_visibility_collection@@SAPAKJ@Z
unsigned long *c_visibility_collection::get_part_bitvector_space(long subpart_count)
{
    unsigned long *result = 0;
    if (subpart_count > 0)
    {
        long word_count = (subpart_count + 31) >> 5;
        result = (unsigned long *)c_visible_items::m_items.visible_subpart_bitvector;
        long used = c_visible_items::m_items.visible_subpart_bitvector_count;
        if (used + word_count < 512)
        {
            c_visible_items::m_items.visible_subpart_bitvector_count = (unsigned short)(used + word_count);
            result = (unsigned long *)&c_visible_items::m_items.visible_subpart_bitvector[used];
        }
    }
    return result;
}
void c_visible_items::pop_marker()
{
    if (m_marker_count >= 0)
    {
        m_items.clusters.set_count(m_markers[m_marker_count].cluster_count);
        m_items.instance_list.set_count(m_markers[m_marker_count].instance_list_count);
        m_items.instances.set_count(m_markers[m_marker_count].instances_count);
        m_items.lights.set_count(m_markers[m_marker_count].light_count);
        m_items.objects.set_count(m_markers[m_marker_count].objects_count);
        m_items.root_objects.set_count(m_markers[m_marker_count].root_objects_count);
        m_items.skies.set_count(m_markers[m_marker_count].sky_count);
        m_items.visible_subpart_bitvector_count = m_markers[m_marker_count].visible_subpart_bitvector_count;
        m_items.visiblity_region_cluster_bitvector_count = m_markers[m_marker_count].visibility_region_cluster_bitvector_count;
        --m_marker_count;
    }
}
namespace {
static __forceinline void visibility_globals_initialize(s_visibility_globals *globals)
{
    globals->initialized = true;
    memset(globals, 0, offsetof(s_visibility_globals, initialized));
}
static __forceinline s_visibility_globals *visibility_globals_get(s_visibility_globals *globals)
{
    return globals;
}
static __forceinline void visibility_collection_set_input(s_visibility_globals *globals, s_visibility_input *input)
{
    globals->collection_input = input;
}
}
void visibility_collection_initialize()
{
    visibility_globals_initialize(&g_visibility_globals);
    s_visibility_globals *globals = visibility_globals_get(&g_visibility_globals);
    visibility_collection_set_input(visibility_globals_get(&g_visibility_globals), &globals->g_camera_visibility_input);
}

// The March release map folds this empty game-system callback into the shared blr at 0x5bec98.
// @address 0x233de8 ?visibility_collection_dispose@@YAXXZ
void visibility_collection_dispose()
{
}
// @address 0x2339c0 ?compare_region_cluster_indices@@YA_NJJPBUs_visibility_region@@@Z
static bool compare_region_cluster_indices(long cluster_a_index,long cluster_b_index,const s_visibility_region *region)
{
    const visibility_cluster *cluster1=&region->clusters[cluster_a_index];
    const visibility_cluster *cluster2=&region->clusters[cluster_b_index];
    return cluster1->cluster_reference.bsp_index != cluster2->cluster_reference.bsp_index
        ? cluster1->cluster_reference.bsp_index > cluster2->cluster_reference.bsp_index
        : cluster1->cluster_reference.cluster_index > cluster2->cluster_reference.cluster_index;
}
namespace {
static __forceinline visibility_cluster *visibility_collection_region_get_cluster(s_visibility_region *region, long cluster_index)
{
    return &region->clusters[cluster_index];
}
static __forceinline void visibility_collection_qsort_4byte(void *elements, unsigned int count, bool (*compare)(long, long, const void *), const void *context)
{
    if (count >= 2)
        templated_sort<long>::qsort((long *)elements, count, compare, context);
}
}
// @address 0x18d4f0 ?postprocess_filter_isolate_shadowing_object@c_visibility_collection@@SA_NJ_N@Z
bool c_visibility_collection::postprocess_filter_isolate_shadowing_object(long object_index, bool isolate)
{
    bool result = false;
    object_datum *object = (object_datum *)object_get_and_verify_type(object_index, NONE);
    const _object_definition *definition = TAG_GET('obje', const _object_definition, object->definition_index);
    if (definition->model.index != -1)
    {
        long iterator;
        for (s_visible_object_hierarchy *root =
                 c_visible_items::m_items.root_objects.list_iterator_new(&iterator, c_visible_items::get_root_objects_starting_index());
            root; root = c_visible_items::m_items.root_objects.list_iterator_next(&iterator))
        {
            if ((root->flags & FLAG(_visible_item_subparts_visible_bit)) && root->visibility_object_index_count > 0)
            {
                s_visible_object_render_visibility &visibility = c_visible_items::m_items.objects[root->first_visibility_object_index];
                if (visibility.object_index == object_index)
                {
                    result = true;
                    root->flags |= FLAG(_visibility_object_has_widget_bit);
                    if (isolate)
                        root->flags |= FLAG(_visibility_object_visible_bit);
                }
                else
                {
                    root->flags &= ~FLAG(_visibility_object_has_widget_bit);
                    root->flags |= FLAG(_visibility_object_visible_bit);
                }
            }
        }
        for (s_visible_clusters *cluster =
                 c_visible_items::m_items.clusters.list_iterator_new(&iterator, c_visible_items::get_cluster_starting_index());
            cluster; cluster = c_visible_items::m_items.clusters.list_iterator_next(&iterator))
        {
            cluster->flags &= ~FLAG(_visibility_collection_render_debug_bit);
            cluster->flags |= FLAG(_visibility_collection_using_region_intersection_bit);
        }
        for (s_visible_instances *instance =
                 c_visible_items::m_items.instances.list_iterator_new(&iterator, c_visible_items::get_instances_starting_index());
            instance; instance = c_visible_items::m_items.instances.list_iterator_next(&iterator))
        {
            instance->flags &= ~FLAG(_visible_item_shadow_casting_bit);
            instance->flags |= FLAG(_visible_item_lit_bit);
        }
    }
    return result;
}
// @address 0x233a20 ?setup_sphere_region@c_visibility_collection@@IAAXXZ
void c_visibility_collection::setup_sphere_region()
{
    s_cluster_reference cluster_references[256];
    s_cluster_reference *refs = cluster_references;
    long count = structure_clusters_in_sphere(m_input->cluster_reference, &m_input->sphere_center,
        m_input->sphere_radius, 256, cluster_references, 0);
    get_sphere_region()->cluster_count = (short)count;
    for (long cluster_index = 0; cluster_index < get_sphere_region()->cluster_count; cluster_index++)
    {
        visibility_cluster *cluster = visibility_collection_region_get_cluster(get_sphere_region(), cluster_index);
        s_cluster_reference reference = refs[cluster_index];
        cluster->cluster_reference = reference;
        cluster->volume_counts[0] = 0;
        get_sphere_region()->cluster_remap_table[cluster_index] = cluster_index;
    }
    visibility_collection_qsort_4byte(get_sphere_region()->cluster_remap_table, get_sphere_region()->cluster_count,
        (bool (*)(long, long, const void *))compare_region_cluster_indices, get_sphere_region());
}
// @address 0x164888 ?compute@c_visibility_collection@@QAAPAV1@W4e_collection_type@@JPBUvisibility_projection@@JPBTreal_point3d@@MJUs_cluster_reference@@JJ@Z
c_visibility_collection *c_visibility_collection::compute(e_collection_type collection_type, long flags,
    const visibility_projection *projections, long projection_count, const real_point3d *sphere_center, float sphere_radius, long intersection_marker_index,
    s_cluster_reference initial_cluster_reference, long user_index, long player_window_index)
{
    unsigned shape = prepare_collection_for_build(flags, collection_type, projections, projection_count, initial_cluster_reference, intersection_marker_index, sphere_center, sphere_radius, user_index, player_window_index);
    for (long i = 0; i < 16; i++)
    {
        long *clear = (long *)(i * 32 + (char *)m_input + offsetof(s_visibility_input, visible_cluster_bitvector));
        long clear_count = 8;
        do
        {
            *clear++ = 0;
        } while (--clear_count != 0);
        signed char *set = (signed char *)(i * 256 + (char *)m_input + offsetof(s_visibility_input, cluster_to_visibility_cluster_lookup));
        long set_count = 256;
        do
        {
            *set++ = -1;
        } while (--set_count != 0);
    }
    switch (shape)
    {
    case _visibility_collection_shape_projections:
        visibility_build_region_from_projections(projection_count, projections, m_input->cluster_reference, m_input->collection_type == _visibility_collection_type_camera,
            &m_input->region, ((unsigned long)m_input->flags >> _visibility_collection_single_cluster_only_bit) & 1);
        break;
    case _visibility_collection_shape_pvs:
        visibility_build_region_from_pvs(projections, initial_cluster_reference, &m_input->region);
        break;
    case _visibility_collection_shape_sphere:
        setup_sphere_region();
        break;
    }
    collect_structure_elements_from_regions();
    collect_objects_and_lights_from_regions();
    return this;
}
