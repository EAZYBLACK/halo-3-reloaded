// blamlibxbox/game_engine_traits.obj: from the records 0x244238 0x2454a8 0x263fb8 0x264088 0x264120 0x264280 0x264418 0x264500 0x2645f0 0x2648f8 0x264a40 0x264bc0 0x264c58 0x264cd0 0x264d40 0x264dc8 0x265048 0x2655f0 0x265748
// @flags /TP /O2 /Oc
#include "cseries/cseries_wrapped.h"
#include "memory/bitstream.h"
#include "cseries/bit_operations.h"
#include "game/game_types.h"
#include "game/player_traits.h"
#include "game/map_variant.h"
#include <string.h>
#include "tag_files/tag_types.h"
#include "game/multiplayer_definitions.h"
#include "game/game_engine.h"
#include "game/game_engine_group.h"
#include "game/game_engine_traits.h"
#include "game/game_engine_base_variant.h"
#include "game/game_engine_sandbox_variant.h"
#include "game/universal_types.h"
#include "game/weapon_set_types.h"
#include "game/game_results_statistic_types.h"
#include "game/game_results_statistic_globals.h"
#include "game/game_engine_variant_definitions.h"
#include "saved_games/saved_game_file_types.h"
#include "memory/static_arrays.h"
#include "game/game_results.h"
#include "main/main_game.h"
#include "game/game_engine_traits_externs.h"
#include "networking/network_game_definitions.h"
#include "game/player_configuration.h"
#include "game/game_results_incremental_update.h"
struct s_multiplayer_weapon_set;
// @address 0x1f9ca8 saved_game_item_metadata_decode
// @address 0x232190 ?read_bit_internal@c_bitstream@@AAA_NXZ
// @address 0x2322b0 ?read_value_internal@c_bitstream@@AAAKJ@Z
// @address 0x2782f8 ?decode@c_player_traits@@QAAXPAVc_bitstream@@@Z
// @address 0x276498 ?decode@c_game_engine_base_variant@@UAAXPAVc_bitstream@@@Z
// @address 0x276b98 game_engine_base_variant_set
// @address 0x1f8a40 ?game_engine_index_to_saved_game_file_type@@YA?AW4e_saved_game_file_type@@W4e_game_engine_type@@@Z
// @address 0x275570 game_engine_respawn_options_copy
// @address 0x275868 ?set@c_game_engine_social_options@@QAAXPBUs_game_engine_social_options_definition@@@Z
// @address 0x275950 game_engine_social_options_copy
// @address 0x275d48 game_engine_map_override_options_copy
// @address 0x276010 ?get_weapon_set@c_game_engine_map_override_options@@QBAJXZ
// @address 0x2760a8 ?set_weapon_set_absolute_index@c_game_engine_map_override_options@@QAAXF@Z
// @address 0x277ea0 ?set@c_player_traits@@QAAXPBV1@_N@Z
// @address 0x277f98 ?set@c_player_traits@@QAAXPBUs_game_engine_player_traits@@_N@Z
// @address 0x2d1a88 ?game_engine_settings_player_traits_get_by_name@@YAPBUs_game_engine_player_traits@@J@Z

struct s_game_engine_sandbox_variant_definition {
    char base[56];
    unsigned long flags;
    short edit_mode;
    short respawn_time;
    long player_traits;
};
// @address 0x275408 ?set@c_game_engine_miscellaneous_options@@QAAXPBUs_game_engine_miscellaneous_options_definition@@@Z
void c_game_engine_miscellaneous_options::set(const s_game_engine_miscellaneous_options_definition *definition)
{
    m_flags.set(_teams_enabled_bit, (definition->flags & FLAG(_teams_enabled_bit)) != 0);
    m_flags.set(_round_reset_players_bit, definition->round_reset == _reset_players_only || definition->round_reset == _reset_everything);
    m_flags.set(_round_reset_map_bit, definition->round_reset == _reset_everything);
    set_round_time_limit_minutes(definition->round_time_limit_minutes);
    set_round_limit(definition->round_limit);
    set_early_victory_win_count(definition->early_victory_win_count);
}

struct s_game_engine_player_traits;

// @address 0x2754d8 ?initialize@c_game_engine_respawn_options@@QAAXXZ
void c_game_engine_respawn_options::initialize()
{
    m_flags.m_storage = 0;
    m_flags.set(_inherit_respawn_time_bit, false);
    m_flags.set(_respawn_with_teammate_bit, false);
    m_flags.set(_respawn_at_location_bit, false);
    m_flags.set(_respawn_on_kills_bit, false);
    m_lives_per_round = 0;
    m_team_lives_per_round = 0;
    m_respawn_time_seconds = 5;
    m_suicide_penalty_seconds = 5;
    m_betrayal_penalty_seconds = 5;
    m_respawn_growth_seconds = 0;
    m_respawn_player_traits_duration_seconds = 5;
    m_respawn_player_traits.clear();
}

