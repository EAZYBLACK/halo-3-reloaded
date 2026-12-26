// blamlibxbox/animation_definitions.obj: from the records 0xe0028 0xe01e0 0xe0520 0xe09e8 0xe2080 0xe20f8 0xe2180 0xe8850 0xe88e0 0xe9830 0xeda90 0xeddc0 0x101fd0 0x1021d0 0x10a9f8 0x10f2f8 0x10f950 0x120980 0x120a90 0x1214b0 0x2fc010 0x2fc408 0x2fc468 0x2fc4c8 0x2fc658 0x2fc740 0x2fc828 0x2fc8d0 0x2fcb30 0x2fcbb8 0x2fcc58
// @compiler xdk6130
// @flags /TP /O2
#include "tag_files/string_ids.h"
#include "math/matrix_math_types.h"
#include "cache/cache_file_tag_resource_runtime_interface.h"
#include "animations/animation_definition_storage.h"
// @address 0x76b8d0 g_resource_runtime_manager
// @address 0x22578 k_real_zero_storage
// @address 0x3b0a4 k_real_math_identity_orientation_storage
// @address 0x3b0c4 k_real_math_identity_matrix_storage
#include "memory/tls_globals.h"
#include "multithreading/thread_tls.h"
#include <string.h>
#include "math/real_math.h"
#include "math/random_math_range.h"
#include "animations/animation_definitions_internal.h"
#include "animations/animation_definition_types.h"
#include "animations/mixing_board/channels/channel_base.h"
#include "math/matrix_math.h"
#include "animations/animation_id.h"
#include "cache/tag_resource_cache_thread_lock.h"
#include "animations/mixing_board/channels/anim_computation_flags_types.h"
#include "geometry/geometry_block_types.h"
// @rdata 0x8203b57c
static const float animation_definitions_frame_rate = 30.0f;
// @rdata 0x8203b4d0
static const float animation_definitions_minimum_time = 0.033333335f;
// @address 0x7f0f8c ?global_tag_instances@@3PBUcache_file_tag_instance@@B
// @address 0xf2078 ?valid@c_animation_data@@QBA_NXZ
// @address 0xace48 ?matrix4x3_from_point_and_quaternion@@YAXPAUreal_matrix4x3@@PBTreal_point3d@@PBUreal_quaternion@@@Z
// @address 0xf8878 ?get_next_weapon_type@c_animation_search_path_iterator@@QAAPBVc_weapon_type@@PAJ00@Z
#include "cseries/crt_xdk.h"
#include "cseries/cseries.h"
#include <math.h>

#include "tag_files/tag_groups.h"
#include "memory/datum_index.h"
#include "animations/animation_inheritence.h"
struct animation_graph_sound_reference { s_tag_reference sound; unsigned short flags, pad2; };
class c_weapon_class;
class c_animation_mode;
class c_weapon_type;
class ik_point_iterator;
struct animation_aiming_screen_bounds;
class c_model_animation_tag_resource_member;
class c_animation_data;
#include "animations/animation_manager.h"

#include "animations/animation_graph_node_types.h"
struct render_model_definition;
#include "animations/animation_node_orientations.h"
#include "animations/animation_search_path_iterator.h"
#include "animations/animation_event_data.h"
struct s_animation_blend_screen { long name; animation_aiming_screen_bounds bounds; };
struct s_foot_tracking_member {
    long foot_marker_name;
    real_bounds foot_range;
    long ankle_marker_name;
    real_bounds ankle_range;
    short default_setting;
    short pad26;
};
struct s_mode_foot_tracking { short member; short defaults; };

struct s_animation_transition_destination {
    long full_name;
    long mode_name;
    long name;
    char transition_type;
    char pad13;
    unsigned char index_a;
    unsigned char index_b;
    c_animation_id animation;
};
struct s_animation_transition_source {
    long full_name;
    long name;
    short pad8;
    unsigned char index_a;
    unsigned char index_b;
    s_tag_block destinations;
};

struct s_animation_ik_point { long marker; long parent; };
#include "animations/ik_point_iterator.h"

#include "animations/animation_data.h"
#include "math/random_math.h"
class c_model_animation_tag_resource_member
{
public:
    long UNUSED_animation_index;
    long production_checksum;
    short frame_count;
    unsigned char node_count;
    signed char movement_data_type;
    c_animation_data_sizes data_sizes;
    s_tag_data animation_tag_data;
};
typedef char animation_resource_member_size[(sizeof(c_model_animation_tag_resource_member) == 0x30) ? 1 : -1];
typedef char animation_resource_member_data_offset[(offsetof(c_model_animation_tag_resource_member, animation_tag_data) == 0x1c) ? 1 : -1];
class c_model_animation_tag_resource_group { public: long reference_count; long resource_handle; long definition; };
struct s_animation_resource_data { s_tag_block members; };

// Damage-type index to animation-name string id.
// @address 0x75e720 damage_type_string_id_list
long damage_type_string_id_list[4] = {
    _string_id_global__s_ping, _string_id_global__h_ping,
    _string_id_global__s_kill, _string_id_global__h_kill,
};

static __forceinline const c_model_animation_graph *definition_get_child(const c_model_animation_graph *definition, long index)
{
  if (index == -1)
    return definition;
  c_model_animation_graph *result = 0;
  if (index < definition->m_inheritance_block.count) {
    long tag_index = (*TAG_BLOCK_GET_ELEMENT(&definition->m_inheritance_block, index, s_animation_inheritence)).inherited_tag_reference.index;
    if (tag_index != -1)
      result = (c_model_animation_graph *)tag_get(0, tag_index);
  }
  return result;
}
static __forceinline const c_model_animation *definition_get_part(const c_model_animation_graph *definition, long index)
{
  c_model_animation *result = 0;
  if (index != -1)
    result = &((c_model_animation *)definition->m_animations.address)[index];
  return result;
}

