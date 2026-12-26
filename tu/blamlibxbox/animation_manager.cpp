// blamlibxbox/animation_manager.obj: from the records 0xc0cc8 0xd63a0 0xd6d80 0xd6f50 0xdba18 0xdcd80 0xdf7d8 0xe1ce8 0xe84a8 0xe8710 0xe9298 0xed108 0xed738 0xedf58 0x101f40 0x102318 0x102a20 0x102ac0 0x10a968 0x110730 0x11a238 0x1205d0 0x1206a0 0x120b80 0x120f60 0x1213a0 0x1215c8 0x121648 0x121790 0x121910 0x122200 0x1d38f0 0x28e078 0x28e0e0 0x28e1a8 0x28e350 0x28e4c8 0x28e698 0x28e6f8 0x28e7a8 0x28e838 0x28e8c0 0x28e980 0x28eb20 0x28ebc8 0x28ec88 0x28ed80 0x28ee88 0x28ef18 0x28ef98 0x28eff0 0x28f050 0x28f1a8 0x28f240 0x28f788 0x28f938 0x28fa80 0x28fb38 0x28ff10 0x28ffa0 0x31e108 0x3482c0
#include "tag_files/string_ids.h"
#include "animations/animation_manager_queries.h"
#include "math/real_math_constants.h"
#include "animations/animation_manager_storage.h"
#include "animations/animation_node_flags.h"
#include "math/real_math_types.h"
#include "animations/animation_state_change_settings.h"
#include "tag_files/tag_types.h"
#include "objects/object_types.h"
#include "objects/object_datum.h"
#include "animations/animation_id.h"
#include "game/game_types.h"
#include "memory/static_arrays.h"
#include <stdlib.h>
#include <math.h>
#include "objects/objects.h"
#include "animations/animation_definitions.h"
#include "animations/animation_search_path_iterator.h"
#include "scenario/scenario_map_variant.h"
#include "animations/animation_manager.h"
#include "game/map_variant.h"
#include "animations/mixing_board/channels/animation_channel.h"
#include "animations/mixing_board/mixing_board.h"
#include "animations/mixing_board/mixing_board_slider.h"
#include "objects/multiplayer_object_types.h"
#include "units/slider_movement_pattern_types.h"
#include "motor/mixing_board_component_types.h"
#include "units/slider_target_position_types.h"
#include "animations/mixing_board/mixing_board_definition.h"
#include "animations/mixing_board/mixing_board_slider_types.h"
#include "animations/animation_codec_flags.h"
#include "animations/suspension_animation_iterator.h"
#include "animations/mixing_board/channels/auxilary_channel.h"
#include "cseries/crt_xdk.h"
#include "animations/mixing_board/channels/facial_animation_channel_types.h"
#include "animations/mixing_board/channels/aiming_channel.h"
#include "tag_files/tag_groups.h"
#include "animations/animation_definition_types.h"
#include "memory/tls_globals.h"
#include "memory/datum_index.h"
#include "cseries/cseries.h"
#include "models/model_types.h"
#include "animations/animation_manager_mixing_board_inline.h"
#include "animations/ik_point_iterator.h"
#include "units/bipeds.h"
#include "units/giants.h"
#include "units/unit_animation.h"
#include "units/motor_enums.h"

// @address 0x22578 k_real_zero_storage
// @address 0x22e1c k_real_half_pool
// @address 0x3b08c k_real_math_zero_vector3d_storage
// @flags /TP /O2 /Oc /Ob1
// Checker symbol hint for this const member: update_animation_channel_on_graph_change() {
// @address 0x310798 ?jump_to_last_frame_and_stop@c_animation_channel@@QAAXXZ
// @address 0xf86a8 ?find_named_block_entry_with_size@@YAPAXPBUs_tag_block@@JJ@Z
// @address 0xe6248 ?update@c_interpolator_control@@QAA_NXZ
// @address 0xf8738 ?find_action@c_model_animation_graph@@QBA?AVc_animation_id@@JJJJPAJ00@Z
// @address 0x3122f8 ?find_weapon_class@c_model_animation_graph@@QBAPBVc_weapon_class@@JJ@Z
// @address 0xece18 ?paused@c_animation_channel@@QBA_NXZ
// @address 0x7bd4a0 ?g_mixing_board_definition_list@@3PAVc_mixing_board_definition@@A
#if !defined(_XBOX) || defined(__clang__)
// The Xbox image fills this list at startup with the dynamic initializer 0x708c00 (stores, three fill loops and one
// memset); other compilers take the same contents as a constant initializer.
c_mixing_board_definition g_mixing_board_definition_list[3] = {
    {
        "biped_mixing_board_definition", 0x304,
        biped_setup_mixing_board, biped_reset_interpolators, biped_locate_auxilary_animations,
        { { 0x0, 8 }, { 0x60, 3 }, { 0xfc, 7 }, { 0x1a4, 5 }, { 0x2a8, 1 } },
        {
            { "aim_on", "look_on", "overlay_on", "weapon_down", "use_look_down", "weapon_ik", "mode_ik", "pendulum_on" },
            { "primary", "secondary", "overlay" },
            { "accel_x", "accel_y", "accel_z", "offset_1", "offset_2", "grip_1", "grip_2" },
            { "weapon_up", "weapon_down", "look", "look_wpn_dn", "pendulum" },
            { "facial" },
        },
    },
    {
        "vehicle_mixing_board_definition", 0x1f0,
        unit_animation_setup_mixing_board, unit_animation_reset_interpolators, unit_animation_locate_auxilary_animations,
        { { 0x0, 5 }, { 0x3c, 3 }, { 0xd8, 3 }, { 0x120, 4 }, { 0x0, 0 } },
        {
            { "aim_on", "look_on", "overlay_on", "weapon_down", "use_look_down" },
            { "primary", "secondary", "overlay" },
            { "accel_x", "accel_y", "accel_z" },
            { "weapon_up", "weapon_down", "look", "look_wpn_dn" },
            { "" },
        },
    },
    {
        "giant_mixing_board_definition", 0x254,
        giant_animation_setup_mixing_board, unit_animation_reset_interpolators, giant_locate_auxilary_animations,
        { { 0x0, 9 }, { 0x6c, 4 }, { 0x13c, 3 }, { 0x184, 4 }, { 0x0, 0 } },
        {
            { "aim_on", "look_on", "overlay_on", "weapon_down", "use_look_down", "giant_speed", "buckle", "buckle_overlay" },
            { "primary", "secondary", "overlay", "buckle_overlay", "buckle_overlay_max" },
            { "accel_x", "accel_y", "accel_z" },
            { "weapon_up", "weapon_down", "look", "look_wpn_dn" },
            { "" },
        },
    },
};
#endif
// @address 0x12a100 ?state_channel_finished@c_animation_manager@@QBA_NXZ
// @address 0x310cb0 ?contains_motion_data@c_animation_channel@@QBA_NXZ
// @address 0x312358 ?find_damage_animation@c_model_animation_graph@@QBA?AVc_animation_id@@JJJJJJPAJ00@Z
// @address 0x312fb8 ?reset_mixing_board@@YAXPAVc_animation_manager@@JPBVc_mixing_board_definition@@@Z
// @address 0xeb2b8 ??0c_animation_channel@@QAA@XZ
// @address 0xecb60 ??0c_animation_channel_settings@@QAA@XZ
// @address 0x311aa0 ?animation_allows_interpolation_out@c_channel_base@@QBA_NXZ
// @address 0x3125d0 ?find_animation@c_model_animation_graph@@QBA?AVc_animation_id@@J@Z
// @address 0x131388 ?find_overlay@c_model_animation_graph@@QBA?AVc_animation_id@@JJJJPAJ00@Z
// @address 0x310dc0 ?get_motion_data@c_animation_channel@@QBAXPATreal_vector3d@@PAM@Z
// @address 0x130d60 ?object_start_interpolation@@YA_NJM@Z
// @address 0xef6a0 ?playing@c_animation_channel@@QBA_NXZ
// @address 0x1121e0 ?recommend_state_change@c_animation_manager@@QBA_NJJJJJKPAUs_animation_state_change_settings@@@Z
// @address 0xfd5f0 ?setup_channel@c_animation_channel@@AAA_NPBVc_animation_channel_settings@@@Z
// @address 0xecc40 ?get_channel_settings@c_animation_channel@@QBAXPAVc_animation_channel_settings@@@Z
// @address 0xfd7c0 ?setup_channel_base@c_channel_base@@IAA_NPBVc_base_channel_settings@@@Z
// @address 0xeb378 ?reset@c_animation_channel@@QAAXXZ
// @address 0x130858 ?find_transition@c_model_animation_graph@@QBA?AVc_animation_id@@JJJJDDJJDDD@Z

// Return the chained mixing-board slider value.
class c_model_animation;
struct s_animation_goal_settings;

struct label_remap {
    int placed_object_name;
    int replacement;
};


struct render_model_definition;
struct real_orientation;

class c_model_animation;
class c_model_animation_graph;
struct c_compact_auxilary_channel_settings : public c_base_channel_settings {
 float m_yaw;
};

struct s_matched_animation_state {
    long state_a;
    long state_b;
};

struct s_channel_limits {
 float negative_yaw_delta; float positive_yaw_delta; short negative_yaw_frame_count; short positive_yaw_frame_count;
 float negative_pitch_delta; float positive_pitch_delta; short negative_pitch_frame_count; short positive_pitch_frame_count;
};

// values of object_overlay_iterator::mode
enum
{
    _object_overlay_mode_frame = 0,
    _object_overlay_mode_scale,
    NUMBER_OF_OBJECT_OVERLAY_MODES
};

struct object_overlay_iterator {
 __forceinline object_overlay_iterator() : object_function_reference(0), mode(-1), subgraph(-1) {}
 c_animation_id animation_id;
 long object_function_reference;
 short mode;
 short subgraph;
};

class c_animation_channel;
class c_animation_manager;
class c_animation_channel_settings;
static __forceinline bool animation_manager_setup_on_graph_change(
    const c_animation_manager *manager, c_animation_channel *channel, c_animation_channel_settings *settings);
class c_base_channel_settings;
class c_auxilary_channel;
struct s_animation_state_change_settings;
struct s_animation_event_data;
typedef void (*animation_manager_channel_callback)(long, const c_model_animation_graph *, c_animation_id, const unsigned long *, float);


// @address 0x2b04c g_facial_animation_emotion_names


class c_animation_manager;
static __forceinline bool animation_manager_setup_animation_channel_by_index(
    const c_animation_manager *manager, c_animation_channel *anim_channel, c_animation_id animation_id, unsigned long playback_flags);
// match: 0xd0af0: free-function form keeps the address arithmetic in integer registers; the method form reallocates them.
static __forceinline const c_mixing_board_slider *animation_manager_get_mixing_board_slider(const c_animation_manager *object, long slider_index)
{
 long slider_offset = mixing_board_definition_get_by_type(object->m_mixing_board_definition_index)->m_component_data[_mixing_board_slider].offset;
 return reinterpret_cast<const c_mixing_board_slider *>(object->get_mixing_board_buffer() + slider_offset + g_mixing_board_component_sizes[_mixing_board_slider] * slider_index);
}


// The aiming channel has yaw/pitch limits; the auxilary channel plays one frame position.
class c_aiming_channel;

typedef char animation_manager_aiming_settings_size[(sizeof(c_aiming_channel_settings) == 28) ? 1 : -1];
typedef char c_aiming_channel_size[(sizeof(c_aiming_channel) == 52) ? 1 : -1];
/* Compact auxilary settings view (base + yaw only) used by setup_auxilary_channel (0x1213a0). */


// match: 0x2a0338: keep the setup path inlined here while 0xed738 stays an out-of-line body.
static __forceinline bool animation_manager_setup_animation_channel_by_index(
    const c_animation_manager *manager, c_animation_channel *anim_channel, c_animation_id animation_id, unsigned long playback_flags)
{
 bool result = false;
 if (manager->m_graph_tag_index != -1)
 {
  c_animation_channel_settings settings;
  settings.m_graph_index = manager->m_graph_tag_index;
  settings.m_primary_animation_id = animation_id;
  settings.m_playback_flags.set_unsafe((unsigned short)playback_flags);
  result = manager->internal_setup_animation_channel(anim_channel, &settings);
 }
 return result;
}


static __forceinline void animation_manager_pause_playback(c_animation_channel *channel, bool pause_setting)
{
 if (channel->m_playback_flags.get_unsafe() & FLAG(_animation_playback_autoplay_bit))
  channel->m_state_flags.set_unsafe(pause_setting ? channel->m_state_flags.get_unsafe() | FLAG(_animation_state_paused_bit) : channel->m_state_flags.get_unsafe() & ~FLAG(_animation_state_paused_bit));
}
static __forceinline void animation_manager_reset_auxilary(c_auxilary_channel *channel)
{
 channel->m_graph_index = -1;
 channel->m_impulse_name = -1;
 channel->m_animation_id.clear();
 channel->m_playback_flags.set_unsafe(0);
 channel->m_graph_location = _animation_graph_unknown_location;
 channel->m_frame_time = 0.0f;
}
static __forceinline bool animation_manager_setup_auxilary(c_auxilary_channel *channel, const c_auxilary_channel_settings *settings)
{
 animation_manager_reset_auxilary(channel);
 if (channel->setup_channel_base(settings))
  channel->m_frame_time = settings->m_yaw;
 return channel->valid();
}


// @address 0xd0af0 ?get_slider_value_from_chain@c_animation_manager@@QBA?AV?$t_short_fixed@$0N@@@JW4e_mixing_board_parent_slider_type@@@Z
t_short_fixed<13> c_animation_manager::get_slider_value_from_chain(long slider_index, e_mixing_board_parent_slider_type parent_slider_type) const
{
 const c_mixing_board_slider *slider = animation_manager_get_mixing_board_slider(this, slider_index);
 t_short_fixed<13> value = slider->get_value();
 if (parent_slider_type == _mixing_board_parent_slider_invert)
  value = t_short_fixed<13>(t_short_fixed<13>::k_fixed_one) - value;
 while (slider->parent_slider_valid())
 {
  long parent_slider_index = slider->get_parent_slider_index();
  e_mixing_board_parent_slider_type parent_type = slider->get_parent_slider_type();
  slider = animation_manager_get_mixing_board_slider(this, parent_slider_index);
  if (parent_type == _mixing_board_parent_slider_invert)
   value *= t_short_fixed<13>(t_short_fixed<13>::k_fixed_one) - slider->get_value();
  else
   value *= slider->get_value();
 }
 return value;
}

