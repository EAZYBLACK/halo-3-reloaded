// blamlibxbox/game_engine_juggernaut_traits.obj: from the records 0x26af40 0x26af98 0x26b240 0x26ba10 0x26bb58 0x26bbb0 0x26c060 0x26c190
// @flags /TP /O2 /Oc
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
#include "game/game_types.h"
#include "cseries/cseries_wrapped.h"
// @address 0x27c358 ?validate@c_game_engine_vip_variant@@UAAXXZ
// @address 0x27c3b0 ?set@c_game_engine_vip_variant@@QAAXPBV1@@Z
// @address 0x27cf70 ?validate@c_game_engine_juggernaut_variant@@UAAXXZ
// @address 0x27cfc8 ?set@c_game_engine_juggernaut_variant@@QAAXPBV1@@Z
// @address 0x27d478 ?encode@c_game_engine_juggernaut_variant@@UBAXPAVc_bitstream@@@Z
// @address 0x1d24b0 ?get_game_engine_name_string_id@c_game_engine_juggernaut_variant@@MBAJXZ
// @address 0x1d24b8 ?get_game_engine_default_description_string_id@c_game_engine_juggernaut_variant@@MBAJXZ
// @address 0x27ce28 ?initialize@c_game_engine_juggernaut_variant@@UAAXXZ
// @address 0x27d5a8 ?decode@c_game_engine_juggernaut_variant@@UAAXPAVc_bitstream@@@Z
// @address 0x1d24c0 ?can_be_cast_to@c_game_engine_juggernaut_variant@@UBA_NW4e_game_engine_type@@PAPBX@Z
// @address 0x1d24e8 ?get_score_to_win_round@c_game_engine_juggernaut_variant@@UBAJXZ
// @address 0x277ea0 ?set@c_player_traits@@QAAXPBV1@_N@Z
// @address 0x277f98 ?set@c_player_traits@@QAAXPBUs_game_engine_player_traits@@_N@Z
// @address 0x2d1a88 ?game_engine_settings_player_traits_get_by_name@@YAPBUs_game_engine_player_traits@@J@Z
#include <ppcintrinsics.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/game_engine_group.h"
#include "memory/bitstream.h"

// @address 0x3d10c ??_7c_game_engine_vip_variant@@6B@
#include "game/game_engine_juggernaut_traits_internals.h"

#include "game/game_engine_base_variant.h"
#include "game/game_engine_player_traits.h"

#include "game/game_engine_vip_variant.h"

#include "game/game_engine_vip_variant.h"

#include "game/game_engine_juggernaut_variant_types.h"

#include "game/game_engine_juggernaut_variant.h"
#include "cseries/cseries.h"

static __forceinline void copy_offset(signed char *destination, const signed char *source)
{
    unsigned char value = *source;
    signed char offset = (signed char)value;
    if (offset < -10 || offset > 10)
        *destination = 0;
    else
        *destination = value;
}

static __forceinline int game_engine_juggernaut_traits_points_out_of_range(signed char x)
{
    if ((x < -10)) return 1;
    if ((x > 10)) return 1;
    return 0;
}
static __forceinline int game_engine_juggernaut_traits_influence_radius_out_of_range(int x)
{
    if ((x < 0)) return 1;
    if ((x > 50)) return 1;
    return 0;
}
static __forceinline void update_flag(short *p, int mask, unsigned char set)
{
    int flags = *(unsigned short *)p;
    if (set) flags = flags | mask;
    else flags = (short)flags & ~mask;
    *p = flags;
}

void c_game_engine_vip_variant::validate()
{
    c_game_engine_vip_variant validated_settings;
    validated_settings.set(this);
    set(&validated_settings);
    return;
}