__forceinline const c_model_animation_graph *c_model_animation_graph::get_inherited_graph(long index) const
{
    const c_model_animation_graph *result = 0;
    if (index < m_inheritance_block.count) {
        const s_animation_inheritence *child = TAG_BLOCK_GET_ELEMENT(&m_inheritance_block, index, s_animation_inheritence);
        if (child->inherited_tag_reference.index != -1)
            result = (const c_model_animation_graph *)tag_get(0, child->inherited_tag_reference.index);
    }
    return result;
}
__forceinline const c_model_animation *c_model_animation_graph::get_local_animation(long index) const
{
    const c_model_animation *result = 0;
    if (index != -1)
        result = &((const c_model_animation *)m_animations.address)[index];
    return result;
}
__forceinline const animation_aiming_screen_bounds *c_model_animation_graph::get_local_blend_screen_bounds(long index) const
{
    const s_animation_blend_screen *screen = TAG_BLOCK_GET_ELEMENT(&m_blend_screens, index, s_animation_blend_screen);
    return &screen->bounds;
}
static __forceinline const s_animation_resource_data *animation_resource_get(long handle) {
    c_tag_resource_thread_access *base = &g_resource_runtime_manager.m_live_object->m_threaded_tag_resource_cache;
    const c_tag_resource_cache_file_access_cache *cache = base->m_per_thread_access_cache[get_current_thread_index()];
#if !defined(_XBOX) || defined(__clang__)
    // A rejected page can be awaiting a fresh read when the pose is requested.
    const long index = datum_index_to_absolute_index(handle);
    if (handle == -1 || !cache || index < 0 || index >= cache->m_cached_resources.count() ||
        index >= cache->m_cached_resource_handles.count() || cache->m_cached_resource_handles[index] == -1)
        return 0;
#endif
    return static_cast<const s_animation_resource_data *>(cache->m_cached_resources[datum_index_to_absolute_index(handle)]);
}

void c_model_animation_graph::get_graph_and_animation(
    c_animation_id animation_id, const c_model_animation_graph **graph_out, const c_model_animation **animation_out) const
{
  const c_model_animation *part = 0;
  const c_model_animation_graph *child = 0;
  if (animation_id.m_index >= 0) {
    child = definition_get_child(this, animation_id.m_subgraph);
    if (child)
      part = definition_get_part(child, animation_id.m_index);
  }
  if (graph_out)
    *graph_out = child;
  if (animation_out)
    *animation_out = part;
}

// @address 0xf0038 ?compute_relative_frame_index@@YAMPBVc_model_animation@@0M@Z
float compute_relative_frame_index(const c_model_animation *src_animation, const c_model_animation *dest_animation, float src_frame_index)
{
    float frame_ratio = (float)dest_animation->frame_count / (float)src_animation->frame_count;
    float last_frame = dest_animation->get_last_frame_index();
    float result = MIN(MAX(src_frame_index * frame_ratio, k_real_zero), last_frame);
    return result;
}

float c_model_animation::get_playback_ratio_from_frame_position(float frame_position) const
{
    float result = k_real_one;
    float last_frame = (float)(frame_count - 1);
    if (last_frame > k_real_zero)
        result = MIN(MAX(frame_position / last_frame, k_real_zero), k_real_one);
    return result;
}

