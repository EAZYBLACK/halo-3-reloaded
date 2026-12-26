// networkinglibxbox/network_leaderboard.obj: from the records 0x3c3070 0x3c4b20 0x3c4c78 0x3c4d80 0x3c4f00 0x3c4fd8 0x3c5360 0x3c54e8 0x3c5600 0x3c5a68 0x3c5c58 0x3c5e48 0x3c5ef0 0x3c6020 0x3c6108 0x3c6208 0x3c6600 0x3c6a10 0x3c6aa8 0x3c6d68 0x3c6f10 0x3c6ff8 0x3c70c0 0x57e6e8
#include <xtl.h>
#include "game/game_results_storage_types.h"
#include "cseries/crt_xdk.h"
#include "networking/logic/logic_matchmaking_seeker.h"
#include <time.h>
#include <string.h>
#include "memory/static_arrays.h"
#include "networking/logic/logic_managed_user_types.h"
#include "networking/logic/network_leaderboard.h"
#include "networking/online/online_statistics_xenon.h"
#include "networking/session/network_managed_session.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"
#include "interface/online_leaderboard_id_types.h"
#include "networking/online/online_stats_query_status_types.h"
#include "networking/logic/network_session_interface.h"
#include "game/player_configuration.h"
#include "game/game_results_team_data_types.h"
#include "game/player_types.h"
#include "networking/logic/network_leaderboard_write.h"
#include "networking/logic/network_leaderboard_globals_types.h"
#include "interface/controller_types.h"
#include "networking/online/online_statistics_xenon_types.h"
#include "networking/online/online_statistics_tasks.h"
#include "networking/online/online_statistics_xenon_constants.h"
#include "networking/online/online_managed_session_types.h"
#include "networking/session/network_session.h"
#include "networking/session/network_session_parameters.h"
#include "networking/logic/life_cycle/life_cycle_handler_types.h"
#include "networking/logic/life_cycle/life_cycle_globals_types.h"
#include "networking/session/network_session_interface_types.h"
#include "networking/session/network_session_interface_user_externs.h"
#include "networking/network_time_access.h"
#include "networking/network_configuration_types.h"
#include "networking/network_configuration.h"
#include "networking/online/online_constants.h"
#include "networking/logic/network_life_cycle_session_helpers.h"
#include "networking/online_property_id_types.h"
// @compiler xdk6130
// @flags /TP /O2 /Oc
// @address 0x4de4e0 ??_Gc_http_buffer_downloader@@UAAPAXI@Z
// @address 0x3d95a8 ??0c_http_buffer_downloader@@QAA@PADJ@Z
// @address 0x3db0b8 build_relative_player_scores_from_game_results
// @address 0x3db210 network_leaderboard_write_stats
// @address 0x3db318 network_leaderboard_write_initial_stats
// @address 0x3db498 network_leaderboard_get_write_status
// @address 0x3db900 ?network_leaderboard_build_leaderboard_game_results_from_game_results@@YAXPBVc_game_results@@PAUs_network_leaderboard_game_results@@@Z
// @address 0x3dba88 ?network_leaderboard_build_leaderboard_player_game_results_from_game_results@@YAXJPBUs_network_leaderboard_game_results@@PBVc_game_results@@JPAUs_network_leaderboard_player_game_results@@@Z
// @address 0x3dc008 ?network_leaderboard_remove_users@@YAXXZ
// @address 0x3dc3e8 ?network_leaderboard_build_query_from_statistic_list@@YAXPAUs_online_stat_query@@W4e_online_leaderboard_id@@JPBW4e_leaderboard_statistic@@@Z
// @address 0x3dc5c0 ?network_leaderboard_update_queries_refresh@@YAXXZ
// @address 0x3dc6a8 ?network_leaderboard_update_queries_initiate@@YAXXZ
// @address 0x3dc7a8 ?network_leaderboard_update_queries@@YAXXZ
// @address 0x3dd0b0 ?network_leaderboard_get_results@@YAXJ@Z
// @address 0x41efa8 ?online_stats_query_get_status@@YA?AW4e_online_stats_query_status@@J@Z
// @address 0x41f020 ?online_stats_query_get_results@@YA_NJPAUs_online_stat_query_result@@@Z
// @address 0x3dd370 ?network_leaderboard_update_writes_in_progress@@YAXXZ
// @address 0x3dd518 network_leaderboard_get_property_id_by_statistic
// @address 0x3dd618 ?network_leaderboard_user_query_failed@@YAXJ@Z
// @address 0x3dcbc0 ?network_leaderboard_build_user_stats@@YAXJPAUs_queried_player_statistics@@@Z
// @address 0x3dd018 ?network_leaderboard_notify_user_stats_updated@@YAXJ@Z
// @address 0x3dd6e0 network_leaderboard_clear_user_stats
// @address 0x9af20 ?is_signed_in_to_live@c_controller_interface@@QBA_NXZ

enum e_controller_index;
struct s_player_configuration;
struct s_network_leaderboard_game_results
{
    union
    {
        __int64 words[5];
        struct
        {
            unsigned short playlist;
            long draw_probability;
            float beta, tau;
            long experience_base_increment, experience_penalty_decrement;
            bool matchmade, ranked, team_game;
            long team_count, player_count;
            unsigned long time;
        };
    };
};
struct s_network_leaderboard_player_game_results
{
    unsigned __int64 identifier;
    s_player_configuration_from_client configuration;
    s_player_configuration_from_host properties;
    long relative_score;
    bool played, completed, won, valid;
};
typedef char leaderboard_player_results_size[(sizeof(s_network_leaderboard_player_game_results) == 0x120) ? 1 : -1];
typedef char leaderboard_player_results_host_offset[(offsetof(s_network_leaderboard_player_game_results, properties) == 0xd0) ? 1 : -1];

