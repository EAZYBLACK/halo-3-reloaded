#ifndef EFFECTS_BEAM_TYPES_H
#define EFFECTS_BEAM_TYPES_H

#include <stddef.h>
#include "tag_files/tag_types.h"
#include "tag_files/tag_groups.h"
#include "render_methods/render_method.h"
#include "effects/editable_property.h"
#include "effects/effect_runtime_storage.h"
#include "memory/data.h"

struct real_matrix4x3;

class c_beam_definition
{
public:
    // bits of c_beam_definition::m_appearance_flags
    enum e_appearance_flags
    {
        _double_sided_bit = 0,
        _origin_faded_bit,
        k_number_of_on_disk_beam_appearance_flags = 1,
        _edge_faded_bit,
        _fogged_bit,
        k_number_of_beam_appearance_flags
    };

    string_id m_name;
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
    unsigned char m_profile_type;
    unsigned char m_ngon_sides;
    real_vector2d m_uv_tiling_rate;
    real_vector2d m_uv_scroll_rate;
    float m_origin_fade_range;
    float m_origin_fade_cutoff;
    float m_edge_fade_range;
    float m_edge_fade_cutoff;
    c_editable_property<c_beam_states> m_length;
    c_editable_property<c_beam_states> m_offset;
    c_editable_property<c_beam_states> m_profile_density;
    c_editable_property<real_point2d> m_profile_offset;
    c_editable_property<c_beam_states> m_profile_rotation;
    c_editable_property<c_beam_states> m_profile_thickness;
    c_editable_property<c_beam_states> m_profile_color;
    c_editable_property<c_beam_states> m_profile_alpha;
    c_editable_property<c_beam_states> m_profile_black_point;
    c_editable_property<c_beam_states> m_profile_palette;
    c_editable_property<c_beam_states> m_profile_intensity;
    unsigned long m_constant_per_profile_properties;
    unsigned long m_used_states;
    unsigned long m_max_profile_count;
    s_tag_block gpu_properties;
    s_tag_block gpu_functions;
    s_tag_block gpu_colors;

    __forceinline const c_render_method *get_shader() const { return &m_shader; }
    __forceinline void evaluate_length_if_not_constant_over_time(const c_beam_states *particle_states, float *result) const
    {
        if (!c_editable_property_base::property_value_is_initialized(result) || !m_length.is_constant_over_time())
            *result = m_length.evaluate(particle_states);
    }
    __forceinline void evaluate_offset_if_not_constant_over_time(const c_beam_states *particle_states, float *result) const
    {
        if (!c_editable_property_base::property_value_is_initialized(result) || !m_offset.is_constant_over_time())
            *result = m_offset.evaluate(particle_states);
    }
    __forceinline void evaluate_profile_density_if_not_constant_over_time(const c_beam_states *particle_states, float *result) const
    {
        if (!c_editable_property_base::property_value_is_initialized(result) || !m_profile_density.is_constant_over_time())
            *result = m_profile_density.evaluate(particle_states);
    }
    __forceinline bool get_fogged() const { return (m_appearance_flags & FLAG(_fogged_bit)) != 0; }
};

class c_beam_system_definition
{
public:
    s_tag_block m_beams;
    const c_beam_definition *get_beam_definition(long block_index) const
    {
        return (const c_beam_definition *)tag_block_get_element_with_size(&m_beams, block_index, sizeof(c_beam_definition));
    }
};

class c_beam_location;
class c_beam_states;

class c_beam_system
{
public:
    // bits of c_beam_system::m_flags
    enum
    {
        _beam_system_should_live_bit = 0,
        _beam_system_should_frame_advance_bit,
        _beam_system_should_render_bit,
        _beam_system_ever_frame_advanced_bit
    };

    static void dispose_from_game();
    void set_should_live(bool should_live)
    {
        if (should_live)
            m_flags |= FLAG(_beam_system_should_live_bit);
        else
            m_flags &= ~FLAG(_beam_system_should_live_bit);
    }
    void set_should_frame_advance(bool should_frame_advance)
    {
        if (should_frame_advance)
            m_flags |= FLAG(_beam_system_should_frame_advance_bit);
        else
            m_flags &= ~FLAG(_beam_system_should_frame_advance_bit);
    }
    void set_should_render(bool should_render)
    {
        if (should_render)
            m_flags |= FLAG(_beam_system_should_render_bit);
        else
            m_flags &= ~FLAG(_beam_system_should_render_bit);
    }
    void set_ever_frame_advanced(bool ever_frame_advanced)
    {
        if (ever_frame_advanced)
            m_flags |= FLAG(_beam_system_ever_frame_advanced_bit);
        else
            m_flags &= ~FLAG(_beam_system_ever_frame_advanced_bit);
    }
    static __forceinline c_beam_system *get(long datum_index);
    void frame_advance(float delta_time);
    static __forceinline void pulse_all(float delta_time);
    static __forceinline void destroy(long datum_index);
    bool get_should_live() const { return ((m_flags >> _beam_system_should_live_bit) & 1) != 0; }
    bool get_should_frame_advance() const { return ((m_flags >> _beam_system_should_frame_advance_bit) & 1) != 0; }