static __forceinline const animation_graph_sound_reference *animation_definitions_sound_reference(const c_model_animation_graph *graph, long index)
{
  const animation_graph_sound_reference *result = 0;
  if (index != -1 && index >= 0 && index < graph->m_sound_references.count)
    result = ((const animation_graph_sound_reference *)graph->m_sound_references.address) + index;
  return result;
}
static __forceinline const animation_graph_sound_reference *animation_definitions_effect_reference(const c_model_animation_graph *graph, long index)
{
  const animation_graph_sound_reference *result = 0;
  if (index != -1 && index >= 0 && index < graph->m_effect_references.count)
    result = ((const animation_graph_sound_reference *)graph->m_effect_references.address) + index;
  return result;
}
// @address 0xf0378 check_animation_frame_range_for_events
unsigned long check_animation_frame_range_for_events(const c_model_animation_graph *g, const c_model_animation *a,
    s_animation_playback_flags *play, float start, float end, s_animation_event_callback callback, long context)
{
  unsigned long mask = 0;
  // match: 0xf0378: preserve the write summary so callers reload playback flags.
  play->storage = play->storage;
  float lower = start > end ? end : start;
  float upper = start > end ? start : end;
  if (!play->test(_animation_playback_ignore_frame_events)) {
    long total = a->frame_events.begin() ? a->frame_events.count() : 0;
    for (long i = 0; i < total; ++i) {
      const s_frame_event *event = a->frame_events.begin() + i;
      float frame = (float)event->frame_index;
      if (frame >= lower && frame < upper) {
        mask |= 1 << event->event_type;
        if (callback) {
          s_animation_range_event_data data;
          data.type = _animation_event_key_frame;
          data.frame = event->frame_index;
          data.u.key.index = (short)i;
          data.u.key.type = event->event_type;
          callback(&data, context);
        }
      }
    }
  }
  if (!play->test(_animation_playback_ignore_sound_events)) {
    long total = (const s_animation_asset_event *)a->sound_events.address ? a->sound_events.count : 0;
    for (long i = 0; i < total; ++i) {
      const s_animation_asset_event *event = (const s_animation_asset_event *)a->sound_events.address + i;
      float frame = (float)event->frame_index;
      if (frame >= lower && frame < upper) {
        const animation_graph_sound_reference *ref = animation_definitions_sound_reference(g, event->sound_index);
        if (ref && ref->sound.index != -1 && callback) {
          if ((!(ref->flags & FLAG(_key_event_left_arm_only)) || play->test(_animation_playback_left_arm_sounds_allowed)) &&
              (!(ref->flags & FLAG(_key_event_right_arm_only)) || play->test(_animation_playback_right_arm_sounds_allowed))) {
            bool valid = true;
            if ((ref->flags & FLAG(_key_event_forward_only)) && start > end)
              valid = false;
            if ((ref->flags & FLAG(_key_event_backwards_only)) && start < end)
              valid = false;
            if (valid) {
              s_animation_range_event_data data;
              data.type = _animation_event_sound_trigger;
              data.frame = event->frame_index;
              data.u.asset.marker = event->marker_name;
              data.u.asset.flags = ref->flags;
              data.u.asset.asset = ref->sound.index;
              callback(&data, context);
            }
          }
        }
      }
    }
    if (callback) {
      long total_dialogues = (const s_dialogue_event *)a->dialogue_events.address ? a->dialogue_events.count : 0;
      for (long i = 0; i < total_dialogues; ++i) {
        const s_dialogue_event *event = (const s_dialogue_event *)a->dialogue_events.address + i;
        float frame = (float)event->frame_index;
        if (frame >= lower && frame < upper) {
          s_animation_range_event_data data;
          data.type = _animation_event_dialogue_trigger;
          data.frame = event->frame_index;
          data.u.dialogue = event->dialogue_event_index;
          callback(&data, context);
        }
      }
    }
  }
  if (!play->test(_animation_playback_ignore_effect_events)) {
    long total = (const s_animation_asset_event *)a->effect_events.address ? a->effect_events.count : 0;
    for (long i = 0; i < total; ++i) {
      const s_animation_asset_event *event = (const s_animation_asset_event *)a->effect_events.address + i;
      float frame = (float)event->frame_index;
      if (frame >= lower && frame < upper) {
        const animation_graph_sound_reference *ref = animation_definitions_effect_reference(g, event->sound_index);
        if (ref && ref->sound.index != -1) {
          if ((!(ref->flags & FLAG(_key_event_left_arm_only)) || play->test(_animation_playback_left_arm_sounds_allowed)) &&
              (!(ref->flags & FLAG(_key_event_right_arm_only)) || play->test(_animation_playback_right_arm_sounds_allowed))) {
            bool valid = true;
            if ((ref->flags & FLAG(_key_event_forward_only)) && start > end)
              valid = false;
            if ((ref->flags & FLAG(_key_event_backwards_only)) && start < end)
              valid = false;
            if (valid && callback) {
              s_animation_range_event_data data;
              data.type = _animation_event_effect_trigger;
              data.frame = event->frame_index;
              data.u.asset.marker = event->marker_name;
              data.u.asset.flags = ref->flags;
              data.u.asset.asset = ref->sound.index;
              callback(&data, context);
            }
          }
        }
      }
    }
  }
  return mask;
}

// 0xe2080
// @address 0xf1ed8 animation_definitions_try_and_get_data
bool animation_definitions_try_and_get_data(const c_channel_base *channel, c_animation_data *out_data)
{
    bool result = false;
    if (channel->valid()) {
        const c_model_animation_graph *definition = (const c_model_animation_graph *)tag_get(0, channel->get_graph_index());
        if (definition)
            result = definition->get_animation_data(channel->get_animation_id(), out_data);
    }
    return result;
}

// @address 0xf1f50 ?get_animation_data@c_model_animation_graph@@QBA_NVc_animation_id@@PAVc_animation_data@@@Z
bool c_model_animation_graph::get_animation_data(c_animation_id animation_id, c_animation_data *animation_data) const
{
    bool result = false;
    if (animation_id.valid()) {
        const c_model_animation_graph *graph = 0;
        const c_model_animation *animation = 0;
        get_graph_and_animation(animation_id, &graph, &animation);
        if (graph && animation)
            result = graph->get_local_animation_data(animation, animation_data);
    }
    return result;
}

// @address 0xf1fd8 ?get_local_animation_data@c_model_animation_graph@@QBA_NPBVc_model_animation@@PAVc_animation_data@@@Z
bool c_model_animation_graph::get_local_animation_data(const c_model_animation *animation, c_animation_data *animation_data) const
{
    bool result = false;
    const c_model_animation_tag_resource_member *member = get_local_resource_group_member(animation->resource_group_index, animation->resource_group_member_index);
    if (member && member->animation_tag_data.address) {
#if !defined(_XBOX) || defined(__clang__)
        // Check the actual member extent before forming section or flag pointers.
        const c_animation_data_sizes &s = member->data_sizes;
        if (s.m_default_data < 0 || s.m_compressed_data < 0 || s.m_static_node_flags < 0 ||
            s.m_animated_node_flags < 0 || s.m_movement_data < 0 || s.m_pill_offset_data < 0 ||
            s.m_uncompressed_data != 0 ||
            (long long)s.m_default_data + s.m_compressed_data + s.m_static_node_flags +
                s.m_animated_node_flags + s.m_movement_data + s.m_pill_offset_data > member->animation_tag_data.size)
            return false;
#endif
        animation_data->setup((const unsigned char *)member->animation_tag_data.address, animation->node_count,
            (signed char)animation->frame_info_type, (short)animation->frame_count,
            member ? &member->data_sizes : 0);
        result = animation_data->valid();
    }
    return result;
}

// binary search of a tag block sorted by the int at the start of each element
void *find_named_block_entry_with_size(const s_tag_block *block, long label, long element_size)
{
    void *result = 0;
    int low = 0;
    bool done = false;
    int high = block->count - 1;
    while (!result) {
        if (done || high < low)
            break;
        int middle = (high + low) >> 1;
        done = low == high;
        int *element = (int *)tag_block_get_element_with_size(block, middle, element_size);
        if (*element == label)
            result = element;
        else if (*element > label)
            high = middle - 1;
        else if (*element < label)
            low = middle + 1;
    }
    return result;
}