struct s_online_column_statistic_map { long statistic; long column_id; };
struct s_online_stat_table { long leaderboard_id; const s_online_column_statistic_map *column_map; long column_map_count; };
// @rdata 0x820269b0..0x82027514
static const s_online_column_statistic_map k_global_statistic_columns[11] =
{
    { _leaderboard_statistic_global_experience_base, 4 },
    { _leaderboard_statistic_global_experience_penalty, 5 },
    { _leaderboard_statistic_global_highest_skill_level_attained, 6 },
    { _leaderboard_statistic_global_matchmade_unranked_games_played, 11 },
    { _leaderboard_statistic_global_matchmade_unranked_games_completed, 10 },
    { _leaderboard_statistic_global_matchmade_unranked_games_won, 12 },
    { _leaderboard_statistic_global_first_game_played_date, 13 },
    { _leaderboard_statistic_global_last_game_played_date, 14 },
    { _leaderboard_statistic_global_matchmade_ranked_games_played, 8 },
    { _leaderboard_statistic_global_matchmade_ranked_games_completed, 7 },
    { _leaderboard_statistic_global_matchmade_ranked_games_won, 9 },
};
static const s_online_column_statistic_map k_custom_games_statistic_columns[2] =
{
    { _leaderboard_statistic_global_custom_games_completed, 2 },
    { _leaderboard_statistic_global_custom_games_won, 3 },
};
static const s_online_column_statistic_map k_hopper_skill_statistic_columns[2] =
{
    { _leaderboard_statistic_hopper_skill_sigma, 1 },
    { _leaderboard_statistic_hopper_skill_mu, 0 },
};
// TU2 (12070): six columns a playlist (adds the playlist experience pair); TU0 had four, columns 15 + 4h.
static const s_online_column_statistic_map k_hopper_statistic_columns[32][6] =
{
    {
        { _leaderboard_statistic_hopper_skill, 15 },
        { _leaderboard_statistic_hopper_games_played, 17 },
        { _leaderboard_statistic_hopper_games_completed, 16 },
        { _leaderboard_statistic_hopper_games_won, 18 },
        { _leaderboard_statistic_hopper_experience_base, 19 },
        { _leaderboard_statistic_hopper_experience_penalty, 20 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 21 },
        { _leaderboard_statistic_hopper_games_played, 23 },
        { _leaderboard_statistic_hopper_games_completed, 22 },
        { _leaderboard_statistic_hopper_games_won, 24 },
        { _leaderboard_statistic_hopper_experience_base, 25 },
        { _leaderboard_statistic_hopper_experience_penalty, 26 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 27 },
        { _leaderboard_statistic_hopper_games_played, 29 },
        { _leaderboard_statistic_hopper_games_completed, 28 },
        { _leaderboard_statistic_hopper_games_won, 30 },
        { _leaderboard_statistic_hopper_experience_base, 31 },
        { _leaderboard_statistic_hopper_experience_penalty, 32 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 33 },
        { _leaderboard_statistic_hopper_games_played, 35 },
        { _leaderboard_statistic_hopper_games_completed, 34 },
        { _leaderboard_statistic_hopper_games_won, 36 },
        { _leaderboard_statistic_hopper_experience_base, 37 },
        { _leaderboard_statistic_hopper_experience_penalty, 38 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 39 },
        { _leaderboard_statistic_hopper_games_played, 41 },
        { _leaderboard_statistic_hopper_games_completed, 40 },
        { _leaderboard_statistic_hopper_games_won, 42 },
        { _leaderboard_statistic_hopper_experience_base, 43 },
        { _leaderboard_statistic_hopper_experience_penalty, 44 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 45 },
        { _leaderboard_statistic_hopper_games_played, 47 },
        { _leaderboard_statistic_hopper_games_completed, 46 },
        { _leaderboard_statistic_hopper_games_won, 48 },
        { _leaderboard_statistic_hopper_experience_base, 49 },
        { _leaderboard_statistic_hopper_experience_penalty, 50 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 51 },
        { _leaderboard_statistic_hopper_games_played, 53 },
        { _leaderboard_statistic_hopper_games_completed, 52 },
        { _leaderboard_statistic_hopper_games_won, 54 },
        { _leaderboard_statistic_hopper_experience_base, 55 },
        { _leaderboard_statistic_hopper_experience_penalty, 56 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 57 },
        { _leaderboard_statistic_hopper_games_played, 59 },
        { _leaderboard_statistic_hopper_games_completed, 58 },
        { _leaderboard_statistic_hopper_games_won, 60 },
        { _leaderboard_statistic_hopper_experience_base, 61 },
        { _leaderboard_statistic_hopper_experience_penalty, 62 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 63 },
        { _leaderboard_statistic_hopper_games_played, 65 },
        { _leaderboard_statistic_hopper_games_completed, 64 },
        { _leaderboard_statistic_hopper_games_won, 66 },
        { _leaderboard_statistic_hopper_experience_base, 67 },
        { _leaderboard_statistic_hopper_experience_penalty, 68 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 69 },
        { _leaderboard_statistic_hopper_games_played, 71 },
        { _leaderboard_statistic_hopper_games_completed, 70 },
        { _leaderboard_statistic_hopper_games_won, 72 },
        { _leaderboard_statistic_hopper_experience_base, 73 },
        { _leaderboard_statistic_hopper_experience_penalty, 74 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 75 },
        { _leaderboard_statistic_hopper_games_played, 77 },
        { _leaderboard_statistic_hopper_games_completed, 76 },
        { _leaderboard_statistic_hopper_games_won, 78 },
        { _leaderboard_statistic_hopper_experience_base, 79 },
        { _leaderboard_statistic_hopper_experience_penalty, 80 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 81 },
        { _leaderboard_statistic_hopper_games_played, 83 },
        { _leaderboard_statistic_hopper_games_completed, 82 },
        { _leaderboard_statistic_hopper_games_won, 84 },
        { _leaderboard_statistic_hopper_experience_base, 85 },
        { _leaderboard_statistic_hopper_experience_penalty, 86 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 87 },
        { _leaderboard_statistic_hopper_games_played, 89 },
        { _leaderboard_statistic_hopper_games_completed, 88 },
        { _leaderboard_statistic_hopper_games_won, 90 },
        { _leaderboard_statistic_hopper_experience_base, 91 },
        { _leaderboard_statistic_hopper_experience_penalty, 92 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 93 },
        { _leaderboard_statistic_hopper_games_played, 95 },
        { _leaderboard_statistic_hopper_games_completed, 94 },
        { _leaderboard_statistic_hopper_games_won, 96 },
        { _leaderboard_statistic_hopper_experience_base, 97 },
        { _leaderboard_statistic_hopper_experience_penalty, 98 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 99 },
        { _leaderboard_statistic_hopper_games_played, 101 },
        { _leaderboard_statistic_hopper_games_completed, 100 },
        { _leaderboard_statistic_hopper_games_won, 102 },
        { _leaderboard_statistic_hopper_experience_base, 103 },
        { _leaderboard_statistic_hopper_experience_penalty, 104 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 105 },
        { _leaderboard_statistic_hopper_games_played, 107 },
        { _leaderboard_statistic_hopper_games_completed, 106 },
        { _leaderboard_statistic_hopper_games_won, 108 },
        { _leaderboard_statistic_hopper_experience_base, 109 },
        { _leaderboard_statistic_hopper_experience_penalty, 110 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 111 },
        { _leaderboard_statistic_hopper_games_played, 113 },
        { _leaderboard_statistic_hopper_games_completed, 112 },
        { _leaderboard_statistic_hopper_games_won, 114 },
        { _leaderboard_statistic_hopper_experience_base, 115 },
        { _leaderboard_statistic_hopper_experience_penalty, 116 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 117 },
        { _leaderboard_statistic_hopper_games_played, 119 },
        { _leaderboard_statistic_hopper_games_completed, 118 },
        { _leaderboard_statistic_hopper_games_won, 120 },
        { _leaderboard_statistic_hopper_experience_base, 121 },
        { _leaderboard_statistic_hopper_experience_penalty, 122 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 123 },
        { _leaderboard_statistic_hopper_games_played, 125 },
        { _leaderboard_statistic_hopper_games_completed, 124 },
        { _leaderboard_statistic_hopper_games_won, 126 },
        { _leaderboard_statistic_hopper_experience_base, 127 },
        { _leaderboard_statistic_hopper_experience_penalty, 128 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 129 },
        { _leaderboard_statistic_hopper_games_played, 131 },
        { _leaderboard_statistic_hopper_games_completed, 130 },
        { _leaderboard_statistic_hopper_games_won, 132 },
        { _leaderboard_statistic_hopper_experience_base, 133 },
        { _leaderboard_statistic_hopper_experience_penalty, 134 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 135 },
        { _leaderboard_statistic_hopper_games_played, 137 },
        { _leaderboard_statistic_hopper_games_completed, 136 },
        { _leaderboard_statistic_hopper_games_won, 138 },
        { _leaderboard_statistic_hopper_experience_base, 139 },
        { _leaderboard_statistic_hopper_experience_penalty, 140 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 141 },
        { _leaderboard_statistic_hopper_games_played, 143 },
        { _leaderboard_statistic_hopper_games_completed, 142 },
        { _leaderboard_statistic_hopper_games_won, 144 },
        { _leaderboard_statistic_hopper_experience_base, 145 },
        { _leaderboard_statistic_hopper_experience_penalty, 146 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 147 },
        { _leaderboard_statistic_hopper_games_played, 149 },
        { _leaderboard_statistic_hopper_games_completed, 148 },
        { _leaderboard_statistic_hopper_games_won, 150 },
        { _leaderboard_statistic_hopper_experience_base, 151 },
        { _leaderboard_statistic_hopper_experience_penalty, 152 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 153 },
        { _leaderboard_statistic_hopper_games_played, 155 },
        { _leaderboard_statistic_hopper_games_completed, 154 },
        { _leaderboard_statistic_hopper_games_won, 156 },
        { _leaderboard_statistic_hopper_experience_base, 157 },
        { _leaderboard_statistic_hopper_experience_penalty, 158 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 159 },
        { _leaderboard_statistic_hopper_games_played, 161 },
        { _leaderboard_statistic_hopper_games_completed, 160 },
        { _leaderboard_statistic_hopper_games_won, 162 },
        { _leaderboard_statistic_hopper_experience_base, 163 },
        { _leaderboard_statistic_hopper_experience_penalty, 164 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 165 },
        { _leaderboard_statistic_hopper_games_played, 167 },
        { _leaderboard_statistic_hopper_games_completed, 166 },
        { _leaderboard_statistic_hopper_games_won, 168 },
        { _leaderboard_statistic_hopper_experience_base, 169 },
        { _leaderboard_statistic_hopper_experience_penalty, 170 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 171 },
        { _leaderboard_statistic_hopper_games_played, 173 },
        { _leaderboard_statistic_hopper_games_completed, 172 },
        { _leaderboard_statistic_hopper_games_won, 174 },
        { _leaderboard_statistic_hopper_experience_base, 175 },
        { _leaderboard_statistic_hopper_experience_penalty, 176 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 177 },
        { _leaderboard_statistic_hopper_games_played, 179 },
        { _leaderboard_statistic_hopper_games_completed, 178 },
        { _leaderboard_statistic_hopper_games_won, 180 },
        { _leaderboard_statistic_hopper_experience_base, 181 },
        { _leaderboard_statistic_hopper_experience_penalty, 182 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 183 },
        { _leaderboard_statistic_hopper_games_played, 185 },
        { _leaderboard_statistic_hopper_games_completed, 184 },
        { _leaderboard_statistic_hopper_games_won, 186 },
        { _leaderboard_statistic_hopper_experience_base, 187 },
        { _leaderboard_statistic_hopper_experience_penalty, 188 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 189 },
        { _leaderboard_statistic_hopper_games_played, 191 },
        { _leaderboard_statistic_hopper_games_completed, 190 },
        { _leaderboard_statistic_hopper_games_won, 192 },
        { _leaderboard_statistic_hopper_experience_base, 193 },
        { _leaderboard_statistic_hopper_experience_penalty, 194 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 195 },
        { _leaderboard_statistic_hopper_games_played, 197 },
        { _leaderboard_statistic_hopper_games_completed, 196 },
        { _leaderboard_statistic_hopper_games_won, 198 },
        { _leaderboard_statistic_hopper_experience_base, 199 },
        { _leaderboard_statistic_hopper_experience_penalty, 200 }
    },
    {
        { _leaderboard_statistic_hopper_skill, 201 },
        { _leaderboard_statistic_hopper_games_played, 203 },
        { _leaderboard_statistic_hopper_games_completed, 202 },
        { _leaderboard_statistic_hopper_games_won, 204 },
        { _leaderboard_statistic_hopper_experience_base, 205 },
        { _leaderboard_statistic_hopper_experience_penalty, 206 }
    }
};
static const s_online_stat_table k_online_leaderboard_column_statistic_map_collections[98] =
{
    { 1, k_global_statistic_columns, 11 },
    { 2, k_custom_games_statistic_columns, 2 },
    { 4, k_hopper_skill_statistic_columns, 2 },
    { 5, k_hopper_skill_statistic_columns, 2 },
    { 3, k_hopper_statistic_columns[0], 6 },
    { 7, k_hopper_skill_statistic_columns, 2 },
    { 8, k_hopper_skill_statistic_columns, 2 },
    { 6, k_hopper_statistic_columns[1], 6 },
    { 10, k_hopper_skill_statistic_columns, 2 },
    { 11, k_hopper_skill_statistic_columns, 2 },
    { 9, k_hopper_statistic_columns[2], 6 },
    { 13, k_hopper_skill_statistic_columns, 2 },
    { 14, k_hopper_skill_statistic_columns, 2 },
    { 12, k_hopper_statistic_columns[3], 6 },
    { 16, k_hopper_skill_statistic_columns, 2 },
    { 17, k_hopper_skill_statistic_columns, 2 },
    { 15, k_hopper_statistic_columns[4], 6 },
    { 19, k_hopper_skill_statistic_columns, 2 },
    { 20, k_hopper_skill_statistic_columns, 2 },
    { 18, k_hopper_statistic_columns[5], 6 },
    { 22, k_hopper_skill_statistic_columns, 2 },
    { 23, k_hopper_skill_statistic_columns, 2 },
    { 21, k_hopper_statistic_columns[6], 6 },
    { 25, k_hopper_skill_statistic_columns, 2 },
    { 26, k_hopper_skill_statistic_columns, 2 },
    { 24, k_hopper_statistic_columns[7], 6 },
    { 28, k_hopper_skill_statistic_columns, 2 },
    { 29, k_hopper_skill_statistic_columns, 2 },
    { 27, k_hopper_statistic_columns[8], 6 },
    { 31, k_hopper_skill_statistic_columns, 2 },
    { 32, k_hopper_skill_statistic_columns, 2 },
    { 30, k_hopper_statistic_columns[9], 6 },
    { 34, k_hopper_skill_statistic_columns, 2 },
    { 35, k_hopper_skill_statistic_columns, 2 },
    { 33, k_hopper_statistic_columns[10], 6 },
    { 37, k_hopper_skill_statistic_columns, 2 },
    { 38, k_hopper_skill_statistic_columns, 2 },
    { 36, k_hopper_statistic_columns[11], 6 },
    { 40, k_hopper_skill_statistic_columns, 2 },
    { 41, k_hopper_skill_statistic_columns, 2 },
    { 39, k_hopper_statistic_columns[12], 6 },
    { 43, k_hopper_skill_statistic_columns, 2 },
    { 44, k_hopper_skill_statistic_columns, 2 },
    { 42, k_hopper_statistic_columns[13], 6 },
    { 46, k_hopper_skill_statistic_columns, 2 },
    { 47, k_hopper_skill_statistic_columns, 2 },
    { 45, k_hopper_statistic_columns[14], 6 },
    { 49, k_hopper_skill_statistic_columns, 2 },
    { 50, k_hopper_skill_statistic_columns, 2 },
    { 48, k_hopper_statistic_columns[15], 6 },
    { 52, k_hopper_skill_statistic_columns, 2 },
    { 53, k_hopper_skill_statistic_columns, 2 },
    { 51, k_hopper_statistic_columns[16], 6 },
    { 55, k_hopper_skill_statistic_columns, 2 },
    { 56, k_hopper_skill_statistic_columns, 2 },
    { 54, k_hopper_statistic_columns[17], 6 },
    { 58, k_hopper_skill_statistic_columns, 2 },
    { 59, k_hopper_skill_statistic_columns, 2 },
    { 57, k_hopper_statistic_columns[18], 6 },
    { 61, k_hopper_skill_statistic_columns, 2 },
    { 62, k_hopper_skill_statistic_columns, 2 },
    { 60, k_hopper_statistic_columns[19], 6 },
    { 64, k_hopper_skill_statistic_columns, 2 },
    { 65, k_hopper_skill_statistic_columns, 2 },
    { 63, k_hopper_statistic_columns[20], 6 },
    { 67, k_hopper_skill_statistic_columns, 2 },
    { 68, k_hopper_skill_statistic_columns, 2 },
    { 66, k_hopper_statistic_columns[21], 6 },
    { 70, k_hopper_skill_statistic_columns, 2 },
    { 71, k_hopper_skill_statistic_columns, 2 },
    { 69, k_hopper_statistic_columns[22], 6 },
    { 73, k_hopper_skill_statistic_columns, 2 },
    { 74, k_hopper_skill_statistic_columns, 2 },
    { 72, k_hopper_statistic_columns[23], 6 },
    { 76, k_hopper_skill_statistic_columns, 2 },
    { 77, k_hopper_skill_statistic_columns, 2 },
    { 75, k_hopper_statistic_columns[24], 6 },
    { 79, k_hopper_skill_statistic_columns, 2 },
    { 80, k_hopper_skill_statistic_columns, 2 },
    { 78, k_hopper_statistic_columns[25], 6 },
    { 82, k_hopper_skill_statistic_columns, 2 },
    { 83, k_hopper_skill_statistic_columns, 2 },
    { 81, k_hopper_statistic_columns[26], 6 },
    { 85, k_hopper_skill_statistic_columns, 2 },
    { 86, k_hopper_skill_statistic_columns, 2 },
    { 84, k_hopper_statistic_columns[27], 6 },
    { 88, k_hopper_skill_statistic_columns, 2 },
    { 89, k_hopper_skill_statistic_columns, 2 },
    { 87, k_hopper_statistic_columns[28], 6 },
    { 91, k_hopper_skill_statistic_columns, 2 },
    { 92, k_hopper_skill_statistic_columns, 2 },
    { 90, k_hopper_statistic_columns[29], 6 },
    { 94, k_hopper_skill_statistic_columns, 2 },
    { 95, k_hopper_skill_statistic_columns, 2 },
    { 93, k_hopper_statistic_columns[30], 6 },
    { 97, k_hopper_skill_statistic_columns, 2 },
    { 98, k_hopper_skill_statistic_columns, 2 },
    { 96, k_hopper_statistic_columns[31], 6 },
};
static const e_leaderboard_statistic k_network_leaderboard_submit_statistics[] = {
  _leaderboard_statistic_hopper_skill_mu, _leaderboard_statistic_hopper_skill_sigma,
};
static const e_leaderboard_statistic k_leaderboard_hopper_skill_statistics[] = {
  _leaderboard_statistic_hopper_skill, _leaderboard_statistic_hopper_games_played, _leaderboard_statistic_hopper_games_completed,
      _leaderboard_statistic_hopper_games_won, _leaderboard_statistic_hopper_experience_base,
      _leaderboard_statistic_hopper_experience_penalty,
};
static const e_leaderboard_statistic k_global_statistics[] = {
  _leaderboard_statistic_global_experience_base, _leaderboard_statistic_global_experience_penalty, _leaderboard_statistic_global_highest_skill_level_attained,
      _leaderboard_statistic_global_matchmade_ranked_games_played, _leaderboard_statistic_global_matchmade_ranked_games_completed, _leaderboard_statistic_global_matchmade_ranked_games_won,
      _leaderboard_statistic_global_matchmade_unranked_games_played, _leaderboard_statistic_global_matchmade_unranked_games_completed, _leaderboard_statistic_global_matchmade_unranked_games_won,
      _leaderboard_statistic_global_first_game_played_date, _leaderboard_statistic_global_last_game_played_date,
};
static const e_leaderboard_statistic k_custom_statistics[] = {
  _leaderboard_statistic_global_custom_games_completed, _leaderboard_statistic_global_custom_games_won,
};
// @rdata-end

