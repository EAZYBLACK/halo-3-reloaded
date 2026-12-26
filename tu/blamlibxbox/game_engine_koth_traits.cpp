// blamlibxbox/game_engine_koth_traits.obj: from the records 0x2696b8 0x2698a8 0x269e90 0x26a2d8 0x26a3a0 0x26a598
// @flags /TP /O2 /Oc
#include "cseries/cseries_wrapped.h"
#include "memory/bitstream.h"
#include "game/player_traits.h"
#include "game/game_engine_group.h"
// @address 0x277ea0 ?set@c_player_traits@@QAAXPBV1@_N@Z
// @address 0x277f98 ?set@c_player_traits@@QAAXPBUs_game_engine_player_traits@@_N@Z
// @address 0x2d1a88 ?game_engine_settings_player_traits_get_by_name@@YAPBUs_game_engine_player_traits@@J@Z
// @address 0x27b6f0 ?encode@c_game_engine_king_variant@@UBAXPAVc_bitstream@@@Z
// @address 0x27b7b8 ?decode@c_game_engine_king_variant@@UAAXPAVc_bitstream@@@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
// @address 0x276498 ?decode@c_game_engine_base_variant@@UAAXPAVc_bitstream@@@Z
// @address 0x2782f8 ?decode@c_player_traits@@QAAXPAVc_bitstream@@@Z
// @address 0x27b9b0 game_engine_king_variant_get_hill_move_in_seconds
// @address 0x27b2a8 ?initialize@c_game_engine_king_variant@@UAAXXZ
// @address 0x276190 ?initialize@c_game_engine_base_variant@@UAAXXZ
// @address 0x276278 ?encode@c_game_engine_base_variant@@UBAXPAVc_bitstream@@@Z
// @address 0x278240 ?encode@c_player_traits@@QBAXPAVc_bitstream@@@Z

#include "game/game_engine_king_variant.h"
#include "game/game_engine_king_traits_internals.h"

#include "game/game_engine_king_settings_types.h"
#include "cseries/cseries.h"

// @address 0x27aad0 ?set@c_game_engine_infection_variant@@QAAXPBV1@@Z
void c_game_engine_infection_variant::set(const c_game_engine_infection_variant *variant)
{
    c_game_engine_base_variant::set(variant);
    m_miscellaneous_options.m_flags.set(c_game_engine_miscellaneous_options::_teams_enabled_bit, false);
    if (variant->m_flags & FLAG(_respawn_on_haven_move_bit))
        m_flags |= FLAG(_respawn_on_haven_move_bit);
    else
        m_flags &= ~FLAG(_respawn_on_haven_move_bit);
    int safe_havens = variant->m_safe_havens;
    if ((unsigned int)safe_havens <= _infection_safe_havens_random)
        m_safe_havens = safe_havens;
    else
        m_safe_havens = _infection_safe_havens_off;
    int next_zombie = variant->m_next_zombie;
    if ((unsigned int)next_zombie <= _infection_next_zombie_random)
        m_next_zombie = next_zombie;
    else
        m_next_zombie = _infection_next_zombie_winner;
    int initial_zombie_count = variant->m_initial_zombie_count;
    if ((unsigned int)initial_zombie_count > _infection_initial_zombie_count_15)
        initial_zombie_count = _infection_initial_zombie_count_1;
    m_initial_zombie_count = initial_zombie_count;
    short score = variant->m_safe_haven_movement_time;
    if (score < 0 || score > 120)
        score = 30;
    m_safe_haven_movement_time = score;
    signed char zombie_kill_points = variant->m_zombie_kill_points;
    if (zombie_kill_points < -10 || zombie_kill_points > 10)
        zombie_kill_points = 1;
    m_zombie_kill_points = zombie_kill_points;
    if (variant->m_infection_points >= -10 && variant->m_infection_points <= 10)
        m_infection_points = variant->m_infection_points;
    else
        m_infection_points = 0;
    if (variant->m_safe_haven_arrival_points >= -10 && variant->m_safe_haven_arrival_points <= 10)
        m_safe_haven_arrival_points = variant->m_safe_haven_arrival_points;
    else
        m_safe_haven_arrival_points = 0;
    if (variant->m_suicide_points >= -10 && variant->m_suicide_points <= 10)
        m_suicide_points = variant->m_suicide_points;
    else
        m_suicide_points = -1;
    if (variant->m_betrayal_points >= -10 && variant->m_betrayal_points <= 10)
        m_betrayal_points = variant->m_betrayal_points;
    else
        m_betrayal_points = -1;
    if (variant->m_last_man_bonus_points >= -10 && variant->m_last_man_bonus_points <= 10)
        m_last_man_bonus_points = variant->m_last_man_bonus_points;
    else
        m_last_man_bonus_points = 0;
    m_zombie_traits.set(&variant->m_zombie_traits, true);
    m_first_zombie_traits.set(&variant->m_first_zombie_traits, true);
    m_safe_haven_defender_traits.set(&variant->m_safe_haven_defender_traits, true);
    m_last_human_traits.set(&variant->m_last_human_traits, true);
}

