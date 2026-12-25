#ifndef NETWORKING_LOGIC_NETWORK_LEADERBOARD_GLOBALS_TYPES_H
#define NETWORKING_LOGIC_NETWORK_LEADERBOARD_GLOBALS_TYPES_H
#include "networking/logic/logic_managed_user_types.h"
#include "interface/online_leaderboard_id_types.h"
#include "networking/logic/network_leaderboard.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"

enum e_leaderboard_statistic
{
    k_leaderboard_statistic_none = -1,
    _leaderboard_statistic_hopper_skill_mu,
    _leaderboard_statistic_hopper_skill_sigma,
    _leaderboard_statistic_hopper_skill,
    _leaderboard_statistic_hopper_games_played,
    _leaderboard_statistic_hopper_games_completed,
    _leaderboard_statistic_hopper_games_won,
    // TU2 (12070): the playlist's own experience, kept like the global pair below (properties 14 and 15)
    _leaderboard_statistic_hopper_experience_base,
    _leaderboard_statistic_hopper_experience_penalty,
    _leaderboard_statistic_global_experience_base,
    _leaderboard_statistic_global_experience_penalty,
    _leaderboard_statistic_global_highest_skill_level_attained,
    _leaderboard_statistic_global_matchmade_ranked_games_played,
    _leaderboard_statistic_global_matchmade_ranked_games_completed,
    _leaderboard_statistic_global_matchmade_ranked_games_won,
    _leaderboard_statistic_global_matchmade_unranked_games_played,
    _leaderboard_statistic_global_matchmade_unranked_games_completed,
    _leaderboard_statistic_global_matchmade_unranked_games_won,
    _leaderboard_statistic_global_first_game_played_date,
    _leaderboard_statistic_global_last_game_played_date,
    _leaderboard_statistic_global_custom_games_completed,
    _leaderboard_statistic_global_custom_games_won,
    k_leaderboard_statistic_count
};

enum e_network_leaderboard_statistics_query_state
{
    _network_leaderboard_statistics_query_none,
    _network_leaderboard_statistics_query_desired,
    _network_leaderboard_statistics_query_in_progress,
    _network_leaderboard_statistics_ready,
    _network_leaderboard_statistics_ready_refresh_desired,
    _network_leaderboard_statistics_ready_refresh_in_progress,
    _network_leaderboard_statistics_query_failed,
    k_network_leaderboard_statistics_query_state_count
};

enum e_network_leaderboard_user_highest_skill_update_state
{
    _network_leaderboard_user_highest_skill_update_none,
    _network_leaderboard_user_highest_skill_update_ready,
    _network_leaderboard_user_highest_skill_update_uploading
};

enum e_network_leaderboard_statistics_write_state
{
    _network_leaderboard_statistic_write_none,
    _network_leaderboard_statistic_write_in_progress,
    _network_leaderboard_statistic_written,
    k_network_leaderboard_statistic_write_state_count
};

struct s_network_leaderboard_write_statistics
{
    long state;
    unsigned long timestamp;
};

struct s_network_leaderboard_statistic
{
    bool valid;
    s_online_data stat_data;
};

// What the online service last said about one player, one entry per e_leaderboard_statistic.
struct s_network_leaderboard_query_statistics
{
    long state;
    bool query_blocked;
    unsigned long timestamp;
    long failure_count;
    s_network_leaderboard_statistic stats[k_leaderboard_statistic_count];   // TU2 (12070): 21; TU0: 19
};

struct s_network_leaderboard_query_user_statistics
{
    bool valid;
    long controller_index;
    unsigned __int64 xuid;
    wchar_t gamertag[16];
    s_network_leaderboard_query_statistics queried_stats;
    c_http_stored_buffer_downloader<128> highest_skill_downloader;
    long highest_skill_update_state;
    long highest_skill;
};

struct s_network_leaderboard_globals {
  bool initialized;
  e_online_leaderboard_id global_arbitrated_leaderboard_id, global_unarbitrated_leaderboard_id;
  bool refresh_requested;
  unsigned long last_refresh_time;
  unsigned short hopper_identifier;
  e_online_leaderboard_id hopper_skill_leaderboard_id, hopper_leaderboard_id;
  s_network_leaderboard_query_user_statistics query_user_stats[4];
  s_network_leaderboard_write_statistics global_write;
  s_network_leaderboard_write_statistics write_player_stats[16];
};

typedef char leaderboard_highest_skill_state_offset[
    (sizeof(void *) != 4 || ((offsetof(s_network_leaderboard_query_user_statistics, highest_skill_update_state) == 0x948))) ? 1 : -1];
typedef char leaderboard_queried_stats_size[(sizeof(s_network_leaderboard_query_statistics) == 520) ? 1 : -1];
typedef char leaderboard_queried_stats_offset[(offsetof(s_network_leaderboard_query_user_statistics, queried_stats) == 0x30) ? 1 : -1];
typedef char leaderboard_user_gamertag_offset[(offsetof(s_network_leaderboard_query_user_statistics, gamertag) == 0x10) ? 1 : -1];

#endif
