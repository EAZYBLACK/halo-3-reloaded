// blamlibxbox/game_engine_infection_traits.obj: from the records 0x268df8 0x268f38 0x269330 0x269660 0x269ac8 0x269be0
// @flags /TP /O2 /Oc
#include "cseries/cseries_wrapped.h"
#include <string.h>
#include "memory/bitstream.h"
#include "game/player_traits.h"
#include "game/game_engine_group.h"
#include "game/game_engine_base_variant.h"
#include "game/game_engine_player_traits.h"
#include "game/game_engine_infection_variant.h"
#include "game/game_engine_infection_services.h"
#include "game/game_engine_ctf_constants.h"
#include "game/game_engine_ctf_variant.h"
#include "game/game_engine_ctf_variant_copy.h"
// @address 0x277ea0 ?set@c_player_traits@@QAAXPBV1@_N@Z
// @address 0x231fc8 ?write_value_internal@c_bitstream@@QAAXKJ@Z
// @address 0x231ee0 ?write_bit_internal@c_bitstream@@AAAX_N@Z
// @address 0x276278 ?encode@c_game_engine_base_variant@@UBAXPAVc_bitstream@@@Z
// @address 0x278240 ?encode@c_player_traits@@QBAXPAVc_bitstream@@@Z
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x2782f8 ?decode@c_player_traits@@QAAXPAVc_bitstream@@@Z
// @address 0x276498 ?decode@c_game_engine_base_variant@@UAAXPAVc_bitstream@@@Z
// @address 0x27a350 ?set@c_game_engine_ctf_variant@@QAAXPBUs_game_engine_ctf_variant_definition@@@Z
// @address 0x277f98 ?set@c_player_traits@@QAAXPBUs_game_engine_player_traits@@_N@Z
// @address 0x2d1a88 ?game_engine_settings_player_traits_get_by_name@@YAPBUs_game_engine_player_traits@@J@Z
// @address 0x276b98 game_engine_base_variant_set

// @address 0x276190 ?initialize@c_game_engine_base_variant@@UAAXXZ

// @address 0x27a210 game_engine_ctf_variant_copy
extern "C" void game_engine_ctf_variant_copy(void *destination, const void *source)
{
    c_game_engine_ctf_variant *self = (c_game_engine_ctf_variant *)destination;
    const c_game_engine_ctf_variant *variant = (const c_game_engine_ctf_variant *)source;
    self->c_game_engine_base_variant::set(variant);
    self->m_miscellaneous_options.m_flags.set(c_game_engine_miscellaneous_options::_game_engine_miscellaneous_option_teams_enabled, true);

    int home_flag_waypoint = (signed char)variant->m_home_flag_waypoint;
    if ((unsigned int)home_flag_waypoint > 3) {
        home_flag_waypoint = 1;
    }
    self->m_home_flag_waypoint.set_raw_value((signed char)home_flag_waypoint);

    int game_type = (signed char)variant->m_game_type;
    if ((unsigned int)game_type <= 2) {
        self->m_game_type.set_raw_value((signed char)game_type);
    } else {
        self->m_game_type = _game_type_multi_flag;
    }

    int respawn = (signed char)variant->m_respawn;
    if ((unsigned int)respawn <= 3) {
        self->m_respawn.set_raw_value((signed char)respawn);
    } else {
        self->m_respawn = _respawn_normal;
    }

    unsigned short score_value = variant->m_score_to_win;
    short score_to_win = (short)score_value;
    if (score_to_win < 0 || score_to_win > 50) {
        score_value = 5;
    }
    self->m_score_to_win = score_value;

    unsigned short sudden_death_value = variant->m_sudden_death_time;
    short sudden_death_time = (short)sudden_death_value;
    if (sudden_death_time >= -1 && sudden_death_time <= 300) {
        self->m_sudden_death_time = sudden_death_value;
    } else {
        self->m_sudden_death_time = 0;
    }

    unsigned short reset_value = variant->m_flag_reset_time;
    short flag_reset_time = (short)reset_value;
    if (flag_reset_time < 0 || flag_reset_time > 300) {
        reset_value = 30;
    }
    self->m_flag_reset_time = reset_value;

    self->m_touch_return_time = variant->m_touch_return_time;

    self->m_flags.set(_flag_at_home_to_score_bit, variant->m_flags.test(_flag_at_home_to_score_bit));

    self->m_carrier_player_traits.set(&variant->m_carrier_player_traits, true);
}

