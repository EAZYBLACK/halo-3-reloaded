// blamlibxbox/game_engine_ctf_traits.obj: from the records 0x268758 0x268930 0x268a10 0x268c78 0x268da0 0x2690b8 0x269180 0x269320
// @flags /TP /O2 /Oc
#include "cseries/cseries_wrapped.h"
#include "game/game_types.h"
#include "game/player_traits.h"
#include "memory/bitstream.h"
#include "game/game_engine_ctf_variant.h"
// @address 0x279d48 ?encode@c_game_engine_oddball_variant@@UBAXPAVc_bitstream@@@Z
// @address 0x279e28 ?decode@c_game_engine_oddball_variant@@UAAXPAVc_bitstream@@@Z
// @address 0x27a4d0 ?encode@c_game_engine_ctf_variant@@UBAXPAVc_bitstream@@@Z
// @address 0x27a598 ?decode@c_game_engine_ctf_variant@@UAAXPAVc_bitstream@@@Z
// @address 0x27a738 ?custom_team_score_stats@c_game_engine_ctf_variant@@UBAXJJJ@Z
#include "game/game_engine_group.h"
#include "game/game_results_types.h"
#include "game/game_results.h"

#include "game/game_engine_base_variant.h"
#include "game/game_engine_player_traits.h"
#include "game/game_engine_oddball_variant.h"
#include "game/game_engine_oddball_definition.h"

#include "game/game_engine_traits.h"

#include "game/game_engine_ctf_variant_copy.h"
#include "cseries/cseries.h"

// @address 0x279b70 ?set@c_game_engine_oddball_variant@@QAAXPBUs_game_engine_oddball_variant_definition@@@Z
void c_game_engine_oddball_variant::set(const s_game_engine_oddball_variant_definition *definition)
{
    int team_scoring_setting;
    short signed_score_to_win;
    short carrying_points_value;
    short carrying_points;
    unsigned char kill_points_byte;
    signed char kill_points;
    unsigned char ball_kill_points_byte;
    signed char ball_kill_points;
    unsigned char carrier_kill_points_byte;
    signed char carrier_kill_points;
    unsigned char ball_count_byte;
    signed char ball_count;
    short signed_ball_spawn_delay;
    short signed_ball_inactive_respawn_delay;
    int flags_after_first_option;
    int flags_after_second_option;
    unsigned short score_to_win;
    unsigned short ball_spawn_delay;
    unsigned short ball_inactive_respawn_delay;
    game_engine_base_variant_set(this, definition, _game_engine_type_oddball);
    team_scoring_setting = ((short)definition->team_scoring);
    if (!(((unsigned int)team_scoring_setting > _team_scoring_method_custom))) {
        m_team_scoring_method = team_scoring_setting;
    } else {
        m_team_scoring_method = _team_scoring_method_sum;
    }
    if (!(((unsigned int)(definition->flags & FLAG(_auto_ball_pickup_bit)) == 0))) {
        flags_after_first_option = (m_flags.m_storage | FLAG(_auto_ball_pickup_bit));
    } else {
        flags_after_first_option = (m_flags.m_storage & -2);
    }
    // match: 0x279b70: retain the intermediate flag store; removing volatile shortens the function by 4 bytes.
    static_cast<volatile unsigned long &>(m_flags.m_storage) = flags_after_first_option;
    if (!((((unsigned char)(((unsigned int)definition->flags >> _ball_effect_enabled_bit) & 1)) == 0))) {
        flags_after_second_option = (m_flags.m_storage | FLAG(_ball_effect_enabled_bit));
    } else {
        flags_after_second_option = (m_flags.m_storage & -3);
    }
    m_flags.m_storage = flags_after_second_option;
    score_to_win = definition->score_to_win;
    signed_score_to_win = ((short)score_to_win);
    if (signed_score_to_win < -1 || signed_score_to_win > 0x3e8)
        score_to_win = 200;
    m_score_to_win = score_to_win;
    carrying_points_value = ((signed char)definition->carrying_points);
    carrying_points = carrying_points_value;
    if (carrying_points >= -10 && carrying_points <= 10)
    {
        m_carrying_points = carrying_points_value;
    }
    else
    {
        m_carrying_points = 1;
    }
    kill_points_byte = definition->kill_points;
    kill_points = ((signed char)kill_points_byte);
    if (kill_points >= -10 && kill_points <= 10)
    {
        m_kill_points = kill_points_byte;
    }
    else
    {
        m_kill_points = 0;
    }
    ball_kill_points_byte = definition->ball_kill_points;
    ball_kill_points = ((signed char)ball_kill_points_byte);
    if (ball_kill_points >= -10 && ball_kill_points <= 10)
    {
        m_ball_kill_points = ball_kill_points_byte;
    }
    else
    {
        m_ball_kill_points = 0;
    }
    carrier_kill_points_byte = definition->carrier_kill_points;
    carrier_kill_points = ((signed char)carrier_kill_points_byte);
    if (carrier_kill_points >= -10 && carrier_kill_points <= 10)
    {
        m_carrier_kill_points = carrier_kill_points_byte;
    }
    else
    {
        m_carrier_kill_points = 0;
    }
    ball_count_byte = definition->ball_count;
    ball_count = ((signed char)ball_count_byte);
    if (ball_count >= 1 && ball_count <= 3)
    {
        m_ball_count = ball_count_byte;
    }
    else
    {
        m_ball_count = 1;
    }
    ball_spawn_delay = definition->ball_spawn_delay;
    signed_ball_spawn_delay = ((short)ball_spawn_delay);
    if (signed_ball_spawn_delay < 0 || signed_ball_spawn_delay > 120)
        ball_spawn_delay = 5;
    m_ball_spawn_delay = ball_spawn_delay;
    ball_inactive_respawn_delay = definition->ball_inactive_respawn_delay;
    signed_ball_inactive_respawn_delay = ((short)ball_inactive_respawn_delay);
    if (signed_ball_inactive_respawn_delay < 0 || signed_ball_inactive_respawn_delay > 120)
        ball_inactive_respawn_delay = 30;
    m_ball_inactive_respawn_delay = ball_inactive_respawn_delay;
    m_carrier_player_traits.set(game_engine_settings_player_traits_get_by_name(definition->carrier_player_traits), 1);
    return;
}