struct s_queried_player_statistics {
 s_queried_player_global_statistics global_statistics;
 s_queried_player_displayed_statistics displayed_statistics;
 s_queried_player_hopper_statistics hopper_statistics;
};
typedef char leaderboard_queried_statistics_size[(sizeof(s_queried_player_statistics) == 0x58) ? 1 : -1];
typedef char leaderboard_queried_statistics_hopper_statistics_offset[(offsetof(s_queried_player_statistics, hopper_statistics) == 0x3c) ? 1 : -1];

struct s_leaderboard_stat_array
{
 s_network_leaderboard_statistic data[k_leaderboard_statistic_count];   // TU2 (12070): 21; TU0: 19
 __forceinline s_network_leaderboard_statistic &operator[](long index) { return data[index]; }
};

__forceinline void build_game_results(unsigned short playlist, bool ranked, bool flag, long mode, float primary, float secondary, long map,
    unsigned long time, s_network_leaderboard_game_results *game)
{
 memset(game, 0, sizeof(*game));
 game->playlist = playlist;
 game->team_game = flag;
 game->time = time;
 game->matchmade = true;
 game->ranked = ranked;
 game->draw_probability = mode;
 game->beta = primary;
 game->tau = secondary;
 game->experience_base_increment = 0;
 game->experience_penalty_decrement = map;
}
__forceinline void build_player_results(const game_player_options *options,s_network_leaderboard_player_game_results *player) {
 memset(player, 0, sizeof(*player));
 player->valid = true;
 player->identifier = options->configuration_data.client.xuid;
 memcpy(&player->configuration, &options->configuration_data, sizeof(s_player_configuration));
 player->played = true;
 player->won = false;
 player->completed = false;
 player->relative_score = 0;
}
struct s_network_leaderboard_globals;
// @address 0x10ed618 ?network_leaderboard_globals@@3Us_network_leaderboard_globals@@A
s_network_leaderboard_globals network_leaderboard_globals;
// @address 0x8e64d8 network_time_globals
struct s_network_configuration;

