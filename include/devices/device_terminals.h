#ifndef DEVICES_DEVICE_TERMINALS_H
#define DEVICES_DEVICE_TERMINALS_H

#include "devices/device_datum.h"
#include "devices/device_definitions.h"
#include "interface/gui_screens/terminals/gui_screen_terminals.h"

enum e_terminal_state
{
    _terminal_state_default,
    _terminal_state_fly_in,
    _terminal_state_ui,
    k_terminal_state_count
};

// bits of _terminal_datum::flags, _terminal_datum::screen_flags
enum e_terminal_flags
{
    _terminal_start_bit = 0,
    _terminal_start_scripted_scroll_bit,
    _terminal_scripted_scroll_bit,
    _terminal_disallow_error_bit
};

// values of _terminal_datum::screen_state
enum e_terminal_screen_state
{
    _terminal_screen_inactive = 0,
    _terminal_screen_intro,
    _terminal_screen_dummy,
    _terminal_screen_error,
    _terminal_screen_seek,
    _terminal_screen_story,
    k_terminal_screen_state_count
};

struct _terminal_datum : _device_datum
{
    union { short flags; c_flags_no_init<long, short, 4> screen_flags; };
    c_enum<e_terminal_state, short, 0, k_terminal_state_count> state;
    short state_timer;
    short screen_state;
    short screen_state_timer;
    long reader_unit_index;
    real_vector3d activation_error_and_frame_color_values;
    real_vector2d scroll_velocity;
    real_point2d scroll_position;
    float reading_mode;
    bool desired_reading_mode;
    short reading_mode_transition_ticks;
    short reading_mode_max_transition_ticks;
    float overlay_intensity;
    float hex_intensity;
    bool currently_seeking;
    bool finished_seek;
    short seek_transition_ticks;
    short seek_transition_max_ticks;
    short seek_ticks;
    real_vector2d seek_desired_velocity;
    real_vector2d seek_original_velocity;
    bool seek_transitioning_to_zero;
    real_point2d seek_initial_position;
    real_vector2d seek_b;
    real_vector2d seek_c;
    bool can_exit;
};
struct terminal_definition : device_definition
{
    long pad190;
    string_id action_string;
    short terminal_number;
    short reserved19a;
    float exposure_value;
    s_tag_reference activation_sound;
    s_tag_reference deactivation_sound;
    // Terminal UI reads the page and exit sound indices at +0x1cc/+0x1dc.
    s_tag_reference translation_sound;
    s_tag_reference untranslation_sound;
    s_tag_reference error_sound;
    terminal_difficulty_setting settings[4];
};
typedef char terminal_definition_number_offset[(offsetof(terminal_definition, terminal_number) == 0x198) ? 1 : -1];
typedef char terminal_definition_settings_offset[(offsetof(terminal_definition, settings) == 0x1f0) ? 1 : -1];
typedef char terminal_action_string_offset[(offsetof(terminal_definition, action_string) == 0x194) ? 1 : -1];
typedef char terminal_exposure_value_offset[(offsetof(terminal_definition, exposure_value) == 0x19c) ? 1 : -1];
typedef char terminal_activation_sound_offset[(offsetof(terminal_definition, activation_sound) + offsetof(s_tag_reference, index) == 0x1ac) ? 1 : -1];
typedef char terminal_screen_state_offset[(offsetof(_terminal_datum, screen_state) == 0x22e) ? 1 : -1];
typedef char terminal_hidden_object_offset[(offsetof(_terminal_datum, reader_unit_index) == 0x234) ? 1 : -1];
typedef char terminal_final_screen_offset[(offsetof(_terminal_datum, can_exit) == 0x29c) ? 1 : -1];

// Functions defined in tu/objectslibxbox/device_terminals.cpp that other units call.

union real_point3d;

extern "C" bool device_terminal_allow_interaction(long terminal_index, const real_point3d *point);

extern "C" const float k_terminal_scroll_rates[];

// Values device_terminal_compute_function_value returns for the layer1_x and layer1_y functions.
extern "C" float layer1_x_value;
extern "C" float layer1_y_value;

bool device_terminal_update(long terminal_index);

#endif // DEVICES_DEVICE_TERMINALS_H
