// blamlibxbox/game_engine_assault_traits.obj: from the records 0x26bdf8 0x26c4c8 0x26c678 0x26c6d0 0x26c8b0 0x26ca60 0x26cb50
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "cseries/cseries.h"
#include "cseries/cseries_wrapped.h"
#include "game/player_traits.h"
#include <string.h>
#include "game/game_engine_group.h"
#include "memory/bitstream.h"
#include "game/game_engine_base_variant.h"
#include "game/game_engine_player_traits.h"
#include "game/game_engine_variant_definitions.h"
#include "game/game_engine_assault_variant.h"
#include "game/game_engine_juggernaut_variant.h"
#include "game/game_engine_traits.h"
#include "game/game_variant_parameter_types.h"
// @address 0x277f98 ?set@c_player_traits@@QAAXPBUs_game_engine_player_traits@@_N@Z
// @address 0x2d1a88 ?game_engine_settings_player_traits_get_by_name@@YAPBUs_game_engine_player_traits@@J@Z
// @address 0x27da90 ?validate@c_game_engine_assault_variant@@UAAXXZ
// @address 0x27dcc8 ?set@c_game_engine_assault_variant@@QAAXPBV1@@Z
// @address 0x27de78 ?encode@c_game_engine_assault_variant@@UBAXPAVc_bitstream@@@Z
// @address 0x277ea0 ?set@c_player_traits@@QAAXPBV1@_N@Z

struct s_game_engine_juggernaut_variant_definition
{
    s_game_engine_base_variant_definition base;
    unsigned long flags;
    short initial_juggernaut;
    short next_juggernaut;
    short zone_movement;
    short zone_order;
    short score_to_win_round;
    signed char kill_points;
    signed char juggernaut_kill_points;
    signed char kill_as_juggernaut_points;
    signed char destination_arrival_points;
    signed char suicide_points;
    signed char betrayal_points;
    unsigned char juggernaut_delay;
    long juggernaut_traits;
};

struct s_game_engine_assault_variant_definition
{
    s_game_engine_base_variant_definition base;
    unsigned long flags;
    short respawn_type;
    short game_type;
    short enemy_bomb_waypoint;
    short sudden_death_time;
    short score_to_win;
    short bomb_reset_time;
    short bomb_arming_time;
    short bomb_disarming_time;
    short bomb_fuse_time;
    long carrier_player_traits;
    long arming_player_traits;
};

static __forceinline void assault_traits_enable_teams(unsigned char *flags)
{
    *flags |= FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit);
}

static __forceinline void assault_traits_initialize_shield_vitality(c_player_trait_shield_vitality *traits)
{
    traits->m_damage_resistance_percentage_setting = _damage_resistance_unchanged;
    traits->m_shield_recharge_rate_percentage_setting = _shield_recharge_rate_unchanged;
    traits->m_vampirism_percentage_setting = _vampirism_unchanged;
    traits->m_headshot_immunity_setting = _headshot_immunity_unchanged;
    traits->m_shield_multiplier_setting = _shield_multiplier_unchanged;
    memset(traits->m_padding, 0, sizeof(traits->m_padding));
}

static __forceinline void assault_traits_initialize_weapon(c_player_trait_weapons *traits)
{
    traits->m_damage_modifier_percentage_setting = _damage_modifier_unchanged;
    traits->m_initial_primary_weapon_absolute_index = -2;
    traits->m_initial_secondary_weapon_absolute_index = -2;
    traits->m_initial_grenade_count_setting = _grenade_count_unchanged;
    traits->m_recharging_grenades_setting = _recharging_grenades_unchanged;
    traits->m_infinite_ammo_setting = _infinite_ammo_unchanged;
    traits->m_weapon_pickup_setting = _weapon_pickup_unchanged;
}

static __forceinline void assault_traits_initialize_movement(c_player_trait_movement *traits)
{
    traits->m_speed_setting = _player_speed_unchanged;
    traits->m_gravity_setting = _player_gravity_unchanged;
    traits->m_vehicle_usage_setting = _vehicle_use_unchanged;
    traits->m_padding = 0;
}

static __forceinline void assault_traits_initialize_appearance(c_player_trait_appearance *traits)
{
    traits->m_active_camo_setting = _active_camo_unchanged;
    traits->m_waypoint_setting = _waypoint_unchanged;
    traits->m_aura_setting = _aura_unchanged;
    traits->m_forced_change_color_setting = _forced_change_color_unchanged;
}

static __forceinline void assault_traits_initialize_sensor(c_player_trait_sensors *traits)
{
    traits->m_motion_tracker_setting = _motion_tracker_unchanged;
    traits->m_motion_tracker_range_setting = _motion_tracker_range_unchanged;
}