void c_game_engine_vip_variant::set(const c_game_engine_vip_variant *variant)
{
    c_game_engine_vip_variant *settings = this;
    short value;
    unsigned char enabled;
    ((c_game_engine_base_variant *)settings)->set((const c_game_engine_base_variant *)variant);
    settings->m_miscellaneous_options.m_flags.m_storage |= FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit);
    update_flag(&settings->m_variant_flags.m_storage, FLAG(_vip_single_vip_bit), variant->m_variant_flags.m_storage & FLAG(_vip_single_vip_bit));
    update_flag(&settings->m_variant_flags.m_storage, FLAG(_vip_destination_zones_enabled), _rotl((unsigned short)variant->m_variant_flags.m_storage, 32 - _vip_destination_zones_enabled) & 1);
    update_flag(&settings->m_variant_flags.m_storage, FLAG(_vip_end_round_on_vip_death), _rotl((unsigned short)variant->m_variant_flags.m_storage, 32 - _vip_end_round_on_vip_death) & 1);
    value = (short)variant->get_score_to_win_round();
    if (value < 0 || value > 500) {
        value = 15;
    }
    settings->m_score_to_win_round = value;
    copy_offset(&settings->m_kill_points, &variant->m_kill_points);
    copy_offset(&settings->m_takedown_points, &variant->m_takedown_points);
    copy_offset(&settings->m_kill_as_vip_points, &variant->m_kill_as_vip_points);
    copy_offset(&settings->m_vip_death_points, &variant->m_vip_death_points);
    copy_offset(&settings->m_destination_arrival_points, &variant->m_destination_arrival_points);
    copy_offset(&settings->m_suicide_points, &variant->m_suicide_points);
    copy_offset(&settings->m_vip_suicide_points, &variant->m_vip_suicide_points);
    copy_offset(&settings->m_betrayal_points, &variant->m_betrayal_points);
    if (variant->m_vip_selection <= _vip_selection_unchanged) settings->m_vip_selection = variant->m_vip_selection; else settings->m_vip_selection = _vip_selection_random;
    if (variant->m_zone_movement <= _vip_zone_movement_on_switch) settings->m_zone_movement = variant->m_zone_movement; else settings->m_zone_movement = _vip_zone_movement_off;
    enabled = variant->m_zone_order.m_storage;
    if (enabled > _vip_zone_order_sequence) {
        enabled = _vip_zone_order_sequence;
    }
    settings->m_zone_order.m_storage = enabled;
    if ((short)variant->m_influence_radius >= 0 && (short)variant->m_influence_radius <= 50)
        settings->m_influence_radius = variant->m_influence_radius;
    else
        settings->m_influence_radius = 0;
    settings->m_vip_team_traits.set(&variant->m_vip_team_traits, true);
    settings->m_vip_influence_traits.set(&variant->m_vip_influence_traits, true);
    settings->m_vip_traits.set(&variant->m_vip_traits, true);
}

