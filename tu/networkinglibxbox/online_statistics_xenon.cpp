// networkinglibxbox/online_statistics_xenon.obj: from the records 0x407fd8 0x407fe8 0x408010 0x408020 0x408090 0x408128 0x408238 0x408300 0x4084b8 0x408530 0x408758 0x408850
// @compiler xdk6130
// @flags /TP /O2 /Oc
#include "cseries/cseries_wrapped.h"
#include <stddef.h>
#include "cseries/cseries.h"
// @address 0x41eb10 ?start@c_statistics_write_overlapped_task@@UAAKPAX@Z
// @address 0x41f020 ?online_stats_query_get_results@@YA_NJPAUs_online_stat_query_result@@@Z
// @address 0x8e6688 ?g_online_statistics_globals@@3Us_online_statistics_globals@@A
// @address 0x21efb0 ?overlapped_task_block_until_finished@@YAXPAVc_overlapped_task@@@Z
// @address 0x21ed28 ?reset@c_overlapped_task@@UAAXXZ
// @address 0x21ed90 ?is_result_successful@c_overlapped_task@@UAA_NKKK@Z
// @address 0x233de8 ?complete@c_overlapped_task@@UAAXXZ
// @address 0x233de8 ?failure@c_overlapped_task@@UAAXKKK@Z
// @address 0x233de8 ?success@c_overlapped_task@@UAAXK@Z
// @address 0x233de8 ?update@c_overlapped_task@@UAAXK@Z
#include <xtl.h>
#include <string.h>
#include "networking/online/online_statistics_xenon_types.h"
#include "networking/online/online_statistics_xenon_constants.h"
#include "cseries/async_xoverlapped.h"
#include "cseries/async_xoverlapped_memory.h"
#include "networking/online/online_statistics_xenon.h"
#include "networking/online/online_xenon.h"
#include "networking/session/network_managed_session.h"
#include "networking/online/overlapped_allocation_marker_types.h"
#include "networking/online/online_stats_query_status_types.h"

struct s_internal_leaderboard_write;
struct s_online_stat_query;
struct s_online_stat_write;
#include "cseries/async_xoverlapped_allocation.h"




#include "cseries/async_xoverlapped_types.h"


s_online_statistics_globals g_online_statistics_globals;

// @rdata 0x82025bc0..0x820266dc
static const s_online_column_map k_online_statistics_global_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_global_arbitrated_experience_base },
    { 0x0005, 0, _online_leaderboard_column_id_global_arbitrated_experience_penalty },
    { 0x0007, 0, _online_leaderboard_column_id_global_arbitrated_highest_skill_level_attained },
    { 0x0009, 0, _online_leaderboard_column_id_global_arbitrated_matchmade_ranked_games_completed },
    { 0x000a, 0, _online_leaderboard_column_id_global_arbitrated_matchmade_ranked_games_played },
    { 0x000b, 0, _online_leaderboard_column_id_global_arbitrated_matchmade_ranked_games_won },
    { 0x000c, 0, _online_leaderboard_column_id_global_arbitrated_matchmade_unranked_games_completed },
    { 0x000d, 0, _online_leaderboard_column_id_global_arbitrated_matchmade_unranked_games_played },
    { 0x000e, 0, _online_leaderboard_column_id_global_arbitrated_matchmade_unranked_games_won },
    { 0x0006, 0, _online_leaderboard_column_id_global_arbitrated_first_game_played_date },
    { 0x0008, 0, _online_leaderboard_column_id_global_arbitrated_last_game_played_date },
};

static const s_online_column_map k_online_statistics_custom_games_columns[] =
{
    { 0x0001, 0, _online_leaderboard_column_id_global_unarbitrated_custom_games_completed },
    { 0x0003, 0, _online_leaderboard_column_id_global_unarbitrated_custom_games_won },
};

static const s_online_column_map k_online_statistics_hopper_skill_columns[] =
{
    { 0x003f, 0, _online_leaderboard_column_id_skill_mu },
    { 0x0040, 0, _online_leaderboard_column_id_skill_sigma },
};