static __forceinline void game_engine_traits_copy_flag(unsigned char *destination, const unsigned char *source, int bit)
{
    if ((*source & (1 << bit)) != 0)
        *destination = *destination | (1 << bit);
    else
        *destination = *destination & ~(1 << bit);
}
static __forceinline void game_engine_traits_copy_limited(unsigned char *destination, unsigned char value, unsigned char limit, unsigned char fallback)
{
    if (value <= limit)
        *destination = value;
    else
        *destination = fallback;
}
extern "C" void game_engine_respawn_options_copy(unsigned char *destination, const unsigned char *source)
{
    game_engine_traits_copy_flag(destination, source, c_game_engine_respawn_options::_inherit_respawn_time_bit);
    game_engine_traits_copy_flag(destination, source, c_game_engine_respawn_options::_respawn_with_teammate_bit);
    game_engine_traits_copy_flag(destination, source, c_game_engine_respawn_options::_respawn_at_location_bit);
    game_engine_traits_copy_flag(destination, source, c_game_engine_respawn_options::_respawn_on_kills_bit);
    game_engine_traits_copy_limited(destination + 1, source[1], 50, 0);
    game_engine_traits_copy_limited(destination + 2, source[2], 100, 0);
    game_engine_traits_copy_limited(destination + 3, source[3], 240, 5);
    game_engine_traits_copy_limited(destination + 4, source[4], 240, 5);
    game_engine_traits_copy_limited(destination + 5, source[5], 240, 5);
    game_engine_traits_copy_limited(destination + 6, source[6], 15, 0);
    game_engine_traits_copy_limited(destination + 7, source[7], 60, 5);
    ((c_game_engine_respawn_options *)destination)->m_respawn_player_traits.set(&((const c_game_engine_respawn_options *)source)->m_respawn_player_traits,
        true);
}
static __forceinline bool respawn_definition_flag(unsigned short flags, long bit)
{
    unsigned char result = (flags >> bit) & 1;
    return result;
}
// @address 0x2756d0 ?set@c_game_engine_respawn_options@@QAAXPBUs_game_engine_respawn_options_definition@@@Z
void c_game_engine_respawn_options::set(const s_game_engine_respawn_options_definition *definition)
{
    m_flags.set(_inherit_respawn_time_bit, (definition->flags & FLAG(_inherit_respawn_time_bit)) != 0);
    m_flags.set(_respawn_with_teammate_bit, respawn_definition_flag(definition->flags, _respawn_with_teammate_bit));
    m_flags.set(_respawn_at_location_bit, respawn_definition_flag(definition->flags, _respawn_at_location_bit));
    m_flags.set(_respawn_on_kills_bit, respawn_definition_flag(definition->flags, _respawn_on_kills_bit));
    game_engine_traits_copy_limited(&m_lives_per_round, definition->lives_per_round, 50, 0);
    game_engine_traits_copy_limited(&m_team_lives_per_round, definition->team_lives_per_round, 100, 0);
    game_engine_traits_copy_limited(&m_respawn_time_seconds, definition->respawn_time_seconds, 240, 5);
    game_engine_traits_copy_limited(&m_suicide_penalty_seconds, definition->suicide_penalty_seconds, 240, 5);
    game_engine_traits_copy_limited(&m_betrayal_penalty_seconds, definition->betrayal_penalty_seconds, 240, 5);
    game_engine_traits_copy_limited(&m_respawn_growth_seconds, definition->respawn_growth_seconds, 15, 0);
    game_engine_traits_copy_limited(&m_respawn_player_traits_duration_seconds, definition->respawn_player_traits_duration_seconds, 60, 5);
    const s_game_engine_player_traits *traits = game_engine_settings_player_traits_get_by_name(definition->respawn_player_traits_name);
    m_respawn_player_traits.set(traits, true);
}

void c_game_engine_social_options::set(const s_game_engine_social_options_definition *definition)
{
    long chat_setting = definition->chat_setting;
    if ((unsigned long)chat_setting <= 2)
        m_team_change_setting = (e_team_changing_type)chat_setting;
    m_flags.set(_friendly_fire_enabled_bit, definition->flags.test(_friendly_fire_enabled_bit));
    m_flags.set(_betrayal_booting_enabled_bit, definition->flags.test(_betrayal_booting_enabled_bit));
    m_flags.set(_enemy_voice_enabled_bit, definition->flags.test(_enemy_voice_enabled_bit));
    m_flags.set(_open_channel_voice_enabled_bit, definition->flags.test(_open_channel_voice_enabled_bit));
    m_flags.set(_dead_player_voice_enabled_bit, definition->flags.test(_dead_player_voice_enabled_bit));
}

