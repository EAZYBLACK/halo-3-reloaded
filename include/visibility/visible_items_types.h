#ifndef VISIBILITY_VISIBLE_ITEMS_TYPES_H
#define VISIBILITY_VISIBLE_ITEMS_TYPES_H

#include <stddef.h>
#include "render/render_objects_static_lighting_hierarchy_levels_types.h"
#include "objects/cluster_reference.h"
#include "render/render_object_info.h"

#pragma pack(push, 2)
struct s_visible_object_hierarchy
{
    short flags;
    unsigned short region_cluster_bitvector_start_index;
    long first_visibility_object_index;
    unsigned short visibility_object_index_count;
    union
    {
        struct { s_lod_transparency lod_transparency; short hierarchy_padding; };
        struct { long lod_transparency_word; short hierarchy_word_padding; };
    };
};
#pragma pack(pop)
struct s_visible_object_render_visibility
{
    s_render_object_info info;
    long object_index;
    unsigned long *subpart_bitvector;
    unsigned char flags;
};
template<class T, long capacity> struct c_simple_list
{
    unsigned short m_maximum_count, m_count;
    T data[capacity];
    __forceinline long get_count() { return m_count; }
    __forceinline void set_count(unsigned short value) { m_count = value; }
    __forceinline void clear() { m_count = 0; }
    __forceinline T *list_iterator_next(long *iterator)
    {
        if (*iterator >= m_count - 1)
            return 0;
        return &data[++*iterator];
    }
    __forceinline T *list_iterator_new(long *iterator, long start)
    {
        T *result;
        *iterator = start - 1;
        if (*iterator < m_count - 1)
        {
            ++*iterator;
            result = &data[*iterator];
        }
        else
        {
            *iterator = -1;
            result = 0;
        }
        return result;
    }
    __forceinline long add()
    {
        long result = -1;
        if (m_count < m_maximum_count) result = m_count++;
        return result;
    }
    __forceinline T *list_iterator_next_reset(long *iterator)
    {
        if (*iterator < m_count - 1) return &data[++*iterator];
        *iterator = -1;
        return 0;
    }
    __forceinline T *list_iterator_new_reset(long *iterator, long start)
    {
        *iterator = start - 1;
        return list_iterator_next_reset(iterator);
    }
    __forceinline T &operator[](long index) { return data[index]; }
};

struct s_visible_instance_list
{
    union
    {
        s_cluster_reference cluster_reference;
        struct { signed char bsp_index; unsigned char cluster_index; };
    };
    unsigned short zone_index;
    short instance_list_index;
    unsigned short first_visible_instance_list_instance_index;
    unsigned short visible_instance_list_count;
    unsigned short mesh_index;
};
struct s_visible_instances
{
    short flags;
    unsigned short structure_bsp_instance_index;
    short structure_bsp_index;
    short region_cluster_bitvector_start_index;
    // Collection writes fade alpha; render_structure consumes this byte as lod.
    unsigned char alpha_byte;
    unsigned long *part_bitvector;
};
struct s_visible_clusters
{
    short flags;
    s_cluster_reference cluster_reference;
    short zone_index;
    unsigned short region_cluster_index;
    unsigned short mesh_index;
    unsigned long *part_bitvector;
};

struct s_visible_items
{
    // The list headers below start with their capacities, so hierarchies and objects
    // have no pad members.
    c_simple_list<s_visible_object_hierarchy, 768> root_objects;
    c_simple_list<s_visible_object_render_visibility, 896> objects;
    c_simple_list<s_visible_instance_list, 1024> instance_list;
    c_simple_list<s_visible_instances, 1152> instances;
    c_simple_list<s_visible_clusters, 348> clusters;
    c_simple_list<long, 50> lights;
    c_simple_list<long, 6> skies;
    long visible_subpart_bitvector[512];
    unsigned short visible_subpart_bitvector_count;
    unsigned short visiblity_region_cluster_bitvector_count;
    unsigned long visibility_region_cluster_bitvector[512][4];
};

typedef char visible_hierarchy_size[(sizeof(s_visible_object_hierarchy) == 0x10) ? 1 : -1];
typedef char visible_hierarchy_lod_transparency_offset[(offsetof(s_visible_object_hierarchy, lod_transparency) == 0xa) ? 1 : -1];
typedef char visible_object_size[(sizeof(void *) != 4 || ((sizeof(s_visible_object_render_visibility) == 0x58))) ? 1 : -1];
typedef char visible_object_index_offset[(sizeof(void *) != 4 || offsetof(s_visible_object_render_visibility, object_index) == 0x4c) ? 1 : -1];
typedef char visible_object_flags_offset[(sizeof(void *) != 4 || offsetof(s_visible_object_render_visibility, flags) == 0x54) ? 1 : -1];
typedef char visible_objects_offset[(sizeof(void *) != 4 || offsetof(s_visible_items, objects) == 12292) ? 1 : -1];
typedef char visible_lights_offset[(sizeof(void *) != 4 || offsetof(s_visible_items, lights) == 0x1f1d4) ? 1 : -1];
typedef char visible_skies_offset[(sizeof(void *) != 4 || offsetof(s_visible_items, skies) == 0x1f2a0) ? 1 : -1];
typedef char visible_instances_offset[(sizeof(void *) != 4 || offsetof(s_visible_items, instances) == 103436) ? 1 : -1];
typedef char visible_instance_size[(sizeof(void *) != 4 || sizeof(s_visible_instances) == 0x10) ? 1 : -1];
typedef char visible_instance_parts_offset[(sizeof(void *) != 4 || offsetof(s_visible_instances, part_bitvector) == 0xc) ? 1 : -1];
typedef char visible_cluster_size[(sizeof(void *) != 4 || sizeof(s_visible_clusters) == 0x10) ? 1 : -1];
typedef char visible_cluster_parts_offset[(sizeof(void *) != 4 || offsetof(s_visible_clusters, part_bitvector) == 0xc) ? 1 : -1];
typedef char visible_region_bitvectors_offset[(sizeof(void *) != 4 || offsetof(s_visible_items, visibility_region_cluster_bitvector) == 0x1fac0) ? 1 : -1];

#endif // VISIBILITY_VISIBLE_ITEMS_TYPES_H
