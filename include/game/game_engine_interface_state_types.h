#ifndef GAME_GAME_ENGINE_INTERFACE_STATE_TYPES_H
#define GAME_GAME_ENGINE_INTERFACE_STATE_TYPES_H

#include <stddef.h>

// values of game_engine_interface_state::crosshair_state
enum e_sandbox_crosshair_state
{
    _sandbox_crosshair_default = 0,
    _sandbox_crosshair_active,
    _sandbox_crosshair_manipulation,
    _sandbox_crosshair_not_allowed,
    k_number_of_sandbox_crosshairs
};

// The HUD interface state getter owns the common
// 0x1b8-byte state. Mode-specific writers name the fields in its unused spans:
// King 0x2ea000, CTF 0x2e3ff0, Territories 0x2f0630, and Sandbox 0x271c30.
struct game_engine_interface_state
{
    // bits of game_engine_interface_state::variant_custom_flags
    enum e_variant_custom_flags
    {
        _variant_custom_a_available_bit = 0,
        _variant_custom_b_available_bit,
        _variant_custom_c_available_bit
    };

    long game_engine_type;
    wchar_t variant_name_string[32];
    bool in_sudden_death;
    bool timed_game;
    wchar_t time_left_string[20];
    bool round_starting;
    bool friendly_score_available;
    bool friendly_has_possession_marker;
    unsigned long friendly_color;
    long friendly_score;
    bool enemy_score_available;
    bool enemy_has_possession_marker;
    unsigned long enemy_color;
    long enemy_score;
    long enemy_team_or_player_index;
    bool friendly_over_enemy;
    long score_max;
    bool talking_player_available;
    wchar_t talking_player_name_string[32];
    bool arming_meter_available;
    float arming_meter_fraction;
    unsigned long arming_meter_color;
    wchar_t arming_meter_string[64];
    char spare[0x1a4 - 0x160];
    unsigned long variant_custom_flags;
    long crosshair_state;
    float budget_fraction;
    float budget_total;
    float budget_spent;
};

typedef char game_engine_interface_state_size[(sizeof(game_engine_interface_state) == 0x1b8) ? 1 : -1];
typedef char game_engine_interface_in_sudden_death_offset[(offsetof(game_engine_interface_state, in_sudden_death) == 0x44) ? 1 : -1];
typedef char game_engine_interface_friendly_has_possession_marker_offset[(offsetof(game_engine_interface_state, friendly_has_possession_marker) == 0x70) ? 1 : -1];
typedef char game_engine_interface_enemy_has_possession_marker_offset[(offsetof(game_engine_interface_state, enemy_has_possession_marker) == 0x7d) ? 1 : -1];
typedef char game_engine_interface_flag_return_offset[(offsetof(game_engine_interface_state, arming_meter_available) == 0xd6) ? 1 : -1];
typedef char game_engine_interface_flag_text_offset[(offsetof(game_engine_interface_state, arming_meter_string) == 0xe0) ? 1 : -1];
typedef char game_engine_interface_variant_custom_flags_offset[(offsetof(game_engine_interface_state, variant_custom_flags) == 0x1a4) ? 1 : -1];
typedef char game_engine_interface_crosshair_state_offset[(offsetof(game_engine_interface_state, crosshair_state) == 0x1a8) ? 1 : -1];
typedef char game_engine_interface_budget_offset[(offsetof(game_engine_interface_state, budget_fraction) == 0x1ac) ? 1 : -1];

#endif // GAME_GAME_ENGINE_INTERFACE_STATE_TYPES_H