void c_game_engine_oddball_variant::encode(c_bitstream *packet) const
{
    c_game_engine_base_variant::encode(packet);
    packet->write_bool("oddball-auto-ball-pickup", (this->m_flags.m_storage & FLAG(_auto_ball_pickup_bit)));
    packet->write_bool("oddball-ball-effect-enabled", ((unsigned char)(((unsigned int)this->m_flags.m_storage >> _ball_effect_enabled_bit) & 1)));
    packet->write_integer("oddball-score-to-win", (this->m_score_to_win & 0x7ff), 11);
    packet->write_integer("oddball-carrying-points", (this->m_carrying_points & 31), 5);
    packet->write_integer("oddball-kill-points", (this->m_kill_points & 31), 5);
    packet->write_integer("oddball-ball-kill-points", (this->m_ball_kill_points & 31), 5);
    packet->write_integer("oddball-carrier-kill-points", (this->m_carrier_kill_points & 31), 5);
    packet->write_integer("oddball-ball-count", ((signed char)this->m_ball_count), 2);
    packet->write_integer("oddball-ball-spawn-delay", this->m_ball_spawn_delay, 7);
    packet->write_integer("oddball-ball-inactive-respawn-delay", this->m_ball_inactive_respawn_delay, 7);
    this->m_carrier_player_traits.encode(packet);
    return;
}

