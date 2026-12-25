#ifndef INTERFACE_CONTROLLER_TYPES_H
#define INTERFACE_CONTROLLER_TYPES_H

#include "shell/shell.h"
#include "cseries/cseries_wrapped.h"
#include "interface/controller_state_flags.h"
#include "interface/c_player_profile.h"
#include "memory/static_arrays_flags.h"
#include <stddef.h>

class c_content_catalogue;
struct s_player_identifier;
struct s_achievment_bit_vector;
// Physical pad buttons, in the order the button glyphs map them
// (parse_controller_button_string); NUMBER_OF_GAMEPAD_BUTTONS is the count.
enum e_gamepad_button
{
    _gamepad_analog_button_left_trigger = 0,
    _gamepad_analog_button_right_trigger,
    _gamepad_binary_button_dpad_up,
    _gamepad_binary_button_dpad_down,
    _gamepad_binary_button_dpad_left,
    _gamepad_binary_button_dpad_right,
    _gamepad_binary_button_start,
    _gamepad_binary_button_back,
    _gamepad_binary_button_left_thumb,
    _gamepad_binary_button_right_thumb,
    _gamepad_binary_button_a,
    _gamepad_binary_button_b,
    _gamepad_binary_button_x,
    _gamepad_binary_button_y,
    _gamepad_binary_button_left_bumper,
    _gamepad_binary_button_right_bumper,
    NUMBER_OF_GAMEPAD_BUTTONS
};
enum e_achievement;

// March's controller methods assert in interface\c_controller.cpp; no header
// assertion survives. This leaf sits beside c_controller.h to avoid pulling the
// record into callers which still have private controller/profile definitions.
// The record is 0xad8 bytes in TU2 (12070; TU0 0x9d0, March 0x9a0): the profile grew by 0x100 and the achievement bits by 4.
struct c_controller_interface
{
public:
    c_controller_interface();
    ~c_controller_interface();

    void set_user_index(short user_index);
    // Stores NONE; March 83653340 stored the controller index instead.
    void reset_user_index() { m_user_index = -1; }
    e_controller_index get_controller_index() const;
    short get_user_index() const { return m_user_index; }
    const s_player_identifier *get_player_identifier(s_player_identifier *identifier) const;
    const unsigned __int64 get_player_xuid() const;
    const wchar_t *get_display_name() const { return m_display_name; }
    // March 826fb7a0 returns the profile at +8.
    c_player_profile_interface *get_player_profile_interface() { return &m_player_profile; }
    c_content_catalogue *get_content_catalogue();
    long get_button_down_frames(e_gamepad_button button);
    bool storage_device_valid();
    void set_as_unsigned_in_user(bool activate);
    void sign_in_state_changed();
    bool in_use() const;
    bool is_signed_in_to_machine() const;
    bool is_signed_in_to_live() const;
    bool is_silver_or_gold_live() const;
    bool is_guest() const;
    bool is_unsigned_in_user() const { return m_state_flags.test(_temporary_bit); }
    bool is_attached() const { return m_state_flags.test(_attached_bit); }
    bool get_storage_device_selection_performed() { return m_state_flags.test(_storage_device_selection_performed_bit); }
    void set_storage_device_selection_performed(bool performed)
    {
        m_state_flags.set(_storage_device_selection_performed_bit, performed);
    }
    bool is_allowed_online_multiplayer_gaming() const;
    bool is_allowed_communications(bool *friends_only) const;
    bool is_allowed_profile_viewing(bool *friends_only) const;
    bool is_allowed_user_created_content(bool *friends_only) const;
    bool is_allowed_presence(bool *friends_only) const;
    unsigned __int64 get_hash_bits(long value);
    void update(unsigned long milliseconds);
    bool controller_has_achievement(e_achievement achievement) const;
    void controller_get_achievements(s_achievment_bit_vector *achievements) const;

protected:
    void controller_reset_achievements();
    void controller_grant_achievement(e_achievement achievement);

private:
    void update_controller_properties();
    void sign_in_controller(const s_player_identifier *identifier, bool is_temporary);
    void sign_out_controller(bool value);
    void remove_controller_from_network_session();
    void generate_random_display_name();

public:
    // March constructs this member as c_flags<e_controller_state_flags, short, 13>; user_index is signed.
    c_flags<e_controller_state_flags, short, 13> m_state_flags;
    short m_user_index;
    c_player_profile_interface m_player_profile;
    wchar_t m_display_name[16];
    unsigned __int64 m_hash_bits;
    unsigned __int64 m_hash_bits_last_game_instance;
    c_static_flags_no_init<96> m_achievements;   // TU2 (12070): 96 bits (79 achievements); TU0: 64
    class c_player_marketplace *m_marketplace;
    unsigned long m_time_controller_signed_out;
};

// The catalog identifies s_controller as the old name of this same record,
// rather than a second object. Retain it as an alias, with one storage definition.
typedef c_controller_interface s_controller;

struct s_controller_globals
{
    s_controller_globals();
    ~s_controller_globals();

    c_controller_interface controllers[4];
    long in_use_controller_game_window_indices[4];
    bool input_devices_changed;
};

extern "C" s_controller_globals g_controller_globals;

static __forceinline s_controller_globals &controller_globals() { return g_controller_globals; }

inline e_controller_index c_controller_interface::get_controller_index() const
{
    return (e_controller_index)(this - g_controller_globals.controllers);
}

typedef char controller_size_check[(sizeof(void *) != 4 || ((sizeof(c_controller_interface) == 0xad8) )) ? 1 : -1];
typedef char controller_m_user_index_offset_check[(offsetof(c_controller_interface, m_user_index) == 2) ? 1 : -1];
typedef char controller_profile_offset_check[(offsetof(c_controller_interface, m_player_profile) == 8) ? 1 : -1];
typedef char controller_user_offset_check[(sizeof(void *) != 4 || ((offsetof(c_controller_interface, m_marketplace) == 0xacc))) ? 1 : -1];
typedef char controller_m_display_name_offset_check[(sizeof(void *) != 4 || ((offsetof(c_controller_interface, m_display_name) == 0xa90))) ? 1 : -1];
typedef char controller_m_hash_bits_offset_check[(sizeof(void *) != 4 || ((offsetof(c_controller_interface, m_hash_bits) == 0xab0))) ? 1 : -1];
typedef char controller_m_hash_bits_last_game_instance_offset_check[(sizeof(void *) != 4 || ((offsetof(c_controller_interface, m_hash_bits_last_game_instance) == 0xab8))) ? 1 : -1];
typedef char controller_m_achievements_offset_check[(sizeof(void *) != 4 || ((offsetof(c_controller_interface, m_achievements) == 0xac0))) ? 1 : -1];
typedef char controller_m_time_controller_signed_out_offset_check[(sizeof(void *) != 4 || ((offsetof(c_controller_interface, m_time_controller_signed_out) == 0xad0) )) ? 1 : -1];
typedef char in_use_controller_game_window_indices_offset_check[(sizeof(void *) != 4 || ((offsetof(s_controller_globals, in_use_controller_game_window_indices) == 0x2b60) )) ? 1 : -1];

#endif // INTERFACE_CONTROLLER_TYPES_H
