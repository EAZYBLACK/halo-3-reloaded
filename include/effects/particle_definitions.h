#ifndef EFFECTS_PARTICLE_DEFINITIONS_H
#define EFFECTS_PARTICLE_DEFINITIONS_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "effects/editable_property.h"
#include "cseries/cseries.h"

class c_particle_state_list;
class c_particle;

// bits of c_particle_definition::m_appearance_flags
enum
{
    _particle_randomly_flip_u_bit = 0,
    _particle_randomly_flip_v_bit,
    _particle_random_starting_rotation_bit,
    _particle_tint_from_lightmap_bit,
    _particle_tint_from_diffuse_texture_bit,
    _particle_source_bitmap_vertical_bit,
    _particle_intensity_affects_alpha_bit,
    _particle_fade_near_edge_bit,
    _particle_motion_blur_bit,
    _particle_double_sided_bit,
    _particle_fogged_bit,
    _particle_lightmap_lit_bit,
    _particle_depth_fade_active_bit,
    _particle_distortion_active_bit,
    _particle_ldr_only_bit,
    _particle_is_particle_model_bit,
    _particle_opaque_bit
};

// bits of c_particle_definition::m_main_flags
enum
{
    _particle_dies_at_rest_bit = 0,
    _particle_dies_on_structure_collision_bit,
    _particle_dies_on_media_collision_bit,
    _particle_dies_on_air_collision_bit,
    _particle_has_sweetener_bit,
    _particle_gpu_bit,
    _particle_has_birth_attachment_bit,
    _particle_has_collision_attachment_bit,
    _particle_has_death_attachment_bit
};

class c_particle_definition
{
public:
    void initialize_particle(const c_particle_state_list *particle_states, c_particle *particle, long lightprobe_index) const;
    __forceinline bool get_particle_is_particle_model() const { return (m_appearance_flags & FLAG(_particle_is_particle_model_bit)) != 0; }
    __forceinline bool get_particle_dies_on_structure_collision() const { return (m_main_flags >> _particle_dies_on_structure_collision_bit) & 1; }
    __forceinline bool get_particle_dies_on_media_collision() const { return (m_main_flags >> _particle_dies_on_media_collision_bit) & 1; }
    __forceinline bool get_particle_has_collision_attachment() const { return (m_main_flags >> _particle_has_collision_attachment_bit) & 1; }
private:
    __forceinline bool get_particle_tint_from_lightmap() const { return (m_appearance_flags & FLAG(_particle_tint_from_lightmap_bit)) != 0; }
    __forceinline bool get_particle_tint_from_diffuse_texture() const { return (m_appearance_flags & FLAG(_particle_tint_from_diffuse_texture_bit)) != 0; }
    __forceinline void evaluate_animation_rate_if_not_constant_over_time(const c_particle_state_list *particle_states, float *result) const;
public:
    unsigned long m_main_flags;
    s_tag_block m_attachments;
    unsigned long m_appearance_flags;
    unsigned short m_billboard_orientation;
    short m_first_sequence_index;
    short m_sequence_count;
    real_point2d m_center_offset;
    float m_curvature;
    float m_edge_fade_range;
    float m_edge_fade_cutoff;
    float m_motion_blur_translation_scale;
    float m_motion_blur_rotation_scale;
    float m_motion_blur_aspect_scale;
    s_tag_reference m_shader;
    s_tag_block m_render_method_options;
    s_tag_block m_render_method_parameters;
    s_tag_block m_render_method_postprocess;
    unsigned short m_render_method_flags;
    unsigned char m_sort_layer;
    unsigned char m_render_method_version;
    long m_custom_fog_setting_index;
    long m_prediction_atom_index;
    c_editable_property<c_particle_state_list> m_aspect;
    c_editable_property<c_particle_state_list> m_color;
    c_editable_property<c_particle_state_list> m_intensity;
    c_editable_property<c_particle_state_list> m_alpha;
    unsigned long m_animation_flags;
    c_editable_property<c_particle_state_list> m_frame_index;
    c_editable_property<c_particle_state_list> m_animation_rate;
    c_editable_property<c_particle_state_list> m_palette;
    unsigned long m_model_group_tag;
    TAG_POINTER(const char) m_model_name;
    long m_model_name_length;
    long m_model_index;
    unsigned long m_used_particle_states;
    unsigned long m_constant_per_particle_properties;
    unsigned long m_constant_over_time_properties;
    long m_gpu_sprite_count;
    TAG_POINTER(const void) m_gpu_sprite_data;
    TAG_POINTER(void) m_gpu_sprite_block_definition;
    long m_gpu_frames_count;
    TAG_POINTER(const void) m_gpu_frames_data;
    TAG_POINTER(void) m_gpu_frames_block_definition;
};

