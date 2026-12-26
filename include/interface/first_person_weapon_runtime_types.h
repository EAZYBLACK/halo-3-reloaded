#ifndef INTERFACE_FIRST_PERSON_WEAPON_RUNTIME_TYPES_H
#define INTERFACE_FIRST_PERSON_WEAPON_RUNTIME_TYPES_H

#include "cseries/cseries.h"
#include "animations/animation_manager.h"
#include "animations/animation_id.h"
#include "animations/animation_search_path_iterator.h"
#include "math/matrix_math_types.h"
#include <stddef.h>

typedef c_animation_id fpw_animation_id;
class c_model_animation;
class c_model_animation_graph;
template <long k_maximum_count> class c_static_flags;
class ik_point_iterator;
#include "animations/animation_search_path_iterator.h"
struct fpw_manager {
 __forceinline bool paused() const { return playback_flags.test(_animation_manager_pause_animation); }
 __forceinline void pause_playback(bool paused) { playback_flags.set(_animation_manager_pause_animation, paused); }
 c_animation_channel channels[2];
 float elapsed, duration;
 short type, control_flags;
 long board, model, graph;
 union
 {
     unsigned short flags;
     c_flags_no_init<long, unsigned short, 16> playback_flags;
 };
 short counter;
 s_animation_goal_settings current, previous;
 // Same bytes as c_animation_manager::m_transition_delta: first_person_weapons.cpp
 // calls c_animation_manager methods on this struct, and they read these 12 bytes as that field.
 real_vector3d transition_translation;
 __forceinline void reset_state_channels(){channels[0].reset(); channels[1].reset(); flags&=~FLAG(_animation_manager_valid_goals_underway);}
 __forceinline void initialize(long model_index,long board_index){
  model=model_index;
  (&channels[0])->initialize(); (&channels[1])->initialize();
  c_interpolator_control *control=(c_interpolator_control *)&elapsed; flags=0;counter=0;graph=-1;control->disable();
  current.mode=-1;current.state=-1;current.weapon_class=-1;current.weapon_type=-1;
  board=board_index;previous=current;
 }
};
// bits of fpw_weapon::flags
enum e_first_person_weapon_data_flags
{
    _weapon_attached_bit = 0,
    _weapon_visible_bit,
    _weapon_node_table_valid_bit,
    _arm_node_table_valid_bit,
    _first_person_camera_matrix_ready_bit
};

struct fpw_weapon {
 __forceinline const long *get_object_indices() const { return attachment; }
 __forceinline long get_weapon_class() const { const long *indices = get_object_indices(); BLAM_ASSUME(indices != NULL); return indices[3]; }
 unsigned long flags; long attachment[10];fpw_manager animation_manager;c_animation_channel extra_channels[2];fpw_animation_id ids[3];
 float firing_push_back;
 float firing_push_back_velocity;
 short ticks_idle;
 short ticks_until_pose;
 short ticks_until_predict;
 short ticks_until_automatic_firing_may_stop;
 long weapon_node_remapping_table_count, hands_node_remapping_table_count;
 long weapon_node_remapping_table[64], hands_node_remapping_table[64];
 long hands_matrix_remapping_table[64];
 short weapon_root_node_index, opposite_hand_node_index;
 long node_orientations_count;
 long node_matrices_count;
 real_matrix4x3 node_matrices[64];
 long camera_control_node;
 real_matrix4x3 camera_control_offset_matrix;
 long current_sound_index, current_sound_state, pending_state;
 bool pending_reset_sounds;
 char end[3];
};
struct fpw_transition {unsigned short current,previous,count,elapsed;char pad;unsigned char flags;char end[2];};
// bits of fpw_first_person::flags
enum e_first_person_weapon_flags
{
    _first_person_facing_valid_bit = 0,
    _first_person_node_orientations_valid_bit,
    _first_person_attachment_suspended_bit,
    _first_person_attachment_pending_bit,
    _first_person_lowering_weapon_bit,
    _first_person_raising_weapon_bit,
    _first_person_weapon_lowered_bit,
    _first_person_waiting_for_custom_animation_bit,
    _first_person_waiting_for_scripting_bit,
    _first_person_waiting_for_claw_bit
};

struct fpw_first_person {
long flags;long unit_index;long object_indices[10];fpw_weapon weapons[2];float elapsed,duration;short type,control_flags;char camera_transition[12];
 float movement_yaw, movement_pitch;
 float movement_yaw_velocity, movement_pitch_velocity;
 float turn_yaw, turn_pitch;
 float turn_yaw_velocity, turn_pitch_velocity;
 union
 {
     real_euler_angles2d facing_angles;
     struct
     {
         float facing_yaw, aim_pitch;
     };
 };
 real_euler_angles2d facing_delta;
 real_matrix4x3 camera_matrix;long unknown_index,unknown_index2;fpw_animation_id id;
};

STATIC_ASSERT(sizeof(fpw_weapon) == 0x11bc, first_person_weapon_runtime_size);
STATIC_ASSERT(sizeof(fpw_first_person) == 0x2430, first_person_runtime_size);
STATIC_ASSERT(offsetof(fpw_weapon, attachment) == 4, first_person_weapon_objects_offset);
STATIC_ASSERT(offsetof(fpw_first_person, weapons) == 0x30, first_person_runtime_weapons_offset);

#endif