void game_engine_social_options_copy(short *destination, const long *source)
{
    if (bit_test(*source, 3))
        destination[0] |= FLAG(c_game_engine_social_options::_friendly_fire_enabled_bit);
    else
        destination[0] &= ~FLAG(c_game_engine_social_options::_friendly_fire_enabled_bit);
    if (bit_test(*source, 4))
        destination[0] |= FLAG(c_game_engine_social_options::_betrayal_booting_enabled_bit);
    else
        destination[0] &= ~FLAG(c_game_engine_social_options::_betrayal_booting_enabled_bit);
    if (bit_test(*source, 5))
        destination[0] |= FLAG(c_game_engine_social_options::_enemy_voice_enabled_bit);
    else
        destination[0] &= ~FLAG(c_game_engine_social_options::_enemy_voice_enabled_bit);
    if (bit_test(*source, 6))
        destination[0] |= FLAG(c_game_engine_social_options::_open_channel_voice_enabled_bit);
    else
        destination[0] &= ~FLAG(c_game_engine_social_options::_open_channel_voice_enabled_bit);
    if (bit_test(*source, 7))
        destination[0] |= FLAG(c_game_engine_social_options::_dead_player_voice_enabled_bit);
    else
        destination[0] &= ~FLAG(c_game_engine_social_options::_dead_player_voice_enabled_bit);
    if (*source & 4)
        destination[1] = 2;
    else
        destination[1] = (short)(((unsigned long)*source >> 1) & 1);
}

static long weapon_set_name(short absolute_index, long fallback)
{
    long name = fallback;
    if (absolute_index == -2) {
        name = _string_id_game_engine__random;
    } else {
        s_multiplayer_universal_globals_definition *universal = (s_multiplayer_universal_globals_definition *)scenario_multiplayer_globals_try_and_get_universal_data();
        if (universal != 0 && absolute_index >= 0 && absolute_index < universal->weapon_set_count) {
            s_weapon_set *entry = &universal->weapon_sets[absolute_index];
            if (entry != 0)
                name = entry->weapon_set_name;
        }
    }
    return name;
}

// @address 0x275a40 ?initialize@c_game_engine_map_override_options@@QAAXXZ
void c_game_engine_map_override_options::initialize()
{
    m_flags.m_storage = 0;
    m_flags.set(_grenades_on_map_bit, true);
    m_flags.set(_indestructible_vehicles_bit, false);
    m_player_traits.clear();
    m_weapon_set_absolute_index = -1;
    m_vehicle_set_absolute_index = -1;
    m_red_powerup_traits.clear();
    m_blue_powerup_traits.clear();
    m_yellow_powerup_traits.clear();
    m_red_powerup_duration_seconds = 5;
    m_blue_powerup_duration_seconds = 30;
    m_yellow_powerup_duration_seconds = 30;
    m_padding = 0;
}

static __forceinline void game_engine_traits_set_red(unsigned char *dst, unsigned char seconds) {
    if (seconds <= 120 || seconds == 0) { *dst = seconds; } else { *dst = 5; }
}
static __forceinline int game_engine_traits_valid(unsigned char seconds) { return seconds <= 120 || seconds == 0; }
static __forceinline void game_engine_traits_set_blue(unsigned char *dst, unsigned char seconds) {
    if (game_engine_traits_valid(seconds)) { *dst = seconds; } else { *dst = 30; }
}
static __forceinline void game_engine_traits_set_yellow(unsigned char *dst, unsigned char seconds) {
    if (game_engine_traits_valid(seconds)) { *dst = seconds; dst[1] = 0; } else { *dst = 30; dst[1] = 0; }
}

void game_engine_map_override_options_copy(
    c_game_engine_map_override_options *destination, const c_game_engine_map_override_options *source)
{
    destination->m_flags.set(c_game_engine_map_override_options::_grenades_on_map_bit,
        bit_test(source->m_flags.m_storage, c_game_engine_map_override_options::_grenades_on_map_bit));
    destination->m_flags.set(c_game_engine_map_override_options::_indestructible_vehicles_bit,
        bit_test(source->m_flags.m_storage, c_game_engine_map_override_options::_indestructible_vehicles_bit));
    destination->m_player_traits.set(&source->m_player_traits, true);
    destination->set_weapon_set_absolute_index(source->m_weapon_set_absolute_index);
    destination->set_vehicle_set_absolute_index(source->m_vehicle_set_absolute_index);
    destination->m_red_powerup_traits.set(&source->m_red_powerup_traits, true);
    destination->m_blue_powerup_traits.set(&source->m_blue_powerup_traits, true);
    destination->m_yellow_powerup_traits.set(&source->m_yellow_powerup_traits, true);
    game_engine_traits_set_red(&destination->m_red_powerup_duration_seconds, source->m_red_powerup_duration_seconds);
    game_engine_traits_set_blue(&destination->m_blue_powerup_duration_seconds, source->m_blue_powerup_duration_seconds);
    game_engine_traits_set_yellow(&destination->m_yellow_powerup_duration_seconds, source->m_yellow_powerup_duration_seconds);
}

