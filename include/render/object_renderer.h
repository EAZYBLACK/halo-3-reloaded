#ifndef RENDER_OBJECT_RENDERER_H
#define RENDER_OBJECT_RENDERER_H

#include "rasterizer/rasterizer.h"
#include "render_methods/render_method_definitions.h"

struct s_render_geometry;
struct s_mesh;
struct s_part;
struct s_object_render_context;
struct s_context_mesh_part;
struct s_visible_object_render_visibility;
struct render_lighting;
struct s_render_object_info;
union real_point3d;

class c_object_renderer {
public:
  static void render_active_camo_object_context(const void *context, long active_camo_value);
  static void submit_object_attachments(long, long);
  static long add_object_render_context(void);
  static bool add_transparent_mesh_part(const s_render_geometry *render_geometry, const s_mesh *mesh, const s_part *part, long p3, long p4,
      const s_object_render_context *context, long p6, real_point3d *point, bool p8, unsigned char p9, void (*p10)(const void *, long));
  static void pop_marker(void);
  static void render_albedo(long p1);
  static void render_unattached_widgets(e_entry_point entry_point);
  static void render_object_contexts(e_entry_point entry_point, long p1);
  static void render_object_widgets(e_entry_point entry_point);
  static void render_lights(e_entry_point entry_point);
  static void render_shadows_generate(c_rasterizer::e_z_buffer_mode z_buffer_mode);
  static void submit_visibility(long render);
  static void setup_shared_state_for_mesh_part(s_context_mesh_part *part, bool allow_redundant_state_filtering);
  static void render_object_context_instances(
      s_context_mesh_part *part, e_entry_point entry_point, unsigned long *instance_mask, long stencil_index, long flags);
  static long add_context_mesh_part(s_object_render_context *render_context, s_render_object_info *info, unsigned long *subpart_bitvector,
      long mesh_index, long part_index, long region_index, long render_method_index, long render_mask_flags);
  static void submit_object_mesh_parts(s_object_render_context *render_context, s_visible_object_render_visibility *visibility_object,
      long render_mask_flags, bool submit_transparents, bool submit_for_shield_impact, bool is_first_person);
  static void submit_object_mesh_parts_for_active_camo(s_object_render_context *render_context,
      s_visible_object_render_visibility *visibility_object, bool submit_for_shield_impact, bool is_first_person);
  static void submit_object_instances(s_object_render_context *render_context, s_visible_object_render_visibility *visibility_object,
      long render_mask_flags);
  static void submit_object_hierarchy(long visibility_object_index, long visibility_object_count, long lod_transparency,
      long render_mask_flags, unsigned long submit_visibility_flags);
  static void submit_object_hierarchy_recursive(long *current_visibility_object_index, long *remaining_visibility_object_count,
      long render_mask_flags, s_object_render_context *render_context, long parent_active_camo_amount, unsigned long submit_visibility_flags,
      unsigned long *object_hierarchy_traits);
  static void submit_object_hierarchy_for_special_traits_recursive(long *current_visibility_object_index,
      long *remaining_visibility_object_count, long render_mask_flags, const render_lighting *root_object_lighting, long lod_transparency,
      long parent_active_camo_amount, const real_point3d *parent_origin, unsigned long submit_visibility_flags);
  static void render_object_context(long object_context_index, e_entry_point entry_point, long mesh_part_mask,
      bool reset_blend_modes_per_mesh_part_for_active_camo);
  static void render_object_context_mesh_part(s_context_mesh_part *mesh_part, e_entry_point entry_point, long mesh_part_mask,
      bool possible_redundant_skinning_mesh_constant_update);
  static void render_transparent_object_mesh_part(const void *user_data, long user_context);
  static void render_shield_impact_mesh_part(const void *user_data, long user_context);
  static void render_static_lighting(long p1);
};

#endif // RENDER_OBJECT_RENDERER_H
