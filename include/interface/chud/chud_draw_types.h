#ifndef INTERFACE_CHUD_CHUD_DRAW_TYPES_H
#define INTERFACE_CHUD_CHUD_DRAW_TYPES_H

#include "math/real_math_types.h"
#include "tag_files/tag_types.h"
#include "interface/chud/chud_point_tracker_types.h"
#include <stddef.h>

enum
{
    _chud_widget_animation_type_initializing = 0,
    _chud_widget_animation_type_active,
    _chud_widget_animation_type_flashing,
    _chud_widget_animation_type_readying,
    _chud_widget_animation_type_unreadying,
    _chud_widget_animation_type_impulse,
    k_chud_widget_animation_type_count
};

enum e_chud_render_color_output
{
    _widget_render_color_output_custom0 = 0,
    _widget_render_color_output_custom1,
    _widget_render_color_output_custom2,
    _widget_render_color_output_custom3,
    _widget_render_color_output_animation0,
    _widget_render_color_output_animation1,
    _widget_render_color_output_sb_friendly,
    _widget_render_color_output_sb_enemy,
    _widget_render_color_output_arming_meter,
    _widget_render_color_output_metagame_p1,
    _widget_render_color_output_metagame_p2,
    _widget_render_color_output_metagame_p3,
    _widget_render_color_output_metagame_p4,
    _widget_render_color_output_unused8,
    k_widget_render_color_output_explicit_count,
    k_widget_render_color_output_count = 42
};

enum e_chud_draw_anchor
{
    _chud_widget_anchor_top_left = 0,
    _chud_widget_anchor_top_right = 1,
    _chud_widget_anchor_bottom_right = 2,
    _chud_widget_anchor_bottom_left = 3,
    _chud_widget_anchor_crosshair = 4,
    _chud_widget_anchor_top_center = 5,
    _chud_widget_anchor_grenade_human = 6,
    _chud_widget_anchor_grenade_plasma = 7,
    _chud_widget_anchor_grenade_brute = 8,
    _chud_widget_anchor_grenade_fire = 9,
    _chud_widget_anchor_scoreboard_friendly = 10,
    _chud_widget_anchor_scoreboard_enemy = 11,
    _chud_widget_anchor_parent = 12,
    _chud_widget_anchor_center = 13,
    _chud_widget_anchor_backpack_weapon = 14,
    _chud_widget_anchor_equipment = 15,
    _chud_widget_anchor_directional_damage = 16,
    _chud_widget_anchor_messages = 22,
    _chud_widget_anchor_bottom_center = 23,
    _chud_widget_anchor_weapon_target = 24,
    _chud_widget_anchor_state_message_right = 25,
    _chud_widget_anchor_state_message_left = 26,
    _chud_widget_anchor_state_message_bottom_state = 27,
    _chud_widget_anchor_state_message_bottom_primary = 28,
    _chud_widget_anchor_scoreboard_friendly_score_offset = 29,
    _chud_widget_anchor_scoreboard_enemy_score_offset = 30,
    _chud_widget_anchor_metagame_bar = 31,
    _chud_widget_anchor_metagame_p1 = 32,
    _chud_widget_anchor_metagame_p2 = 33,
    _chud_widget_anchor_metagame_p3 = 34,
    _chud_widget_anchor_metagame_p4 = 35,
    _chud_widget_anchor_top_center_savedfilm = 36,
};

struct s_chud_aux_animation_data
{
    float flash_value;
    float alpha_value;
    real_vector4d texture_animation_value;
};

typedef char chud_aux_animation_size[(sizeof(s_chud_aux_animation_data) == 0x18) ? 1 : -1];

