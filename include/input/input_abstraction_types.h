#ifndef INPUT_INPUT_ABSTRACTION_TYPES_H
#define INPUT_INPUT_ABSTRACTION_TYPES_H

#include "math/real_math_types.h"
#include "shell/shell_types.h"

// Types of input_abstraction_globals (tu/blamlibxbox/input_abstraction.cpp).

enum e_input_action
{
    _input_action_jump = 0,
    _input_action_switch_grenade,
    _input_action_switch_weapon,
    _input_action_action,
    _input_action_reload_right,
    _input_action_use,
    _input_action_reload_left,
    _input_action_pick_up_left,
    _input_action_right_trigger,
    _input_action_left_trigger,
    _input_action_melee,
    _input_action_throw_grenade,
    _input_action_unknown12,
    _input_action_crouch,
    _input_action_zoom,
    _input_action_unknown15,
    _input_action_unknown16,
    _input_action_unknown17,
    _input_action_unknown18,
    _input_action_unknown19,
    _input_action_unknown20,
    _input_action_unknown21,
    _input_action_unknown22,
    _input_action_unknown23,
    _input_action_unknown24,
    _input_action_unknown25,
    _input_action_unknown26,
    _input_action_skip_cinematic,
    k_input_action_count
};

// One abstract button of a controller's game input state.
class c_abstract_button
{
public:
    c_abstract_button();
    float down_amount();
    unsigned char down_frames() const;
    unsigned short down_msec();

    void unlock() { m_button_locked_index = -1; }
    __forceinline void latch() { m_flags |= 1; }
    __forceinline bool latched() const { return (m_flags & 1) != 0; }
    __forceinline void set_latch_bit(bool latch)
    {
        if (latch)
            m_flags |= 1;
        else
            m_flags &= ~1;
    }
    __forceinline bool access_valid() const { return m_button_locked_index == -1 || m_button_locked_index == m_button_accessor_index; }
    signed char access_context() const { return m_button_locked_index; }
    void set_access_context(signed char context) { m_button_locked_index = context; }
    __forceinline void update(unsigned short down_msec, unsigned short down_frames, unsigned char down_amount)
    {
        m_down_msec = down_msec;
        m_down_frames = (unsigned char)down_frames;
        m_down_amount = (float)down_amount / 255.0f;
        if (!m_down_frames && latched())
            set_latch_bit(false);
    }

    // inline readers: the controller input path inlines these at its hot sites
    unsigned char get_down_frames() const
    {
        unsigned char result = 0;
        if (!latched() && access_valid())
            result = m_down_frames;
        return result;
    }
    float get_down_amount()
    {
        float result = 0.0f;
        if (!latched() && access_valid())
            result = m_down_amount;
        return result;
    }
    unsigned short get_down_msec() const
    {
        unsigned short result = 0;
        if (!latched() && access_valid())
            result = m_down_msec;
        return result;
    }
    void set_accessor(long button_index) { m_button_accessor_index = (signed char)button_index; }
    void lock()
    {
        if (access_valid() && m_button_locked_index != -1)
        {
            m_button_locked_index = -1;
            m_flags |= 1;
        }
    }
    void unlock_to_access()
    {
        if (access_valid())
            m_button_locked_index = m_button_accessor_index;
    }
    void set_locked()
    {
        if (m_button_locked_index != -1)
        {
            m_button_locked_index = -1;
            m_flags |= 1;
        }
    }
    void set_unlocked() { m_button_locked_index = m_button_accessor_index; }

    unsigned short m_down_msec;
    unsigned char m_down_frames;
    unsigned char m_flags;
    float m_down_amount;
    signed char m_button_accessor_index;
    signed char m_button_locked_index;
};

struct s_gamepad_input_preferences
{
    float yaw_rate;
    float pitch_rate;
    unsigned char control_to_gamepad_button_mapping[k_input_action_count];
    short joystick_controls;
    bool invert_look;
    bool invert_aircraft_control;
};

// A controller's preferences and the theater camera settings stored beside them (flying_camera.cpp reads the
// camera fields: the control scheme of the free camera's toggle button, its speed and its boost scale).
struct s_controller_look_settings
{
    s_gamepad_input_preferences preferences;
    short panning;
    float flying_camera_speed;
    float flying_camera_thrust;
};

struct s_game_input_state
{
    c_abstract_button abstract_gamepad_buttons[16];
    unsigned char button_remap[k_input_action_count];
    point2d abstract_sticks[2];
    real_vector2d throttle;
    real_vector2d look;
    float aircraft_pitch;
    float lookstick_pitch;
    bool aim_instantaneously;

    c_abstract_button &get_button(long button_index)
    {
        abstract_gamepad_buttons[button_remap[button_index]].set_accessor(button_index);
        return abstract_gamepad_buttons[button_remap[button_index]];
    }
};

struct s_input_abstraction_globals
{
    __forceinline s_input_abstraction_globals() {}
    s_controller_look_settings player_controller_settings[k_number_of_controllers];
    s_game_input_state input_state[k_number_of_controllers];
    long device_enumeration_startup_timer;
    bool controller_available[k_number_of_controllers];
    bool initialized;
};

typedef char input_abstraction_button_size[(sizeof(c_abstract_button) == 12) ? 1 : -1];
typedef char input_abstraction_preferences_size[(sizeof(s_gamepad_input_preferences) == 0x28) ? 1 : -1];
typedef char input_abstraction_look_settings_size[(sizeof(s_controller_look_settings) == 0x34) ? 1 : -1];
typedef char input_abstraction_input_state_size[(sizeof(s_game_input_state) == 0x100) ? 1 : -1];
typedef char input_abstraction_globals_size[(sizeof(long) != 4 || sizeof(s_input_abstraction_globals) == 0x4dc) ? 1 : -1];

#endif // INPUT_INPUT_ABSTRACTION_TYPES_H
