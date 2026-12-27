#ifndef RENDER_VIEWS_WORLD_VIEW_TYPES_H
#define RENDER_VIEWS_WORLD_VIEW_TYPES_H

#include "render/render_camera_types.h"
#include "objects/cluster_reference.h"
#include "render/render_view.h"
#include "camera/observer_depth_of_field_types.h"
#include "render/render_simple_lights.h"
#include "render/camera_fx_values.h"

#include "render/render_game_state.h"

#include "render/views/patchy_fog.h"
#include "visibility/visibility_projection_types.h"
struct light_geometry;
struct light_state;
struct D3DSurface;

#include "render/views/world_view.h"

class c_lights_view : public c_world_view {
public:
    static long g_gel_bitmap_index;
    void clear_simple_light_draw_list();
    __forceinline void build_simple_light_draw_list(long window, const float &scale);
    __forceinline void submit_simple_light_draw_list_to_shader() { c_lights_view::submit_light_draw_list_to_shader(simple_light_data,
        m_simple_light_count); }
 static void initialize_simple_light(s_simple_light *,real_point3d,real_rgb_color,float,float,real_vector3d,float,float,float);
public:
  virtual void render() {}
  virtual void render_setup();
  virtual void compute_visibility();
  virtual void render_submit_visibility();
    public: void setup_clip_planes(void);
    public: void compute_visibility(long light_index, light_geometry *geometry);
    public: bool setup_shadow_camera_and_projection(light_state *, light_geometry *, long, long);
    public: void submit_visibility_and_render(long light_index, float light_intensity_scale, light_geometry *geometry);
    static void submit_light_draw_list_to_shader(const float *light_array,long light_count);
    void fade_and_process_highest_priority_visible_lights(long user_index, long player_window_index, long desired_light_count, unsigned char cpu_lights, unsigned char gpu_lights, float global_light_intensity_scale, void (*process_light_callback)(int, int, float, void *));
public:
  D3DSurface *render_target0, *render_target1, *depth_stencil;
  visibility_projection visibility_projections[6];
  short projection_count;
  /* implicit padding keeps texture_matrix aligned */
  float texture_projection_matrix[16];
  bool light_orthogonal;
  float light_near_width, light_near_height, light_near_depth, light_far_depth;
  long shadow_res_x;
  long shadow_res_y;
  long m_user_index;
public:
  long m_simple_light_count;
  s_simple_light m_local_light;
  union { s_simple_light m_simple_lights[16]; float simple_light_data[320]; };
  float exposure;
};


typedef char verified_lights_size[(sizeof(void *) != 4 || ((sizeof(c_lights_view) == 0x1590))) ? 1 : -1];
typedef char verified_lights_user[(sizeof(void *) != 4 || ((offsetof(c_lights_view, m_user_index) == 0x1030))) ? 1 : -1];
typedef char verified_lights_data[(sizeof(void *) != 4 || ((offsetof(c_lights_view, simple_light_data) == 0x1088))) ? 1 : -1];

#endif