typedef char particle_definition_m_used_particle_states_offset[(offsetof(c_particle_definition, m_used_particle_states) == 0x170) ? 1 : -1];
typedef char particle_definition_sort_layer_offset[(offsetof(c_particle_definition, m_sort_layer) == 0x72) ? 1 : -1];
typedef char particle_definition_animation_rate_offset[(offsetof(c_particle_definition, m_animation_rate) == 0x120) ? 1 : -1];

typedef char particle_definition_flags_offset[(offsetof(c_particle_definition, m_appearance_flags) == 0x10) ? 1 : -1];
typedef char particle_definition_m_shader_offset[(offsetof(c_particle_definition, m_shader) == 0x3c) ? 1 : -1];
typedef char particle_definition_model_offset[(offsetof(c_particle_definition, m_model_index) == 0x16c) ? 1 : -1];
typedef char particle_definition_sprite_offset[(sizeof(void *) != 4 || offsetof(c_particle_definition, m_gpu_sprite_data) == 0x180) ? 1 : -1];
typedef char particle_definition_frames_offset[(sizeof(void *) != 4 || offsetof(c_particle_definition, m_gpu_frames_data) == 0x18c) ? 1 : -1];

typedef char particle_definition_attachments_offset[(offsetof(c_particle_definition, m_attachments) == 4) ? 1 : -1];
typedef char particle_definition_center_offset[(offsetof(c_particle_definition, m_center_offset) == 0x1c) ? 1 : -1];
typedef char particle_definition_options_offset[(offsetof(c_particle_definition, m_render_method_options) == 0x4c) ? 1 : -1];
typedef char particle_definition_aspect_ratio_offset[(offsetof(c_particle_definition, m_aspect) == 0x7c) ? 1 : -1];
typedef char particle_definition_frame_index_offset[(offsetof(c_particle_definition, m_frame_index) == 0x100) ? 1 : -1];
typedef char particle_definition_palette_animation_offset[(offsetof(c_particle_definition, m_palette) == 0x140) ? 1 : -1];
typedef char particle_definition_constants_offset[(offsetof(c_particle_definition, m_constant_per_particle_properties) == 0x174) ? 1 : -1];
typedef char particle_definition_gpu_sprite_count_offset[(offsetof(c_particle_definition, m_gpu_sprite_count) == 0x17c) ? 1 : -1];
typedef char particle_definition_size[(sizeof(void *) != 4 || sizeof(c_particle_definition) == 0x194) ? 1 : -1];

// Particle collision entry: tag reference to trigger, collision type it handles, and scale selectors.
struct s_particle_attachment {
    s_tag_reference m_tag_reference;
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_primary_scale;
    unsigned char m_secondary_scale;
};
typedef char particle_collision_entry_size[(sizeof(s_particle_attachment) == 0x14) ? 1 : -1];

struct s_particle_collision_effect {
    unsigned long flags;
    unsigned long count;
    TAG_POINTER(s_particle_attachment) entries;
};

#endif // EFFECTS_PARTICLE_DEFINITIONS_H
