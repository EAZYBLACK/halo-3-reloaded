#ifndef GAME_GAME_ENGINE_CTF_VARIANT_H
#define GAME_GAME_ENGINE_CTF_VARIANT_H

#include "game/game_engine_base_variant.h"
#include "game/game_engine_variant_definitions.h"

enum e_ctf_home_flag_waypoint_settings
{
    _home_flag_waypoint_never,
    _home_flag_waypoint_when_not_carried_by_enemy,
    _home_flag_waypoint_away_from_home,
    _home_flag_waypoint_always,
    k_number_of_ctf_home_flag_waypoint_settings
};
enum e_ctf_game_type_settings
{
    _game_type_multi_flag,
    _game_type_single_flag,
    _game_type_neutral_flag,
    k_number_of_ctf_game_type_settings
};
enum e_ctf_respawn_settings
{
    _respawn_normal,
    _respawn_on_friendly_capture,
    _respawn_on_enemy_capture,
    _respawn_on_any_capture,
    k_number_of_ctf_respawn_settings
};
enum e_ctf_variant_flags { _flag_at_home_to_score_bit = 0, k_number_of_ctf_variant_flags = 1 };

class c_game_engine_ctf_variant : public c_game_engine_base_variant
{
protected:
    virtual long get_game_engine_name_string_id() const;
    virtual long get_game_engine_default_description_string_id() const;
public:
    virtual void initialize();
    virtual void validate();
    virtual void encode(c_bitstream *packet) const;
    virtual void decode(c_bitstream *packet);
    virtual bool can_be_cast_to(e_game_engine_type engine_type, const void **variant) const;
    virtual long get_score_to_win_round() const;
    virtual void custom_team_score_stats(long team_index, long old_score, long new_score) const;
    void set(const struct s_game_engine_ctf_variant_definition *definition);
public:
    __forceinline const c_player_traits *get_carrier_traits() const { return &m_carrier_player_traits; }

#ifdef HALO3_64BIT
    char m_base_padding[4];
#else
    char m_base_padding[0x1b0 - sizeof(c_game_engine_base_variant)];
#endif
    c_flags_no_init<e_ctf_variant_flags, signed char, k_number_of_ctf_variant_flags> m_flags;
    c_enum<e_ctf_home_flag_waypoint_settings, signed char, 0, 301> m_home_flag_waypoint;
    c_enum<e_ctf_game_type_settings, signed char, 0, 301> m_game_type;
    c_enum<e_ctf_respawn_settings, signed char, 0, 301> m_respawn;
    unsigned short m_touch_return_time;
    unsigned short m_sudden_death_time;
    short m_score_to_win;
    short m_flag_reset_time;
    c_player_traits m_carrier_player_traits;
};

struct s_game_engine_ctf_variant_definition
{
    s_game_engine_base_variant_definition base;
    unsigned long flags;
    short home_flag_waypoint;
    short game_type;
    short respawn;
    short touch_return_time;
    short sudden_death_time;
    short score_to_win;
    short flag_reset_time;
    short pad;
    long carrier_player_traits;
};

typedef char ctf_variant_definition_size[(sizeof(long) != 4 || sizeof(s_game_engine_ctf_variant_definition) == 0x50) ? 1 : -1];

#endif