// Hopper suffixes are XLAST indices. TU2 (12070): six columns a playlist (ids 5 and 6 are the playlist experience
// pair); TU0 had four, columns 15 + 4h.
static const s_online_column_map k_online_statistics_hopper_0_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_0_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_0_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_0_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_0_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_0_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_0_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_1_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_1_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_1_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_1_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_1_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_1_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_1_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_2_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_2_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_2_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_2_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_2_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_2_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_2_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_3_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_3_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_3_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_3_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_3_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_3_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_3_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_4_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_4_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_4_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_4_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_4_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_4_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_4_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_5_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_5_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_5_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_5_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_5_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_5_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_5_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_6_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_6_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_6_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_6_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_6_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_6_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_6_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_7_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_7_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_7_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_7_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_7_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_7_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_7_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_8_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_8_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_8_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_8_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_8_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_8_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_8_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_9_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_9_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_9_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_9_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_9_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_9_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_9_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_10_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_10_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_10_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_10_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_10_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_10_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_10_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_11_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_11_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_11_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_11_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_11_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_11_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_11_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_12_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_12_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_12_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_12_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_12_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_12_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_12_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_13_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_13_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_13_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_13_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_13_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_13_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_13_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_14_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_14_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_14_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_14_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_14_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_14_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_14_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_15_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_15_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_15_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_15_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_15_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_15_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_15_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_16_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_16_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_16_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_16_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_16_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_16_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_16_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_17_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_17_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_17_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_17_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_17_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_17_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_17_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_18_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_18_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_18_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_18_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_18_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_18_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_18_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_19_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_19_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_19_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_19_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_19_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_19_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_19_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_20_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_20_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_20_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_20_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_20_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_20_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_20_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_21_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_21_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_21_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_21_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_21_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_21_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_21_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_22_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_22_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_22_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_22_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_22_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_22_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_22_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_23_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_23_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_23_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_23_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_23_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_23_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_23_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_24_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_24_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_24_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_24_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_24_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_24_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_24_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_25_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_25_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_25_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_25_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_25_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_25_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_25_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_26_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_26_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_26_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_26_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_26_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_26_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_26_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_27_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_27_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_27_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_27_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_27_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_27_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_27_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_28_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_28_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_28_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_28_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_28_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_28_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_28_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_29_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_29_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_29_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_29_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_29_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_29_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_29_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_30_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_30_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_30_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_30_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_30_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_30_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_30_experience_penalty },
};

static const s_online_column_map k_online_statistics_hopper_31_columns[] =
{
    { 0x0004, 0, _online_leaderboard_column_id_hopper_31_skill },
    { 0x0001, 0, _online_leaderboard_column_id_hopper_31_games_completed },
    { 0x0002, 0, _online_leaderboard_column_id_hopper_31_games_played },
    { 0x0003, 0, _online_leaderboard_column_id_hopper_31_games_won },
    { 0x0005, 0, _online_leaderboard_column_id_hopper_31_experience_base },
    { 0x0006, 0, _online_leaderboard_column_id_hopper_31_experience_penalty },
};