// @address 0xe6bd0 ?update_state_animation@c_animation_manager@@QAA_NP6AXPBUs_animation_event_data@@J@ZJJPAUreal_orientation@@2@Z
bool c_animation_manager::update_state_animation(void (*event_callback)(const s_animation_event_data *, long), long user_param,
    long orientation_count, real_orientation *original_orientations, real_orientation *current_orientations)
{
 bool changed = false;
 if (m_transition_channel.valid())
  changed |= update_animation_channel(&m_transition_channel, event_callback, user_param);
 else if (m_state_channel.valid())
  changed |= update_animation_channel(&m_state_channel, event_callback, user_param);
 if (m_transition_channel.valid() &&
     ((bool)((m_transition_channel.m_state_flags.get_unsafe() >> _animation_state_playback_complete_bit) & 1) ||
         (bool)((m_transition_channel.m_state_flags.get_unsafe() >> _animation_state_reached_last_frame_bit) & 1) || !m_transition_channel.playing()))
 {
  if (m_transition_channel.animation_allows_interpolation_out())
  {
   start_interpolation(0.26666668f, orientation_count, original_orientations, current_orientations);
   changed = true;
  }
  m_transition_channel.reset();
  if (m_state_channel.valid())
  {
   animation_manager_pause_playback(&m_state_channel, false);
   changed = true;
  }
 }
 return changed;
}

// @address 0xeb868 ?find_next_vehicle_suspension@c_animation_manager@@QBA_NPAVsuspension_animation_iterator@@@Z
bool c_animation_manager::find_next_vehicle_suspension(suspension_animation_iterator *iterator) const {
    const c_model_animation_graph *graph = (const c_model_animation_graph *)tag_get(0, m_graph_tag_index);
    short suspension_index = (short)(iterator->index + 1);
    if (suspension_index < graph->m_suspensions.count) {
        iterator->index = suspension_index;
        const c_vehicle_suspension *suspension = &((const c_vehicle_suspension *)graph->m_suspensions.address)[iterator->index];
        iterator->animation_id = suspension->animation;
        iterator->compression_distance = suspension->compression_distance;
        iterator->extension_distance = suspension->extension_distance;
        iterator->marker_name = suspension->marker_name;
        iterator->offset = suspension->offset;
        iterator->suspension_index = suspension_index;
        iterator->region_name = suspension->region_name;
        iterator->destroyed_compression_distance = suspension->destroyed_compression_distance;
        iterator->destroyed_extension_distance = suspension->destroyed_extension_distance;
        iterator->destroyed_offset = suspension->destroyed_offset;
        return true;
    } else {
        return false;
    }
}

// Resolves a unit's four animation labels: "default" (0xe2) takes the unit's
// own label, NONE/1 fall back to fixed labels, and the weapon label may be
// remapped through the unit definition's table.

struct cache_file_tag_instance;


// @address 0xf8568 ?internal_determine_goal_state@c_animation_manager@@ABAXJJJJPAUs_animation_goal_settings@@@Z
void c_animation_manager::internal_determine_goal_state(long input_mode_name, long input_weapon_class_name, long input_weapon_type_name, long input_state_name, s_animation_goal_settings
    *filtered_result) const
{
    filtered_result->mode = input_mode_name;
    filtered_result->weapon_class = input_weapon_class_name;
    filtered_result->weapon_type = input_weapon_type_name;
    filtered_result->state = input_state_name;

    if ((input_mode_name == _string_id_global__current && (filtered_result->mode = m_goal_settings.mode) == -1) || filtered_result->mode == _string_id_global__default)
        filtered_result->mode = _string_id_global__combat;

    if (input_weapon_class_name == _string_id_global__current)
        filtered_result->weapon_class = m_goal_settings.weapon_class;
    if (filtered_result->weapon_class == _string_id_global__default || filtered_result->weapon_class == -1)
        filtered_result->weapon_class = _string_id_global__unarmed;

    if (input_weapon_type_name == _string_id_global__current)
        filtered_result->weapon_type = m_goal_settings.weapon_type;
    if (filtered_result->weapon_type == _string_id_global__default || filtered_result->weapon_type == -1)
        filtered_result->weapon_type = _string_id_global__any;

    int label = filtered_result->weapon_class;
    label_remap *remap = (label_remap *)find_named_block_entry_with_size(&((const c_model_animation_graph *)tag_get(0,
        m_graph_tag_index))->m_weapon_block, filtered_result->weapon_type, sizeof(label_remap));
    if (remap && remap->replacement != -1 && remap->replacement != _string_id_global__any && label != _string_id_global__dual)
        label = remap->replacement;
    filtered_result->weapon_class = label;

    if (input_state_name == _string_id_global__current && (filtered_result->state = m_goal_settings.state) == -1)
        filtered_result->state = _string_id_global__idle;
    if (filtered_result->state == _string_id_global__default)
        filtered_result->state = _string_id_global__idle;
}

// @address 0xecbd0 ?get_current_settings@c_animation_manager@@QBAXPAUs_animation_state_change_settings@@@Z
void c_animation_manager::get_current_settings(s_animation_state_change_settings *settings) const
{
 m_state_channel.get_channel_settings(&settings->state);
 m_transition_channel.get_channel_settings(&settings->transition);
 settings->goal = m_goal_settings;
}

// @address 0xfcf60 ?pause_state_channel@c_animation_manager@@QAAX_N@Z
void c_animation_manager::pause_state_channel(bool pause_setting)
{
 if (m_transition_channel.valid())
  animation_manager_pause_playback(&m_transition_channel, pause_setting);
 if ((pause_setting || !m_transition_channel.valid()) && m_state_channel.valid())
  animation_manager_pause_playback(&m_state_channel, pause_setting);
}

// @address 0xfd590 ?setup_animation_channel_by_index@c_animation_manager@@QBA_NPAVc_animation_channel@@Vc_animation_id@@K@Z
bool c_animation_manager::setup_animation_channel_by_index(c_animation_channel *anim_channel, c_animation_id animation_id, unsigned long playback_flags) const
{
 return animation_manager_setup_animation_channel_by_index(this, anim_channel, animation_id, playback_flags);
}
// @address 0xfde20 ?state_channel_paused@c_animation_manager@@QBA_NXZ
bool c_animation_manager::state_channel_paused() const {
    bool result = (m_flags & FLAG(_animation_manager_pause_animation)) != 0;
    if (!result) {
        if (m_transition_channel.valid())
            result = m_transition_channel.paused();
        else if (m_state_channel.valid())
            result = m_state_channel.paused();
    }
    return result;
}


// a valid id is replaced by the graph's resolved id when the graph has a definition.
// @address 0x111e08 animation_manager_choose_random_variation
extern "C" c_animation_id animation_manager_choose_random_variation(const c_animation_manager *manager, c_animation_id animation_id)
{
 c_animation_id result = animation_id;
 if (animation_id.valid())
 {
  const c_model_animation_graph *definition = (const c_model_animation_graph *)tag_get(0, manager->m_graph_tag_index);
  if (definition != 0)
  {
   char resolve_buffer[16];
   bool deterministic = ((manager->m_flags >> _animation_manager_randomness_affects_game_state) & 1) != 0;
   const c_animation_id *resolved = model_animation_graph_choose_random_permutation((c_animation_id *)resolve_buffer, definition, animation_id, deterministic);
   unsigned short graph_index = (unsigned short)resolved->m_subgraph;
   unsigned short animation_index = (unsigned short)resolved->m_index;
   result.m_subgraph = graph_index;
   result.m_index = animation_index;
  }
 }
 return result;
}

// @address 0x1128e8 ?apply_random_permutations_to_settings@c_animation_manager@@ABAXPAVc_animation_channel_settings@@@Z
void c_animation_manager::apply_random_permutations_to_settings(c_animation_channel_settings *settings) const
{
 if (settings->m_playback_flags.test(_animation_playback_allow_random_variation))
 {
  if (settings->m_primary_animation_id.valid())
  {
   settings->m_primary_animation_id = animation_manager_choose_random_variation(this, settings->m_primary_animation_id);
  }
  for (long blend_index = 0; blend_index < 2; ++blend_index)
  {
   if (settings->m_blended_animation_id[blend_index].valid())
   {
    settings->m_blended_animation_id[blend_index] = animation_manager_choose_random_variation(this, settings->m_blended_animation_id[blend_index]);
   }
  }
 }
}

// @address 0x112988 ?get_authored_state_time@c_animation_manager@@QBAMXZ
float c_animation_manager::get_authored_state_time() const
{
    float result = 0.0f;
    if (m_state_channel.valid())
        result = m_state_channel.m_frame_position * (1.0f / 30.0f);
    return result;
}

// @address 0x11a830 ?current_state_contains_motion_data@c_animation_manager@@QBA_NXZ
bool c_animation_manager::current_state_contains_motion_data() const
{
    bool result = false;
    if (m_transition_channel.valid())
        result = m_transition_channel.contains_motion_data();
    else if (m_state_channel.valid())
        result = m_state_channel.contains_motion_data();
    return result;
}

bool c_animation_manager::state_channel_finished() const
{
    bool result = true;
    if (m_state_channel.valid())
        result = m_state_channel.playback_complete();
    return result;
}

static __forceinline const c_model_animation_graph *animation_manager_get_graph(const c_animation_manager *object) {
    return (const c_model_animation_graph *)tag_get(0, object->m_graph_tag_index);
}


// @address 0x764658 g_matched_animation_states
static s_matched_animation_state g_matched_animation_states[4] = {
    { _string_id_global__move_front, _string_id_global__walk_front },
    { _string_id_global__move_back, _string_id_global__walk_back },
    { _string_id_global__move_left, _string_id_global__walk_left },
    { _string_id_global__move_right, _string_id_global__walk_right },
};
// @address 0x764678 g_looping_animation_list
static long g_looping_animation_list[28] = {
    _string_id_global__idle, _string_id_global__move_front, _string_id_global__move_back, _string_id_global__move_left,
    _string_id_global__move_right, _string_id_global__climb_up, _string_id_global__climb_down, _string_id_global__stunned_front,
    _string_id_global__stunned_back, _string_id_global__stunned_left, _string_id_global__stunned_right, _string_id_global__slide_front,
    _string_id_global__slide_back, _string_id_global__slide_left, _string_id_global__slide_right, _string_id_global__flying_front,
    _string_id_global__flying_back, _string_id_global__flying_left, _string_id_global__flying_right, _string_id_global__airborne,
    _string_id_global__airborne_dead, _string_id_global__feeding, _string_id_global__leap_airborne, _string_id_global__hovering,
    _string_id_global__melee_continuous, _string_id_global__overheated, _string_id_global__overheated_left, _string_id_global__perch,
};

// @address 0x7646e8 k_damage_region_fallback_table
extern "C" {
short k_damage_region_fallback_table[14] = { 2, 0, 1, 1, 3, 0, 5, 1, 7, 0, 9, 0, 1, 0 };
}

static __forceinline long animation_manager_find_matched_state(long name, const s_matched_animation_state *states, long count)
{
    for (long index = 0; index < count; ++index)
    {
        if (name == states[index].state_a)
            return states[index].state_b;
    }
    return -1;
}

// @address 0x1304a8 ?locate_blend_animation@c_animation_manager@@QBA?AVc_animation_id@@JJJJPAJ@Z
c_animation_id c_animation_manager::locate_blend_animation(long dest_mode_name, long dest_weapon_class, long dest_weapon_type, long dest_state_name, long
    *blend_state_name) const
{
    c_animation_id result;
    long state = animation_manager_find_matched_state(dest_state_name, g_matched_animation_states, 4);
    *blend_state_name = -1;
    if (state != -1)
    {
        s_animation_goal_settings filtered_settings;
        s_animation_goal_settings actual_settings;
        if (internal_validate_goal_state(dest_mode_name, dest_weapon_class, dest_weapon_type, state, 0, &filtered_settings,
                &actual_settings, &result))
            *blend_state_name = state;
        else
            result.clear();
    }
    return result;
}

// @address 0x130578 ?locate_transition_animation@c_animation_manager@@QBA?AVc_animation_id@@JJJJPAJ@Z
// match: 0x130578: pointer __restrict qualifier prevents alias reload
c_animation_id c_animation_manager::locate_transition_animation(long source_mode_name, long source_state_name, long dest_mode_name, long dest_state_name, long *__restrict
    frame_delay) const
{
    *frame_delay = 0;
    c_animation_id result;
    c_animation_id default_transition = animation_manager_get_graph(this)->find_transition(
        source_mode_name, m_goal_settings.weapon_class, m_goal_settings.weapon_type, source_state_name, -1, -1, dest_mode_name, dest_state_name, -1, -1, k_transition_all);
    const c_model_animation *animation = get_state_animation();
    c_animation_id best_transition = default_transition;
    long best_frame_delay = 0;
    bool found_key = false;
    if (animation) {
        long best_distance = animation->get_frame_count();
        long frame = (long)m_state_channel.get_frame_position();
        for (long type = 1; type <= k_transition_type_d; ++type) {
            c_animation_id transition = animation_manager_get_graph(this)->find_transition(source_mode_name, m_goal_settings.weapon_class,
                m_goal_settings.weapon_type, source_state_name, -1, -1, dest_mode_name, dest_state_name, -1, -1, (char)type);
            if (transition.valid()) {
                long key_type = _animation_frame_event_transition_frame_a_bit;
                if (type == k_transition_type_a) key_type = _animation_frame_event_transition_frame_a_bit;
                else if (type == k_transition_type_b) key_type = _animation_frame_event_transition_frame_b_bit;
                else if (type == k_transition_type_c) key_type = _animation_frame_event_transition_frame_c_bit;
                else if (type == k_transition_type_d) key_type = _animation_frame_event_transition_frame_d_bit;
                long key_frame = animation->find_next_key_of_type(key_type, -1);
                while (key_frame != -1) {
                    found_key = true;
                    long delay = key_frame - frame;
                    long distance = delay;
                    if (distance < 0) {
                        distance = abs(delay * delay * delay);
                        delay = 0;
                    }
                    if (!best_transition.valid() || distance < best_distance) {
                        best_transition = transition;
                        best_distance = distance;
                        best_frame_delay = delay;
                    }
                    key_frame = animation->find_next_key_of_type(key_type, key_frame);
                }
            }
        }
    }
    if (default_transition.valid() && !best_transition.valid()) {
        result = default_transition;
        *frame_delay = 0;
    } else if (best_transition.valid()) {
        result = best_transition;
        *frame_delay = best_frame_delay;
    }
    return result;
}