// @address 0x27c658 ?set@c_game_engine_vip_variant@@QAAXPBUs_game_engine_vip_variant_definition@@@Z
void c_game_engine_vip_variant::set(const s_game_engine_vip_variant_definition *definition)
{
    short signed_score_limit;
    unsigned char primary_points_byte;
    signed char primary_points;
    unsigned char secondary_points_byte;
    signed char secondary_points;
    unsigned char tertiary_points_byte;
    signed char tertiary_points;
    unsigned char quaternary_points_byte;
    signed char quaternary_points;
    unsigned char arrival_points_byte;
    signed char arrival_points;
    unsigned char suicide_points_byte;
    signed char suicide_points;
    unsigned char betrayal_points_byte;
    signed char betrayal_points;
    unsigned char special_suicide_points_byte;
    signed char special_suicide_points;
    int selection_mode;
    int movement_mode;
    __int64 influence_radius_wide;
    int influence_radius;
    unsigned short selection_storage;
    unsigned short movement_storage;
    unsigned short order_storage;
    unsigned short score_limit;
    int zone_order;
    game_engine_base_variant_set(this, &definition->base, _game_engine_type_vip);
    m_miscellaneous_options.m_flags.m_storage = (m_miscellaneous_options.m_flags.m_storage | FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit));
    update_flag(&m_variant_flags.m_storage, FLAG(_vip_single_vip_bit), (unsigned char)((unsigned int)definition->flags >> _vip_single_vip_bit & 1));
    update_flag(&m_variant_flags.m_storage, FLAG(_vip_destination_zones_enabled), (unsigned char)((unsigned int)definition->flags >> _vip_destination_zones_enabled & 1));
    update_flag(&m_variant_flags.m_storage, FLAG(_vip_end_round_on_vip_death), (unsigned char)((unsigned int)definition->flags >> _vip_end_round_on_vip_death & 1));
    score_limit = (unsigned short)definition->score_to_win_round;
    signed_score_limit = ((short)score_limit);
    if (signed_score_limit < 0 || signed_score_limit > 500)
        score_limit = 15;
    m_score_to_win_round = score_limit;
    primary_points_byte = (unsigned char)definition->kill_points;
    primary_points = ((signed char)primary_points_byte);
    if (!(game_engine_juggernaut_traits_points_out_of_range(primary_points))) {
        m_kill_points = primary_points_byte;
    } else {
        m_kill_points = 0;
    }
    secondary_points_byte = (unsigned char)definition->takedown_points;
    secondary_points = ((signed char)secondary_points_byte);
    if (!(game_engine_juggernaut_traits_points_out_of_range(secondary_points))) {
        m_takedown_points = secondary_points_byte;
    } else {
        m_takedown_points = 0;
    }
    tertiary_points_byte = (unsigned char)definition->kill_as_vip_points;
    tertiary_points = ((signed char)tertiary_points_byte);
    if (!(game_engine_juggernaut_traits_points_out_of_range(tertiary_points))) {
        m_kill_as_vip_points = tertiary_points_byte;
    } else {
        m_kill_as_vip_points = 0;
    }
    quaternary_points_byte = (unsigned char)definition->vip_death_points;
    quaternary_points = ((signed char)quaternary_points_byte);
    if (!(game_engine_juggernaut_traits_points_out_of_range(quaternary_points))) {
        m_vip_death_points = quaternary_points_byte;
    } else {
        m_vip_death_points = 0;
    }
    arrival_points_byte = (unsigned char)definition->destination_arrival_points;
    arrival_points = ((signed char)arrival_points_byte);
    if (!(game_engine_juggernaut_traits_points_out_of_range(arrival_points))) {
        m_destination_arrival_points = arrival_points_byte;
    } else {
        m_destination_arrival_points = 0;
    }
    suicide_points_byte = (unsigned char)definition->suicide_points;
    suicide_points = ((signed char)suicide_points_byte);
    if (!(game_engine_juggernaut_traits_points_out_of_range(suicide_points))) {
        m_suicide_points = suicide_points_byte;
    } else {
        m_suicide_points = 0;
    }
    betrayal_points_byte = (unsigned char)definition->vip_suicide_points;
    betrayal_points = ((signed char)betrayal_points_byte);
    if (!(game_engine_juggernaut_traits_points_out_of_range(betrayal_points))) {
        m_vip_suicide_points = betrayal_points_byte;
    } else {
        m_vip_suicide_points = 0;
    }
    special_suicide_points_byte = (unsigned char)definition->betrayal_points;
    special_suicide_points = ((signed char)special_suicide_points_byte);
    if (!(game_engine_juggernaut_traits_points_out_of_range(special_suicide_points))) {
        m_betrayal_points = special_suicide_points_byte;
    } else {
        m_betrayal_points = 0;
    }
    selection_mode = (short)definition->vip_selection;
    if (!(((unsigned int)selection_mode > _vip_selection_unchanged))) {
        m_vip_selection = selection_mode;
    } else {
        m_vip_selection = _vip_selection_random;
    }
    movement_mode = (short)definition->zone_movement;
    if (!(((unsigned int)movement_mode > _vip_zone_movement_on_switch))) {
        m_zone_movement = movement_mode;
    } else {
        m_zone_movement = _vip_zone_movement_off;
    }
    zone_order = (short)definition->zone_order;
    if (!(((unsigned int)zone_order <= _vip_zone_order_sequence))) {
        zone_order = _vip_zone_order_sequence;
    }
    m_zone_order.m_storage = zone_order;
    influence_radius_wide = (signed char)definition->influence_radius;
    influence_radius = (int)influence_radius_wide;
    if (!(game_engine_juggernaut_traits_influence_radius_out_of_range(influence_radius))) {
        m_influence_radius = influence_radius_wide;
    } else {
        m_influence_radius = 0;
    }
    m_vip_team_traits.set(game_engine_settings_player_traits_get_by_name((int)definition->vip_team_traits), true);
    m_vip_influence_traits.set(game_engine_settings_player_traits_get_by_name((int)definition->vip_influence_traits), true);
    m_vip_traits.set(game_engine_settings_player_traits_get_by_name((int)definition->vip_traits), true);
    return;
}

static __forceinline void game_engine_juggernaut_traits_flag_clear(unsigned char *f, int mask) { *f = *f & ~mask; }

// 0x26bb58
void c_game_engine_juggernaut_variant::validate()
{
    c_game_engine_juggernaut_variant validated;
    validated.set(this);
    set(&validated);
}

