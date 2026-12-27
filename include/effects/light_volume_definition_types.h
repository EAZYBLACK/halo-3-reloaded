#ifndef EFFECTS_LIGHT_VOLUME_DEFINITION_TYPES_H
#define EFFECTS_LIGHT_VOLUME_DEFINITION_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "render_methods/render_method.h"
#include "effects/editable_property.h"

// One element of a light volume system tag ('ltvl').
class c_light_volume_definition
{
public:
    // bits of c_light_volume_definition::m_appearance_flags
    enum e_appearance_flags
    {
        _light_volume_fogged = 1
    };

    long m_name;
    union
    {
        c_render_method m_shader;
        struct
        {
            s_tag_reference render_method_reference;
            s_tag_block shader_options;
            s_tag_block shader_parameters;
            s_tag_block shader_postprocess;
            unsigned short shader_flags;
            unsigned char shader_sort_layer;
            unsigned char shader_version;
            long shader_atmosphere_index;
        };
    };
    long prediction_atom_index;
    unsigned short m_appearance_flags;
    float m_brightness_ratio;
    c_editable_property<c_light_volume_states> m_length;
    c_editable_property<c_light_volume_states> m_offset;
    c_editable_property<c_light_volume_states> m_profile_density;
    c_editable_property<c_light_volume_states> m_profile_length;
    c_editable_property<c_light_volume_states> m_profile_thickness;
    c_editable_property<c_light_volume_states> m_profile_color;
    c_editable_property<c_light_volume_states> m_profile_alpha;
    c_editable_property<c_light_volume_states> m_profile_intensity;
    unsigned long m_constant_per_profile_properties;
    unsigned long m_used_states;
    unsigned long m_max_profile_count;
    s_tag_block gpu_properties;
    s_tag_block gpu_functions;
    s_tag_block gpu_colors;
};

class c_light_volume_system_definition
{
public:
    c_typed_tag_block<c_light_volume_definition> m_light_volumes;
};

typedef char light_volume_definition_size[(sizeof(void *) != 4 || sizeof(c_light_volume_definition) == 0x17c) ? 1 : -1];
typedef char light_volume_definition_sort_layer_offset[(offsetof(c_light_volume_definition, m_shader) + offsetof(c_render_method, sort_layer) == 0x3a) ? 1 : -1];
typedef char light_volume_definition_length_offset[(offsetof(c_light_volume_definition, m_length) == 0x4c) ? 1 : -1];
typedef char light_volume_definition_used_states_offset[(offsetof(c_light_volume_definition, m_used_states) == 0x150) ? 1 : -1];
typedef char light_volume_definition_max_profile_count_offset[(offsetof(c_light_volume_definition, m_max_profile_count) == 0x154) ? 1 : -1];

#endif // EFFECTS_LIGHT_VOLUME_DEFINITION_TYPES_H