// @address 0x130a58 ?execute_state_change@c_animation_manager@@QAA_NPBUs_animation_state_change_settings@@@Z
bool c_animation_manager::execute_state_change(const s_animation_state_change_settings *settings)
{
 m_internal_flags &= ~(FLAG(_animation_manager_waiting_for_transition) | FLAG(_animation_manager_sliding_transition));
 if ((bool)((settings->flags.get_unsafe() >> _stop_current_animation) & 1))
 {
  m_transition_channel.reset();
  if (m_state_channel.valid())
   animation_manager_pause_playback(&m_state_channel, true);
  else
   m_state_channel.reset();
 }
 bool result;
 if (!(bool)((settings->flags.get_unsafe() >> _do_not_play_animation) & 1) && (!(bool)((settings->flags.get_unsafe() >> _animation_not_required) & 1) ||
     settings->state.m_primary_animation_id.valid()))
 {
  if (settings->state.m_primary_animation_id.valid() && m_state_channel.setup_channel(&settings->state))
  {
   result = true;
   if (settings->transition.m_primary_animation_id.valid())
   {
    if (m_transition_channel.setup_channel(&settings->transition))
     animation_manager_pause_playback(&m_state_channel, true);
    else
    {
     m_transition_channel.reset();
     animation_manager_get_graph(this)->get_animation(settings->transition.m_primary_animation_id);
    }
   }
   else
    m_transition_channel.reset();
  }
  else
  {
   m_state_channel.reset();
   m_transition_channel.reset();
   m_flags &= ~FLAG(_animation_manager_valid_goals_underway);
   result = false;
   animation_manager_get_graph(this)->get_animation(settings->state.m_primary_animation_id);
  }
  if (result)
  {
   m_previous_goal = m_goal_settings;
   m_goal_settings = settings->goal;
   m_flags &= ~FLAG(_animation_manager_pause_animation);
   if (m_object_index != -1 && settings->interpolation_time > 0.0001f && !(bool)((settings->flags.get_unsafe() >> _disable_interpolation) & 1))
    object_start_interpolation(m_object_index, settings->interpolation_time);
  }
 }
 else
 {
  result = true;
  m_goal_settings = settings->goal;
  m_transition_channel.reset();
  if (m_state_channel.valid())
   animation_manager_pause_playback(&m_state_channel, true);
  else
   m_state_channel.reset();
 }
 if (m_graph_tag_index != -1 && result)
  m_flags |= FLAG(_animation_manager_valid_goals_underway);
 else
  m_flags &= ~FLAG(_animation_manager_valid_goals_underway);
 return result;
}

// @address 0x130e38 ?start_interpolation@c_animation_manager@@QAA_NMJPAUreal_orientation@@0@Z
bool c_animation_manager::start_interpolation(float interpolation_time, long orientation_count, real_orientation *original_orientations, real_orientation *current_orientations)
{
 bool result = false;
 if (orientation_count > 0 && interpolation_time > 0.0f)
 {
  c_interpolator_control *interpolator = &m_animation_node_interpolator;
  if (!interpolator->enabled() || interpolator->finished() || interpolator->get_time_remaining() <= interpolation_time)
  {
   interpolator->disable();
   XMemCpy(original_orientations, current_orientations, orientation_count * sizeof(real_orientation));
   interpolator->set_status(true, interpolation_time);
   result = true;
  }
 }
 return result;
}


// @address 0x1314a0 ?find_state_animation_id@c_animation_manager@@QBA?AVc_animation_id@@JJJ@Z
c_animation_id c_animation_manager::find_state_animation_id(long weapon_class_name, long weapon_type_name, long search_name) const
{
    c_animation_id result;
    c_animation_id animation_id;
    s_animation_goal_settings filtered_settings;
    s_animation_goal_settings actual_settings;
    if (internal_validate_goal_state(m_goal_settings.mode, weapon_class_name, weapon_type_name, search_name, 0,
            &filtered_settings, &actual_settings,
            &animation_id))
        result = animation_id;
    return result;
}

/* channel limits as mixing_board_get_blend_screen_bounds returns them: scales and counts for the yaw and pitch pins */


// @address 0x1317e8 ?setup_channel@c_aiming_channel@@AAA_NPBVc_aiming_channel_settings@@@Z
bool c_aiming_channel::setup_channel(const c_aiming_channel_settings *settings)
{
 float zero = k_real_zero_storage;
 this->m_graph_index = -1;
 this->m_impulse_name = -1;
 this->m_animation_id.clear();
 { unsigned short *flags = &this->m_playback_flags.m_storage; *flags = 0; }
 { char *location = &this->m_graph_location.m_storage; *location = 0; }
 this->m_yaw = zero;
 this->m_pitch = zero;
 this->m_target_yaw = zero;
 this->m_target_pitch = zero;
 this->m_yaw_min = zero;
 this->m_yaw_max = zero;
 this->m_pitch_min = zero;
 this->m_pitch_max = zero;
 if (this->setup_channel_base(settings))
 {
  const s_channel_limits *limits = mixing_board_get_blend_screen_bounds(this);
  if (limits)
  {
   this->m_yaw_min = -((float)limits->negative_yaw_frame_count * limits->negative_yaw_delta);
   this->m_yaw_max = (float)limits->positive_yaw_frame_count * limits->positive_yaw_delta;
   this->m_pitch_min = -((float)limits->negative_pitch_frame_count * limits->negative_pitch_delta);
   this->m_pitch_max = (float)limits->positive_pitch_frame_count * limits->positive_pitch_delta;
  }
  if (settings->m_angles_are_valid)
  {
   float yaw = PIN(settings->m_yaw, this->m_yaw_min, this->m_yaw_max);
   this->m_yaw = yaw;
   this->m_target_yaw = yaw;
   float pitch = PIN(settings->m_pitch, this->m_pitch_min, this->m_pitch_max);
   this->m_pitch = pitch;
   this->m_target_pitch = pitch;
  }
 }
 return this->m_initialized && this->m_graph_index != -1 && (unsigned short)this->m_animation_id.m_index < 0x8000;
}

// @address 0x1320d8 ?setup_animation_channel_by_parallel_impulse@c_animation_manager@@QBA_NPAVc_animation_channel@@JJJK@Z
bool c_animation_manager::setup_animation_channel_by_parallel_impulse(
    c_animation_channel *anim_channel, long weapon_class_name, long weapon_type_name, long impulse_name, unsigned long playback_flags) const
{
 bool result = false;
 if (weapon_class_name == _string_id_global__current || weapon_class_name == -1)
  weapon_class_name = m_goal_settings.weapon_class;
 if (weapon_type_name == _string_id_global__current || weapon_type_name == -1)
  weapon_type_name = m_goal_settings.weapon_type;
 if (m_graph_tag_index != -1)
 {
  c_animation_id animation = animation_manager_get_graph(this)->find_overlay(m_goal_settings.mode, weapon_class_name, weapon_type_name, impulse_name, 0, 0, 0);
  long blend_state = -1;
  c_animation_id blend_animation = locate_blend_animation(m_goal_settings.mode, weapon_class_name, weapon_type_name, impulse_name, &blend_state);
  if (animation.valid())
  {
   c_animation_channel_settings settings;
   settings.m_graph_index = m_graph_tag_index;
   settings.m_impulse_name = impulse_name;
   settings.m_primary_animation_id = animation;
   settings.m_graph_location = _animation_graph_overlay;
   settings.m_playback_flags.set_unsafe((unsigned short)playback_flags);
   settings.m_blended_animation_id[0] = blend_animation;
   apply_random_permutations_to_settings(&settings);
   result = internal_setup_animation_channel(anim_channel, &settings);
  }
 }
 return result;
}

// @address 0x131278 ?setup_auxilary_channel@c_animation_manager@@QBA_NPAVc_auxilary_channel@@JJJK@Z
bool c_animation_manager::setup_auxilary_channel(c_auxilary_channel *auxiliary_channel, long weapon_class_name, long weapon_type_name, long impulse_name, unsigned long
    playback_flags) const
{
 bool result = false;
 if (weapon_class_name == _string_id_global__current || weapon_class_name == -1)
  weapon_class_name = m_goal_settings.weapon_class;
 if (weapon_type_name == _string_id_global__current || weapon_type_name == -1)
  weapon_type_name = m_goal_settings.weapon_type;
 if (m_graph_tag_index != -1)
 {
  c_animation_id animation = animation_manager_get_graph(this)->find_overlay(m_goal_settings.mode, weapon_class_name, weapon_type_name, impulse_name, 0, 0, 0);
  char location = _animation_graph_overlay;
  if (!animation.valid())
  {
   animation = find_state_animation_id(weapon_class_name, weapon_type_name, impulse_name);
   location = _animation_graph_action;
  }
  c_compact_auxilary_channel_settings settings;
  settings.m_graph_index = m_graph_tag_index;
  settings.m_primary_animation_id = animation;
  settings.m_impulse_name = impulse_name;
  settings.m_graph_location = (e_animation_graph_location)location;
  settings.m_playback_flags.set_unsafe((unsigned short)playback_flags);
  settings.m_yaw = k_real_zero_storage;
  result = internal_setup_auxilary_channel(auxiliary_channel, (c_auxilary_channel_settings *)&settings);
 }
 return result;
}

// @address 0x29f528 ??0c_animation_manager@@QAA@XZ
c_animation_manager::c_animation_manager()
{
 initialize(-1, -1);
}

// @address 0x29f590 ?initialize@c_animation_manager@@QAAXJJ@Z
void c_animation_manager::initialize(long object_index, long mixing_board_definition_index)
{
    m_object_index = object_index;
    m_state_channel.initialize();
    m_transition_channel.initialize();
    m_flags = 0;
    m_internal_flags = 0;
    m_graph_tag_index = -1;
    m_animation_node_interpolator.disable();
    m_goal_settings.state = -1;
    m_goal_settings.weapon_class = -1;
    m_goal_settings.weapon_type = -1;
    m_goal_settings.mode = -1;
    m_previous_goal = m_goal_settings;
    m_mixing_board_definition_index = mixing_board_definition_index;
    if (m_mixing_board_definition_index != -1)
    {
        const c_mixing_board_definition *definition = mixing_board_definition_get_by_type(m_mixing_board_definition_index);
        if (definition)
#if defined(__clang__)
            ::reset_mixing_board(this, get_mixing_board_buffer(), definition);
#else
            ::reset_mixing_board(this, get_mixing_board_address(), definition);
#endif
    }
}

// @address 0x337f4 k_damage_direction_fallback_table
// @tu0-rdata 0x820331f4..0x820331fc
const short k_damage_direction_fallback_table[4] = { _animation_damage_direction_left, _animation_damage_direction_back, _animation_damage_direction_front, _animation_damage_direction_right };
// @rdata-end

static __forceinline bool animation_manager_validate_graph(long graph_tag_index, long model_tag_index)
{
 bool result = false;
 if (graph_tag_index != -1)
 {
  const c_model_animation_graph *graph = (const c_model_animation_graph *)tag_get(0, graph_tag_index);
  const s_model_definition *model = (const s_model_definition *)tag_get(0, model_tag_index);
  result = model->runtime_nodes.count - (short)graph->m_node_list.count == 0;
 }
 return result;
}
// @address 0x29f658 ?reset_graph@c_animation_manager@@QAA_NJJ_N@Z
bool c_animation_manager::reset_graph(long graph_tag_index, long model_tag_index, bool randomness_affects_game_state)
{
 bool result = false;
 bool valid = true;
 if (model_tag_index != -1)
  valid = animation_manager_validate_graph(graph_tag_index, model_tag_index);
 if (valid)
 {
  if (randomness_affects_game_state)
   m_flags |= FLAG(_animation_manager_randomness_affects_game_state);
  else
   m_flags &= ~FLAG(_animation_manager_randomness_affects_game_state);
  m_graph_tag_index = graph_tag_index;
  m_previous_goal = m_goal_settings;
  m_goal_settings.weapon_class = -1;
  m_goal_settings.weapon_type = -1;
  m_goal_settings.mode = -1;
  m_goal_settings.state = -1;
  reset_weapon();
  m_state_channel.reset();
  m_transition_channel.reset();
  if (m_mixing_board_definition_index != -1)
   reset_mixing_board();
  set_goal(_string_id_global__default, _string_id_global__default, _string_id_global__default, _string_id_global__default, 0xb17, k_animation_playback_looping_flags);
  m_animation_node_interpolator.disable();
  m_animation_node_interpolator.m_interpolation_type = 1;
  m_internal_flags = 0;
  result = true;
 }
 if (result)
  m_flags |= FLAG(_animation_manager_valid_goals_underway);
 else
  m_flags &= ~FLAG(_animation_manager_valid_goals_underway);
 return result;
}

static __forceinline const s_animation_entry *animation_manager_find_suspension(const c_model_animation_graph *graph, long name)
{
 return (const s_animation_entry *)find_named_block_entry_with_size(&graph->m_suspensions, name, sizeof(c_vehicle_suspension));
}
static __forceinline const s_animation_entry *animation_manager_find_object_overlay(const c_model_animation_graph *graph, long name)
{
 return (const s_animation_entry *)find_named_block_entry_with_size(&graph->m_object_overlays, name, sizeof(s_object_overlay));
}