// 0x3c3070

c_http_buffer_downloader::c_http_buffer_downloader(char *buffer, long buffer_length) :
    m_use_specified_hash(false),
    m_http_post_source_set(false),
    m_internal_status(0),
    m_request_cookie(0),
    m_cache_task_token(-1),
    m_download_buffer(buffer),
    m_download_buffer_length(buffer_length),
    m_download_buffer_count(0),
    m_automatic_retry_mode(0),
    m_next_retry_backoff_milliseconds(2000),
    m_next_retry_milliseconds(-1),
    m_attempt_index(0)
{
}

#define STEP(index) \
  { long state = network_leaderboard_globals.write_player_stats[(index) - 1].state; \
    if (state == _network_leaderboard_statistic_write_in_progress) result = 1; \
    else if (state == _network_leaderboard_statistic_written && result == 0) result = 2; }

extern "C" void build_relative_player_scores_from_game_results(
    // match: 0x3db0b8: without __restrict on scores, c2 reloads leaderboard->team_count (lwz 1Ch) after the scores stores
    const c_game_results *game_results, const s_network_leaderboard_game_results *leaderboard_game_results, long *__restrict relative_player_scores_out, long)
{
 memset(relative_player_scores_out,-1,16*sizeof(long));
 if(leaderboard_game_results->team_game) {
  long current_team_relative_score=leaderboard_game_results->team_count-1;
  for(long relative_place=0;relative_place<leaderboard_game_results->team_count;++relative_place) {
   long tie_count=0;
   for(long team_index=0;(unsigned long)team_index<k_maximum_teams;++team_index) {
    if(game_results->teams.team[team_index].exists
      && game_results->teams.team[team_index].standing==relative_place) {
     ++tie_count;
     for(long player_index=0;player_index<16U;++player_index) {
      const s_game_results_player_data *player=&game_results->players[player_index];
      if(player->exists
      && player->configuration.host.team_index==team_index)
       relative_player_scores_out[player_index]=current_team_relative_score;
     }
    }
   }
   current_team_relative_score-=tie_count;
  }
 } else {
  long current_player_relative_score=leaderboard_game_results->player_count-1;
  for(long relative_place=0;relative_place<leaderboard_game_results->player_count;++relative_place) {
   long tie_count=0;
   for(long player_index=0;player_index<16U;++player_index) {
    const s_game_results_player_data *player=&game_results->players[player_index];
    if(player->exists
      && player->standing==relative_place) {
     relative_player_scores_out[player_index]=current_player_relative_score;
     ++tie_count;
    }
   }
   current_player_relative_score-=tie_count;
  }
 }
}

extern "C" void network_leaderboard_write_stats(long managed_session_index,const c_game_results *game_results) {
 s_network_leaderboard_game_results game;
 s_network_leaderboard_player_game_results players[16];
 long relative[16];
 memset(&game,0,sizeof(game));
 memset(players,0,sizeof(players));
 network_leaderboard_build_leaderboard_game_results_from_game_results(game_results,&game);
 build_relative_player_scores_from_game_results(game_results,&game,relative,16);
 for (unsigned long i=0;i<16;i++) {
  const s_game_results_player_data *player=&game_results->players[i];
  if (player->exists)
   network_leaderboard_build_leaderboard_player_game_results_from_game_results(i,&game,game_results,relative[i],&players[i]);
 }
 network_leaderboard_write_stats_internal(managed_session_index,&game,players,true);
}

void network_leaderboard_write_initial_stats(long managed_session_index, unsigned short hopper_identifier, bool ranked, bool team_game, long draw_probability, float beta,
    float tau, long experience_penalty_decrement, unsigned long start_time, const game_player_options *player_options)
{
 s_network_leaderboard_game_results game; s_network_leaderboard_player_game_results players[16];
 memset(&game,0,sizeof(game)); memset(players,0,sizeof(players));
 build_game_results(hopper_identifier,ranked,team_game,draw_probability,beta,tau,experience_penalty_decrement,start_time,&game);
 for (unsigned long i = 0; i < 16; i++) {
  const game_player_options *player = &player_options[i];
  if (player->valid) build_player_results(player, &players[i]);
 }
 network_leaderboard_write_stats_internal(managed_session_index,&game,players,false);
}

int network_leaderboard_get_write_status(void)
{
  int result = _network_leaderboard_write_status_none;
  if (network_leaderboard_globals.global_write.state == _network_leaderboard_statistic_write_in_progress)
    result = _network_leaderboard_write_in_progress;
  for (int i = 2; i < 18; i += 4) {
    STEP(i - 1)
    STEP(i)
    STEP(i + 1)
    STEP(i + 2)
  }
  return result;
}

// match: 0x3db900: without __restrict on game, c2 reloads out->flag (lbz 18h(r4)) after the game reads instead of reusing clrlwi
void network_leaderboard_build_leaderboard_game_results_from_game_results(const c_game_results *__restrict game_results,s_network_leaderboard_game_results *leaderboard_game_results_out) {
 memset(&leaderboard_game_results_out->playlist,0,sizeof(*leaderboard_game_results_out));
 leaderboard_game_results_out->playlist=game_results->hopper_identifier;
 leaderboard_game_results_out->team_game=game_results->teams_enabled;
 leaderboard_game_results_out->time=game_results->start_time;
 leaderboard_game_results_out->matchmade=game_results->hopper_identifier!=0xffff;
 if(leaderboard_game_results_out->team_game) {
  for(unsigned long team_index=0;team_index<16;team_index++)
   if(game_results->teams.team[team_index].exists) leaderboard_game_results_out->team_count++;
 } else {
  for(unsigned long player_index=0;player_index<16;player_index++)
   if(game_results->players[player_index].exists) leaderboard_game_results_out->player_count++;
 }
 if(leaderboard_game_results_out->matchmade) {
  leaderboard_game_results_out->ranked=game_results->hopper_ranked;
  leaderboard_game_results_out->draw_probability=game_results->trueskill_draw_probability;
  leaderboard_game_results_out->beta=game_results->trueskill_beta_performance_variation;
  leaderboard_game_results_out->tau=game_results->trueskill_tau_dynamics_factor;
  leaderboard_game_results_out->experience_base_increment=game_results->experience_base_increment;
  leaderboard_game_results_out->experience_penalty_decrement=game_results->experience_penalty_decrement;
 }
}

void network_leaderboard_build_leaderboard_player_game_results_from_game_results(long player_index,
    const s_network_leaderboard_game_results *leaderboard_game_result, const c_game_results *game_results, long relative_score,
    s_network_leaderboard_player_game_results *player_game_results_out)
{
 memset(player_game_results_out,0,sizeof(*player_game_results_out));
 player_game_results_out->valid=true;
 player_game_results_out->identifier=game_results->players[player_index].configuration.client.xuid;
 memcpy(&player_game_results_out->configuration, &game_results->players[player_index].configuration, sizeof(s_player_configuration));
 player_game_results_out->played=(game_results->statistics.player[player_index].values[0] >> 1)==1;
 player_game_results_out->won=(game_results->statistics.player[player_index].values[2] >> 1)==1;
 player_game_results_out->completed=(game_results->statistics.player[player_index].values[1] >> 1)==1;
 if (player_game_results_out->completed) {
  player_game_results_out->relative_score=relative_score;
  if (game_results->teams_enabled) {
   if (relative_score>=leaderboard_game_result->team_count/2) player_game_results_out->won=true;
  } else if (relative_score>=leaderboard_game_result->player_count/2) {
   player_game_results_out->won=true;
  }
 } else {
  player_game_results_out->won=false;
  player_game_results_out->relative_score=0;
 }
}

static __forceinline unsigned __int64 network_leaderboard_controller_get_player_xuid(const c_controller_interface *controller)
{
 unsigned __int64 xuid=0;
 if (controller->get_user_index()>=0
      && controller->get_user_index()<4) xuid=g_network_session_interface_local_users[controller->get_user_index()].xuid;
 return xuid;
}
void network_leaderboard_remove_users(void)
{
 for (long user_index=0;user_index<4;user_index++) {
  s_network_leaderboard_query_user_statistics *user=&network_leaderboard_globals.query_user_stats[user_index];
  bool remove=false;
  if (user->valid) {
   c_controller_interface *controller=(c_controller_interface *)&g_controller_globals.controller[user->controller_index];
   if (!controller->is_signed_in_to_live()) {
    remove=true;
   } else if (user->xuid!=network_leaderboard_controller_get_player_xuid(controller)) {
    remove=true;
   }
  }
  if (remove) memset(user,0,sizeof(*user));
 }
}

