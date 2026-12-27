#ifndef INTERFACE_SPARTAN_PROGRAM_HANDLER_H
#define INTERFACE_SPARTAN_PROGRAM_HANDLER_H

#include <stddef.h>
#include <string.h>
#include "interface/c_player_profile.h"

enum e_controller_index;

// Follows every signed-in player's rank and Spartan milestone, shows the dialog when either goes up and grants the
// achievements that come with it.
class c_spartan_program_handler {
public:
    __forceinline c_spartan_program_handler() { initialize(); }
    __forceinline void initialize() { memset(m_player_state, 0, sizeof(m_player_state)); }
    void update();

    struct s_spartan_program_player_stats {
        long rank;
        long grade;
        long highest_skill;
        long games_completed;
        long experience;
    };
    // TU2 (12070): one per controller, filled from the playlist the player last played (its hopper statistics, the
    // playlist's leaderboard skill and the network configuration). TU0 (11855) kept 0x10 bytes: the campaign player class,
    // the global rank and grade, and the valid flag.
    struct s_player_state {
        unsigned short hopper_id;
        long xlast_index;          // the playlist's slot in the profile's spartan_program_best_rank
        s_spartan_program_player_stats player_stats;
        e_experience_milestone milestone;
        bool valid;
    };

private:
    bool update_player_state(e_controller_index controller_index);
    void update_player_states();
    void update_milestones();
    void update_ranks();
    bool is_rank_or_milestone_dialog_showing();

    s_player_state m_player_state[4];
};
extern c_spartan_program_handler g_spartan_program_handler;

typedef char spartan_program_player_state_stats_check[(offsetof(c_spartan_program_handler::s_player_state, player_stats) == 8) ? 1 : -1];
typedef char spartan_program_player_state_milestone_check[(offsetof(c_spartan_program_handler::s_player_state, milestone) == 0x1c) ? 1 : -1];
typedef char spartan_program_player_state_valid_check[(offsetof(c_spartan_program_handler::s_player_state, valid) == 0x20) ? 1 : -1];
typedef char spartan_program_player_state_size_check[(sizeof(c_spartan_program_handler) == 0x90) ? 1 : -1];

// Defined in tu/interfacelibxbox/user_interface_controller.cpp.
void spartan_program_handler_initialize(void);

#endif // INTERFACE_SPARTAN_PROGRAM_HANDLER_H