// 0xe88e0
c_animation_id c_model_animation_graph::find_action(
    long mode_name, long weapon_class_name, long weapon_name, long action_name, long *actual_mode_name, long *actual_weapon_class_name, long *actual_weapon_type_name) const
{
    c_animation_id result;
    result.clear();
    if (weapon_class_name != -1) {
        long result_mode = -1;
        long result_class = -1;
        long result_type = -1;
        c_animation_search_path_iterator iterator;
        iterator.begin(this, mode_name, weapon_class_name, weapon_name);
        const c_weapon_type *type = iterator.get_next_weapon_type(&result_mode, &result_class, &result_type);
        while (!result.valid() && type) {
            result = type->find_action(action_name);
            if (!result.valid())
                type = iterator.get_next_weapon_type(&result_mode, &result_class, &result_type);
        }
        if (actual_mode_name)
            *actual_mode_name = result_mode;
        if (actual_weapon_class_name)
            *actual_weapon_class_name = result_class;
        if (actual_weapon_type_name)
            *actual_weapon_type_name = result_type;
    }
    return result;
}

// @address 0xf9688 compute_blend_ratio_between_animations_from_desired_velocity
// match: 0x312760: preserve the axis-dot accumulation order.
static __forceinline float animation_definitions_dot_product3d_kfirst(const real_vector3d *a, const real_vector3d *b)
{
    float t = a->j * b->j;
    return a->k * b->k + t + a->i * b->i;
}
extern "C" void compute_blend_ratio_between_animations_from_desired_velocity(const c_model_animation_graph *graph, c_animation_id primary_id,
    // match: 0xf9688: keeps the secondary_id save (mr r29,r5 + stw) above the primary_id validity lhz and pins the tail *playback stores
    c_animation_id secondary_id, const real_vector3d *desired_velocity3d, bool force_walking, float * blend_ratio_out, float *__restrict playback_speed_out)
{
    *blend_ratio_out = 0.0f;
    *playback_speed_out = 1.0f;
    if (primary_id.valid() && secondary_id.valid())
    {
        const c_model_animation *first = graph->get_animation(primary_id);
        const c_model_animation *second = graph->get_animation(secondary_id);
        if (first->frame_info_type && second->frame_info_type)
        {
            float slow_speed = second->average_translation_magnitude * 30.0f;
            float fast_speed = first->average_translation_magnitude * 30.0f;
            if (slow_speed > 0.0001f && fast_speed > slow_speed + 0.0001f)
            {
                float speed = (float)fabs(dot_product3d(desired_velocity3d, &first->movement_heading));
                if (force_walking)
                    speed = PIN(speed, slow_speed * 0.15f, slow_speed);
                else
                    speed = PIN(speed, slow_speed * 0.15f, fast_speed * 1.2f);
                float frame_ratio = (float)first->frame_count / (float)second->frame_count;
                float blend_ratio;
                float playback_ratio;
                if (speed <= slow_speed)
                {
                    blend_ratio = 1.0f;
                    playback_ratio = frame_ratio * (speed / slow_speed);
                }
                else if (speed <= fast_speed)
                {
                    float t = 1.0f - (speed - slow_speed) / (fast_speed - slow_speed);
                    blend_ratio = t * t;
                    playback_ratio = 1.0f - (1.0f - frame_ratio) * blend_ratio;
                }
                else
                {
                    blend_ratio = 0.0f;
                    playback_ratio = speed / fast_speed;
                }
                playback_ratio = PIN(playback_ratio, 0.25, 1.2f);
                blend_ratio = PIN(blend_ratio, 0.0, 1.0f);
                *blend_ratio_out = blend_ratio;
                *playback_speed_out = playback_ratio;
            }
        }
    }
}

float c_model_animation::get_frame_position_from_playback_ratio(float playback_ratio) const
{
    float last = (float)(frame_count - 1);
    float scaled = last * playback_ratio;
    return MIN(MAX(scaled, k_real_zero_storage), last);
}

// 0xeddc0
const animation_aiming_screen_bounds *c_model_animation_graph::get_blend_screen_bounds(c_animation_id animation_id) const
{
    const animation_aiming_screen_bounds *result = 0;
    const c_model_animation_graph *graph = this;
    if (animation_id.valid()) {
        if (animation_id.m_subgraph != -1)
            graph = get_inherited_graph(animation_id.m_subgraph);
        const c_model_animation *animation = graph->get_local_animation(animation_id.m_index);
        if (animation->blend_screen_index != -1)
            result = graph->get_local_blend_screen_bounds(animation->blend_screen_index);
    }
    return result;
}

__forceinline const c_model_animation_tag_resource_member *c_model_animation_graph::get_resource_group_member(c_animation_id animation_id) const
{
    const c_model_animation *animation = 0;
    const c_model_animation_graph *graph = 0;
    get_graph_and_animation(animation_id, &graph, &animation);
#if !defined(_XBOX) || defined(__clang__)
    if (!graph || !animation) return 0;
#endif
    return graph->get_local_resource_group_member(animation->resource_group_index, animation->resource_group_member_index);
}

// 0x1021d0
// @address 0x112098 model_animation_graph_animation_is_part_of_a_variation_chain
bool model_animation_graph_animation_is_part_of_a_variation_chain(const c_model_animation_graph *definition, c_animation_id input)
{
    bool result = false;
    if (input.valid()) {
        const c_model_animation *animation = definition->get_animation(input);
        result = animation->runtime_parent_animation_index != 0xffff || animation->next_animation_index != 0xffff;
    }
    return result;
}

