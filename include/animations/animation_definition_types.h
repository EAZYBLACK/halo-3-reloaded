#ifndef ANIMATIONS_ANIMATION_DEFINITION_TYPES_H
#define ANIMATIONS_ANIMATION_DEFINITION_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "math/real_math_types.h"
#include "animations/animation_id.h"

enum e_animation_frame_event_types
{
    _animation_frame_event_primary_key_frame_bit = 0,
    _animation_frame_event_secondary_key_frame_bit,
    _animation_frame_event_left_foot_bit,
    _animation_frame_event_right_foot_bit,
    _animation_frame_event_allow_interruption_bit,
    _animation_frame_event_transition_frame_a_bit,
    _animation_frame_event_transition_frame_b_bit,
    _animation_frame_event_transition_frame_c_bit,
    _animation_frame_event_transition_frame_d_bit,
    _animation_frame_event_both_feet_shuffle_bit,
    _animation_frame_event_body_impact_bit,
    _animation_frame_event_left_back_foot_bit,
    _animation_frame_event_right_back_foot_bit,
    k_total_animation_frame_event_types
};

void *find_named_block_entry_with_size(const s_tag_block *block, long label, long element_size);

class c_model_animation_graph;
class c_weapon_type;

struct s_animation_entry { long name; c_animation_id animation; };
struct s_animation_damage_entry { long name; s_tag_block directions; };
struct s_animation_damage_direction { s_tag_block region; };

struct c_vehicle_suspension {
    long name;
    c_animation_id animation;
    long marker_name;
    float offset;
    float extension_distance;
    float compression_distance;
    long region_name;
    float destroyed_offset;
    float destroyed_extension_distance;
    float destroyed_compression_distance;
};

struct s_object_overlay {
    long name;
    c_animation_id animation;
    short pad8;
    short mode;
    long object_function_reference;
    long l_pad;
};

template <class element_type>
static __forceinline const element_type *animation_definitions_tag_block_get_element(const s_tag_block *block, long index)
{
    return &((const element_type *)block->address)[index];
}

class c_weapon_type {
public:
    __forceinline c_animation_id find_action(long name) const {
        c_animation_id result;
        result.clear();
        const s_animation_entry *entry = (const s_animation_entry *)find_named_block_entry_with_size(&m_actions, name, sizeof(s_animation_entry));
        if (entry)
            result = entry->animation;
        return result;
    }
    __forceinline c_animation_id find_overlay(long name) const {
        c_animation_id result;
        result.clear();
        const s_animation_entry *entry = (const s_animation_entry *)find_named_block_entry_with_size(&m_overlays, name, sizeof(s_animation_entry));
        if (entry)
            result = entry->animation;
        return result;
    }
    __forceinline c_animation_id find_damage_animation(long name, long direction_index, long region_index) const {
        c_animation_id result;
        result.clear();
        const s_animation_damage_entry *entry = (const s_animation_damage_entry *)
            find_named_block_entry_with_size(&m_damage_animations, name, sizeof(s_animation_damage_entry));
        if (entry && direction_index >= 0 && direction_index < entry->directions.count) {
            const s_animation_damage_direction *damage_direction =
                animation_definitions_tag_block_get_element<s_animation_damage_direction>(&entry->directions, direction_index);
            if (region_index >= 0 && region_index < damage_direction->region.count) {
                const c_animation_id *animation = animation_definitions_tag_block_get_element<c_animation_id>(&damage_direction->region, region_index);
                result = *animation;
            }
        }
        return result;
    }
    c_animation_id find_transition(long src_action, char src_index_a, char src_index_b, long dest_mode, long dest_action,
        char dest_index_a, char dest_index_b, char transition_type) const;
    long m_name;
    s_tag_block m_actions;
    s_tag_block m_overlays;
    s_tag_block m_damage_animations;
    s_tag_block m_transitions;
};

struct s_frame_event { short event_type; short frame_index; };
struct s_sound_event { short sound_index, frame_index; long marker_name; };
struct s_effect_event { short effect_index, frame_index; long marker_name; };
struct s_foot_tracking_member {
    long foot_marker_name;
    real_bounds foot_range;
    long ankle_marker_name;
    real_bounds ankle_range;
    short default_setting;
    short pad26;
};
struct s_dialogue_event { short dialogue_event_index, frame_index; };

struct s_object_space_node_data;

struct s_foot_lock_cycle {
    short begin_locking;
    short lock;
    short begin_unlocking;
    short unlock;
    real_point3d lock_location;
};
struct s_foot_tracking_data {
    short foot_index;
    short pad;
    long lock_sequences_count;
    TAG_POINTER(s_foot_lock_cycle) lock_sequences;
    long lock_sequences_definition;
};

// bits of c_model_animation::internal_flags
enum e_animation_internal_flags
{
    _animation_compressed_bit = 0,
    _animation_world_relative_bit,
    _animation_runtime_culling_bit,
    _animation_revised_compression_bit,
    _animation_written_to_resource_group_bit,
    _animation_compression_disabled,
    _animation_old_production_checksum_bit,
    _animation_revised_production_checksum_bit
};

class c_model_animation
{
public:
    float get_playback_ratio_from_frame_position(float frame_position) const;
    float get_frame_position_from_playback_ratio(float playback_ratio) const;
    __forceinline short get_loop_frame_index() const { return private_loop_frame_index; }
    __forceinline short get_frame_count() const { return frame_count; }
    __forceinline float get_last_frame_index() const { return (float)(frame_count - 1); }