// @address 0x27acc0 ?set@c_game_engine_infection_variant@@QAAXPBUs_game_engine_infection_variant_definition@@@Z
void c_game_engine_infection_variant::set(const s_game_engine_infection_variant_definition *definition)
{
    game_engine_base_variant_set(this, &definition->base, _game_engine_type_infection);
    m_miscellaneous_options.m_flags.set(c_game_engine_miscellaneous_options::_teams_enabled_bit, false);
    if (definition->flags & FLAG(_respawn_on_haven_move_bit))
        m_flags |= FLAG(_respawn_on_haven_move_bit);
    else
        m_flags &= ~FLAG(_respawn_on_haven_move_bit);
    int safe_havens = definition->safe_havens_settings;
    if (safe_havens >= 0 && safe_havens <= _infection_safe_havens_random)
        m_safe_havens = safe_havens;
    else
        m_safe_havens = _infection_safe_havens_off;
    int next_zombie = definition->next_zombie_settings;
    if (next_zombie >= 0 && next_zombie <= _infection_next_zombie_random)
        m_next_zombie = next_zombie;
    else
        m_next_zombie = _infection_next_zombie_winner;
    int initial_zombie_count = definition->initial_zombie_count;
    if (initial_zombie_count >= 0 && initial_zombie_count <= _infection_initial_zombie_count_15)
        m_initial_zombie_count = initial_zombie_count;
    else
        m_initial_zombie_count = _infection_initial_zombie_count_1;
    short time = definition->safe_haven_movement_time;
    if (time < 0 || time > 120)
        time = 30;
    m_safe_haven_movement_time = time;
    signed char value = definition->zombie_kill_points;
    if (value < -10 || value > 10)
        value = 1;
    m_zombie_kill_points = value;
    if (definition->infection_points >= -10 && definition->infection_points <= 10)
        m_infection_points = definition->infection_points;
    else
        m_infection_points = 0;
    if (definition->safe_haven_arrival_points >= -10 && definition->safe_haven_arrival_points <= 10)
        m_safe_haven_arrival_points = definition->safe_haven_arrival_points;
    else
        m_safe_haven_arrival_points = 0;
    if (definition->suicide_points >= -10 && definition->suicide_points <= 10)
        m_suicide_points = definition->suicide_points;
    else
        m_suicide_points = -1;
    if (definition->betrayal_points >= -10 && definition->betrayal_points <= 10)
        m_betrayal_points = definition->betrayal_points;
    else
        m_betrayal_points = -1;
    if (definition->last_man_bonus_points >= -10 && definition->last_man_bonus_points <= 10)
        m_last_man_bonus_points = definition->last_man_bonus_points;
    else
        m_last_man_bonus_points = 0;
    m_zombie_traits.set(game_engine_settings_player_traits_get_by_name(definition->zombie_traits), true);
    m_first_zombie_traits.set(game_engine_settings_player_traits_get_by_name(definition->first_zombie_traits), true);
    m_safe_haven_defender_traits.set(game_engine_settings_player_traits_get_by_name(definition->safe_haven_defender_traits), true);
    m_last_human_traits.set(game_engine_settings_player_traits_get_by_name(definition->last_human_traits), true);
}