// @address 0x275e90 ?set@c_game_engine_map_override_options@@QAAXPBUs_game_engine_map_override_options_definition@@@Z
void c_game_engine_map_override_options::set(const s_game_engine_map_override_options_definition *definition)
{
    m_flags.set(_grenades_on_map_bit, (definition->flags & FLAG(_grenades_on_map_bit)) != 0);
    m_flags.set(_indestructible_vehicles_bit, (definition->flags & FLAG(_indestructible_vehicles_bit)) != 0);
    m_player_traits.set(game_engine_settings_player_traits_get_by_name(definition->player_traits), true);
    set_weapon_set_absolute_index(multiplayer_universal_data_get_weapon_set_absolute_index_from_string_id(definition->weapon_set));
    set_vehicle_set_absolute_index(multiplayer_universal_data_get_vehicle_set_absolute_index_from_string_id(definition->vehicle_set));
    m_red_powerup_traits.set(game_engine_settings_player_traits_get_by_name(definition->red_powerup_traits), true);
    m_blue_powerup_traits.set(game_engine_settings_player_traits_get_by_name(definition->blue_powerup_traits), true);
    m_yellow_powerup_traits.set(game_engine_settings_player_traits_get_by_name(definition->yellow_powerup_traits), true);
    game_engine_traits_set_red(&m_red_powerup_duration_seconds, definition->red_powerup_duration_seconds);
    game_engine_traits_set_blue(&m_blue_powerup_duration_seconds, definition->blue_powerup_duration_seconds);
    game_engine_traits_set_yellow(&m_yellow_powerup_duration_seconds, definition->yellow_powerup_duration_seconds);
}

long c_game_engine_map_override_options::get_weapon_set() const
{
    return weapon_set_name(m_weapon_set_absolute_index, 1);
}

void c_game_engine_map_override_options::set_weapon_set_absolute_index(short weapon_set_absolute_index)
{
    if (weapon_set_absolute_index != -1 && weapon_set_absolute_index != -2 && main_game_globals.game_loaded_status == _game_loaded_status_map_loaded &&
        ::multiplayer_universal_data_weapon_set_try_and_get(weapon_set_absolute_index) == 0)
    {
        m_weapon_set_absolute_index = -1;
        return;
    }
    m_weapon_set_absolute_index = weapon_set_absolute_index;
}

// @address 0x276120 ?set_vehicle_set_absolute_index@c_game_engine_map_override_options@@QAAXF@Z
void c_game_engine_map_override_options::set_vehicle_set_absolute_index(short vehicle_set_absolute_index)
{
    if (vehicle_set_absolute_index == -1 || main_game_globals.game_loaded_status != _game_loaded_status_map_loaded || multiplayer_universal_data_vehicle_set_try_and_get(vehicle_set_absolute_index)) {
        m_vehicle_set_absolute_index = vehicle_set_absolute_index;
    } else {
        m_weapon_set_absolute_index = -1;
    }
}

// @address 0x276a40 ?set@c_game_engine_base_variant@@QAAXPBV1@@Z
void c_game_engine_base_variant::set(const c_game_engine_base_variant *variant)
{
    unsigned char round_time_limit_minutes;
    unsigned char round_limit;
    unsigned char early_victory_win_count;
    int team_scoring_method;
    game_engine_base_variant_set_metadata((s_game_engine_base_variant_metadata_view *)this, &variant->m_metadata);
    if (!(((unsigned int)(variant->m_flags.m_storage & FLAG(_built_in_variant_bit)) == 0))) {
        m_flags.m_storage = (m_flags.m_storage | FLAG(_built_in_variant_bit));
    } else {
        m_flags.m_storage = (m_flags.m_storage & -2);
    }
    if (!(((unsigned int)(variant->m_miscellaneous_options.m_flags.m_storage & FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit)) == 0))) {
        m_miscellaneous_options.m_flags.m_storage = (m_miscellaneous_options.m_flags.m_storage | FLAG(c_game_engine_miscellaneous_options::_teams_enabled_bit));
    } else {
        m_miscellaneous_options.m_flags.m_storage = (m_miscellaneous_options.m_flags.m_storage & -2);
    }
    if (!(((unsigned int)(variant->m_miscellaneous_options.m_flags.m_storage & FLAG(c_game_engine_miscellaneous_options::_round_reset_players_bit)) == 0))) {
        m_miscellaneous_options.m_flags.m_storage = (m_miscellaneous_options.m_flags.m_storage | FLAG(c_game_engine_miscellaneous_options::_round_reset_players_bit));
    } else {
        m_miscellaneous_options.m_flags.m_storage = (m_miscellaneous_options.m_flags.m_storage & 253);
    }
    if (!(((unsigned int)(variant->m_miscellaneous_options.m_flags.m_storage & FLAG(c_game_engine_miscellaneous_options::_round_reset_map_bit)) == 0))) {
        m_miscellaneous_options.m_flags.m_storage = (m_miscellaneous_options.m_flags.m_storage | FLAG(c_game_engine_miscellaneous_options::_round_reset_map_bit));
    } else {
        m_miscellaneous_options.m_flags.m_storage = (m_miscellaneous_options.m_flags.m_storage & 251);
    }
    round_time_limit_minutes = variant->m_miscellaneous_options.m_round_time_limit_minutes;
    if (!((round_time_limit_minutes <= 60))) {
        round_time_limit_minutes = 8;
    }
    m_miscellaneous_options.m_round_time_limit_minutes = round_time_limit_minutes;
    round_limit = variant->m_miscellaneous_options.m_round_limit;
    if (!((round_limit <= 10))) {
        round_limit = 1;
    }
    m_miscellaneous_options.m_round_limit = round_limit;
    early_victory_win_count = variant->m_miscellaneous_options.m_early_victory_win_count;
    if (!((early_victory_win_count <= 5))) {
        early_victory_win_count = 2;
    }
    m_miscellaneous_options.m_early_victory_win_count = early_victory_win_count;
    game_engine_respawn_options_copy((unsigned char *)&m_respawn_options, (const unsigned char *)&variant->m_respawn_options);
    m_social_options.set((const s_game_engine_social_options_definition *)&variant->m_social_options);
    game_engine_map_override_options_copy(&m_map_override_options, &variant->m_map_override_options);
    team_scoring_method = variant->m_team_scoring_method;
    if (!(((unsigned int)team_scoring_method <= _team_scoring_method_custom))) {
        team_scoring_method = _team_scoring_method_sum;
    }
    m_team_scoring_method = team_scoring_method;
    return;
}