// @address 0x29f800 ?locate_new_animation_id_on_graph_change@c_animation_manager@@QBA?AVc_animation_id@@V2@JW4e_animation_graph_location@@JJ@Z
c_animation_id c_animation_manager::locate_new_animation_id_on_graph_change(
    c_animation_id old_animation_id, long impulse_name, e_animation_graph_location graph_location, long weapon_class_name, long weapon_type_name) const
{
 c_animation_id result;
 if (old_animation_id.valid())
 {
  const c_model_animation_graph *graph = animation_manager_get_graph(this);
  weapon_class_name = weapon_class_name != _string_id_global__current ? weapon_class_name : m_goal_settings.weapon_class;
  weapon_type_name = weapon_type_name != _string_id_global__current ? weapon_type_name : m_goal_settings.weapon_type;
  switch (graph_location)
  {
  case _animation_graph_action:
   result = graph->find_action(m_goal_settings.mode, weapon_class_name, weapon_type_name, impulse_name, 0, 0, 0);
   break;
  case _animation_graph_overlay:
   result = graph->find_overlay(m_goal_settings.mode, weapon_class_name, weapon_type_name, impulse_name, 0, 0, 0);
   break;
  case _animation_graph_vehicle_suspension:
   {
    const s_animation_entry *entry = animation_manager_find_suspension(graph, impulse_name);
    if (entry)
     result = entry->animation;
   }
   break;
  case _animation_graph_object_overlay:
   {
    const s_animation_entry *entry = animation_manager_find_object_overlay(graph, impulse_name);
    if (entry)
     result = entry->animation;
   }
   break;
  default:
   break;
  }
 }
 return result;
}

// @address 0x29fb48 ?internal_setup_animation_channel@c_animation_manager@@ABA_NPAVc_animation_channel@@PAVc_animation_channel_settings@@@Z
bool c_animation_manager::internal_setup_animation_channel(c_animation_channel *anim_channel, c_animation_channel_settings *settings) const
{
 bool result = false;
 if (m_graph_tag_index != -1)
 {
  settings->m_graph_index = m_graph_tag_index;
  if (anim_channel->setup_channel(settings))
   result = true;
 }
 return result;
}

// @address 0x131520 ?internal_setup_auxilary_channel@c_animation_manager@@ABA_NPAVc_auxilary_channel@@PAVc_auxilary_channel_settings@@@Z
static __forceinline void animation_manager_auxilary_clear(c_auxilary_channel *channel, float zero)
{
 channel->m_graph_index = -1;
 channel->m_impulse_name = -1;
 channel->m_animation_id.clear();
 { unsigned short *flags = &channel->m_playback_flags.m_storage; *flags = 0; }
 { char *location = &channel->m_graph_location.m_storage; *location = 0; }
 channel->m_frame_time = zero;
}

bool c_animation_manager::internal_setup_auxilary_channel(c_auxilary_channel *aux_channel, c_auxilary_channel_settings *settings) const
{
 bool result = false;
 if (m_graph_tag_index != -1 && (unsigned short)settings->m_primary_animation_id.m_index < 0x8000)
 {
  if (settings->m_playback_flags.test(_animation_playback_allow_random_variation))
   settings->m_primary_animation_id = animation_manager_choose_random_variation(this, settings->m_primary_animation_id);
  if (settings->m_playback_flags.test(_animation_playback_allow_random_start))
   settings->m_yaw = k_real_zero_storage;
  settings->m_graph_index = m_graph_tag_index;
  animation_manager_auxilary_clear(aux_channel, k_real_zero_storage);
  if (aux_channel->setup_channel_base(settings))
   aux_channel->m_frame_time = settings->m_yaw;
  if (aux_channel->valid())
   result = true;
 }
 if (!result)
  animation_manager_auxilary_clear(aux_channel, k_real_zero_storage);
 return result;
}

// @address 0x29fba8 ?setup_animation_channel_by_name@c_animation_manager@@QBA_NPAVc_animation_channel@@JK@Z
bool c_animation_manager::setup_animation_channel_by_name(c_animation_channel *anim_channel, long animation_name, unsigned long playback_flags) const
{
 bool result = false;
 if (m_graph_tag_index != -1)
 {
  const c_model_animation_graph *graph = animation_manager_get_graph(this);
  c_animation_id animation = graph->find_animation(animation_name);
  if (animation.valid())
  {
   c_animation_channel_settings settings;
   settings.m_graph_index = m_graph_tag_index;
   settings.m_impulse_name = animation_name;
   settings.m_primary_animation_id = animation;
   settings.m_graph_location = _animation_graph_action;
   settings.m_playback_flags.set_unsafe(FLAG(_animation_playback_force_subframe_interpolation));
   apply_random_permutations_to_settings(&settings);
   result = internal_setup_animation_channel(anim_channel, &settings);
  }
 }
 return result;
}

// @address 0x29fc58 ?find_parallel_impulse_animation_id@c_animation_manager@@QBA?AVc_animation_id@@JJJ@Z
c_animation_id c_animation_manager::find_parallel_impulse_animation_id(long weapon_class_name, long weapon_type_name, long search_name) const
{
 c_animation_id result;
 if (m_graph_tag_index != -1)
 {
  c_animation_channel channel;
  if (setup_animation_channel_by_parallel_impulse(&channel, weapon_class_name, weapon_type_name, search_name, 0))
   result = channel.m_animation_id;
  animation_channel_initialize_and_disable(&channel);
 }
 return result;
}

// @address 0x29fce8 animation_manager_find_impulse_or_state_animation
extern "C" const c_model_animation *animation_manager_find_impulse_or_state_animation(
    const c_animation_manager *manager, long weapon_class_name, long weapon_type_name, long search_name)
{
 const c_model_animation *animation = 0;
 c_animation_id id = manager->find_impulse_or_state_animation_id(weapon_class_name, weapon_type_name, search_name);
 if (id.valid())
  animation = animation_manager_get_graph(manager)->get_animation(id);
 return animation;
}

// @address 0x29fd70 ?find_impulse_or_state_animation_id@c_animation_manager@@QBA?AVc_animation_id@@JJJ@Z
c_animation_id c_animation_manager::find_impulse_or_state_animation_id(long weapon_class_name, long weapon_type_name, long search_name) const
{
 c_animation_id animation;
 if (weapon_class_name == _string_id_global__current || weapon_class_name == -1)
  weapon_class_name = m_goal_settings.weapon_class;
 if (weapon_type_name == _string_id_global__current || weapon_type_name == -1)
  weapon_type_name = m_goal_settings.weapon_type;
 animation = find_parallel_impulse_animation_id(weapon_class_name, weapon_type_name, search_name);
 if (!animation.valid())
  animation = find_state_animation_id(weapon_class_name, weapon_type_name, search_name);
 return animation;
}

// @address 0x29fe30 ?find_death_or_damage_animation_id@c_animation_manager@@QBA?AVc_animation_id@@JJFFPAF0@Z
c_animation_id c_animation_manager::find_death_or_damage_animation_id(
    long mode_name, long damage_type, short desired_direction, short desired_region, short *actual_direction, short *actual_region) const
{
    c_animation_id result;
    const c_model_animation_graph *graph = animation_manager_get_graph(this);
    short original_direction = desired_direction;
    short original_region = desired_region;
    bool search_direction = true;
    bool search_region = true;
    long direction_count = 0;
    const short *direction_table = k_damage_direction_fallback_table;
    const short *region_table = k_damage_region_fallback_table;
    while (search_direction && direction_count < 4)
    {
        ++direction_count;
        search_region = true;
        desired_region = original_region;
        long region_count = 0;
        while (search_region && region_count < 11)
        {
            ++region_count;
            long found_mode, found_class, found_type;
            result = graph->find_damage_animation(mode_name, m_goal_settings.weapon_class, m_goal_settings.weapon_type, damage_type, desired_direction,
                desired_region, &found_mode, &found_class, &found_type);
            if (result.valid())
            {
                search_region = false;
                search_direction = false;
            }
            else
            {
                desired_region = region_table[desired_region];
                if (desired_region == original_region)
                    search_region = false;
            }
        }
        if (!result.valid())
        {
            desired_direction = direction_table[desired_direction];
            if (desired_direction == original_direction)
                search_direction = false;
        }
    }
    if (result.valid())
    {
        if (actual_direction)
            *actual_direction = desired_direction;
        if (actual_region)
            *actual_region = desired_region;
    }
    return result;
}

// (name unknown) true when the graph has a damage animation for one of the three damage kinds (modes 81, 82, 83).

// @address 0x29ffd0 ?setup_animation_channel_by_death_or_damage@c_animation_manager@@QBA_NPAVc_animation_channel@@JJFFPAF1@Z
bool c_animation_manager::setup_animation_channel_by_death_or_damage(c_animation_channel *animation_channel, long mode_name, long damage_type,
    short desired_direction, short desired_region, short *actual_direction, short *actual_region) const
{
 bool result = false;
 if (mode_name == _string_id_global__current)
  mode_name = m_goal_settings.mode;
 c_animation_id animation = find_death_or_damage_animation_id(mode_name, damage_type, desired_direction, desired_region, actual_direction, actual_region);
 if (animation.valid())
 {
  c_animation_channel_settings settings;
  settings.m_graph_index = m_graph_tag_index;
  settings.m_impulse_name = damage_type;
  settings.m_primary_animation_id = animation;
  settings.m_graph_location = _animation_graph_death_and_damage;
  settings.m_playback_flags.set_unsafe(k_animation_playback_once_flags);
  apply_random_permutations_to_settings(&settings);
  result = internal_setup_animation_channel(animation_channel, &settings);
 }
 return result;
}

// @address 0x2a0078 ?build_model_mapping_table@c_animation_manager@@QAA_NJPAJ0J@Z
bool c_animation_manager::build_model_mapping_table(long model_tag_index, long *model_node_count, long *model_node_indices_to_animation_node_indices, long max_table_length)
{
 struct c_model_animation_graph_node { long name; char pad[28]; };
 struct s_model_definition_node { long name; char pad[92]; };
 struct c_model_animation_graph_nodes { char pad[20]; long count; TAG_POINTER(c_model_animation_graph_node) nodes; };
 struct s_model_definition_nodes { char pad[48]; long count; TAG_POINTER(s_model_definition_node) nodes; };
 const c_model_animation_graph *definition = animation_manager_get_graph(this);
 const c_model_animation_graph_nodes *graph = (const c_model_animation_graph_nodes *)definition;
 const s_model_definition_nodes *model = (const s_model_definition_nodes *)tag_get(0, model_tag_index);
 bool result = true;
 *model_node_count = model->count;
 for (long model_node_index = 0; model_node_index < model->count; ++model_node_index)
 {
  const s_model_definition_node *model_node = &model->nodes[model_node_index];
  long graph_node_index = -1;
  for (long node_index = 0; node_index < graph->count; ++node_index)
  {
   if (model_node->name == graph->nodes[node_index].name)
   {
    graph_node_index = node_index;
    break;
   }
  }
  model_node_indices_to_animation_node_indices[model_node_index] = graph_node_index;
  if (graph_node_index == -1)
   result = false;
 }
 return result;
}
// @address 0x2a0138 animation_manager_current_mode_contains_acceleration_screen
bool animation_manager_current_mode_contains_acceleration_screen(const c_animation_manager *manager)
{
 const c_model_animation_graph *definition = (const c_model_animation_graph *)tag_get(0, manager->m_graph_tag_index);
 c_animation_id animation = definition->find_overlay(
     manager->m_goal_settings.mode, manager->m_goal_settings.weapon_class, manager->m_goal_settings.weapon_type, _string_id_global__acc_front_back, 0, 0, 0);
 if (!animation.valid())
 {
  animation = definition->find_overlay(manager->m_goal_settings.mode, manager->m_goal_settings.weapon_class, manager->m_goal_settings.weapon_type,
      _string_id_global__acc_left_right, 0, 0, 0);
  if (!animation.valid())
   animation = definition->find_overlay(manager->m_goal_settings.mode, manager->m_goal_settings.weapon_class, manager->m_goal_settings.weapon_type,
       _string_id_global__acc_up_down, 0, 0, 0);
 }
 return animation.valid();
}


// the impulse animation id of a mode (0, 1 or 2) for an object's graph; both
// output shorts are -1 unless the lookup finds one
#if defined(_XBOX) && !defined(__clang__)
static __forceinline const c_animation_id *animation_manager_overlay_address(const c_animation_id &id)
{
 return &id;
}
#endif

// @address 0x2a0230 find_acceleration_axis_animation
// match: 0x2a0230: pointer __restrict qualifier prevents alias reload
extern "C" short *find_acceleration_axis_animation(short *__restrict out, const c_animation_manager *request, int mode)
{
#if defined(_XBOX) && !defined(__clang__)
 const c_animation_id *found;
 int graph_index = request->m_graph_tag_index;
 out[0] = -1;
 const c_model_animation_graph *definition = (const c_model_animation_graph *)((char
     *)global_tag_instances[datum_index_to_absolute_index(graph_index)].definition);
 out[1] = -1;
 if (mode == 1)
  found = animation_manager_overlay_address(definition->find_overlay(request->m_goal_settings.mode, request->m_goal_settings.weapon_class,
      request->m_goal_settings.weapon_type, _string_id_global__acc_left_right, 0, 0, 0));
 else if (mode == 0)
  found = animation_manager_overlay_address(definition->find_overlay(request->m_goal_settings.mode, request->m_goal_settings.weapon_class,
      request->m_goal_settings.weapon_type, _string_id_global__acc_front_back, 0, 0, 0));
 else if (mode == 2)
  found = animation_manager_overlay_address(definition->find_overlay(request->m_goal_settings.mode, request->m_goal_settings.weapon_class,
      request->m_goal_settings.weapon_type, 83, 0, 0, 0));
 else
  return out;
 out[0] = found->m_subgraph;
 out[1] = found->m_index;
#else
 int graph_index = request->m_graph_tag_index;
 out[0] = -1;
 const c_model_animation_graph *definition = (const c_model_animation_graph *)((char
     *)global_tag_instances[datum_index_to_absolute_index(graph_index)].definition);
 out[1] = -1;
 int action;
 if (mode == 1)
  action = _string_id_global__acc_left_right;
 else if (mode == 0)
  action = _string_id_global__acc_front_back;
 else if (mode == 2)
  action = _string_id_global__acc_up_down;
 else
  return out;
 c_animation_id found = definition->find_overlay(request->m_goal_settings.mode, request->m_goal_settings.weapon_class,
     request->m_goal_settings.weapon_type, action, 0, 0, 0);
 out[0] = found.m_subgraph;
 out[1] = found.m_index;
#endif
 return out;
}