void network_leaderboard_build_query_from_statistic_list(
    s_online_stat_query *query, e_online_leaderboard_id leaderboard_id, long leaderboard_statistics_count, const e_leaderboard_statistic *leaderboard_statistics)
{
 query->leaderboard_id=leaderboard_id;
 query->column_count=leaderboard_statistics_count;
 for (long statistic_index=0;statistic_index<leaderboard_statistics_count;statistic_index++) {
  long column=-1;
  for (unsigned long table_index=0;table_index<98;table_index++) {
   const s_online_stat_table *table=&k_online_leaderboard_column_statistic_map_collections[table_index];
   if (table->leaderboard_id==leaderboard_id) {
    for (long column_index=0;column_index<table->column_map_count;column_index++) {
     const s_online_column_statistic_map *entry=&table->column_map[column_index];
     if (entry->statistic==leaderboard_statistics[statistic_index]) {
      column=entry->column_id;
      break;
     }
    }
   }
  }
  query->columns[statistic_index]=column;
 }
}

void network_leaderboard_update_queries_refresh(void)
{
 if (network_leaderboard_globals.refresh_requested) {
  if (network_time_since_inline(network_leaderboard_globals.last_refresh_time) >=
      g_network_configuration.leaderboard_refresh_request_wait_time_ms)
  {
   network_leaderboard_globals.last_refresh_time=network_time_get();
   network_leaderboard_globals.refresh_requested=false;
   for (long user_index=0;user_index<4;user_index++) {
    s_network_leaderboard_query_user_statistics *user=&network_leaderboard_globals.query_user_stats[user_index];
    if (user->queried_stats.state == _network_leaderboard_statistics_ready) {
     user->queried_stats.state = _network_leaderboard_statistics_ready_refresh_desired;
    }
   }
  }
 }
}

void network_leaderboard_update_queries_initiate(void)
{
 for (long user_index=0;user_index<4;user_index++) {
  s_network_leaderboard_query_user_statistics *user=&network_leaderboard_globals.query_user_stats[user_index];
  if (!user->valid) continue;
  if (user->queried_stats.state != _network_leaderboard_statistics_query_desired
      && user->queried_stats.state != _network_leaderboard_statistics_ready_refresh_desired) continue;
  if (online_stats_query_get_status(user_index)==_online_stats_query_in_progress) {
   if (!user->queried_stats.query_blocked) user->queried_stats.query_blocked=true;
   continue;
  }
  if (user->queried_stats.query_blocked) user->queried_stats.query_blocked=false;
  unsigned short flags = (unsigned short)(user->xuid >> 48);
  bool notify=(flags & 15)==9
      && (flags & 192)!=0;
  if (notify) {
   user->queried_stats.state = _network_leaderboard_statistics_ready;
   user->queried_stats.failure_count=0;
   network_leaderboard_notify_user_stats_updated(user_index);
  } else {
   network_leaderboard_submit_query_for_user(user_index);
   user->queried_stats.timestamp=network_time_get();
  }
 }
}

static __forceinline bool network_leaderboard_board_is_valid(long board_id)
{
 bool result=false;
 result=board_id!=-1;
 result = result
      && (board_id == network_leaderboard_globals.global_arbitrated_leaderboard_id
      || board_id == network_leaderboard_globals.global_unarbitrated_leaderboard_id
      || board_id == network_leaderboard_globals.hopper_skill_leaderboard_id
      || board_id == network_leaderboard_globals.hopper_leaderboard_id);
 return result;
}
static __forceinline long network_leaderboard_find_user_by_xuid(unsigned __int64 xuid)
{
 long result=-1;
 for (long i=0;i<4;i++) {
  s_network_leaderboard_query_user_statistics *user=&network_leaderboard_globals.query_user_stats[i];
  if (user->valid
      && xuid==user->xuid) {
   result=i;
   break;
  }
 }
 return result;
}
static __forceinline long network_leaderboard_find_statistic(long column_id,long leaderboard_id)
{
 long result=-1;
 if (column_id!=-1) {
  for (unsigned long i=0;i<98;i++) {
   const s_online_stat_table *table=&k_online_leaderboard_column_statistic_map_collections[i];
   if (table->leaderboard_id==leaderboard_id) {
    for (long j=0;j<table->column_map_count;j++) {
     const s_online_column_statistic_map *entry=&table->column_map[j];
     if (entry->column_id==column_id) {
      result=entry->statistic;
      break;
     }
    }
   }
  }
 }
 return result;
}
void network_leaderboard_get_results(long user_index)
{
 s_network_leaderboard_query_user_statistics *user=&network_leaderboard_globals.query_user_stats[user_index];
 s_online_stat_query_result results;
 results.leaderboard_count = 0;
 memset(results.leaderboard_results, 0, sizeof(results.leaderboard_results));
 bool success=false;
 if (online_stats_query_get_results(user_index, &results)) {
  bool error=false;
  s_leaderboard_stat_array stats;
  memset(&stats,0,sizeof(stats));
  for (long i=0;i<results.leaderboard_count;i++) {
   s_online_stat_query_leaderboard_result *board=&results.leaderboard_results[i];
   if (!network_leaderboard_board_is_valid(board->leaderboard_id)) {
    error=true;
   } else {
    for (long j=0;j<board->player_count;j++) {
     s_online_player_stat_collection *row=&board->player_stats[j];
     long index=network_leaderboard_find_user_by_xuid(row->xuid);
     if (index==-1) {
      error=true;
     } else if (index!=user_index) {
      error=true;
     } else {
      for (long k=0;k<row->stat_count;k++) {
       s_online_stat *column=&row->stats[k];
       long statistic=network_leaderboard_find_statistic(column->id,board->leaderboard_id);
       if (statistic==-1) {
        error=true;
       } else if (column->data.type != 255) {
        s_online_data data;
        memcpy(&data, &column->data, sizeof(data));
        stats[statistic].stat_data = data;
        stats[statistic].valid=true;
       }
      }
     }
    }
   }
  }
  if (!error) {
   memcpy(user->queried_stats.stats,&stats,sizeof(stats));
   success=true;
  }
 }
 if (!success) {
  network_leaderboard_user_query_failed(user_index);
 } else {
  user->queried_stats.state = _network_leaderboard_statistics_ready;
  user->queried_stats.failure_count=0;
  network_leaderboard_notify_user_stats_updated(user_index);
 }
}

void network_leaderboard_update_queries(void)
{
 network_leaderboard_update_queries_refresh();
 for (long user_index=0;user_index<4;user_index++) {
  s_network_leaderboard_query_user_statistics *user=&network_leaderboard_globals.query_user_stats[user_index];
  if (!user->valid) continue;
  if (user->queried_stats.state != _network_leaderboard_statistics_query_none) {
   if (user->queried_stats.state != _network_leaderboard_statistics_query_failed) continue;
   long wait = user->queried_stats.failure_count <= g_network_configuration.leaderboard_consecutive_failed_download_threshold
       ? g_network_configuration.leaderboard_milliseconds_between_failed_downloads
       : g_network_configuration.leaderboard_milliseconds_between_consecutive_failed_downloads;
   if (network_time_since_inline(user->queried_stats.timestamp)<=wait) continue;
  }
  user->queried_stats.state = _network_leaderboard_statistics_query_desired;
 }
 network_leaderboard_update_queries_initiate();
 for (long user_index=0;user_index<4;user_index++) {
  s_network_leaderboard_query_user_statistics *user=&network_leaderboard_globals.query_user_stats[user_index];
  if (!user->valid) continue;
  if (user->queried_stats.state != _network_leaderboard_statistics_query_in_progress
      && user->queried_stats.state != _network_leaderboard_statistics_ready_refresh_in_progress) continue;
  bool failed=false;
  e_online_stats_query_status status=online_stats_query_get_status(user_index);
  if (status!=_online_stats_query_in_progress) {
   if (status!=_online_stats_query_complete) failed=true;
   else network_leaderboard_get_results(user_index);
  }
  if (failed) network_leaderboard_user_query_failed(user_index);
 }
}