void game_engine_base_variant_set(c_game_engine_base_variant *variant, const s_game_engine_base_variant_definition *definition, e_game_engine_type engine_type)
{
    c_static_wchar_string<1024> description;
    c_static_wchar_string<1024> name;
    name.get_buffer()[0] = 0;
    description.get_buffer()[0] = 0;
    game_engine_get_multiplayer_string(definition->name, (c_static_wchar_string_1024 *)&name);
    game_engine_get_multiplayer_string(definition->description, (c_static_wchar_string_1024 *)&description);
    saved_game_item_metadata_initialize(
        &variant->m_metadata, -1, game_engine_index_to_saved_game_file_type(engine_type), name.get_string(), description.get_string(), 0, 0x3bc);
    variant->m_metadata.game_engine_index = engine_type;
    variant->m_flags.set(_built_in_variant_bit, true);
    if (definition->miscellaneous_options.count() > 0) {
        variant->m_miscellaneous_options.set(definition->miscellaneous_options.begin());
    } else {
        variant->m_miscellaneous_options.m_flags.m_storage = 0;
        variant->m_miscellaneous_options.m_round_limit = 1;
        variant->m_miscellaneous_options.m_round_time_limit_minutes = 8;
        variant->m_miscellaneous_options.m_early_victory_win_count = 2;
    }
    if (definition->respawn_options.count() > 0)
        variant->m_respawn_options.set(definition->respawn_options.begin());
    else
        variant->m_respawn_options.initialize();
    if (definition->social_options.count() > 0) {
        game_engine_social_options_copy((short *)&variant->m_social_options, definition->social_options.begin());
    } else {
        variant->m_social_options.m_flags.m_storage = (FLAG(c_game_engine_social_options::_friendly_fire_enabled_bit) | FLAG(c_game_engine_social_options::_betrayal_booting_enabled_bit) | FLAG(c_game_engine_social_options::_enemy_voice_enabled_bit));
        variant->m_social_options.m_team_change_setting = _team_changing_enabled;
    }
    if (definition->map_override_options.count() > 0)
        variant->m_map_override_options.set(definition->map_override_options.begin());
    else
        variant->m_map_override_options.initialize();
    variant->m_team_scoring_method = _team_scoring_method_sum;
}

// @address 0x276190 ?initialize@c_game_engine_base_variant@@UAAXXZ
void c_game_engine_base_variant::initialize()
{
    memset(&m_metadata, 0, sizeof(m_metadata));
    m_miscellaneous_options.m_flags.m_storage = 0;
    m_miscellaneous_options.m_round_time_limit_minutes = 8;
    m_miscellaneous_options.m_round_limit = 1;
    m_miscellaneous_options.m_early_victory_win_count = 2;
    m_respawn_options.initialize();
    m_social_options.m_flags.m_storage = (FLAG(c_game_engine_social_options::_friendly_fire_enabled_bit) | FLAG(c_game_engine_social_options::_betrayal_booting_enabled_bit) | FLAG(c_game_engine_social_options::_enemy_voice_enabled_bit));
    m_social_options.m_team_change_setting = _team_changing_enabled;
    m_map_override_options.initialize();
    m_flags.m_storage = 0;
    m_team_scoring_method = _team_scoring_method_sum;
}

// @address 0x276218 ?validate@c_game_engine_base_variant@@UAAXXZ
void c_game_engine_base_variant::validate()
{
    c_game_engine_base_variant variant;
    variant.c_game_engine_base_variant::initialize();
    variant.set(this);
    set(&variant);
}

// @address 0x1d10f0 ?get_game_engine_default_description_string_id@c_game_engine_base_variant@@MBAJXZ
long c_game_engine_base_variant::get_game_engine_default_description_string_id() const
{
    return -1;
}