static const s_online_leaderboard_column_map k_online_statistics_column_views[] =
{
    { 0xffff0000, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000001, k_online_statistics_global_columns, 0x0000000b },
    { 0x00000003, k_online_statistics_custom_games_columns, 0x00000002 },
    { 0x00000002, k_online_statistics_hopper_0_columns, 0x00000006 },
    { 0xffff0001, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0001, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000004, k_online_statistics_hopper_1_columns, 0x00000006 },
    { 0xffff0002, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0002, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000005, k_online_statistics_hopper_2_columns, 0x00000006 },
    { 0xffff0003, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0003, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000006, k_online_statistics_hopper_3_columns, 0x00000006 },
    { 0xffff0004, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0004, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000007, k_online_statistics_hopper_4_columns, 0x00000006 },
    { 0xffff0005, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0005, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000008, k_online_statistics_hopper_5_columns, 0x00000006 },
    { 0xffff0006, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0006, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000009, k_online_statistics_hopper_6_columns, 0x00000006 },
    { 0xffff0007, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0007, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000000a, k_online_statistics_hopper_7_columns, 0x00000006 },
    { 0xffff0008, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0008, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000000b, k_online_statistics_hopper_8_columns, 0x00000006 },
    { 0xffff0009, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0009, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000000c, k_online_statistics_hopper_9_columns, 0x00000006 },
    { 0xffff000a, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe000a, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000000d, k_online_statistics_hopper_10_columns, 0x00000006 },
    { 0xffff000b, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe000b, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000000e, k_online_statistics_hopper_11_columns, 0x00000006 },
    { 0xffff000c, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe000c, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000000f, k_online_statistics_hopper_12_columns, 0x00000006 },
    { 0xffff000d, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe000d, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000010, k_online_statistics_hopper_13_columns, 0x00000006 },
    { 0xffff000e, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe000e, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000011, k_online_statistics_hopper_14_columns, 0x00000006 },
    { 0xffff000f, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe000f, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000012, k_online_statistics_hopper_15_columns, 0x00000006 },
    { 0xffff0010, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0010, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000013, k_online_statistics_hopper_16_columns, 0x00000006 },
    { 0xffff0011, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0011, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000014, k_online_statistics_hopper_17_columns, 0x00000006 },
    { 0xffff0012, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0012, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000015, k_online_statistics_hopper_18_columns, 0x00000006 },
    { 0xffff0013, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0013, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000016, k_online_statistics_hopper_19_columns, 0x00000006 },
    { 0xffff0014, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0014, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000021, k_online_statistics_hopper_20_columns, 0x00000006 },
    { 0xffff0015, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0015, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000018, k_online_statistics_hopper_21_columns, 0x00000006 },
    { 0xffff0016, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0016, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000019, k_online_statistics_hopper_22_columns, 0x00000006 },
    { 0xffff0017, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0017, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000001a, k_online_statistics_hopper_23_columns, 0x00000006 },
    { 0xffff0018, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0018, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000001b, k_online_statistics_hopper_24_columns, 0x00000006 },
    { 0xffff0019, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0019, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000001c, k_online_statistics_hopper_25_columns, 0x00000006 },
    { 0xffff001a, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe001a, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000001d, k_online_statistics_hopper_26_columns, 0x00000006 },
    { 0xffff001b, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe001b, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000001e, k_online_statistics_hopper_27_columns, 0x00000006 },
    { 0xffff001c, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe001c, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x0000001f, k_online_statistics_hopper_28_columns, 0x00000006 },
    { 0xffff001d, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe001d, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000020, k_online_statistics_hopper_29_columns, 0x00000006 },
    { 0xffff001e, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe001e, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000017, k_online_statistics_hopper_30_columns, 0x00000006 },
    { 0xffff001f, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe001f, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0x00000022, k_online_statistics_hopper_31_columns, 0x00000006 },
    { 0xffff0020, k_online_statistics_hopper_skill_columns, 0x00000002 },
    { 0xfffe0020, k_online_statistics_hopper_skill_columns, 0x00000002 },
};
// @rdata-end

