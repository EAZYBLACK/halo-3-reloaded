#ifndef GAME_GAME_ENGINE_SCORING_GLOBALS_H
#define GAME_GAME_ENGINE_SCORING_GLOBALS_H

#include <stddef.h>
#include "game/game_engine_area_set_types.h"
#include "game/game_engine_candy_monitor_types.h"
#include "memory/datum_index.h"
#include "math/real_math_types.h"
#include "memory/static_arrays.h"
#include "game/map_variant.h"
#include "game/player_waypoint_data.h"
#include "game/game_engine_sandbox_globals.h"
#include "game/game_types.h"
#include "game/statborg_entry_types.h"
#include "items/multiplayer_weapon_tracker.h"
#include "game/game_engine_event_data.h"
#include "simulation/game_interface/simulation_game_action.h"
#include "simulation/simulation_player_netdebug_data_types.h"

typedef c_map_variant s_game_engine_map_info;

struct s_game_statborg_player_stats_values
{
    short values[26];
};

struct s_statborg_player {
 short pending;
 short total;
 short stats[9];
 short kills_in_a_row;
 short multiple_kills;
 long last_kill_time;
 long team_kills_in_a_row;
 short sniper_kills_in_a_row;
 short shotgun_kills_in_a_row;
 short sword_kills_in_a_row;
 short vehicle_kills_in_a_row;
 short last_team;
 signed char total_score_is_final_score;
 long last_damage_reporting_type;
};
struct s_game_statborg_team_stats {
 short pending;
 short total;
 short stats[9];
 signed char total_score_is_final_score;
};
struct s_game_statborg_player_stats {
 short stats[11];
 short kills_in_a_row;
 short multiple_kills;
 long last_kill_time;
 long team_kills_in_a_row;
 short weapon_streak[4];
 short last_team;
 long last_damage_reporting_type;
};

class c_game_statborg
{
public:
 void build_statborg_update(unsigned long *update_mask,long state_data_size,void *state_data);
 bool apply_statborg_update(unsigned long update_mask,long state_data_size,const void *state_data);
 void record_kill(long object_index,long killer_index,e_game_team team,unsigned char damage_info,float window,bool flag);
private:
 void record_player_death(long dead_player_index, long killing_player_index, bool suicide, bool betrayal, unsigned char killer_damage_reporting_info);
 void record_player_kill(long killing_player_index, long dead_player_index, long multiple_kill_cutoff, unsigned char damage_reporting_info);

public:
    void stats_reset_for_round_switch();
    void stats_promote_to_authority();
    __forceinline void reset_player_stat(long player_index, long statistic)
    {
        long absolute = datum_index_to_absolute_index(player_index);
        m_player_stats[absolute][statistic] = 0;
        simulation_action_game_statborg_update(1 << absolute);
    }
    void adjust_player_stat(long player_index, e_statborg_entry statistic, short adjustment, long game_results_statistic, bool propagate_to_teams);
    short get_player_stat(long player_index, long statistic) const { return m_player_stats[datum_index_to_absolute_index(player_index)][statistic]; }
    short get_team_stat(long team_index, long statistic) const { return m_team_stats[team_index][statistic]; }

    union
    {
        short m_player_stats[16][26];
        s_game_statborg_player_stats_values player_stats[16];
        s_statborg_player players[16];
        s_game_statborg_player_stats stats[16];
    };
 __forceinline void set_player_stat(long player_index, e_statborg_entry statistic, short value)
 {
     unsigned long absolute_index = datum_index_to_absolute_index(player_index);
     m_player_stats[absolute_index][statistic] = value;
 }
 __forceinline void set_team_stat(long team_index,e_statborg_entry statistic,short value) {m_team_stats[team_index][statistic]=value;}

    __forceinline void player_indices_swapped(long player_absolute_index_a, long player_absolute_index_b);
    __forceinline void player_deleted(long player_index) {}
    __forceinline void player_added(long player_index);
    union
    {
        short m_team_stats[8][12];         /* 24-byte rows */
        struct
        {
            union { short m_team_rows[8][12]; s_game_statborg_team_stats teams[8]; };       /* teams[8] */
            bool m_track_stats;
            unsigned long m_stats_valid_mask;
            union { bool m_finalized; unsigned char flag; };
        };
    };
    public: void adjust_team_stat(enum e_game_team team, enum e_statborg_entry statistic, short adjustment, long game_results_statistic);
};

// bits of s_game_engine_queued_event::flags
enum e_game_engine_queued_event_flags
{
    _game_engine_queued_event_valid_bit = 0,
    _game_engine_queued_event_played_bit,
    _game_engine_queued_event_long_delay_bit
};