struct s_chud_bitmap_info
{
    long bitmap_group_index;
    long bitmap_index;
    long bitmap_width;
    long bitmap_height;
    real_rectangle2d bitmap_sampled_bounds;
    float sampled_width;
    float sampled_height;
};
struct s_chud_render_data
{
    long vertex_shader_tag_index;
    long pixel_shader_tag_index;
    real_vector4d chud_color_outputs[6];        // pixel constants 24..29
    real_vector4d chud_scalar_output_abcd;      // pixel constant 30
    real_vector4d chud_scalar_output_ef;        // pixel constant 31
    real_vector4d texture_transform;            // vertex constant 32
};
struct s_chud_widget_placement_data
{
    union { float f0; struct { unsigned short anchor; unsigned short anchor_flags; }; };
    float anchor_x;
    float anchor_y;
    real_point2d origin_offset;
    real_vector2d widget_scale;
};
struct s_widget_geometry_vertex_simple
{
    real_point2d position;
    real_point2d texcoord;
};
struct s_widget_geometry_quad_simple
{
    s_widget_geometry_vertex_simple corners[4];
};
struct s_widget_geometry
{
    real_point3d widget_origin;
    real_vector2d widget_scale;
    real_point3d origin_offset;
    real_euler_angles3d widget_orientation;
    long texture_reference;
    long texture_address_mode;
    union { struct { float x0, x1, y0, y1; }; real_rectangle2d bounds; };
    real_rectangle2d texture_sample_bounds;
    long quad_count;
    s_widget_geometry_quad_simple quads[96];
};
// values of s_chud_widget_render_data::shader_type
enum
{
    _chud_shader_type_simple = 0,
    _chud_shader_type_meter,
    _chud_shader_type_text_simple,
    _chud_shader_type_meter_shield,
    _chud_shader_type_meter_gradient,
    _chud_shader_type_crosshair,
    _chud_shader_type_directional_damage,
    _chud_shader_type_solid,
    _chud_shader_type_sensor,
    _chud_shader_type_meter_single_color,
    _chud_shader_type_navpoints,
    _chud_shader_type_medal,
    _chud_shader_type_texture_cam,
    _chud_shader_type_cortana_screen,
    _chud_shader_type_cortana_camera,
    _chud_shader_type_cortana_offscreen,
    _chud_shader_type_cortana_screen_final,
    _chud_shader_type_meter_chapter,
    _chud_shader_type_meter_double_gradient,
    _chud_shader_type_meter_radial_gradient,
    _chud_shader_type_turbulence,
    _chud_shader_type_emblem,
    _chud_shader_type_cortana_composite,
    _chud_shader_type_directional_damage_apply,
    _chud_shader_type_really_simple,
    k_chud_shader_type_count
};

// values of s_chud_widget_render_data::scalar_outputs
enum
{
    _widget_render_scalar_output_external0 = 0,
    _widget_render_scalar_output_external1,
    _widget_render_scalar_output_custom0,
    _widget_render_scalar_output_custom1,
    _widget_render_scalar_output_custom2,
    _widget_render_scalar_output_custom3,
    _widget_render_scalar_output_animation_flash,
    _widget_render_scalar_output_animation1,
    k_widget_render_scalar_output_count
};

struct s_chud_widget_render_data
{
    short shader_type;
    short pad2;
    short external_inputs[2];
    unsigned long custom_colors[4];
    float custom_scalars[4];
    unsigned short color_outputs[6];
    unsigned short scalar_outputs[6];
};
struct s_anchor_basis
{
    float scale;
    real_vector3d forward;
    real_vector3d left;
    real_vector3d up;
    real_point3d position;
};

// values of s_chud_runtime_widget_datum::widget_state
enum
{
    _widget_state_off = 0,
    _widget_state_initializing,
    _widget_state_active,
    _widget_state_flashing,
    _widget_state_readying,
    _widget_state_unreadying,
    _widget_state_impulse,
    k_widget_state_count
};

struct s_chud_runtime_widget_datum
{
    // bits of s_chud_runtime_widget_datum::flags
    enum
    {
        _widget_hidden_bit = 0
    };

    short identifier;
    signed char runtime_hud_num;
    signed char collection_index;
    signed char widget_index;
    unsigned char flags;
    short widget_state;
    short state_timer_msec;
    long next_drawn_widget_index;
    float input_values[2];
};


struct s_chud_cortana_suck_definition
{
    float maximum_distance;
    float near_config[24];
    s_tag_reference near_sound;
    float far_config[24];
    s_tag_reference far_sound;
};