    union { long m_salt; unsigned short m_identifier; };
    long m_effect_index;
    unsigned char m_event_block_index;
    unsigned char m_priority;
    unsigned short m_event_counter;
    long m_part_block_index;
    long m_definition_index;
    long m_first_location_index;
    unsigned short m_flags;
    unsigned char m_camera_mode;
    signed char m_first_person_user_mask;
    float m_age;
    float m_effect_scale_a;
    float m_effect_scale_b;
    long m_lod;

    static void initialize_for_map();
    static void frame_advance_all(float delta_time);
    long add_beam_location(const real_matrix4x3 *matrix, unsigned long random_seed);
    void query_effect(float delta_time);
};

__forceinline c_beam_system *c_beam_system::get(long datum_index)
{
    s_data_array *systems = (s_data_array *)g_beam_system_data;
    return datum_get<c_beam_system>(systems, datum_index);
}

class c_beam
{
public:
    static void dispose_from_game();
    static long create(unsigned char priority, long parent_index, long definition_block_index, unsigned long random_seed);
    void frame_advance(float delta_time, c_beam_states *beam_states);
    __forceinline const c_beam_definition *get_definition() const;
    void submit() const;
    void render() const;
    __forceinline float get_capped_length() const { return m_capped_length; }
    __forceinline float get_profile_density() const { return m_profile_density; }
    __forceinline long get_definition_index() const { return m_definition_block_index; }
    __forceinline const ::c_beam_location *get_parent_location() const;
private:
    static void render_callback(const void *user_data, long user_context);
public:
    static __forceinline c_beam *get(long datum_index);

    static void destroy(long datum_index);
    long m_identifier;
    long m_next_sibling_index;
    long m_beam_gpu_index;
    long m_definition_block_index;
    long m_parent_location_index;
    long m_flags;
    float m_uncapped_length;
    float m_capped_length;
    float m_offset;
    float m_profile_density;
    unsigned long m_random_seed_starter;
    float m_random_seed[2];
};

__forceinline c_beam *c_beam::get(long datum_index)
{
    return datum_get<c_beam>(g_beam_data, datum_index);
}

typedef char beam_length_property_offset[(offsetof(c_beam_definition, m_length) == 0x68) ? 1 : -1];
typedef char beam_offset_property_offset[(offsetof(c_beam_definition, m_offset) == 0x88) ? 1 : -1];
typedef char beam_profile_density_property_offset[(offsetof(c_beam_definition, m_profile_density) == 0xa8) ? 1 : -1];
typedef char beam_profile_offset_property_offset[(offsetof(c_beam_definition, m_profile_offset) == 0xc8) ? 1 : -1];
typedef char beam_profile_rotation_property_offset[(offsetof(c_beam_definition, m_profile_rotation) == 0xf8) ? 1 : -1];
typedef char beam_definition_size[(sizeof(c_beam_definition) == 0x208) ? 1 : -1];
typedef char beam_definition_m_used_states_offset[(offsetof(c_beam_definition, m_used_states) == 0x1dc) ? 1 : -1];
typedef char beam_definition_profiles_offset[(offsetof(c_beam_definition, m_max_profile_count) == 0x1e0) ? 1 : -1];
typedef char beam_definition_properties_offset[(offsetof(c_beam_definition, gpu_properties) == 0x1e4) ? 1 : -1];
typedef char beam_definition_functions_offset[(offsetof(c_beam_definition, gpu_functions) == 0x1f0) ? 1 : -1];
typedef char beam_definition_colors_offset[(offsetof(c_beam_definition, gpu_colors) == 0x1fc) ? 1 : -1];
typedef char beam_system_size[(sizeof(c_beam_system) == 0x2c) ? 1 : -1];
typedef char beam_system_def_offset[(offsetof(c_beam_system, m_definition_index) == 0x10) ? 1 : -1];
typedef char beam_system_age_offset[(offsetof(c_beam_system, m_age) == 0x1c) ? 1 : -1];
typedef char beam_system_part_offset[(offsetof(c_beam_system, m_part_block_index) == 0xc) ? 1 : -1];
typedef char beam_system_user_offset[(offsetof(c_beam_system, m_first_person_user_mask) == 0x1b) ? 1 : -1];
typedef char beam_size[(sizeof(::c_beam) == 0x34) ? 1 : -1];
typedef char beam_offset_offset[(offsetof(::c_beam, m_capped_length) == 0x1c) ? 1 : -1];
typedef char beam_random_offset[(offsetof(::c_beam, m_random_seed) == 0x2c) ? 1 : -1];

#endif // EFFECTS_BEAM_TYPES_H
