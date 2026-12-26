#ifndef INTERFACE_CHUD_CHUD_DEFINITIONS_H
#define INTERFACE_CHUD_CHUD_DEFINITIONS_H

#include "cseries/cseries_types.h"
#include "tag_files/tag_types.h"
#include <stddef.h>

enum
{
    _chud_widget_text_font_full_screen_hud_message = 0,
    _chud_widget_text_font_split_screen_hud_message,
    _chud_widget_text_font_terminal,
    _chud_widget_text_font_body_text,
    _chud_widget_text_font_title,
    _chud_widget_text_font_super_large,
    _chud_widget_text_font_large_body_text,
    _chud_widget_text_font_english_body_text,
    _chud_widget_text_font_hud_number,
    _chud_widget_text_font_subtitle,
    _chud_widget_text_font_main_menu,
};

// March chud.obj 8363c278 picks dervish_sound (+0x18) instead of sound when its alternate flag is set.
struct chud_sound_element_definition
{
    s_tag_reference chief_sound;
    long type_flags;
    float scale;
    s_tag_reference dervish_sound;
};
typedef char chud_sound_reference_size[(sizeof(chud_sound_element_definition) == 0x28) ? 1 : -1];
typedef char chud_sound_reference_dervish_sound_offset[(offsetof(chud_sound_element_definition, dervish_sound) == 0x18) ? 1 : -1];

// values of s_chud_widget_animation_block::input_type
enum
{
    _chud_widget_animation_input_type_time = 0,
    _chud_widget_animation_input_type_external_input_1,
    _chud_widget_animation_input_type_external_input_2,
    k_chud_widget_animation_input_type_count
};

struct s_chud_widget_animation_block
{
    unsigned short flags;
    short input_type;
    s_tag_reference animation_tag;
};

struct s_chud_widget_animation_data
{
    s_chud_widget_animation_block animations[6];
    long compute_type_duration_msec(long type_index, bool ignore_loops);
};

typedef char chud_widget_animation_entry_size[(sizeof(s_chud_widget_animation_block) == 20) ? 1 : -1];
typedef char chud_widget_animation_tag_entry_animation_tag_offset[(offsetof(s_chud_widget_animation_block, animation_tag) == 4) ? 1 : -1];
typedef char chud_widget_animation_data_size[(sizeof(s_chud_widget_animation_data) == 0x78) ? 1 : -1];

struct state
{
    unsigned short active_flags[8];
    unsigned short impulse_grenade_flags;
    unsigned short active_flags_12;
    unsigned short active_flags_14;
    unsigned short active_flags_16;
    unsigned short impulse_ammo_flags;
    unsigned short weapon_active_flags[3];
    unsigned short flashing;
    unsigned short weaponFlashing;
    unsigned short hide;
};

// bits of s_chud_widget_base::base_flags
enum
{
    _chud_widget_base_die_on_active_bit = 0,
    _chud_widget_base_skip_input_update_when_inactive_bit,
    _chud_widget_base_reset_timer_on_input_change_bit,
    _chud_widget_base_weapon_swap_hack_bit,
    _chud_widget_base_equipment_hack_bit
};

struct s_chud_widget_base
{
    string_id artist_name;
    short scripting_class;
    unsigned char base_flags;
    unsigned char sort_layer;
    c_typed_tag_block<state> state_data;
    s_tag_block placement_data;
    s_tag_block animation_data;
    s_tag_block render_data;

    long compute_state_duration_msec(long state_index, bool ignore_loops);
};

typedef char chud_widget_base_size[(sizeof(s_chud_widget_base) == 0x38) ? 1 : -1];
typedef char chud_widget_base_animation_offset[(offsetof(s_chud_widget_base, animation_data) == 0x20) ? 1 : -1];

// bits of s_chud_widget_bitmap::flags
enum
{
    _chud_widget_bitmap_mirror_horizontal_bit = 0,
    _chud_widget_bitmap_mirror_vertical_bit,
    _chud_widget_bitmap_extend_bit,
    _chud_widget_bitmap_use_texture_camera_bit,
    _chud_widget_bitmap_use_wrap_addressing_bit,
    _chud_widget_bitmap_auto_permute_bit,
    _chud_widget_bitmap_emblem_p1,
    _chud_widget_bitmap_emblem_p2,
    _chud_widget_bitmap_emblem_p3,
    _chud_widget_bitmap_emblem_p4,
    _chud_widget_bitmap_modify_alpha_with_custom_color_0_alpha
};

struct s_chud_widget_bitmap
{
    s_chud_widget_base base;
    long runtime_widget_index;
    unsigned short flags;
    unsigned short pad3e;
    s_tag_reference bitmap_reference;
    signed char fullscreen_sequence_index;
};
// bits of s_chud_widget_text::flags
enum
{
    _chud_widget_text_string_is_number_bit = 0,
    _chud_widget_text_force_2_digit_number_bit,
    _chud_widget_text_force_3_digit_number_bit,
    _chud_widget_text_kudos_bit,
    _chud_widget_text_postfix_meters_bit,
    _chud_widget_text_decimal_2_digits_bit,
    _chud_widget_text_decimal_3_digits_bit,
    _chud_widget_text_decimal_5_digits_bit,
    _chud_widget_text_superhuge_number_bit,
    _chud_widget_text_postfix_x_bit,
    _chud_widget_text_brackets_bit,
    _chud_widget_text_time_format_bit,
    _chud_widget_text_hh_mm_ss_time_format_bit,
    _chud_widget_text_budget_format_bit,
    _chud_widget_text_negative_kudos_bit
};