// 0x3c6600
#define NETWORK_LEADERBOARD_MIN(a,b) ((a)<(b)?(a):(b))
#define NETWORK_LEADERBOARD_MAX(a,b) ((a)>(b)?(a):(b))
#define network_leaderboard_pin(value,lower,upper) NETWORK_LEADERBOARD_MIN(NETWORK_LEADERBOARD_MAX(value,lower),upper)
void network_leaderboard_build_user_stats(long user_index,s_queried_player_statistics *player_statistics_out)
{
 s_network_leaderboard_query_user_statistics *user=&network_leaderboard_globals.query_user_stats[user_index];
 memset(player_statistics_out,0,sizeof(*player_statistics_out));
 if (network_leaderboard_globals.hopper_identifier != 0xffff
      && network_leaderboard_globals.hopper_skill_leaderboard_id != -1
      && network_leaderboard_globals.hopper_leaderboard_id != -1)
 {
  player_statistics_out->hopper_statistics.hopper_identifier=network_leaderboard_globals.hopper_identifier;
  player_statistics_out->hopper_statistics.mu=user->queried_stats.stats[_leaderboard_statistic_hopper_skill_mu].valid ? (float)user->queried_stats.stats[_leaderboard_statistic_hopper_skill_mu].stat_data.value.real64 : 3.0f;
  player_statistics_out->hopper_statistics.sigma=user->queried_stats.stats[_leaderboard_statistic_hopper_skill_sigma].valid ? (float)user->queried_stats.stats[_leaderboard_statistic_hopper_skill_sigma].stat_data.value.real64 : 1.0f;
  player_statistics_out->hopper_statistics.old_displayed_skill=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_hopper_skill].stat_data.value.integer,1,50);
  player_statistics_out->hopper_statistics.games_played=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_hopper_games_played].stat_data.value.integer,0,0x1ffff);
  player_statistics_out->hopper_statistics.games_completed=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_hopper_games_completed].stat_data.value.integer,0,0x1ffff);
  player_statistics_out->hopper_statistics.games_won=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_hopper_games_won].stat_data.value.integer,0,0x1ffff);
  player_statistics_out->hopper_statistics.valid=true;
 } else {
  memset(&player_statistics_out->hopper_statistics,0,sizeof(player_statistics_out->hopper_statistics));
  player_statistics_out->hopper_statistics.valid=false;
 }
 // TU2 (12070): statistics are indexed by e_leaderboard_statistic, so the global ones sit 2 later (6 and 7 are the
 // playlist experience pair).
 player_statistics_out->global_statistics.experience_base=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_global_experience_base].stat_data.value.integer,0,0x1ffff);
 player_statistics_out->global_statistics.experience_penalty=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_global_experience_penalty].stat_data.value.integer,-0x1ffff,0x1ffff);
 player_statistics_out->global_statistics.highest_skill_attained=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_global_highest_skill_level_attained].stat_data.value.integer,1,50);
 if (user->highest_skill_update_state==_network_leaderboard_user_highest_skill_update_ready) player_statistics_out->global_statistics.highest_skill_attained=NETWORK_LEADERBOARD_MAX(player_statistics_out->global_statistics.highest_skill_attained,user->highest_skill);
 player_statistics_out->displayed_statistics.matchmade_ranked_games_played=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_global_matchmade_ranked_games_played].stat_data.value.integer,0,0x1ffff);
 player_statistics_out->displayed_statistics.matchmade_ranked_games_completed=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_global_matchmade_ranked_games_completed].stat_data.value.integer,0,0x1ffff);
 player_statistics_out->displayed_statistics.matchmade_ranked_games_won=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_global_matchmade_ranked_games_won].stat_data.value.integer,0,0x1ffff);
 player_statistics_out->displayed_statistics.matchmade_unranked_games_played=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_global_matchmade_unranked_games_played].stat_data.value.integer,0,0x1ffff);
 player_statistics_out->displayed_statistics.matchmade_unranked_games_completed=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_global_matchmade_unranked_games_completed].stat_data.value.integer,0,0x1ffff);
 if (user->queried_stats.stats[_leaderboard_statistic_global_first_game_played_date].valid) player_statistics_out->displayed_statistics.first_game_played_date=user->queried_stats.stats[_leaderboard_statistic_global_first_game_played_date].stat_data.value.integer;
 else player_statistics_out->displayed_statistics.first_game_played_date=(long)_time64(0);
 if (user->queried_stats.stats[_leaderboard_statistic_global_last_game_played_date].valid) player_statistics_out->displayed_statistics.last_game_played_date=user->queried_stats.stats[_leaderboard_statistic_global_last_game_played_date].stat_data.value.integer;
 else player_statistics_out->displayed_statistics.last_game_played_date=(long)_time64(0);
 player_statistics_out->displayed_statistics.custom_games_completed=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_global_custom_games_completed].stat_data.value.integer,0,0x1ffff);
 // TU2 (12070): two of the fields no longer carry TU0's values; they carry the playlist's experience base
 // and penalty (0 without a playlist). TU2-STAGE3: the UI that reads these fields changed with it.
 if (player_statistics_out->hopper_statistics.valid && user->queried_stats.stats[_leaderboard_statistic_hopper_experience_base].valid
     && user->queried_stats.stats[_leaderboard_statistic_hopper_experience_penalty].valid) {
  player_statistics_out->displayed_statistics.hopper_experience_base=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_hopper_experience_base].stat_data.value.integer,0,0x1ffff);
  player_statistics_out->displayed_statistics.hopper_experience_penalty=network_leaderboard_pin(user->queried_stats.stats[_leaderboard_statistic_hopper_experience_penalty].stat_data.value.integer,0,0x1ffff);
 } else {
  player_statistics_out->displayed_statistics.hopper_experience_base=0;
  player_statistics_out->displayed_statistics.hopper_experience_penalty=0;
 }
 player_statistics_out->global_statistics.valid=true;
 player_statistics_out->displayed_statistics.valid=true;
}

static __forceinline long network_leaderboard_write_status_from_state(short state)
{
 long status;
 switch (state) {
 case _overlapped_task_state_none: status=_network_leaderboard_write_status_none; break;
 case _overlapped_task_state_starting: case _overlapped_task_state_pending: case _overlapped_task_state_completing: status=_network_leaderboard_write_in_progress; break;
 case _overlapped_task_state_succeeded: status=_network_leaderboard_write_completed; break;
 case _overlapped_task_state_failed: status=3; break;
 default: status=_network_leaderboard_write_status_none; break;
 }
 return status;
}
static __forceinline bool network_leaderboard_write_status_is_finished(long status)
{
 bool finished=false;
 switch (status) {
 case _network_leaderboard_write_status_none: finished=true; break;
 case _network_leaderboard_write_in_progress: break;
 case _network_leaderboard_write_completed: finished=true; break;
 case 3: finished=true; break;
 default: finished=true; break;
 }
 return finished;
}
static __forceinline void network_leaderboard_update_write(s_network_leaderboard_write_statistics *slot, c_statistics_write_overlapped_task *task)
{
 if (slot->state==_network_leaderboard_statistic_write_in_progress) {
  long status=network_leaderboard_write_status_from_state(task->get_task_state());
  if (network_leaderboard_write_status_is_finished(status)) slot->state=_network_leaderboard_statistic_written;
 }
}
void network_leaderboard_update_writes_in_progress(void)
{
 network_leaderboard_update_write(&network_leaderboard_globals.global_write, g_online_statistics_globals.global_stat_write);
 for (unsigned long write_index=1;write_index<17;write_index++) {
  network_leaderboard_update_write(&network_leaderboard_globals.write_player_stats[write_index - 1], g_online_statistics_globals.player_stat_writes[write_index - 1]);
 }
}

extern "C" int network_leaderboard_get_property_id_by_statistic(int leaderboard_statistic) {
    // TU2 (12070): the two playlist experience statistics use the new properties 14 and 15; later ids move up 2.
    switch (leaderboard_statistic) {
    case _leaderboard_statistic_hopper_skill: return _online_property_id_hopper_skill;
    case _leaderboard_statistic_hopper_games_played: return _online_property_id_hopper_games_played;
    case _leaderboard_statistic_hopper_games_completed: return _online_property_id_hopper_games_completed;
    case _leaderboard_statistic_hopper_games_won: return _online_property_id_hopper_games_won;
    case _leaderboard_statistic_hopper_experience_base: return _online_property_id_hopper_experience_base;
    case _leaderboard_statistic_hopper_experience_penalty: return _online_property_id_hopper_experience_penalty;
    case _leaderboard_statistic_global_experience_base: return _online_property_id_global_experience_base;
    case _leaderboard_statistic_global_experience_penalty: return _online_property_id_global_experience_penalty;
    case _leaderboard_statistic_global_highest_skill_level_attained: return _online_property_id_global_highest_skill_level_attained;
    case _leaderboard_statistic_global_matchmade_ranked_games_played: return _online_property_id_global_matchmade_ranked_games_played;
    case _leaderboard_statistic_global_matchmade_ranked_games_completed: return _online_property_id_global_matchmade_ranked_games_completed;
    case _leaderboard_statistic_global_matchmade_ranked_games_won: return _online_property_id_global_matchmade_ranked_games_won;
    case _leaderboard_statistic_global_matchmade_unranked_games_played: return _online_property_id_global_matchmade_unranked_games_played;
    case _leaderboard_statistic_global_matchmade_unranked_games_completed: return _online_property_id_global_matchmade_unranked_games_completed;
    case _leaderboard_statistic_global_matchmade_unranked_games_won: return _online_property_id_global_matchmade_unranked_games_won;
    case _leaderboard_statistic_global_custom_games_completed: return _online_property_id_global_custom_games_completed;
    case _leaderboard_statistic_global_custom_games_won: return _online_property_id_global_custom_games_won;
    case _leaderboard_statistic_global_first_game_played_date: return _online_property_id_global_first_game_played_date;
    case _leaderboard_statistic_global_last_game_played_date: return _online_property_id_global_last_game_played_date;
    // match: 0x3c6f10: without __assume(0), c2 emits the switch range check (cmplwi 16; bgtlr)
    default: __assume(0);
    }
}

