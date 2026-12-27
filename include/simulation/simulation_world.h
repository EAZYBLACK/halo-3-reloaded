#ifndef SIMULATION_SIMULATION_WORLD_H
#define SIMULATION_SIMULATION_WORLD_H

enum e_network_synchronous_playback_control
{
    _network_synchronous_playback_control_revert = 0,
    _network_synchronous_playback_control_end_playback,
    k_network_synchronous_playback_control_count
};

// Functions defined in tu/networkinglibxbox/simulation_world.cpp.

class c_simulation_world;
class c_simulation_player;
struct s_machine_identifier;

extern "C" c_simulation_player *simulation_world_find_player_by_machine(c_simulation_world *world, const s_machine_identifier *machine_identifier, long user_index);

extern "C" void simulation_world_notify_playback_control(c_simulation_world *world, long message_a, long message_b, long update_number);
extern "C" void simulation_world_go_out_of_sync(c_simulation_world *world, bool determinism_failure);
extern "C" int simulation_world_handle_synchronous_playback_control(c_simulation_world *world, unsigned long type, long received_time, long update_number);
extern "C" int main_time_compute_frame_rate_average(void);
extern "C" long simulation_world_time_get_available(c_simulation_world *world, bool *out_match_remote_time, long *out_updates_available);

class c_simulation_view;
struct s_simulation_update_metadata;
struct simulation_update;

extern "C" void simulation_world_synchronous_authority_dispatch_update(c_simulation_world *world, const simulation_update *update,
    const s_simulation_update_metadata *metadata);
extern "C" void simulation_world_update_authority_join_initiate(c_simulation_world *world);
extern "C" void simulation_world_update_establishing_view(c_simulation_world *world, c_simulation_view *view);
extern "C" void simulation_world_update_authority_handoff(c_simulation_world *world);
extern "C" void simulation_world_update_authority_active(c_simulation_world *world);
extern "C" bool simulation_world_handle_synchronous_update(c_simulation_world *world, const simulation_update *update,
    const s_simulation_update_metadata *metadata);

void network_session_interface_get_game_network_quality(long *game_quality);

extern "C" bool simulation_world_all_client_views_active(c_simulation_world *world);

#endif // SIMULATION_SIMULATION_WORLD_H