void c_game_engine_oddball_variant::decode(c_bitstream *packet)
{
    unsigned char first_flag_enabled;
    unsigned char second_flag_enabled;
    short decoded_carrying_points;
    short checked_carrying_points;
    signed char decoded_kill_points;
    signed char checked_kill_points;
    signed char decoded_ball_kill_points;
    signed char checked_ball_kill_points;
    signed char decoded_carrier_kill_points;
    signed char checked_carrier_kill_points;
    unsigned char decoded_ball_count;
    signed char checked_ball_count;
    short checked_ball_spawn_delay;
    short checked_ball_inactive_respawn_delay;
    int score_to_win_bits;
    int carrying_points_bits;
    int kill_points_bits;
    int ball_kill_points_bits;
    int carrier_kill_points_bits;
    int decoded_first_flags;
    int decoded_second_flags;
    short decoded_score_to_win;
    unsigned short decoded_ball_spawn_delay;
    unsigned short decoded_ball_inactive_respawn_delay;
    initialize();
    c_game_engine_base_variant::decode(packet);
    first_flag_enabled = ((unsigned char)packet->read_bool("oddball-auto-ball-pickup"));
    if (!((((unsigned char)first_flag_enabled) == 0))) {
        decoded_first_flags = (this->m_flags.m_storage | FLAG(_auto_ball_pickup_bit));
    } else {
        decoded_first_flags = (this->m_flags.m_storage & -2);
    }
    this->m_flags.m_storage = decoded_first_flags;
    second_flag_enabled = ((unsigned char)packet->read_bool("oddball-ball-effect-enabled"));
    if (!((((unsigned char)second_flag_enabled) == 0))) {
        decoded_second_flags = (this->m_flags.m_storage | FLAG(_ball_effect_enabled_bit));
    } else {
        decoded_second_flags = (this->m_flags.m_storage & -3);
    }
    this->m_flags.m_storage = decoded_second_flags;
    score_to_win_bits = ((int)packet->read_integer("oddball-score-to-win", 11));
    if (!(((unsigned int)(score_to_win_bits & 0x400) == 0))) {
        score_to_win_bits = (score_to_win_bits | -0x800);
    }
    decoded_score_to_win = ((short)score_to_win_bits);
    if (decoded_score_to_win < -1 || decoded_score_to_win > 0x3e8)
        decoded_score_to_win = 200;
    this->m_score_to_win = decoded_score_to_win;
    carrying_points_bits = ((int)packet->read_integer("oddball-carrying-points", 5));
    if (!(((unsigned int)(carrying_points_bits & 16) == 0))) {
        carrying_points_bits = (carrying_points_bits | -32);
    }
    decoded_carrying_points = ((short)carrying_points_bits);
    checked_carrying_points = decoded_carrying_points;
    if (checked_carrying_points >= -10 && checked_carrying_points <= 10)
    {
        this->m_carrying_points = decoded_carrying_points;
    }
    else
    {
        this->m_carrying_points = 1;
    }
    kill_points_bits = ((int)packet->read_integer("oddball-kill-points", 5));
    if (!(((unsigned int)(kill_points_bits & 16) == 0))) {
        kill_points_bits = (kill_points_bits | -32);
    }
    decoded_kill_points = ((signed char)kill_points_bits);
    checked_kill_points = decoded_kill_points;
    if (checked_kill_points >= -10 && checked_kill_points <= 10)
    {
        this->m_kill_points = decoded_kill_points;
    }
    else
    {
        this->m_kill_points = 0;
    }
    ball_kill_points_bits = ((int)packet->read_integer("oddball-ball-kill-points", 5));
    if (!(((unsigned int)(ball_kill_points_bits & 16) == 0))) {
        ball_kill_points_bits = (ball_kill_points_bits | -32);
    }
    decoded_ball_kill_points = ((signed char)ball_kill_points_bits);
    checked_ball_kill_points = decoded_ball_kill_points;
    if (checked_ball_kill_points >= -10 && checked_ball_kill_points <= 10)
    {
        this->m_ball_kill_points = decoded_ball_kill_points;
    }
    else
    {
        this->m_ball_kill_points = 0;
    }
    carrier_kill_points_bits = ((int)packet->read_integer("oddball-carrier-kill-points", 5));
    if (!(((unsigned int)(carrier_kill_points_bits & 16) == 0))) {
        carrier_kill_points_bits = (carrier_kill_points_bits | -32);
    }
    decoded_carrier_kill_points = ((signed char)carrier_kill_points_bits);
    checked_carrier_kill_points = decoded_carrier_kill_points;
    if (checked_carrier_kill_points >= -10 && checked_carrier_kill_points <= 10)
    {
        this->m_carrier_kill_points = decoded_carrier_kill_points;
    }
    else
    {
        this->m_carrier_kill_points = 0;
    }
    decoded_ball_count = ((unsigned char)((int)packet->read_integer("oddball-ball-count", 2)));
    checked_ball_count = ((signed char)decoded_ball_count);
    if (checked_ball_count >= 1 && checked_ball_count <= 3)
    {
        this->m_ball_count = decoded_ball_count;
    }
    else
    {
        this->m_ball_count = 1;
    }
    decoded_ball_spawn_delay = ((unsigned short)((int)packet->read_integer("oddball-ball-spawn-delay", 7)));
    checked_ball_spawn_delay = ((short)decoded_ball_spawn_delay);
    if (checked_ball_spawn_delay < 0 || checked_ball_spawn_delay > 120)
        decoded_ball_spawn_delay = 5;
    this->m_ball_spawn_delay = decoded_ball_spawn_delay;
    decoded_ball_inactive_respawn_delay = ((unsigned short)((int)packet->read_integer("oddball-ball-inactive-respawn-delay", 7)));
    checked_ball_inactive_respawn_delay = ((short)decoded_ball_inactive_respawn_delay);
    if (checked_ball_inactive_respawn_delay < 0 || checked_ball_inactive_respawn_delay > 120)
        decoded_ball_inactive_respawn_delay = 30;
    this->m_ball_inactive_respawn_delay = decoded_ball_inactive_respawn_delay;
    this->m_carrier_player_traits.decode(packet);
    return;
}