struct s_chud_widget_text
{
    s_chud_widget_base base;
    long runtime_widget_index;
    unsigned short flags;
    short font_type;
    long input_string;
};
// values of s_chud_widget_collection::scripting_class
enum
{
    _chud_scripting_class_undefined = 0,
    _chud_scripting_class_weapon_stats,
    _chud_scripting_class_crosshair,
    _chud_scripting_class_shield,
    _chud_scripting_class_grenades,
    _chud_scripting_class_messages,
    _chud_scripting_class_motion_sensor,
    _chud_scripting_class_grenade_spike,
    _chud_scripting_class_grenade_fire,
    k_chud_scripting_class_count
};

struct s_chud_widget_collection {
 string_id artist_name; short scripting_class; unsigned char base_flags; unsigned char sort_layer; c_typed_tag_block<state> state_data;
 s_tag_block placement_data; s_tag_block animation_data; s_tag_block render_data;
 long bitmap_widget_count; TAG_POINTER(s_chud_widget_bitmap) bitmap_widgets; long bitmap_widget_definition;
 long text_widget_count; TAG_POINTER(s_chud_widget_text) text_widgets; long text_widget_definition;
 __forceinline s_chud_widget_base *get_widget_by_index(long index) {
  if (index < bitmap_widget_count)
   return &bitmap_widgets[index].base;
  return &text_widgets[index - bitmap_widget_count].base;
 }
 __forceinline long get_widget_count() { return bitmap_widget_count + text_widget_count; }
 __forceinline long get_widget_runtime_index(long widget_index) {
  if (widget_index < bitmap_widget_count)
   return bitmap_widgets[widget_index].runtime_widget_index;
  return text_widgets[widget_index - bitmap_widget_count].runtime_widget_index;
 }
};

struct s_chud_definition
{
    long widget_collection_count;
    TAG_POINTER(s_chud_widget_collection) widget_collections;
    long widget_collection_definition;
    long low_ammo_loaded_threshold;
    long low_ammo_reserve_threshold;
    long low_battery_threshold;
};
typedef char chud_definition_loaded_warning_offset[(offsetof(s_chud_definition, low_ammo_loaded_threshold) == 0xc) ? 1 : -1];
typedef char chud_definition_total_warning_offset[(offsetof(s_chud_definition, low_ammo_reserve_threshold) == 0x10) ? 1 : -1];
typedef char chud_definition_low_battery_threshold_offset[(offsetof(s_chud_definition, low_battery_threshold) == 0x14) ? 1 : -1];

typedef char chud_bitmap_widget_flags_offset[(offsetof(s_chud_widget_bitmap, flags) == 0x3c) ? 1 : -1];
typedef char chud_bitmap_reference_widget_bitmap_reference_offset[(offsetof(s_chud_widget_bitmap, bitmap_reference) == 0x40) ? 1 : -1];
typedef char chud_bitmap_widget_size[(sizeof(s_chud_widget_bitmap) == 0x54) ? 1 : -1];
typedef char chud_text_widget_flags_offset[(offsetof(s_chud_widget_text, flags) == 0x3c) ? 1 : -1];
typedef char chud_text_widget_string_offset[(offsetof(s_chud_widget_text, input_string) == 0x40) ? 1 : -1];
typedef char chud_text_widget_size[(sizeof(s_chud_widget_text) == 0x44) ? 1 : -1];
typedef char chud_widget_collection_size[(sizeof(s_chud_widget_collection) == 0x50) ? 1 : -1];

// Animation channels occupy seven tag blocks, followed by the period.
// March 836a63f8 returns the unsigned period at +0x58 without any local variables.
struct s_chud_animation_definition
{
    unsigned short flags;
    unsigned short pad2;
    s_tag_block position;
    s_tag_block rotation;
    s_tag_block scale;
    s_tag_block unused;
    s_tag_block scalar;
    s_tag_block scalar_zero;
    s_tag_block texture;
    unsigned long runtime_period_msec;

    unsigned long get_period_msec() { return runtime_period_msec; }
};

typedef char chud_animation_definition_size[(sizeof(s_chud_animation_definition) == 0x5c) ? 1 : -1];
typedef char chud_animation_definition_period_offset[(offsetof(s_chud_animation_definition, runtime_period_msec) == 0x58) ? 1 : -1];

// Functions defined in tu/interfacelibxbox/chud_definitions.cpp that other units call.

extern "C" void chud_animation_interpolate_reals(const float *a, const float *b, float t, float *result, long count);

#endif // INTERFACE_CHUD_CHUD_DEFINITIONS_H