void network_leaderboard_user_query_failed(long user_index)
{
 s_network_leaderboard_query_user_statistics *user=&network_leaderboard_globals.query_user_stats[user_index];
 s_player_configuration configuration;
 e_controller_index controller_index;
 unsigned long voice_settings;
 if (::network_session_interface_get_local_user_properties(user_index, &controller_index,
         &configuration, &voice_settings))
 {
  memset(&configuration.client.global_statistics, 0, sizeof(s_queried_player_statistics));
  network_session_interface_set_local_user_properties(user_index,(e_controller_index)controller_index,&configuration,voice_settings);
 }
 user->queried_stats.state = _network_leaderboard_statistics_query_failed;
 user->queried_stats.failure_count++;
}
// @address 0x3dd018 ?network_leaderboard_notify_user_stats_updated@@YAXJ@Z
void network_leaderboard_notify_user_stats_updated(long user_index)
{
 s_player_configuration configuration;
 e_controller_index controller_index;
 unsigned long voice_settings;
 if (::network_session_interface_get_local_user_properties(user_index, &controller_index,
         &configuration, &voice_settings))
 {
  network_leaderboard_build_user_stats(user_index,(s_queried_player_statistics *)(&configuration.client.global_statistics));
  network_session_interface_set_local_user_properties(user_index,(e_controller_index)controller_index,&configuration,voice_settings);
 }
}

enum e_network_leaderboard_player_stats_clear_type
{
    _network_leaderboard_player_stats_clear_hopper = 0,
    _network_leaderboard_player_stats_clear_global,
    _network_leaderboard_player_stats_clear_all
};

// 0x3c70c0
extern "C" void network_leaderboard_clear_user_stats(long user_index, unsigned long clear_type)
{
 s_player_configuration configuration;
 e_controller_index controller_index;
 unsigned long voice_settings;
 if (::network_session_interface_get_local_user_properties(user_index, &controller_index,
         &configuration, &voice_settings))
 {
  s_queried_player_statistics *statistics = (s_queried_player_statistics *)(&configuration.client.global_statistics);
  bool equals_one = clear_type == _network_leaderboard_player_stats_clear_global;
  if (clear_type >= _network_leaderboard_player_stats_clear_global) {
   if (!equals_one)
    memset(statistics, 0, sizeof(s_queried_player_statistics));
   else
    memset(statistics, 0, sizeof(statistics->global_statistics));
  } else {
   int *word = (int *)&statistics->hopper_statistics;
   int remaining = 7;
   do {
    *word = 0;
    ++word;
    --remaining;
   } while (remaining != 0);
  }
  network_session_interface_set_local_user_properties(user_index, (e_controller_index)controller_index, &configuration, voice_settings);
 }
}

// @address 0xf84c08 g_network_session_interface_local_users
// @address 0x119cb88 g_controller_globals
static __forceinline unsigned char network_leaderboard_property_type(long id)
{
 return (unsigned char)k_online_property_data_type_map[id];
}
// @address 0x3db570 ?network_leaderboard_build_property_from_statistic_and_results@@YAXW4e_leaderboard_statistic@@PBUs_network_leaderboard_game_results@@PBUs_network_leaderboard_player_game_results@@PAU_XUSER_PROPERTY@@@Z
void network_leaderboard_build_property_from_statistic_and_results(e_leaderboard_statistic statistic,
    const s_network_leaderboard_game_results *game_results, const s_network_leaderboard_player_game_results *player_game_results, XUSER_PROPERTY *property_out)
{
 memset(property_out, 0, sizeof(*property_out));
 property_out->dwPropertyId=network_leaderboard_get_property_id_by_statistic(statistic);
 property_out->value.type=network_leaderboard_property_type(property_out->dwPropertyId);
 switch (statistic) {
 case _leaderboard_statistic_hopper_skill: property_out->value.nData=player_game_results->properties.hopper_skill; break;
 case _leaderboard_statistic_hopper_games_played: property_out->value.nData=player_game_results->played!=0; break;
 case _leaderboard_statistic_hopper_games_completed: property_out->value.nData=player_game_results->completed!=0; break;
 case _leaderboard_statistic_hopper_games_won: property_out->value.nData=player_game_results->won!=0; break;
 case _leaderboard_statistic_hopper_experience_base:
 case _leaderboard_statistic_global_experience_base:
  if (player_game_results->completed && player_game_results->won && !player_game_results->configuration.experience_growth_banned
      && !(player_game_results->configuration.ban_flags & (1<<_network_banhammer_disallow_experience_adjustment_bit))) property_out->value.nData=game_results->experience_base_increment;
  if (player_game_results->completed && player_game_results->configuration.displayed_statistics.matchmade_ranked_games_completed == 0
      && player_game_results->configuration.displayed_statistics.matchmade_unranked_games_completed == 0 && player_game_results->configuration.global_statistics.experience_base == 0
      && player_game_results->configuration.global_statistics.experience_penalty == 0)
      property_out->value.nData = property_out->value.nData < 1 ? 1 : property_out->value.nData;
  break;
 case _leaderboard_statistic_hopper_experience_penalty:
 case _leaderboard_statistic_global_experience_penalty: if (!player_game_results->completed) property_out->value.nData=game_results->experience_penalty_decrement; break;
 case _leaderboard_statistic_global_highest_skill_level_attained: property_out->value.nData=game_results->ranked ? player_game_results->properties.hopper_skill : 1; break;
 case _leaderboard_statistic_global_matchmade_ranked_games_played: if (game_results->ranked
      && player_game_results->played) property_out->value.nData=1; break;
 case _leaderboard_statistic_global_matchmade_ranked_games_completed: if (game_results->ranked
      && player_game_results->completed) property_out->value.nData=1; break;
 case _leaderboard_statistic_global_matchmade_ranked_games_won: if (game_results->ranked
      && player_game_results->won) property_out->value.nData=1; break;
 case _leaderboard_statistic_global_matchmade_unranked_games_played: if (!game_results->ranked
      && player_game_results->played) property_out->value.nData=1; break;
 case _leaderboard_statistic_global_matchmade_unranked_games_completed: if (!game_results->ranked
      && player_game_results->completed) property_out->value.nData=1; break;
 case _leaderboard_statistic_global_matchmade_unranked_games_won: if (!game_results->ranked
      && player_game_results->won) property_out->value.nData=1; break;
 case _leaderboard_statistic_global_first_game_played_date:
 case _leaderboard_statistic_global_last_game_played_date: property_out->value.nData=game_results->time; break;
 case _leaderboard_statistic_global_custom_games_completed: if (!game_results->matchmade
      && player_game_results->completed) property_out->value.nData=1; break;
 case _leaderboard_statistic_global_custom_games_won: if (!game_results->matchmade
      && player_game_results->won) property_out->value.nData=1; break;
 // match: 0x3db570: unreachable hint omits dead branch check
 default: __assume(0);
 }
}

// @address 0x3dc490 ?network_leaderboard_submit_query_for_user@@YAXJ@Z
void network_leaderboard_submit_query_for_user(long user_index)
{
 s_online_stat_query queries[4];
 memset(queries, 0, sizeof(queries));
 network_leaderboard_build_query_from_statistic_list(&queries[0], network_leaderboard_globals.global_arbitrated_leaderboard_id, 11, k_global_statistics);
 network_leaderboard_build_query_from_statistic_list(&queries[1], network_leaderboard_globals.global_unarbitrated_leaderboard_id, 2, k_custom_statistics);
 long query_count = 2;
 if (network_leaderboard_globals.hopper_leaderboard_id != -1) {
  network_leaderboard_build_query_from_statistic_list(
      &queries[2], network_leaderboard_globals.hopper_leaderboard_id, 6, k_leaderboard_hopper_skill_statistics);
  query_count = 3;
 }
 if (network_leaderboard_globals.hopper_skill_leaderboard_id != -1) {
  network_leaderboard_build_query_from_statistic_list(
      &queries[query_count], network_leaderboard_globals.hopper_skill_leaderboard_id, 2, k_network_leaderboard_submit_statistics);
  query_count++;
 }
 s_network_leaderboard_query_user_statistics *user = &network_leaderboard_globals.query_user_stats[user_index];
 unsigned long time;
 if (network_time_globals.time_locked)
  time = network_time_globals.time_locked_timestamp;
 else
  time = GetTickCount();
 user->queried_stats.timestamp = time;
 if (!online_stats_query_initiate(user_index, 1, &user->xuid, query_count, queries)) {
  network_leaderboard_user_query_failed(user_index);
  return;
 }
 long status;
 if (user->queried_stats.state == _network_leaderboard_statistics_ready_refresh_desired)
  status = _network_leaderboard_statistics_ready_refresh_in_progress;
 else
  status = _network_leaderboard_statistics_query_in_progress;
 user->queried_stats.state = status;
}


static __forceinline bool managed_session_get_handle(long managed_session_index, void **session_handle_out)
{
 bool result=false;
 if (managed_session_index!=-1) {
  s_online_managed_session *session=&online_session_manager_globals.managed_sessions[managed_session_index];
  if (session->actual_online_session_state.handle
      && session->actual_online_session_state.handle!=(void *)-1) {
   *session_handle_out=session->actual_online_session_state.handle;
   result=true;
  }
 }
 return result;
}

static __forceinline void network_leaderboard_stat_write_add_extra_property(s_online_stat_write *write)
{
 XUSER_PROPERTY *property=&write->properties[write->property_count];
 property->dwPropertyId=60;   // TU2 (12070): 60; TU0: 58
 unsigned char *type=&property->value.type;
 *type=network_leaderboard_property_type(60);
 property->value.i64Data=0;
 write->property_count++;
}