static __forceinline void game_engine_infection_traits_set_enum(signed char &field, long value, long maximum, signed char fallback)
{
    if ((unsigned long)value <= (unsigned long)maximum)
        field = (signed char)value;
    else
        field = fallback;
}
static __forceinline signed char game_engine_infection_traits_normalize_points(signed char value, signed char fallback)
{
    signed char result;
    if (value >= -10 && value <= 10)
        result = value;
    else
        result = fallback;
    return result;
}
static __forceinline short game_engine_infection_traits_normalize_time(short value)
{
    short result;
    if (value >= 0 && value <= 120)
        result = value;
    else
        result = 30;
    return result;
}
// @address 0x27a748 ?initialize@c_game_engine_infection_variant@@UAAXXZ
void c_game_engine_infection_variant::initialize()
{
    c_game_engine_base_variant::initialize();
    m_miscellaneous_options.m_flags.set(c_game_engine_miscellaneous_options::_game_engine_miscellaneous_option_teams_enabled, false);
    m_infection_flags.clear();
    m_infection_flags.set(_infection_variant_flags_respawn_on_haven_move, false);
    game_engine_infection_traits_set_enum(m_safe_havens, 0, 2, 0);
    game_engine_infection_traits_set_enum(m_next_zombie, 0, 3, 0);
    game_engine_infection_traits_set_enum(m_initial_zombie_count, 2, 16, 2);
    m_safe_haven_movement_time = game_engine_infection_traits_normalize_time(30);
    m_zombie_kill_points = game_engine_infection_traits_normalize_points(1, 1);
    m_infection_points = game_engine_infection_traits_normalize_points(0, 0);
    m_safe_haven_arrival_points = game_engine_infection_traits_normalize_points(0, 0);
    m_suicide_points = game_engine_infection_traits_normalize_points(-1, -1);
    m_betrayal_points = game_engine_infection_traits_normalize_points(-1, -1);
    m_last_man_bonus_points = game_engine_infection_traits_normalize_points(0, 0);
    m_zombie_traits.clear();
    m_first_zombie_traits.clear();
    m_safe_haven_defender_traits.clear();
    m_last_human_traits.clear();
}

// @address 0x27aa78 ?validate@c_game_engine_infection_variant@@UAAXXZ
void c_game_engine_infection_variant::validate()
{
    c_game_engine_infection_variant validated;
    game_engine_infection_variant_copy((s_infection_variant_storage *)&validated, (s_infection_variant_storage *)this);
    game_engine_infection_variant_copy((s_infection_variant_storage *)this, (s_infection_variant_storage *)&validated);
}

// @address 0x27aee0 ?encode@c_game_engine_infection_variant@@UBAXPAVc_bitstream@@@Z
void c_game_engine_infection_variant::encode(c_bitstream *packet) const
{
    c_game_engine_base_variant::encode(packet);
    packet->write_bool("infection-respawn-on-haven-move", m_flags & 1);
    packet->write_integer("infection-safe-havens", m_safe_havens, 2);
    packet->write_integer("infection-next-zombie", m_next_zombie, 2);
    packet->write_integer("infection-initial-zombie-count", m_initial_zombie_count, 5);
    packet->write_integer("infection-safe-haven-movement-time", (short)m_safe_haven_movement_time, 7);
    packet->write_integer("infection-zombie-kill-points", m_zombie_kill_points & 31, 5);
    packet->write_integer("infection-infection-points", m_infection_points & 31, 5);
    packet->write_integer("infection-safe-haven-arrival-points", m_safe_haven_arrival_points & 31, 5);
    packet->write_integer("infection-suicide-points", m_suicide_points & 31, 5);
    packet->write_integer("infection-betrayal-points", m_betrayal_points & 31, 5);
    packet->write_integer("infection-last-man-bonus-points", m_last_man_bonus_points & 31, 5);
    m_zombie_traits.encode(packet);
    m_first_zombie_traits.encode(packet);
    m_safe_haven_defender_traits.encode(packet);
    m_last_human_traits.encode(packet);
}

static __forceinline void game_engine_infection_traits_copy_limited(
    unsigned char *destination, unsigned long value, unsigned long limit, unsigned char fallback)
{
    if (value <= limit)
        *destination = value;
    else
        *destination = fallback;
}

static __forceinline long infection_read_signed5(c_bitstream *packet)
{
    unsigned long value = packet->read_integer("infection-points", 5);
    if (value & 16)
        value |= -32;
    return value;
}