// (name unknown) the playback ratio of a valid channel, 0 otherwise.
// @address 0x2a0338 ?set_custom_goal@c_animation_manager@@QAA_NVc_animation_id@@J@Z
bool c_animation_manager::set_custom_goal(c_animation_id animation_id, long flags)
{
 set_goal(_string_id_global__current, _string_id_global__current, _string_id_global__current, _string_id_global__user_animation, FLAG(_animation_not_required), k_animation_playback_once_flags);
 bool result = animation_manager_setup_animation_channel_by_index(this, &m_state_channel, animation_id, flags);
 if (result)
  m_transition_channel.reset();
 return result;
}

// @address 0x2a03c8 animation_channel_get_playback_ratio
float animation_channel_get_playback_ratio(const c_animation_channel *channel)
{
 float result = 0.0f;
 if (channel->valid())
 {
  if (channel->valid())
   result = channel->m_frame_ratio;
 }
 return result;
}

// @address 0x2a0448 ?set_playback_speed@c_animation_channel@@QAAXM@Z
void c_animation_channel::set_playback_speed(float speed)
{
 if (valid())
  m_playback_speed = speed > 0.0001f ? speed : 0.0001f;
}

// @address 0x2a04a0 ?find_goal@c_animation_manager@@QBA_NJJJJJ@Z
bool c_animation_manager::find_goal(long mode_name, long weapon_class_name, long weapon_type_name, long state_name, long flags) const
{
    c_animation_id animation_id;
    s_animation_goal_settings filtered_settings;
    s_animation_goal_settings actual_settings;
    internal_validate_goal_state(mode_name, _string_id_global__current, _string_id_global__current, state_name, 0, &filtered_settings,
        &actual_settings, &animation_id);
    return animation_id.valid();
}


// (name unknown) the fraction of the way value lies from start to end, where the range may wrap around length.
// @address 0x2a0f30 test_value_in_range_with_wrapping
bool test_value_in_range_with_wrapping(float value, float start, float end, float length, float *fraction)
{
    bool result = false;
    if (start <= end)
    {
        if (value >= start && value <= end)
        {
            float range = end - start;
            result = true;
            if (range > 0.0f)
                *fraction = (value - start) / range;
            else
                *fraction = 1.0f;
        }
    }
    else
    {
        float total = length - start + end;
        if (value >= start)
        {
            *fraction = (value - start) / total;
            result = true;
        }
        else if (value <= end)
        {
            *fraction = (length - start + value) / total;
            result = true;
        }
    }
    *fraction = MIN(MAX(*fraction, 0.0f), 1.0f);
    return result;
}

// @address 0x2a0658 ?set_state_position_to_last_frame@c_animation_manager@@QAAXXZ
void c_animation_manager::set_state_position_to_last_frame()
{
 m_transition_channel.reset();
 if (m_state_channel.valid())
  m_state_channel.jump_to_last_frame_and_stop();
 m_animation_node_interpolator.disable();
 pause_state_channel(true);
}

// @address 0x2a0de8 animation_manager_render_time_node_orientations_requested


static __forceinline bool animation_manager_facial_has_frames(const c_facial_animation_channel *channel)
{
    return channel->m_blink_weight.m_value > 0;
}
static __forceinline bool animation_manager_facial_needs_update(const c_facial_animation_channel *channel)
{
    // match: 0x2a0de8: the guarded flag tests extract the emotion bit before the branch on the lipsync bit.
    bool lipsync_weights_nonzero = channel->m_state_flags.valid_bit(k_facial_animation_state_lipsync_weights_nonzero_bit) &&
        channel->m_state_flags.test(k_facial_animation_state_lipsync_weights_nonzero_bit);
    bool emotion_weights_nonzero = channel->m_state_flags.valid_bit(k_facial_animation_state_emotion_weights_nonzero_bit) &&
        channel->m_state_flags.test(k_facial_animation_state_emotion_weights_nonzero_bit);
    return lipsync_weights_nonzero || emotion_weights_nonzero || animation_manager_facial_has_frames(channel) || channel->m_sound_definition_index != -1;
}

#ifdef HALO3_64BIT
extern "C" int animation_manager_render_time_node_orientations_requested(c_animation_manager *manager, void *argument)
#else
extern "C" int animation_manager_render_time_node_orientations_requested(c_animation_manager *manager, int argument)
#endif
{
    int result = 0;
    const c_mixing_board_definition *definition = mixing_board_definition_get_by_type(manager->m_mixing_board_definition_index);
    if (definition)
    {
        c_mixing_board_component_iterator<c_facial_animation_channel> iterator;
        c_facial_animation_channel *channel;
        iterator.setup(manager->get_mixing_board_buffer(), definition, _mixing_board_facial_animation_channel);
        while (iterator.next(&channel))
        {
            if (channel->valid() && animation_manager_facial_needs_update(channel))
            {
                result = 1;
                facial_animation_channel_get_nodes_moved_by_animation(channel, argument);
            }
        }
    }
    return result;
}


// @address 0xe6da0 ?update_mixing_board_components@c_animation_manager@@QBA_NP6AXPBUs_animation_event_data@@J@ZJ@Z
bool c_animation_manager::update_mixing_board_components(void (*event_callback)(const s_animation_event_data *, long), long user_param) const
{
 event_callback = object_animation_callback;
 bool result = false;
 const c_mixing_board_definition *definition = mixing_board_definition_get_by_type(m_mixing_board_definition_index);
 if (definition)
 {
  c_mixing_board_component_iterator<c_mixing_board_slider> slider_iterator;
  c_mixing_board_slider *slider;
  slider_iterator.setup(get_mixing_board_buffer(), definition, _mixing_board_slider);
  while (slider_iterator.next(&slider))
   result |= mixing_board_slider_update(slider);
  c_mixing_board_component_iterator<c_animation_channel> channel_iterator;
  c_animation_channel *channel;
  channel_iterator.setup(get_mixing_board_buffer(), definition, _mixing_board_animation_channel);
  while (channel_iterator.next(&channel))
  {
   if (!channel->valid())
    continue;
   result |= channel->update(this, event_callback, user_param);
  }
  c_mixing_board_component_iterator<c_aiming_channel> aiming_iterator;
  c_aiming_channel *aiming;
  aiming_iterator.setup(get_mixing_board_buffer(), definition, _mixing_board_aiming_channel);
  while (aiming_iterator.next(&aiming))
  {
   if (!aiming->valid())
    continue;
   bool changed = false;
   float target_yaw = aiming->m_target_yaw;
   float yaw = aiming->m_yaw;
   float yaw_difference = target_yaw - yaw;
   if (fabsf(yaw_difference) >= 0.0001f)
   {
    aiming->m_yaw = (target_yaw - yaw) * k_real_third + yaw;
    changed = true;
   }
   else
    aiming->m_yaw = target_yaw;
   float target_pitch = aiming->m_target_pitch;
   float pitch = aiming->m_pitch;
   float pitch_difference = target_pitch - pitch;
   if (fabsf(pitch_difference) >= 0.0001f)
   {
    aiming->m_pitch = (target_pitch - pitch) * k_real_third + pitch;
    changed = true;
   }
   else
    aiming->m_pitch = target_pitch;
   result |= changed;
  }
  c_mixing_board_component_iterator<c_facial_animation_channel> facial_iterator;
  c_facial_animation_channel *facial;
  facial_iterator.setup(get_mixing_board_buffer(), definition, _mixing_board_facial_animation_channel);
  while (facial_iterator.next(&facial))
  {
   if (!((const c_channel_base *)facial)->valid())
    continue;
   facial->update();
  }
 }
 return result;
}

// @address 0x2a06f0 ?get_mixing_board_node_orientations@c_animation_manager@@QAAXPBUrender_model_definition@@MPBV?$c_static_flags@$0PP@@@JPAUreal_orientation@@P6AXJPBVc_model_animation_graph@@Vc_animation_id@@PBKM@ZJ@Z
void c_animation_manager::get_mixing_board_node_orientations(const render_model_definition *render_model, float blend_ratio,
    const c_static_flags<255> *node_mask, long node_orientations_count, real_orientation *node_orientations,
    animation_manager_channel_callback callback, long user_data)
{
    const c_mixing_board_definition *definition = mixing_board_definition_get_by_type(this->m_mixing_board_definition_index);
    if (!definition)
        return;
    {
        c_mixing_board_component_iterator<c_animation_channel> iterator;
        c_animation_channel *channel;
        iterator.setup(get_mixing_board_buffer(), definition, _mixing_board_animation_channel);
        while (iterator.next(&channel))
        {
            if (!channel->valid())
                continue;
            float weight = blend_ratio;
            if (channel->parent_slider_valid())
            {
                t_short_fixed<13> slider_value = this->get_slider_value_from_chain(channel->get_parent_slider_index(),
                    channel->get_parent_slider_type());
                weight = slider_value.export_real() * weight;
            }
            ((c_animation_channel *)channel)
                ->apply_weighted_node_orientations(
                    render_model, weight, node_mask, node_orientations_count, node_orientations, 0, user_data);
        }
    }
    {
        c_mixing_board_component_iterator<c_auxilary_channel> aux_iterator;
        c_auxilary_channel *aux_channel;
        aux_iterator.setup(get_mixing_board_buffer(), definition, _mixing_board_auxilary_channel);
#if defined(_XBOX) && !defined(__clang__)
        const float half = k_real_half_pool[0];
#else
        const float half = 0.5f;
#endif
        while (aux_iterator.next(&aux_channel))
        {
            if (!aux_channel->valid())
                continue;
            float aux_weight = blend_ratio;
            if (aux_channel->parent_slider_valid())
            {
                t_short_fixed<13> slider_value = this->get_slider_value_from_chain(
                    aux_channel->get_parent_slider_index(), aux_channel->get_parent_slider_type());
                aux_weight = slider_value.export_real() * aux_weight;
            }
            if (!aux_channel->valid())
                continue;
            if ((bool)((aux_channel->m_playback_flags.get_unsafe() >> _animation_playback_acceleration_screen_bit) & 1))
            {
                float playback_ratio = ((const c_auxilary_channel *)aux_channel)->get_playback_ratio();
#if defined(_XBOX) && !defined(__clang__)
                // match: 0x2a06f0: 0.5f and 0.0001f load off one 0x82022dc0 GPR base (literal: a second lis in the loop)
                if (fabsf(playback_ratio - half) < k_real_half_pool[1747])
#else
                if (fabsf(playback_ratio - half) < 0.0001f)
#endif
                    continue;
            }
            ((c_channel_base *)aux_channel)
                ->internal_apply_weighted_node_orientations(aux_channel->m_animation_id, aux_channel->m_frame_time, render_model,
                    aux_weight, node_mask, node_orientations_count, node_orientations, 0, user_data, false);
        }
    }
    {
        c_mixing_board_component_iterator<c_aiming_channel> aim_iterator;
        c_aiming_channel *aim_channel;
        aim_iterator.setup(get_mixing_board_buffer(), definition, _mixing_board_aiming_channel);
        while (aim_iterator.next(&aim_channel))
        {
            if (!aim_channel->valid())
                continue;
            float aim_weight = blend_ratio;
            if (aim_channel->parent_slider_valid())
            {
                t_short_fixed<13> slider_value = this->get_slider_value_from_chain(
                    aim_channel->get_parent_slider_index(), aim_channel->get_parent_slider_type());
                aim_weight = slider_value.export_real() * aim_weight;
            }
            if (!aim_channel->valid())
                continue;
            const c_model_animation_graph *graph = (const c_model_animation_graph *)tag_get(0, aim_channel->m_graph_index);
            const animation_aiming_screen_bounds *bounds = graph->get_blend_screen_bounds(aim_channel->m_animation_id);
            if (!bounds)
                continue;
            const c_static_flags<255> *channel_node_mask =
                ((const c_channel_base *)aim_channel)->prepare_node_mask_flags(0, node_orientations_count);
            c_static_flags_no_init<255> combined_node_mask;
            const c_static_flags_no_init<255> *effective_node_mask;
            if (combine_node_flag_masks(channel_node_mask, node_mask, &combined_node_mask))
                effective_node_mask = &combined_node_mask;
            else
                effective_node_mask = 0;
            compute_node_orientations_from_blend_screen(aim_channel->m_graph_index, aim_channel->m_animation_id, node_orientations_count,
                aim_channel->m_yaw, aim_channel->m_pitch, bounds, aim_weight, (const flags256 *)effective_node_mask, node_orientations);
        }
    }
}