class c_curved_hud_test;
extern "C" void curved_hud_test_transform_simple(c_curved_hud_test *, float, float, real_point2d *);

class c_curved_hud_test
{
    friend void curved_hud_test_transform_simple(c_curved_hud_test *, float, float, real_point2d *);
public:
    // Projects the HUD onto the curved surface described by g_chud_draw_globals (curvature, pixel bounds).
    c_curved_hud_test();
    void inverse_transform(real_point2d *source, float *x, float *y);
    void set_constants(long);
private:
    // Four 16-byte rows uploaded to vertex shader constants 24..27.
    real_vector4d m_basis[4];
    // tan of the half-angles: i = horizontal (angle * aspect), j = vertical.
    real_vector2d m_offset;
    real_point2d m_screen_offset;
    real_vector2d m_screen_half_scale;
    float m_source_fov_y;
    float m_source_aspect;
    float m_offset_z;
    // Angle spanned by the top edge divided by the HUD width in pixels.
    float m_z_value_scale;
    real_vector2d m_scale;
};


struct s_chud_cortana_effect_basis
{
    real_point2d position;
    real_vector2d vec0;
};

class c_chud_cortana_effect;
struct s_chud_shared_persistent_user_data;
extern "C" void chud_cortana_effect_begin_frame(c_chud_cortana_effect *, long);
void cortana_effect_render_cortana_buffer();

class c_chud_cortana_effect
{
    friend void chud_cortana_effect_begin_frame(c_chud_cortana_effect *, long);
    friend void chud_persistent_display_state_reset(s_chud_shared_persistent_user_data *);
    friend void chud_dispose_from_old_map();
public:
    void set_constants(float effect_blend, float suck_virtual_x, float suck_virtual_y);
    void update_noise(float effect_blend);
    void compute_effect_config(long user_index);
    void render_debug(long user_index);
    void update(long user_index);

private:
    long m_suck_object_index;
    long m_suck_marker_id;
    bool m_suck_enabled;
    float m_range_multiplier;
    real_vector4d m_vertex_constant0;
    s_chud_cortana_effect_basis m_vertex_constant1;
    real_vector4d m_vertex_constant3;
    s_chud_cortana_effect_basis m_vertex_constant4;
    float m_noise_a_theta;
    float m_noise_b_theta;
    real_point3d m_effect_origin;
    c_chud_point_tracker m_effect_tracker;
    float m_effect_blend;
    float m_cortana_distance_t;
    float m_desired_power;
    float m_current_power;
    // match: 0x4883b8: reset traverses all four contiguous sound handles.
    union
    {
        struct { long m_sounds[2]; long m_sound_handles_far[2]; };
        long m_sound_handles[4];
    };
    union
    {
        struct { long m_near_config_flags; long m_far_config_flags; };
        long m_states[2];
    };
    // The blended heading config contains twelve bounds followed by its sound reference.
    real_bounds m_noise_bounds;
    real_bounds m_vertex_bounds[5];
    real_bounds m_pixel_bounds[6];
    s_tag_reference sound_reference;
};


typedef char chud_cortana_effect_size[(sizeof(c_chud_cortana_effect) == 0x128) ? 1 : -1];

typedef char chud_draw_layout_check_1[(sizeof(s_chud_runtime_widget_datum) == 0x18) ? 1 : -1];
typedef char chud_draw_layout_check_2[(sizeof(s_chud_cortana_suck_definition) == 0xe4) ? 1 : -1];
typedef char chud_draw_layout_check_3[(offsetof(s_chud_cortana_suck_definition, near_sound) == 0x64) ? 1 : -1];
typedef char chud_draw_layout_check_4[(offsetof(s_chud_cortana_suck_definition, far_sound) == 0xd4) ? 1 : -1];
typedef char chud_draw_layout_check_5[(sizeof(c_curved_hud_test) == 0x70) ? 1 : -1];
typedef char chud_widget_render_data_size_check[(sizeof(s_chud_widget_render_data) == 0x40) ? 1 : -1];
typedef char chud_widget_render_data_external_inputs_check[(offsetof(s_chud_widget_render_data, external_inputs) == 4) ? 1 : -1];

#endif