// @address 0x75a308 k_online_leaderboard_id_map
unsigned long k_online_leaderboard_id_map[] =
{
    0xffff0000,
    0x00000001,
    0x00000003,
    0x00000002,
    0xffff0001,
    0xfffe0001,
    0x00000004,
    0xffff0002,
    0xfffe0002,
    0x00000005,
    0xffff0003,
    0xfffe0003,
    0x00000006,
    0xffff0004,
    0xfffe0004,
    0x00000007,
    0xffff0005,
    0xfffe0005,
    0x00000008,
    0xffff0006,
    0xfffe0006,
    0x00000009,
    0xffff0007,
    0xfffe0007,
    0x0000000a,
    0xffff0008,
    0xfffe0008,
    0x0000000b,
    0xffff0009,
    0xfffe0009,
    0x0000000c,
    0xffff000a,
    0xfffe000a,
    0x0000000d,
    0xffff000b,
    0xfffe000b,
    0x0000000e,
    0xffff000c,
    0xfffe000c,
    0x0000000f,
    0xffff000d,
    0xfffe000d,
    0x00000010,
    0xffff000e,
    0xfffe000e,
    0x00000011,
    0xffff000f,
    0xfffe000f,
    0x00000012,
    0xffff0010,
    0xfffe0010,
    0x00000013,
    0xffff0011,
    0xfffe0011,
    0x00000014,
    0xffff0012,
    0xfffe0012,
    0x00000015,
    0xffff0013,
    0xfffe0013,
    0x00000016,
    0xffff0014,
    0xfffe0014,
    0x00000021,
    0xffff0015,
    0xfffe0015,
    0x00000018,
    0xffff0016,
    0xfffe0016,
    0x00000019,
    0xffff0017,
    0xfffe0017,
    0x0000001a,
    0xffff0018,
    0xfffe0018,
    0x0000001b,
    0xffff0019,
    0xfffe0019,
    0x0000001c,
    0xffff001a,
    0xfffe001a,
    0x0000001d,
    0xffff001b,
    0xfffe001b,
    0x0000001e,
    0xffff001c,
    0xfffe001c,
    0x0000001f,
    0xffff001d,
    0xfffe001d,
    0x00000020,
    0xffff001e,
    0xfffe001e,
    0x00000017,
    0xffff001f,
    0xfffe001f,
    0x00000022,
    0xffff0020,
    0xfffe0020,
};

class c_statistics_query_overlapped_task : public c_overlapped_task
{
public:
    __forceinline c_statistics_query_overlapped_task(const char *file, long line) : c_overlapped_task(file, line) {}
    virtual const char *get_context_string() const;
    virtual unsigned long start(void *overlapped);
    __forceinline XUSER_STATS_READ_RESULTS *get_results() { return (XUSER_STATS_READ_RESULTS *)m_result_buffer; }
    __forceinline void initialize(long user_count, const unsigned __int64 *user_xuids, long query_count, const XUSER_STATS_SPEC *queries)
    {
        memset(m_xuids, 0, sizeof(m_xuids));
        memset(m_queries, 0, sizeof(m_queries));
        memset(m_result_buffer, 0, sizeof(m_result_buffer));
        m_xuid_count = user_count;
        memcpy(m_xuids, user_xuids, user_count * sizeof(unsigned __int64));
        m_query_count = query_count;
        memcpy(m_queries, queries, query_count * sizeof(XUSER_STATS_SPEC));
        m_result_size = sizeof(m_result_buffer);
    }
private:
    char m_result_buffer[1024];
    unsigned long m_result_size;
    long m_xuid_count;
    unsigned __int64 m_xuids[4];
    long m_query_count;
    XUSER_STATS_SPEC m_queries[4];
};

#include "networking/online/online_statistics_tasks.h"





const char *c_statistics_query_overlapped_task::get_context_string() const
{
    return "stats-query";
}

unsigned long c_statistics_query_overlapped_task::start(void *overlapped)
{
    unsigned long result = XUserReadStats(0, m_xuid_count, m_xuids, m_query_count, m_queries,
        &m_result_size, (XUSER_STATS_READ_RESULTS *)m_result_buffer, (XOVERLAPPED *)overlapped);
    return result;
}

const char *c_statistics_write_overlapped_task::get_context_string() const
{
    return "stats-write";
}

unsigned long c_statistics_write_overlapped_task::start(void *overlapped)
{
    unsigned long result = E_FAIL;
    if (((unsigned char)::online_is_connected_to_live()))
    {
        if (managed_session_handle_valid(m_session_handle))
            result = XSessionWriteStats(m_session_handle, m_xuid, m_write_count, m_views, (XOVERLAPPED *)overlapped);
    }
    return result;
}