static __forceinline t_short_fixed<13> animation_manager_slider_value_from_chain(
    const c_animation_manager *manager, long slider_index, e_mixing_board_parent_slider_type type)
{
    t_short_fixed<13> value = manager->get_slider_value_from_chain(slider_index, type);
    return value;
}
// @address 0x2a0c38 ?get_mixing_board_render_time_node_orientations@c_animation_manager@@QAAXPBUrender_model_definition@@MPBV?$c_static_flags@$0PP@@@JPAUreal_orientation@@P6AXJPBVc_model_animation_graph@@Vc_animation_id@@PBKM@ZJ@Z
void c_animation_manager::get_mixing_board_render_time_node_orientations(const render_model_definition *render_model, float blend_ratio,
    const c_static_flags<255> *node_mask, long node_orientations_count, real_orientation *node_orientations,
    animation_node_orientations_callback animation_function, long user_data)
{
    const c_mixing_board_definition *definition = mixing_board_definition_get_by_type(m_mixing_board_definition_index);
    if (definition)
    {
        c_mixing_board_component_iterator<c_facial_animation_channel> iterator;
        c_facial_animation_channel *channel;
        iterator.setup(get_mixing_board_buffer(), definition, _mixing_board_facial_animation_channel);
        while (iterator.next(&channel))
        {
            if (channel->valid())
            {
                float weight = blend_ratio;
                if (channel->parent_slider_valid())
                    weight *= animation_manager_slider_value_from_chain(
                        this, channel->get_parent_slider_index(), channel->get_parent_slider_type())
                                  .export_real();
                ((c_facial_animation_channel *)channel)
                    ->apply_node_orientations(render_model, weight, node_mask, node_orientations_count, node_orientations, 0, user_data);
            }
        }
    }
}

// @address 0x2a0fe8 ?get_current_foot_tracking_state@c_animation_manager@@QBA_NJPAV?$c_enum@W4e_foot_tracking_state@@E$0A@$03@@PAMPAF@Z
bool c_animation_manager::get_current_foot_tracking_state(
    long foot_index, c_enum<e_foot_tracking_state, unsigned char, 0, 4> *state, float *fraction, short *target_frame) const
{
    bool result = false;
    if (m_state_channel.valid())
    {
        const c_model_animation *a = m_state_channel.get_animation();
        float position = m_state_channel.m_frame_position;
        float count = (float)a->get_frame_count();
        for (long i = 0; i < a->foot_tracking_data.count(); ++i)
        {
            const s_foot_tracking_data *f = &a->foot_tracking_data[i];
            if (f->foot_index == foot_index)
            {
                for (long j = 0; j < f->lock_sequences_count; ++j)
                {
                    const s_foot_lock_cycle *v = &f->lock_sequences[j];
                    if (test_value_in_range_with_wrapping(position, (float)v->begin_locking, (float)v->lock, count, fraction))
                    {
                        *state = k_foot_tracking_locking;
                        *target_frame = v->lock;
                        if (v->lock < v->begin_locking && position <= v->lock)
                            *target_frame = (short)m_state_channel.get_frame_index();
                        result = true;
                    }
                    else if (test_value_in_range_with_wrapping(position, (float)v->lock, (float)v->begin_unlocking, count, fraction))
                    {
                        *state = k_foot_tracking_locked;
                        *target_frame = v->lock;
                        *fraction = 1.0f;
                        if (v->begin_unlocking < v->lock && position <= v->begin_unlocking)
                            *target_frame = (short)m_state_channel.get_frame_index();
                        result = true;
                    }
                    else if (test_value_in_range_with_wrapping(position, (float)v->begin_unlocking, (float)v->unlock, count, fraction))
                    {
                        *state = k_foot_tracking_unlocking;
                        *target_frame = v->lock;
                        *fraction = 1.0f - *fraction;
                        if (v->unlock < v->begin_unlocking && position <= v->unlock)
                            *target_frame = (short)m_state_channel.get_frame_index();
                        result = true;
                    }
                    else if (test_value_in_range_with_wrapping(position, (float)v->unlock, (float)v->begin_locking, count, fraction))
                    {
                        *state = k_foot_tracking_unlocked;
                        *target_frame = v->lock;
                        *fraction = 0.0f;
                        if (v->begin_locking < v->unlock && position <= v->begin_locking)
                            *target_frame = (short)m_state_channel.get_frame_index();
                        result = true;
                    }
                }
            }
        }
    }
    return result;
}

// @address 0x2a13c0 ?set_goal@c_animation_manager@@QAA_NJJJJJK@Z
bool c_animation_manager::set_goal(long input_mode_name, long input_weapon_class_name, long input_weapon_type_name, long input_state_name, long flags, unsigned long playback_flags)
{
 bool result = false;
 s_animation_state_change_settings settings;
 settings.flags.clear();
 if (recommend_state_change(input_mode_name, input_weapon_class_name, input_weapon_type_name, input_state_name, flags, playback_flags, &settings))
  result = execute_state_change(&settings);
 return result;
}

// @address 0x2a1450 ?set_target_emotion_by_name@c_animation_manager@@QAAXJMM@Z
void c_animation_manager::set_target_emotion_by_name(long emotion_name, float input_weight, float input_seconds)
{
    c_facial_animation_channel *channel = get_mixing_board_facial_animation_channel();
    if (channel)
        channel->set_target_emotion_by_name(emotion_name, input_weight, input_seconds);
}

// @address 0xe61f0 animation_manager_update_interpolators

bool animation_manager_update_interpolators(c_animation_manager *manager)
{
    bool result = manager->m_animation_node_interpolator.update();
    if (manager->m_animation_node_interpolator.finished())
        manager->m_animation_node_interpolator.disable();
    return result;
}

// @address 0xf8300 ?internal_validate_goal_state@c_animation_manager@@ABA_NJJJJJPAUs_animation_goal_settings@@0PAVc_animation_id@@@Z
static __forceinline void *animation_manager_find_weapon_type(const c_model_animation_graph *graph, long mode_name, long class_name, long type_name)
{
    const c_weapon_class *weapon_class_definition = graph->find_weapon_class(mode_name, class_name);
    if (weapon_class_definition)
        return find_named_block_entry_with_size(&weapon_class_definition->m_types, type_name, sizeof(c_weapon_type));
    return 0;
}

bool c_animation_manager::internal_validate_goal_state(long input_mode_name, long input_weapon_class_name, long input_weapon_type_name, long input_state_name, long flags,
    // match: 0xf8300: __restrict keeps filtered_settings live in registers across find_action instead of spilling
    struct s_animation_goal_settings *__restrict filtered_settings, struct s_animation_goal_settings *__restrict actual_settings,
    class c_animation_id *animation_id) const
{
    bool valid = false;
    const c_model_animation_graph *graph = (const c_model_animation_graph *)((char
        *)global_tag_instances[datum_index_to_absolute_index(this->m_graph_tag_index)].definition);
    internal_determine_goal_state(input_mode_name, input_weapon_class_name, input_weapon_type_name, input_state_name, filtered_settings);
    *actual_settings = *filtered_settings;
    *animation_id = graph->find_action(filtered_settings->mode, filtered_settings->weapon_class, filtered_settings->weapon_type,
        filtered_settings->state,
        &actual_settings->mode, &actual_settings->weapon_class, &actual_settings->weapon_type);
    if (animation_id->valid()) {
        valid = true;
    } else {
        if (flags & FLAG(_allow_default_state)) {
            *animation_id = graph->find_action(filtered_settings->mode, filtered_settings->weapon_class, filtered_settings->weapon_type, _string_id_global__idle,
                &actual_settings->mode, &actual_settings->weapon_class, &actual_settings->weapon_type);
            if (animation_id->valid()) {
                actual_settings->state = _string_id_global__idle;
                valid = true;
            }
        }
        if (!animation_id->valid() && (flags & FLAG(_animation_not_required))) {
            if (animation_manager_find_weapon_type(graph, filtered_settings->mode, filtered_settings->weapon_class, filtered_settings->weapon_type)) {
                valid = true;
            } else if (animation_manager_find_weapon_type(graph, filtered_settings->mode, filtered_settings->weapon_class, _string_id_global__any)) {
                valid = true;
                actual_settings->weapon_type = _string_id_global__any;
            } else if (animation_manager_find_weapon_type(graph, filtered_settings->mode, _string_id_global__any, filtered_settings->weapon_type)) {
                valid = true;
                actual_settings->weapon_class = _string_id_global__any;
            } else if (animation_manager_find_weapon_type(graph, filtered_settings->mode, _string_id_global__any, _string_id_global__any)) {
                valid = true;
                actual_settings->weapon_class = _string_id_global__any;
                actual_settings->weapon_type = _string_id_global__any;
            } else if (animation_manager_find_weapon_type(graph, _string_id_global__any, _string_id_global__any, _string_id_global__any)) {
                valid = true;
                actual_settings->mode = _string_id_global__any;
                actual_settings->weapon_class = _string_id_global__any;
                actual_settings->weapon_type = _string_id_global__any;
            }
        }
    }
    if (!valid && input_state_name == _string_id_global__user_animation && (flags & FLAG(_animation_not_required))) {
        actual_settings->mode = _string_id_global__combat;
        actual_settings->weapon_class = _string_id_global__any;
        actual_settings->weapon_type = _string_id_global__any;
        actual_settings->state = _string_id_global__user_animation;
        valid = true;
    }
    return valid;
}

// @address 0x1205f8 ?apply_transition_delta@c_animation_manager@@AAAXMPAUreal_orientation@@@Z
static __forceinline bool transition_channel_valid(const c_channel_base *channel)
{
    return channel->m_initialized && channel->m_graph_index != -1 && (unsigned short)channel->m_animation_id.m_index < 0x8000;
}

static __forceinline void animation_manager_apply_root_delta(const real_vector3d *translation, float ratio, float scale, real_orientation
    *orientation)
{
    real_vector3d delta;
    delta.i = translation->i * (ratio * scale);
    delta.j = translation->j * (ratio * scale);
    delta.k = translation->k * (ratio * scale);
    orientation->translation.n[0] += delta.i;
    orientation->translation.n[1] += delta.j;
    orientation->translation.n[2] += delta.k;
}

void c_animation_manager::apply_transition_delta(float scale, real_orientation *out_node_orientation)
{
    if ((m_internal_flags & FLAG(_animation_manager_sliding_transition)) == 0)
        return;

    if (!transition_channel_valid(&m_transition_channel))
        return;

    float ratio = 0.0f;
    if (transition_channel_valid(&m_transition_channel))
        ratio = m_transition_channel.m_frame_ratio;

    animation_manager_apply_root_delta(&m_transition_delta, ratio, scale, out_node_orientation);
}

// @address 0x2a0500 ?get_node_orientations@c_animation_manager@@QAAXPBUrender_model_definition@@MPBV?$c_static_flags@$0PP@@@JPAUreal_orientation@@P6AXJPBVc_model_animation_graph@@Vc_animation_id@@PBKM@ZJ@Z
void c_animation_manager::get_node_orientations(const render_model_definition *render_model, float blend_ratio,
    const c_static_flags<255> *node_mask, long node_orientations_count, real_orientation *node_orientations,
    animation_manager_channel_callback callback, long user_data)
{
    // match: 0x2a0500: the channels get no callback (every caller passes 0; March forwards callback): the image loads li 0
    if (m_graph_tag_index == -1)
        return;
    if (transition_channel_valid(&m_transition_channel))
    {
        m_transition_channel.apply_weighted_node_orientations(render_model, blend_ratio, node_mask, node_orientations_count, node_orientations,
            0, user_data);
        if (node_orientations_count > 0 && (!node_mask || node_mask->test(0)))
            apply_transition_delta(blend_ratio, node_orientations);
    }
    else if (transition_channel_valid(&m_state_channel))
    {
        m_state_channel.apply_weighted_node_orientations(render_model, blend_ratio, node_mask, node_orientations_count, node_orientations, 0,
            user_data);
    }
    get_mixing_board_node_orientations(render_model, blend_ratio, node_mask, node_orientations_count, node_orientations, 0, user_data);
}


static __forceinline void animation_manager_set_id_components(c_animation_id *destination, short graph_index, short animation_index)
{
 destination->m_index = animation_index;
 destination->m_subgraph = graph_index;
}

static __forceinline void animation_manager_assign_blend_id(c_animation_channel_settings *settings, long blend_index, const c_animation_id &source)
{
 animation_manager_set_id_components(&settings->m_blended_animation_id[blend_index], source.m_subgraph, source.m_index);
}

static __forceinline bool animation_manager_channel_valid_on_graph_change(const c_animation_channel *channel)
{
 return channel->m_initialized && channel->m_graph_index != -1 && (unsigned short)channel->m_animation_id.m_index < 0x8000;
}

// @address 0x310818 ?set_frame_position_from_playback_ratio@c_animation_channel@@QAAXM@Z
static __forceinline float animation_manager_channel_playback_ratio(const c_animation_channel *channel)
{
 float result = 0.0f;
 if (animation_manager_channel_valid_on_graph_change(channel))
  result = channel->m_frame_ratio;
 return result;
}

// match: 0x29f978: keep the setup path inlined here while 0x28e698 and 0xed798 stay out of line.
static __forceinline bool animation_manager_setup_on_graph_change(
    const c_animation_manager *manager, c_animation_channel *channel, c_animation_channel_settings *settings)
{
 bool result = false;
 if (manager->m_graph_tag_index != -1)
 {
  settings->m_graph_index = manager->m_graph_tag_index;
  if (channel->setup_channel(settings))
   result = true;
 }
 return result;
}

// @address 0x29f978 ?update_animation_channel_on_graph_change@c_animation_manager@@QBA_NPAVc_animation_channel@@JJ@Z
bool c_animation_manager::update_animation_channel_on_graph_change(c_animation_channel *anim_channel, long weapon_class_name, long weapon_type_name) const
{
 bool result = false;
 if (animation_manager_channel_valid_on_graph_change(anim_channel))
 {
  c_animation_channel_settings settings;
  anim_channel->get_channel_settings(&settings);
  settings.m_graph_index = m_graph_tag_index;
  settings.m_primary_animation_id = locate_new_animation_id_on_graph_change(settings.m_primary_animation_id, settings.m_impulse_name,
      (e_animation_graph_location)(signed char)settings.m_graph_location.m_storage, weapon_class_name, weapon_type_name);
  for (long blend_index = 0; blend_index < 2; ++blend_index)
  {
   short &animation_index = settings.m_blended_animation_id[blend_index].m_index;
   if ((unsigned short)animation_index < 0x8000)
   {
    animation_manager_assign_blend_id(&settings, blend_index,
        locate_new_animation_id_on_graph_change(settings.m_blended_animation_id[blend_index], settings.m_impulse_name,
            (e_animation_graph_location)(signed char)settings.m_graph_location.m_storage, weapon_class_name, weapon_type_name));
    if ((unsigned short)animation_index >= 0x8000)
     settings.m_blended_animation_weight[blend_index] = 0.0f;
   }
  }
  if (settings.m_primary_animation_id.valid())
  {
   float playback_ratio = animation_manager_channel_playback_ratio(anim_channel);
   result = animation_manager_setup_on_graph_change(this, anim_channel, &settings);
   if (result)
    anim_channel->set_frame_position_from_playback_ratio(playback_ratio);
  }
  if (!result)
   anim_channel->reset();
 }
 return result;
}