struct s_game_engine_queued_event
{
    s_game_engine_queued_event() { flags.clear(); }
    long received_game_time;
    c_flags_no_init<long, unsigned char, 8> flags;
    s_game_engine_event_data event_data;
};

typedef char game_statborg_size[(sizeof(c_game_statborg) == 0x40c) ? 1 : -1];
typedef char game_statborg_finalized_offset[(offsetof(c_game_statborg, m_finalized) == 0x408) ? 1 : -1];

struct s_dead_player_info
{
    long player_index;
    long time_of_death;
    real_point3d location;
};

struct s_territories_globals;
struct s_juggernaut_globals;
struct s_vip_globals;
struct s_king_globals;

struct s_oddball_globals
{
    c_static_array<long, 5> ball_spawn_timer;
    c_static_array<real_point3d, 5> ball_spawn_position;
    c_static_array<short, 5> ball_reset_timer;
    c_static_array<long, 5> ball_owner_player_index;
    c_static_array<signed char, 5> ball_second_timer;
    c_static_array<char, 5> ball_second_count;
    c_static_array<long, 5> ball_last_held_time;
};

// bits of s_ctf_shared_globals::flags
enum
{
    _ctf_shared_flag_single_object_gametype = 0,
    _ctf_shared_flag_neutral_object_gametype
};

// bits of s_ctf_shared_globals::helper_flags
enum
{
    _shared_helper_suppress_flag_dropped_message_bit = 0,
    _shared_helper_sudden_death_bit,
    _shared_helper_sudden_death_grace_timeout_bit
};

// Capture the Flag and Assault share the area sets, the defensive side and the sudden death clock.
struct s_ctf_shared_globals
{
    c_static_array<c_area_set<c_area, 3>, 9> goal_areas_by_team_designator;
    c_static_array<c_area_set<c_area, 3>, 9> spawn_areas_by_team_designator;
    bool suppress_reset_message;
    bool object_returned_by_player;
    long defensive_team_index;
    long sudden_death_ticks;
    long grace_period_ticks;
    unsigned short helper_flags;
    unsigned short flags;                       // bit 0: the sides take turns; bit 1: one neutral flag or bomb
};
// bits of s_ctf_globals::flag_weapon_flags
enum
{
    _ctf_engine_flag_weapon_has_been_touched_bit = 0,
    _ctf_engine_flag_weapon_is_contested_bit
};

struct s_ctf_globals : s_ctf_shared_globals
{
    long touch_return_timer[9];
    short flag_reset_timer[9];
    long player_emblem_for_flag[9];
    unsigned char flag_weapon_flags[9];         // bit 0: the flag has left its stand
    short failure_event_timer[9];
    short timeout_return_second_counter[9];
};
struct s_assault_globals : s_ctf_shared_globals
{
    long arming_or_disarming_timer[9];
    short bomb_reset_timer[9];
    unsigned char bomb_flags[9];                // bit 0: the bomb has left its stand; bit 2: armed
    long player_that_placed_bomb[9];
    short assault_timeout_return_second_counter[9];
};

// bits of s_game_engine_globals::flags
enum
{
    _game_engine_scoring_update_leaders_dirty_bit = 0,
    _game_engine_sudden_death_has_occurred_bit,
    _game_engine_globals_are_valid,
    _game_engine_variant_has_teams_bit
};

// values of s_game_engine_globals::current_state, s_game_engine_globals::desired_state
enum
{
    _game_engine_state_invalid = 0,
    _game_engine_state_in_round,
    _game_engine_state_post_round,
    _game_engine_state_between_rounds,
    k_game_engine_state_count
};

struct s_game_engine_globals                /* tls game_engine_globals */
{
    __forceinline s_juggernaut_globals &juggernaut();
    __forceinline s_vip_globals &vip();
    __forceinline s_king_globals &king();
    __forceinline s_territories_globals &territories();