void c_statistics_write_overlapped_task::initialize(void *session, unsigned __int64 xuid, long write_count,
    const s_internal_leaderboard_write *leaderboard_writes)
{
    m_session_handle = session;
    m_xuid = xuid;
    m_write_count = write_count;
    memcpy(m_leaderboard_writes, leaderboard_writes, write_count * sizeof(s_internal_leaderboard_write));
    for (long write_index = 0; write_index < m_write_count; write_index++)
    {
        XSESSION_VIEW_PROPERTIES *view = &m_views[write_index];
        s_internal_leaderboard_write *write = &m_leaderboard_writes[write_index];
        view->dwViewId = write->leaderboard_id;
        view->dwNumProperties = write->property_count;
        view->pProperties = write->properties;
    }
}

void online_statistics_initialize()
{
    memset(&g_online_statistics_globals, 0, sizeof(g_online_statistics_globals));
    g_online_statistics_globals.global_stat_write = new (0, 0, _overlapped_allocation_marker) c_statistics_write_overlapped_task(0, 0);
    for (long query_index = 0; query_index < 4; query_index++)
        g_online_statistics_globals.user_stat_queries[query_index] = new (0, 0, _overlapped_allocation_marker) c_statistics_query_overlapped_task(0, 0);
    for (long write_index = 0; write_index < 16; write_index++)
        g_online_statistics_globals.player_stat_writes[write_index] = new (0, 0, _overlapped_allocation_marker) c_statistics_write_overlapped_task(0, 0);
    g_online_statistics_globals.initialized = true;
}

// @address 0x41ed28 online_statistics_dispose
extern "C" void online_statistics_dispose()
{
    c_overlapped_task *global_write_task = g_online_statistics_globals.global_stat_write;
    global_write_task->~c_overlapped_task();
    overlapped_free(global_write_task);
    for (long query_index = 0; query_index < 4; query_index++)
    {
        c_overlapped_task *query_task = g_online_statistics_globals.user_stat_queries[query_index];
        query_task->~c_overlapped_task();
        overlapped_free(query_task);
    }
    for (long write_index = 0; write_index < 16; write_index++)
    {
        c_overlapped_task *write_task = g_online_statistics_globals.player_stat_writes[write_index];
        write_task->~c_overlapped_task();
        overlapped_free(write_task);
    }
    memset(&g_online_statistics_globals, 0, sizeof(g_online_statistics_globals));
    g_online_statistics_globals.initialized = false;
}

static __forceinline unsigned short online_statistics_xenon_column_id_by_view_get(long column, long view)
{
    unsigned long result = (unsigned long)-1;
    const s_online_leaderboard_column_map *current_view = &k_online_statistics_column_views[view];
    for (long index = 0; index < current_view->column_map_count; index++)
    {
        if (current_view->column_map[index].column_id == column)
        {
            result = current_view->column_map[index].live_column_id;
            break;
        }
    }
    return (unsigned short)result;
}

// @address 0x41edf0 ?online_stats_query_initiate@@YA_NJJPA_KJPBUs_online_stat_query@@@Z
bool online_stats_query_initiate(long user_index, long user_count, unsigned __int64 * user_xuids, long query_count, struct s_online_stat_query const * queries)
{
    // match: 0x41edf0: value range assumption guides branch lowering
    __assume(user_count == 1);
    XUSER_STATS_SPEC stat_queries[4];
    unsigned __int64 xuids[16];
    memset(stat_queries, 0, sizeof(stat_queries));
    for (long user = 0; user < user_count; user++)
        xuids[user] = user_xuids[user];
    for (long query_index = 0; query_index < query_count; query_index++)
    {
        const s_online_stat_query *current_query = &queries[query_index];
        XUSER_STATS_SPEC *current_stat_spec = &stat_queries[query_index];
        current_stat_spec->dwViewId = k_online_leaderboard_id_map[current_query->leaderboard_id];
        current_stat_spec->dwNumColumnIds = current_query->column_count;
        for (long column_index = 0; column_index < current_query->column_count; column_index++)
            current_stat_spec->rgwColumnIds[column_index] = online_statistics_xenon_column_id_by_view_get(
                current_query->columns[column_index], current_query->leaderboard_id);
    }
    g_online_statistics_globals.user_stat_queries[user_index]->initialize(user_count, xuids, query_count, stat_queries);
    return ::overlapped_task_start_internal(g_online_statistics_globals.user_stat_queries[user_index],
        (char const *)("..\\networking\\online\\online_statistics_xenon.cpp"), 314);
}

