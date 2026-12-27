#ifndef ANIMATIONS_ANIMATION_SEARCH_PATH_ITERATOR_H
#define ANIMATIONS_ANIMATION_SEARCH_PATH_ITERATOR_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"
#include "animations/animation_id.h"
struct animation_aiming_screen_bounds;
#include "animations/animation_definition_types.h"
#include "cseries/cseries.h"

enum e_foot_tracking_defaults
{
    _foot_tracking_default_off = 0,
    _foot_tracking_default_on,
    k_total_foot_tracking_defaults
};

enum e_foot_tracking_state;
class ik_point_iterator;
class c_model_animation_tag_resource_member;
struct animation_graph_node;
struct render_model_definition;
class c_animation_data;
struct real_matrix4x3;

class c_model_animation_graph {
public:
  const c_model_animation *get_animation(c_animation_id animation_id) const;
  // match: 0x130578: noalias keeps default_transition in r15 for a direct epilogue store; without it the value is reloaded from the stack (gprlr_16)
  __declspec(noalias) c_animation_id find_transition(long mode_name, long weapon_class_name, long weapon_name, long action_name, char src_index_a, char src_index_b,
      long dest_mode, long dest_action, char dest_index_a, char dest_index_b, char transition_type) const;
  void get_graph_and_animation(c_animation_id animation_id, const c_model_animation_graph **graph_out, const c_model_animation **animation_out) const;
  static __forceinline void get_animation_root_orientation(
      long graph_index, c_animation_id animation_id, float animation_time, const render_model_definition *render_model,
      real_orientation *orientation);
  static void get_animation_root_velocity(long graph_index, c_animation_id animation_id, float animation_time, float playback_rate,
      const render_model_definition *render_model, real_vector3d *velocity);
  __forceinline const c_animation_mode *find_mode(long name) const
  // contents:
  {
    return (const c_animation_mode *)find_named_block_entry_with_size(&m_modes, name, sizeof(c_animation_mode));
  }
  __forceinline const c_model_animation_graph *get_inherited_graph(long index) const;
  __forceinline const c_model_animation *get_local_animation(long index) const;
  __forceinline const animation_aiming_screen_bounds *get_local_blend_screen_bounds(long index) const;
  const c_weapon_class *find_weapon_class(long mode, long weapon_class) const;
  bool find_next_mode_ik_point(ik_point_iterator *iterator) const;
  bool find_next_weapon_ik_point(ik_point_iterator *iterator) const;
  bool animation_contains_movement_data(c_animation_id animation_id) const;
  __forceinline const c_model_animation_tag_resource_member *get_resource_group_member(c_animation_id animation_id) const;
  e_foot_tracking_state find_foot_tracking_default_state(long foot_index, long mode_name) const;
  // match: 0x2a1548: without noalias the two find_animation results in reset_facial_animation_channels spill at 84/88 instead of 80/84
  __declspec(noalias) c_animation_id find_animation(long name) const;
  c_animation_id find_action(long mode_name, long weapon_class_name, long weapon_name, long action_name, long *actual_mode_name, long *actual_weapon_class_name, long *actual_weapon_type_name) const;
  c_animation_id find_overlay(long mode_name, long weapon_class_name, long weapon_name, long overlay_name, long *actual_mode_name, long *actual_weapon_class_name, long *actual_weapon_type_name) const;
  c_animation_id find_damage_animation(long mode_name, long weapon_class_name, long weapon_name, long damage_name, long direction, long region,
      long *actual_mode_name, long *actual_weapon_class_name, long *actual_weapon_type_name) const;
  const animation_aiming_screen_bounds *get_blend_screen_bounds(c_animation_id animation_id) const;
  bool get_animation_data(c_animation_id animation_id, c_animation_data *animation_data) const;
  bool get_local_animation_data(const c_model_animation *animation, c_animation_data *animation_data) const;
  // match: 0x312760: __restrict on matrices keeps the shipped PIAU mangling; plain pointers emit PAU and miss the @address name
  void node_matrices_from_orientations_with_gun_hand_swap(real_matrix4x3 *__restrict matrices,
      // match: 0x312760: __restrict on orientations/base keeps the shipped PIBU mangling; plain pointers emit PBU and miss the @address name
      const real_orientation *__restrict orientations, const real_matrix4x3 *__restrict base_matrices, long weapon_root_index,
      long opposite_hand_node_index) const;
private:
  const c_model_animation_tag_resource_member *get_local_resource_group_member(long group_index, long member_index) const;
  // match: 0x3126b8: __restrict on matrices keeps the shipped PIAU mangling; plain pointers emit PAU and miss the @address name
  void internal_node_matrices_from_orientations(long start_index, long count, real_matrix4x3 *__restrict matrices,
      // match: 0x3126b8: __restrict on orientations/base keeps the shipped PIBU mangling; plain pointers emit PBU and miss the @address name
      const real_orientation *__restrict orientations, const real_matrix4x3 *__restrict base_matrices) const;
public:
  __forceinline const animation_graph_node *get_node(long node_index) const;
  __forceinline short get_node_count() const { return (short)m_node_list.count; }
  __forceinline void node_matrices_from_orientations(real_matrix4x3 *out_node_matrices,
      const real_orientation *node_orientations, const real_matrix4x3 *root_matrix) const
  {
    internal_node_matrices_from_orientations(0, m_node_list.count, out_node_matrices, node_orientations, root_matrix);
  }
  // definitions:
  s_tag_reference m_parent_tag_reference;
  unsigned char m_inheritance_flags;
  unsigned char m_private_flags;
  short m_compression_codec_version;
  s_tag_block m_node_list;
  s_tag_block m_sound_references;
  s_tag_block m_effect_references;
  s_tag_block m_blend_screens;
  s_tag_block m_foot_markers;
  s_tag_block m_animations;
  // contents:
  s_tag_block m_modes;
  s_tag_block m_suspensions;
  s_tag_block m_object_overlays;
  // runtime data:
  s_tag_block m_inheritance_block;
  s_tag_block m_weapon_block;
  c_static_flags<255> arm_bit_vectors[2];
  s_tag_data m_error_report;
  s_tag_block m_additional_node_data;
  s_tag_block m_resource_groups;
};