static __forceinline c_animation_id animation_definitions_find_top_of_variation_chain(const c_model_animation_graph *definition, c_animation_id input)
{
    if (model_animation_graph_animation_is_part_of_a_variation_chain(definition, input)) {
        const c_model_animation *animation = (const c_model_animation *)definition->get_animation(input);
        if (animation->runtime_parent_animation_index != 0xffff)
            input.m_index = (short)animation->runtime_parent_animation_index;
    }
    return input;
}
// @address 0x111e98 model_animation_graph_choose_random_permutation
c_animation_id *model_animation_graph_choose_random_permutation(
    c_animation_id *out, const c_model_animation_graph *definition, c_animation_id reference, bool deterministic)
{
    if (reference.valid()) {
        if (model_animation_graph_animation_is_part_of_a_variation_chain(definition, reference)) {
            const c_model_animation_graph *local_graph = definition;
            if (reference.m_subgraph != -1)
                local_graph = definition->get_inherited_graph(reference.m_subgraph);
            reference = animation_definitions_find_top_of_variation_chain(definition, reference);
            const c_model_animation *animation = (const c_model_animation *)local_graph->get_local_animation(reference.m_index);
            if (animation->weight < 1.0f) {
                float random;
                if (deterministic)
                    random = (float)(random_seed_next(tls_random_seed()) >> 16) * 1.5259022e-05f;
                else
                    random = (float)(random_seed_next(get_local_random_seed_address()) >> 16) * 1.5259022e-05f;
                while (animation->next_animation_index != 0xffff) {
                    if (random <= animation->weight)
                        break;
                    reference.m_index = (short)animation->next_animation_index;
                    animation = (const c_model_animation *)local_graph->get_local_animation((short)animation->next_animation_index);
                }
            }
        }
    }
    *out = reference;
    return out;
}

// 0x10a9f8
bool c_model_animation_graph::animation_contains_movement_data(c_animation_id animation_id) const
{
    const c_model_animation_tag_resource_member *resource_member = get_resource_group_member(animation_id);
#if !defined(_XBOX) || defined(__clang__)
    if (!resource_member) return false;
#endif
    return resource_member->data_sizes.contains_movement_data();
}

// 0x10f2f8
bool c_model_animation_graph::find_next_mode_ik_point(ik_point_iterator *iterator) const
{
    long next_index = iterator->index + 1;
    bool done = false;
    while (!done) {
        const c_animation_mode *mode = 0;
        while (iterator->pass < ik_point_iterator::_universal_mode_source_weapon && !mode) {
            switch (iterator->pass) {
            case ik_point_iterator::_source_mode_and_weapon: mode = find_mode(iterator->mode_name); break;
            case ik_point_iterator::_source_mode_universal_weapon: mode = find_mode(_string_id_global__any); break;
            }
            if (!mode) {
                ++iterator->pass;
                next_index = 0;
            }
        }
        if (mode) {
            if (next_index < mode->m_ik_points.count) {
                const s_animation_ik_point *point = TAG_BLOCK_GET_ELEMENT(&mode->m_ik_points, next_index, s_animation_ik_point);
                iterator->marker_name = point->marker;
                iterator->attach_to_marker_name = point->parent;
                iterator->index = (short)next_index;
                return true;
            } else {
                ++iterator->pass;
            }
        } else {
            done = true;
        }
    }
    return false;
}

// @address 0x11f818 ?find_next_weapon_ik_point@c_model_animation_graph@@QBA_NPAVik_point_iterator@@@Z
// match: 0x11f818: the first three search cases inline; the fallback keeps the shared call.
bool c_model_animation_graph::find_next_weapon_ik_point(ik_point_iterator *iterator) const
{
    long next_index = iterator->index + 1;
    bool done = false;
    while (!done) {
        const c_weapon_class *weapon_class = 0;
        while (iterator->pass < 4 && !weapon_class) {
            switch (iterator->pass) {
            case ik_point_iterator::_source_mode_and_weapon:
            {
                const c_weapon_class *found_class = 0;
                const c_animation_mode *mode = find_mode(iterator->mode_name);
                if (mode)
                    found_class = mode->find_class(iterator->weapon_class_name);
                weapon_class = found_class;
                break;
            }
            case ik_point_iterator::_source_mode_universal_weapon:
            {
                const c_weapon_class *found_class = 0;
                const c_animation_mode *mode = find_mode(iterator->mode_name);
                if (mode)
                    found_class = mode->find_class(_string_id_global__any);
                weapon_class = found_class;
                break;
            }
            case ik_point_iterator::_universal_mode_source_weapon:
            {
                const c_weapon_class *found_class = 0;
                const c_animation_mode *mode = find_mode(_string_id_global__any);
                if (mode)
                    found_class = mode->find_class(iterator->weapon_class_name);
                weapon_class = found_class;
                break;
            }
            case ik_point_iterator::_universal_mode_universal_weapon: weapon_class = find_weapon_class(_string_id_global__any, _string_id_global__any); break;
            }
            if (!weapon_class) {
                ++iterator->pass;
                next_index = 0;
            }
        }
        if (weapon_class) {
            if (next_index < weapon_class->m_ik_points.count) {
                const s_animation_ik_point *point = TAG_BLOCK_GET_ELEMENT(&weapon_class->m_ik_points, next_index, s_animation_ik_point);
                iterator->marker_name = point->marker;
                iterator->attach_to_marker_name = point->parent;
                iterator->index = (short)next_index;
                return true;
            } else {
                ++iterator->pass;
            }
        } else {
            done = true;
        }
    }
    return false;
}