    long  flags;                            /* bit0: scoring leaders dirty; bit3: team activity valid */
    word allowable_team_designators;
    word initial_teams;
    word valid_team_designators; /* set to -1 when the game has teams (0x205fc8) */
    word valid_teams; /* set to -1 when the game has teams (0x205fc8) */
    word active_teams;
    word ever_active_teams;
    short team_designator_to_team_index[9]; /* set to -1 for a new map (0x205fc8) */
    c_static_array<char, 8> shared_team_lives; /* per-team lives for a new map */
    long game_engine_gamestate_index;                           /* set to -1 for a new map (0x205fc8) */
    long statborg_gamestate_index;                           /* set to -1 for a new map (0x205fc8) */
    long player_gamestate_indices[16];                      /* set to -1 for a new map (0x205fc8) */
    c_map_variant runtime_map_variant;
    short current_state;                       /* (== 1 in game_engine_in_round) */
    short round_index;
    long round_start_time;
    char round_scoring_list[124];                      /* stored score list for game_engine_scoring_update_leaders */
    union
    {
        struct { s_sandbox_globals sandbox; };
        s_oddball_globals oddball;
        // The remaining variant accessors use the shared storage.
        char multiplayer_globals_storage[0xf98c - 0xe18c];
        s_ctf_globals ctf;
        s_assault_globals assault;
    };
    short round_timer_in_seconds;
    float fade_to_black_amount[4];
    unsigned char fade_to_black_cache_latch;
    byte fade_padding;
    short out_of_round_timer;
    short global_shot_id;
    s_dead_player_info dead_player_records[64];
    c_game_statborg stats;
    s_player_navpoint_data player_navpoint_data[16];
    long last_netdebug_update_time;                /* game_engine_update broadcasts player updates every 3 s */
    s_simulation_player_netdebug_data player_netdebug_data[16];
    c_multiplayer_candy_monitor_manager candy_monitor_manager;

    __forceinline c_multiplayer_candy_monitor_manager *get_candy_monitor_manager()
    {
        return &candy_monitor_manager;
    }
    long game_engine_state_timer;
    long desired_state;                      /* (== 1 in game_engine_in_round) */
    byte game_engine_has_handled_game_end;
    long garbage_collect_speed;
    unsigned short performance_flags;
    long game_engine_index;
    long multiplayer_weapon_count;
    s_multiplayer_weapon_tracker multiplayer_weapons[8];
    char teleporter_globals[0xe10];                /* teleporter slot table for 0x205fc8 */
    long game_engine_event_identifier;
    s_game_engine_queued_event game_engine_event_queue[64];
    long game_time_at_last_respawn;
    long respawn_count_current_tick;
};

typedef char game_engine_candy_manager_offset[(offsetof(s_game_engine_globals, candy_monitor_manager) == 0x10538) ? 1 : -1];

typedef char game_engine_game_engine_event_identifier_offset[(offsetof(s_game_engine_globals, game_engine_event_identifier) == 0x14be4) ? 1 : -1];
typedef char game_engine_gamestate_offset[(offsetof(s_game_engine_globals, game_engine_gamestate_index) == 0x2c) ? 1 : -1];
typedef char game_engine_desired_state_offset[(offsetof(s_game_engine_globals, desired_state) == 0x13d3c) ? 1 : -1];
typedef char game_engine_game_engine_event_queue_offset[(offsetof(s_game_engine_globals, game_engine_event_queue) == 0x14be8) ? 1 : -1];
typedef char game_engine_queued_event_size[(sizeof(s_game_engine_queued_event) == 0x30) ? 1 : -1];

typedef char game_engine_netdebug_offset[(offsetof(s_game_engine_globals, player_netdebug_data) == 0x10438) ? 1 : -1];
typedef char game_engine_waypoints_offset[(offsetof(s_game_engine_globals, player_navpoint_data) == 0x102b4) ? 1 : -1];

typedef char game_engine_objects_offset[(offsetof(s_game_engine_globals, multiplayer_weapons) == 0x13d54) ? 1 : -1];
typedef char game_engine_sandbox_offset[(offsetof(s_game_engine_globals, sandbox) == 0xe18c) ? 1 : -1];
typedef char game_engine_multiplayer_globals_storage_offset[(offsetof(s_game_engine_globals, multiplayer_globals_storage) == 0xe18c) ? 1 : -1];
typedef char game_engine_oddball_offset[(offsetof(s_game_engine_globals, oddball) == 0xe18c) ? 1 : -1];
typedef char game_engine_index_offset[(offsetof(s_game_engine_globals, game_engine_index) == 0x13d4c) ? 1 : -1];

typedef char game_engine_editor_mode_offset[
    ((offsetof(s_game_engine_globals, runtime_map_variant) + offsetof(c_map_variant, m_game_engine_subtype)) == 0x194) ? 1 : -1];

typedef char game_engine_globals_size[(sizeof(s_game_engine_globals) == 0x157f0) ? 1 : -1];


typedef char game_engine_dead_player_records_offset[(offsetof(s_game_engine_globals, dead_player_records) == 0xf9a8) ? 1 : -1];
typedef char game_engine_ctf_flag_weapon_flags_offset[(offsetof(s_game_engine_globals, ctf.flag_weapon_flags) == 0xf834) ? 1 : -1];
typedef char game_engine_simulation_indices_offset[
    ((offsetof(s_game_engine_globals, runtime_map_variant) + offsetof(c_map_variant, m_gamestate_indices)) == 0xdfc4) ? 1 : -1];

#endif