static __forceinline void game_engine_traits_set_powerup(unsigned char *dst, unsigned char seconds, unsigned char fallback) {
    if (game_engine_traits_valid(seconds)) { *dst = seconds; } else { *dst = fallback; }
}

void c_game_engine_base_variant::decode(c_bitstream *packet)
{
    initialize();
    saved_game_item_metadata_decode(&m_metadata, packet);
    m_flags.set(_built_in_variant_bit, packet->read_bool("variant-built-in"));
    m_miscellaneous_options.m_flags.set(c_game_engine_miscellaneous_options::_teams_enabled_bit,
        packet->read_bool("miscellaneous-options-teams"));
    m_miscellaneous_options.m_flags.set(c_game_engine_miscellaneous_options::_round_reset_players_bit,
        packet->read_bool("miscellaneous-options-round-reset-players"));
    m_miscellaneous_options.m_flags.set(c_game_engine_miscellaneous_options::_round_reset_map_bit,
        packet->read_bool("miscellaneous-options-round-reset-map"));
    m_miscellaneous_options.set_round_time_limit_minutes(packet->read_integer("miscellaneous-options-round-time-limit-minutes", 8));
    m_miscellaneous_options.set_round_limit(packet->read_integer("miscellaneous-options-round-limit", 4));
    m_miscellaneous_options.set_early_victory_win_count(packet->read_integer("miscellaneous-options-early-victory-win-count", 4));
    m_respawn_options.m_flags.set(c_game_engine_respawn_options::_inherit_respawn_time_bit,
        packet->read_bool("respawn-options-inherit-respawn-time"));
    m_respawn_options.m_flags.set(c_game_engine_respawn_options::_respawn_with_teammate_bit,
        packet->read_bool("respawn-options-respawn-with-teammate"));
    m_respawn_options.m_flags.set(c_game_engine_respawn_options::_respawn_at_location_bit,
        packet->read_bool("respawn-options-respawn-at-location"));
    m_respawn_options.m_flags.set(
        c_game_engine_respawn_options::_respawn_on_kills_bit, packet->read_bool("respawn-options-respawn-on-kills"));
    game_engine_traits_copy_limited(&m_respawn_options.m_lives_per_round, packet->read_integer("respawn-options-lives-per-round", 6), 50, 0);
    game_engine_traits_copy_limited(&m_respawn_options.m_team_lives_per_round, packet->read_integer("respawn-options-team-lives-per-round", 7), 100, 0);
    game_engine_traits_copy_limited(&m_respawn_options.m_respawn_time_seconds, packet->read_integer("respawn-options-respawn-time", 8), 240, 5);
    game_engine_traits_copy_limited(&m_respawn_options.m_suicide_penalty_seconds, packet->read_integer("respawn-options-suicide-time", 8), 240, 5);
    game_engine_traits_copy_limited(&m_respawn_options.m_betrayal_penalty_seconds, packet->read_integer("respawn-options-betrayal-time", 8), 240, 5);
    game_engine_traits_copy_limited(&m_respawn_options.m_respawn_growth_seconds, packet->read_integer("respawn-options-respawn-growth-time", 4), 15, 0);
    game_engine_traits_copy_limited(&m_respawn_options.m_respawn_player_traits_duration_seconds,
        packet->read_integer("respawn-options-player-traits-duration", 6), 60, 5);
    m_respawn_options.m_respawn_player_traits.decode(packet);
    packet->read_bool("social-options-observers");
    long team_changing_setting = packet->read_integer("social-options-team-changing", 2);
    if ((unsigned long)team_changing_setting <= 2)
        m_social_options.m_team_change_setting = (e_team_changing_type)team_changing_setting;
    m_social_options.m_flags.set(
        c_game_engine_social_options::_friendly_fire_enabled_bit, packet->read_bool("social-options-friendly-fire"));
    m_social_options.m_flags.set(c_game_engine_social_options::_betrayal_booting_enabled_bit,
        packet->read_bool("social-options-betrayal-booting"));
    m_social_options.m_flags.set(
        c_game_engine_social_options::_enemy_voice_enabled_bit, packet->read_bool("social-options-enemy-voice"));
    m_social_options.m_flags.set(c_game_engine_social_options::_open_channel_voice_enabled_bit,
        packet->read_bool("social-options-open-channel-voice"));
    m_social_options.m_flags.set(c_game_engine_social_options::_dead_player_voice_enabled_bit,
        packet->read_bool("social-options-dead-player-voice"));
    c_game_engine_map_override_options *map_override = &m_map_override_options;
    map_override->m_flags.set(c_game_engine_map_override_options::_grenades_on_map_bit,
        packet->read_bool("map-override-grenades-on-map"));
    map_override->m_flags.set(c_game_engine_map_override_options::_indestructible_vehicles_bit,
        packet->read_bool("map-override-indestructible-vehicles"));
    m_map_override_options.m_player_traits.decode(packet);
    long weapon_set = packet->read_integer("map-override-weapon-set", 8);
    if ((unsigned long)weapon_set & 0x80)
        weapon_set |= -256;
    map_override->set_weapon_set_absolute_index((short)weapon_set);
    long vehicle_set = packet->read_integer("map-override-vehicle-set", 8);
    if ((unsigned long)vehicle_set & 0x80)
        vehicle_set |= -256;
    map_override->set_vehicle_set_absolute_index((short)vehicle_set);
    m_map_override_options.m_red_powerup_traits.decode(packet);
    m_map_override_options.m_blue_powerup_traits.decode(packet);
    m_map_override_options.m_yellow_powerup_traits.decode(packet);
    game_engine_traits_set_powerup(&map_override->m_red_powerup_duration_seconds, packet->read_integer("map-override-red-powerup-duration", 7), 5);
    game_engine_traits_set_powerup(&map_override->m_blue_powerup_duration_seconds, packet->read_integer("map-override-blue-powerup-duration", 7), 30);
    game_engine_traits_set_powerup(&map_override->m_yellow_powerup_duration_seconds, packet->read_integer("map-override-yellow-powerup-duration", 7), 30);
    long team_scoring = packet->read_integer("team-scoring-method", 3);
    if ((unsigned long)team_scoring <= _team_scoring_method_custom)
        m_team_scoring_method = (short)team_scoring;
    else
        m_team_scoring_method = _team_scoring_method_sum;
}

