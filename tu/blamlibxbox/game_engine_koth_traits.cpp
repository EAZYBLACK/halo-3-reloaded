// blamlibxbox/game_engine_koth_traits.obj: from the records 0x2696b8 0x2698a8 0x269e90 0x26a2d8 0x26a3a0 0x26a598
// @flags /TP /O2 /Oc
#include "cseries/cseries_wrapped.h"
#include "memory/bitstream.h"
#include "game/player_traits.h"
#include "game/game_engine_group.h"
// @address 0x27aad0 game_engine_infection_variant_set
// @address 0x27acc0 game_engine_infection_variant_set_from_definition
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

extern "C" void game_engine_infection_variant_set(s_infection_variant_storage *target, const s_infection_variant_storage *source)
{
    ((c_game_engine_base_variant *)target)->set((const c_game_engine_base_variant *)source);
    target->base.m_miscellaneous_options.m_flags.set(c_game_engine_miscellaneous_options::_game_engine_miscellaneous_option_teams_enabled, false);
    if (source->flags & 1)
        target->flags |= 1;
    else
        target->flags &= ~1;
    int safe_havens = source->safe_havens;
    if ((unsigned int)safe_havens <= 2)
        target->safe_havens = safe_havens;
    else
        target->safe_havens = 0;
    int next_zombie = source->next_zombie;
    if ((unsigned int)next_zombie <= 3)
        target->next_zombie = next_zombie;
    else
        target->next_zombie = 0;
    int initial_zombie_count = source->initial_zombie_count;
    if ((unsigned int)initial_zombie_count > 16)
        initial_zombie_count = 2;
    target->initial_zombie_count = initial_zombie_count;
    short score = source->safe_haven_movement_time;
    if (score < 0 || score > 120)
        score = 30;
    target->safe_haven_movement_time = score;
    signed char zombie_kill_points = source->points[0];
    if (zombie_kill_points < -10 || zombie_kill_points > 10)
        zombie_kill_points = 1;
    target->points[0] = zombie_kill_points;
    if (source->points[1] >= -10 && source->points[1] <= 10)
        target->points[1] = source->points[1];
    else
        target->points[1] = 0;
    if (source->points[2] >= -10 && source->points[2] <= 10)
        target->points[2] = source->points[2];
    else
        target->points[2] = 0;
    if (source->points[3] >= -10 && source->points[3] <= 10)
        target->points[3] = source->points[3];
    else
        target->points[3] = -1;
    if (source->points[4] >= -10 && source->points[4] <= 10)
        target->points[4] = source->points[4];
    else
        target->points[4] = -1;
    if (source->points[5] >= -10 && source->points[5] <= 10)
        target->points[5] = source->points[5];
    else
        target->points[5] = 0;
    target->traits[0].set(&source->traits[0], true);
    target->traits[1].set(&source->traits[1], true);
    target->traits[2].set(&source->traits[2], true);
    target->traits[3].set(&source->traits[3], true);
}

void game_engine_infection_variant_set_from_definition(s_infection_variant_storage *target, const s_game_engine_infection_variant_definition *source)
{
    game_engine_base_variant_set(&target->base, &source->base, _game_engine_infection);
    target->base.m_miscellaneous_options.m_flags.set(c_game_engine_miscellaneous_options::_game_engine_miscellaneous_option_teams_enabled, false);
    if (source->flags & 1)
        target->flags |= 1;
    else
        target->flags &= ~1;
    int safe_havens = source->safe_havens_settings;
    if (safe_havens >= 0 && safe_havens <= 2)
        target->safe_havens = safe_havens;
    else
        target->safe_havens = 0;
    int next_zombie = source->next_zombie_settings;
    if (next_zombie >= 0 && next_zombie <= 3)
        target->next_zombie = next_zombie;
    else
        target->next_zombie = 0;
    int initial_zombie_count = source->initial_zombie_count;
    if (initial_zombie_count >= 0 && initial_zombie_count <= 16)
        target->initial_zombie_count = initial_zombie_count;
    else
        target->initial_zombie_count = 2;
    short time = source->safe_haven_movement_time;
    if (time < 0 || time > 120)
        time = 30;
    target->safe_haven_movement_time = time;
    signed char value = source->points[0];
    if (value < -10 || value > 10)
        value = 1;
    target->points[0] = value;
    if (source->points[1] >= -10 && source->points[1] <= 10)
        target->points[1] = source->points[1];
    else
        target->points[1] = 0;
    if (source->points[2] >= -10 && source->points[2] <= 10)
        target->points[2] = source->points[2];
    else
        target->points[2] = 0;
    if (source->points[3] >= -10 && source->points[3] <= 10)
        target->points[3] = source->points[3];
    else
        target->points[3] = -1;
    if (source->points[4] >= -10 && source->points[4] <= 10)
        target->points[4] = source->points[4];
    else
        target->points[4] = -1;
    if (source->points[5] >= -10 && source->points[5] <= 10)
        target->points[5] = source->points[5];
    else
        target->points[5] = 0;
    target->traits[0].set(game_engine_settings_player_traits_get_by_name(source->traits[0]), true);
    target->traits[1].set(game_engine_settings_player_traits_get_by_name(source->traits[1]), true);
    target->traits[2].set(game_engine_settings_player_traits_get_by_name(source->traits[2]), true);
    target->traits[3].set(game_engine_settings_player_traits_get_by_name(source->traits[3]), true);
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
    switch (g_king_variant->m_moving_hill) {
    case 1: seconds = 10; break;
    case 2: seconds = 15; break;
    case 3: seconds = 30; break;
    case 4: seconds = 60; break;
    case 5: seconds = 120; break;
    case 6: seconds = 180; break;
    case 7: seconds = 240; break;
    case 8: seconds = 300; break;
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
    if (moving_hill <= 8)
        m_moving_hill = (signed char)moving_hill;
    else
        m_moving_hill = 3;
    unsigned long moving_hill_order = packet->read_integer("king-moving-hill-order", 2);
    if (moving_hill_order <= 1)
        m_moving_hill_order = (signed char)moving_hill_order;
    else
        m_moving_hill_order = 1;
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
    m_moving_hill = 3;
    m_moving_hill_order = 1;
    m_inside_hill_points = 1;
    m_outside_hill_points = 0;
    m_uncontested_hill_bonus = 0;
    m_kill_points = 0;
    m_inside_hill_traits.clear();
}