// 0x26bbb0
void c_game_engine_juggernaut_variant::set(const c_game_engine_juggernaut_variant *variant)
{
    c_game_engine_base_variant::set(variant);
    game_engine_juggernaut_traits_flag_clear(&m_miscellaneous_options.m_flags.m_storage, FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit));
    m_pad1b2 = 0;
    set_allied_against_juggernaut(variant->get_allied_against_juggernaut());
    set_respawn_on_lone_juggernaut(variant->get_respawn_on_lone_juggernaut());
    set_destination_zones_enabled(variant->get_destination_zones_enabled());
    set_score_to_win_round((short)variant->get_score_to_win_round());
    set_initial_juggernaut(variant->get_initial_juggernaut());
    set_next_juggernaut(variant->get_next_juggernaut());
    set_zone_movement(variant->get_zone_movement());
    set_zone_order(variant->get_zone_order());
    set_kill_points(variant->get_kill_points());
    set_juggernaut_kill_points(variant->get_juggernaut_kill_points());
    set_kill_as_juggernaut_points(variant->get_kill_as_juggernaut_points());
    set_destination_arrival_points(variant->get_destination_arrival_points());
    set_suicide_points(variant->get_suicide_points());
    set_betrayal_points(variant->get_betrayal_points());
    set_juggernaut_delay(variant->get_juggernaut_delay());
    set_juggernaut_traits(variant->get_juggernaut_traits(), true);
}

// 0x26c060
void c_game_engine_juggernaut_variant::encode(c_bitstream *packet) const
{
    const c_game_engine_juggernaut_variant *object = this;

    c_game_engine_base_variant::encode(packet);
    packet->write_bool("juggernaut-allied-against-juggernaut", object->m_flags.m_storage & FLAG(_juggernaut_allied_against_juggernaut_bit));
    packet->write_bool("juggernaut-respawn-on-lone-juggernaut", object->m_flags.m_storage >> _juggernaut_respawn_on_lone_juggernaut_bit & 1);
    packet->write_bool("juggernaut-destination-zones-enabled", object->m_flags.m_storage >> _juggernaut_destination_zones_enabled_bit & 1);
    long score_to_win_round = object->get_score_to_win_round();
    packet->write_integer("juggernaut-score-to-win-round", score_to_win_round, 9);
    packet->write_integer("juggernaut-initial-juggernaut", object->m_initial_juggernaut.m_storage, 2);
    packet->write_integer("juggernaut-next-juggernaut", object->m_next_juggernaut.m_storage, 2);
    packet->write_integer("juggernaut-zone-movement", object->m_zone_movement.m_storage, 4);
    packet->write_integer("juggernaut-zone-order", object->m_zone_order.m_storage, 1);
    packet->write_integer("juggernaut-kill-points", (unsigned char)object->m_kill_points & 0x1f, 5);
    packet->write_integer("juggernaut-juggernaut-kill-points", (unsigned char)object->m_juggernaut_kill_points & 0x1f, 5);
    packet->write_integer("juggernaut-kill-as-juggernaut-points", (unsigned char)object->m_kill_as_juggernaut_points & 0x1f, 5);
    packet->write_integer("juggernaut-destination-arrival-points", (unsigned char)object->m_destination_arrival_points & 0x1f, 5);
    packet->write_integer("juggernaut-suicide-points", (unsigned char)object->m_suicide_points & 0x1f, 5);
    packet->write_integer("juggernaut-betrayal-points", (unsigned char)object->m_betrayal_points & 0x1f, 5);
    packet->write_integer("juggernaut-juggernaut-delay", object->m_juggernaut_delay, 4);
    object->m_juggernaut_traits.encode(packet);
}

// 0x26c190
void c_game_engine_juggernaut_variant::decode(c_bitstream *packet)
{
    initialize();
    c_game_engine_base_variant::decode(packet);
    set_allied_against_juggernaut(packet->read_bool("juggernaut-allied-against-juggernaut"));
    set_respawn_on_lone_juggernaut(packet->read_bool("juggernaut-respawn-on-lone-juggernaut"));
    set_destination_zones_enabled(packet->read_bool("juggernaut-destination-zones-enabled"));
    set_score_to_win_round((unsigned short)packet->read_integer("juggernaut-score-to-win-round", 9));
    set_initial_juggernaut((e_juggernaut_initial_juggernaut_settings)packet->read_integer("juggernaut-initial-juggernaut", 2));
    set_next_juggernaut((e_juggernaut_next_juggernaut_settings)packet->read_integer("juggernaut-next-juggernaut", 2));
    set_zone_movement((e_juggernaut_zone_movement_settings)packet->read_integer("juggernaut-zone-movement", 4));
    set_zone_order((e_juggernaut_zone_order_settings)packet->read_integer("juggernaut-zone-order", 1));
    set_kill_points((signed char)packet->read_signed_integer("juggernaut-kill-points", 5));
    set_juggernaut_kill_points((signed char)packet->read_signed_integer("juggernaut-juggernaut-kill-points", 5));
    set_kill_as_juggernaut_points((signed char)packet->read_signed_integer("juggernaut-kill-as-juggernaut-points", 5));
    set_destination_arrival_points((signed char)packet->read_signed_integer("juggernaut-destination-arrival-points", 5));
    set_suicide_points((signed char)packet->read_signed_integer("juggernaut-suicide-points", 5));
    set_betrayal_points((signed char)packet->read_signed_integer("juggernaut-betrayal-points", 5));
    set_juggernaut_delay((unsigned char)packet->read_integer("juggernaut-juggernaut-delay", 4));
    m_juggernaut_traits.decode(packet);
}

