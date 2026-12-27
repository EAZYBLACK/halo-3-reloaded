#ifndef SIMULATION_SIMULATION_H
#define SIMULATION_SIMULATION_H

enum
{
    _simulation_netdebug_axis_round_trip_time = 0,
    _simulation_netdebug_axis_packet_rate,
    _simulation_netdebug_axis_bandwidth_bps,
    _simulation_netdebug_axis_packet_loss,
    k_simulation_netdebug_axis_count
};

// Functions defined in tu/networkinglibxbox/simulation.cpp.

class c_network_channel;
class c_simulation_view;
struct s_simulation_player_netdebug_data;
struct s_simulation_update_metadata;
struct simulation_update;

void simulation_initialize(void);
void simulation_dispose();
void simulation_initialize_for_new_map(void);
void simulation_initialize_for_saved_game(long game_state_proc_flags);
void simulation_dispose_from_old_map();
bool game_in_progress(void);
bool simulation_aborted();
bool simulation_in_progress(void);
void simulation_destroy_update(simulation_update *update);
void simulation_reset(void);
void simulation_player_joined_game(long player_index);
void simulation_stop(void);
c_simulation_view *simulation_get_remote_view_by_channel(c_network_channel *channel);
#if !defined(_XBOX) || defined(__clang__)
bool simulation_campaign_starting_on_channel(c_network_channel *channel);
#endif
void simulation_build_player_updates(void);
void simulation_notify_channel_closure(void *simulation_context);
void simulation_remove_view_from_world(c_simulation_view *view);
void simulation_apply_before_game(const struct simulation_update *update);
bool simulation_update_player_netdebug_data(long player_index, s_simulation_player_netdebug_data *netdebug_data);

class c_bitstream;
class c_simulation_world;
struct s_machine_identifier;

extern "C" bool simulation_starting_up(void);
extern "C" void simulation_world_build_player_actions(c_simulation_world *world, simulation_update *update);
extern "C" char *static_string_append_bounded(char *string, const char *source);
extern "C" c_bitstream *bitstream_initialize(c_bitstream *bitstream, const unsigned char *data, long data_size);
extern "C" void simulation_player_left_game(long player_index);
extern "C" bool simulation_get_machine_active_in_game(const s_machine_identifier *machine_identifier);
extern "C" unsigned long simulation_world_get_acknowledged_player_mask(const c_simulation_world *w);
extern "C" unsigned char simulation_film_retrieve_updates(long maximum_updates_to_read, long *updates_read_out);

struct s_simulation_player_netdebug_data;

void simulation_prepare_to_load_saved_game(long);
bool simulation_film_start_recording();
extern "C" bool simulation_format_player_netdebug_data(long player_index, const s_simulation_player_netdebug_data *netdebug_data, long *filled_bar_count);
bool saved_film_snippet_update_after_simulation_update(const simulation_update *update, s_simulation_update_metadata *);

extern "C" bool g_network_interface_show_network_quality;

struct c_simulation_distributed_view;
extern "C" long network_memory_allocate_simulation_view(c_simulation_view **, c_simulation_distributed_view **);
#endif // SIMULATION_SIMULATION_H
