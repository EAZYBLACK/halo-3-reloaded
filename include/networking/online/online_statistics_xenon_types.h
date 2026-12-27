#ifndef NETWORKING_ONLINE_ONLINE_STATISTICS_XENON_TYPES_H
#define NETWORKING_ONLINE_ONLINE_STATISTICS_XENON_TYPES_H
#include <xtl.h>

struct s_online_stat_query { long leaderboard_id; long column_count; long columns[32]; };

struct s_online_stat
{
    long id;
    XUSER_DATA data;
};
struct s_online_player_stat_collection
{
    unsigned __int64 xuid;
    char gamertag[16];
    long stat_count;
    s_online_stat stats[32];
};
struct s_online_stat_query_leaderboard_result
{
    long leaderboard_id;
    long player_count;
    s_online_player_stat_collection player_stats[16];
};
struct s_online_stat_query_result
{
    long leaderboard_count;
    s_online_stat_query_leaderboard_result leaderboard_results[4];
};

class c_statistics_query_overlapped_task;
class c_statistics_write_overlapped_task;

struct s_online_statistics_globals
{
    bool initialized;
    c_statistics_query_overlapped_task *user_stat_queries[4];
    c_statistics_write_overlapped_task *global_stat_write;
    c_statistics_write_overlapped_task *player_stat_writes[16];
};

#endif
