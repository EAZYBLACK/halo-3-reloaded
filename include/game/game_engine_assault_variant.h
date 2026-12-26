#ifndef GAME_GAME_ENGINE_ASSAULT_VARIANT_H
#define GAME_GAME_ENGINE_ASSAULT_VARIANT_H

#include "game/game_engine_base_variant.h"
#include "game/game_variant_parameter_types.h"

enum e_assault_game_type_settings
{
    _game_type_multi = 0,
    _game_type_single,
    _game_type_neutral,
    k_number_of_assault_game_type_settings
};
enum e_assault_respawn_settings
{
    _assault_respawn_disabled = 0,
    _assault_respawn_on_friendly_detonation,
    _assault_respawn_on_enemy_detonation,
    _assault_respawn_on_any_detonation,
    k_number_of_assault_respawn_settings
};
enum e_assault_enemy_bomb_waypoint_settings
{
    _assault_enemy_bomb_waypoint_never = 0,
    _assault_enemy_bomb_waypoint_when_not_carried_by_enemy,
    _assault_enemy_bomb_waypoint_when_armed,
    _assault_enemy_bomb_waypoint_always,
    k_number_of_assault_enemy_bomb_waypoint_settings
};
struct s_game_engine_assault_variant_definition;

class c_game_engine_assault_variant : public c_game_engine_base_variant
{
protected:
    virtual long get_game_engine_name_string_id() const;
    virtual long get_game_engine_default_description_string_id() const;
public:
    // bits of c_game_engine_assault_variant::m_assault_flags
    enum e_assault_variant_flags
    {
        _assault_reset_bomb_on_disarm = 0
    };

    void set(const c_game_engine_assault_variant *variant);
    void set(const s_game_engine_assault_variant_definition *variant_definition);
    virtual void initialize();
    virtual void validate();
    virtual void encode(c_bitstream *packet) const;
    virtual void decode(c_bitstream *packet);
    virtual bool can_be_cast_to(e_game_engine_type engine_type, const void **variant) const;
    virtual long get_score_to_win_round() const;

    __forceinline void set_game_type(long value)
    {
        if (value >= 0 && value < k_number_of_assault_game_type_settings)
            m_game_type = (e_assault_game_type_settings)value;
        else
            m_game_type = _game_type_multi;
    }
    __forceinline void set_respawn(long value) { if (value >= 0 && value < k_number_of_assault_respawn_settings) m_respawn = (e_assault_respawn_settings)value; else m_respawn = _assault_respawn_disabled; }
    __forceinline void set_enemy_bomb_waypoint(long value)
    {
        if ((unsigned long)value > _assault_enemy_bomb_waypoint_always)
            value = _assault_enemy_bomb_waypoint_when_not_carried_by_enemy;
        m_enemy_bomb_waypoint = (e_assault_enemy_bomb_waypoint_settings)value;
    }
    __forceinline void set_reset_bomb_on_disarm(bool value) { m_assault_flags.set(_game_variant_base_miscellaneous_teams, value); }
    __forceinline short get_score_to_win() const { return m_score_to_win; }
    __forceinline void set_score_to_win(short value) { if (value < 0 || value > 50) value = 3; m_score_to_win = value; }
    __forceinline void set_sudden_death_time(short value) { if (value >= -1 && value <= 300) m_sudden_death_time = value; else m_sudden_death_time = 0; }
    __forceinline void set_bomb_arming_time(short value) { if (value >= 0 && value <= 30) m_bomb_arming_time = value; else m_bomb_arming_time = 5; }
    __forceinline void set_bomb_disarming_time(short value) { if (value >= 0 && value <= 30) m_bomb_disarming_time = value; else m_bomb_disarming_time = 5; }
    __forceinline void set_bomb_fuse_time(short value) { if (value >= 0 && value <= 30) m_bomb_fuse_time = value; else m_bomb_fuse_time = 5; }
    __forceinline void set_bomb_reset_time(short value) { if (value < 0 || value > 60) value = 30; m_bomb_reset_time = value; }

    __forceinline const c_player_traits *get_carrier_traits() const { return &m_carrier_player_traits; }
    __forceinline void set_carrier_traits(const c_player_traits *traits, bool force)
    {
        m_carrier_player_traits.set(traits, force);
    }

    __forceinline const c_player_traits *get_arming_traits() const { return &m_arming_player_traits; }
    __forceinline void set_arming_traits(const c_player_traits *traits, bool force)
    {
        m_arming_player_traits.set(traits, force);
    }

private:
#ifdef HALO3_64BIT
    char m_base_padding[4];
#else
    char m_base_padding[0x1b0 - sizeof(c_game_engine_base_variant)];
#endif
public:
    c_flags_no_init<long, short, 1> m_assault_flags;
    c_enum<e_assault_respawn_settings, short, 0, 4> m_respawn;
    c_enum<e_assault_game_type_settings, short, 0, 4> m_game_type;
    c_enum<e_assault_enemy_bomb_waypoint_settings, short, 0, 4> m_enemy_bomb_waypoint;
    short m_score_to_win;
    short m_sudden_death_time;
    short m_bomb_reset_time;
    short m_bomb_arming_time;
    short m_bomb_disarming_time;
    short m_bomb_fuse_time;
    c_player_traits m_carrier_player_traits;
    c_player_traits m_arming_player_traits;
};

#endif