static __forceinline void assault_traits_initialize_player_traits(c_player_traits *traits)
{
    assault_traits_initialize_shield_vitality(&traits->m_shield_vitality);
    assault_traits_initialize_weapon(&traits->m_weapons);
    assault_traits_initialize_movement(&traits->m_movement);
    assault_traits_initialize_appearance(&traits->m_appearance);
    assault_traits_initialize_sensor(&traits->m_sensors);
}

// @address 0x27d8e0 ?initialize@c_game_engine_assault_variant@@UAAXXZ
void c_game_engine_assault_variant::initialize()
{
    c_game_engine_base_variant::initialize();
    assault_traits_enable_teams(&m_miscellaneous_options.m_flags.m_storage);
    m_assault_flags.clear();
    m_assault_flags.set(_game_variant_base_miscellaneous_teams, false);
    m_game_type = _game_type_multi;
    m_respawn = _assault_respawn_disabled;
    m_enemy_bomb_waypoint = _assault_enemy_bomb_waypoint_when_not_carried_by_enemy;
    m_score_to_win = 3;
    m_sudden_death_time = 0;
    m_bomb_arming_time = 5;
    m_bomb_disarming_time = 5;
    m_bomb_fuse_time = 5;
    m_bomb_reset_time = 30;
    assault_traits_initialize_player_traits(&m_carrier_player_traits);
    assault_traits_initialize_player_traits(&m_arming_player_traits);
}

// @address 0x27da90 ?validate@c_game_engine_assault_variant@@UAAXXZ
void c_game_engine_assault_variant::validate()
{
    c_game_engine_assault_variant local;
    local.set(this);
    set(&local);
}

// @address 0x27dcc8 ?set@c_game_engine_assault_variant@@QAAXPBV1@@Z
void c_game_engine_assault_variant::set(const c_game_engine_assault_variant *variant)
{
    c_game_engine_base_variant::set(variant);
    m_miscellaneous_options.m_flags.m_storage |= FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit);
    set_game_type(variant->m_game_type);
    set_respawn(variant->m_respawn);
    set_enemy_bomb_waypoint(variant->m_enemy_bomb_waypoint);
    set_reset_bomb_on_disarm(variant->m_assault_flags.test(_game_variant_base_miscellaneous_teams));
    set_score_to_win(variant->m_score_to_win);
    set_sudden_death_time(variant->m_sudden_death_time);
    set_bomb_arming_time(variant->m_bomb_arming_time);
    set_bomb_disarming_time(variant->m_bomb_disarming_time);
    set_bomb_fuse_time(variant->m_bomb_fuse_time);
    set_bomb_reset_time(variant->m_bomb_reset_time);
    set_carrier_traits(variant->get_carrier_traits(), true);
    set_arming_traits(variant->get_arming_traits(), true);
}

// @address 0x27de78 ?encode@c_game_engine_assault_variant@@UBAXPAVc_bitstream@@@Z
void c_game_engine_assault_variant::encode(c_bitstream *packet) const
{
    c_game_engine_base_variant::encode(packet);
    packet->write_bool("assault-reset-bomb-on-disarm", m_assault_flags.test(_game_variant_base_miscellaneous_teams));
    packet->write_integer("assault-game-type", m_game_type, 2);
    packet->write_integer("assault-respawn", m_respawn, 3);
    packet->write_integer("assault-enemy-bomb-waypoint", m_enemy_bomb_waypoint, 3);
    packet->write_integer("assault-score-to-win", m_score_to_win, 6);
    packet->write_signed_integer("assault-sudden-death-time", m_sudden_death_time, 9);
    packet->write_integer("assault-bomb-arming-time", m_bomb_arming_time, 5);
    packet->write_integer("assault-bomb-disarming-time", m_bomb_disarming_time, 5);
    packet->write_integer("assault-bomb-fuse-time", m_bomb_fuse_time, 5);
    packet->write_integer("assault-bomb-reset-time", m_bomb_reset_time, 6);
    m_carrier_player_traits.encode(packet);
    m_arming_player_traits.encode(packet);
}