// @address 0x130858 ?find_transition@c_model_animation_graph@@QBA?AVc_animation_id@@JJJJDDJJDDD@Z
c_animation_id c_model_animation_graph::find_transition(long mode_name, long weapon_class_name, long weapon_name, long action_name, char src_index_a,
    char src_index_b, long dest_mode, long dest_action, char dest_index_a, char dest_index_b, char transition_type) const
{
    c_animation_id result;
    result.clear();
    if (weapon_class_name != -1) {
        long result_mode = -1;
        long result_class = -1;
        long result_type = -1;
        c_animation_search_path_iterator iterator;
        iterator.begin(this, mode_name, weapon_class_name, weapon_name);
        const c_weapon_type *weapon = iterator.get_next_weapon_type(&result_mode, &result_class, &result_type);
        while (!result.valid() && weapon) {
            result = weapon->find_transition(action_name, -1, -1, dest_mode, dest_action, -1, -1, transition_type);
            if (!result.valid())
                weapon = iterator.get_next_weapon_type(&result_mode, &result_class, &result_type);
        }
    }
    return result;
}

// 0x120a90
c_animation_id c_weapon_type::find_transition(long src_action, char src_index_a, char src_index_b, long dest_mode, long dest_action,
    char dest_index_a, char dest_index_b, char transition_type) const
{
    c_animation_id result;
    result.clear();
    for (long source_index = 0; source_index < m_transitions.count; ++source_index) {
        const s_animation_transition_source *source = TAG_BLOCK_GET_ELEMENT(&m_transitions, source_index, s_animation_transition_source);
        if (source->name == src_action && source->index_a == 255 && source->index_b == 255) {
            for (long destination_index = 0; destination_index < source->destinations.count; ++destination_index) {
                const s_animation_transition_destination *destination = TAG_BLOCK_GET_ELEMENT(&source->destinations, destination_index, s_animation_transition_destination);
                if (destination->mode_name == dest_mode && destination->name == dest_action && destination->index_a == 255 &&
                    destination->index_b == 255 && destination->transition_type == transition_type)
                {
                    return destination->animation;
                }
            }
        }
    }
    return result;
}

// @address 0x131388 ?find_overlay@c_model_animation_graph@@QBA?AVc_animation_id@@JJJJPAJ00@Z
c_animation_id c_model_animation_graph::find_overlay(
    long mode_name, long weapon_class_name, long weapon_name, long overlay_name, long *actual_mode_name, long *actual_weapon_class_name, long *actual_weapon_type_name) const
{
    c_animation_id result;
    result.clear();
    if (mode_name == -1)
        mode_name = _string_id_global__any;
    if (weapon_class_name == -1)
        weapon_class_name = _string_id_global__any;
    if (weapon_name == -1)
        weapon_name = _string_id_global__any;
    long result_mode = -1;
    long result_class = -1;
    long result_type = -1;
    c_animation_search_path_iterator iterator;
    iterator.begin(this, mode_name, weapon_class_name, weapon_name);
    const c_weapon_type *type = iterator.get_next_weapon_type(&result_mode, &result_class, &result_type);
    while (!result.valid() && type) {
        result = type->find_overlay(overlay_name);
        if (!result.valid())
            type = iterator.get_next_weapon_type(&result_mode, &result_class, &result_type);
    }
    return result;
}

// @address 0x312298 ?get_animation@c_model_animation_graph@@QBAPBVc_model_animation@@Vc_animation_id@@@Z
const c_model_animation *c_model_animation_graph::get_animation(c_animation_id animation_id) const
{
  const c_model_animation *part = 0;
  if (animation_id.valid())
    get_graph_and_animation(animation_id, 0, &part);
  return part;
}
// 0x2fc468
const c_weapon_class *c_model_animation_graph::find_weapon_class(long mode_name, long class_name) const
{
    const c_weapon_class *result = 0;
    const c_animation_mode *mode = find_mode(mode_name);
    if (mode)
        result = mode->find_class(class_name);
    return result;
}

// @address 0x312358 ?find_damage_animation@c_model_animation_graph@@QBA?AVc_animation_id@@JJJJJJPAJ00@Z
c_animation_id c_model_animation_graph::find_damage_animation(long mode_name, long weapon_class_name, long weapon_name, long damage_name, long direction,
    long region, long *actual_mode_name, long *actual_weapon_class_name, long *actual_weapon_type_name) const
{
    c_animation_id result;
    result.clear();
    if (weapon_class_name != -1) {
        long result_mode = -1;
        long result_class = -1;
        long result_type = -1;
        c_animation_search_path_iterator iterator;
        iterator.begin(this, mode_name, weapon_class_name, weapon_name);
        const c_weapon_type *type = iterator.get_next_weapon_type(&result_mode, &result_class, &result_type);
        while (!result.valid() && type) {
            result = type->find_damage_animation(damage_name, direction, region);
            if (!result.valid())
                type = iterator.get_next_weapon_type(&result_mode, &result_class, &result_type);
        }
        if (actual_mode_name)
            *actual_mode_name = result_mode;
        if (actual_weapon_class_name)
            *actual_weapon_class_name = result_class;
        if (actual_weapon_type_name)
            *actual_weapon_type_name = result_type;
    }
    return result;
}

// 0x2fc658
 e_foot_tracking_state c_model_animation_graph::find_foot_tracking_default_state(long foot_index, long mode_name) const
{
    long defaults = _foot_tracking_default_off;
    e_foot_tracking_state result = k_foot_tracking_unlocked;
    long search_mode = mode_name;
    bool found = false;
    for (long attempt = 0; !found && attempt < 2; ++attempt) {
        const c_animation_mode *mode = find_mode(search_mode);
        if (mode) {
            for (long index = 0; !found && index < mode->m_foot_tracking_defaults.count; ++index) {
                const s_mode_foot_tracking *entry = TAG_BLOCK_GET_ELEMENT(&mode->m_foot_tracking_defaults, index, s_mode_foot_tracking);
                if (entry->member == foot_index) {
                    found = true;
                    defaults = entry->defaults;
                }
            }
        }
        search_mode = _string_id_global__any;
    }
    if (!found) {
        const s_foot_tracking_member *member = TAG_BLOCK_GET_ELEMENT(&m_foot_markers, foot_index, s_foot_tracking_member);
        defaults = member->default_setting;
    }
    if (defaults == _foot_tracking_default_on)
        result = k_foot_tracking_locked;
    return result;
}