// @address 0x27a090 ?initialize@c_game_engine_ctf_variant@@UAAXXZ
void c_game_engine_ctf_variant::initialize()
{
    this->c_game_engine_base_variant::initialize();
    m_miscellaneous_options.set_teams_enabled(true);
    m_flags.clear();
    m_flags.set(_flag_at_home_to_score_bit, false);
    m_home_flag_waypoint = _home_flag_waypoint_when_not_carried_by_enemy;
    m_game_type = _game_type_multi_flag;
    m_respawn = _respawn_normal;
    m_score_to_win = 5;
    m_sudden_death_time = 0;
    m_flag_reset_time = 30;
    m_touch_return_time = 5;
    m_carrier_player_traits.clear();
}

// @address 0x27a1b8 ?validate@c_game_engine_ctf_variant@@UAAXXZ
void c_game_engine_ctf_variant::validate()
{
    c_game_engine_ctf_variant validated;
    game_engine_ctf_variant_copy(&validated, this);
    game_engine_ctf_variant_copy(this, &validated);
}

void c_game_engine_ctf_variant::encode(c_bitstream *packet) const
{
    c_game_engine_base_variant::encode(packet);
    packet->write_bool("ctf-flag-at-home-to-score", m_flags.test(_flag_at_home_to_score_bit));
    packet->write_integer("ctf-home-flag-waypoint", m_home_flag_waypoint, 2);
    packet->write_integer("ctf-game-type", m_game_type, 2);
    packet->write_integer("ctf-respawn", m_respawn, 2);
    packet->write_integer("ctf-score-to-win", m_score_to_win, 6);
    packet->write_integer("ctf-sudden-death-time", m_sudden_death_time & 0x1ff, 9);
    packet->write_integer("ctf-flag-reset-time", m_flag_reset_time, 9);
    packet->write_integer("ctf-touch-return-time", m_touch_return_time & 63, 6);
    m_carrier_player_traits.encode(packet);
}

void c_game_engine_ctf_variant::custom_team_score_stats(long team_index, long old_score, long new_score) const
{
    game_results_statistic_increment(-1, (e_game_team)team_index,
        _game_results_statistic_ctf_flag_scores, new_score - old_score);
}

void c_game_engine_ctf_variant::decode(c_bitstream *packet)
{
    initialize();
    c_game_engine_base_variant::decode(packet);
    if (packet->read_bool("ctf-flag-at-home-to-score"))
    {
        m_flags.set(_flag_at_home_to_score_bit, true);
    }
    else
    {
        m_flags.set(_flag_at_home_to_score_bit, false);
    }
    unsigned long option_a = packet->read_integer("ctf-home-flag-waypoint", 2);
    if (option_a <= _home_flag_waypoint_always)
    {
        m_home_flag_waypoint = (e_ctf_home_flag_waypoint_settings)((signed char)option_a);
    }
    else
    {
        m_home_flag_waypoint = _home_flag_waypoint_when_not_carried_by_enemy;
    }
    unsigned long option_b = packet->read_integer("ctf-game-type", 2);
    if (option_b <= _game_type_neutral_flag)
    {
        m_game_type = (e_ctf_game_type_settings)((signed char)option_b);
    }
    else
    {
        m_game_type = _game_type_multi_flag;
    }
    unsigned long option_c = packet->read_integer("ctf-respawn", 2);
    if (option_c <= _respawn_on_any_capture)
    {
        m_respawn = (e_ctf_respawn_settings)((signed char)option_c);
    }
    else
    {
        m_respawn = _respawn_normal;
    }
    short option_f = (short)packet->read_integer("ctf-score-to-win", 6);
    if (option_f < 0 || option_f > 50)
    {
        option_f = 5;
    }
    m_score_to_win = option_f;
    long option_e_bits = packet->read_integer("ctf-sudden-death-time", 9);
    if ((option_e_bits & 0x100u) != 0)
    {
        option_e_bits |= -0x200;
    }
    short option_e = (short)option_e_bits;
    if (option_e < -1 || option_e > 300)
    {
        m_sudden_death_time = 0;
    }
    else
    {
        m_sudden_death_time = option_e;
    }
    short option_g = (short)packet->read_integer("ctf-flag-reset-time", 9);
    if (option_g < 0 || option_g > 300)
    {
        option_g = 30;
    }
    m_flag_reset_time = option_g;
    long option_d = packet->read_integer("ctf-touch-return-time", 6);
    if ((option_d & 32u) != 0)
    {
        option_d |= -64;
    }
    m_touch_return_time = (unsigned short)option_d;
    m_carrier_player_traits.decode(packet);
}