// an object's identity in a scenario (unique id, origin bsp, type and source)


// @address 0x1e3748 map_variant_validate_for_all_engines
extern "C" void map_variant_validate_for_all_engines(c_map_variant *map_variant)
{
  map_variant_validate_for_object_objective_games(map_variant, 0);
  map_variant_validate_for_object_objective_games(map_variant, 6);
  long asymmetric = 0;
  long symmetric = 0;
  long scenario_count = map_variant->m_number_of_scenario_objects;
  long first = map_variant->m_object_type_start_index[10];
  for (long index = first; index < scenario_count; index++) {
    s_variant_object_datum *object = &map_variant->m_variant_objects[index];
    if (object->multiplayer_game_object_properties.cached_object_type == _territory_area && !object->flags.test(_map_variant_scenario_object_removed)) {
      if (object->multiplayer_game_object_properties.flags.test(_map_variant_symmetric_placement)) symmetric++;
      if (object->multiplayer_game_object_properties.flags.test(_map_variant_asymmetric_placement)) asymmetric++;
    }
  }
  for (long index = map_variant->m_number_of_scenario_objects; index < map_variant->m_number_of_variant_objects; index++) {
    s_variant_object_datum *object = &map_variant->m_variant_objects[index];
    if (!object->flags.is_empty() && object->multiplayer_game_object_properties.cached_object_type == _territory_area) {
      if (object->multiplayer_game_object_properties.flags.test(_map_variant_symmetric_placement)) symmetric++;
      if (object->multiplayer_game_object_properties.flags.test(_map_variant_asymmetric_placement)) asymmetric++;
    }
  }
  if (!symmetric || !asymmetric) {
    for (long index = first; index < scenario_count; index++) {
      s_variant_object_datum *object = &map_variant->m_variant_objects[index];
      if (object->multiplayer_game_object_properties.cached_object_type == _territory_area) {
        const s_scenario_multiplayer_object_properties *properties = map_variant_get_object_scenario_multiplayer_properties(map_variant, index);
        if (properties && (properties->game_engine_symmetric_placement == _game_engine_disregard_symmetry_for_placement || (properties->game_engine_symmetric_placement == _game_engine_asymmetric_placement && !asymmetric) || (properties->game_engine_symmetric_placement == _game_engine_symmetric_placement && !symmetric))) {
          object->flags.set_unsafe((object->flags.get_unsafe() & ~(FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_scenario_object_bit) |
              FLAG(_map_variant_scenario_object_removed))) | (FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_scenario_object_bit)));
          object->multiplayer_game_object_properties.team_affiliation = _map_variant_team_designator_neutral;
          object->multiplayer_game_object_properties.flags.set(_map_variant_symmetric_placement, true);
          object->multiplayer_game_object_properties.flags.set(_map_variant_asymmetric_placement, true);
          if (properties->game_engine_symmetric_placement != _game_engine_disregard_symmetry_for_placement) {
            if (properties->game_engine_symmetric_placement == _game_engine_asymmetric_placement) {
              object->multiplayer_game_object_properties.flags.set(_map_variant_symmetric_placement, false);
              asymmetric++;
            } else {
              symmetric++;
              object->multiplayer_game_object_properties.flags.set(_map_variant_asymmetric_placement, false);
            }
          } else {
            symmetric++;
            asymmetric++;
          }
          if (symmetric && asymmetric) break;
        }
      }
    }
  }
  {
    long count = 0;
    for (long index = first; index < scenario_count; index++) {
      s_variant_object_datum *object = &map_variant->m_variant_objects[index];
      if (object->multiplayer_game_object_properties.cached_object_type == _koth_hill_area && !object->flags.test(_map_variant_scenario_object_removed)) count++;
    }
    if (!count) {
      for (long index = map_variant->m_number_of_scenario_objects; index < map_variant->m_number_of_variant_objects; index++) {
        s_variant_object_datum *object = &map_variant->m_variant_objects[index];
        if (!object->flags.is_empty() && object->multiplayer_game_object_properties.cached_object_type == _koth_hill_area) count++;
      }
      if (!count) {
        for (long index = first; index < scenario_count; index++) {
          s_variant_object_datum *object = &map_variant->m_variant_objects[index];
          if (object->multiplayer_game_object_properties.cached_object_type == _koth_hill_area && object->flags.test(_map_variant_scenario_object_removed)) {
            object->flags.set_unsafe((object->flags.get_unsafe() & ~(FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_scenario_object_bit) |
                FLAG(_map_variant_scenario_object_removed))) | (FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_scenario_object_bit)));
            break;
          }
        }
      }
    }
  }
  {
    long count = 0;
    for (long index = first; index < scenario_count; index++) {
      s_variant_object_datum *object = &map_variant->m_variant_objects[index];
      if (object->multiplayer_game_object_properties.cached_object_type == _oddball_spawn_location && !object->flags.test(_map_variant_scenario_object_removed)) count++;
    }
    if (!count) {
      for (long index = map_variant->m_number_of_scenario_objects; index < map_variant->m_number_of_variant_objects; index++) {
        s_variant_object_datum *object = &map_variant->m_variant_objects[index];
        if (!object->flags.is_empty() && object->multiplayer_game_object_properties.cached_object_type == _oddball_spawn_location) count++;
      }
      if (!count) {
        for (long index = first; index < scenario_count; index++) {
          s_variant_object_datum *object = &map_variant->m_variant_objects[index];
          if (object->multiplayer_game_object_properties.cached_object_type == _oddball_spawn_location && object->flags.test(_map_variant_scenario_object_removed)) {
            object->flags.set_unsafe((object->flags.get_unsafe() & ~(FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_scenario_object_bit) |
                FLAG(_map_variant_scenario_object_removed))) | (FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_scenario_object_bit)));
            break;
          }
        }
      }
    }
  }
  {
    long count = 0;
    for (long index = first; index < scenario_count; index++) {
      s_variant_object_datum *object = &map_variant->m_variant_objects[index];
      if (object->multiplayer_game_object_properties.cached_object_type == _juggernaut_destination_zone && !object->flags.test(_map_variant_scenario_object_removed)) count++;
    }
    if (!count) {
      for (long index = map_variant->m_number_of_scenario_objects; index < map_variant->m_number_of_variant_objects; index++) {
        s_variant_object_datum *object = &map_variant->m_variant_objects[index];
        if (!object->flags.is_empty() && object->multiplayer_game_object_properties.cached_object_type == _juggernaut_destination_zone) count++;
      }
      if (!count) {
        for (long index = first; index < scenario_count; index++) {
          s_variant_object_datum *object = &map_variant->m_variant_objects[index];
          if (object->multiplayer_game_object_properties.cached_object_type == _juggernaut_destination_zone && object->flags.test(_map_variant_scenario_object_removed)) {
            object->flags.set_unsafe((object->flags.get_unsafe() & ~(FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_scenario_object_bit) |
                FLAG(_map_variant_scenario_object_removed))) | (FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_scenario_object_bit)));
            break;
          }
        }
      }
    }
  }
  asymmetric = 0;
  symmetric = 0;
for (long index = first; index < scenario_count; index++) {
    s_variant_object_datum *object = &map_variant->m_variant_objects[index];
    if (object->multiplayer_game_object_properties.cached_object_type == _vip_destination_zone && !object->flags.test(_map_variant_scenario_object_removed)) {
      if (object->multiplayer_game_object_properties.flags.test(_map_variant_symmetric_placement)) symmetric++;
      if (object->multiplayer_game_object_properties.flags.test(_map_variant_asymmetric_placement)) asymmetric++;
    }
  }
  for (long index = map_variant->m_number_of_scenario_objects; index < map_variant->m_number_of_variant_objects; index++) {
    s_variant_object_datum *object = &map_variant->m_variant_objects[index];
    if (!object->flags.is_empty() && object->multiplayer_game_object_properties.cached_object_type == _vip_destination_zone) {
      if (object->multiplayer_game_object_properties.flags.test(_map_variant_symmetric_placement)) symmetric++;
      if (object->multiplayer_game_object_properties.flags.test(_map_variant_asymmetric_placement)) asymmetric++;
    }
  }
  if (!symmetric || !asymmetric) {
    for (long index = first; index < scenario_count; index++) {
      s_variant_object_datum *object = &map_variant->m_variant_objects[index];
      if (object->multiplayer_game_object_properties.cached_object_type == _vip_destination_zone) {
        const s_scenario_multiplayer_object_properties *properties = map_variant_get_object_scenario_multiplayer_properties(map_variant, index);
        if (properties && (properties->game_engine_symmetric_placement == _game_engine_disregard_symmetry_for_placement || (properties->game_engine_symmetric_placement == _game_engine_asymmetric_placement && !asymmetric) || (properties->game_engine_symmetric_placement == _game_engine_symmetric_placement && !symmetric))) {
          object->flags.set_unsafe((object->flags.get_unsafe() & ~(FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_scenario_object_bit) |
              FLAG(_map_variant_scenario_object_removed))) | (FLAG(_map_variant_occupied_slot) | FLAG(_map_variant_scenario_object_bit)));
          object->multiplayer_game_object_properties.team_affiliation = _map_variant_team_designator_neutral;
          object->multiplayer_game_object_properties.flags.set(_map_variant_symmetric_placement, true);
          object->multiplayer_game_object_properties.flags.set(_map_variant_asymmetric_placement, true);
          if (properties->game_engine_symmetric_placement != _game_engine_disregard_symmetry_for_placement) {
            if (properties->game_engine_symmetric_placement == _game_engine_asymmetric_placement) {
              object->multiplayer_game_object_properties.flags.set(_map_variant_symmetric_placement, false);
              asymmetric++;
            } else {
              symmetric++;
              object->multiplayer_game_object_properties.flags.set(_map_variant_asymmetric_placement, false);
            }
          } else {
            symmetric++;
            asymmetric++;
          }
          if (symmetric && asymmetric) break;
        }
      }
    }
  }
}

// @address 0xf1b40 ?read_state_motion_data@c_animation_manager@@QBAXJPATreal_vector3d@@PAM@Z
void c_animation_manager::read_state_motion_data(long object_index, real_vector3d *velocity, float *yaw_rate) const
{
 if (m_transition_channel.valid()) {
  m_transition_channel.get_motion_data(velocity, yaw_rate);
 } else if (m_state_channel.valid()) {
  m_state_channel.get_motion_data(velocity, yaw_rate);
 } else {
  float zero = k_real_zero_storage;
  const volatile real_vector3d &zero_velocity = k_real_math_zero_vector3d_storage;
  // match: 0xf1b40: word stores emit stw instead of stfs, and the volatile load keeps the pool base in r10 instead of r9.
  long x = zero_velocity.words[0];
  *yaw_rate = zero;
  velocity->words[0] = x;
  velocity->words[1] = k_real_math_zero_vector3d_storage.words[1];
  velocity->words[2] = k_real_math_zero_vector3d_storage.words[2];
 }
}

static __forceinline void animation_manager_capture_angles(const c_aiming_channel *channel, c_aiming_channel_settings *settings)
{
 bool valid = channel->valid();
 if (valid)
 {
  settings->m_angles_are_valid = true;
  settings->m_angles = channel->m_angles;
 }
 else
 {
  settings->m_angles_are_valid = true;
  settings->m_pitch = 0.0f;
  settings->m_yaw = 0.0f;
 }
}

// @address 0x131668 ?setup_aiming_channel@c_animation_manager@@QBA_NPAVc_aiming_channel@@JJJK@Z
bool c_animation_manager::setup_aiming_channel(c_aiming_channel *aiming_channel, long weapon_class_name, long weapon_type_name, long impulse_name, unsigned long
    playback_flags) const
{
 bool result = false;
 if (weapon_class_name == _string_id_global__current || weapon_class_name == -1)
  weapon_class_name = m_goal_settings.weapon_class;
 if (weapon_type_name == _string_id_global__current || weapon_type_name == -1)
  weapon_type_name = m_goal_settings.weapon_type;
 if (m_graph_tag_index != -1)
 {
  c_animation_id animation = animation_manager_get_graph(this)->find_overlay(m_goal_settings.mode, weapon_class_name, weapon_type_name, impulse_name, 0, 0, 0);
  const bool use_angles = true;
  char location = _animation_graph_overlay;
  if (!animation.valid())
  {
   animation = find_state_animation_id(weapon_class_name, weapon_type_name, impulse_name);
   location = use_angles;
  }
  c_aiming_channel_settings settings;
  animation_manager_capture_angles(aiming_channel, &settings);
  settings.m_graph_index = m_graph_tag_index;
  settings.m_primary_animation_id = animation;
  settings.m_impulse_name = impulse_name;
  settings.m_graph_location = (e_animation_graph_location)location;
  // match: 0x131668: the image ignores playback_flags (every caller passes 0; March sets the flags from it): +4 bytes otherwise
  settings.m_playback_flags.set_unsafe(0);
  bool setup = false;
  if (m_graph_tag_index != -1)
  {
   settings.m_graph_index = m_graph_tag_index;
   if (aiming_channel->setup_channel(&settings))
    setup = use_angles;
  }
  result = setup;
 }
 return result;
}


static __forceinline char *animation_manager_overlay_tag_get(const int &index)
{
 return ((char *)global_tag_instances[datum_index_to_absolute_index(index)].definition);
}


