#ifndef NETWORKING_LOGIC_NETWORK_LEADERBOARD_GLOBALS_TYPES_H
#define NETWORKING_LOGIC_NETWORK_LEADERBOARD_GLOBALS_TYPES_H
#include "networking/logic/logic_managed_user_types.h"
#include "interface/online_leaderboard_id_types.h"
#include "networking/logic/network_leaderboard.h"
#include "networking/logic/storage/network_http_buffer_downloader.h"

struct s_network_leaderboard_write_slot { long state; long value; };

// Query initialization uses this alternate view of each user record (see network_leaderboard_add_users in
// user_interface_text.cpp). On 64-bit, c_http_stored_buffer_downloader<128> grows due to 8-byte pointers, so
// s_leaderboard_user::query_downloader_storage must match its exact end offset to prevent users[i] from overflowing
// into users[i+1] and breaking multi-player Live stats / Matchmaking playlist loading.
struct s_network_leaderboard_query_user_statistics
{
    bool valid;
    long controller_index;
    qword xuid;
    wchar_t gamertag[16];
    union {
        char statistics[520];   // TU2 (12070): 520 (22 statistics); TU0: 472
        struct { long connection_state; char statistics_data[516]; };
    };
    c_http_stored_buffer_downloader<128> downloader;
    long highest_skill_update_state;
    long highest_skill;
};

// The same memory as s_network_leaderboard_query_user_statistics, seen the way the code here uses it.
struct s_leaderboard_user {
  bool valid;
  long controller_index;
  unsigned __int64 xuid;
  wchar_t gamertag[16];
  long state;
  unsigned char initiate_flag;
  unsigned long query_time;
  long failure_count;
  s_managed_user_property_data statistics[22];   // TU2 (12070): 22; TU0: 20
  // Tail of the query-time c_http_stored_buffer_downloader<128>, constructed at
  // +0x238 during query init (TU2; TU0 +0x208) (its head overlaps statistics[]; see
  // s_network_leaderboard_query_user_statistics above); untouched by
  // steady-state leaderboard code.
#ifdef HALO3_64BIT
  char query_downloader_storage[offsetof(s_network_leaderboard_query_user_statistics, highest_skill_update_state) - 0x250];
#else
  char query_downloader_storage[0x948 - 0x250];
#endif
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
  s_leaderboard_user query_user_stats[4];
  s_network_leaderboard_write_slot slots[17];
};

typedef char leaderboard_query_user_size_check[
    (sizeof(s_network_leaderboard_query_user_statistics) == sizeof(s_leaderboard_user)) ? 1 : -1];
typedef char leaderboard_query_retry_offset_check[
    (offsetof(s_network_leaderboard_query_user_statistics, highest_skill_update_state)
    == offsetof(s_leaderboard_user, highest_skill_update_state)) ? 1 : -1];
typedef char leaderboard_query_state_offset_check[
    (offsetof(s_network_leaderboard_query_user_statistics, highest_skill)
    == offsetof(s_leaderboard_user, highest_skill)) ? 1 : -1];

typedef char leaderboard_highest_skill_state_offset[
    (sizeof(void *) != 4 || ((offsetof(s_network_leaderboard_query_user_statistics, highest_skill_update_state) == 0x948))) ? 1 : -1];
typedef char leaderboard_connection_state_offset[(offsetof(s_network_leaderboard_query_user_statistics, connection_state) == 0x30) ? 1 : -1];

typedef char leaderboard_user_gamertag_offset[(offsetof(s_leaderboard_user, gamertag) == 0x10) ? 1 : -1];

#endif
