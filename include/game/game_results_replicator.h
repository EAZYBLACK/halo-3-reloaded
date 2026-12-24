#ifndef GAME_GAME_RESULTS_REPLICATOR_H
#define GAME_GAME_RESULTS_REPLICATOR_H
#include "game/game_results_team_data_types.h"
#include "game/game_results_player_data.h"
#include "game/game_results_statistics_types.h"
struct s_results_players { s_game_results_player_data player[16]; };
struct s_results_statistics { union { char data[19424]; s_game_results_statistics values; }; };
struct s_game_results_machine_data { union { char data[352]; s_entry machine[16]; }; };
struct s_game_results_incremental
{
    bool finalized;
    bool started;
    long start_time;
    bool finished;
    long finish_time;
    s_results_players players;
    s_game_results_teams teams;
    s_results_statistics statistics;
    s_game_results_machine_data machines;
};
class c_simulation_view;
class c_game_results_replicator {
public:
    void handle_view_establishment(bool established);
    void update();
private:
    void send_game_results_update();
public:
    c_simulation_view *m_view;
    bool m_fatal_error;
    unsigned char m_sending_updates;
    unsigned char m_receiving_updates;
    char pad7;
    long m_update_number;
    int padc;
    s_game_results_incremental m_game_results_incremental;
    long m_update_timestamp;
};
#endif