// @address 0x27d210 ?set@c_game_engine_juggernaut_variant@@QAAXPBUs_game_engine_juggernaut_variant_definition@@@Z
void c_game_engine_juggernaut_variant::set(const s_game_engine_juggernaut_variant_definition *definition)
{
    game_engine_base_variant_set(this, (const s_game_engine_base_variant_definition *)definition, _game_engine_type_juggernaut);
    m_miscellaneous_options.m_flags.m_storage &= ~FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit);
    short *reserved = &m_pad1b2;
    *reserved = 0;
    if (definition->flags & FLAG(_juggernaut_allied_against_juggernaut_bit))
        m_flags.m_storage |= FLAG(_juggernaut_allied_against_juggernaut_bit);
    else
        m_flags.m_storage &= ~FLAG(_juggernaut_allied_against_juggernaut_bit);
    if ((unsigned char)((definition->flags >> _juggernaut_respawn_on_lone_juggernaut_bit) & 1))
        m_flags.m_storage |= FLAG(_juggernaut_respawn_on_lone_juggernaut_bit);
    else
        m_flags.m_storage &= ~FLAG(_juggernaut_respawn_on_lone_juggernaut_bit);
    if ((unsigned char)((definition->flags >> _juggernaut_destination_zones_enabled_bit) & 1))
        m_flags.m_storage |= FLAG(_juggernaut_destination_zones_enabled_bit);
    else
        m_flags.m_storage &= ~FLAG(_juggernaut_destination_zones_enabled_bit);
    short score_to_win_round = definition->score_to_win_round;
    if (score_to_win_round < 0 || score_to_win_round > 500)
        score_to_win_round = 15;
    m_score_to_win_round = score_to_win_round;
    long initial_juggernaut = definition->initial_juggernaut;
    if ((unsigned long)initial_juggernaut <= _juggernaut_initial_juggernaut_first_death)
        m_initial_juggernaut.m_storage = (unsigned char)initial_juggernaut;
    else
        m_initial_juggernaut.m_storage = _juggernaut_initial_juggernaut_random;
    long next_juggernaut = definition->next_juggernaut;
    if ((unsigned long)next_juggernaut <= _juggernaut_next_juggernaut_random)
        m_next_juggernaut.m_storage = (unsigned char)next_juggernaut;
    else
        m_next_juggernaut.m_storage = _juggernaut_next_juggernaut_kill;
    long zone_movement = definition->zone_movement;
    if ((unsigned long)zone_movement <= _juggernaut_zone_movement_on_switch)
        m_zone_movement.m_storage = (unsigned char)zone_movement;
    else
        m_zone_movement.m_storage = _juggernaut_zone_movement_off;
    long zone_order = definition->zone_order;
    if ((unsigned long)zone_order <= _juggernaut_zone_order_sequence)
        m_zone_order.m_storage = (unsigned char)zone_order;
    else
        m_zone_order.m_storage = _juggernaut_zone_order_sequence;
    if (definition->kill_points >= -10 && definition->kill_points <= 10)
        m_kill_points = definition->kill_points;
    else
        m_kill_points = 0;
    if (definition->juggernaut_kill_points >= -10 && definition->juggernaut_kill_points <= 10)
        m_juggernaut_kill_points = definition->juggernaut_kill_points;
    else
        m_juggernaut_kill_points = 1;
    if (definition->kill_as_juggernaut_points >= -10 && definition->kill_as_juggernaut_points <= 10)
        m_kill_as_juggernaut_points = definition->kill_as_juggernaut_points;
    else
        m_kill_as_juggernaut_points = 1;
    if (definition->destination_arrival_points >= -10 && definition->destination_arrival_points <= 10)
        m_destination_arrival_points = definition->destination_arrival_points;
    else
        m_destination_arrival_points = 1;
    if (definition->suicide_points >= -10 && definition->suicide_points <= 10)
        m_suicide_points = definition->suicide_points;
    else
        m_suicide_points = 1;
    if (definition->betrayal_points >= -10 && definition->betrayal_points <= 10)
        m_betrayal_points = definition->betrayal_points;
    else
        m_betrayal_points = 1;
    if (definition->juggernaut_delay <= 10)
        m_juggernaut_delay = definition->juggernaut_delay;
    else
        m_juggernaut_delay = 0;
    m_juggernaut_traits.set(game_engine_settings_player_traits_get_by_name(definition->juggernaut_traits), true);
}

// @address 0x40d40 k_game_variant_score_time_values
// @rdata 0x82040d40..0x82040d50
const short k_game_variant_score_time_values[] = { 0, 15, 30, 60, 120, 300, -1, 0 };
// @rdata-end

static __forceinline short assault_traits_lookup_sudden_death_time(short index)
{
    return k_game_variant_score_time_values[index];
}

