#ifndef SIMULATION_SIMULATION_PLAYERS_TYPES_H
#define SIMULATION_SIMULATION_PLAYERS_TYPES_H

#include "game/player_types.h"
#include "units/unit_control.h"
#include <stddef.h>
#include <string.h>

#include "simulation/player_action.h"

struct s_player_motion;
struct s_player_prediction;
class c_simulation_world;

// values of c_simulation_player::m_player_type
enum
{
    _simulation_player_type_local_authoritative = 0,
    _simulation_player_type_local_predicted,
    _simulation_player_type_local_zombie,
    _simulation_player_type_remote_synchronous,
    _simulation_player_type_remote_predicted,
    _simulation_player_type_remote_replicated,
    k_simulation_player_type_count
};

class c_simulation_player
{
public:
    c_simulation_player()
    {
        m_player_index = -1;
        m_player_datum_index = -1;
        m_player_type = -1;
        memset(&m_player_identifier, 0, sizeof(m_player_identifier));
        m_world = 0;
        m_active = false;
        m_pending_deletion = false;
    }
    ~c_simulation_player() {}
    bool generate_action(player_action *, unsigned long *);
    bool generate_prediction(s_player_prediction *prediction);
    bool build_motion_data(const player_action *, bool, s_player_motion *) const;
    void handle_local_input(const player_action *, unsigned long);
    // March 824fd010, 82500bb8 and 82507098, assertions stripped.
    bool exists() const { return m_player_index != -1; }
    // March 824fd060, assertions stripped.
    bool is_predictive() const { return m_player_type == _simulation_player_type_remote_predicted; }
    bool active() const { return m_active; }
    bool pending_deletion() const { return m_pending_deletion; }
    long get_player_index() const { return m_player_datum_index; }
    void get_machine_identifier(s_machine_identifier *player_machine_identifier) const { *player_machine_identifier = m_player_machine_identifier; }
    void set_active(bool active) { m_active = active; }
    void set_pending_deletion(bool pending_deletion) { m_pending_deletion = pending_deletion; }

    long m_player_index;
    long m_player_datum_index;
    long m_player_type;
    s_player_identifier m_player_identifier;
    s_machine_identifier m_player_machine_identifier;
    c_simulation_world *m_world;
    bool m_pending_deletion;
    bool m_active;
    long m_current_action_time;
    player_action m_current_action;
    unsigned long m_action_test_flags;
};

typedef char simulation_player_size[(sizeof(void *) != 4 || ((sizeof(c_simulation_player) == 0xa0) )) ? 1 : -1];
typedef char simulation_player_active_offset[(sizeof(void *) != 4 || ((offsetof(c_simulation_player, m_active) == 0x21) )) ? 1 : -1];
typedef char simulation_player_world_offset[(sizeof(void *) != 4 || offsetof(c_simulation_player, m_world) == 0x1c) ? 1 : -1];
typedef char simulation_player_last_time_offset[(sizeof(void *) != 4 || offsetof(c_simulation_player, m_current_action_time) == 0x24) ? 1 : -1];
typedef char simulation_player_action_offset[(sizeof(void *) != 4 || ((offsetof(c_simulation_player, m_current_action) == 0x28) )) ? 1 : -1];

#endif
