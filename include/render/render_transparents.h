#ifndef RENDER_RENDER_TRANSPARENTS_H
#define RENDER_RENDER_TRANSPARENTS_H

#include "math/real_math_types.h"
#include "memory/static_arrays.h"
#include "cseries/long_sort.h"
#include "render/render_objects_static_lighting.h"
#include "render/views/render_player_view.h"
#include "render/render_objects.h"
#include "render/render_texture_camera.h"

enum e_transparent_sort_method
{
    _transparent_sort_method_bsp = 0,
    _transparent_sort_method_point_qsort,
    _transparent_sort_method_point_plane_qsort,
    k_number_of_transparent_sort_method
};

// Functions defined in tu/graphicslibxbox/render_transparents.cpp that other units call.


// One element of c_transparency_renderer::transparents (c_static_array<s_transparent_types, 1024> in the March
// 2007 build).
struct s_transparent_types
{
    bool use_plane;
    float z_sort;
    real_point3d centroid;
    real_plane3d plane;
    long sort_layer;
    real_point3d anchor_points[9];
    float importance;
    void (*render_callback)(const void *, long);
    const void *user_data;
    long user_context;
};

// The sorted element order (March c_sorter<s_transparent_types, 1024>: get_order_entry, set_count, clear), which
// keeps four spare entries after the order and the element count at +0x808.
template<class t_element, long k_maximum_count>
class c_sorter
{
public:
    __forceinline unsigned short get_count() const { return (unsigned short)m_count; }
    __forceinline unsigned short get_order_entry(long index) const { return (unsigned short)m_order[index]; }
    __forceinline void set_order_entry(long index, unsigned short entry)
    {
      m_order[index] = (short)entry;
      m_count = (short)((long)get_count() > index + 1 ? (long)get_count() : index + 1);
    }
    __forceinline void fill_order(unsigned short count, long first)
    {
      for (long index = 0; index < (count > k_maximum_count ? k_maximum_count : count); index++)
      {
        m_order[index] = (short)(index + first);
      }
      m_count = (short)count;
    }
    __forceinline void sort(bool (*compare)(short, short, const void *), long first)
    {
      long count = get_count() - first;
      if ((unsigned long)count >= 2)
      {
        short *order = &m_order[first];
        templated_sort<short>::qsort(order, count, compare, m_context);
      }
    }

    __forceinline void set_count(long count) { m_count = (short)count; }
    __forceinline void clear() { m_count = 0; }

    short m_order[k_maximum_count + 4];
    short m_count;
    const void *m_context;
};

// One saved transparent count per push_marker (March k_max_number_of_transparency_markers is 6).
struct s_transparency_marker
{
    unsigned short starting_transparent_index;
};

// c_transparency_renderer (render_transparents.obj in the March 2007 build, which also has add_element and sort;
// only the methods some unit calls are listed). The data members are private in March, which names each one; the
// tree's units outside the class reach them through the friends (March's add_element and sort still sit in
// render_objects_static_lighting.cpp and render_player_view.cpp as free functions).
class c_transparency_renderer
{
public:
    static void render(bool depth_test);

    static __forceinline void reset()
    {
        m_current_marker_index = -1;
        m_total_transparent_count = 0;
        transparent_sorted_order.clear();
    }
    static __forceinline void push_marker()
    {
        ++m_current_marker_index;
        m_markers[m_current_marker_index].starting_transparent_index = (unsigned short)m_total_transparent_count;
        transparent_sorted_order.set_count((unsigned short)m_total_transparent_count);
    }
    static __forceinline void pop_marker()
    {
        m_total_transparent_count = m_markers[m_current_marker_index].starting_transparent_index;
        --m_current_marker_index;
        transparent_sorted_order.set_count((unsigned short)m_total_transparent_count);
    }

#ifdef HALO3_64BIT
    static const long k_maximum_transparent_count = 2048;
#else
    static const long k_maximum_transparent_count = 1024;
#endif

private:
    friend void render_player_view_find_transparent_boundary(void *buffer, unsigned short first, unsigned short last,
        unsigned short *boundary);
    friend void render_player_view_sort_transparents();
    friend void ::object_renderer_submit_and_render_sky(unsigned int p0, unsigned int p1);
    friend void ::render_objects_render_transparent_pass(c_player_view *view);
    friend void ::texture_camera_view_render_texture_camera(c_texture_camera_view *view, long view_index);
    friend void render_dispose_from_old_map();
public:
    static long plane_location_testing(unsigned short test_plane_order_index, unsigned short reference_plane_order_index);
    static void sort_plane_and_point(void *transparent_order, unsigned short starting_index, unsigned short ending_index, unsigned short plane_marker, void *splitter, unsigned short max_recursive_level, unsigned short current_recursive_level);
    static __declspec(noalias) bool add_element(const real_point3d *centroid, const real_plane3d *plane, float bias, e_transparent_sort_layer sort_layer, void (*render_callback)(const void *, long), const void *user_data, long user, float radius);
private:
    friend class c_texture_camera_view;

    static long m_current_marker_index;
    static s_transparency_marker m_markers[6];
    static c_static_array<s_transparent_types, k_maximum_transparent_count> transparents;
    static long m_total_transparent_count;
    static c_sorter<s_transparent_types, k_maximum_transparent_count> transparent_sorted_order;
};

// The transparent sort mode: 2 orders a planar transparent against a non-planar one by which side of the plane
// the other lies on.
// @address 0x8e68a8 g_transparent_sort_mode
extern "C" unsigned short g_transparent_sort_mode;

#endif