static __forceinline void network_leaderboard_build_stat_write(s_online_stat_write *write, long leaderboard_id, long statistic_count,
    const e_leaderboard_statistic *statistics, const s_network_leaderboard_game_results *game,
    const s_network_leaderboard_player_game_results *player)
{
 write->leaderboard_id=leaderboard_id;
 write->property_count=statistic_count;
 for (long i=0;i<write->property_count;i++)
  network_leaderboard_build_property_from_statistic_and_results(statistics[i],game,player,&write->properties[i]);
 network_leaderboard_stat_write_add_extra_property(write);
}

// @address 0x3dbba0 ?network_leaderboard_write_stats_internal@@YAXJPBUs_network_leaderboard_game_results@@PBUs_network_leaderboard_player_game_results@@_N@Z
void network_leaderboard_write_stats_internal(long managed_session_index, const s_network_leaderboard_game_results *leaderboard_game_results,
    const s_network_leaderboard_player_game_results *player_game_results, bool final_stats_write)
{
 void *session_handle;
 bool should_write=false;
 if (managed_session_get_handle(managed_session_index,&session_handle)) {
  if (leaderboard_game_results->playlist!=0xffff) {
   if (network_leaderboard_globals.global_arbitrated_leaderboard_id!=-1
      && network_leaderboard_globals.hopper_leaderboard_id!=-1
      && network_leaderboard_globals.hopper_skill_leaderboard_id!=-1
      && network_leaderboard_globals.hopper_identifier==leaderboard_game_results->playlist)
    should_write=true;
  } else if (network_leaderboard_globals.global_unarbitrated_leaderboard_id!=-1) {
   should_write=true;
  }
 }
 if (!should_write)
  return;
 if (leaderboard_game_results->matchmade) {
  s_online_stat_write write;
  memset(&write,0,sizeof(write));
  write.leaderboard_id=_online_leaderboard_id_skill;
  write.property_count=3;
  write.properties[0].dwPropertyId=4;
  write.properties[0].value.type=1;
  write.properties[0].value.nData=leaderboard_game_results->draw_probability;
  write.properties[1].dwPropertyId=5;
  write.properties[1].value.type=3;
  write.properties[1].value.dblData=leaderboard_game_results->beta;
  double sigma = ((leaderboard_game_results->tau > (double)0.010001f ? leaderboard_game_results->tau : (double)0.010001f) < (double)0.049999f)
      ? (leaderboard_game_results->tau > (double)0.010001f ? leaderboard_game_results->tau : (double)0.010001f)
      : (double)0.049999f;
  write.properties[2].dwPropertyId=6;
  write.properties[2].value.type=3;
  write.properties[2].value.dblData=sigma;
  network_leaderboard_globals.global_write.timestamp=network_time_get();
  network_leaderboard_globals.global_write.state=online_global_stats_write_initiate(session_handle,1,&write) ? _network_leaderboard_statistic_write_in_progress : _network_leaderboard_statistic_written;
 }
 for (long player_index=0;player_index<16;player_index++) {
  const s_network_leaderboard_player_game_results *player=&player_game_results[player_index];
  if (player->valid
      && player->played) {
   unsigned short identity_flags = (unsigned short)(player->configuration.xuid >> 48);
   bool is_guest=(identity_flags & 15)==9
      && (identity_flags & 192)!=0;
   if (!is_guest && (!final_stats_write
      || player->completed)) {
    if (leaderboard_game_results->matchmade) {
     s_online_stat_write writes[3];
     memset(writes,0,sizeof(writes));
     writes[0].leaderboard_id=_online_leaderboard_id_skill;
     writes[0].property_count=3;
     writes[0].properties[0].dwPropertyId=7;
     writes[0].properties[0].value.type=1;
     writes[0].properties[0].value.nData=player->relative_score;
     writes[0].properties[1].dwPropertyId=8;
     writes[0].properties[1].value.type=1;
     writes[0].properties[1].value.nData=player->properties.team_index;
     writes[0].properties[2].dwPropertyId=9;
     writes[0].properties[2].value.type=1;
     writes[0].properties[2].value.nData=player->properties.hopper_skill_update_weight;
     network_leaderboard_build_stat_write(&writes[1],network_leaderboard_globals.hopper_leaderboard_id,6,k_leaderboard_hopper_skill_statistics,leaderboard_game_results,player);   // TU2 (12070): 6
     network_leaderboard_build_stat_write(&writes[2],network_leaderboard_globals.global_arbitrated_leaderboard_id,11,k_global_statistics,leaderboard_game_results,player);
     network_leaderboard_globals.write_player_stats[player_index].state =
         online_stats_write_initiate(player_index, session_handle, player->identifier, 3, writes) ? _network_leaderboard_statistic_write_in_progress : _network_leaderboard_statistic_written;
    } else {
     s_online_stat_write write;
     memset(&write,0,sizeof(write));
     network_leaderboard_build_stat_write(&write,network_leaderboard_globals.global_unarbitrated_leaderboard_id,2,k_custom_statistics,leaderboard_game_results,player);
     network_leaderboard_globals.write_player_stats[player_index].state =
         online_stats_write_initiate(player_index, session_handle, player->identifier, 1, &write) ? _network_leaderboard_statistic_write_in_progress : _network_leaderboard_statistic_written;
    }
   }
  }
 }
}

static __forceinline bool network_leaderboard_join_to_squad_in_progress()
{
  c_network_session *session = 0;
  if (network_life_cycle_globals_get()->initialized)
    session = network_life_cycle_globals_get()->manager.m_target_session;
  return !session->disconnected()
      && session->session_type() == _network_session_type_squad;
}

// match: 0x3dc1f8: early inlining retains both get_allowed calls.
static __forceinline const s_network_session_matchmaking_hopper *network_leaderboard_get_hopper(
    const c_network_session_parameter_matchmaking_hopper *parameter)
{
  const s_network_session_matchmaking_hopper *result = 0;
  if (parameter->get_allowed())
    result = &parameter->m_data;
  return result;
}

static __forceinline e_online_leaderboard_id online_constant_get_hopper_leaderboard_id_by_xlast_index(long xlast_index)
{
  e_online_leaderboard_id hopper_leaderboard_id = k_online_leaderboard_id_none;
  hopper_leaderboard_id = (e_online_leaderboard_id)(xlast_index * 3 + 3);
  return hopper_leaderboard_id;
}
static __forceinline e_online_leaderboard_id online_constant_get_hopper_skill_leaderboard_id_by_xlast_index(long xlast_index, bool ranked)
{
  e_online_leaderboard_id hopper_skill_leaderboard_id = k_online_leaderboard_id_none;
  if (ranked)
    hopper_skill_leaderboard_id = (e_online_leaderboard_id)(xlast_index * 3 + 4);
  else
    hopper_skill_leaderboard_id = (e_online_leaderboard_id)(xlast_index * 3 + 5);
  return hopper_skill_leaderboard_id;
}
// @address 0x3dc1f8 ?network_leaderboard_update_leaderboards@@YAXXZ
void network_leaderboard_update_leaderboards(void)
{
 if (network_leaderboard_join_to_squad_in_progress())
  return;
 c_network_session *session = 0;
 unsigned short playlist = 0xffff;
 long playlist_skill_leaderboard = -1;
 long playlist_leaderboard = -1;
 bool update = true;
 if (network_life_cycle_in_squad_session_inline(&session)
      && session->session_class() == _network_session_class_xbox_live) {
  if (session->current_local_state() == _network_session_state_election) {
   update = false;
  } else if (session->established()) {
   const c_network_session_parameters *parameters = session->get_session_parameters();
   if (parameters->m_parameters.matchmaking_hopper.get_allowed()) {
    const s_network_session_matchmaking_hopper *hopper = network_leaderboard_get_hopper(&parameters->m_parameters.matchmaking_hopper);
    if (hopper->hopper_identifier != 0xffff) {
     playlist = hopper->hopper_identifier;
     playlist_skill_leaderboard = online_constant_get_hopper_leaderboard_id_by_xlast_index(hopper->xlast_index);
     playlist_leaderboard = online_constant_get_hopper_skill_leaderboard_id_by_xlast_index(hopper->xlast_index, hopper->is_ranked);
    }
   }
  }
 }
 s_network_leaderboard_globals *globals = &network_leaderboard_globals;
 if (update
      && (playlist != globals->hopper_identifier || playlist_skill_leaderboard != globals->hopper_leaderboard_id
      || playlist_leaderboard != globals->hopper_skill_leaderboard_id))
 {
  for (long user_index = 0; user_index < 4; user_index++) {
   s_network_leaderboard_query_user_statistics *user = &globals->query_user_stats[user_index];
   if (user->valid) {
    network_leaderboard_clear_user_stats(user_index, _network_leaderboard_player_stats_clear_hopper);
    user->queried_stats.state = _network_leaderboard_statistics_query_none;
   }
  }
  globals->hopper_identifier = playlist;
  globals->hopper_leaderboard_id = (e_online_leaderboard_id)playlist_skill_leaderboard;
  globals->hopper_skill_leaderboard_id = (e_online_leaderboard_id)playlist_leaderboard;
 }
}