static __forceinline void game_results_encode_statistics(c_bitstream *packet, const char *name, const s_integer_statistic *statistics,
    const s_integer_statistic_definition *definitions, long count)
{
    for (long index = 0; index < count; ++index)
    {
        packet->write_bool(name, statistics[index].packed & 1);
        unsigned short packed = statistics[index].packed;
        if (packed & 1)
            packet->write_integer("statistic-value", (packed >> 1) - definitions[index].minimum_value, definitions[index].encoding_bits);
    }
}

static __forceinline void game_results_write_bytes(c_bitstream *packet, const unsigned char *buffer, long size_in_bits)
{
    unsigned __int64 value = 0;
    unsigned long bytes = size_in_bits / 8;
    do
    {
        value = (value << 8) | *buffer++;
        --bytes;
    } while (bytes != 0);
    packet->write_value_internal(value, size_in_bits);
}
static __forceinline const s_game_results_player_data_update *game_results_packet_player(const unsigned char *identifier)
{
    return (const s_game_results_player_data_update *)(identifier - offsetof(s_game_results_player_data_update, data.identifier));
}

// @address 0x256058 game_results_encode_player_data
extern "C" void game_results_encode_player_data(c_bitstream *bitstream, const s_game_results_incremental_update *player_data)
{
    bitstream->write_bool("started", player_data->started);
    if (player_data->started)
        bitstream->write_raw_data("start-time", &player_data->start_time, 32);
    bitstream->write_bool("finished", player_data->finished);
    if (player_data->finished)
        bitstream->write_raw_data("finish-time", &player_data->finish_time, 32);
    bitstream->write_bool("finalized", player_data->finalized);
    // match: 0x256058: the loop walks the player identifiers, the address every player field access is based on.
    const unsigned char *player_identifier = player_data->players[0].data.identifier;
    for (long player_index = 0; player_index < 16; ++player_index, player_identifier += sizeof(s_game_results_player_data_update))
    {
        bitstream->write_bool("player-valid", game_results_packet_player(player_identifier)->valid);
        if (game_results_packet_player(player_identifier)->valid)
        {
            bitstream->write_bool("player-data-valid", game_results_packet_player(player_identifier)->data_valid);
            if (game_results_packet_player(player_identifier)->data_valid)
            {
                bitstream->write_bool("player-exists", game_results_packet_player(player_identifier)->data.exists);
                bitstream->write_integer("player-machine-index", game_results_packet_player(player_identifier)->data.machine_index + 1, 5);
                bitstream->write_raw_data("player-identifier", game_results_packet_player(player_identifier)->data.identifier, 64);
                player_configuration_client_encode(bitstream,
                    (const s_network_game_definitions_client_configuration *)&game_results_packet_player(player_identifier)->data.configuration,
                    _player_configuration_encoding_type_full);
                player_configuration_host_encode(
                    bitstream, &game_results_packet_player(player_identifier)->data.configuration.host, _player_configuration_encoding_type_full);
                bitstream->write_integer("player-standing", game_results_packet_player(player_identifier)->data.standing + 1, 5);
                bitstream->write_raw_data("player-final-score", &game_results_packet_player(player_identifier)->data.score, 16);
            }
            else
            {
                bitstream->write_bool("player-exists", game_results_packet_player(player_identifier)->data.exists);
                bitstream->write_integer("player-standing", game_results_packet_player(player_identifier)->data.standing + 1, 5);
            }
        }
    }
    for (long team_index = 0; team_index < 16; ++team_index)
    {
        const s_game_results_team_data_update *team = &player_data->teams[team_index];
        bitstream->write_bool("team-valid", team->valid);
        if (team->valid)
        {
            bitstream->write_bool("team-data-valid", team->data_valid);
            if (team->data_valid)
            {
                game_results_write_bytes(bitstream, team->data, 32);
            }
            else
            {
                bitstream->write_bool("team-exists", team->exists);
                bitstream->write_integer("team-standing", team->standing + 1, 5);
                bitstream->write_integer("team-score", (unsigned short)team->score, 16);
            }
        }
    }
    for (long player_index = 0; player_index < 16; ++player_index)
    {
        const s_game_results_player_statistics_update *player = &player_data->player_statistics[player_index];
        bitstream->write_bool("player-valid", player->valid);
        if (player->valid)
        {
            bitstream->write_bool("player-statistics-valid", player->statistics_valid);
            if (player->statistics_valid)
                game_results_encode_statistics(bitstream, "statistic-valid", player->statistics, g_game_results_statistic_definitions, 51);
            bitstream->write_bool("player-medals-valid", player->medals_valid);
            if (player->medals_valid)
                game_results_encode_statistics(bitstream, "medal-statistic-valid", player->medals, g_game_results_medal_statistic_definitions, 58);
            bitstream->write_bool("player-achievements-valid", player->achievements_valid);
            if (player->achievements_valid)
                game_results_encode_statistics(
                    bitstream, "achievement-statistic-valid", player->achievements, g_game_results_achievement_statistic_definitions, 49);
            for (long damage_index = 0; damage_index < 61; ++damage_index)
            {
                const s_game_results_damage_statistics *damage = &player->damage[damage_index];
                bitstream->write_bool("player-damage", damage->valid);
                if (damage->valid)
                    game_results_encode_statistics(bitstream, "damage-statistic-valid", damage->statistics, g_game_results_damage_statistic_definitions, 5);
            }
        }
    }
    for (long player_index = 0; player_index < 16; ++player_index)
    {
        for (long opponent_index = 0; opponent_index < 16; ++opponent_index)
        {
            const s_game_results_player_vs_player_statistics_update *statistics = &player_data->player_vs_player[player_index][opponent_index];
            bitstream->write_bool("player-vs-player-valid", statistics->valid);
            if (statistics->valid)
                game_results_encode_statistics(
                    bitstream, "versus-statistic-valid", statistics->statistics, g_game_results_player_vs_player_statistic_definitions, 2);
        }
    }
    for (long team_index = 0; team_index < 16; ++team_index)
    {
        const s_game_results_team_statistics_update *statistics = &player_data->team_statistics[team_index];
        bitstream->write_bool("team-valid", statistics->valid);
        if (statistics->valid)
            game_results_encode_statistics(bitstream, "statistic-valid", statistics->statistics, g_game_results_statistic_definitions, 51);
    }
    for (long machine_index = 0; machine_index < 16; ++machine_index)
    {
        const s_game_results_machine_data_update *machine = &player_data->machines[machine_index];
        bitstream->write_bool("machine-valid", machine->valid);
        if (machine->valid)
        {
            game_results_write_bytes(bitstream, machine->identifier, 48);
            bitstream->write_bool("machine-exists", machine->exists);
            bitstream->write_bool("machine-connected", machine->connected_to_host);
            bitstream->write_bool("machine-initial-host", machine->initial_host);
            bitstream->write_bool("machine-host", machine->host);
            bitstream->write_bool("machine-voluntary-quit", machine->voluntary_quit);
            bitstream->write_raw_data("machine-bandwidth-estimate", machine->bandwidth_events, 80);
        }
    }
}