#if defined(_M_PPCBE) || defined(_XBOX)
typedef char weapon_type_size[(sizeof(c_weapon_type) == 52) ? 1 : -1];
typedef char weapon_class_size[(sizeof(c_weapon_class) == 28) ? 1 : -1];
typedef char animation_mode_size[(sizeof(c_animation_mode) == 40) ? 1 : -1];
typedef char model_animation_size[(sizeof(c_model_animation) == 0x88) ? 1 : -1];
typedef char animation_graph_nodes_offset[(offsetof(c_model_animation_graph, m_node_list) == 0x14) ? 1 : -1];
typedef char animation_graph_modes_offset[(offsetof(c_model_animation_graph, m_modes) == 0x5c) ? 1 : -1];
typedef char animation_graph_inheritence_offset[(offsetof(c_model_animation_graph, m_inheritance_block) == 0x80) ? 1 : -1];
typedef char animation_graph_arm_bit_vectors_offset[(offsetof(c_model_animation_graph, arm_bit_vectors) == 0x98) ? 1 : -1];
typedef char animation_graph_additional_node_data_offset[(offsetof(c_model_animation_graph, m_additional_node_data) == 0xec) ? 1 : -1];
typedef char animation_graph_resource_groups_offset[(offsetof(c_model_animation_graph, m_resource_groups) == 0xf8) ? 1 : -1];
typedef char model_playback_flags_offset[(offsetof(c_model_animation, playback_flags) == 0xa) ? 1 : -1];
typedef char animation_search_path_iterator_size[(sizeof(void *) != 4 || (sizeof(c_animation_search_path_iterator) == 28)) ? 1 : -1];
#endif

#endif // ANIMATIONS_ANIMATION_SEARCH_PATH_ITERATOR_H
