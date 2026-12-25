#ifndef GAME_GAME_RESULTS_PACKET_H
#define GAME_GAME_RESULTS_PACKET_H

#include "game/game_results_player_data.h"
#include "game/game_results_damage_statistics_types.h"
#include "game/game_results_statistic_shared_types.h"
#include <stddef.h>

// Elements of s_game_results_incremental_update (game/game_results_incremental_update.h).
struct s_game_results_player_data_update
{
    bool valid;
    bool data_valid;
    s_game_results_player_data data;
};
struct s_game_results_team_data_update
{
    bool valid;
    bool data_valid;
    union
    {
        unsigned char data[4];
        struct
        {
            bool flag;
            signed char standing;
            short final_score;
        };
    };
};
struct s_game_results_player_statistics_update
{
    bool valid;
    bool statistics_valid;
    s_integer_statistic statistics[51];
    bool medals_valid;
    s_integer_statistic medals[58];
    bool achievements_valid;
    s_integer_statistic achievements[49];
    s_game_results_damage_statistics damage[61];
};
struct s_game_results_player_vs_player_statistics_update
{
    bool valid;
    s_integer_statistic statistics[2];
};
struct s_game_results_team_statistics_update
{
    bool valid;
    s_integer_statistic statistics[51];
};
struct s_game_results_machine_data_update
{
    bool valid;
    char pad1;
    unsigned char identifier[6];
    bool exists;
    bool connected_to_host;
    bool host;
    bool initial_host;
    bool voluntary_quit;
    char padd;
    unsigned char bandwidth_events[10];
};

typedef char game_results_packet_player_size[(sizeof(s_game_results_player_data_update) == 0x138) ? 1 : -1];
typedef char game_results_packet_player_data_offset[(offsetof(s_game_results_player_data_update, data) == 8) ? 1 : -1];
typedef char game_results_packet_team_size[(sizeof(s_game_results_team_data_update) == 6) ? 1 : -1];
typedef char game_results_packet_player_statistics_58_offset[
    (offsetof(s_game_results_player_statistics_update, medals) == 0x6a) ? 1 : -1];
typedef char game_results_packet_player_statistics_49_offset[
    (offsetof(s_game_results_player_statistics_update, achievements) == 0xe0) ? 1 : -1];
typedef char game_results_packet_player_statistics_size[(sizeof(s_game_results_player_statistics_update) == 0x41e) ? 1 : -1];
typedef char game_results_packet_player_vs_player_statistics_size[
    (sizeof(s_game_results_player_vs_player_statistics_update) == 6) ? 1 : -1];
typedef char game_results_packet_team_statistics_size[(sizeof(s_game_results_team_statistics_update) == 0x68) ? 1 : -1];
typedef char game_results_packet_machine_size[(sizeof(s_game_results_machine_data_update) == 0x18) ? 1 : -1];
typedef char game_results_packet_machine_bandwidth_estimate_offset[
    (offsetof(s_game_results_machine_data_update, bandwidth_events) == 0xe) ? 1 : -1];

class c_bitstream;
struct s_game_results_incremental_update;
extern "C" void game_results_encode_player_data(c_bitstream *bitstream, const s_game_results_incremental_update *player_data);

#endif