// 0x2fc740
c_animation_id c_model_animation_graph::find_animation(long name) const
{
    c_animation_id result;
    result.clear();
    const c_model_animation_graph *graph = this;
    long graph_index = -1;
    while (graph && !result.valid()) {
        for (long index = 0; index < graph->m_animations.count; ++index) {
            const c_model_animation *animation = graph->get_local_animation(index);
            if (animation->name == name) {
                result.m_subgraph = (short)graph_index;
                result.m_index = (short)index;
                break;
            }
        }
        if (!result.valid()) {
            ++graph_index;
            if (graph_index < m_inheritance_block.count)
                graph = get_inherited_graph(graph_index);
            else
                graph = 0;
        }
    }
    return result;
}

// 0x2fcb30
const c_model_animation_tag_resource_member *c_model_animation_graph::get_local_resource_group_member(long group_index, long member_index) const
{
#if !defined(_XBOX) || defined(__clang__)
    if (group_index < 0 || group_index >= m_resource_groups.count || !m_resource_groups.address) return 0;
#endif
    const c_model_animation_tag_resource_group *group = 0;
    if (group_index != -1)
        group = TAG_BLOCK_GET_ELEMENT(&m_resource_groups, group_index, c_model_animation_tag_resource_group);
    const s_animation_resource_data *resource = animation_resource_get(group->resource_handle);
#if !defined(_XBOX) || defined(__clang__)
    if (!resource || member_index < 0 || member_index >= resource->members.count || !resource->members.address) return 0;
#endif
    const c_model_animation_tag_resource_member *member = TAG_BLOCK_GET_ELEMENT(&resource->members, member_index, c_model_animation_tag_resource_member);
    return member;
}

// @address 0x312a48 animation_graph_get_animation_root_matrix
extern "C" void animation_graph_get_animation_root_matrix(long graph_index, c_animation_id animation_id, float animation_time,
    const render_model_definition *model, real_matrix4x3 *matrix)
{
    real_orientation orientation = k_real_math_identity_orientation_storage;
    c_flags<e_anim_computation_flags, unsigned long, 1> computation_flags(1);
    internal_compute_node_orientations_new(graph_index, animation_id, 1, animation_time * 30.0f, 1.0f, 0, &orientation, computation_flags, false, 0.0f, 0.0f);
    matrix4x3_from_point_and_quaternion(matrix, &orientation.translation, &orientation.rotation);
}

static __forceinline short animation_definitions_get_key_frame(const c_model_animation *animation)
{
    long index = 0;
    if (animation->frame_events.count() > 0)
    {
        const s_frame_event *event = animation->frame_events.begin();
        do
        {
            if (event->event_type == _animation_frame_event_primary_key_frame_bit)
                return event->frame_index;
            ++index;
            ++event;
        } while (index < animation->frame_events.count());
    }
    return -1;
}

template<long k_stride>
static __forceinline void animation_definitions_accumulate_movement(
    const float *&movement, long component, long count, long key_frame, float &total, float &at_key)
{
    for (long frame = 0; frame < count; ++frame, movement += k_stride)
    {
        total = movement[component] + total;
        if (frame == key_frame)
            at_key = total;
    }
}

// @address 0x311ea0 model_animation_graph_get_axis_offsets
extern "C" void model_animation_graph_get_axis_offsets(
    const c_model_animation_graph *graph, c_animation_id reference, short component, float *at_key, float *total)
{
    float total_movement = 0.0f;
    float key_movement = total_movement;
    const c_model_animation *animation = graph->get_animation(reference);
    c_animation_data data;
    data.m_data = 0;
    data.m_data_sizes = 0;
    data.m_node_count = 0;
    data.m_movement_data_type = _animation_frame_info_none;
    if (graph->get_animation_data(reference, &data) && data.m_data_sizes->contains_movement_data())
    {
        const c_animation_data_sizes *sizes = data.m_data_sizes;
        const float *movement = (const float *)(data.m_data + sizes->m_default_data + sizes->m_animated_node_flags +
            sizes->m_compressed_data + sizes->m_static_node_flags);
        long key_frame = animation_definitions_get_key_frame(animation);
        switch ((signed char)animation->frame_info_type)
        {
        case _animation_frame_info_xy_translation:
            if (component < 2)
                animation_definitions_accumulate_movement<2>(movement, component, animation->frame_count, key_frame, total_movement, key_movement);
            break;
        case _animation_frame_info_xy_translation_yaw_rotation:
            if (component < 2)
                animation_definitions_accumulate_movement<3>(movement, component, animation->frame_count, key_frame, total_movement, key_movement);
            break;
        case _animation_frame_info_xyz_translation_yaw_rotation:
            animation_definitions_accumulate_movement<4>(movement, component, animation->frame_count, key_frame, total_movement, key_movement);
            break;
        }
    }
    if (total)
        *total = total_movement;
    if (at_key)
        *at_key = key_movement;
}

__forceinline void c_model_animation_graph::get_animation_root_orientation(
    long graph_index, c_animation_id animation_id, float animation_time, const render_model_definition *render_model,
    real_orientation *orientation)
{
    c_flags<e_anim_computation_flags, unsigned long, 1> computation_flags(1);
    internal_compute_node_orientations_new(graph_index, animation_id, 1, animation_time *animation_definitions_frame_rate, 1.0f, 0, orientation,
        computation_flags, false, 0.0f, 0.0f);
}

