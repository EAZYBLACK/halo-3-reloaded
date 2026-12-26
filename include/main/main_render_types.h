#ifndef MAIN_MAIN_RENDER_TYPES_H
#define MAIN_MAIN_RENDER_TYPES_H

#include <stddef.h>
#include "math/real_math_types.h"

struct s_observer_result;

struct pregame_frame_definition
{
    real_rgb_color background;
    real_rgb_color text;
    real_rgb_color shadow;
};

typedef char main_render_pregame_frame_colors_size[(sizeof(pregame_frame_definition) == 0x24) ? 1 : -1];

enum e_main_pregame_frame
{
    _main_pregame_frame_none = 0,
    _main_pregame_frame_normal,
    _main_pregame_frame_loading_debug,
    _main_pregame_frame_cache_loading,
    _main_pregame_frame_crash_uploading,
    _main_pregame_frame_crash_done,
    _main_pregame_frame_upload,
    _main_pregame_frame_out_of_sync,
    _main_pregame_frame_loading_screen,
    k_main_pregame_frame_count
};

// values of c_player_render_camera_iterator::m_window_arrangement
enum
{
    _render_player_window_arrangement_single = 0,
    _render_player_window_arrangement_multiple_vertical,
    _render_player_window_arrangement_multiple_horizontal,
    k_render_player_window_arrangement_count
};

// March main_render.cpp: render camera and PVS iteration interfaces.
class c_player_render_camera_iterator {
public:
    c_player_render_camera_iterator();
    long m_window_count;
    long m_window_arrangement;
    long m_next_window_index;
    long m_current_user_index;
    const s_observer_result *m_current_observer_result;
public:
    bool next();
    __forceinline long get_window_count() const { return m_window_count; }
    __forceinline long get_window_arrangement() const { return m_window_arrangement; }
    __forceinline long get_user_index() const { return m_current_user_index; }
    __forceinline const s_observer_result *get_observer_result() const { return m_current_observer_result; }
};
class c_pvs_cluster_iterator {
    unsigned long *bit_vectors[16];
    long bit_vector_counts[16];
    long m_current_bsp_index;
    long m_current_cluster_index;
    bool valid_cluster_reference() const;
    bool visible_cluster_reference() const;
    __forceinline bool go_to_next_cluster();
public:
    bool next();
    __forceinline long get_structure_bsp_index() const { return m_current_bsp_index; }
    __forceinline long get_cluster_index() const { return m_current_cluster_index; }
    __forceinline long get_cluster_count(long structure_bsp_index) const { return bit_vector_counts[structure_bsp_index]; }
    __forceinline void reset() { m_current_bsp_index = 0; m_current_cluster_index = -1; }
};

typedef char main_render_camera_iterator_size[(sizeof(void *) != 4 || ((sizeof(c_player_render_camera_iterator) == 0x14))) ? 1 : -1];
typedef char main_render_camera_arrangement_offset[(offsetof(c_player_render_camera_iterator, m_window_arrangement) == 4) ? 1 : -1];
typedef char main_render_camera_next_window_offset[(offsetof(c_player_render_camera_iterator, m_next_window_index) == 8) ? 1 : -1];
typedef char main_render_camera_user_offset[(offsetof(c_player_render_camera_iterator, m_current_user_index) == 12) ? 1 : -1];
typedef char main_render_camera_observer_offset[(offsetof(c_player_render_camera_iterator, m_current_observer_result) == 16) ? 1 : -1];
typedef char main_render_pvs_iterator_size[(sizeof(void *) != 4 || ((sizeof(c_pvs_cluster_iterator) == 0x88))) ? 1 : -1];

#endif
