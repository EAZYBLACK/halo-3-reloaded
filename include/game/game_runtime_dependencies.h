#ifndef GAME_GAME_RUNTIME_DEPENDENCIES_H
#define GAME_GAME_RUNTIME_DEPENDENCIES_H

struct s_cluster_reference;
struct game_options;
struct s_campaign_metagame_runtime_globals;
struct s_campaign_metagame_runtime_globals_secondary;
struct c_hue_saturation_control;

extern "C" bool network_life_cycle_in_session(void **session);
extern "C" const char *k_game_simulation_names[];      /* k_game_simulation_names */
extern "C" const char *k_game_playback_names[];      /* k_game_playback_names */
extern "C" void hs_wake(long thread_index, long waking_thread_index);
extern "C++" s_cluster_reference scripted_camera_get_deterministic_cluster_reference(void);
extern "C" bool game_lsp_submit_campaign_result(game_options *options, s_campaign_metagame_runtime_globals *metagame, s_campaign_metagame_runtime_globals_secondary *slots);
extern "C" c_hue_saturation_control g_hue_saturation_control_exposed_to_hs;

#endif // GAME_GAME_RUNTIME_DEPENDENCIES_H