// @address 0x27aff8 ?decode@c_game_engine_infection_variant@@UAAXPAVc_bitstream@@@Z
void c_game_engine_infection_variant::decode(c_bitstream *packet)
{
    initialize();
    c_game_engine_base_variant::decode(packet);
    if (packet->read_bool("infection-respawn-on-haven-move"))
        m_flags_byte |= 1;
    else
        m_flags_byte &= ~1;
    game_engine_infection_traits_copy_limited((unsigned char *)&m_safe_havens, packet->read_integer("infection-safe-havens", 2), 2, 0);
    game_engine_infection_traits_copy_limited((unsigned char *)&m_next_zombie, packet->read_integer("infection-next-zombie", 2), 3, 0);
    game_engine_infection_traits_copy_limited((unsigned char *)&m_initial_zombie_count, packet->read_integer("infection-initial-zombie-count", 5), 16, 2);
    short time = (short)packet->read_integer("infection-safe-haven-movement-time", 7);
    if (time < 0 || time > 120)
        time = 30;
    m_safe_haven_movement_time = time;
    signed char value = infection_read_signed5(packet);
    if (value < -10 || value > 10)
        value = 1;
    m_zombie_kill_points = value;
    value = infection_read_signed5(packet);
    if (value >= -10 && value <= 10)
        m_infection_points = value;
    else
        m_infection_points = 0;
    value = infection_read_signed5(packet);
    if (value >= -10 && value <= 10)
        m_safe_haven_arrival_points = value;
    else
        m_safe_haven_arrival_points = 0;
    value = infection_read_signed5(packet);
    if (value >= -10 && value <= 10)
        m_suicide_points = value;
    else
        m_suicide_points = -1;
    value = infection_read_signed5(packet);
    if (value >= -10 && value <= 10)
        m_betrayal_points = value;
    else
        m_betrayal_points = -1;
    value = infection_read_signed5(packet);
    if (value >= -10 && value <= 10)
        m_last_man_bonus_points = value;
    else
        m_last_man_bonus_points = 0;
    m_zombie_traits.decode(packet);
    m_first_zombie_traits.decode(packet);
    m_safe_haven_defender_traits.decode(packet);
    m_last_human_traits.decode(packet);
}

// @address 0x40d2c k_ctf_touch_return_times
// @rdata 0x82040d2c..0x82040d40
const short k_ctf_touch_return_times[] = { -1, 0, 5, 10, 15, 20, 30, 45, 60, 0 };
// @rdata-end
// @address 0x40d40 k_game_variant_score_time_values

static __forceinline void game_engine_ctf_set_enum(signed char &field, long value, long maximum, long fallback)
{
    if (value >= 0 && value <= maximum)
        field = (signed char)value;
    else
        field = (signed char)fallback;
}

static __forceinline void game_engine_ctf_set_range(short &field, short value, short maximum, short fallback)
{
    if (value >= 0 && value <= maximum)
        field = value;
    else
        field = fallback;
}

// @address 0x27a350 ?set@c_game_engine_ctf_variant@@QAAXPBUs_game_engine_ctf_variant_definition@@@Z
void c_game_engine_ctf_variant::set(const s_game_engine_ctf_variant_definition *definition)
{
    game_engine_base_variant_set(this, definition, true);
    m_miscellaneous_options.m_flags.set(c_game_engine_miscellaneous_options::_game_engine_miscellaneous_option_teams_enabled, true);
    game_engine_ctf_set_enum(m_home_flag_waypoint.m_storage, definition->home_flag_waypoint, 3, 1);
    game_engine_ctf_set_enum(m_game_type.m_storage, definition->game_type, 2, 0);
    game_engine_ctf_set_enum(m_respawn.m_storage, definition->respawn, 3, 0);
    game_engine_ctf_set_range(m_score_to_win, definition->score_to_win, 50, 5);
    game_engine_ctf_set_range(m_flag_reset_time, definition->flag_reset_time, 300, 30);
    m_touch_return_time = k_ctf_touch_return_times[definition->touch_return_time];
    short sudden_death_time = k_game_variant_score_time_values[definition->sudden_death_time];
    if (sudden_death_time >= -1 && sudden_death_time <= 300)
        m_sudden_death_time = sudden_death_time;
    else
        m_sudden_death_time = 0;
    if (m_game_type == _game_type_multi_flag && (definition->flags & 1))
        m_flags.set(_flag_at_home_to_score_bit, true);
    else
        m_flags.set(_flag_at_home_to_score_bit, false);
    m_carrier_player_traits.set(game_engine_settings_player_traits_get_by_name(definition->carrier_player_traits), true);
}