    __forceinline short find_first_key_of_type(long type) const
    {
        for (long key_index = 0; key_index < frame_events.count(); key_index++)
        {
            const s_frame_event *frame_event = &frame_events[key_index];
            if (frame_event->event_type == type)
                return frame_event->frame_index;
        }
        return -1;
    }
    __forceinline short find_next_key_of_type(long type, long previous_frame) const
    {
        for (long key_index = 0; key_index < frame_events.count(); ++key_index)
        {
            const s_frame_event *key = &frame_events[key_index];
            if (key->event_type == type && key->frame_index > previous_frame)
                return key->frame_index;
        }
        return -1;
    }
    __forceinline short get_primary_key_frame_index() const { return find_first_key_of_type(_animation_frame_event_primary_key_frame_bit); }
    __forceinline short get_secondary_key_frame_index() const { return find_first_key_of_type(_animation_frame_event_secondary_key_frame_bit); }
    // March 82bfeeb8 reads the world-relative bit at +0x16.
    __forceinline bool animation_is_world_relative() const { return ((internal_flags >> _animation_world_relative_bit) & 1) != 0; }

    long name;
    float weight;
    short private_loop_frame_index;
    unsigned short playback_flags;
    char blend_screen_index;
    signed char desired_compression_setting;
    signed char current_compression_setting;
    unsigned char node_count;
    short frame_count;
    signed char animation_type;
    unsigned char frame_info_type;
    unsigned short production_flags;
    unsigned short internal_flags;
    unsigned long node_list_checksum;
    unsigned long production_checksum;
    unsigned short importer_version;
    unsigned short compressor_version;
    unsigned short runtime_parent_animation_index;
    unsigned short next_animation_index;
    short resource_group_index;
    short resource_group_member_index;
    c_typed_tag_block<s_frame_event> frame_events;
    s_tag_block sound_events;
    s_tag_block effect_events;
    s_tag_block dialogue_events;
    c_typed_tag_block<s_object_space_node_data> object_space_nodes;
    c_typed_tag_block<s_foot_tracking_data> foot_tracking_data;
    real_vector3d movement_heading;
    float average_translation_magnitude;
    float average_pivot_magnitude;
};

typedef char foot_tracking_lock_location_offset[(offsetof(s_foot_lock_cycle, lock_location) == 8) ? 1 : -1];
typedef char foot_tracking_cycle_size[(sizeof(s_foot_lock_cycle) == 0x14) ? 1 : -1];
typedef char model_animation_size[(sizeof(c_model_animation) == 0x88) ? 1 : -1];
typedef char model_animation_checksum_offset[(offsetof(c_model_animation, node_list_checksum) == 0x18) ? 1 : -1];
typedef char model_animation_pivot_offset[(offsetof(c_model_animation, average_pivot_magnitude) == 0x84) ? 1 : -1];
typedef char model_animation_internal_flags_offset[(offsetof(c_model_animation, internal_flags) == 0x16) ? 1 : -1];

typedef char model_animation_frame_events_offset[(offsetof(c_model_animation, frame_events) == 0x2c) ? 1 : -1];
typedef char model_animation_frame_event_size[(sizeof(s_frame_event) == 4) ? 1 : -1];

class c_weapon_class
{
public:
    const c_weapon_type *find_type(long type_name) const
    {
        return (const c_weapon_type *)find_named_block_entry_with_size(&m_types, type_name, sizeof(c_weapon_type));
    }

    long m_name;
    s_tag_block m_types;
    s_tag_block m_ik_points;
};

class c_animation_mode
{
public:
    __forceinline const c_weapon_class *find_class(long class_name) const
    {
        return (const c_weapon_class *)find_named_block_entry_with_size(&m_weapon_class, class_name, sizeof(c_weapon_class));
    }

    long m_name;
    s_tag_block m_weapon_class;
    s_tag_block m_ik_points;
    s_tag_block m_foot_tracking_defaults;
};

class c_animation_search_path_iterator
{
public:
    // bits of c_animation_search_path_iterator::m_search_bit_flags
    enum e_search_iteration_bits
    {
        _weapon_name_bit = 0,
        _weapon_class_bit,
        _animation_mode_bit,
        k_total_search_iteration_bits
    };

    __forceinline void begin(const c_model_animation_graph *graph, long mode, long weapon_class, long weapon_type)
    {
        m_graph = graph;
        m_search_bit_flags = 0;
        m_current_mode = 0;
        m_current_weapon_class = 0;
        m_desired_mode_name = mode;
        m_desired_weapon_class = weapon_class;
        m_desired_weapon_type = weapon_type;
    }
    const c_weapon_type *get_next_weapon_type(long *result_mode, long *result_weapon_class, long *result_weapon_type);

    const c_model_animation_graph *m_graph;
    long m_desired_mode_name;
    long m_desired_weapon_class;
    long m_desired_weapon_type;
    unsigned long m_search_bit_flags;
    const c_animation_mode *m_current_mode;
    const c_weapon_class *m_current_weapon_class;
};

typedef char model_animation_sound_events_offset[(offsetof(c_model_animation, sound_events) == 0x38) ? 1 : -1];
typedef char model_animation_effect_events_offset[(offsetof(c_model_animation, effect_events) == 0x44) ? 1 : -1];
typedef char model_animation_dialogue_events_offset[(offsetof(c_model_animation, dialogue_events) == 0x50) ? 1 : -1];

#endif // ANIMATIONS_ANIMATION_DEFINITION_TYPES_H