static __forceinline bool animation_manager_next_object_overlay(const c_animation_manager *manager, object_overlay_iterator *iterator)
{
 const c_model_animation_graph *graph = (const c_model_animation_graph *)animation_manager_overlay_tag_get(manager->m_graph_tag_index);
 short index = (short)(iterator->subgraph + 1);
 bool found;
 if (index < graph->m_object_overlays.count) {
  iterator->subgraph = index;
  const s_object_overlay *overlay = &((const s_object_overlay *)graph->m_object_overlays.address)[index];
  iterator->object_function_reference = overlay->object_function_reference;
  iterator->mode = overlay->mode;
  iterator->animation_id = overlay->animation;
  found = true;
 } else {
  found = false;
 }
 return found;
}
static __forceinline bool animation_manager_id_valid(const c_animation_id *id)
{
 return id->m_index >= 0;
}
static __forceinline const c_model_animation *animation_manager_overlay_animation(const c_animation_channel *channel)
{
 const c_model_animation *animation = 0;
 if (animation_manager_id_valid(&channel->m_animation_id)) {
  const c_model_animation *part = 0;
  ((const c_model_animation_graph *)animation_manager_overlay_tag_get(channel->m_graph_index))
      ->get_graph_and_animation(channel->m_animation_id, 0, &part);
  animation = part;
 }
 return animation;
}
static __forceinline bool animation_manager_setup_object_overlay(const c_animation_manager *manager, c_animation_channel *channel, c_animation_id id)
{
 bool result = false;
 if (manager->m_graph_tag_index != -1) {
  c_animation_channel_settings settings;
  settings.m_graph_index = manager->m_graph_tag_index;
  settings.m_primary_animation_id = id;
  settings.m_playback_flags.m_storage = (FLAG(_animation_playback_autoplay_bit) | FLAG(_animation_playback_allow_random_start) | FLAG(_animation_playback_allow_random_speed) |
          FLAG(_animation_playback_allow_random_variation) | FLAG(_animation_playback_force_subframe_interpolation));
  result = animation_manager_setup_on_graph_change(manager, channel, &settings);
 }
 return result;
}
// @address 0x333f30 ?object_apply_function_overlay_node_orientations@@YAXJPBUrender_model_definition@@PAVc_animation_manager@@PBV?$c_static_flags@$0PP@@@JPAUreal_orientation@@@Z
void object_apply_function_overlay_node_orientations(long function_object_index, const render_model_definition *render_model,
    c_animation_manager *animation_manager, const c_static_flags<255> *node_mask, long node_orientations_count, real_orientation *node_orientations)
{
 object_overlay_iterator iterator;
 c_animation_channel channel;
 while (animation_manager_next_object_overlay(animation_manager, &iterator)) {
  if (iterator.object_function_reference && animation_manager_setup_object_overlay(animation_manager, &channel, iterator.animation_id)) {
   const c_model_animation *animation = animation_manager_overlay_animation(&channel);
   float magnitude;
   bool deterministic;
   object_get_function_value(function_object_index, iterator.object_function_reference, animation_manager->m_graph_tag_index, &magnitude, &deterministic);
   if (iterator.mode == _object_overlay_mode_frame) {
    (&channel)->set_frame_position((float)(animation->get_frame_count() - 1) * magnitude);
    channel.apply_weighted_node_orientations(render_model, 1.0f, node_mask, node_orientations_count, node_orientations, 0, function_object_index);
   } else if (iterator.mode == _object_overlay_mode_scale) {
    unsigned long ticks = game_time_globals->time + function_object_index;
    float rfT0 = game_time_globals->tick_length;
    float frame = (float)fmod((double)((float)ticks * rfT0 * 0.033333335f), (double)animation->get_frame_count());
    (&channel)->set_frame_position(frame);
    channel.apply_weighted_node_orientations(render_model, magnitude, node_mask, node_orientations_count, node_orientations, 0, function_object_index);
   }
  }
 }
 (&channel)->initialize();
}


// @address 0xef630 ?update_animation_channel@c_animation_manager@@QBA_NPAVc_animation_channel@@P6AXPBUs_animation_event_data@@J@ZJ@Z
bool c_animation_manager::update_animation_channel(
    c_animation_channel *animation_channel, void (*event_callback)(const s_animation_event_data *, long), long user_param) const
{
    bool result = false;
    if (m_graph_tag_index != -1 && animation_channel->valid() && !(m_flags & FLAG(_animation_manager_pause_animation)))
        result = animation_channel->update(this, event_callback, user_param);
    return result;
}

struct real_matrix4x3;


// @address 0x35e198 process_weapon_ik
extern "C" void process_weapon_ik(long unit_index, long weapon_index, long node_matrices_count, real_matrix4x3 *node_matrices)
{
 object_datum *object = ((object_header_datum *)object_header_data->data)[datum_index_to_absolute_index(unit_index)].datum;
 const c_animation_manager *manager = (const c_animation_manager *)((char *)object + object->animation.offset);
 if (manager->valid() && weapon_index != -1) {
  t_short_fixed<13> slider_value = manager->get_slider_value_from_chain(_biped_slider_mode_ik, _mixing_board_parent_slider_regular);
  bool active = slider_value.m_value > 0;
  float weight = slider_value.export_real();
  if (active) {
   ik_point_iterator target;
   target.marker_name = -1;
   target.attach_to_marker_name = -1;
   target.index = -1;
   target.pass = ik_point_iterator::_source_mode_and_weapon;
   target.mode_name = -1;
   target.weapon_class_name = -1;
   process_all_ik_points(unit_index, weapon_index, -1, false, weight, manager, &target, node_matrices_count, node_matrices);
  }
 }
}


static __forceinline bool animation_manager_locomotion_state(long state)
{
 return state == _string_id_global__move_front || state == _string_id_global__move_back || state == _string_id_global__move_left || state == _string_id_global__move_right;
}

// @address 0xf90f0 animation_manager_update_analog_movement_from_throttle
extern "C" bool animation_manager_update_analog_movement_from_throttle(
    c_animation_manager *manager, long object_index, const real_vector3d *throttle, float force_blend_damping_scale, bool force_walking)
{
 bool result = false;
 bool current = animation_manager_locomotion_state(manager->m_goal_settings.state);
 bool previous = animation_manager_locomotion_state(manager->m_previous_goal.state);
 if (manager->m_transition_channel.valid()) {
  if (current || previous)
   result = manager->m_transition_channel.update_analog_blend_from_throttle(throttle, force_blend_damping_scale, force_walking);
 } else if (current) {
  result = manager->m_state_channel.update_analog_blend_from_throttle(throttle, force_blend_damping_scale, force_walking);
 }
 return result;
}
__forceinline void s_animation_state_change_settings::clear()
{
    goal.mode = _string_id_global__default;
    goal.weapon_class = _string_id_global__any;
    goal.weapon_type = _string_id_global__any;
    goal.state = _string_id_global__idle;
    transition.clear();
    state.clear();
    flags.clear();
    interpolation_time = 0.0f;
}
static __forceinline bool animation_manager_animation_loops(long state)
{
    bool result = false;
    for (long index = 0; index < 28; index++)
    {
        if (state == g_looping_animation_list[index])
        {
            result = true;
            break;
        }
    }
    return result;
}


static __forceinline bool animation_manager_recommend_playback_flag(unsigned short flags, long bit) { return ((flags >> bit) & 1) != 0; }
bool c_animation_manager::recommend_state_change(long input_mode_name, long input_weapon_class_name, long input_weapon_type_name, long input_state_name, long goal_flags,
    unsigned long playback_flags, s_animation_state_change_settings *settings) const
{
    float yaw_rate;
    bool result = false;
    s_animation_goal_settings requested = { input_mode_name, input_weapon_class_name, input_weapon_type_name, input_state_name };
    settings->clear();
    settings->state.m_graph_index = m_graph_tag_index;
    settings->transition.m_graph_index = m_graph_tag_index;
    settings->flags.set_unsafe((unsigned short)goal_flags);
    settings->interpolation_time = 0.26666668f;
    c_animation_id animation;
    s_animation_goal_settings filtered;
    s_animation_goal_settings actual;
    if (internal_validate_goal_state(requested.mode, requested.weapon_class, requested.weapon_type, requested.state, goal_flags, &filtered, &actual,
        &animation))
    {
        settings->goal = filtered;
        c_flags<e_goal_settings_comparison_bits, unsigned long, 4> difference = ((const s_animation_goal_settings
            *)&m_goal_settings)->compare_goals(filtered);
        if (difference.is_empty() && m_state_channel.valid() && m_state_channel.m_impulse_name == actual.state && !(goal_flags & FLAG(_stop_current_animation)))
        {
            get_current_settings(settings);
            const c_model_animation *current = m_state_channel.get_dominant_animation();
            if (current && current->private_loop_frame_index == 0 &&
                !animation_manager_recommend_playback_flag(m_state_channel.m_playback_flags.get_unsafe(), _animation_playback_no_random_variation_on_loop))
                apply_random_permutations_to_settings(&settings->state);
            result = true;
        }
        else if (!animation.valid())
            result = (goal_flags & FLAG(_animation_not_required)) != 0;
        else
        {
            result = true;
            settings->state.m_graph_index = m_graph_tag_index;
            settings->state.m_primary_animation_id = animation;
            settings->state.m_impulse_name = actual.state;
            settings->state.m_graph_location = _animation_graph_action;
            settings->state.m_playback_flags.set_unsafe((unsigned short)playback_flags);
            if (m_state_channel.valid())
            {
                if (goal_flags & FLAG(_transfer_inverted_relative_frame_position))
                    settings->state.m_playback_ratio = m_state_channel.get_playback_ratio_remaining();
                else if (goal_flags & FLAG(_transfer_relative_frame_position))
                    settings->state.m_playback_ratio = m_state_channel.get_playback_ratio();
            }
            if (!settings->state.m_playback_flags.test(_animation_playback_loop_bit) &&
                animation_manager_animation_loops(settings->state.m_impulse_name))
                settings->state.m_playback_flags.set(_animation_playback_loop_bit, true);
            long blend_state = -1;
            if (!(goal_flags & FLAG(_disable_analog_blending)))
            {
                c_animation_id blend;
                blend = locate_blend_animation(filtered.mode, filtered.weapon_class, filtered.weapon_type, filtered.state, &blend_state);
                if (blend.valid())
                {
                    settings->state.m_blended_animation_id[0] = blend;
                    float weight = 0.0f;
                    c_animation_id blended = m_state_channel.get_blended_animation_id(0, &weight);
                    if (blended.valid())
                        settings->state.m_blended_animation_weight[0] = weight;
                    else if (animation_manager_get_graph(this)->animation_contains_movement_data(animation) &&
                        animation_manager_get_graph(this)->animation_contains_movement_data(blend))
                    {
                        real_vector3d velocity;
                        read_state_motion_data(-1, &velocity, &yaw_rate);
                        float blend_ratio;
                        compute_blend_ratio_between_animations_from_desired_velocity(
                            animation_manager_get_graph(this), animation, blend, &velocity, false, &blend_ratio, &weight);
                        settings->state.m_blended_animation_weight[0] = blend_ratio;
                        settings->state.m_playback_speed = weight;
                    }
                }
            }
            if (!(goal_flags & FLAG(_disable_transitions)) && m_state_channel.valid())
            {
                long delay = 0;
                c_animation_id transition;
                transition = locate_transition_animation(m_goal_settings.mode, m_goal_settings.state, filtered.mode, filtered.state, &delay);
                if (transition.valid())
                {
                    settings->transition.m_graph_index = m_graph_tag_index;
                    settings->transition.m_primary_animation_id = transition;
                    settings->transition.m_impulse_name = filtered.state;
                    settings->transition.m_graph_location = _animation_graph_transition;
                    settings->transition.m_playback_flags.set_unsafe(FLAG(_animation_playback_autoplay_bit) |
                        FLAG(_animation_playback_allow_random_start) | FLAG(_animation_playback_allow_random_variation));
                    if (settings->state.m_blended_animation_id[0].valid() && blend_state != -1)
                    {
                        long blend_delay;
                        c_animation_id blend_transition;
                        blend_transition = locate_transition_animation(m_goal_settings.mode, m_goal_settings.state, filtered.mode, blend_state,
                            &blend_delay);
                        if (blend_transition.valid() && blend_delay == delay)
                        {
                            settings->transition.m_blended_animation_id[0] = blend_transition;
                            settings->transition.m_blended_animation_weight[0] = settings->state.m_blended_animation_weight[0];
                        }
                    }
                    else
                    {
                        float weight = 0.0f;
                        c_animation_id blended = m_state_channel.get_blended_animation_id(0, &weight);
                        if (blended.valid())
                        {
                            long matched_state = animation_manager_find_matched_state(m_goal_settings.state, g_matched_animation_states, 4);
                            if (matched_state != -1)
                            {
                                long blend_delay;
                                c_animation_id blend_transition;
                                blend_transition = locate_transition_animation(m_goal_settings.mode, matched_state, filtered.mode,
                                    filtered.state, &blend_delay);
                                if (blend_transition.valid() && blend_delay == delay)
                                {
                                    settings->transition.m_blended_animation_id[0] = blend_transition;
                                    settings->transition.m_blended_animation_weight[0] = weight;
                                }
                            }
                        }
                    }
                }
            }
            if (settings->transition.m_primary_animation_id.valid() && settings->state.m_primary_animation_id.valid())
            {
                bool contains_movement = m_state_channel.get_animation() &&
                    animation_manager_get_graph(this)->animation_contains_movement_data(m_state_channel.get_animation_id());
                if (contains_movement)
                {
                    const c_model_animation *next = animation_manager_get_graph(this)->get_animation(settings->state.m_primary_animation_id);
                    if (next && !animation_manager_get_graph(this)->animation_contains_movement_data(settings->state.m_primary_animation_id))
                        settings->transition.m_flags.m_storage |= FLAG(k_animation_channel_settings_lock_blend);
                }
            }
            apply_random_permutations_to_settings(&settings->state);
            apply_random_permutations_to_settings(&settings->transition);
        }
    }
    return result;
}
