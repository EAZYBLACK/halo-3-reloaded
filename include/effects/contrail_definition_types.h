#ifndef EFFECTS_CONTRAIL_DEFINITION_TYPES_H
#define EFFECTS_CONTRAIL_DEFINITION_TYPES_H
#include "effects/editable_property.h"
#include "tag_files/tag_types.h"
#include "render_methods/render_method.h"

class c_contrail_definition {
public:
    // bits of c_contrail_definition::m_appearance_flags
    enum e_appearance_flags
    {
        _tint_from_lightmap_bit = 0,
        _double_sided_bit,
        _profile_opacity_from_scale_a_bit,
        _random_u_offset_bit,
        _random_v_offset_bit,
        _origin_faded_bit,
        _edge_faded_bit,
        _fogged_bit
    };

    long m_name;
    float m_origin_fade_range;
    float m_origin_fade_cutoff;
    float m_edge_fade_range;
    float m_edge_fade_cutoff;
    float m_lod_in_distance;
    float m_lod_in_feather_distance;
    float m_lod_out_distance;
    float m_lod_out_feather_distance;
    c_editable_property<c_contrail_states> m_emission_rate;
    c_editable_property<c_contrail_states> m_profile_lifespan;
    c_editable_property<real_vector3d> m_profile_self_acceleration;
    c_editable_property<c_contrail_states> m_profile_size;
    c_editable_property<real_point2d> m_profile_offset;
    c_editable_property<c_contrail_states> m_profile_rotation;
    c_editable_property<c_contrail_states> m_profile_rotation_rate;
    unsigned short m_appearance_flags;
    unsigned char m_profile_type;
    unsigned char m_ngon_sides;
    // The render block is viewed as a render method when submitted (as in c_light_volume_definition).
    union {
        c_render_method m_shader;
        struct {
            s_tag_reference render_source;
            s_tag_block shader_options;
            s_tag_block shader_parameters;
            s_tag_block shader_postprocess;
            unsigned short shader_flags;
            unsigned char sort_layer;
            unsigned char shader_version;
            long shader_atmosphere_index;
        };
    };
    long prediction_atom_index;
    real_vector2d m_uv_tiling_rate;
    real_vector2d m_uv_scroll_rate;
    c_editable_property<c_contrail_states> m_profile_color;
    c_editable_property<c_contrail_states> m_profile_alpha;
    c_editable_property<c_contrail_states> m_profile_alpha2;
    c_editable_property<c_contrail_states> m_profile_black_point;
    c_editable_property<c_contrail_states> m_profile_palette;
    c_editable_property<c_contrail_states> m_profile_intensity;
    unsigned long m_constant_per_profile_properties;
    unsigned long m_used_states;
    s_tag_block m_gpu_data;
    s_tag_block gpu_functions;
    s_tag_block gpu_colors;
};
struct c_contrail_system_definition { long contrails_count; TAG_POINTER(c_contrail_definition) contrails; };

typedef char contrail_definition_size[(sizeof(void *) != 4 || sizeof(c_contrail_definition) == 620) ? 1 : -1];
typedef char contrail_definition_states_offset[(sizeof(void *) != 4 || offsetof(c_contrail_definition, m_used_states) == 0x244) ? 1 : -1];

typedef char contrail_definition_shader_offset[(offsetof(c_contrail_definition, render_source) == 0x130) ? 1 : -1];
typedef char contrail_definition_appearance_offset[(offsetof(c_contrail_definition, m_appearance_flags) == 0x12c) ? 1 : -1];
typedef char contrail_definition_uv_offset[(offsetof(c_contrail_definition, m_uv_tiling_rate) == 0x170) ? 1 : -1];
typedef char contrail_definition_properties_offset[(offsetof(c_contrail_definition, m_gpu_data) == 0x248) ? 1 : -1];
typedef char contrail_definition_acceleration_offset[(offsetof(c_contrail_definition, m_profile_self_acceleration) == 0x64) ? 1 : -1];
typedef char contrail_definition_m_profile_offset[(offsetof(c_contrail_definition, m_profile_offset) == 0xbc) ? 1 : -1];
typedef char contrail_definition_color_offset[(offsetof(c_contrail_definition, m_profile_color) == 0x180) ? 1 : -1];

#endif
