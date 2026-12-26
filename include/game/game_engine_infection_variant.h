#ifndef GAME_GAME_ENGINE_INFECTION_VARIANT_H
#define GAME_GAME_ENGINE_INFECTION_VARIANT_H

#include "game/game_engine_base_variant.h"
#include "game/game_engine_variant_definitions.h"

enum e_infection_variant_flags
{
    _respawn_on_haven_move_bit = 0,
    k_number_of_infection_variant_flags
};

class c_infection_variant_flags
{
public:
    __forceinline void clear() { m_storage = 0; }
    __forceinline void set(e_infection_variant_flags bit, bool enabled)
    {
        if (enabled)
            m_storage |= 1 << bit;
        else
            m_storage &= ~(1 << bit);
    }
private:
    unsigned char m_storage;
};

struct s_game_engine_infection_variant_definition;

class c_game_engine_infection_variant : public c_game_engine_base_variant
{
protected:
    virtual long get_game_engine_name_string_id() const;
    virtual long get_game_engine_default_description_string_id() const;
public:
    // values of c_game_engine_infection_variant::m_initial_zombie_count
    enum e_infection_initial_zombie_count_settings
    {
        _infection_initial_zombie_count_25_percent = 0,
        _infection_initial_zombie_count_50_percent,
        _infection_initial_zombie_count_1,
        _infection_initial_zombie_count_2,
        _infection_initial_zombie_count_3,
        _infection_initial_zombie_count_4,
        _infection_initial_zombie_count_5,
        _infection_initial_zombie_count_6,
        _infection_initial_zombie_count_7,
        _infection_initial_zombie_count_8,
        _infection_initial_zombie_count_9,
        _infection_initial_zombie_count_10,
        _infection_initial_zombie_count_11,
        _infection_initial_zombie_count_12,
        _infection_initial_zombie_count_13,
        _infection_initial_zombie_count_14,
        _infection_initial_zombie_count_15,
        k_number_of_infection_initial_zombie_count_settings
    };

    // values of c_game_engine_infection_variant::m_next_zombie
    enum e_infection_next_zombie_settings
    {
        _infection_next_zombie_winner = 0,
        _infection_next_zombie_chump,
        _infection_next_zombie_unchanged,
        _infection_next_zombie_random,
        k_number_of_infection_next_zombie_settings
    };

    // values of c_game_engine_infection_variant::m_safe_havens
    enum e_infection_safe_havens_settings
    {
        _infection_safe_havens_off = 0,
        _infection_safe_havens_sequential,
        _infection_safe_havens_random,
        k_number_of_infection_safe_havens_settings
    };

    virtual void initialize();
    virtual void validate();
    virtual void encode(c_bitstream *packet) const;
    virtual void decode(c_bitstream *packet);
    virtual bool can_be_cast_to(e_game_engine_type engine_type, const void **variant) const;
    void set(const c_game_engine_infection_variant *variant);
    void set(const s_game_engine_infection_variant_definition *definition);

    // Padding between the base variant fields and the infection fields.
    char m_base_padding[4];
    union { signed char m_flags; unsigned char m_flags_byte; c_infection_variant_flags m_infection_flags; };
    signed char m_safe_havens;
    signed char m_next_zombie;
    signed char m_initial_zombie_count;
    short m_safe_haven_movement_time;
    signed char m_zombie_kill_points;
    signed char m_infection_points;
    signed char m_safe_haven_arrival_points;
    signed char m_suicide_points;
    signed char m_betrayal_points;
    signed char m_last_man_bonus_points;
    c_player_traits m_zombie_traits;
    c_player_traits m_first_zombie_traits;
    c_player_traits m_safe_haven_defender_traits;
    c_player_traits m_last_human_traits;
};
typedef char infection_variant_flags_offset[(sizeof(void *) != 4 || offsetof(c_game_engine_infection_variant, m_flags) == 0x1b0) ? 1 : -1];
typedef char infection_variant_traits_offset[(sizeof(void *) != 4 || offsetof(c_game_engine_infection_variant, m_zombie_traits) == 0x1bc) ? 1 : -1];
typedef char infection_variant_size[(sizeof(void *) != 4 || sizeof(c_game_engine_infection_variant) == 0x22c) ? 1 : -1];

#endif