e_online_stats_query_status online_stats_query_get_status(long user_index)
{
    short task_state = g_online_statistics_globals.user_stat_queries[user_index]->get_task_state();
    e_online_stats_query_status result = _online_stats_query_none;
    switch (task_state)
    {
    case _overlapped_task_state_starting:
    case _overlapped_task_state_pending:
    case _overlapped_task_state_completing:
        result = _online_stats_query_in_progress;
        break;
    case _overlapped_task_state_succeeded:
        result = _online_stats_query_complete;
        break;
    case _overlapped_task_state_failed:
        result = _online_stats_query_failed;
        break;
    case _overlapped_task_state_none:
        result = _online_stats_query_none;
        break;
    default:
        result = _online_stats_query_none;
        break;
    }
    return result;
}


static __forceinline long online_statistics_xenon_leaderboard_by_id(unsigned long id)
{
    long result = -1;
    for (unsigned long index = 0; index < 99; index++)
    {
        if (k_online_leaderboard_id_map[index] == id)
        {
            result = index;
            break;
        }
    }
    return result;
}

static __forceinline long online_statistics_xenon_column_by_id_and_view(unsigned short id, unsigned long view)
{
    long result = -1;
    for (unsigned long view_index = 0; view_index < 99; view_index++)
    {
        const s_online_leaderboard_column_map *current_view = &k_online_statistics_column_views[view_index];
        if ((unsigned long)current_view->leaderboard_id == view)
        {
            long column_index = 0;
            if (current_view->column_map_count > 0)
            {
                for (; column_index < current_view->column_map_count; column_index++)
                {
                    if (current_view->column_map[column_index].live_column_id == id)
                    {
                        result = current_view->column_map[column_index].column_id;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

bool online_stats_query_get_results(long user_index, s_online_stat_query_result *result_out)
{
    bool result = false;
    memset(result_out, 0, sizeof(*result_out));
    XUSER_STATS_READ_RESULTS *results = g_online_statistics_globals.user_stat_queries[user_index]->get_results();
    if (results->dwNumViews > 4)
        goto invalid_results;
    result_out->leaderboard_count = results->dwNumViews;
    for (long leaderboard_index = 0; leaderboard_index < result_out->leaderboard_count; leaderboard_index++)
    {
        s_online_stat_query_leaderboard_result *leaderboard_result_out = &result_out->leaderboard_results[leaderboard_index];
        XUSER_STATS_VIEW *view = &results->pViews[leaderboard_index];
        if (view->dwNumRows > 16)
            goto invalid_results;
        leaderboard_result_out->leaderboard_id = online_statistics_xenon_leaderboard_by_id(view->dwViewId);
        leaderboard_result_out->player_count = view->dwNumRows;
        for (long player_index = 0; player_index < leaderboard_result_out->player_count; player_index++)
        {
            XUSER_STATS_ROW *row = &view->pRows[player_index];
            s_online_player_stat_collection *player_stat_collection = &leaderboard_result_out->player_stats[player_index];
            if (row->dwNumColumns > 32)
                goto invalid_results;
            player_stat_collection->xuid = row->xuid;
            csstrnzcpy(player_stat_collection->gamertag, row->szGamertag, 16);
            player_stat_collection->stat_count = row->dwNumColumns;
            for (long stat_index = 0; stat_index < player_stat_collection->stat_count; stat_index++)
            {
                XUSER_STATS_COLUMN *column = &row->pColumns[stat_index];
                s_online_stat *stat = &player_stat_collection->stats[stat_index];
                stat->id = online_statistics_xenon_column_by_id_and_view(column->wColumnId, view->dwViewId);
                stat->data = column->Value;
            }
        }
    }
    result = true;
invalid_results:
    return result;
}

static __forceinline unsigned long online_statistics_xenon_leaderboard_id_get(long leaderboard_id) { return k_online_leaderboard_id_map[leaderboard_id]; }
static __forceinline unsigned long online_statistics_xenon_property_id_get(long property_id) { return k_online_property_id_map[property_id]; }

// @address 0x41f248 ?online_global_stats_write_initiate@@YA_NPAXJPBUs_online_stat_write@@@Z
bool online_global_stats_write_initiate(void * session_handle, long write_count, struct s_online_stat_write const * stat_writes)
{
    // match: 0x41f248: value range assumption guides branch lowering
    __assume(write_count == 1);
    bool success = false;
    s_internal_leaderboard_write leaderboard_writes[4];
    memset(leaderboard_writes, 0, sizeof(leaderboard_writes));
    for (long write_index = 0; write_index < write_count; write_index++)
    {
        s_internal_leaderboard_write *current_write = &leaderboard_writes[write_index];
        const s_online_stat_write *write = &stat_writes[write_index];
        current_write->leaderboard_id = online_statistics_xenon_leaderboard_id_get(write->leaderboard_id);
        current_write->property_count = write->property_count;
        for (long property_index = 0; property_index < write->property_count; property_index++)
        {
            XUSER_PROPERTY *current_property = &current_write->properties[property_index];
            const XUSER_PROPERTY *property = &write->properties[property_index];
            current_property->dwPropertyId = online_statistics_xenon_property_id_get(property->dwPropertyId);
            current_property->value = property->value;
        }
    }
    (g_online_statistics_globals.global_stat_write)
        ->initialize((void *)(session_handle), 0, write_count, leaderboard_writes);
    success = ::overlapped_task_start_internal(g_online_statistics_globals.global_stat_write,
        (char const *)("..\\networking\\online\\online_statistics_xenon.cpp"), 492);
    return success;
}

// @address 0x41f340 ?online_stats_write_initiate@@YA_NJPAX_KJPBUs_online_stat_write@@@Z
bool online_stats_write_initiate(long player_index, void * session_handle, unsigned __int64 xuid, long write_count, struct s_online_stat_write const * stat_writes)
{
    s_internal_leaderboard_write leaderboard_writes[4];
    memset(leaderboard_writes, 0, sizeof(leaderboard_writes));
    for (long write_index = 0; write_index < write_count; ++write_index)
    {
        s_internal_leaderboard_write *current_write = &leaderboard_writes[write_index];
        const s_online_stat_write *source_write = &stat_writes[write_index];
        current_write->leaderboard_id = online_statistics_xenon_leaderboard_id_get(source_write->leaderboard_id);
        current_write->property_count = source_write->property_count;
        for (long property_index = 0; property_index < source_write->property_count; ++property_index)
        {
            XUSER_PROPERTY *current_property = &current_write->properties[property_index];
            const XUSER_PROPERTY *source_property = &source_write->properties[property_index];
            current_property->dwPropertyId = online_statistics_xenon_property_id_get(source_property->dwPropertyId);
            current_property->value = source_property->value;
        }
    }
    (g_online_statistics_globals.player_stat_writes[player_index])
        ->initialize((void *)(session_handle), xuid, write_count, leaderboard_writes);
    return ::overlapped_task_start_internal(g_online_statistics_globals.player_stat_writes[player_index],
        (char const *)("..\\networking\\online\\online_statistics_xenon.cpp"), 580);
}