// @address 0x27dae8 ?set@c_game_engine_assault_variant@@QAAXPBUs_game_engine_assault_variant_definition@@@Z
void c_game_engine_assault_variant::set(const s_game_engine_assault_variant_definition *variant_definition)
{
    game_engine_base_variant_set(this, (const s_game_engine_base_variant_definition *)variant_definition, _game_engine_type_assault);
    m_miscellaneous_options.m_flags.m_storage |= FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit);
    set_game_type(variant_definition->game_type);
    set_respawn(variant_definition->respawn_type);
    set_enemy_bomb_waypoint(variant_definition->enemy_bomb_waypoint);
    if ((variant_definition->flags & FLAG(_assault_reset_bomb_on_disarm)) != 0)
        m_assault_flags.m_storage |= FLAG(_assault_reset_bomb_on_disarm);
    else
        m_assault_flags.m_storage &= ~FLAG(_assault_reset_bomb_on_disarm);
    short score_to_win = variant_definition->score_to_win;
    if (score_to_win < 0 || score_to_win > 50)
        m_score_to_win = 3;
    else
        m_score_to_win = score_to_win;
    short sudden_death_time = assault_traits_lookup_sudden_death_time(variant_definition->sudden_death_time);
    if (sudden_death_time < -1 || sudden_death_time > 300)
        m_sudden_death_time = 0;
    else
        m_sudden_death_time = sudden_death_time;
    short bomb_arming_time = variant_definition->bomb_arming_time;
    if (bomb_arming_time < 0 || bomb_arming_time > 30)
        m_bomb_arming_time = 5;
    else
        m_bomb_arming_time = bomb_arming_time;
    short bomb_disarming_time = variant_definition->bomb_disarming_time;
    if (bomb_disarming_time < 0 || bomb_disarming_time > 30)
        m_bomb_disarming_time = 5;
    else
        m_bomb_disarming_time = bomb_disarming_time;
    short bomb_fuse_time = variant_definition->bomb_fuse_time;
    if (bomb_fuse_time < 0 || bomb_fuse_time > 30)
        m_bomb_fuse_time = 5;
    else
        m_bomb_fuse_time = bomb_fuse_time;
    short bomb_reset_time = variant_definition->bomb_reset_time;
    if (bomb_reset_time < 0 || bomb_reset_time > 60)
        m_bomb_reset_time = 30;
    else
        m_bomb_reset_time = bomb_reset_time;
    m_carrier_player_traits.set(game_engine_settings_player_traits_get_by_name(variant_definition->carrier_player_traits), true);
    m_arming_player_traits.set(game_engine_settings_player_traits_get_by_name(variant_definition->arming_player_traits), true);
}

// @address 0x27df68 ?decode@c_game_engine_assault_variant@@UAAXPAVc_bitstream@@@Z
void c_game_engine_assault_variant::decode(c_bitstream *packet)
{
    initialize();
    c_game_engine_base_variant::decode(packet);
    set_reset_bomb_on_disarm(packet->read_bool("assault-reset-bomb-on-disarm"));
    set_game_type(packet->read_integer("assault-game-type", 2));
    set_respawn(packet->read_integer("assault-respawn", 3));
    unsigned long enemy_bomb_waypoint = packet->read_integer("assault-enemy-bomb-waypoint", 3);
    if (enemy_bomb_waypoint <= _assault_enemy_bomb_waypoint_always)
        m_enemy_bomb_waypoint = (e_assault_enemy_bomb_waypoint_settings)(short)enemy_bomb_waypoint;
    else
        m_enemy_bomb_waypoint = _assault_enemy_bomb_waypoint_when_not_carried_by_enemy;
    set_score_to_win((short)packet->read_integer("assault-score-to-win", 6));
    set_sudden_death_time((short)packet->read_signed_integer("assault-sudden-death-time", 9));
    short bomb_arming_time = (short)packet->read_integer("assault-bomb-arming-time", 5);
    if (bomb_arming_time >= 0)
    {
        if (bomb_arming_time <= 30)
            m_bomb_arming_time = bomb_arming_time;
        else
            m_bomb_arming_time = 5;
    }
    else
        m_bomb_arming_time = 5;
    short bomb_disarming_time = (short)packet->read_integer("assault-bomb-disarming-time", 5);
    if (bomb_disarming_time >= 0)
    {
        if (bomb_disarming_time <= 30)
            m_bomb_disarming_time = bomb_disarming_time;
        else
            m_bomb_disarming_time = 5;
    }
    else
        m_bomb_disarming_time = 5;
    set_bomb_fuse_time((short)packet->read_integer("assault-bomb-fuse-time", 5));
    set_bomb_reset_time((short)packet->read_integer("assault-bomb-reset-time", 6));
    m_carrier_player_traits.decode(packet);
    m_arming_player_traits.decode(packet);
}