void c_game_engine_king_variant::encode(c_bitstream *packet) const
{
    c_game_engine_base_variant::encode(packet);
    packet->write_bool("king-opaque-hill", m_flags.test(_king_opaque_hill));
    packet->write_integer("king-score-to-win", m_score_to_win, 10);
    packet->write_integer("king-moving-hill", m_moving_hill, 4);
    packet->write_integer("king-moving-hill-order", m_moving_hill_order, 2);
    packet->write_integer("king_inside_hill_points", (unsigned char)m_inside_hill_points & 31, 5);
    packet->write_integer("king_outside_hill_points", (unsigned char)m_outside_hill_points & 31, 5);
    packet->write_integer("king_uncontested_hill_bonus", (unsigned char)m_uncontested_hill_bonus & 31, 5);
    packet->write_integer("king_kill_points", (unsigned char)m_kill_points & 31, 5);
    m_inside_hill_traits.encode(packet);
}


extern "C" int game_engine_king_variant_get_hill_move_in_seconds(void)
{
    short seconds;
    switch (king_variant->m_moving_hill) {
    case c_game_engine_king_variant::_koth_moving_hill_10_seconds: seconds = 10; break;
    case c_game_engine_king_variant::_koth_moving_hill_15_seconds: seconds = 15; break;
    case c_game_engine_king_variant::_koth_moving_hill_30_seconds: seconds = 30; break;
    case c_game_engine_king_variant::_koth_moving_hill_1_minute: seconds = 60; break;
    case c_game_engine_king_variant::_koth_moving_hill_2_minute: seconds = 120; break;
    case c_game_engine_king_variant::_koth_moving_hill_3_minute: seconds = 180; break;
    case c_game_engine_king_variant::_koth_moving_hill_4_minute: seconds = 240; break;
    case c_game_engine_king_variant::_koth_moving_hill_5_minute: seconds = 300; break;
    default: seconds = 0; break;
    }
    return seconds;
}

void c_game_engine_king_variant::decode(c_bitstream *packet)
{
    initialize();
    c_game_engine_base_variant::decode(packet);
    m_flags.set(_king_opaque_hill, packet->read_bool("king-opaque-hill"));
    unsigned short score = (unsigned short)packet->read_integer("king-score-to-win", 10);
    if ((short)score < 0 || (short)score > 1000)
        score = 100;
    m_score_to_win = score;
    unsigned long moving_hill = packet->read_integer("king-moving-hill", 4);
    if (moving_hill <= _koth_moving_hill_5_minute)
        m_moving_hill = (signed char)moving_hill;
    else
        m_moving_hill = _koth_moving_hill_30_seconds;
    unsigned long moving_hill_order = packet->read_integer("king-moving-hill-order", 2);
    if (moving_hill_order <= _koth_moving_hill_order_sequential)
        m_moving_hill_order = (signed char)moving_hill_order;
    else
        m_moving_hill_order = _koth_moving_hill_order_sequential;
    unsigned long value = packet->read_integer("king_inside_hill_points", 5);
    if (value & 16)
        value |= -32;
    short points2 = (signed char)value;
    if (points2 >= -10 && points2 <= 10)
        m_inside_hill_points = points2;
    else
        m_inside_hill_points = 1;
    value = packet->read_integer("king_outside_hill_points", 5);
    if (value & 16)
        value |= -32;
    short points3 = (signed char)value;
    if (points3 >= -10 && points3 <= 10)
        m_outside_hill_points = points3;
    else
        m_outside_hill_points = 0;
    value = packet->read_integer("king_uncontested_hill_bonus", 5);
    if (value & 16)
        value |= -32;
    short points4 = (signed char)value;
    if (points4 >= -10 && points4 <= 10)
        m_uncontested_hill_bonus = points4;
    else
        m_uncontested_hill_bonus = 0;
    value = packet->read_integer("king_kill_points", 5);
    if (value & 16)
        value |= -32;
    short points5 = (signed char)value;
    if (points5 >= -10 && points5 <= 10)
        m_kill_points = points5;
    else
        m_kill_points = 0;
    m_inside_hill_traits.decode(packet);
}

void c_game_engine_king_variant::initialize()
{
    c_game_engine_base_variant::initialize();
    m_flags.clear();
    m_flags.set(_king_opaque_hill, false);
    m_score_to_win = 100;
    m_moving_hill = _koth_moving_hill_30_seconds;
    m_moving_hill_order = _koth_moving_hill_order_sequential;
    m_inside_hill_points = 1;
    m_outside_hill_points = 0;
    m_uncontested_hill_bonus = 0;
    m_kill_points = 0;
    m_inside_hill_traits.clear();
}