// @address 0x312ae8 ?get_animation_root_velocity@c_model_animation_graph@@SAXJVc_animation_id@@MMPBUrender_model_definition@@PATreal_vector3d@@@Z
void c_model_animation_graph::get_animation_root_velocity(long graph_index, c_animation_id animation_id, float animation_time,
    float playback_rate, const render_model_definition *render_model, real_vector3d *velocity)
{
    if (animation_time <= animation_definitions_minimum_time)
        animation_time = animation_definitions_minimum_time;
    real_orientation previous_orientation = k_real_math_identity_orientation_storage;
    real_orientation current_orientation = k_real_math_identity_orientation_storage;
    get_animation_root_orientation(graph_index, animation_id, animation_time - animation_definitions_minimum_time, render_model,
        &previous_orientation);
    get_animation_root_orientation(graph_index, animation_id, animation_time, render_model, &current_orientation);
    float scale = playback_rate * animation_definitions_frame_rate;
    velocity->i = (current_orientation.translation.x - previous_orientation.translation.x) * scale;
    velocity->j = (current_orientation.translation.y - previous_orientation.translation.y) * scale;
    velocity->k = (current_orientation.translation.z - previous_orientation.translation.z) * scale;
}

// @address 0x3126b8 ?internal_node_matrices_from_orientations@c_model_animation_graph@@ABAXJJPIAUreal_matrix4x3@@PIBUreal_orientation@@PIBU2@@Z
void c_model_animation_graph::internal_node_matrices_from_orientations(long starting_node, long node_count, real_matrix4x3 * out_node_matrices,
    const real_orientation * node_orientations, const real_matrix4x3 * root_matrix) const
{
    if (node_count > 0)
    {
        if (starting_node == 0)
        {
            matrix4x3_apply_orientation(root_matrix, node_orientations, out_node_matrices);
            starting_node = 1;
            --node_count;
        }
        if (node_count > 0)
        {
            const animation_graph_node *node = &((animation_graph_node *)m_node_list.address)[starting_node];
            for (long node_index = 0; node_index < node_count; ++node_index)
            {
                long parent_node_index = node[node_index].parent_node_index;
                matrix4x3_apply_orientation(&out_node_matrices[parent_node_index], &node_orientations[starting_node + node_index], &out_node_matrices[starting_node + node_index]);
            }
        }
    }
}

// @address 0x312760 ?node_matrices_from_orientations_with_gun_hand_swap@c_model_animation_graph@@QBAXPIAUreal_matrix4x3@@PIBUreal_orientation@@PIBU2@JJ@Z
void c_model_animation_graph::node_matrices_from_orientations_with_gun_hand_swap(real_matrix4x3 * out_node_matrices,
    const real_orientation * node_orientations, const real_matrix4x3 * root_matrix, long weapon_root_index,
    long opposite_hand_node_index) const
{
    real_matrix4x3 * matrices_loc = out_node_matrices;
    long max_index;
    if (weapon_root_index > opposite_hand_node_index)
        max_index = weapon_root_index;
    else
        max_index = opposite_hand_node_index;
    long max_node_index = max_index + 1;
    internal_node_matrices_from_orientations(0, max_node_index, matrices_loc, node_orientations, root_matrix);
    const real_matrix4x3 *base = root_matrix;
    animation_graph_node *node = &((animation_graph_node *)m_node_list.address)[weapon_root_index];
    long parent_index = node->parent_node_index;
    if (weapon_root_index != 0 && parent_index != -1)
        base = &matrices_loc[parent_index];
    const real_matrix4x3 *identity = &k_real_math_identity_matrix_storage;
    real_matrix4x3 result;
    matrix4x3_inverse(base, &result);
    real_matrix4x3 *weapon_matrix = &matrices_loc[weapon_root_index];
    real_matrix4x3 temp;
    matrix4x3_multiply(&result, weapon_matrix, &temp);
    memcpy(&result, identity, sizeof(result));
    result.left.i = -0.0f;
    result.left.j *= -1.0f;
    result.left.k *= -1.0f;
    real_matrix4x3 *opposite_matrix = &matrices_loc[opposite_hand_node_index];
    real_matrix4x3 swapped;
    matrix4x3_multiply(opposite_matrix, &result, &swapped);
    matrix4x3_multiply(&swapped, &temp, &result);
    float forward_dot = animation_definitions_dot_product3d_kfirst(&result.forward, &opposite_matrix->left);
    float left_dot = animation_definitions_dot_product3d_kfirst(&result.left, &opposite_matrix->left);
    float up_dot = animation_definitions_dot_product3d_kfirst(&result.up, &opposite_matrix->left);
    forward_dot *= forward_dot;
    left_dot *= left_dot;
    up_dot *= up_dot;
    memcpy(&temp, identity, sizeof(temp));
    if (forward_dot >= left_dot && forward_dot >= up_dot) {
        scale_vector3d(&temp.forward, -1.0f, &temp.forward);
        temp.forward.i = -1.0f;
    } else if (left_dot >= forward_dot && left_dot >= up_dot) {
        scale_vector3d(&temp.left, -1.0f, &temp.left);
        temp.left.i = -0.0f;
    } else {
        scale_vector3d(&temp.up, -1.0f, &temp.up);
        temp.up.i = -0.0f;
    }
    matrix4x3_multiply(&result, &temp, weapon_matrix);
    internal_node_matrices_from_orientations(weapon_root_index + 1, m_node_list.count - weapon_root_index - 1, matrices_loc, node_orientations, root_matrix);
}
