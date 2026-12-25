#ifndef GAME_MULTIPLAYER_GAME_HOPPER_H
#define GAME_MULTIPLAYER_GAME_HOPPER_H

// Functions defined in tu/blamlibxbox/multiplayer_game_hopper.cpp.

class c_hopper_configuration;
struct s_calculated_player_statistics;
struct s_game_hopper_picked_game_collection;
struct s_queried_player_global_statistics;
struct s_queried_player_hopper_statistics;
struct utf8;

const c_hopper_configuration *multiplayer_game_hoppers_get_hopper_configuration(unsigned short hopper_identifier);
bool multiplayer_game_hoppers_pick_random_game_collection(long player_count, long available_map_mask, struct s_game_hopper_picked_game_collection * picked_game_collection_out);
void multiplayer_game_hopper_build_calculated_stats(const s_queried_player_global_statistics *global_statistics,
    const s_queried_player_hopper_statistics *hopper_statistics, s_calculated_player_statistics *calculated_stats);
long multiplayer_game_hopper_compute_skill_match_delta(long skill_level);
long multiplayer_game_hopper_compute_quality_adjusted_skill_update_weight(long initial_update_weight, long game_quality);
const utf8 *multiplayer_game_hopper_get_description(unsigned short hopper_identifier);
extern "C" long multiplayer_game_hopper_catalog_load_status(void);
extern "C" bool multiplayer_game_hopper_set_active_hopper_and_request_game_set(unsigned short hopper_identifier, bool select_new_hopper, const void *session_membership);
extern "C" long multiplayer_game_hopper_compute_experience_to_rank_up(long experience_points, long experience_penalty, long skill_level);
extern "C" void multiplayer_game_hopper_client_compute_repeated_play_adjustment_weight(long controller_index, unsigned short hopper_identifier,
    long repeated_opponents_to_consider_for_penalty, long repeated_opponents_experience_threshold, long repeated_opponents_skill_throttle_start, long repeated_opponents_skill_throttle_stop,
    const unsigned __int64 *opponent_list, long opponent_list_count, long *out_skill_adjustment_weight, bool *out_allow_experience);
extern "C" long multiplayer_game_hopper_compute_skill_to_rank_up(long experience_points, long experience_penalty, long skill_level);
extern "C" void multiplayer_game_hopper_update(void);
long multiplayer_game_hopper_compute_skill_level(float skill_mean, float sigma, long games_won);
extern "C" void multiplayer_game_hopper_compute_experience_rank_and_grade(long score, long baseline, long level_points,
    long *difference_out, long *rank_out, long *grade_out);
struct s_player_configuration;
// TU2 (12070) 0x2b8cb8: global experience/rank/grade plus the player's rank in their current playlist.
extern "C" void multiplayer_game_hopper_compute_player_experience_rank_and_grade(const s_player_configuration *player_configuration,
    long *global_experience_out, long *global_rank_out, long *global_grade_out,
    long *hopper_experience_out, long *hopper_rank_out, long *hopper_grade_out);
long multiplayer_game_hopper_compute_skill_update_weight(long games_played, long skill_level);
extern "C" bool multiplayer_game_hopper_is_hopper_visible(unsigned short hopper_identifier, const void *session_membership);

class c_network_session_membership;
struct multiplayer_hopper_check;

long multiplayer_game_hopper_compute_match_quality(const c_network_session_membership *membership);
void multiplayer_game_hopper_get_players_status(const c_hopper_configuration *hopper,
    const c_network_session_membership *session_membership, multiplayer_hopper_check *check);

enum e_session_game_start_error;

extern "C" e_session_game_start_error multiplayer_game_hopper_check_required_files(bool is_matchmaking, bool has_hopper);
extern "C" long g_hopper_last_manifest_version;

struct s_multiplayer_game_hopper_globals;
extern s_multiplayer_game_hopper_globals multiplayer_game_hopper_globals;

#endif // GAME_MULTIPLAYER_GAME_HOPPER_H
