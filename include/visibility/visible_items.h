#ifndef VISIBILITY_VISIBLE_ITEMS_H
#define VISIBILITY_VISIBLE_ITEMS_H

#include "visibility/visible_items_types.h"

// The marker stack and interface owned by visibility_collection.cpp.
// March visibility_collection records attest these shared method names.
class c_visible_items
{
public:
    static s_visible_items m_items;
    static __forceinline s_visible_items &get_global_items() { return m_items; }
    static __forceinline long get_camera_root_objects_count()
    {
        if (m_marker_count == 0)
            return m_items.root_objects.get_count();
        return m_markers[1].root_objects_count;
    }
    static __forceinline long get_camera_instances_count()
    {
        if (m_marker_count == 0)
            return m_items.instances.get_count();
        return m_markers[1].instances_count;
    }
    static void clear_all();
    static void push_marker();
    static void pop_marker();
    static __forceinline void clear();
    static __forceinline unsigned short get_root_objects_starting_index() { return m_markers[m_marker_count].root_objects_count; }
    static __forceinline unsigned short get_objects_starting_index() { return m_markers[m_marker_count].objects_count; }
    static __forceinline unsigned short get_cluster_starting_index() { return m_markers[m_marker_count].cluster_count; }
    static __forceinline unsigned short get_instance_list_starting_index() { return m_markers[m_marker_count].instance_list_count; }
    static __forceinline unsigned short get_instances_starting_index() { return m_markers[m_marker_count].instances_count; }
    static __forceinline unsigned short get_light_starting_index() { return m_markers[m_marker_count].light_count; }
    static __forceinline long get_marker_index() { return m_marker_count; }
private:
    struct s_marker_indices
    {
        unsigned short root_objects_count;
        unsigned short objects_count, instance_list_count, instances_count, cluster_count, light_count;
        unsigned short visible_subpart_bitvector_count, visibility_region_cluster_bitvector_count, sky_count;
    };
    // Six collection markers; the marker count indexes this stack.
    static s_marker_indices m_markers[6];
    static long m_marker_count;
};

#endif // VISIBILITY_VISIBLE_ITEMS_H
