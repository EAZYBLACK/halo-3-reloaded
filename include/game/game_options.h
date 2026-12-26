#ifndef GAME_GAME_OPTIONS_H
#define GAME_GAME_OPTIONS_H

#include <stddef.h>

#include "game/game_types.h"
#include "game/player_types.h"
#include "game/game_variant.h"
#include "game/map_variant.h"

// The armaments each campaign player carries into the next level.
struct s_campaign_armaments_weapon {
    short damage_reporting_type;
    short rounds_inventory;
    short rounds_loaded;
    short battery;
};

struct s_campaign_armaments_player {
    bool valid;
    s_campaign_armaments_weapon primary_weapon;
    s_campaign_armaments_weapon backpack_weapon;
    s_campaign_armaments_weapon secondary_weapon;
    unsigned char grenade_counts[4];
};

struct s_campaign_armaments {
    s_campaign_armaments_player player_armaments[4];
};

// The hopper a matchmade game was started from (life_cycle_handler_in_match builds it from the session's hopper
// parameters; the March signature begin_load_map(c_network_session *, const s_game_matchmaking_options *) names it).
struct s_game_matchmaking_options {
    unsigned short hopper_identifier;                       // (copied only for matchmade games)
    unsigned char xlast_index;                              // (in_game rejects >= 32: 1 << k_xlast_index_bits)
    bool hopper_ranked;                                         // (game_results: hopper_ranked)
    bool team_game;                                      // (game_results: hopper_team_based)
    wchar_t hopper_name[32];
    long draw_probability;
    float beta;
    float tau;
    long experience_base_increment;                                        // (life_cycle_handler_in_game: rejects < 0)
    long experience_penalty_decrement;                                      // (life_cycle_handler_in_game: rejects < 0)
};

// The machines taking part (encoded as one 864-bit block "machines" by game_options_encode/decode, copied whole by
// life_cycle_state_handler_in_game_begin_load_map; name from the Halo Online build).
struct game_machine_options {
    unsigned long machine_valid_mask;
    s_machine_identifier machine_identifiers[16];
    bool local_machine_exists;
    s_machine_identifier local_machine_identifier;
};

// values of game_options::game_network_type
enum e_game_network_type
{
    _game_network_type_none = 0,
    _game_network_type_offline,
    _game_network_type_system_link,
    _game_network_type_xbox_live,
    k_game_network_type_count
};

// values of game_options::campaign_metagame_scoring
enum e_campaign_metagame_scoring
{
    _metagame_off = 0,
    _metagame_on_group_scoring,
    _metagame_on,
    k_metagame_scoring_count
};

struct game_options {
    long game_mode;
    signed char game_simulation;
    signed char game_network_type;
    short game_tick_rate;
    union {
        unsigned char game_instance_bytes[8];
        unsigned __int64 game_instance;
    };
    unsigned long random_seed;                              // (generate_random_seed returns unsigned long; in_game compares it unsigned)
    long language;
    long determinism_version;
    e_campaign_id campaign_id;
    e_map_id map_id;
    char scenario_path[260];
    short initial_zone_set_index;
    bool load_level_only;
    signed char dump_machine_index;
    bool dump_object_log;
    bool dump_random_seeds;
    union {
        bool playtest_mode;
        bool survival_enabled;
    };
    short game_playback;
    bool record_saved_film;
    long playback_start_tick;
    long playback_length_in_ticks;
    short campaign_difficulty;
    short campaign_insertion_point;
    short campaign_metagame_scoring;
    bool campaign_metagame_enabled;
    bool survival_mode_enabled;
    unsigned long campaign_active_primary_skulls;
    long campaign_active_secondary_skulls;
    s_campaign_armaments campaign_armaments;
    bool matchmade_game;
    char alignment_1c5[7];
    s_game_matchmaking_options matchmaking_options;
    c_game_variant multiplayer_variant;
    c_map_variant map_variant;
    game_machine_options machines;
    game_player_options players[16];
};


typedef char game_options_off_matchmaking[
    (offsetof(game_options, matchmaking_options) == 0x1cc) ? 1 : -1];
typedef char game_options_off_playtest_mode[
    (offsetof(game_options, playtest_mode) == 0x12e) ? 1 : -1];

typedef char game_options_size_armaments[(sizeof(s_campaign_armaments) == 120) ? 1 : -1];
typedef char game_options_size_matchmaking[(sizeof(s_game_matchmaking_options) == 92) ? 1 : -1];
typedef char game_machine_options_size[(sizeof(game_machine_options) == 0x6c) ? 1 : -1];
typedef char game_options_size_check[(sizeof(game_options) == 0xf810) ? 1 : -1];
typedef char game_options_off_multiplayer_variant[(offsetof(game_options, multiplayer_variant) == 0x228) ? 1 : -1];
typedef char game_options_off_map_variant[(offsetof(game_options, map_variant) == 0x490) ? 1 : -1];
typedef char game_options_off_machines[(offsetof(game_options, machines) == 0xe520) ? 1 : -1];
typedef char game_options_off_players[(offsetof(game_options, players) == 0xe590) ? 1 : -1];

// Functions defined in tu/blamlibxbox/game_options.cpp that other units call.

struct s_game_engine_base_variant_metadata_view;
struct s_saved_game_item_metadata;

extern "C" int game_options_get_game_options_player_index_from_player_identifier(const void *player_identifier, const void *machine_identifier);
extern "C" bool game_variant_decode(c_game_variant *variant, c_bitstream *packet);
extern "C" void game_variant_copy_from_unsafe(c_game_variant *variant, const c_game_variant *other);
extern "C" void game_engine_base_variant_set_metadata(void *variant, const s_saved_game_item_metadata *metadata);

#endif // GAME_GAME_OPTIONS_H