// @address 0x40d50 k_game_engine_zone_variant_times
// @rdata 0x82040d50..0x82040d68
extern "C" {
const short k_game_engine_zone_variant_times[12] = { 0, 3, 4, 5, 6, 7, 8, 9, 10, 15, 30, 60 };
}
// @rdata-end

// @address 0x254de8 ?set@c_game_engine_sandbox_variant@@QAAXPBUs_game_engine_sandbox_variant_definition@@@Z
void c_game_engine_sandbox_variant::set(const s_game_engine_sandbox_variant_definition *variant_definition)
{
    game_engine_base_variant_set(this, (const s_game_engine_base_variant_definition *)variant_definition, _game_engine_type_sandbox);
    long count = variant_definition->edit_mode;
    if ((unsigned long)count > 1)
        m_edit_mode.m_storage = _sandbox_edit_mode_all_players;
    else
        m_edit_mode.m_storage = (char)count;

    unsigned short time = k_game_engine_zone_variant_times[variant_definition->respawn_time];
    if ((short)time < 0 || (short)time > 60)
        m_respawn_time = 5;
    else
        m_respawn_time = time;

    unsigned char flag = variant_definition->flags & FLAG(_sandbox_open_channel_voice);
    if (flag)
        m_variant_flags.m_storage |= FLAG(_sandbox_open_channel_voice);
    else
        m_variant_flags.m_storage &= ~FLAG(_sandbox_open_channel_voice);
    m_player_traits.set(game_engine_settings_player_traits_get_by_name(variant_definition->player_traits), true);
}