static __forceinline void game_engine_juggernaut_traits_initialize_player_traits(c_player_traits *traits)
{
    traits->m_shield_vitality.m_damage_resistance_percentage_setting = _damage_resistance_unchanged;
    traits->m_shield_vitality.m_shield_recharge_rate_percentage_setting = _shield_recharge_rate_unchanged;
    traits->m_shield_vitality.m_vampirism_percentage_setting = _vampirism_unchanged;
    traits->m_shield_vitality.m_headshot_immunity_setting = _headshot_immunity_unchanged;
    traits->m_shield_vitality.m_shield_multiplier_setting = _shield_multiplier_unchanged;
    memset(traits->m_shield_vitality.m_padding, 0, sizeof(traits->m_shield_vitality.m_padding));
    traits->m_weapons.m_damage_modifier_percentage_setting = _damage_modifier_unchanged;
    traits->m_weapons.m_initial_primary_weapon_absolute_index = -2;
    traits->m_weapons.m_initial_secondary_weapon_absolute_index = -2;
    traits->m_weapons.m_initial_grenade_count_setting = _grenade_count_unchanged;
    traits->m_weapons.m_recharging_grenades_setting = _recharging_grenades_unchanged;
    traits->m_weapons.m_infinite_ammo_setting = _infinite_ammo_unchanged;
    traits->m_weapons.m_weapon_pickup_setting = _weapon_pickup_unchanged;
    traits->m_movement.m_speed_setting = _player_speed_unchanged;
    traits->m_movement.m_gravity_setting = _player_gravity_unchanged;
    traits->m_movement.m_vehicle_usage_setting = _vehicle_use_unchanged;
    traits->m_movement.m_padding = 0;
    traits->m_appearance.m_active_camo_setting = _active_camo_unchanged;
    traits->m_appearance.m_waypoint_setting = _waypoint_unchanged;
    traits->m_appearance.m_aura_setting = _aura_unchanged;
    traits->m_appearance.m_forced_change_color_setting = _forced_change_color_unchanged;
    traits->m_sensors.m_motion_tracker_setting = _motion_tracker_unchanged;
    traits->m_sensors.m_motion_tracker_range_setting = _motion_tracker_range_unchanged;
}

static __forceinline void game_engine_juggernaut_traits_set_teams_enabled(unsigned char *flags, bool enable)
{
    if (enable) *flags |= FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit);
    else *flags &= ~FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit);
}

// match: 0x27ce28: copying the default setting's storage byte from a separate constant keeps the
// c_enum zero temporaries from coalescing (8 bytes).
static const unsigned char k_game_engine_juggernaut_traits_default_next = _juggernaut_next_juggernaut_kill;

void c_game_engine_juggernaut_variant::initialize()
{
    c_game_engine_base_variant::initialize();
    game_engine_juggernaut_traits_set_teams_enabled(&m_miscellaneous_options.m_flags.m_storage, false);
    m_flags.clear();
    m_flags.set(_juggernaut_allied_against_juggernaut_bit, true);
    m_flags.set(_juggernaut_respawn_on_lone_juggernaut_bit, false);
    m_flags.set(_juggernaut_destination_zones_enabled_bit, false);
    m_score_to_win_round = (unsigned short)15;
    m_pad1b2 = 0;
    m_initial_juggernaut = _juggernaut_initial_juggernaut_random;
    memcpy(&m_next_juggernaut, &k_game_engine_juggernaut_traits_default_next, sizeof(m_next_juggernaut));
    m_zone_movement = _juggernaut_zone_movement_off;
    m_zone_order = _juggernaut_zone_order_sequence;
    m_kill_points = 0;
    m_juggernaut_kill_points = 1;
    m_kill_as_juggernaut_points = 1;
    m_destination_arrival_points = 1;
    m_suicide_points = 1;
    m_betrayal_points = 1;
    m_juggernaut_delay = 0;
    game_engine_juggernaut_traits_initialize_player_traits(&m_juggernaut_traits);
}
